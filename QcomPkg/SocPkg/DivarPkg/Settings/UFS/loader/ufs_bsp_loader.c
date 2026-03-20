/**********************************************************************
* ufs_bsp_loader.c
*
* Board support file for XBL Loader
*
* Copyright (c) 2013-2019, 2021 Qualcomm Technologies, Inc.  All Rights Reserved.
* Qualcomm Technologies Proprietary and Confidential.
* 
*
**********************************************************************/

/*=======================================================================
                        Edit History

YYYY-MM-DD   who     what, where, why
---------------------------------------------------------------------- 
2021-03-18   cm      Update for Divar
2019-11-05   vm      Add dcache_clean for ufs_bsp_cache_op
2019-08-30   sb      PHY init updates for Divar 
2018-02-26   sb      PHY init updates for Talos 
2018-02-13   jt      PHY init updates for Hana/Poipu 
2018-01-25   vk      Remove UEFI libs
2017-07-31   jt      Add log function 
2017-06-20   jt      Enable clocks for RUMI  
2017-06-06   jt      Adapt for Hana
2017-04-08   jt      Add GCC reset for silicon 
2017-02-10   jt      Update PHY init sequence for Hynix part  
2017-01-25   jt      Add UFS device reset
2016-11-01   jt      Add reset function 
2016-10-21   jt      Enable HS for RUMI 
2016-09-14   jt      AANG RUMI PHY init updates  
2016-08-22   jt      PHY init updates from 8998v2 
2016-07-22   jt      Adapt for Napali 
2015-06-15   rh      Disable the PHY from decoding the LCC sequence
2015-02-12   rh      8996 V1 PHY workaround
2014-09-17   rh      Adapted for 8996 
2014-07-16   rh      Adding cache operation
2014-06-02   rh      PHY init adjustment
2014-03-24   rh      Adapt the BSP file for 8994
2013-10-30   rh      Clock regime function cleanup
2013-10-30   rh      More accurate delay added
2013-06-19   rh      Initial creation
===========================================================================*/

#include <Library/PcdLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>

#include <XBLLoader/boot_cache_mmu.h>
#include <HALhwio.h>

#include "../inc/ufs_osal.h"
#include "../inc/ufs_bsp.h"
#include "../inc/ufs_phy_hwio_v2.h"
//#include "../inc/hwio_slp_cntr.h"
#include "../inc/aang_phy_hwio.h"
//#include "../inc/hwio_gcc_ufs.h"
#include "../inc/hwio_tlmm_ufs.h"
#include "ClockBoot.h"
#include "DDIPlatformInfo.h"

#include "boot_cache.h"
#include "DALSys.h"
#include "HALbootHWIO.h"
#include "boot_logger.h"


#define RCGR_DIVBYPASS                      0
#define RCGR_DIV2                           3
#define RCGR_DIV3                           5
#define RCGR_DIV4                           7

#define RCGR_MODE_BYPASS                    0
#define RCGR_MODE_DUAL_EDGE                 2
#define RCGR_MODE_SINGLE_EDGE               3

#define UFS_PHY_PCS_READY_TIMEOUT           1000
#define REQUEST_LIST_BUFFER_SIZE            4096  
//__attribute__((section(".bss.BOOT_OCIMEM_PAGE_TABLE_ZONE"))) char ALIGN(4*1024) transfer_request_list_buf[REQUEST_LIST_BUFFER_SIZE];      
char transfer_request_list_buf[REQUEST_LIST_BUFFER_SIZE];      

DalPlatformInfoPlatformType g_platform;

void ufs_bsp_clk_set (uint8_t hostid, uint32_t mode)
{
   (void) hostid;

   if (mode == UFS_CLOCK_MODE_OFF) {
      (void) Clock_UFSInit (CLOCK_BOOT_PERF_NONE);
   }
   else if (mode == UFS_CLOCK_MODE_ON) {
      (void) Clock_UFSInit (CLOCK_BOOT_PERF_NOMINAL);
   }
}

void ufs_bsp_enable_symbol_clk (void)
{
}

/* A utility function to get the sleep timetick */
static uint32 Clock_GetSclkTimetick()
{
   uint32_t curr_count;
   uint32_t last_count;  
   
   /*Grab current time count*/
   curr_count = HWIO_IN(MPM_SLEEP_TIMETICK_COUNT_VAL);
   
   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      return curr_count;
   }
   
   
   /*Keep grabbing the time until a stable count is given*/
   do 
   {
     last_count = curr_count;
     curr_count = HWIO_IN(MPM_SLEEP_TIMETICK_COUNT_VAL);
   } while (curr_count != last_count &&
            g_platform != DALPLATFORMINFO_TYPE_RUMI &&
            g_platform != DALPLATFORMINFO_TYPE_VIRTIO );
   
   return curr_count;
}

// Maximum delay is 134s
void ufs_bsp_busy_wait(uint32_t us)
{
   uint32_t pause_cycle = us * 32 / 1000 + us * 768 / 1000000;
   uint32_t now;

   // Need to check if there is a case of wrapping around
   now = Clock_GetSclkTimetick();
   while( Clock_GetSclkTimetick() - now <= pause_cycle);
}

// Constant table for UFS-PHY initialization
static struct ufs_mphy_init_item ufs_bsp_mphy_init_table[] = {
     { HWIO_UFS_MEM_UFS_PHY_SW_RESET_ADDR,                              0x01},
     { HWIO_UFS_MEM_UFS_PHY_POWER_DOWN_CONTROL_ADDR,                    0x01},
     { HWIO_UFS_MEM_QSERDES_COM_SYSCLK_EN_SEL_ADDR,                     0xD9},
     { HWIO_UFS_MEM_QSERDES_COM_HSCLK_SEL_ADDR,                         0x11},
     { HWIO_UFS_MEM_QSERDES_COM_HSCLK_HS_SWITCH_SEL_ADDR,               0x00},
     { HWIO_UFS_MEM_QSERDES_COM_LOCK_CMP_EN_ADDR,                       0x01},
     { HWIO_UFS_MEM_QSERDES_COM_VCO_TUNE_MAP_ADDR,                      0x02},
     { HWIO_UFS_MEM_QSERDES_COM_PLL_IVCO_ADDR,                          0x0F},
     { HWIO_UFS_MEM_QSERDES_COM_VCO_TUNE_INITVAL2_ADDR,                 0x00},
     { HWIO_UFS_MEM_QSERDES_COM_BIN_VCOCAL_HSCLK_SEL_ADDR,              0x11},
     { HWIO_UFS_MEM_QSERDES_COM_DEC_START_MODE0_ADDR,                   0x82},
     { HWIO_UFS_MEM_QSERDES_COM_CP_CTRL_MODE0_ADDR,                     0x06},
     { HWIO_UFS_MEM_QSERDES_COM_PLL_RCTRL_MODE0_ADDR,                   0x16},
     { HWIO_UFS_MEM_QSERDES_COM_PLL_CCTRL_MODE0_ADDR,                   0x36},
     { HWIO_UFS_MEM_QSERDES_COM_LOCK_CMP1_MODE0_ADDR,                   0xFF},
     { HWIO_UFS_MEM_QSERDES_COM_LOCK_CMP2_MODE0_ADDR,                   0x0C},
     { HWIO_UFS_MEM_QSERDES_COM_BIN_VCOCAL_CMP_CODE1_MODE0_ADDR,        0xAC},
     { HWIO_UFS_MEM_QSERDES_COM_BIN_VCOCAL_CMP_CODE2_MODE0_ADDR,        0x1E},
     { HWIO_UFS_MEM_QSERDES_COM_DEC_START_MODE1_ADDR,                   0x98},
     { HWIO_UFS_MEM_QSERDES_COM_CP_CTRL_MODE1_ADDR,                     0x06},
     { HWIO_UFS_MEM_QSERDES_COM_PLL_RCTRL_MODE1_ADDR,                   0x16},
     { HWIO_UFS_MEM_QSERDES_COM_PLL_CCTRL_MODE1_ADDR,                   0x36},
     { HWIO_UFS_MEM_QSERDES_COM_LOCK_CMP1_MODE1_ADDR,                   0x32},
     { HWIO_UFS_MEM_QSERDES_COM_LOCK_CMP2_MODE1_ADDR,                   0x0F},
     { HWIO_UFS_MEM_QSERDES_COM_BIN_VCOCAL_CMP_CODE1_MODE1_ADDR,        0xDD},
     { HWIO_UFS_MEM_QSERDES_COM_BIN_VCOCAL_CMP_CODE2_MODE1_ADDR,        0x23},
     { HWIO_UFS_MEM_QSERDES_TX0_PWM_GEAR_1_DIVIDER_BAND0_1_ADDR,        0x06},
     { HWIO_UFS_MEM_QSERDES_TX0_PWM_GEAR_2_DIVIDER_BAND0_1_ADDR,        0x03},
     { HWIO_UFS_MEM_QSERDES_TX0_PWM_GEAR_3_DIVIDER_BAND0_1_ADDR,        0x01},
     { HWIO_UFS_MEM_QSERDES_TX0_PWM_GEAR_4_DIVIDER_BAND0_1_ADDR,        0x00},
     { HWIO_UFS_MEM_QSERDES_TX0_LANE_MODE_1_ADDR,                       0x35},
     { HWIO_UFS_MEM_QSERDES_TX0_TRAN_DRVR_EMP_EN_ADDR,                  0x0C},
     { HWIO_UFS_MEM_QSERDES_RX0_SIGDET_LVL_ADDR,	                    0x24}, 
     { HWIO_UFS_MEM_QSERDES_RX0_SIGDET_CNTRL_ADDR,                      0x0F}, 
     { HWIO_UFS_MEM_QSERDES_RX0_SIGDET_DEGLITCH_CNTRL_ADDR,             0x1E},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_BAND_ADDR,                           0x18}, 
     { HWIO_UFS_MEM_QSERDES_RX0_UCDR_FASTLOCK_FO_GAIN_ADDR,             0x0A}, 
     { HWIO_UFS_MEM_QSERDES_RX0_UCDR_SO_SATURATION_AND_ENABLE_ADDR,     0x5A},
     { HWIO_UFS_MEM_QSERDES_RX0_UCDR_PI_CONTROLS_ADDR,                  0xF1},
     { HWIO_UFS_MEM_QSERDES_RX0_UCDR_FASTLOCK_COUNT_LOW_ADDR,           0x80},
     { HWIO_UFS_MEM_QSERDES_RX0_UCDR_PI_CTRL2_ADDR,                     0x80},
     { HWIO_UFS_MEM_QSERDES_RX0_UCDR_FO_GAIN_ADDR,                      0x0E},
     { HWIO_UFS_MEM_QSERDES_RX0_UCDR_SO_GAIN_ADDR,                      0x04},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_TERM_BW_ADDR,                        0x1B},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_EQU_ADAPTOR_CNTRL2_ADDR,             0x06},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_EQU_ADAPTOR_CNTRL3_ADDR,             0x04},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_EQU_ADAPTOR_CNTRL4_ADDR,             0x1D},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_OFFSET_ADAPTOR_CNTRL2_ADDR,       0x00},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_IDAC_MEASURE_TIME_ADDR,              0x10},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_IDAC_TSETTLE_LOW_ADDR,               0xC0},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_IDAC_TSETTLE_HIGH_ADDR,              0x00},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_00_LOW_ADDR,				    0x6D},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_00_HIGH_ADDR,                   0x6D},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_00_HIGH2_ADDR,                  0xED},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_00_HIGH3_ADDR,                  0x3B},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_00_HIGH4_ADDR,                  0x3C},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_01_LOW_ADDR,		            0xE0},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_01_HIGH_ADDR,		            0xC8},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_01_HIGH2_ADDR,                  0xC8},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_01_HIGH3_ADDR,                  0x3B},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_01_HIGH4_ADDR,                  0xB1},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_10_LOW_ADDR,                    0xE0},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_10_HIGH_ADDR,                   0xC8},
     { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_10_HIGH2_ADDR,		            0xC8},
   	 { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_10_HIGH3_ADDR,                  0x3B},
   	 { HWIO_UFS_MEM_QSERDES_RX0_RX_MODE_10_HIGH4_ADDR,                  0xB1},
     { HWIO_UFS_MEM_QSERDES_RX0_DCC_CTRL1_ADDR,                         0x0C},  
     { HWIO_UFS_MEM_UFS_PHY_RX_SIGDET_CTRL2_ADDR,                       0x6D},
     { HWIO_UFS_MEM_UFS_PHY_TX_LARGE_AMP_DRV_LVL_ADDR,                  0x0A},
     { HWIO_UFS_MEM_UFS_PHY_TX_SMALL_AMP_DRV_LVL_ADDR,                  0x02},
     { HWIO_UFS_MEM_UFS_PHY_TX_MID_TERM_CTRL1_ADDR,                     0x43},
     { HWIO_UFS_MEM_UFS_PHY_DEBUG_BUS_CLKSEL_ADDR,           		    0x1F},
     { HWIO_UFS_MEM_UFS_PHY_RX_MIN_HIBERN8_TIME_ADDR,         			0xFF},
     { HWIO_UFS_MEM_UFS_PHY_PLL_CNTL_ADDR,      			            0x03}, 
     { HWIO_UFS_MEM_UFS_PHY_TIMER_20US_CORECLK_STEPS_MSB_ADDR,          0x16},
     { HWIO_UFS_MEM_UFS_PHY_TIMER_20US_CORECLK_STEPS_LSB_ADDR,          0xD8},
     { HWIO_UFS_MEM_UFS_PHY_TX_PWM_GEAR_BAND_ADDR,		                0xAA},
     { HWIO_UFS_MEM_UFS_PHY_TX_HS_GEAR_BAND_ADDR,	                    0x06},
     { HWIO_UFS_MEM_UFS_PHY_TX_HSGEAR_CAPABILITY_ADDR,					0x03},
     { HWIO_UFS_MEM_UFS_PHY_RX_HSGEAR_CAPABILITY_ADDR,                  0x03},
     { HWIO_UFS_MEM_UFS_PHY_SW_RESET_ADDR,					            0x00},
     {0,0}};

static struct ufs_mphy_init_item ufs_bsp_mphy_init_table_rumi[] = {
     { HWIO_UFS_PHY_PHY_START_ADDR                      ,               0x00}, 
     { HWIO_UFS_PHY_POWER_DOWN_CONTROL_ADDR             ,               0x00}, 
     { HWIO_UFS_PHY_RX_SYM_RESYNC_CTRL_ADDR             ,               0x03}, 
     { HWIO_UFS_PHY_TIMER_20US_CORECLK_STEPS_MSB_ADDR   ,               0x0f}, 
     { HWIO_UFS_PHY_TIMER_20US_CORECLK_STEPS_LSB_ADDR   ,               0x00}, 
     { HWIO_QSERDES_COM_BIAS_EN_CLKBUFLR_EN_ADDR        ,               0x3f}, 
     { HWIO_QSERDES_COM_SYSCLK_EN_SEL_ADDR              ,               0x03}, 
     { HWIO_QSERDES_COM_SYS_CLK_CTRL_ADDR               ,               0x16}, 
     { HWIO_QSERDES_COM_RES_CODE_TXBAND_ADDR            ,               0xC0}, 
     { HWIO_QSERDES_COM_PLL_VCOTAIL_EN_ADDR             ,               0x03}, 
     { HWIO_QSERDES_COM_PLL_CNTRL_ADDR                  ,               0x24}, 
     { HWIO_QSERDES_COM_PLL_CLKEPDIV_ADDR               ,               0x03}, 
     { HWIO_QSERDES_COM_RESETSM_CNTRL_ADDR              ,               0x10}, 
     { HWIO_QSERDES_COM_PLL_RXTXEPCLK_EN_ADDR           ,               0x13}, 
     { HWIO_QSERDES_COM_PLL_CRCTRL_ADDR                 ,               0x43}, 
     { HWIO_QSERDES_TX0_CLKBUF_ENABLE_ADDR              ,               0x29},
     { HWIO_QSERDES_TX1_CLKBUF_ENABLE_ADDR	 			,               0x29},
     { HWIO_QSERDES_COM_DEC_START1_ADDR                 ,               0x98}, 
     { HWIO_QSERDES_COM_DEC_START2_ADDR                 ,               0x03}, 
     { HWIO_QSERDES_COM_DIV_FRAC_START1_ADDR            ,               0x80}, 
     { HWIO_QSERDES_COM_DIV_FRAC_START2_ADDR            ,               0x80}, 
     { HWIO_QSERDES_COM_DIV_FRAC_START3_ADDR            ,               0x10}, 
     { HWIO_QSERDES_COM_PLLLOCK_CMP1_ADDR               ,               0x65}, 
     { HWIO_QSERDES_COM_PLLLOCK_CMP2_ADDR               ,               0x1e}, 
     { HWIO_QSERDES_COM_PLLLOCK_CMP3_ADDR               ,               0x00}, 
     { HWIO_QSERDES_COM_PLLLOCK_CMP_EN_ADDR             ,               0x03}, 
     { HWIO_QSERDES_COM_PLL_IP_SETI_ADDR                ,               0x07}, 
     { HWIO_QSERDES_COM_PLL_CP_SETI_ADDR                ,               0x0f}, 
     { HWIO_QSERDES_COM_PLL_IP_SETP_ADDR                ,               0x07}, 
     { HWIO_QSERDES_COM_PLL_CP_SETP_ADDR                ,               0x01}, 
     { HWIO_QSERDES_RX0_PWM_CNTRL1_ADDR                 ,               0x08}, 
     { HWIO_QSERDES_RX0_PWM_CNTRL2_ADDR                 ,               0x40}, 
     { HWIO_QSERDES_RX0_PWM_NDIV_ADDR                   ,               0x30}, 
     { HWIO_QSERDES_RX0_CDR_CONTROL_ADDR                ,               0x40}, 
     { HWIO_QSERDES_RX0_CDR_CONTROL_HALF_ADDR           ,               0x0c}, 
     { HWIO_QSERDES_RX0_CDR_CONTROL_QUARTER_ADDR        ,               0x12}, 
     { HWIO_QSERDES_RX0_SIGDET_CNTRL_ADDR               ,               0xc0}, 
     { HWIO_QSERDES_RX0_SIGDET_CNTRL2_ADDR              ,               0x07}, 
     { HWIO_QSERDES_RX0_RX_BAND_ADDR                    ,               0x06}, 
     { HWIO_QSERDES_RX0_UFS_CNTRL_ADDR                  ,               0x00}, 
     { HWIO_QSERDES_RX0_RX_IQ_RXDET_EN_ADDR             ,               0xf3},
     { HWIO_UFS_PHY_POWER_DOWN_CONTROL_ADDR             ,               0x01}, 
     {0,0}};

static struct ufs_mphy_init_item ufs_bsp_mphy_rate_b_init_table[] = {
     { HWIO_UFS_MEM_QSERDES_COM_VCO_TUNE_MAP_ADDR,                      0x06},
     {0,0}};

// 2 lane initialization 
static struct ufs_mphy_init_item ufs_bsp_mphy_2_lane_init_table[] = {
     { HWIO_UFS_MEM_QSERDES_TX1_PWM_GEAR_1_DIVIDER_BAND0_1_ADDR,        0x06}, 
     { HWIO_UFS_MEM_QSERDES_TX1_PWM_GEAR_2_DIVIDER_BAND0_1_ADDR,        0x03}, 
     { HWIO_UFS_MEM_QSERDES_TX1_PWM_GEAR_3_DIVIDER_BAND0_1_ADDR,        0x01}, 
     { HWIO_UFS_MEM_QSERDES_TX1_PWM_GEAR_4_DIVIDER_BAND0_1_ADDR,        0x00},
     { HWIO_UFS_MEM_QSERDES_TX1_LANE_MODE_1_ADDR,                       0x35},
     { HWIO_UFS_MEM_QSERDES_TX1_TRAN_DRVR_EMP_EN_ADDR,                  0x0C},
     { HWIO_UFS_MEM_QSERDES_RX1_SIGDET_LVL_ADDR,                        0x24},
     { HWIO_UFS_MEM_QSERDES_RX1_SIGDET_CNTRL_ADDR,                      0x0F},
     { HWIO_UFS_MEM_QSERDES_RX1_SIGDET_DEGLITCH_CNTRL_ADDR,             0x1E},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_BAND_ADDR,                           0x18}, 
     { HWIO_UFS_MEM_QSERDES_RX1_UCDR_FASTLOCK_FO_GAIN_ADDR,             0x0A},
     { HWIO_UFS_MEM_QSERDES_RX1_UCDR_SO_SATURATION_AND_ENABLE_ADDR,     0x5A},
     { HWIO_UFS_MEM_QSERDES_RX1_UCDR_PI_CONTROLS_ADDR,                  0xF1},
     { HWIO_UFS_MEM_QSERDES_RX1_UCDR_FASTLOCK_COUNT_LOW_ADDR,           0x80},
     { HWIO_UFS_MEM_QSERDES_RX1_UCDR_PI_CTRL2_ADDR,                     0x80},
     { HWIO_UFS_MEM_QSERDES_RX1_UCDR_FO_GAIN_ADDR,                      0x0E},
     { HWIO_UFS_MEM_QSERDES_RX1_UCDR_SO_GAIN_ADDR,                      0x04}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_TERM_BW_ADDR,		                0x1B},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_EQU_ADAPTOR_CNTRL2_ADDR,			    0x06},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_EQU_ADAPTOR_CNTRL3_ADDR,		        0x04},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_EQU_ADAPTOR_CNTRL4_ADDR,		        0x1D},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_OFFSET_ADAPTOR_CNTRL2_ADDR,  		0x00},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_IDAC_MEASURE_TIME_ADDR,		        0x10},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_IDAC_TSETTLE_LOW_ADDR,		        0xC0}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_IDAC_TSETTLE_HIGH_ADDR,		        0x00},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_00_LOW_ADDR,		            0x6D},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_00_HIGH_ADDR,		            0x6D}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_00_HIGH2_ADDR,		            0xED},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_00_HIGH3_ADDR,		            0x3B},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_00_HIGH4_ADDR,                  0x3C},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_01_LOW_ADDR,	                0xE0}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_01_HIGH_ADDR,  		            0xC8}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_01_HIGH2_ADDR, 		            0xC8},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_01_HIGH3_ADDR,                  0x3B}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_01_HIGH4_ADDR,		            0xB1},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_10_LOW_ADDR,        	        0xE0},
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_10_HIGH_ADDR,		            0xC8}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_10_HIGH2_ADDR,      		    0xC8}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_10_HIGH3_ADDR,		            0x3B}, 
     { HWIO_UFS_MEM_QSERDES_RX1_RX_MODE_10_HIGH4_ADDR,      		    0xB1},
     { HWIO_UFS_MEM_QSERDES_RX1_DCC_CTRL1_ADDR,                     	0x0C}, 
     { HWIO_UFS_MEM_UFS_PHY_MULTI_LANE_CTRL1_ADDR, 		                0x02},
     {0,0}};

static struct ufs_mphy_init_item ufs_bsp_mphy_2_lane_init_table_rumi[] = {
     { HWIO_QSERDES_RX1_PWM_CNTRL1_ADDR,                                0x08},
     { HWIO_QSERDES_RX1_PWM_CNTRL2_ADDR,                                0x40},
     { HWIO_QSERDES_RX1_PWM_NDIV_ADDR,                                  0x30},
     { HWIO_QSERDES_RX1_CDR_CONTROL_ADDR,                               0x40},
     { HWIO_QSERDES_RX1_CDR_CONTROL_HALF_ADDR,                          0x0C},
     { HWIO_QSERDES_RX1_CDR_CONTROL_QUARTER_ADDR,                       0x12},
     { HWIO_QSERDES_RX1_SIGDET_CNTRL_ADDR,                              0xc0},
     { HWIO_QSERDES_RX1_SIGDET_CNTRL2_ADDR,                             0x07},
     { HWIO_QSERDES_RX1_RX_BAND_ADDR,                                   0x06},
     { HWIO_QSERDES_RX1_UFS_CNTRL_ADDR,                                 0x00},
     { HWIO_QSERDES_RX1_RX_IQ_RXDET_EN_ADDR,                            0xf3},
     { HWIO_UFS_PHY_MULTI_LANE_CTRL1_ADDR,                              0x02},
     {0,0}};

static struct ufs_mphy_init_item ufs_bsp_mphy_non_hsg4_init_table[] = {
     {0,0}}; 

static struct ufs_mphy_init_item ufs_bsp_mphy_2_lane_non_hsg4_init_table[] = {
     {0,0}};

uint32_t ufs_bsp_get_mphy_init_item_table (struct ufs_mphy_init_item **itm)
{
   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      *itm = ufs_bsp_mphy_init_table_rumi;
      return sizeof(ufs_bsp_mphy_init_table_rumi)/sizeof(struct ufs_mphy_init_item);
   }
   else {
      *itm = ufs_bsp_mphy_init_table;
      return sizeof(ufs_bsp_mphy_init_table)/sizeof(struct ufs_mphy_init_item);
   }
}

uint32_t ufs_bsp_get_mphy_init_rate_b_item_table (struct ufs_mphy_init_item **itm)
{
   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      return 0;
   }
   else {
      *itm = ufs_bsp_mphy_rate_b_init_table;
      return sizeof(ufs_bsp_mphy_rate_b_init_table)/sizeof(struct ufs_mphy_init_item);
   }
}

uint32_t ufs_bsp_get_mphy_init_2_lane_item_table (struct ufs_mphy_init_item **itm)
{
   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      *itm = ufs_bsp_mphy_2_lane_init_table_rumi;
      return sizeof(ufs_bsp_mphy_2_lane_init_table_rumi)/sizeof(struct ufs_mphy_init_item);
   }
   else {
      *itm = ufs_bsp_mphy_2_lane_init_table;
      return sizeof(ufs_bsp_mphy_2_lane_init_table)/sizeof(struct ufs_mphy_init_item);
   }
}

uint32_t ufs_bsp_get_mphy_init_non_hsg4_item_table (struct ufs_mphy_init_item **itm)
{
   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      return 0; 
   }
   else {
      *itm = ufs_bsp_mphy_non_hsg4_init_table;
      return sizeof(ufs_bsp_mphy_non_hsg4_init_table)/sizeof(struct ufs_mphy_init_item);
   }
}

uint32_t ufs_bsp_get_mphy_init_2_lane_non_hsg4_item_table (struct ufs_mphy_init_item **itm)
{
   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      return 0; 
   }
   else {
      *itm = ufs_bsp_mphy_2_lane_non_hsg4_init_table;
      return sizeof(ufs_bsp_mphy_2_lane_non_hsg4_init_table)/sizeof(struct ufs_mphy_init_item);
   }
}

// Start the PHY and wait for the PHY to be ready
uint32_t ufs_bsp_mphy_start (uint8_t hostid)
{
   (void) hostid; 
   int32_t tout = UFS_PHY_PCS_READY_TIMEOUT;

   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      out_dword(HWIO_UFS_PHY_PHY_START_ADDR, 1);
      ufs_bsp_busy_wait (10);

      while (in_dword(HWIO_QSERDES_COM_RESET_SM_ADDR) != 0x3d) {
         if (tout-- == 0) {
            return FAIL;
         }
         ufs_bsp_busy_wait (1);
      }
   }
   else
   {
      HWIO_OUTM (UFS_MEM_UFS_PHY_PHY_START, 1, 1);
      ufs_bsp_busy_wait (10);

      while (!(HWIO_IN(UFS_MEM_UFS_PHY_PCS_READY_STATUS) & 0x01)) {
         if (tout-- == 0) {
            return FAIL;
         }
         ufs_bsp_busy_wait (1);
      }
   }

   return SUCCESS;
}

void ufs_bsp_post_link_init (uint8_t hostid)
{
   (void) hostid;
}

void ufs_bsp_reset (uint8_t hostid)
{
   (void) hostid; 

   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {

      // Reset and sleep 50 ms
      out_dword(HWIO_GE_DUT_RESET_REG_ADDR, 0x5f); 
      ufs_bsp_busy_wait (50000);

      // Release reset and sleep 50 ms
      out_dword(HWIO_GE_DUT_RESET_REG_ADDR, 0x0);
      ufs_bsp_busy_wait (50000);

      // Clock frequencies used
      out_dword(HWIO_GE_DUT_CLK_STATUS_SEL_REG_ADDR, 0x1);

      // Reset ICE fuses
      out_dword(HWIO_GE_DUT_UFS_ICE_CTRL_REG_ADDR, 0x0);
   }
   else
   {
      HWIO_GCC_UFS_PHY_BCR_OUT(1); 
      ufs_bsp_busy_wait(500);
      HWIO_GCC_UFS_PHY_BCR_OUT(0); 
   }
}

void ufs_bsp_device_reset (uint8_t hostid)
{
   (void) hostid; 

   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      return;
   }

   HWIO_TLMM_UFS_RESET_OUT(0); 
   ufs_bsp_busy_wait(10); 
   HWIO_TLMM_UFS_RESET_OUT(1); 
   ufs_bsp_busy_wait(10); 
}

void ufs_bsp_cache_op (void *addr, uint32_t len, uint32_t op) 
{
   if (op & FLUSH) {
      dcache_flush_region(addr, len);
   }
   if (op & INVAL) {
      dcache_inval_region(addr, len);
   }
   if (op & CLEAN) {
      dcache_clean_region(addr, len); 
   }
}

void ufs_bsp_memory_barrier ()
{
  data_mem_barrier();
}

void *ufs_bsp_allocate_norm_buf (size_t size)
{
   (void) size;
   void *mem = transfer_request_list_buf;
   return mem;
}

void  ufs_bsp_free_norm_buf (void *pmem)
{
   (void) pmem;
}

void *ufs_bsp_allocate_xfer_buf (size_t size)
{
   (void) size;
   void *mem = transfer_request_list_buf;
   return mem;
}

void  ufs_bsp_free_xfer_buf (void *pmem)
{
   (void) pmem;
}

void ufs_bsp_get_platform_config (struct ufs_bsp_config_item *itm)
{
   uint32_t soc_emulation_type = 0; 

   // __FIX__SDM845:  substitute non DAL platforminfo api
   g_platform = DalPlatformInfo_Platform();

   /* If DAL API doesn't work, query the SOC emulation type register */
   if (g_platform == DALPLATFORMINFO_TYPE_UNKNOWN) 
   {
      soc_emulation_type = HWIO_TCSR_SOC_EMULATION_TYPE_IN;

      /* 0 = Silicon, 1 = RUMI, 2 = Veloce, 3 = Virtio */
      if (soc_emulation_type == 1) 
      {
         g_platform = DALPLATFORMINFO_TYPE_RUMI; 
      }
   }

   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      itm->skip_gear_sw = 0;
      itm->slow_xfer = 1;
      itm->skip_link_start = 0;
      itm->core_skip = 0; 
   }
   else {
      /* VIRTIO or Silicon */
      itm->skip_gear_sw = 0;
      itm->slow_xfer = 0;
      itm->skip_link_start = 0;
      itm->core_skip = 0; 
   }
}

uintptr_t ufs_bsp_get_reg_baseaddress (uint8_t hostid)
{
   (void) hostid;
   return (uintptr_t) UFS_MEM_UFS_2LANE_G3_REGS_BASE;
}

boolean ufs_bsp_get_dal_config(ufs_dal_config_item *itm)
{
   DALSYSPropertyVar dal_prop; 
   DALSYS_PROPERTY_HANDLE_DECLARE(hUfsProps);

   if (g_platform == DALPLATFORMINFO_TYPE_RUMI) {
      itm->enable_hs = 1;
      itm->gear = 1;
      itm->num_lanes = 2; 
   }
   else
   {
      /* Get the DAL property handle and DAL config values */
      if ((NULL == itm) || 
          (DAL_SUCCESS != DALSYS_GetDALPropertyHandleStr("/core/storage/ufs", hUfsProps)))
      {
         return FALSE; 
      }

      if (DAL_SUCCESS != DALSYS_GetPropertyValue(hUfsProps, "EnableHighSpeed", 0, &dal_prop))
      {
         return FALSE; 
      }
      itm->enable_hs = dal_prop.Val.dwVal; 

      if (DAL_SUCCESS != DALSYS_GetPropertyValue(hUfsProps, "NumGears", 0, &dal_prop))
      {
         return FALSE; 
      }
      itm->gear = dal_prop.Val.dwVal; 

      if (DAL_SUCCESS != DALSYS_GetPropertyValue(hUfsProps, "NumLanes", 0, &dal_prop))
      {
         return FALSE; 
      }
      itm->num_lanes = dal_prop.Val.dwVal;
   }

   return TRUE; 
}

void ufs_bsp_log_error(char *str)
{
   boot_log_message(str); 
}

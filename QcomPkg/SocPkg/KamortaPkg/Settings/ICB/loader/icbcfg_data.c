/*==============================================================================

FILE:      icbcfg_data.c

DESCRIPTION: This file implements the ICB Configuration driver.

PUBLIC CLASSES:  Not Applicable

INITIALIZATION AND SEQUENCING REQUIREMENTS:  N/A
 
Edit History

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Settings/ICB/loader/icbcfg_data.c#14 $ 
$DateTime: 2021/08/04 03:45:04 $
$Author: pwbldsvc $
$Change: 32194877 $ 

When        Who    What, where, why
----------  ---    -----------------------------------------------------------
2018/11/15  amo    Add Kamorta support
2016/11/30  pra    Remove OCMEM workaround, as POR value of OCIMEM_GEN_CTL for SDM660 is 0x00180000
2016/06/21  pra    Add SDM660 support
2016/03/31  sds    Add 8997 support
2016/03/14  sds    Settings recommendation update
2015/11/05  sds    Settings recommendation due to QCTDD02644034:
                   BIMC redirect for RICISH/RICOSH only.
2015/10/27  sds    After verification on RUMI, additional enable required.
2015/10/20  sds    Add initial QM config
2015/10/12  sds    SW workaround for QCTDD02523582:
                   OCIMEM exclusive granularity -> 64B
2015/08/24  sds    Created
 
           Copyright (c) 2015-2016 Qualcomm Technologies, Inc.
                        All Rights Reserved.
                     QUALCOMM Proprietary/GTDR
==============================================================================*/
#include "icbcfg.h"
#include "icbcfg_hwio.h"
#include "../../../../Library/ICBLib/icbcfgi.h"
#include "../../../../Library/ICBLib/HALbimc.h"
#include "../../../../Library/ICBLib/HALbimcHwioGeneric.h"

/*---------------------------------------------------------------------------*/
/*          Macro and constant definitions                                   */
/*---------------------------------------------------------------------------*/
//#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof((arr)[0]))

/* DDR slave indexes */
#define SLAVE_DDR_CH0 0

#define BIMC_S_DDR_ARB_REG_BASE(b)  ((b)      + 0x00031000)
#define BIMC_S_DDR_ARB_MODE_ADDR(b,n)   (BIMC_S_DDR_ARB_REG_BASE(b) + (0xC000 * (n)) + 0x00000210)

#define DDR_ARB_MODE(slave,mode) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_S_DDR_ARB_MODE_ADDR((uint8_t *)BIMC_BASE,slave), \
   BIMC_S_ARB_MODE_RMSK, \
   BIMC_S_ARB_MODE_RMSK, \
   (mode) }

#define MPORT_MODE(master,mode) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_MODE_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_MODE_RMSK, \
   BIMC_M_MODE_RMSK, \
   (mode) }

#define MPORT_BKE_ENABLE(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE_ENABLE_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE_ENABLE_RMSK, \
   BIMC_M_BKE_ENABLE_RMSK, \
   (value) }

#define MPORT_BKE1_ENABLE(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE1_ENABLE_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE1_ENABLE_RMSK, \
   BIMC_M_BKE1_ENABLE_RMSK, \
   (value) }

#define MPORT_BKE2_ENABLE(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE2_ENABLE_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE2_ENABLE_RMSK, \
   BIMC_M_BKE2_ENABLE_RMSK, \
   (value) }

#define MPORT_BKE3_ENABLE(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE3_ENABLE_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE3_ENABLE_RMSK, \
   BIMC_M_BKE3_ENABLE_RMSK, \
   (value) }

#define MPORT_BKE3_GRANT_PERIOD(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE3_GRANT_PERIOD_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE3_GRANT_PERIOD_RMSK, \
   BIMC_M_BKE3_GRANT_PERIOD_RMSK, \
   (value) }

#define MPORT_BKE3_GRANT_COUNT(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE3_GRANT_COUNT_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE3_GRANT_COUNT_RMSK, \
   BIMC_M_BKE3_GRANT_COUNT_RMSK, \
   (value) }

#define MPORT_BKE3_THRESHOLD_MEDIUM(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE3_THRESHOLD_MEDIUM_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE3_THRESHOLD_MEDIUM_RMSK, \
   BIMC_M_BKE3_THRESHOLD_MEDIUM_RMSK, \
   (value) }

#define MPORT_BKE3_THRESHOLD_LOW(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE3_THRESHOLD_LOW_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE3_THRESHOLD_LOW_RMSK, \
   BIMC_M_BKE3_THRESHOLD_LOW_RMSK, \
   (value) }

#define MPORT_BKE3_HEALTH_0(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_BKE3_HEALTH_0_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_BKE3_HEALTH_0_RMSK, \
   BIMC_M_BKE3_HEALTH_0_RMSK, \
   (value) }

#define MPORT_REDIRECT_CTRL(master, value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_REDIRECT_CTRL_ADDR((uint8_t *)BIMC_BASE,master), \
   BIMC_M_REDIRECT_CTRL_RMSK, \
   BIMC_M_REDIRECT_CTRL_RMSK, \
   (value) }

 #define MPORT_PIPE0_GATHERING(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_PIPE0_GATHERING_ADDR(BIMC_BASE, master), \
   BIMC_M_PIPE0_GATHERING_RMSK, \
   BIMC_M_PIPE0_GATHERING_RMSK, \
   (value) }
 
 #define MPORT_PIPE1_GATHERING(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_PIPE1_GATHERING_ADDR(BIMC_BASE, master), \
   BIMC_M_PIPE1_GATHERING_RMSK, \
   BIMC_M_PIPE1_GATHERING_RMSK, \
   (value) }
 
 #define MPORT_PIPE2_GATHERING(master,value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_M_PIPE2_GATHERING_ADDR(BIMC_BASE, master), \
   BIMC_M_PIPE2_GATHERING_RMSK, \
   BIMC_M_PIPE2_GATHERING_RMSK, \
   (value) }

/* Master indexes */
#define MASTER_APP   0
#define MASTER_GPU   1
#define MASTER_MMSS_RT  2
#define MASTER_MMSS_NRT  3
#define MASTER_TCU  4
#define MASTER_MDSP  5
#define MASTER_SYS   6



#define DT_AGG_REQ_CFG(n, value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_DT_AGG_REQ_CFG_n_ADDR(BIMC_BASE, n), \
   BIMC_DT_AGG_REQ_CFG_n_RMSK, \
   BIMC_DT_AGG_REQ_CFG_n_RMSK, \
   (value) }

//#define BIMC_BRIC_MSA_LOCKS_ADDR(b)      (BIMC_GLOBAL1_REG_BASE(b) + 0x0300)
//#define BIMC_BRIC_PROTNS_LOCKS_ADDR(b)   (BIMC_GLOBAL1_REG_BASE(b) + 0x0310)

#define BRIC_MSA_LOCKS(value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_BRIC_MSA_LOCKS_ADDR((uint8_t *)BIMC_BASE), \
   (value), \
   0xffffffff, \
   (value) }

#define BRIC_PROTNS_LOCKS(value) \
  {ICBCFG_32_BIT_REG, \
   (void *)BIMC_BRIC_PROTNS_LOCKS_ADDR((uint8_t *)BIMC_BASE), \
   (value), \
   0xffffffff, \
   (value) }

/*============================================================================
                        DEVICE CONFIG PROPERTY DATA
============================================================================*/

/*---------------------------------------------------------------------------*/
/*          Properties data for device ID  = "icbcfg/boot"                   */
/*---------------------------------------------------------------------------*/

/* ICBcfg Boot Configuration Data*/
/*---------------------------------------------------------------------------*/
/* NICOBAR                                                                   */
/*---------------------------------------------------------------------------*/

icbcfg_data_type icbcfg_boot_data_v1[] = 
{
  ICBCFG_HWIOF_DW(GCC_MMSS_QM_CORE_CBCR, CLK_ENABLE, 0x1),
  ICBCFG_WAIT_HWIOF_DW(GCC_MMSS_QM_CORE_CBCR, CLK_OFF, 0x0),
  ICBCFG_HWIOF_DW(GCC_MMSS_QM_AHB_CBCR, CLK_ENABLE, 0x1),
  ICBCFG_WAIT_HWIOF_DW(GCC_MMSS_QM_AHB_CBCR, CLK_OFF, 0x0),
  ICBCFG_HWIOF_DW(GCC_SPARE_CLOCK_BRANCH_ENA_VOTE, QMIP_CPUSS_CFG_AHB_CLK_ENA, 0x1),
  ICBCFG_WAIT_HWIOF_DW(GCC_QMIP_CPUSS_CFG_AHB_CBCR, CLK_OFF, 0x0),
  ICBCFG_HWIOF_DW(GCC_SPARE_CLOCK_BRANCH_ENA_VOTE_1, QMIP_TURING_CFG_AHB_CLK_ENA, 0x1),
  ICBCFG_WAIT_HWIOF_DW(GCC_QMIP_TURING_CFG_AHB_CBCR, CLK_OFF, 0x0),
  ICBCFG_HWIOF_DW(GCC_SPARE_CLOCK_BRANCH_ENA_VOTE_1, QMIP_GPU_CFG_AHB_CLK_ENA, 0x1),
  ICBCFG_WAIT_HWIOF_DW(GCC_QMIP_GPU_CFG_AHB_CBCR, CLK_OFF, 0x0),
  ICBCFG_HWIO_DW(QM_CORE_CLK_CGC_CNTRL,0x21), //need to check with HW team
  /* Stall timers */
  ICBCFG_HWIO_DW(QM_PRE_STALL_TIMEOUT_CNT_URG_0, 0x60),
  ICBCFG_HWIO_DW(QM_PRE_STALL_TIMEOUT_CNT_URG_1, 0x27),
  ICBCFG_HWIO_DW(QM_PRE_STALL_TIMEOUT_CNT_URG_2, 0x27),
  ICBCFG_HWIO_DW(QM_PRE_STALL_TIMEOUT_CNT_URG_3, 0x27),
  ICBCFG_HWIO_DW(QM_POST_STALL_TIMEOUT_CNT_URG_0, 0x60),
  ICBCFG_HWIO_DW(QM_POST_STALL_TIMEOUT_CNT_URG_1, 0x27),
  ICBCFG_HWIO_DW(QM_POST_STALL_TIMEOUT_CNT_URG_2, 0x27),
  ICBCFG_HWIO_DW(QM_POST_STALL_TIMEOUT_CNT_URG_3, 0x27),
  ICBCFG_HWIO_DW(QM_POST_STALL_WDW_OVERLAP_CNTL, 0x1),
  ICBCFG_HWIO_DW(QM_SMMU_INV_PRE_STALL_TIMEOUT_CNT_URG_0, 0x780),
  ICBCFG_HWIO_DW(QM_SMMU_INV_PRE_STALL_TIMEOUT_CNT_URG_1, 0x300),
  ICBCFG_HWIO_DW(QM_SMMU_INV_PRE_STALL_TIMEOUT_CNT_URG_2, 0x300),
  ICBCFG_HWIO_DW(QM_SMMU_INV_PRE_STALL_TIMEOUT_CNT_URG_3, 0x300),
  ICBCFG_HWIO_DW(QM_SMMU_INV_POST_STALL_TIMEOUT_CNT_URG_0, 0x0),
  ICBCFG_HWIO_DW(QM_SMMU_INV_POST_STALL_TIMEOUT_CNT_URG_1, 0x0),
  ICBCFG_HWIO_DW(QM_SMMU_INV_POST_STALL_TIMEOUT_CNT_URG_2, 0x0),
  ICBCFG_HWIO_DW(QM_SMMU_INV_POST_STALL_TIMEOUT_CNT_URG_3, 0x0),
  ICBCFG_HWIO_DW(QM_SMMU_INV_POST_STALL_WDW_OVERLAP_CNTL, 0x1),

  /* SAFE client overrides */
  ICBCFG_HWIO_DW(QM_DSP_SAFE_MASK_CNTRL, 0x3),
  ICBCFG_HWIO_DW(QM_SAFE_OVERRIDE_VALUE, 0x8),
  ICBCFG_HWIO_DW(QM_SAFE_OVERRIDE_EN, 0x8),

  ICBCFG_HWIOI_DW(QM_THROTTLE_LEVEL_QOS_n, 7, 0x7FC),
  ICBCFG_HWIO_DW(QM_THROTTLE_LEVEL_SU_CFG, 0x7F),
  ICBCFG_HWIO_DW(QM_CLNT_8_DANGER_AGGR_CNTRL, 0x3), //change 
  ICBCFG_HWIO_DW(QM_CLNT_8_DANGER_AGGR_MODEM_CNTRL, 0x0), //change 
  ICBCFG_HWIOI_DW(QM_CLNT_8_THROTTLE_LEVEL_QOS_n, 1, 0xEE000001),
  ICBCFG_HWIOI_DW(QM_CLNT_8_THROTTLE_LEVEL_QOS_n, 2, 0xEE000002),
  ICBCFG_HWIOI_DW(QM_CLNT_8_THROTTLE_LEVEL_QOS_n, 3, 0xEE000003),
  ICBCFG_HWIOI_DW(QM_CLNT_8_THROTTLE_LEVEL_QOS_n, 7, 0xAA000000), //change 
  ICBCFG_HWIO_DW(QM_CLNT_8_THROTTLE_LEVEL_OUTPUT_EN, 0x3),
  
  ICBCFG_HWIO_DW(QM_CLNT_9_DANGER_AGGR_CNTRL, 0x3), //change 
  ICBCFG_HWIO_DW(QM_CLNT_9_DANGER_AGGR_MODEM_CNTRL, 0x0), //change 
  ICBCFG_HWIOI_DW(QM_CLNT_9_THROTTLE_LEVEL_QOS_n, 1, 0xEE000001),
  ICBCFG_HWIOI_DW(QM_CLNT_9_THROTTLE_LEVEL_QOS_n, 2, 0xEE000002),
  ICBCFG_HWIOI_DW(QM_CLNT_9_THROTTLE_LEVEL_QOS_n, 3, 0xEE000003),
  ICBCFG_HWIOI_DW(QM_CLNT_9_THROTTLE_LEVEL_QOS_n, 4, 0xAA000000), //change
  ICBCFG_HWIOI_DW(QM_CLNT_9_THROTTLE_LEVEL_QOS_n, 7, 0xAA000000), //change
  ICBCFG_HWIO_DW(QM_CLNT_9_THROTTLE_LEVEL_OUTPUT_EN, 0x1),
  
  ICBCFG_HWIOI_DW(QM_CLNT_10_THROTTLE_LEVEL_QOS_n, 1, 0xEE000001),
  ICBCFG_HWIOI_DW(QM_CLNT_10_THROTTLE_LEVEL_QOS_n, 2, 0xEE000002),
  ICBCFG_HWIOI_DW(QM_CLNT_10_THROTTLE_LEVEL_QOS_n, 3, 0xEE000003),
  ICBCFG_HWIOI_DW(QM_CLNT_10_THROTTLE_LEVEL_QOS_n, 7, 0xAA000000),
  ICBCFG_HWIO_DW(QM_CLNT_10_THROTTLE_LEVEL_OUTPUT_EN, 0x3),
  
  ICBCFG_HWIO_DW(QM_DSP_DANGER_AGGR_MODEM_CNTRL, 0x0), //change
  ICBCFG_HWIO_DW(QM_DSP_DANGER_AGGR_CNTRL, 0x3),//change
  ICBCFG_HWIO_DW(QM_DSP_SYSTEM_DANGER_OUTPUT_EN, 0x1), //change
  ICBCFG_HWIO_DW(QM_DSP_PRIORITY_MODE_SEL, 0x1),
  ICBCFG_HWIO_DW(QM_THROTTLE_LEVEL_LEGACY_SELECT, 0x0),
  ICBCFG_HWIO_DW(QM_DSP_SYSTEM_DANGER_AGGR_MODEM_CNTRL, 0x0),
  ICBCFG_HWIOF_READ_DW(BIMC_DDR_CH0_CLK_PERIOD,PERIOD),
  ICBCFG_HWIOF_WRITE_DW(QM_PERIOD_BUS_CFG,PERIOD_BUS_SW),
  ICBCFG_HWIOF_DW(QM_PERIOD_BUS_CFG, PERIOD_BUS_LOAD_SW, 0x1),
  ICBCFG_HWIOF_DW(QM_PERIOD_BUS_CFG, PERIOD_BUS_SW_OVERRIDE, 0x0),
  ICBCFG_HWIOI_DW(QOS_FREQ_BAND_BNDRY_n, 0, 0x97b),
  ICBCFG_HWIOI_DW(QOS_FREQ_BAND_BNDRY_n, 1,0x0),
  ICBCFG_HWIOI_DW(QOS_FREQ_BAND_BNDRY_n, 2,0x0),
  
  
  ICBCFG_HWIO_DW(QM_AGGR_SAFE_OVERRIDE_CNTRL, 0x1),
  ICBCFG_HWIO_DW(QM_AGGR_SAFE_TL_V2_OVERRIDE_CNTRL, 0x0),
  ICBCFG_HWIO_DW(QM_DANGER_SAFE_CNTRL,0x1),
  
  
  /* AP throttles and shapers */
  ICBCFG_HWIOF_DW(APSS_THROTTLE_THROTTLE_0_CGC_CNTRL, THROTTLE_CGC_EN, 0x1),
  ICBCFG_HWIOF_DW(APSS_THROTTLE_THROTTLE_0_GRANT_PERIOD, GRANT_PERIOD, 0x3e8),
  ICBCFG_HWIO_DW(APSS_THROTTLE_THROTTLE_0_THRESHOLD_03, 0xFFFF),
  ICBCFG_HWIO_DW(APSS_THROTTLE_THROTTLE_0_THRESHOLD_02, 0xFFFF0064),
  ICBCFG_HWIO_DW(APSS_THROTTLE_THROTTLE_0_THRESHOLD_01, 0x0064FFFF),
  ICBCFG_HWIO_DW(APSS_THROTTLE_THROTTLE_0_THRESHOLD_00, 0xFFFFFFFF),
  ICBCFG_HWIOF_DW(APSS_THROTTLE_THROTTLE_0_PEAK_ACCUM_CREDIT, PEAK_ACCUM_CREDIT, 0x100),
  ICBCFG_HWIO_DW(APSS_THROTTLE_THROTTLE_0_CNTRL, 0x00000E01),

  /* CDSP throttle and shaper */
  ICBCFG_HWIOF_DW(CDSP_THROTTLE_THROTTLE_0_CGC_CNTRL, THROTTLE_CGC_EN, 0x1),
  ICBCFG_HWIOF_DW(CDSP_THROTTLE_THROTTLE_0_GRANT_PERIOD, GRANT_PERIOD, 0x3e8),
  ICBCFG_HWIO_DW(CDSP_THROTTLE_THROTTLE_0_THRESHOLD_03, 0xFFFF),
  ICBCFG_HWIO_DW(CDSP_THROTTLE_THROTTLE_0_THRESHOLD_02, 0xFFFF0064),
  ICBCFG_HWIO_DW(CDSP_THROTTLE_THROTTLE_0_THRESHOLD_01, 0xFFFFFFFF),
  ICBCFG_HWIO_DW(CDSP_THROTTLE_THROTTLE_0_THRESHOLD_00, 0xFFFFFFFF),
  ICBCFG_HWIOF_DW(CDSP_THROTTLE_THROTTLE_0_PEAK_ACCUM_CREDIT, PEAK_ACCUM_CREDIT, 0x100),
  ICBCFG_HWIO_DW(CDSP_THROTTLE_THROTTLE_0_CNTRL, 0x00000E01),
  
    /* GPU throttle and shaper */
  ICBCFG_HWIOF_DW(GPU_THROTTLE_THROTTLE_0_CGC_CNTRL, THROTTLE_CGC_EN, 0x1),
  ICBCFG_HWIOF_DW(GPU_THROTTLE_THROTTLE_0_GRANT_PERIOD, GRANT_PERIOD, 0x3e8),
  ICBCFG_HWIO_DW(GPU_THROTTLE_THROTTLE_0_THRESHOLD_03, 0xFFFF),
  ICBCFG_HWIO_DW(GPU_THROTTLE_THROTTLE_0_THRESHOLD_02, 0xFFFF0064),
  ICBCFG_HWIO_DW(GPU_THROTTLE_THROTTLE_0_THRESHOLD_01, 0xFFFFFFFF),
  ICBCFG_HWIO_DW(GPU_THROTTLE_THROTTLE_0_THRESHOLD_00, 0xFFFFFFFF),
  ICBCFG_HWIOF_DW(GPU_THROTTLE_THROTTLE_0_PEAK_ACCUM_CREDIT, PEAK_ACCUM_CREDIT, 0x100),
  ICBCFG_HWIO_DW(GPU_THROTTLE_THROTTLE_0_CNTRL, 0x00000E01),

};

icbcfg_prop_type icbcfg_boot_prop_v1 = 
{
    /* Length of the config  data array */
    ARRAY_SIZE(icbcfg_boot_data_v1),
    /* Pointer to config data array */ 
    icbcfg_boot_data_v1                                    
};

icbcfg_data_type icbcfg_boot_post_data_v1[] = 
{
    //ICBCFG_HWIOF_DW(GCC_SYS_NOC_AHB_CFG_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_SYS_NOC_SF_TCU_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_VIDEO_AHB_CBCR , HW_CTL,0x1),
   // ICBCFG_HWIOF_DW(GCC_CAMERA_AHB_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_DISP_AHB_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_QMIP_VIDEO_VCODEC_AHB_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_QMIP_CAMERA_NRT_AHB_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_QMIP_DISP_AHB_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_QMIP_CAMERA_RT_AHB_CBCR , HW_CTL,0x1),
   // ICBCFG_HWIOF_DW(GCC_QDSS_CFG_AHB_CBCR , HW_CTL,0x1),//check
    //ICBCFG_HWIOF_DW(GCC_AHB2PHY_CSI_CBCR , HW_CTL,0x1),//check
    //ICBCFG_HWIOF_DW(GCC_AHB2PHY_USB_CBCR , HW_CTL,0x1),//check
    //ICBCFG_HWIOF_DW(GCC_QUPV3_WRAP_0_S_AHB_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_PDM_AHB_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_PRNG_AHB_CBCR , HW_CTL,0x1),
   // ICBCFG_HWIOF_DW(GCC_TCSR_AHB_CBCR , HW_CTL,0x1),//check
   // ICBCFG_HWIOF_DW(GCC_BOOT_ROM_AHB_CBCR , HW_CTL,0x1),//check
    ICBCFG_HWIOF_DW(GCC_SEC_CTRL_AHB_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_CE1_AHB_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_BIMC_CFG_AHB_CBCR , HW_CTL,0x1),
   // ICBCFG_HWIOF_DW(GCC_DDRSS_CFG_AHB_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_TURING_CFG_AHB_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_QMIP_TURING_CFG_AHB_CBCR , HW_CTL,0x1),
   // ICBCFG_HWIOF_DW(GCC_QMIP_CPUSS_CFG_AHB_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_RBCPR_CX_AHB_CBCR , HW_CTL,0x1),
    ICBCFG_HWIOF_DW(GCC_RBCPR_MX_AHB_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_IPA_AHB_CBCR , HW_CTL,0x1), //becuase IPA is power collapsible and hence ODSC was causing hung in case of powere collapse and noc error comping at same time 
    ICBCFG_HWIOF_DW(GCC_VS_CTRL_AHB_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_MSS_CFG_AHB_CBCR , HW_CTL,0x1), //crash in TZ modem pil sequence
    //ICBCFG_HWIOF_DW(GCC_GPU_CFG_AHB_CBCR , HW_CTL,0x1),
   // ICBCFG_HWIOF_DW(GCC_QMIP_GPU_CFG_AHB_CBCR , HW_CTL,0x1),
   // ICBCFG_HWIOF_DW(GCC_QUPV3_WRAP_1_S_AHB_CBCR , HW_CTL,0x1),
    //ICBCFG_HWIOF_DW(GCC_LPASS_SWAY_CBCR , HW_CTL,0x1),
   // ICBCFG_HWIOF_DW(GCC_UFS_PHY_AHB_CBCR , HW_CTL,0x1),//check
   
   //BIMC Priority settings 
   ICBCFG_HWIO_DW(BIMC_M_APP_MPORT_PRIORITYLVL_OVERRIDE, 0x00000001),
   ICBCFG_HWIO_DW(BIMC_M_GPU_MPORT_PRIORITYLVL_OVERRIDE, 0x00000001),
   ICBCFG_HWIO_DW(BIMC_M_TCU_MPORT_PRIORITYLVL_OVERRIDE, 0x00000601),
   ICBCFG_HWIO_DW(BIMC_M_MDSP_MPORT_PRIORITYLVL_OVERRIDE, 0x00000701),
};

icbcfg_prop_type icbcfg_boot_post_prop_v1 = 
{
    /* Length of the config  data array */
    ARRAY_SIZE(icbcfg_boot_post_data_v1),
    /* Pointer to config data array */ 
    icbcfg_boot_post_data_v1                                    
};


/* DDR map information. */
icbcfg_mem_region_type map_ddr_regions[1] =
{
  { 0x20000000ULL, 0x400000000ULL },
};

uint32 channel_map[1] = { SLAVE_DDR_CH0};

HAL_bimc_InfoType bimc_hal_info =
{
  (uint8_t *)BIMC_BASE, /* Base address */
  19200,                /* QoS frequency */
  {
    0,
    0,
    0,
    0,
    0,
    0,
    4, /**< Number of segments for address decode. */
  }
};

/* Make sure the config region is always prohibited when "resetting" */
HAL_bimc_SlaveSegmentType safe_reset_seg =
{
  true,
  0x00000000ULL,                 /* start of config region */
  0x20000000ULL,                 /* 512 MB */
  BIMC_SEGMENT_TYPE_SUBTRACTIVE,
  BIMC_INTERLEAVE_NONE,
};

/* L2 TCM unmapping */
icbcfg_segment_type unmap_Kamorta_segments[] =
{
  {
    0,
    {
      false,
    }
  },
};

icbcfg_l2_unmap_info_type l2_tcm_unmap =
{
  2,
  ARRAY_SIZE(unmap_Kamorta_segments),
  unmap_Kamorta_segments,
};

icbcfg_device_config_type Kamorta =
{
  /* Chip version information for this device data. */
  CHIPINFO_FAMILY_KAMORTA,  /**< Chip family */
  false,                       /**< Exact match for version? */
  0x0,                         /**< Chip version */

  /* Device information. */
  &icbcfg_boot_prop_v1,        /**< ICB_Config_Init() prop data */
  ARRAY_SIZE(channel_map),     /**< Number of DDR channels */
  channel_map,                 /**< Map of array indicies to channel numbers */
  4,                           /**< Number of BRIC segments per slave */
  ARRAY_SIZE(map_ddr_regions), /**< Number of regions in the DDR map */
  map_ddr_regions,             /**< Array of mappable DDR regions */
  &bimc_hal_info,              /**< BIMC HAL info structure */
  &safe_reset_seg,             /**< The segment config to use while reseting segments */
  false,                       /**< Have we entered best effort mode? */
  &l2_tcm_unmap,               /**< L2 TCM unmap configuration */
  &icbcfg_boot_post_prop_v1,   /**< ICB_Config_PostInit() prop data */
};



/* Definitions list */
icbcfg_device_config_type *configs[] =
{
  &Kamorta,
};

/* Exported target definitions */
icbcfg_info_type icbcfg_info =
{
  ARRAY_SIZE(configs),
  configs,
};

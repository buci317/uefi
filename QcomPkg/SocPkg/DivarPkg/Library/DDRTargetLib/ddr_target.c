/**
 * @file ddr_target.c
 * @brief
 * Target specific DDR drivers.
 */
/*==============================================================================
                                EDIT HISTORY

================================================================================
when       who     what, where, why
--------   ---     -------------------------------------------------------------
03/27/17   din     Added voltage settings for VSEL_1 of ext buck
03/06/17   mrr     Added ext buck detection
02/25/17   din     Increased SL max freq to 1804Mhz
02/25/17   din     Reduced SL max freq to 1555MHz
02/22/17   din     Added ext buck voltage bump up & SL max freq to 1804Mhz
02/07/17   din     Increased SH max freq to 1296Mhz
02/07/17   din     Increased SH max freq to 768Mhz & Enabled training for SH
02/07/17   mrr     Added platform check to differentiate b/w SL & SH
09/14/16   qbz     optimized training restore from calling twice to once
06/16/16   qbz     added ddr_do_phy_training_DDI
07/28/15   rp      Added ddr_post_training function to support conditional loading of ddr training
07/20/15   tw      enable one time training
07/01/15   tw      added bimc remapper api call
06/20/14   tw      added ddr_pre_init api to capture any target specific 
                   workarounds that needs to be applied prior to ddr init
05/28/14   tw      cleaned up sbl <-> ddr driver dependencies around ddr training
                   implementation of cx\mx\cpr hash to force retraining
03/12/14   sr      Initial version.
================================================================================
                   Copyright 2014-2017 Qualcomm Technologies Incorporated
                              All Rights Reserved
                     Qualcomm Confidential and Proprietary
==============================================================================*/
/*==============================================================================
                                  INCLUDES
==============================================================================*/
#include "ddr_common.h"
#include "ddr_drivers.h"
#include "ddr_internal.h"
#include "ddr_sync.h"
#include "ddr_log.h"
#include "ddr_params.h"
#include "ddr_target.h"
#include "HAL_SNS_DDR.h"
#include "ddr_config.h"
#include "ClockBoot.h"
#include "icbcfg.h"
#include <stddef.h>
#include "ddr_external.h"
#include "pm_ldo.h"
#include "CoreVerify.h"
#include "cpr.h"
#include "crc.h"
#include "boot_extern_platforminfo_interface.h"
#include "boothw_target.h"
#include "busywait.h"
#include "boot_cache_mmu.h"
#include "pm_smps.h"
#include "pm_ldo.h"
#include "pm_resources_and_types.h"
#include "DDIPlatformInfo.h"
#include "ddr_hwio.h"
#include "pm_version.h"
#include "boot_build_component.h"
#include "boot_page_table_armv8.h"
#include "boot_error_if.h"
#include "I2cDevice.h"
#include "SpmiBus.h"

#define CLOCK_DEPENDENCY_ENABLED  1

#if defined(DSF_LPDDR3)
  #define TRAINING_ENABLED        FALSE
  #define ONE_TIME_TRAINING       FALSE
  #define DDR_MAX_FREQ            931200
  #define DDR_BOOT_UP_FREQ        200000
  //#define DDR_BOOT_UP_FREQ        768000
		 
#else // LPDDR4
  #define TRAINING_ENABLED        TRUE
  #define ONE_TIME_TRAINING       TRUE
  #define DDR_MAX_FREQ            2092800
  //#define DDR_BOOT_UP_FREQ        1353600
  #define DDR_BOOT_UP_FREQ        1555200
		 
#endif // defined(LPDDR3)

/*==============================================================================
                                  MACROS
==============================================================================*/
/* Macro for round-up division */
#define div_ceil(n, d)  (((n) + (d) - 1) / (d))

#define EIGHT_SEGMENT_MASK                           0xFF
#define FOUR_SEGMENT_MASK                            0xF

#define LPDDR_RAIL_PMIC_INDEX                         0
#define MSM_VERSION_MASK 							 (3<<25)

#define I2C_SLAVE_ADDR                               0x60
#define I2C_BUS_FREQ                                 400
#define TRANSFER_TIMEOUT_US                          2500
#define EXT_BUCK_ID_REG                              0x03
#define EXT_BUCK_SEL0_REG                            0x00
#define EXT_BUCK_SEL1_REG                            0x01
#define PM3003_ID                                    0xA8
#define MISC_LP4X_PRESENT                            0x0992
#define DRAX_MISC_SLAVE_ADDR                         0x2
#define EXT_BUCK_VDDQ                                0x83 // Set to 0.61875v 
#if !defined(DSF_LPDDR3)

#define MAC_TYPE	       0x3
#define MAC_VALUE          0x7
#define MAC_BIT_POSITION   0x8
#define JEDEC_MR_24        0x18
#define DDR_CS1			   0x2
#define DDR_CS0			   0x1
#endif

#define DDR_TYPE_OFFSET 0xb0b4
/*==============================================================================
                                  DATA
==============================================================================*/
/* DDR interface status, keeps track of active interfaces and their status */
extern ddr_interface_state ddr_status;

/* DDR Partition information */
ddr_size_partition ddr_size_partition_info;

extern ddr_info ddr_physical_size;
extern ddr_size_info ddr_system_size;

extern uint32 BIMC_MR_Read (DDR_CHANNEL channel, DDR_CHIPSELECT chip_select, uint32 MR_addr);
 
static railway_voter_t ebi_pin = NULL;
//static I2CDEV_HANDLE  handle = NULL;
/*==============================================================================
                                  FUNCTIONS
==============================================================================*/
extern pm_err_flag_type pm_comm_read_byte(uint32 slave_id, uint16 addr, uint8* data, uint8 priority);
#if !defined(DSF_LPDDR3)
void DRAM_ROW_HAMMER_CHECK(void);
extern uint32 BIMC_MR_Read (DDR_CHANNEL channel, DDR_CHIPSELECT chip_select, uint32 MR_addr);
#endif
/* ============================================================================
**  Function : ddr_get_ddr_type
** ============================================================================
*/
/*!
*   @brief
*   This function is called to get the type of DDR device.
*
*   @details
*   Gets the type of DDR.  Ex: LPDDR3,LPDDR4X etc from list of DDR_TYPE enum defs
*
*   @param
*   None
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval  None
*
*   @sa None
*/

DDR_TYPE ddr_get_ddr_type()
{
	return (DDR_TYPE)ddrsns_share_data->detected_ddr_device[0].device_type;
}


/* ============================================================================
**  Function : ddr_target_init
** ============================================================================
*/
/*!
*   @brief
*   This function is called at the end of ddr init to initialize any
*   target specific configurations
*
*   @details
*   Target specific configurations such as override of timing registers and
*   calling target specific init functions will be captured in this api
*
*   @param
*   None
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval  None
*
*   @sa None
*/

void ddr_target_init()
{
  #if CLOCK_DEPENDENCY_ENABLED
  //TODO : need to be removed once clock driver is up
  uint8 nNumLevel, i;
  ClockPlanType   *pClockPlan;
  #endif
  uint32 chip_plat_ver_info;
  uint8 data = 0xFF;
  uint32 bytes_read = 0xFFFFFFFF;
  uint32 err;

  char ddr_log_string[300];

  DalPlatformInfoPlatformType platform = DalPlatformInfo_Platform();
  
  /* The current function where target silicon flag is set is not called for deviceprogrammer
    Adding it in ddr_target_init.
    To-do: Clean it up so we don't have the check called twice */
  if (platform != DALPLATFORMINFO_TYPE_RUMI)
  {
    ddrsns_share_data->misc.target_silicon = 1;
  }
  
  if (ddrsns_share_data->misc.target_silicon == 1)
  {
    if (PcdGet32 (PcdBuildType) == SBL_BUILD_SBL)
    {
      int rail = rail_id("vddmx");
      CORE_VERIFY(rail!=RAIL_NOT_SUPPORTED_BY_RAILWAY);    
      ebi_pin = railway_create_voter(rail, RAILWAY_DDR_TRAINING_VOTER_ID);
      railway_corner_vote(ebi_pin, RAILWAY_NOMINAL);
      railway_transition_rails();
    
      err = pm_smps_sw_mode(LPDDR_RAIL_PMIC_INDEX, PM_SMPS_5, PM_SW_MODE_NPM); // VDDmx SMPS5 to PWM
      CORE_VERIFY(err == PM_ERR_FLAG__SUCCESS);
      err = pm_smps_sw_mode(LPDDR_RAIL_PMIC_INDEX, PM_SMPS_3, PM_SW_MODE_NPM); // CX SMPS3 to PWM
      CORE_VERIFY(err == PM_ERR_FLAG__SUCCESS); 
	  err = pm_ldo_volt_level(LPDDR_RAIL_PMIC_INDEX, PM_LDO_6, 600 * 1000, TRUE);  //VDDQ set to 0.6V.  Default is 0.624V
	  CORE_VERIFY(err == PM_ERR_FLAG__SUCCESS);
	  
	/* This PMIC call is made in order to know whether we have 3ph or 2ph config on the chip */
    /* if data == 0x1 then it is 2ph, if data ==0x2 then it is 3ph */
	err = SpmiBus_ReadLong (PMIC_A , 0, DDR_TYPE_OFFSET , &data , 1 , &bytes_read);  //2nd is priority & 4th is the byte to read
    if(err != PM_ERR_FLAG__SUCCESS)
    {

	  snprintf (ddr_log_string, 300, "pmic ddr detect failed ,pmic read from spmi 0x%x & no.of bytes read 0x%x" ,data, bytes_read);
  	  boot_log_message(ddr_log_string); 
	  ddr_abort();
    }
 
#if defined(DSF_LPDDR3)
	  err = pm_smps_volt_level(LPDDR_RAIL_PMIC_INDEX, PM_SMPS_8, 1200 * 1000, TRUE);  //VDD2 set to 1.2V for LP3.
      CORE_VERIFY(err == PM_ERR_FLAG__SUCCESS);
			  
#else // LPDDR4
		    /* if data is 1 then it is 2ph & we need to vote for vdd2 at S8A */
	if ( data == 1)
	{
      err = pm_smps_volt_level(LPDDR_RAIL_PMIC_INDEX, PM_SMPS_8, 1128 * 1000, TRUE);  //VDD2 set to 1.128V for LP4X.
      CORE_VERIFY(err == PM_ERR_FLAG__SUCCESS);	
	}	
#endif // defined(LPDDR3)

    }
  }
  
  chip_plat_ver_info =  HWIO_IN(TCSR_SOC_HW_VERSION);
  
  /* extract upper 16 bit and store it in platform field of ddr_misc */
  ddrsns_share_data->misc.platform_id  = chip_plat_ver_info >> 16 /*& 0xFFFF0000*/ ;
  
  /* extract lower 16 bits and store it in version field of ddr_misc */
  ddrsns_share_data->misc.chip_version  = chip_plat_ver_info & 0x0000FFFF ;  
  
  /* Extract the MSM_PKG_TYPE from QFPROM register */
  ddrsns_share_data->misc.package_type = HWIO_INF(FEATURE_CONFIG9 , MSM_PKG_TYPE);

  #if CLOCK_DEPENDENCY_ENABLED
  //TODO : need to be removed once clock driver is up
  Clock_BIMCQuery(CLOCK_RESOURCE_QUERY_NUM_PERF_LEVELS,&nNumLevel);
  CORE_VERIFY((DALSYS_Malloc(nNumLevel * sizeof(ClockPlanType), (void **)&pClockPlan) == DAL_SUCCESS));

  if ( pClockPlan == NULL )
  {
    return;
  }
  Clock_BIMCQuery(CLOCK_RESOURCE_QUERY_ALL_FREQ_KHZ,pClockPlan);
  
  for(i=0;i<nNumLevel;i++)
  {
    ddrsns_share_data->misc.clock_plan[i].clk_freq_in_khz  = pClockPlan[i].nFreqKHz;
    ddrsns_share_data->misc.clock_plan[i].clk_mode         = pClockPlan[i].eMode;
  }
  ddrsns_share_data->misc.max_ddr_frequency = DDR_MAX_FREQ;
  ddrsns_share_data->misc.misc_cfg[0] = 1;
  
  DALSYS_Free(pClockPlan);
  #endif
  ddrsns_share_data->misc.bank_hashing_en = 1;
ddrsns_share_data->extended_cdt_runtime.periodic_training_enable = 1; 
if (PcdGet32 (PcdBuildType) == SBL_BUILD_DDRDEBUGIMAGE)
{
  ddrsns_share_data->extended_cdt_runtime.periodic_training_enable = 0;
}

}

/* ============================================================================
**  Function : ddr_pre_init
** ============================================================================
*/
/*!
*   @brief
*   This function is called before ddr is initialized. It will take care of any
*   pre initialization workarounds.
*
*   @details
*   This function is called before ddr is initialized. It will take care of any
*   pre initialization workarounds.
*
*   @param
*   boolean -
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval  None
*
*   @sa None
*/
boolean ddr_pre_init()
{
  return TRUE;
}


/* ============================================================================
**  Function : ddr_post_init
** ============================================================================
*/
/*!
*   @brief
*   This function is called after ddr is initialized. It will take care of any
*   post initialization activities such as ddr training.
*
*   @details
*   This function is called after ddr is initialized. It will take care of any
*   post initialization activities such as ddr training.
*
*   @param
*   boolean -
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval  None
*
*   @sa None
*/
boolean ddr_post_init()
{
  char ddr_log_string[50];
  snprintf (ddr_log_string, 50, "DSF version = %d.%d, DSF RPM version = %d.%d", 
            ((ddrsns_share_data->version) >> 16),((ddrsns_share_data->version) & 0x0000FFFF),
             ((ddrsns_share_data->rpm_version) >> 16),((ddrsns_share_data->rpm_version) & 0x0000FFFF));
  boot_log_message(ddr_log_string);
  
  snprintf (ddr_log_string, 50, "Manufacturer ID = %d, Device Type = %d", 
            ddrsns_share_data->detected_ddr_device[0].manufacture_name,ddrsns_share_data->detected_ddr_device[0].device_type);
  boot_log_message(ddr_log_string); 
  
  snprintf (ddr_log_string, 50, "Rank 0 size = %d MB, Rank 1 size = %d MB", 
            (ddrsns_share_data->ddr_size_info.ddr0_cs0_mb + ddrsns_share_data->ddr_size_info.ddr1_cs0_mb),
			(ddrsns_share_data->ddr_size_info.ddr0_cs1_mb + ddrsns_share_data->ddr_size_info.ddr1_cs1_mb));
  boot_log_message(ddr_log_string);
  #if CLOCK_DEPENDENCY_ENABLED
  //TODO : need to be removed once clock driver is up
  snprintf (ddr_log_string, 50, "Max Frequency = %d MHz", 
            (ddrsns_share_data->misc.clock_plan[ddrsns_share_data->misc.ddr_num_clock_levels-1].clk_freq_in_khz)/1000);
  boot_log_message(ddr_log_string);  
  #endif
  if(ddrsns_share_data->misc.target_silicon == 1)
  {
    if (PcdGet32 (PcdBuildType) == SBL_BUILD_SBL)
    {
      railway_corner_vote(ebi_pin, RAILWAY_NO_REQUEST);
      railway_transition_rails();
    }
  }
  /* ddr_struct_cookie is added, to prevent the memset of ddr_struct to 0 during warm reset*/
  ddrsns_share_data->misc.ddr_struct_cookie = DDR_STRUCT_COOKIE;
#if !defined(DSF_LPDDR3)  
  DRAM_ROW_HAMMER_CHECK();
#endif  
  return TRUE;
}

/* ============================================================================
**  Function : ddr_pre_clock_switch
** ============================================================================
*/
/*!
*   @brief
*   This function is called right before clock switching occures.
*   The function will configure the ddr such that no data loss will occur
*
*   @details
*   DDR will be stalled and new timing parameter is loaded into shadow.
*   Depending on bumping up or stepping down clock speed, we will load the
*   shadow register value to actual registers before or after clock switch
*   has occurred.
*
*   @param curr_clk   -   [IN] the current clock speed
*   @param new_clk    -  [IN] the clock speed we are switching to
*   @param new_clk    -  [IN] interface to switch clock for
*
*   @par Dependencies
*
*
*   @par Side Effects
*   None
*
*   @retval  None
*
*   @sa None
*/

void ddr_pre_clock_switch(uint32 curr_clk, uint32 new_clk , SDRAM_INTERFACE interface_name)
{
     HAL_DDR_Pre_Clock_Switch(ddrsns_share_data, (DDR_CHANNEL)interface_name, curr_clk, new_clk);
} /* ddr_pre_clock_switch */


/* ============================================================================
**  Function : ddr_clock_switch
** ============================================================================
*/
/*!
*   @brief
*   This function is called right after pre clock switching function.
*   The function will actually do the real clock switch
*
*   @details
*   DDR will be stalled and new timing parameter is loaded into shadow.
*   Depending on bumping up or stepping down clock speed, we will load the
*   shadow register value to actual registers before or after clock switch
*   has occurred.
*
*   @param curr_clk   -   [IN] the current clock speed
*   @param new_clk    -  [IN] the clock speed we are switching to
*   @param new_clk    -  [IN] interface to switch clock for
*
*   @par Dependencies
*
*
*   @par Side Effects
*   None
*
*   @retval  None
*
*   @sa None
*/

void ddr_clock_switch(uint32 curr_clk, uint32 new_clk , SDRAM_INTERFACE interface_name)
{
    HAL_DDR_Clock_Switch(ddrsns_share_data, (DDR_CHANNEL)interface_name, curr_clk, new_clk);
} /* ddr_clock_switch */


/* ============================================================================
**  Function : ddr_post_clock_switch
** ============================================================================
*/
/*!
*   @brief
*   This function is called right after clock switching occurs.
*   The function will configure the ddr such that no data loss will occur
*
*   @details
*   DDR will be unstalled.
*   Depending on bumping up or stepping down clock speed, we will load the
*   shadow register value to actual registers before or after clock switch
*   has occurred.
*
*   @param curr_clk          -  [IN] the current clock speed
*   @param new_clk           -  [IN] the clock speed we are switching to
*   @param interface_name    -  [IN] interface to switch clock for
*
*   @par Dependencies
*   This code has to be on IRAM because ddr is unavailable during clock switching
*
*   @par Side Effects
*   None
*
*   @retval  None
*
*   @sa None
*/

void ddr_post_clock_switch(uint32 curr_clk, uint32 new_clk, SDRAM_INTERFACE interface_name)
{
     HAL_DDR_Post_Clock_Switch(ddrsns_share_data, (DDR_CHANNEL)interface_name , curr_clk, new_clk);
} /* ddr_post_clock_switch */

/* ============================================================================
**  Function : ddr_pre_vddmx_switch
** ============================================================================
*/
/*!
*   @brief
*   This function is called right before voltage switch occurs.
*
*   @param vddmx_microvolts - vddmx voltage in microvolts
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval None
*
*   @sa None
*/

void ddr_pre_vddmx_switch(uint32 vddmx_microvolts)
{
  /* Stepping Down in VDDCX voltage */
  ddr_status.vddmx_voltage = vddmx_microvolts;
} /* ddr_pre_vddmx_switch */

/* ============================================================================
**  Function : ddr_post_vddmx_switch
** ============================================================================
*/
/*!
*   @brief
*   This function is called right after voltage switch occurs.
*
*   @param vddmx_microvolts - vddmx voltage in microvolts
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval None
*
*   @sa None
*/

void ddr_post_vddmx_switch(uint32 vddmx_microvolts)
{

} /* ddr_post_vddmx_switch */

/* ============================================================================
**  Function : ddr_pre_vddcx_switch
** ============================================================================
*/
/*!
*   @brief
*   This function is called right before vddcx switch.
*
*   @param settings - contains the VDDCX voltage level we just switched to
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval None
*
*   @sa None
*/
void ddr_pre_vddcx_switch(uint32 vddcx_microvolts)
{
} /* ddr_pre_vddcx_switch */

/* ============================================================================
**  Function : ddr_post_vddcx_switch
** ============================================================================
*/
/*!
*   @brief
*   This function is called right after VDDCX is switched
*
*   @param none
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval None
*
*   @sa None
*/

void ddr_post_vddcx_switch(uint32 vddcx_microvolts)
{
} /* ddr_post_vddcx_switch */

/* ============================================================================
**  Function : ddr_pre_xo_shutdown
** ============================================================================
*/
/**
*   @brief
*   Called right before XO shutdown. Puts DDR into self refresh mode and
*   disables CDC and I/O calibration.
*
*   @param[in]  clk_speed    Current clock speed
*
*   @return
*   None
*
*   @dependencies
*   None
*
*   @sideeffects
*   None
*
*   @sa
*   ddr_post_xo_shutdown
*/

void ddr_pre_xo_shutdown(uint32 clk_speed)
{
  ddr_enter_self_refresh_all(clk_speed);
} /* ddr_pre_xo_shutdown */

/* ============================================================================
**  Function : ddr_post_xo_shutdown
** ============================================================================
*/
/**
*   @brief
*   Called right after XO wakeup. Takes DDR out of self refresh mode and enables
*   CDC and I/O calibration.
*
*   @param[in]  clk_speed    Current clock speed
*
*   @return
*   None
*
*   @dependencies
*   None
*
*   @sideeffects
*   None
*
*   @sa
*   ddr_pre_xo_shutdown
*/

void ddr_post_xo_shutdown(uint32 clk_speed)
{
  ddr_exit_self_refresh_all(clk_speed);

} /* ddr_post_xo_shutdown */

/* ============================================================================
**  Function : ddr_check_partition
** ============================================================================
*/
/*!
*   @brief
*   A helper function for ddr_dmm_partition to check the given interface and partition
*   whether we can put into dpd or full\partial self refresh
*
*   @details
*   Given the retention and active state, put the corresponding ddr interface
*   into self refresh, or deep power down when possible
*
*   Truth table for active and retention state:
*                        Active State:0         |      Active_state:1
*   Retention_state:0    self refresh/dpd       |      Invalid config, assume to be
*                                               |      Active retention
*   Retention_state:1    self refresh retention |      Active Retention
*
*   @param interface_name   -  [IN] the interface to check for
*   @param chip_sel         -  [IN] the chip select on the interface to check for
*   @param retention_state  -  [IN] the retention state for the partitions given
*   @param active_state     -  [IN] the active state for the partitions given
*   @param num_partitions   -  [IN] the number of partitions on this interface
*
*   @par Dependencies
*   None
*
*   @par Side Effects
*   None
*
*   @retval
*   None
*
*   @sa None
*/
void ddr_check_partition(DDR_CHANNEL interface_name, SDRAM_CHIPSELECT chip_sel, uint32 retention_state, uint32 active_state, uint8 num_partitions)
{

} /* ddr_check_partition */

/* ============================================================================
**  Function : ddr_dmm_partition
** ============================================================================
*/
/*!
*   @brief
*   Given the retention and active state, put the corresponding ddr interface
*   into self refresh, or deep power down when possible
*
*   @details
*   Given the retention and active state, put the corresponding ddr interface
*   into self refresh, or deep power down when possible
*
*   Truth table for active and retention state:
*                        Active State:0         |      Active_state:1
*   Retention_state:0    self refresh/dpd       |      Invalid config, assume to be
*                                               |      Active retention
*   Retention_state:1    self refresh retention |      Active Retention
*
*   @param retention_state  -  [IN] the retention state for the partitions given
*   @param active_state     -  [IN] the active state for the partitions given
*
*   @par Dependencies
*   Caller of this API has to take care not to put ddr interface that is in use
*   into self refresh or deep power down.
*
*   @par Side Effects
*   None
*
*   @retval
*  None
*
*   @sa None
*/

void ddr_dmm_partition(uint32 retention_state, uint32 active_state)
{
}
/* =============================================================================
**  Function : ddr_params_is_training_required
** =============================================================================
*/
/**
*   @brief
*   Indicate whether DDR parameter training is required or not. Training is
*   required if and only if DDR itself (e.g. PCDDR3) requires parameter training
*   and DDR parameter partition is invalid. LPDDR3 will always require training syncronization
*   to be done between rpm and sbl
*
*   @param  None
*
*   @retval  TRUE   Training required
*   @retval  FALSE  Training not required
*
*   @dependencies
*   None
*
*   @sideeffects
*   None
*
*   @sa
*   None
*/
boolean ddr_params_is_training_required( void )
{
  DalPlatformInfoPlatformType platform = DalPlatformInfo_Platform();
  if (platform != DALPLATFORMINFO_TYPE_RUMI)
  {
    ddrsns_share_data->misc.target_silicon = 1;
    return TRAINING_ENABLED;
  }
  else
    return FALSE;
} /* ddr_params_is_training_required */


/* ============================================================================
**  Function : ddr_is_training_required
** ============================================================================
*/
/*!
*   @brief
*   This function will parse the crc hash and determine if training is required
*   based on serial number, mx\cx\rbcpr hash
*
*   @details
*   This function will parse the crc hash and determine if training is required
*   based on serial number, mx\cx\rbcpr hash
*
*   @param
*   None
*
*   @par Dependencies
*
*   @par Side Effects
*   None
*
*   @retval  boolean - Training required/Not required
*
*   @sa None
*/
boolean ddr_is_training_required(void)
{
  uint32 serial_number;
  uint32 check_sum = 0;

  
  /* cx/mx/vdda hash variables */
  uint32 combined_checksum = cpr_cx_mx_settings_checksum();

  /* compare checksum for training data in our partition with DDR_STRUCT to see if training is required */
  serial_number = BOOT_HWIO_IN(SERIAL_NUM , 0);

  ddr_printf ( DDR_NORMAL, "DDR: The serial number is %d", serial_number);

  /* combine serial number with voltage checksum for a new seed */
  combined_checksum = serial_number ^ combined_checksum;

  check_sum = ddr_get_training_checksum(combined_checksum);

  ddr_printf (DDR_NORMAL, "DDR: Checksum on flash is %d", ddrsns_share_data->flash_params.checksum);
  ddr_printf (DDR_NORMAL, "DDR: Recomputed checksum is %d", check_sum);

  if (ddrsns_share_data->flash_params.checksum  != check_sum)
  {
    ddr_printf (DDR_NORMAL, "DDR: Training is required");

    return TRUE;
  }

  ddr_printf (DDR_NORMAL, "DDR: Training is not required");
  return FALSE;
} /* ddr_is_training_required */

/* =============================================================================
**  Function : ddr_set_bootup_freq
** =============================================================================
*/
/**
*   @brief
*   Set the boot up frequency
*
*   @param  None
*
*   @retval  None
*
*   @dependencies
*   None
*
*   @sideeffects
*   None
*
*   @sa
*   None
*/
void ddr_set_bootup_freq( void )
{
    char ddr_log_string[50];
    uint32 ddr_boot_up_freq = DDR_BOOT_UP_FREQ;
	
	uint32 ddr_max_num_levels_freq = ddrsns_share_data->misc.clock_plan[ddrsns_share_data->misc.ddr_num_clock_levels-1].clk_freq_in_khz;
	
	if(ddr_max_num_levels_freq < ddr_boot_up_freq)
	{
	    Clock_SetBIMCSpeed(ddr_max_num_levels_freq); 
		snprintf (ddr_log_string, 50, "Bootup frequency set to sw_override frequency %u", ddr_max_num_levels_freq);
	}
	else
	{
        Clock_SetBIMCSpeed(ddr_boot_up_freq); 
		snprintf (ddr_log_string, 50, "Bootup frequency set to %u", ddr_boot_up_freq);
	}
	boot_log_message(ddr_log_string);
} /* ddr_set_bootup_freq */

/* =============================================================================
**  Function : ddr_do_phy_training_init
** =============================================================================
*/
/**
*   @brief
*   Indicates that PHY training needs to be done in SBL1.
*
*   @param  None
*
*   @retval  None
*
*   @dependencies
*   None
*
*   @sideeffects
*   None
*
*   @sa
*   None
*/
void ddr_do_phy_training_init( void )
{
    ddr_printf (DDR_NORMAL, "DDR: Start of HAL DDR Boot Training");
    HAL_DDR_Boot_Training_Init(ddrsns_share_data, DDR_CH0, DDR_CS_BOTH);	
	ddr_set_bootup_freq(); 
	ddr_printf (DDR_NORMAL, "DDR: End of HAL DDR Boot Training");
} /* ddr_do_phy_training */

/* =============================================================================
**  Function : ddr_do_phy_training_restore
** =============================================================================
*/
/**
*   @brief
*   Restore training data results, if phy training is already done
*
*   @param  None
*
*   @retval  TRUE   Training required
*   @retval  FALSE  Training not required
*
*   @dependencies
*   None
*
*   @sideeffects
*   None
*
*   @sa
*   None
*/
boolean ddr_do_phy_training_restore( void )
{

#if ONE_TIME_TRAINING
  boolean training_restore = FALSE;
  /* Boot training */
  if((ddr_is_training_required() == TRUE)||
				((training_restore=HAL_DDR_Boot_Training_Restore(ddrsns_share_data, DDR_CH0, DDR_CS_BOTH)) == FALSE))
#endif
  {
    /* training data corrupted, memclr training data to force a retraining */
    memset(&ddrsns_share_data->flash_params, 0x0, sizeof(struct ddr_params_partition));

    return TRUE;

  }
#if ONE_TIME_TRAINING
  else if(training_restore == TRUE){
	ddr_printf (DDR_NORMAL, "DDR: DDR training mode check failed");
	ddr_set_bootup_freq();
      
	return FALSE;
  }

  else {
     return FALSE;
  }
#endif

} /* ddr_do_phy_training */

/* =============================================================================
**  Function : ddr_post_training
** =============================================================================
*/
/**
*   @brief
*   This function is called after ddr training. It will take care of all post
*   training activities such as computing checksum over training data.
*
*   @param  None
*
*   @retval  TRUE If one time training is enabled
*   @retval  FALSE If one time training is disabled
*
*   @dependencies
*   None
*
*   @sideeffects
*   None
*
*   @sa
*   None
*/
boolean ddr_post_training(void)
{
  uint32 serial_number;
  uint32 combined_checksum = cpr_cx_mx_settings_checksum();
  
  serial_number = BOOT_HWIO_IN(SERIAL_NUM , 0);

  /* combine serial number with voltage checksum for a new seed */
  combined_checksum = serial_number ^ combined_checksum;

  /* update training data checksum */
  ddr_set_training_checksum(combined_checksum);

  /* update training data and log size */
  ddrsns_share_data->flash_params.training_data_size = sizeof(ddrsns_share_data->flash_params.training_data);
  ddrsns_share_data->flash_params.training_log_size = ddr_external_get_training_log_size();

  return ONE_TIME_TRAINING;
}

/*===========================================================================

**  Function :  ddr_post_setup

** ==========================================================================
*/
/*!
*
* @brief
*    Function which gets executed after DDR setup operations are complete
*
* @par Dependencies
*   None
*
* @retval.
*    None
* @par Side Effects
*   None
*/

void ddr_post_setup()
{
  /* DDR-Frequency level enablement */
#if defined(DSF_LPDDR3)
  Clock_SetDDRMinMax( 1 , 7 );
  //Clock_SetBIMCSpeed (200000);
		
#else // LPDDR4
  Clock_SetDDRMinMax( 1 , 11 );
  //Clock_SetBIMCSpeed (768000);

		
#endif // defined(LPDDR3)
}

/*  Remapper Table 
    This table and code will need to be updated based on newer DDR configurations 
*/
RemapperTable RemapTable[] =
{
/* remapping configurations */
  
/*             SCMO_CS0  SCMO_CS1                 rank_detected  cs0_size cs1_size cs0_remap_size cs1_remap_size  bimc_remapper_cs0 bimc_remapper_cs1 */
/* 1GB Single Rank    { 0x0   N/A         } */    {DDR_CS0,       0x400,  0x0,     0x400,          0x0,           0x40000000,              0},
/* 2GB Single Rank    { 0x0   N/A         } */    {DDR_CS0,       0x800,  0x0,     0x800,          0x0,           0x40000000,              0},
/* 2GB Dual Rank    { 0x0,  0x80000000  }*/       {DDR_CS_BOTH,   0x400,  0x400,   0x800,          0x0,           0x40000000,              0},
/* 3GB Single Rank    { 0x0   N/A         } */    {DDR_CS0 ,      0xC00,  0x0,     0xC00,          0x0,           0x40000000,              0},
/* 3GB Dual Rank(1+2) { 0x0   0x80000000  } */    {DDR_CS_BOTH,   0x400,  0x800,   0x400,          0x800,         0x40000000,     0x80000000},
/* 3GB Dual Rank(1.5+1.5){ 0x0  0x80000000  } */  {DDR_CS_BOTH,   0x600,  0x600,   0x600,          0x600,         0x40000000,     0xA0000000},
/* 3GB Dual Rank(2+1) { 0x0   0x80000000  } */    {DDR_CS_BOTH,   0x800,  0x400,   0xC00,          0x0,           0x40000000,              0},
/* 4GB Single Rank    { 0x0   N/A         } */    {DDR_CS0,       0x1000, 0x0,     0x1000,         0x0,           0x40000000,              0},
/* 4GB Dual Rank(1+3) { 0x0   0x100000000 } */    {DDR_CS_BOTH,   0x400,  0xC00,   0x400,          0xC00,         0x40000000,     0x80000000},
/* 4GB Dual Rank(2+2) { 0x0   0x80000000 } */     {DDR_CS_BOTH,   0x800,  0x800,   0x1000,         0x0,           0x40000000,              0},
/* 4GB Dual Rank(3+1) { 0x0   0x100000000 } */    {DDR_CS_BOTH,   0xC00,  0x400,   0xC00,          0x400,         0x40000000,    0x100000000},
/* 6GB Dual Rank(2+4) { 0x80000000,0x100000000 }*/{DDR_CS_BOTH,   0x800,  0x1000,  0x1800,         0x0,           0x40000000,              0},
/* 6GB Dual Rank(3+3) { 0x0   0x80000000 } */     {DDR_CS_BOTH,   0xC00,  0xC00,   0xC00,          0xC00,         0x40000000,    0x100000000},
/* 6GB Dual Rank(4+2) { 0x0   0x100000000 } */    {DDR_CS_BOTH,   0x1000, 0x800,   0x1800,         0x0,           0x40000000,              0},
/* 8GB Dual Rank(4+4) { 0x0,    0x100000000 } */  {DDR_CS_BOTH,   0x1000, 0x1000,  0x2000,         0x0,           0x40000000,              0}

};

/* =============================================================================
**  Function : ddr_remapper
** =============================================================================
*/
/**
*   @brief
*   configures ddr to be remapped based on density
*
*   @param void
*
*   @retval  void
*
*   @dependencies
*   ddr initialization has already finished
*
*   @sideeffects
*   None
*
*   @sa
*   None
*/
void ddr_remapper(void)
{
  icbcfg_remap_info_type remap_info;
  uint64 remap_size = 0;

  uint8 cs=0, index;
  RemapperTable *Remap_Tbl_ptr = RemapTable;
  uint8 remap_table_size = (sizeof(RemapTable)/sizeof(RemapTable[0]));
  DDR_CHIPSELECT chip_select = ddrsns_share_data->detected_ddr_device[0].populated_chipselect;
  uint8 cs_loop_inx = 0;

  /*
    remapping configurations
    
                      SCMO CS0   SCMO CS1      BIMC Remapper CS0  BIMC Remapper CS1
    3GB Single Rank   0x0        N/A           0x80000000         N/A
    3GB Dual Rank     0x0        0x80000000    0x100000000        N/A
    4GB Dual Rank     0x0        0x100000000   0x80000000         N/A
    4GB Single Rank   0x0        N/A           0x80000000         N/A
    6GB Dual Rank     0x0        0x100000000   0x40000000         N/A
    8GB Dual Rank     0x0        0x100000000   0x80000000         0x180000000
  */
  for (index = 0; index < remap_table_size; index++)
  {

    if(((ddr_system_size.sdram0_cs0 + ddr_system_size.sdram1_cs0) == Remap_Tbl_ptr[index].cs0_size) && 
      ((ddr_system_size.sdram0_cs1 + ddr_system_size.sdram1_cs1) == Remap_Tbl_ptr[index].cs1_size) && 
      (Remap_Tbl_ptr[index].rank_detected == chip_select)) 
	 	break;
  }
  
  if(index >= remap_table_size)
    ddr_printf (DDR_ERROR, "**ERROR Can't find a matching entry in the DDR remapper table**");
  else
  {
    for(cs = DDR_CS1; cs >= DDR_CS0; cs--) {
    
      remap_info.dest_addr = (cs == DDR_CS0)? Remap_Tbl_ptr[index].bimc_remapper_cs0 : Remap_Tbl_ptr[index].bimc_remapper_cs1;
      remap_info.src_addr = (cs == DDR_CS0)?ddrsns_share_data->ddr_size_info.ddr0_cs0_addr: ddrsns_share_data->ddr_size_info.ddr0_cs1_addr;
    
      remap_size = (cs == DDR_CS0)? Remap_Tbl_ptr[index].cs0_remap_size : Remap_Tbl_ptr[index].cs1_remap_size;
      remap_size *= 1024 * 1024; /* ram size is in byte */
    
      remap_info.size = remap_size;
      remap_info.interleaved = ICBCFG_REMAP_INTERLEAVE_DEFAULT;
      remap_info.deinterleave = FALSE;
    
      /* if dest addr is 0, will skip mapping */
      if(0 == remap_info.dest_addr) {
         if(cs == DDR_CS1) {
              ddrsns_share_data->ddr_size_info.ddr0_cs1_remapped_addr = ddrsns_share_data->ddr_size_info.ddr0_cs1_addr;
        }
        continue;
      }
    
      ICB_RemapEx("/dev/icbcfg/boot", &ddr_physical_size, cs_loop_inx, &remap_info);
    
	  if(cs == DDR_CS0) {
		/* update internal variable to track new mapping */
		ddrsns_share_data->ddr_size_info.ddr0_cs0_remapped_addr = ddr_system_size.sdram0_cs0_addr = remap_info.dest_addr;
    
	  }
	  else if(cs == DDR_CS1) {
		ddrsns_share_data->ddr_size_info.ddr0_cs1_remapped_addr = ddr_system_size.sdram0_cs1_addr = remap_info.dest_addr;
	  }
    
      cs_loop_inx ++;
    }
	/* If ranks are SCMO mapped back to back and the entire memory mapping requires shift, the below logic is required */
    if (Remap_Tbl_ptr[index].cs0_remap_size == ((ddr_system_size.sdram0_cs0 + ddr_system_size.sdram1_cs0) + 
	                                            (ddr_system_size.sdram0_cs1 + ddr_system_size.sdram1_cs1)))
    {
		ddrsns_share_data->ddr_size_info.ddr0_cs1_remapped_addr = (uint64)(ddrsns_share_data->ddr_size_info.ddr0_cs0_remapped_addr + 
		                                                          ((uint64)(ddr_system_size.sdram0_cs0 + ddr_system_size.sdram1_cs0)<<20));
		ddr_system_size.sdram0_cs1_addr = ddrsns_share_data->ddr_size_info.ddr0_cs1_remapped_addr;
    }
	  
    ddr_printf (DDR_NORMAL, "Remapped addresses ddr0_cs0 is %X, ddr1_cs0 is %X, ddr0_cs1 is %X, ddr1_cs1 is %X", 
	  	                              ddrsns_share_data->ddr_size_info.ddr0_cs0_remapped_addr,
	  	                              ddrsns_share_data->ddr_size_info.ddr1_cs0_remapped_addr,
	  	                              ddrsns_share_data->ddr_size_info.ddr0_cs1_remapped_addr,
	  	                              ddrsns_share_data->ddr_size_info.ddr1_cs1_remapped_addr);
  }

} /* ddr_remapper */


/* =============================================================================
**  Function : get_clk_period_regaddr
** =============================================================================
*/
/**
*   @brief
*   Get the DDR clock period register.
*
*   @param void
*
*   @retval  void
*
*   @dependencies
*   clk_period_regaddr
*
*   @sideeffects
*   None
*
*   @sa
*   None
*/
uint32* get_clk_period_regaddr()
{
	uint32 *clock_addr = 0;

	clock_addr = (uint32*)HWIO_MCCC_MCCC_CLK_PERIOD_ADDR;
	return clock_addr;
}
#if !defined(DSF_LPDDR3)

/* =============================================================================
**  Function : DDR_Row_Hamming_print_abort
** =============================================================================
*/
/**
*   @brief
*   Print the channel & rank info if that combination doesn't have unlinited MAC value
*
*   @param Mac value , channel , rank
*
*   @retval  void
*
*   @dependencies
*   DRAM_ROW_HAMMER_CHECK 
*
*   @sideeffects
*   will abort in case of Limited MAC value
*
*   @sa
*   None
*/
void DRAM_ROW_HAMMER_CHECK_print_abort(uint8 MR24_b3 ,uint8 MR24_b2_0, uint8 CH , uint8 CS)
{
	char ddr_log_string[250];
	if (MR24_b3 == 1) //unlimited MAC is present
	{
		snprintf (ddr_log_string, 250,"Row Hammer Check : DRAM supports unlimited MAC Value : MR24[OP2:0 = %d] & MR24[OP3 = %d] for CH%d & CS%d",MR24_b2_0, MR24_b3, CH,CS,"/n");
		boot_log_message (ddr_log_string);
	}
	else
	{	
		snprintf (ddr_log_string, 250,"Row Hammer Check : DRAM doesn't support unlimited MAC Value : MR24[OP2:0 = %d] & MR24[OP3 = %d] for CH%d & CS%d ",MR24_b2_0, MR24_b3, CH,CS,"/n");
		boot_log_message (ddr_log_string);
		boot_log_message ("Aborting DDR");
		ddr_abort();
	}
} /* DRAM_ROW_HAMMER_CHECK_print_abort */


/* =============================================================================
**  Function : DRAM_ROW_HAMMER_CHECK
** =============================================================================
*/
/**
*   @brief
*   Check if the DRAM has unlimited MAC value
*
*   @param void
*
*   @retval  void
*
*   @dependencies
*   MC_MR_Read api of DSF 
*
*   @sideeffects
*   will abort in case of Limited MAC value
*
*   @sa
*   None
*/

void DRAM_ROW_HAMMER_CHECK(void)
{
	uint8  MR24_value  = 0;
	uint8  MR24_b3 = 0 ;
	uint8  MR24_b2_0 = 0 ;
	uint8 num_CH;
	for (num_CH = 0 ; num_CH < NUM_CH ; num_CH++)
	{	
		MR24_value = BIMC_MR_Read  (num_CH + 1, DDR_CS0  ,JEDEC_MR_24);
		MR24_b3 = (MR24_value & MAC_BIT_POSITION)>>MAC_TYPE; //3rd bit of MR24 incidates whether it is MAC value is limited
		MR24_b2_0 = (MR24_value & MAC_VALUE); //0-2 bit indicates the exact MAC value		
		DRAM_ROW_HAMMER_CHECK_print_abort (MR24_b3, MR24_b2_0, num_CH ,0); //call print based on channel & rank
		if ((ddrsns_share_data->ddr_size_info.ddr0_cs1_mb) && (num_CH == 0)) 
		{	
			MR24_value = BIMC_MR_Read  (num_CH + 1, DDR_CS1 , JEDEC_MR_24);
			MR24_b3 = (MR24_value & MAC_BIT_POSITION)>>MAC_TYPE; //3rd bit of MR24 incidates whether it is MAC value is limited
			MR24_b2_0 = (MR24_value & MAC_VALUE); //0-2 bit indicates the exact MAC value		
			DRAM_ROW_HAMMER_CHECK_print_abort (MR24_b3, MR24_b2_0, num_CH ,1); //call print based on channel & rank
		}
		/* Considering Rank 0 is always present , adding chack for rank1 only. */
		if ((ddrsns_share_data->ddr_size_info.ddr1_cs1_mb ) && num_CH == 1) 
		{
			MR24_value = BIMC_MR_Read  (num_CH + 1, DDR_CS1  ,JEDEC_MR_24);
			MR24_b3 = (MR24_value & MAC_BIT_POSITION)>>MAC_TYPE; //3rd bit of MR24 incidates whether it is MAC value is limited
			MR24_b2_0 = (MR24_value & MAC_VALUE); //0-2 bit indicates the exact MAC value	
			DRAM_ROW_HAMMER_CHECK_print_abort (MR24_b3, MR24_b2_0, num_CH ,1); //call print based on channel & rank
		}
	}

}/* DRAM_ROW_HAMMER_CHECK */
#endif

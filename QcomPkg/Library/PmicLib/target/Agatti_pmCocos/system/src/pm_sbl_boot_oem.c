/*! \file pm_sbl_boot_oem.c
*  \n
*  \brief This file contains PMIC device initialization function where initial PMIC
*  \n SBL settings are configured through the PDM auto-generated code.
*  \n
*  \n &copy; Copyright 2015-2019 QUALCOMM Technologies Incorporated, All Rights Reserved
*/
/* =======================================================================
Edit History
This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.


when       who     what, where, why
--------   ---     ----------------------------------------------------------
10/05/18   aab     Creation
========================================================================== */
/*===========================================================================

                     INCLUDE FILES

===========================================================================*/
#include "pm_sbl_boot_target.h"
#include "pm_pon.h"
#include "pm_app_pon.h"
#include "pm_sbl_boot.h"
#include "pm_device.h"
#include "pm_comm.h"
#include "pm_utils.h"
#include "pm_schg_usb.h"
#include "DDIChipInfo.h"
#include <stdio.h>
#include "boot_logger.h"
#include "CoreVerify.h"
#include "pm_ldo.h"
#include "DALDeviceId.h"
#include "DDIPlatformInfo.h"
#include "ChipInfo.h"
#include "pm_app_vreg.h"
#include "pm_target_information.h"
#include "pm_clk.h"
#include "pm_pbs_driver.h"
#include "pm_version.h"
#include "pm_pbs_info.h"
#include "pm_log_utils.h"
#include "boothw_target.h"
#include "DDIPlatformInfo.h"
#include "SpmiCfg.h"
#include "odm_features.h"

/*===========================================================================

                        TYPE DEFINITIONS

===========================================================================*/

#define REVID_SBL_ID_0 0x150
#define REVID_SBL_ID_1 0x151
#define PM_SDCARD_DET_MGPI_INDEX 2

#define SDAM3_MEM_108_eLDO21      108
#define QRD_ELDO_PLATFORM         0x1
#define QRD_NON_ELDO_PLATFORM     0x0
#define PM_SDAM_SLAVE_ID          0x0
/*===========================================================================

                        FUNCTION DEFINITIONS

===========================================================================*/

pm_err_flag_type
pm_device_pre_init ( void )
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_sbl_specific_data_type *config_param_ptr = NULL;

  config_param_ptr = (pm_sbl_specific_data_type*)
            pm_target_information_get_specific_info(PM_PROP_SBL_SPECIFIC_DATA);
  CORE_VERIFY_PTR(config_param_ptr);

  // This is used by PSI as a scratch register to check for which
  // configuration to load for swire map
   if ( config_param_ptr->swire_cfg.supported &&
       config_param_ptr->swire_cfg.swire_map < PM_SWIRE_MAP_INVALID )
  {
    err_flag |= pm_comm_write_byte_mask(5, 0xDC5F, 0x3,
                         (uint8)config_param_ptr->swire_cfg.swire_map, 0);
  } 

  if ( config_param_ptr->rfclk2_config_flag )
  {
    // Do NOT follow pin control
    err_flag |= pm_comm_write_byte(0, 0x5547, 0x0, 0);

    // Enable pull down for RF_CLK2 peripheral
    err_flag |= pm_comm_write_byte(0, 0x5548, 0x80, 0);
  }

  return err_flag;
}


pm_err_flag_type
pm_device_post_init ( void )
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint8 SBL_ID_0 = 0;
  uint8 SBL_ID_1 = 0;
  
  
  err_flag |= pm_comm_read_byte(0, REVID_SBL_ID_1, &SBL_ID_1, 0);
  err_flag |= pm_comm_read_byte(0, REVID_SBL_ID_0, &SBL_ID_0, 0);
  if(err_flag != PM_ERR_FLAG_SUCCESS )
  {
    return err_flag;
  }
  pm_log_message("PSI: b0x%02x_v0x%02x", SBL_ID_1, SBL_ID_0);
  

  /*For inrush current issue with QRD + Hana fusion*/
  
  //These configurations is only used for development phones
  //and should be commented out for production phones
  err_flag |= pm_app_pon_pshold_cfg(PM_APP_PON_CFG_HARD_RESET);

  //PON KPDPWR PON Reset configuration
  err_flag |= pm_app_pon_reset_cfg(PM_APP_PON_RESET_SOURCE_KPDPWR,
                                   PM_APP_PON_CFG_WARM_RESET, 10256, 2000);

  //PON RESIN_AND_KPDPWR PON Reset configuration
  err_flag |= pm_app_pon_reset_cfg(PM_APP_PON_RESET_SOURCE_RESIN_AND_KPDPWR,
                                  PM_APP_PON_CFG_DVDD_HARD_RESET, 10256, 2000);

  err_flag |= pm_app_pon_reset_init();

  /*check for valid PON keypress */
  err_flag |= pm_app_pwrkey_long_press_check(PM_PON_PWRKEY_DBNC_CHK_AT_LOADER);
  
 
  
    /* Set OCP WR Flag to cause a Warm Reset when OCP happens  
     SDAM3.MEM_031 reg update , OCP will do WR instead of HR */
  err_flag |= pm_comm_write_byte(0, 0xB25F, 0x01, 0); 
  
  return err_flag;
}


pm_err_flag_type
pm_driver_pre_init ( void )
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

  return err_flag;
}


pm_err_flag_type
pm_driver_post_init ( void )
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_register_data_type eLdoSupported;
  err_flag |= pm_app_vreg_clear_ocp_status();

  /** For QRD without eLDO, Disable GPIO9 based on CDT info and
      update SDAM memory location, PSI can use this flag for future ref **/
  if( ((DALPLATFORMINFO_TYPE_QRD == DalPlatformInfo_Platform()) && (ChipInfo_GetChipVersion() < CHIPINFO_VERSION(2, 0))) ||
      ((DALPLATFORMINFO_TYPE_QRD == DalPlatformInfo_Platform()) && (ChipInfo_GetChipVersion() < CHIPINFO_VERSION(3, 0))) )
  {
	eLdoSupported = QRD_ELDO_PLATFORM;
    err_flag |= pm_sdam_mem_write(PMIC_A, PM_SDAM_3, SDAM3_MEM_108_eLDO21, 1, &eLdoSupported);  
  }
  else
  {
	eLdoSupported = QRD_NON_ELDO_PLATFORM;
    err_flag |= pm_sdam_mem_write(PMIC_A, PM_SDAM_3, SDAM3_MEM_108_eLDO21, 1, &eLdoSupported); 
    err_flag |= pm_gpio_enable(PMIC_A, PM_GPIO_9, FALSE);    
  }
  
#if defined(ODM_PROJECT_SLM550) ||defined(ODM_PROJECT_MC598)
    err_flag |= pm_gpio_enable(PMIC_A, PM_GPIO_9, TRUE);    
#endif
  /** Codec HLOS driver queries 0x704D to read foundry ID . We need to write below registers to before querying 0x704D 
      Remove once PSI includes below settings**/
  err_flag |= pm_comm_write_byte(0, 0x7042, 0xE5, 0);
  err_flag |= pm_comm_write_byte(0, 0x7043, 0x0B, 0);
  
  return err_flag;
}


pm_err_flag_type
pm_sbl_chg_pre_init ( void )
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  
  return err_flag;
}


pm_err_flag_type
pm_sbl_chg_post_init ( void )
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

  return err_flag;
}

pm_err_flag_type
pm_tgt_mgpi_cfg ( SpmiBusCfg_MgpiPortCfg **mgpi_port_cfg_ptr )
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

  if ( NULL == mgpi_port_cfg_ptr )
  {
    return PM_ERR_FLAG_INVALID_PARAMETER;
  }

  DalPlatformInfoPlatformType platform_type = DalPlatformInfo_Platform();
  if ( DALPLATFORMINFO_TYPE_QRD == platform_type )
  {
    if ( NULL == mgpi_port_cfg_ptr[PM_SDCARD_DET_MGPI_INDEX] )
    {
      return PM_ERR_FLAG_INVALID_PARAMETER;
    }

    SpmiBusCfg_MgpiPortCfg sd_config = *mgpi_port_cfg_ptr[PM_SDCARD_DET_MGPI_INDEX];
    sd_config.negEdgeEn = TRUE;
    sd_config.posEdgeEn = FALSE;
    sd_config.muxSelEn = TRUE;
	sd_config.negEdgePvcIdx = 2;

    if ( SpmiCfg_ConfigureMgpiPort(&sd_config) != SPMI_SUCCESS )
    {
      return PM_ERR_FLAG_BUS_ERR;
    }
  }

  return err_flag;
}

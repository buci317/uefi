/*! \file pm_sbl_boot_oem.c
*  \n
*  \brief This file contains PMIC device initialization function where initial PMIC
*  \n SBL settings are configured through the PDM auto-generated code.
*  \n
*  \n &copy; Copyright 2015-2020 QUALCOMM Technologies Incorporated, All Rights Reserved
*/
/* =======================================================================
Edit History
This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.


when       who     what, where, why
--------   ---     ----------------------------------------------------------
10/05/18   aab     Creation
02/26/20   akt     CR#2548434 - update SDAM flag to trigger WR on OCP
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
#include "pm_sdam_driver.h"
#include <stdio.h>
#include "boot_logger.h"
#include "CoreVerify.h"
#include "pm_ldo.h"
#include "DALDeviceId.h"
#include "DDIPlatformInfo.h"
#include "DDIChipInfo.h"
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

#define SMB1355_PARALLEL_SNS_K 0xC000

static pm_sdam_reg_info_type sdam_reg =
{
  .base_address      = 0xB000,
  .peripheral_offset = 0x100,
  .trig_busy_ret     = 0x0043,
};

#define DISABLE_RTC_ALARM        0x00
#define CLEAR_RTC_ALARM          0x01

/*===========================================================================

                        FUNCTION DEFINITIONS

===========================================================================*/

static void adc_config_parallel_sns_k(uint32 data)
{
	DalPlatformInfoPlatformType platform_type = DALPLATFORMINFO_TYPE_UNKNOWN;
	
	platform_type = DalPlatformInfo_Platform();

	if ( (PMIC_IS_PM7250B == pm_get_pmic_model(PMIC_B)) && (platform_type == DALPLATFORMINFO_TYPE_IDP) )
	{
		data = data & 0xFFFF;
		pm_comm_write_byte(0x2, 0x306C, (uint8)data, 0); //ADC_FG7_CMN2_PARALLEL_SNS_K_D0
		pm_comm_write_byte(0x2, 0x306D, (uint8)(data >> 8), 0); //ADC_FG7_CMN2_PARALLEL_SNS_K_D1
	}
}


pm_err_flag_type
pm_device_pre_init ( void )
{
  uint32                slave_id        = 0;
  uint32                num_of_sdam     = 0;
  peripheral_info_type  peripheral_info;
  pm_comm_info_type*    comm_info       = NULL;
  pm_err_flag_type      err_flag        = PM_ERR_FLAG_SUCCESS;
  pm_sbl_specific_data_type *config_param_ptr = NULL;
  uint8 on_reason = 0;
  uint8 rtc_data[4]={0};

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
  if(err_flag != PM_ERR_FLAG_SUCCESS)
  {
    return err_flag;
  }
  
  //Clear PBS_RET for each sdam
  for(uint8 i = 0; i < PM_MAX_NUM_PMICS; i++)
  {
    num_of_sdam = 0;

    err_flag = pm_get_slave_id(i, 0, &slave_id);
	
    if(err_flag != PM_ERR_FLAG_SUCCESS)
	{
	  err_flag = PM_ERR_FLAG_SUCCESS;
	  continue;
	}
      
    num_of_sdam = 
    pm_target_information_get_periph_count_info(PM_PROP_SDAM_NUM, i);

    //Since poipu has an smb configuration as well check for smb and make sdam as 0

    comm_info = pm_comm_get_comm_info(i, 0);
    if(comm_info == NULL)
    {
      CORE_VERIFY(0);
    }
    else
    {
    for(uint8 j = 0; j < num_of_sdam; j++)
    {
      memset(&peripheral_info, 0, sizeof(peripheral_info_type));
  
      peripheral_info.base_address = (sdam_reg.base_address) + 
                                     (j * sdam_reg.peripheral_offset);
	    		  
	  err_flag = pm_comm_write_byte(comm_info->slave_id, peripheral_info.base_address + sdam_reg.trig_busy_ret,0x00, 0);
	  if(err_flag != PM_ERR_FLAG_SUCCESS)
      {
        return err_flag;
      }
    }
  }
  }
  
  if ( config_param_ptr->rfclk2_config_flag )
  {
    // Do NOT follow pin control
    err_flag |= pm_comm_write_byte(0, 0x5547, 0x0, 0);

    // Enable pull down for RF_CLK2 peripheral
    err_flag |= pm_comm_write_byte(0, 0x5548, 0x80, 0);
  }
  
  //Fix for Automatic-PON due to RTC ALARM
  err_flag |= pm_comm_read_byte_array(0x0, 0x6140, 4, rtc_data, 0);
  err_flag |= pm_comm_read_byte(0x0, 0x8C0, &on_reason, 0);
  if( err_flag != PM_ERR_FLAG_SUCCESS )
  {
	  return err_flag;
  }
  
  if ((on_reason & 0x4) && !(rtc_data[0] | rtc_data[1] | rtc_data[2] | rtc_data[3]))
  {
    err_flag |= pm_comm_write_byte(0x0, 0x6146, DISABLE_RTC_ALARM, 0); //disable rtc alarm for xvdd
    err_flag |= pm_comm_write_byte(0x0, 0x6148, CLEAR_RTC_ALARM, 0); //clear rtc alarm for RTC power on
    pm_log_message("Shutting down due to RTC silicon HW Bug, unexpected wakeup\n");
    boot_hw_powerdown();//shutdown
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
  
  adc_config_parallel_sns_k(SMB1355_PARALLEL_SNS_K); //SMB selection
 
  /*For inrush current issue with QRD + Hana fusion*/
  
  //These configurations is only used for development phones
  //and should be commented out for production phones
  err_flag |= pm_app_pon_pshold_cfg(PM_APP_PON_CFG_HARD_RESET);

  //PON KPDPWR PON Reset configuration
#if defined(ODM_PROJECT_SLM927)||defined(ODM_PROJECT_SLM927P)
  err_flag |= pm_app_pon_reset_cfg(PM_APP_PON_RESET_SOURCE_KPDPWR,
                                   PM_APP_PON_CFG_DVDD_HARD_RESET, 10256, 2000);
#else
  err_flag |= pm_app_pon_reset_cfg(PM_APP_PON_RESET_SOURCE_KPDPWR,
                                   PM_APP_PON_CFG_WARM_RESET, 10256, 2000);
#endif
  //PON RESIN_AND_KPDPWR PON Reset configuration
  err_flag |= pm_app_pon_reset_cfg(PM_APP_PON_RESET_SOURCE_RESIN_AND_KPDPWR,
                                  PM_APP_PON_CFG_DVDD_HARD_RESET, 10256, 2000);

  err_flag |= pm_app_pon_reset_init();

  /*check for valid PON keypress */
  err_flag |= pm_app_pwrkey_long_press_check(PM_PON_PWRKEY_DBNC_CHK_AT_LOADER);
  
  
  /* Set OCP WR Flag to cause a Warm Reset when OCP happens  
     SDAM3.MEM_034 reg update , OCP will do WR instead of HR */
  err_flag |= pm_comm_write_byte(0, 0xB262, 0x01, 0); 
  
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

  err_flag |= pm_app_vreg_clear_ocp_status();

  err_flag |= pm_tgt_pvc_config();
  
  //CR2755844: L7A enabled in Bypass mode.
  err_flag |= pm_comm_write_byte(1, 0x4644, 0x02, 0);
  err_flag |= pm_comm_write_byte(1, 0x4645, 0x02, 0);
  err_flag |= pm_comm_write_byte(1, 0x4646, 0x80, 0);
  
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

#define APC_3PH 0x02
#define APPS0_PORT      0   /* APPS Port 0  */
#define APPS1_PORT      1   /* APPS Port 1  */
pm_err_flag_type 
pm_tgt_pvc_config()
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint8 apc_phase = 0;
  uint32 index = 0;
  SpmiCfg_PvcPortCfg** pvc_port_cfg_ptr  = NULL;
  uint32* pvc_port_cfg_size              = NULL;
  /* Configure PVC Port */
  pvc_port_cfg_ptr = (SpmiCfg_PvcPortCfg**)pm_target_information_get_specific_info(PM_PROP_PVC_PORT_CFG);
  CORE_VERIFY_PTR(pvc_port_cfg_ptr);

  pvc_port_cfg_size = (uint32*)pm_target_information_get_specific_info(PM_PROP_PVC_PORT_CFG_SIZE);
  CORE_VERIFY_PTR(pvc_port_cfg_size);

  err_flag |= pm_comm_read_byte(SDAM1_SLAVE_ADDR, SDAM1_APC_2PH_3PH_ADDR, &apc_phase, 1);

  //Re-configure PVC Port of APC0 if its 3Phase 
  if(apc_phase == APC_3PH)
  {
    for(index = 0; index < pvc_port_cfg_size[0]; index++)
    {
      CORE_VERIFY_PTR(pvc_port_cfg_ptr[index]);
      if((pvc_port_cfg_ptr[index]->pvcPortId == APPS0_PORT) || (pvc_port_cfg_ptr[index]->pvcPortId == APPS1_PORT))
      {
        //Update the Ppid array with S8A register address
        pvc_port_cfg_ptr[index]->ppids[0].slaveId = 0x1;
        pvc_port_cfg_ptr[index]->ppids[0].address = 0x2940;
        pvc_port_cfg_ptr[index]->ppids[1].slaveId = 0x1;
        pvc_port_cfg_ptr[index]->ppids[1].address = 0x2941;
        pvc_port_cfg_ptr[index]->ppids[2].slaveId = 0x1;
        pvc_port_cfg_ptr[index]->ppids[2].address = 0x2945;
        pvc_port_cfg_ptr[index]->ppids[3].slaveId = 0x1;
        pvc_port_cfg_ptr[index]->ppids[3].address = 0x2946;
      }
    }
  }
  
  return err_flag;
}


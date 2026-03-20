/*! \file pm_sbl_boot.c
*  \n
*  \brief This file contains PMIC device initialization function where initial PMIC
*  \n SBL settings are configured through the PDM auto-generated code.
*  \n
*  \n &copy; Copyright 2013-2019 Qualcomm Technologies Inc, All Rights Reserved
*/
/* =======================================================================
Edit History
This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.


when       who     what, where, why
--------   ---     ----------------------------------------------------------
11/13/18   ks     Branch from Hana target
========================================================================== */
/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_err_flags.h"
#include "pm_boot.h"
#include "pm_ldo.h"
#include "pm_sbl_boot.h"
#include "pm_device.h"
#include "pm_config_sbl.h"
#include "pm_config_sbl_test.h"
#include "pm_app_chgr.h"
#include "pm_app_chgr_common.h"
#include "pm_pbs_info.h"
#include "pm_target_information.h"
#include "pm_sbl_boot_target.h"
#include "pm_log_utils.h"
#include "pm_pbs.h"
#include "pm_bmd.h"
#include "DALDeviceId.h"
#include "DDIPlatformInfo.h"
#include "DDIChipInfo.h"
#include "pmio_pon.h"
#include "CoreVerify.h"
#include "railway.h"

/*===========================================================================

                     PROTOTYPES 

===========================================================================*/
static pm_err_flag_type pm_sbl_pre_config(void);
static pm_err_flag_type pm_sbl_target_detect(void);
static pm_err_flag_type pm_config_wlan_active_and_retention_level(void);


/*===========================================================================

                        GLOBALS and TYPE DEFINITIONS 

===========================================================================*/
static boolean pm_ram_image_loaded_flag = FALSE;
static pm_sbl_specific_data_type      *sbl_param_ptr     = NULL;
static pm_sbl_schg_specific_data_type *sbl_chg_param_ptr = NULL;

/*===========================================================================

                        FUNCTION DEFINITIONS 

===========================================================================*/
pm_err_flag_type 
pm_device_init ( void )
{
   static pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
   uint32 initial_num_spmi_transn = pm_get_num_spmi_transaction(0);

   err_flag |= pm_device_setup();
   
   pm_target_information_init();
   
   if( (pm_is_target_pre_silicon() == TRUE) && (pm_is_pmic_present(PMIC_A) == FALSE) )
   {
      pm_log_message("Bootup: No PMIC on RUMI Target");
      return err_flag = PM_ERR_FLAG_SUCCESS;
   }

   pm_comm_info_init();

   err_flag |= pm_device_pre_init();

   err_flag |= pm_pon_init();

   err_flag |= pm_pbs_info_rom_init();  /* Read PBS INFO for the pmic rom devices */

   err_flag |= pm_sbl_pre_config(); /* SBL Pre Configuration */

   err_flag |= pm_sbl_config(); /* SBL Configuration */
   if (err_flag == PM_ERR_FLAG_SUCCESS)
   {
      pm_ram_image_loaded_flag = TRUE;
   }

   err_flag |= pm_sbl_config_test(); /* SBL Configuration validation, only executes complete code if spare reg 0x88F bit 0 is set*/

   err_flag |= pm_pbs_info_ram_init();  /* Read PBS INFO for the pmic ram devices */

   err_flag |= pm_pbs_ram_version_validation_test(); /* PBS RAM Version validation, only executes complete code if spare reg 0x88F bit 0 is set*/
   
   err_flag |= pm_device_post_init(); /* Initialize PMIC with the ones PDM can not perform */

   
  //Write to Spare bit for pm_device_init_status
   if(err_flag == PM_ERR_FLAG_SUCCESS)
   {
      err_flag = pm_comm_write_byte_mask(PMIC_A_SLAVEID_PRIM, PMIO_PON_PERPH_RB_SPARE_ADDR, PON_PERPH_RB_SPARE_DEVICE_INIT_MASK,PON_PERPH_RB_SPARE_DEVICE_INIT_MASK, 0); 
   }

   pm_log_message("Device Init # SPMI Transn: %d", pm_get_num_spmi_transaction(initial_num_spmi_transn));
   return err_flag; /* NON ZERO return means an ERROR */
}



pm_err_flag_type
pm_sbl_chg_init (void)
{
   pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
   boolean debug_board_present = FALSE;
   boolean usbin_present   = FALSE;
   uint32 device_index = PMIC_B; //PMI632
   DalPlatformInfoPlatformType platform_type = DALPLATFORMINFO_TYPE_UNKNOWN;
   pm_model_type pmic_model = PMIC_IS_UNKNOWN;

   if (pm_is_target_pre_silicon() == TRUE)
   {
      pm_log_message("Bootup: No Charging support on RUMI Target");
      return err_flag = PM_ERR_FLAG_SUCCESS; 
   }

   if(FALSE == pm_driver_init_status())
   {
      return PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
   }

   uint32 initial_num_spmi_transn = pm_get_num_spmi_transaction(0);
   platform_type = DalPlatformInfo_Platform();
   pmic_model = pm_get_pmic_model(device_index);
   if( ((platform_type == DALPLATFORMINFO_TYPE_MTP)
     || (platform_type == DALPLATFORMINFO_TYPE_FLUID)
     || (platform_type == DALPLATFORMINFO_TYPE_LIQUID)
     || (platform_type == DALPLATFORMINFO_TYPE_QRD)
     || (platform_type == DALPLATFORMINFO_TYPE_IDP)
     /* || (platform_type == DALPLATFORMINFO_TYPE_HDK) */) &&
        (PMIC_IS_PM7250B == pmic_model))
   {
		err_flag |= pm_sbl_chg_pre_init();

		/***Start APSD Re-run WA **/
	   err_flag |= pm_schg_usb_irq_status(device_index, PM_SCHG_USB_IRQ_USBIN_PLUGIN, PM_IRQ_STATUS_RT, &usbin_present);
	   if ( err_flag != PM_ERR_FLAG_SUCCESS )  
	   { 
		  pm_log_message("USB connected check failed");
		  return err_flag;
	   }
	   if(usbin_present == TRUE) 
	   {
		  pm_log_message("APSD re-run");
		  err_flag |= pm_schg_usb_rerun_apsd(device_index);
	   }
	   if ( err_flag != PM_ERR_FLAG_SUCCESS )
	   { 
		  pm_log_message("APSD re-run failed");
		  return err_flag;
	   }

	   /***End APSD Re-run WA **/

      err_flag |= pm_bmd_enable(device_index, TRUE);
      if(err_flag != PM_ERR_FLAG_SUCCESS )
      {
         return err_flag;
      }
      CORE_VERIFY_PTR(sbl_chg_param_ptr);
      err_flag |= pm_sbl_fake_batt_id_range_config(device_index, sbl_chg_param_ptr);// If 7.5k battery id needs to charge then the default fake battery range needs to modified  
      if(err_flag != PM_ERR_FLAG_SUCCESS )
      {
         return err_flag;
      }

      // NOTE: Do NOT access FG SRAM before we checking battery missing status, otherwise we will suffer FG polling timeout
      boolean battery_missing = TRUE;
      err_flag = pm_bmd_get_battery_missing_rt_status(device_index, PM_BMD_BAT_MISS_STS_DEB, &battery_missing);
      if(battery_missing)
      {
         pm_log_message("battery missing");
         err_flag |= pm_sbl_boot_without_battery_config(device_index);
         return err_flag;
      }
      
      err_flag |= pm_sbl_get_debug_board_presence(device_index, sbl_chg_param_ptr, &debug_board_present);//Check debug board presence
      if(err_flag != PM_ERR_FLAG_SUCCESS)
      {
         return err_flag;
      }

	  if( debug_board_present == TRUE)
   	  {
	   	 //BOOTUP: Since Debug Board is being used
	   	 //suspending USBIN : Requirement for Cosmo to suspend USBIN when debug board found
	   	 err_flag |= pm_schg_usb_set_usbin_suspend(device_index, TRUE); //  suspending USBIN 
	   	 return err_flag;
   	 }

      // Configure and enable AFP
      err_flag |= pm_sbl_config_afp(device_index);
      err_flag |= pm_sbl_config_chg_parameters(device_index);
      err_flag |= pm_sbl_config_charger_and_skin_temp_threshold(device_index);

      err_flag |= pm_sbl_chg_check_weak_battery_status(device_index);
      if(err_flag != PM_ERR_FLAG_SUCCESS)
      {
         pm_log_message("ERROR: pm_sbl_chg_check_weak_battery_status()");
      }

      err_flag |= pm_sbl_chg_post_init();  
   }

   pm_log_message("CHG Init # SPMI Transn: %d", pm_get_num_spmi_transaction(initial_num_spmi_transn));

   return err_flag;
}

pm_err_flag_type
pm_device_programmer_init (void)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  
  err_flag |= pm_device_setup();
  
  if( (pm_is_target_pre_silicon() == TRUE) && (pm_is_pmic_present(PMIC_A) == FALSE) )
  {
     pm_log_message("Bootup: No PMIC on RUMI Target");
     return err_flag = PM_ERR_FLAG_SUCCESS;
  }

  pm_target_information_init();
  
  pm_comm_info_init();

  err_flag |= pm_pon_init();
    
  return err_flag;
}



static pm_err_flag_type
pm_sbl_pre_config(void)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

  if (sbl_param_ptr == NULL)
  {
     sbl_param_ptr = (pm_sbl_specific_data_type*)pm_target_information_get_specific_info(PM_PROP_SBL_SPECIFIC_DATA);
  }
  CORE_VERIFY_PTR(sbl_param_ptr);

  if (sbl_chg_param_ptr == NULL)
  {
     sbl_chg_param_ptr = (pm_sbl_schg_specific_data_type*)pm_target_information_get_specific_info(PM_PROP_SBL_CHG_SPECIFIC_DATA);
  }
  CORE_VERIFY_PTR(sbl_chg_param_ptr);

  err_flag |= pm_log_pon_reasons();

  err_flag |= pm_sbl_target_detect();

  err_flag = pm_pbs_header_info_init();
  	
  pm_pbs_get_pon_reason_hist_dataset();
  
  return err_flag;
}


pm_err_flag_type
pm_sbl_target_detect(void) /* SBL Target detect */
{
   static pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS; 

   return err_flag;
}


pm_err_flag_type pm_system_init(void)
{
    pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

    /* 
     * If default wlan solution is not applicable, set rfclk2_config_flag as TRUE in pm_config_target.c
     */
    if(FALSE == sbl_param_ptr->rfclk2_config_flag)
    {
        err_flag = pm_config_wlan_active_and_retention_level();
    }

    return err_flag;
}

static pm_err_flag_type 
pm_config_wlan_active_and_retention_level(void)
{
    pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
    uint32 retention_voltage_mv = 0x00;
    uint8 retention_level[2] = {0};
    uint32 active_voltage_mv = 0x00;
    uint8 active_level[2] = {0};
    uint8 rail = rail_id("vdda_wlan");
	uint8  rail_mx = rail_id("vddmx");

    //Set Retention Voltage
    retention_voltage_mv = railway_get_corner_voltage(rail,  RAILWAY_RETENTION) / 1000; //get Retention voltage level
    retention_level[0]  =  (uint8)( retention_voltage_mv & 0xFF);
    retention_level[1]  =  (uint8)((retention_voltage_mv >> 8) & 0xFF);
    err_flag |= pm_comm_write_byte_array(SDAM3_SLAVE_ADDR, SDAM3_VSET2_WLAN_RET_ADDR_LB, 2, retention_level, 1);

    //Set Active Voltage
    active_voltage_mv = railway_get_corner_voltage(rail,  RAILWAY_NOMINAL ) / 1000; //get Active voltage level
    active_level[0] = (uint8)( active_voltage_mv & 0xFF);      
    active_level[1] = (uint8)((active_voltage_mv >> 8) & 0xFF);
    err_flag |= pm_comm_write_byte_array(SDAM3_SLAVE_ADDR, SDAM3_VSET1_WLAN_ACTIVE_ADDR_LB, 2, active_level, 1);

    //Configure WCSS rail, L8A, with Active Level
    err_flag |= pm_ldo_volt_level(PMIC_A, PM_LDO_8, active_voltage_mv * 1000, TRUE);

	
    // Chip Mx Aggregation handling
    //Set Retention Voltage
    retention_voltage_mv = railway_get_corner_voltage(rail_mx,  RAILWAY_RETENTION) / 1000; //get Retention voltage level
    retention_level[0]  =  (uint8)( retention_voltage_mv & 0xFF);
    retention_level[1]  =  (uint8)((retention_voltage_mv >> 8) & 0xFF);
    err_flag |= pm_comm_write_byte_array(SDAM3_SLAVE_ADDR, SDAM3_VSET2_CHIP_MX_RET_ADDR_LB, 2, retention_level, 1);

    //Set Active Voltage
    active_voltage_mv = railway_get_corner_voltage(rail_mx,  RAILWAY_NOMINAL ) / 1000; //get Active voltage level
    active_level[0] = (uint8)( active_voltage_mv & 0xFF);      
    active_level[1] = (uint8)((active_voltage_mv >> 8) & 0xFF);
    err_flag |= pm_comm_write_byte_array(SDAM3_SLAVE_ADDR, SDAM3_VSET1_CHIP_MX_ACTIVE_ADDR_LB, 2, active_level, 1);


    return err_flag;
}


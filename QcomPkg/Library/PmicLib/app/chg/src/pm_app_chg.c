/*! \file
*  
*  \brief  pm_app_chg.c
*  \details Implementation file for SBL charger float and also internal charger APIs.
*    
*  &copy; Copyright 2020 QUALCOMM Technologies Incorporated, All Rights Reserved
*/

/*===========================================================================

EDIT HISTORY FOR MODULE

when       who     what, where, why
--------   ---     ---------------------------------------------------------- 
01/06/20   xp      Creation
===========================================================================*/

/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_app_chg.h"
#include "pm_chg.h"
#include "pm_utils.h"
#include "pm_log_utils.h"
#include "pm_bmd.h"
#include "pm_app_rgb.h"
#include "pm_rgb_driver.h"
#include "pm_scpq_batif.h"
#include "pm_scpq_chgr.h"
#include "pm_scpq_usb.h"
#include "UsbSharedLib.h"
#include "CoreVerify.h"
#include "pm_target_information.h"
#include "pm_app_haptics.h"
// sample vbat/ibat and toggle LED every 500ms
#define PM_WEAK_BATTERY_CHARGING_DELAY (500 * 1000)
#define PM_USB_CURRENT_LIMIT_1p5 1500

pm_chg_charger_config_type* charger_config = NULL;

void pm_app_chg_get_debug_board_id_min_max(uint32* min, uint32* max)
{
  // As most of charger APIs relies on charger_config, initialize it at beginning
  if(NULL == charger_config)
  {
    charger_config = (pm_chg_charger_config_type*)pm_target_information_get_specific_info(PM_PROP_CHARGER_CONFIG);
    CORE_VERIFY_PTR(charger_config);
  }

  *min = charger_config->debug_board_id_range.min_in_ohm;
  *max = charger_config->debug_board_id_range.max_in_ohm;
}

pm_err_flag_type pm_app_chg_configure_icl(qusb_chg_detect_type usb_charger_type)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  
  /** enable ICL override only when legacy cable (Type-A to Type-C) is connected */
  err_flag |= pm_scpq_usb_enable_icl_override_after_apsd(pm_chg_get_pmic_index(), TRUE);

  if((QUSB_CHG_DETECT_TYPE_DCP_CHARGER == usb_charger_type) || 
     (QUSB_CHG_DETECT_TYPE_CDP_CHARGER == usb_charger_type) ||
     (QUSB_CHG_DETECT_TYPE_FLOAT_CHARGER == usb_charger_type))
  {
    err_flag |= pm_scpq_usb_set_icl_cfg(pm_chg_get_pmic_index(), 1500);   
  }
  
  return err_flag;
}

pm_err_flag_type pm_app_chg_configure_vph_tracking()
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_scpq_chgr_status_type status;
  static boolean vph_tracking_programmed = FALSE;
  
  if(vph_tracking_programmed == FALSE)
  {
    err_flag = pm_scpq_chgr_get_chgr_status(pm_chg_get_pmic_index(), &status);
    if(PM_ERR_FLAG_SUCCESS == err_flag)
    {
      // Check if vbatt is greater than full on threshold vsysmin
      if(TRUE == status.vbat_status.vbatt_gt_full_on)
	  {
	    //if 0x1: VBATT >= VSYS_MIN(fast charge threshold) set vph tracking to 50mv/300mV 
	    err_flag |= pm_scpq_chgr_configure_pre_charge_vph_tracking( pm_chg_get_pmic_index(), PM_SCPQ_CHGR_VPH_TRACK_SEL_50mv);
        vph_tracking_programmed = TRUE;
	  }
    }
  }
  return err_flag;
}


pm_err_flag_type pm_app_chg_init()
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint32 pmic_index_charger;
  // As most of charger APIs relies on charger_config, initialize it at beginning
  if(NULL == charger_config)
  {
    charger_config = (pm_chg_charger_config_type*)pm_target_information_get_specific_info(PM_PROP_CHARGER_CONFIG);
    CORE_VERIFY_PTR(charger_config);
  }

  pmic_index_charger = charger_config->pmic_index_charger;

  err_flag = pm_app_chg_apply_charger_config();
  if(PM_ERR_FLAG_SUCCESS == err_flag)
  {
    return err_flag;
  }
  
  err_flag = pm_bmd_enable(pmic_index_charger, TRUE);
  if(PM_ERR_FLAG_SUCCESS == err_flag)
  {
    return err_flag;
  }

  return err_flag;
}

// This function should be called if charging taking place. internall use only
static pm_err_flag_type pm_app_chg_output_charging_status(void)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  qusb_chg_detect_type usb_charger_type = QUSB_CHG_DETECT_TYPE_INVALID ;
  boolean usb_present = FALSE;
  static boolean icl_updated = FALSE;
  
  err_flag = pm_chg_get_usb_plugin_status(&usb_present);
  if( FALSE == usb_present)
  {
	pm_log_message("USB not inserted");  
  }
  else
  {
    err_flag = (pm_err_flag_type)usb_shared_charger_detect(&usb_charger_type);
    if(PM_ERR_FLAG_SUCCESS != err_flag)
    {
	  return err_flag;
    }
    /* program the charger input current limit to 1.5A(for DCP) in UEFI/SBL for Cocos */
    if(FALSE == icl_updated && PMIC_IS_PM2250 == pm_get_pmic_model(pm_chg_get_pmic_index()))
    {
      err_flag |= pm_app_chg_configure_icl(usb_charger_type);
      icl_updated = TRUE;
    }
	 
    switch(usb_charger_type)
    {
	  case QUSB_CHG_DETECT_TYPE_SDP_CHARGER:
	    pm_log_message("Charger SRC: SDP");
	    break;
	  case QUSB_CHG_DETECT_TYPE_OCP_CHARGER:
	    pm_log_message("Charger SRC: OCP");
	    break;
	  case QUSB_CHG_DETECT_TYPE_CDP_CHARGER:
	    pm_log_message("Charger SRC: CDP");
	    break;
	  case QUSB_CHG_DETECT_TYPE_DCP_CHARGER:
	    pm_log_message("Charger SRC: DCP");
	    break;
	  case QUSB_CHG_DETECT_TYPE_FLOAT_CHARGER:
	    pm_log_message("Charger SRC: FLOAT");
	    break;
	  case QUSB_CHG_DETECT_TYPE_QC_2P0:
	    pm_log_message("Charger SRC: QC2P0");
	    break;
	  case QUSB_CHG_DETECT_TYPE_QC_3P0:
	    pm_log_message("Charger SRC: QC3P0");
	    break;
	  default:
	    pm_log_message("Charger SRC: Invalid");
	    break;
	}
  } 
  return err_flag;
}


pm_err_flag_type pm_app_chg_apply_charger_config(void)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint32 pmic_index;
  uint32 too_cold_afp_code = 0;
  uint32 too_hot_afp_code = 0;

  if(NULL == charger_config)
  {
    charger_config = (pm_chg_charger_config_type*)pm_target_information_get_specific_info(PM_PROP_CHARGER_CONFIG);
    CORE_VERIFY_PTR(charger_config);
  }
  pmic_index = charger_config->pmic_index_charger;

  // configure too cold AFP
  err_flag |= pm_get_adc_code_of_battery_temp(charger_config->afp.too_cold_afp_threshold, &too_cold_afp_code);
  err_flag |= pm_scpq_batif_set_jeita_threshold_value(pmic_index, PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_COLD_AFP, too_cold_afp_code);
  err_flag |= pm_scpq_batif_jeita_en_cfg(pmic_index, PM_SCPQ_BATIF_JEITA_AFP_COLD, charger_config->afp.enable_afp_cold);
  // configure too hot AFP
  err_flag |= pm_get_adc_code_of_battery_temp(charger_config->afp.too_hot_afp_threshold, &too_hot_afp_code);
  err_flag |= pm_scpq_batif_set_jeita_threshold_value(pmic_index, PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_HOT_AFP, too_hot_afp_code);
  err_flag |= pm_scpq_batif_jeita_en_cfg(pmic_index, PM_SCPQ_BATIF_JEITA_AFP_HOT, charger_config->afp.enable_afp_hot);

  return err_flag;
}

pm_err_flag_type pm_app_chg_check_weak_battery_status()
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint32 battery_voltage = 0;
  int32 battery_current = 0;
  boolean charging_ongoing = FALSE;
  boolean light_on = FALSE;
  static boolean first_loop = TRUE;
  err_flag |= pm_app_chg_output_charging_status();
  
  while(TRUE)
  {
    err_flag = pm_chg_get_vbatt(&battery_voltage);
    err_flag |= pm_chg_get_ibatt(&battery_current);

    if(PM_ERR_FLAG_SUCCESS != err_flag)
    {
      return err_flag;
    }

    pm_log_message("VBAT: %dmV IBAT: %dmA", battery_voltage, battery_current);

    if(battery_voltage > charger_config->dead_battery_threshold)
    {
      break; // continue booting up since the voltage has crossed the threshold
    }
    
    /** This is to ensure enough headroom is available for pre charge fet. May vary during targets and may not need 
    Applicable on Cocos only.
    if Vbat > Vsys_min : vph tracking to 75mv/300mV
    if Vbat < Vsys_min : vph tracking to 100mv/600mV **/
    if(PMIC_IS_PM2250 == pm_get_pmic_model(pm_chg_get_pmic_index()))
    {
	  err_flag |= pm_app_chg_configure_vph_tracking();
	  if(err_flag != PM_ERR_FLAG_SUCCESS)
	  {
	    pm_log_message("Failed to configure VPH Tracking");  
	  }
    }
    
    err_flag = pm_chg_is_charging_ongoing(&charging_ongoing);
    if(PM_ERR_FLAG_SUCCESS != err_flag)
    {
      return err_flag;
    }

    // Since USB charging is by default disabled in some charger PMIC,
    // we need some delay to double check if charging is really not happen.
    if(TRUE == first_loop)
    {
      first_loop = FALSE;
      if(FALSE == charging_ongoing)
      {
        err_flag |= pm_busy_wait(PM_WEAK_BATTERY_CHARGING_DELAY);
        continue;
      }
    }

    if(FALSE == charging_ongoing)
    {
      // Not charging and vbat lower than dead battery charging, shutdown
      err_flag |= pm_device_shutdown();
    }
    else
    {
      // In charging, output charger information. Is it charged by USB or wireless
      // For USB charger, which charger type is connected.
      err_flag |= pm_app_chg_output_charging_status();
      // Delay a certain duration and toggle LED
      err_flag |= pm_busy_wait(PM_WEAK_BATTERY_CHARGING_DELAY);
	  err_flag |= pm_rgb_led_config(PM_RGB_SEGMENT_R, PM_RGB_DIM_LEVEL_MID, light_on); 
      light_on = (light_on == TRUE) ? FALSE : TRUE;

      if(PM_ERR_FLAG_SUCCESS != err_flag)
      {
        return err_flag;
      }

    }
  }

  // Turn off LED after exiting charging
  err_flag |= pm_rgb_led_config(PM_RGB_SEGMENT_R, PM_RGB_DIM_LEVEL_MID, light_on); 

  return err_flag;
}
//check if needed on agatti
pm_err_flag_type pm_sbl_schg_info_to_smem_update()
{
  return PM_ERR_FLAG_SUCCESS; 
}

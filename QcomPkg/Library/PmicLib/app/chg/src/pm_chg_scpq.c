/*! \file
*  
*  \brief  pm_chg.c
*  \details Implementation file for charger API which is able to be used outside PMIC code.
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
#include "pm_chg.h"
#include "pm_scpq_typec.h"
#include "pm_scpq_usb.h"
#include "pm_scpq_chgr.h"
#include "pm_scpq_batif.h"
#include "pm_qgauge.h"
#include "pm_app_chg.h"
#include "pm_bmd.h"
#include "pm_log_utils.h"

#include "pm_target_information.h" 
#include "CoreVerify.h"
#include "adc.h"

uint8 pm_chg_get_pmic_index(void)
{
   pm_chg_charger_config_type *charger_config = (pm_chg_charger_config_type*)pm_target_information_get_specific_info(PM_PROP_CHARGER_CONFIG);
   CORE_VERIFY_PTR(charger_config);
   return charger_config->pmic_index_charger;
}

pm_err_flag_type pm_chg_is_charging_ongoing(boolean* charging)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_scpq_chgr_status_type status;

  err_flag = pm_scpq_chgr_get_chgr_status(pm_chg_get_pmic_index(), &status);
  if(PM_ERR_FLAG_SUCCESS == err_flag)
  {
    // valid power source only means VBUS or wireless charger is connected.
    // We still need to read if charging is disabled/inhibit or not.
    *charging = status.chg_en_status.charging_enable;
  }

  return err_flag;
}

pm_err_flag_type pm_chg_enable_usb_charging(boolean enable)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

  err_flag = pm_scpq_chgr_enable_charging(pm_chg_get_pmic_index(), enable);

  return err_flag;
}


pm_err_flag_type pm_chg_get_batt_id(pm_batt_id_pull_up_type pu_type, uint32 *batt_id_ohms)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  adc_status_type adc_status;
  adc_result_type adc_result;
  const char *channel = NULL;

  if(NULL == batt_id_ohms || pu_type >= PM_BATT_ID_PU_INVALID)
  {
    return PM_ERR_FLAG_INVALID_PARAMETER;
  }

  switch(pu_type)
  {
  case PM_BATT_ID_PU_30K:
    channel = ADC_INPUT_BATT_ID_OHMS_PU_30K;
    break;
  case PM_BATT_ID_PU_100K:
    channel = ADC_INPUT_BATT_ID_OHMS;
    break;
  case PM_BATT_ID_PU_400K:
    channel = ADC_INPUT_BATT_ID_OHMS_PU_400K;
    break;
  default:
    return PM_ERR_FLAG_INVALID_PARAMETER;
  }

  adc_status = adc_read(channel, &adc_result);
  if (adc_status != ADC_STATUS_SUCCESS)
  {
    pm_log_message("ERROR: adc_read()");
    return PM_ERR_FLAG_PERIPHERAL_ERR;
  }

  *batt_id_ohms = adc_result.physical;      

  return err_flag;
}

pm_err_flag_type pm_chg_is_debug_board_present(boolean* present)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  static boolean debug_board_detected = FALSE;
  static boolean debug_board_present = FALSE;
  uint32 battery_id = 0;
  uint32 battery_id_min = 0, battery_id_max = 0;

  if(NULL == present)
  {
    return PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else if(FALSE == debug_board_detected)
  {
    // Read battery ID and compared with the configured debug board ID range
    err_flag = pm_chg_get_batt_id(PM_BATT_ID_PU_30K, &battery_id);
    if(PM_ERR_FLAG_SUCCESS == err_flag)
    {
      pm_app_chg_get_debug_board_id_min_max(&battery_id_min, &battery_id_max);
      pm_log_message("Battery ID: %dOhm", battery_id);
      if((battery_id >= battery_id_min) &&
          (battery_id <= battery_id_max))
      {
        debug_board_present = TRUE;
      }
      else
      {
        debug_board_present = FALSE;
      }
    }

    debug_board_detected = TRUE;
  }

  *present = debug_board_present;

  return err_flag;
}


pm_err_flag_type pm_chg_is_battery_present(boolean* present)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  boolean battery_missing = TRUE;

  if(NULL == present)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    err_flag = pm_bmd_get_battery_missing_rt_status(pm_chg_get_pmic_index(), PM_BMD_BAT_MISS_STS_DEB, &battery_missing);
    *present = battery_missing ? FALSE : TRUE;
  }
  return err_flag;
}


pm_err_flag_type pm_chg_get_vbatt(uint32* voltage_in_mv)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint32 data = 0;

  if(NULL == voltage_in_mv)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    err_flag = pm_qgauge_get_vbat(pm_chg_get_pmic_index(),  &data);
    *voltage_in_mv = (uint32)data ;
  }

  return err_flag;
}

pm_err_flag_type pm_chg_get_ibatt(int32* current_in_ma)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  int32 data = 0;

  if(NULL == current_in_ma)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    err_flag = pm_qgauge_get_ibat(pm_chg_get_pmic_index(), &data);
    *current_in_ma = (uint32) data;
  }

  return err_flag;
}

pm_err_flag_type pm_chg_suspend_usbin(boolean suspend)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

  err_flag = pm_scpq_usb_set_usbin_suspend(pm_chg_get_pmic_index(), PM_SCPQ_USB_USBIN_SUSPEND, suspend);

  return err_flag;
}

pm_err_flag_type pm_app_chg_batteryless_boot_config(void)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;

  err_flag |= pm_scpq_chgr_enable_charging(pm_chg_get_pmic_index(), FALSE);   // Disable charging
  err_flag |= pm_scpq_usb_aicl_options_cfg(pm_chg_get_pmic_index(), PM_SCPQ_USB_AICL_EN, FALSE, USBIN_COLLAPSE_GF_NOT_SET, USBIN_AICL_STEP_NOT_SET);  // Disable AICL
  err_flag |= pm_scpq_chgr_configure_vsysmin(pm_chg_get_pmic_index(), PM_SCPQ_VSYS_MIN_3P6V);     // Increase VSYS_MIN to maximum (3.6V)
  err_flag |= pm_scpq_usb_configure_usb_icl_options(pm_chg_get_pmic_index(), PM_SCPQ_USB_ICL_OPTIONS_USBIN_MODE_CHG, TRUE); // Set to High Current mode 
  err_flag |= pm_scpq_usb_set_icl_cfg(pm_chg_get_pmic_index(), 2000);      // Force 3A input current limit

  return err_flag;
}

pm_err_flag_type pm_chg_get_typec_status(pm_chg_typec_status_type* typec_status)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint32 pmic_index = pm_chg_get_pmic_index();

  if(NULL == typec_status)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    err_flag = pm_scpq_usb_get_typec_status(pmic_index, typec_status);
  }

  return err_flag;
}

pm_err_flag_type pm_chg_get_usb_plugin_status(boolean* usb_plugin_state)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint32 pmic_index = pm_chg_get_pmic_index();

  if(NULL == usb_plugin_state)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    err_flag = pm_scpq_usb_irq_status(pmic_index,  PM_SCPQ_USB_IRQ_USBIN_PLUGIN, PM_IRQ_STATUS_RT, usb_plugin_state );
  }

  return err_flag;
}
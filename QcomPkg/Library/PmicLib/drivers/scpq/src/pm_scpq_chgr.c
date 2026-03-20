/*! \file
*
*  \brief  pm_scpq_chgr.c driver implementation.
*  \details charger driver implementation.
*  &copy;
*  Copyright (c) 2020 Qualcomm Technologies, Inc.  All Rights Reserved.
*  Qualcomm Technologies Proprietary and Confidential.
*/

/*===========================================================================

                        EDIT HISTORY FOR MODULE


when        who    what, where, why
--------    ---    ----------------------------------------------------------
12/02/19    zzx    Initial revision
========================================================================== */

/*===========================================================================

                        INCLUDE FILES

===========================================================================*/
#include "pm_scpq_chgr.h"
#include "pm_scpq_driver.h"

/*===========================================================================
                        MACRO DECLARATIONS
===========================================================================*/

#define ADDRESS(x) (scpq_ptr->base_address + \
                    scpq_ptr->chgr_register->peripheral_offset + \
                    scpq_ptr->chgr_register->x)

#define SLAVE_ID   (scpq_ptr->comm_ptr->slave_id)

#define FLOAT_VOLTAGE_STEP_CONSTANT           20

#define FLOAT_VOLTAGE_MIN 3600
#define VSYSMIN_CFG_MIN   3200
#define VSYSMIN_CFG_MAX   3600

/*===========================================================================

                        FUNCTION DEFINITIONS

===========================================================================*/


pm_err_flag_type pm_scpq_chgr_set_charge_current(uint32 pmic_index, pm_scpq_chgr_current_type charge_current_type, uint32 current)
{
  pm_err_flag_type err_flag  = PM_ERR_FLAG_SUCCESS;
  pm_register_data_type data = 0;
  pm_register_data_type mask = 0;
  pm_register_address_type reg = 0;
  uint32 step_size = 0;
  uint32 max_value = 0;
  uint32 min_value = 0;

  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag =  PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if (charge_current_type >= PM_SCPQ_CHGR_CURRENT_TYPE_INVALID)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    switch (charge_current_type)
    {
    case PM_SCPQ_CHGR_PRE_CHARGE_CURRENT:
      reg = ADDRESS(ipre_cfg);
      mask = 0x07;  // BIT<2:0>
      step_size = 100;
      max_value = 400;
      min_value = 300;
      break;

    case PM_SCPQ_CHGR_FAST_CHARGE_CURRENT:
      reg = ADDRESS(ichg_cfg);
      mask = 0xFF;  // BIT<7:0>
      step_size = 100;
      max_value = 2000;  // max 2A 
      min_value = 0;
      break;

    case PM_SCPQ_CHGR_TERMINATION_CURRENT:
      reg = ADDRESS(chg_term_cfg);
      mask = 0x03;   // BIT<1:0>
      step_size = 100;
      max_value = 400;
      min_value = 100;
      break;

    default:
      return PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
      break;
    }

    if (current < min_value)
    {
      current = min_value;
    }
    else if (current > max_value)
    {
      current = max_value;
    }

    /*rounding and getting corresponding register value*/
    data = ((current - min_value) + (step_size / 2)) / step_size;
    err_flag = pm_comm_write_byte_mask(SLAVE_ID, reg, mask, data, 0);
  }

  return err_flag;
}


pm_err_flag_type pm_scpq_chgr_enable_charging(uint32 pmic_index, boolean enable)
{
  pm_err_flag_type  err_flag  = PM_ERR_FLAG_SUCCESS;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag =  PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else
  {
    pm_register_address_type reg = ADDRESS(chg_en);
    pm_register_data_type data = enable ? 1 : 0;
    pm_register_data_type mask = 0x01;
    err_flag = pm_comm_write_byte_mask(SLAVE_ID, reg, mask, data, 0);
  }

  return err_flag;
}


pm_err_flag_type pm_scpq_chgr_get_chgr_status(uint32 pmic_index, pm_scpq_chgr_status_type *chgr_status)
{
  pm_err_flag_type   err_flag = PM_ERR_FLAG_SUCCESS;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);
  pm_register_data_type data[8] = {0};

  if (NULL == scpq_ptr)
  {
    err_flag =  PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if(NULL == chgr_status)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    pm_register_address_type status_set = ADDRESS(charger_status);
    /*read 8 status register*/
    err_flag = pm_comm_read_byte_array(SLAVE_ID, status_set, 8, data, 0);

    /*charger_status related*/
    chgr_status->charger_status.battery_charger_status = (pm_scpq_battery_charger_status)(data[0] & 0x7);
    chgr_status->charger_status.charger_error_status_bat_ov     = (data[0] & 0x10) ? TRUE : FALSE;
    chgr_status->charger_status.charger_error_status_sft_expire = (data[0] & 0x20) ? TRUE : FALSE;
    chgr_status->charger_status.valid_input_power_source        = (data[0] & 0x80) ? TRUE : FALSE;

    /*chg_en_status related*/
    chgr_status->chg_en_status.enable_chg_sensors  = (data[1] & 0x01) ? TRUE : FALSE;
    chgr_status->chg_en_status.enable_trickle      = (data[1] & 0x02) ? TRUE : FALSE;
    chgr_status->chg_en_status.enable_pre_charging = (data[1] & 0x04) ? TRUE : FALSE;
    chgr_status->chg_en_status.enable_fullon_mode  = (data[1] & 0x08) ? TRUE : FALSE;
    chgr_status->chg_en_status.charging_enable     = (data[1] & 0x10) ? TRUE : FALSE;
    chgr_status->chg_en_status.disable_charging    = (data[1] & 0x20) ? TRUE : FALSE;

    /*vbat_status related*/
    chgr_status->vbat_status.vbatt_lt_2v         = (data[2] & 0x01) ? TRUE : FALSE;
    chgr_status->vbat_status.vbatt_gt_full_on    = (data[2] & 0x02) ? TRUE : FALSE;
    chgr_status->vbat_status.vbatt_gtet_inhibit  = (data[2] & 0x04) ? TRUE : FALSE;
    chgr_status->vbat_status.vbatt_ltet_recharge = (data[2] & 0x08) ? TRUE : FALSE;
    chgr_status->vbat_status.taper_region        = (data[2] & 0x10) ? TRUE : FALSE;
    chgr_status->vbat_status.vbatt_drop_in_fv    = (data[2] & 0x20) ? TRUE : FALSE;
    chgr_status->vbat_status.gf_batt_ov          = (data[2] & 0x80) ? TRUE : FALSE;

    /*vbat_status2 related*/
    chgr_status->vbat_status2.pre_fullon  = (data[3] & 0x02) ? TRUE : FALSE;
    chgr_status->vbat_status2.pre_inhibit = (data[3] & 0x08) ? TRUE : FALSE;
    chgr_status->vbat_status2.taper       = (data[3] & 0x20) ? TRUE : FALSE;
    chgr_status->vbat_status2.pre_ovrv    = (data[3] & 0x80) ? TRUE : FALSE;

    /*ibat_status related*/
    chgr_status->ibat_status.zero_charge_current       = (data[4] & 0x01) ? TRUE : FALSE;
    chgr_status->ibat_status.force_zero_charge_current = (data[4] & 0x02) ? TRUE : FALSE;
    chgr_status->ibat_status.pre_term                  = (data[4] & 0x04) ? TRUE : FALSE;
    chgr_status->ibat_status.icl_incr_req_for_prechg   = (data[4] & 0x80) ? TRUE : FALSE;

    /*vflt_status related*/
    chgr_status->vflt_status = data[5];

    /*not use data[6] for SCPQ_P_CHGR_ICHG_B4_VPH_ALARM*/

    /*ichg_status related*/
    chgr_status->ichg_status = data[7];
  }

  return err_flag;
}

/**This API configures the floating voltage.
Float Voltage = 3.6V + (DATA x 20mV); DATA = 0 .. 50
Float Voltage = [3.6V : 20mV : 4.6V] **/
pm_err_flag_type pm_scpq_chgr_set_float_volt(uint32 pmic_index, uint32 float_volt_mv)
{
  pm_err_flag_type  err_flag  = PM_ERR_FLAG_SUCCESS;
  pm_register_data_type data  = 0x00;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else
  {
    pm_register_address_type fv_cfg = ADDRESS(vflt_cfg);
    if (float_volt_mv < FLOAT_VOLTAGE_MIN)
    {
      data = 0x0;
    }
    else if (float_volt_mv >= 4600)
    {
      data = 0x32;
    }
    else
    {
      /* Float voltage setting = 3.6V + (DATA x 10mV) */
      data = (float_volt_mv - FLOAT_VOLTAGE_MIN) / FLOAT_VOLTAGE_STEP_CONSTANT;
    }

    err_flag = pm_comm_write_byte(SLAVE_ID, fv_cfg, data, 0);
  }

  return err_flag;
}


pm_err_flag_type pm_scpq_chgr_get_scpq_pmic_info(uint32 *pmic_index, uint32 *slave_id, uint32* charger_count, uint32 max_charger)
{
  uint32 i = 0;

  if (NULL == pmic_index || NULL == slave_id || NULL == charger_count)
  {
    return PM_ERR_FLAG_INVALID_PARAMETER;
  }

  *charger_count = 0;
  pm_scpq_get_pmic_info(pmic_index, slave_id, charger_count, max_charger);

  for (i = 0; i < *charger_count; i++)
  {
    if (pmic_index[i] >= PM_MAX_NUM_PMICS || slave_id[i] >= PM_MAX_NUM_SLAVE_IDS)
    {
      return PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
    }
  }

  return PM_ERR_FLAG_SUCCESS;
}


pm_err_flag_type pm_scpq_chgr_configure_vsysmin(uint32 pmic_index, pm_scpq_chgr_vsys_min_type vsysmin_mv)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if(NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else
  {
    pm_register_address_type address = ADDRESS(vsys_min_cfg);
    pm_register_data_type mask = 0x03; // BIT<1:0>
    err_flag = pm_comm_write_byte_mask(SLAVE_ID, address, mask, vsysmin_mv, 0);
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_chgr_configure_pre_charge_vph_tracking(uint32 pmic_index, pm_scpq_chgr_vph_track_sel_type vph_track_sel)
{
	pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
    pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);
    if(NULL == scpq_ptr)
    {
        err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
    }
    else if(vph_track_sel >= PM_SCPQ_CHGR_VPH_TRACK_SEL_INVALID)
    {
        err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
    }
    else
    {
        pm_register_address_type address = ADDRESS(vph_pre_chg_cfg);
        pm_register_data_type mask = 0x01; // BIT<1:0>
		err_flag = pm_comm_write_byte_mask(SLAVE_ID, address, mask, vph_track_sel, 0);
    }
    return err_flag;
}

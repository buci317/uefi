/*! \file
*
*  \brief  pm_scpq_usb.c driver implementation.
*  \details charger driver implementation.
*  &copy;
*  Copyright (c) 2020 Qualcomm Technologies, Inc.  All Rights Reserved.
*  Qualcomm Technologies Proprietary and Confidential.
*/

/*===========================================================================

                        EDIT HISTORY FOR MODULE


when        who    what, where, why
--------    ---    -------------------------------------------------------------
12/02/19    zzx    Initial revision
=============================================================================== */

/*=============================================================================

                        INCLUDE FILES

===============================================================================*/

#include "pm_scpq_driver.h"
#include "pm_scpq_usb.h"
#include "pm_resource_manager.h"

/*===========================================================================
                        MACRO DECLARATIONS
===========================================================================*/
#define ADDRESS(x) (scpq_ptr->base_address + \
                    scpq_ptr->usb_register->peripheral_offset + \
                    scpq_ptr->usb_register->x)

#define SLAVE_ID   (scpq_ptr->comm_ptr->slave_id)

#define PM_SCPQ_USB_USBIN_MAX_CURRENT_LIMIT_CFG_MV      2000
#define PM_SCPQ_USB_USBIN_CURRENT_LIMIT_CFG_STEP_SIZE   100

/*===========================================================================

                        FUNCTION DEFINITIONS

===========================================================================*/
pm_err_flag_type pm_scpq_usb_irq_enable(uint32 pmic_index, pm_scpq_usb_irq_type irq, boolean enable)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_register_address_type irq_reg;
  pm_register_data_type data = 1 << irq;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if (irq >= PM_SCPQ_USB_IRQ_INVALID)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    if (enable)
    {
      irq_reg = ADDRESS(int_en_set);
    }
    else
    {
      irq_reg = ADDRESS(int_en_clr);
    }

    err_flag = pm_comm_write_byte_mask(SLAVE_ID, irq_reg, data, data, 0);
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_usb_irq_clear(uint32  pmic_index, pm_scpq_usb_irq_type irq)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_register_data_type data = 1 << irq;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if (irq >= PM_SCPQ_USB_IRQ_INVALID)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    pm_register_address_type int_latched_clr = ADDRESS(int_latched_clr);
    err_flag = pm_comm_write_byte_mask(SLAVE_ID, int_latched_clr, data, data, 0);
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_usb_irq_set_trigger(uint32 pmic_index, pm_scpq_usb_irq_type irq, pm_irq_trigger_type trigger)
{
  pm_err_flag_type    err_flag    = PM_ERR_FLAG_SUCCESS;
  uint8 mask = 1 << irq;
  pm_register_data_type set_type, polarity_high, polarity_low;
  pm_scpq_data_type *scpq_ptr  = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if (irq >= PM_SCPQ_USB_IRQ_INVALID || trigger >= PM_IRQ_TRIGGER_INVALID)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    pm_register_address_type int_set_type = ADDRESS(int_set_type);
    pm_register_address_type int_polarity_high = ADDRESS(int_polarity_high);
    pm_register_address_type int_polarity_low = ADDRESS(int_polarity_low);

    switch (trigger)
    {
    case PM_IRQ_TRIGGER_ACTIVE_LOW:
      set_type = 0x00;
      polarity_high = 0x00;
      polarity_low = 0xFF;
      break;

    case PM_IRQ_TRIGGER_ACTIVE_HIGH:
      set_type = 0x00;
      polarity_high = 0xFF;
      polarity_low = 0x00;
      break;

    case PM_IRQ_TRIGGER_RISING_EDGE:
      set_type = 0xFF;
      polarity_high = 0xFF;
      polarity_low = 0x00;
      break;

    case PM_IRQ_TRIGGER_FALLING_EDGE:
      set_type = 0xFF;
      polarity_high = 0x00;
      polarity_low = 0xFF;
      break;

    case PM_IRQ_TRIGGER_DUAL_EDGE:
      set_type = 0xFF;
      polarity_high = 0xFF;
      polarity_low = 0xFF;
      break;

    default:
      return PM_ERR_FLAG_INVALID_PARAMETER;
    }

    err_flag = pm_comm_write_byte_mask(SLAVE_ID, int_set_type, mask, set_type, 0);
    err_flag |= pm_comm_write_byte_mask(SLAVE_ID, int_polarity_high, mask, polarity_high, 0);
    err_flag |= pm_comm_write_byte_mask(SLAVE_ID, int_polarity_low, mask, polarity_low, 0);
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_usb_irq_status(uint32 pmic_index, pm_scpq_usb_irq_type irq, pm_irq_status_type type, boolean *status)
{
  pm_err_flag_type    err_flag    = PM_ERR_FLAG_SUCCESS;
  pm_register_data_type data;
  uint8 mask = 1 << irq;
  pm_register_address_type int_sts;
  pm_scpq_data_type *scpq_ptr  = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if (irq >= PM_SCPQ_USB_IRQ_INVALID || type >= PM_IRQ_STATUS_INVALID || NULL == status)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    switch (type)
    {
    case PM_IRQ_STATUS_RT:
      int_sts = ADDRESS(int_rt_sts);
      break;
    case PM_IRQ_STATUS_LATCHED:
      int_sts = ADDRESS(int_latched_sts);
      break;
    case PM_IRQ_STATUS_PENDING:
      int_sts = ADDRESS(int_pending_sts);
      break;
    default:
      return PM_ERR_FLAG_INVALID_PARAMETER;
    }

    err_flag = pm_comm_read_byte_mask(SLAVE_ID, int_sts, mask, &data, 0);
    *status = data ? TRUE : FALSE;
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_usb_get_apsd_status(uint32 pmic_index, pm_scpq_usb_apsd_status_type apsd_status_type, boolean *result)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_register_data_type data = 0;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if (NULL == result || apsd_status_type >= PM_SCPQ_USB_APSD_STATUS_INVALID)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    pm_register_address_type apsd_status = ADDRESS(apsd_status);
    err_flag = pm_comm_read_byte(SLAVE_ID, apsd_status, &data, 0);
    if (PM_ERR_FLAG_SUCCESS == err_flag)
    {
      *result = (data & (0x1 << apsd_status_type)) ? TRUE : FALSE;
    }
  }

  return err_flag;
}


pm_err_flag_type pm_scpq_usb_configure_usb_icl_options(uint32 pmic_index, pm_scpq_usb_icl_options_type icl_options, boolean set_value)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);
  pm_register_data_type data = (set_value) ? 0xFF : 0x00;
  pm_register_data_type mask = 0x1 << icl_options ;

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if (icl_options >= PM_SCPQ_USB_ICL_OPTIONS_INVALID)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    pm_register_address_type usbin_icl_options = ADDRESS(usb_icl_options);
    err_flag = pm_comm_write_byte_mask(SLAVE_ID, usbin_icl_options, mask, data, 0);
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_usb_set_icl_cfg(uint32 pmic_index, uint32 usbin_current_limit)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_register_data_type data = 0x0;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else
  {
    if (usbin_current_limit > PM_SCPQ_USB_USBIN_MAX_CURRENT_LIMIT_CFG_MV)
    {
      data = 100;
    }
    else
    {
      data = (usbin_current_limit + (PM_SCPQ_USB_USBIN_CURRENT_LIMIT_CFG_STEP_SIZE / 2)) / PM_SCPQ_USB_USBIN_CURRENT_LIMIT_CFG_STEP_SIZE;
    }
    pm_register_address_type usbin_current_limit_cfg = ADDRESS(usb_icl_cfg);

    err_flag = pm_comm_write_byte(SLAVE_ID, usbin_current_limit_cfg, data, 0);
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_usb_set_usbin_suspend(uint32 pmic_index, pm_scpq_usb_usb_suspend_type usb_suspend_cfg, boolean set_value)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if(usb_suspend_cfg >= PM_SCPQ_USB_USB_SUSPEND_INVALID)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    pm_register_address_type usb_suspend = ADDRESS(usb_suspend);
    err_flag = pm_comm_write_byte_mask(SLAVE_ID, usb_suspend, (1 << usb_suspend_cfg), set_value ? 0x01 : 0x00, 0);
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_usb_aicl_options_cfg(uint32 pmic_index, pm_scpq_usb_aicl_cfg_type aicl_cfg_type, boolean enable,
                                              pm_scpq_usb_aicl_collapse_gf_sel_type collapse_gf_sel,
                                              pm_scpq_usb_aicl_step_timming_sel_type step_timming_sel)
{
  pm_err_flag_type    err_flag    = PM_ERR_FLAG_SUCCESS;

  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);
  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else if(aicl_cfg_type >= PM_SCPQ_USB_AICL_INVALID)
  {
    err_flag = PM_ERR_FLAG_INVALID_PARAMETER;
  }
  else
  {
    switch(aicl_cfg_type)
    {
    case PM_SCPQ_USB_AICL_COLLAPSE_GF_SEL:
      {
        pm_register_address_type usb_aicl_cfg = ADDRESS(usb_aicl_cfg);
        err_flag = pm_comm_write_byte_mask(SLAVE_ID, usb_aicl_cfg, (3 << PM_SCPQ_USB_AICL_COLLAPSE_GF_SEL), collapse_gf_sel, 0);
        break;
      }

    case PM_SCPQ_USB_AICL_STEP_TIMING_SEL:
      {
        pm_register_address_type usb_aicl_cfg = ADDRESS(usb_aicl_cfg);
        err_flag = pm_comm_write_byte_mask(SLAVE_ID, usb_aicl_cfg, (3 << PM_SCPQ_USB_AICL_STEP_TIMING_SEL), step_timming_sel, 0);
        break;
      }

    case PM_SCPQ_USB_AICL_START_AT_MAX:
    case PM_SCPQ_USB_AICL_HDC_EN:
    case PM_SCPQ_USB_AICL_EXT_BST_EN:
    case PM_SCPQ_USB_AICL_EN:
      {
        pm_register_address_type usb_aicl_cfg = ADDRESS(usb_aicl_cfg);
        pm_register_data_type mask = 0x1 << aicl_cfg_type;
        pm_register_data_type data = enable ? 0xFF : 0x00;
        err_flag = pm_comm_write_byte_mask(SLAVE_ID, usb_aicl_cfg, mask, data, 0);
        break;
      }
    default:
      return PM_ERR_FLAG_INVALID_PARAMETER;
    }
  }

  return err_flag;
}

pm_err_flag_type pm_scpq_usb_enable_icl_override_after_apsd(uint32 pmic_index, boolean enable)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  uint8 mask = 0x10;
  pm_register_data_type data = (enable << 4);
  pm_scpq_data_type *scpq_ptr = pm_scpq_get_data(pmic_index);

  if (NULL == scpq_ptr)
  {
    err_flag = PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
  }
  else
  {
    pm_register_address_type usb_icl_override = ADDRESS(usb_icl_override);
    err_flag = pm_comm_write_byte_mask(SLAVE_ID, usb_icl_override, mask, data, 0);
  }

  return err_flag;
}


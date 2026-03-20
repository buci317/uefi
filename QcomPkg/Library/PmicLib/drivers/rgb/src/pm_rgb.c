/*! \file pm_rgb.c
*  
*  \brief  pm_rgb.c
*  \details Implementation file for CLK resourece type.
*    
*  &copy; Copyright 2012 - 2018 QUALCOMM Technologies Incorporated, All Rights Reserved
*/

/*===========================================================================

EDIT HISTORY FOR MODULE

This document is created by a code generator, therefore this section will
not contain comments describing changes made to the module.

$Header: //components/rel/boot.xf/4.1/QcomPkg/Library/PmicLib/drivers/rgb/src/pm_rgb.c#1 $ 
when       who     what, where, why
--------   ---     ---------------------------------------------------------- 
07/16/14   akm     Comm change Updates
03/31/14   akm     Updated to the latest PMIC driver architecture   
02/27/13   aab     Creation
===========================================================================*/

/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_rgb.h"
#include "pm_rgb_driver.h"

#define ADDRESS(x) (rgb_ptr->rgb_reg_table->base_address + rgb_ptr->rgb_reg_table->x)
#define SLAVE_ID   (rgb_ptr->comm_ptr->slave_id)

pm_err_flag_type pm_rgb_set_voltage_source
(
  uint8                       pmic_chip,
  pm_rgb_which_type           rgb,
  pm_rgb_voltage_source_type  source
)
{
    pm_err_flag_type err_flag = PM_ERR_FLAG__SUCCESS;
    pm_register_address_type reg = 0;
    pm_register_address_type periph_index = (pm_register_address_type)rgb;
    pm_rgb_data_type *rgb_ptr = pm_rgb_get_data(pmic_chip);

    if (rgb_ptr == NULL)
    {
      return PM_ERR_FLAG__FEATURE_NOT_SUPPORTED;
    }

    if (periph_index >= rgb_ptr->num_of_peripherals)
    {
      return PM_ERR_FLAG_INVALID_PARAMETER;
    }

    reg = ADDRESS(src_sel);
    
    switch (source)
    {
      //ToDo: This require update (remove casting enums that doesn't not guarantee sequencing)
      case PM_RGB_VOLTAGE_SOURCE_GND:         source = (pm_rgb_voltage_source_type)0; break;
      case PM_RGB_VOLTAGE_SOURCE_VPH:         source = (pm_rgb_voltage_source_type)1; break;
      case PM_RGB_VOLTAGE_SOURCE_5V:          source = (pm_rgb_voltage_source_type)2; break;
      case PM_RGB_VOLTAGE_SOURCE_MIN_VCHG_5V: source = (pm_rgb_voltage_source_type)3; break;
      default:
        return PM_ERR_FLAG_INVALID_PARAMETER;
    }

    err_flag = pm_comm_write_byte_mask(SLAVE_ID, reg, 0x03, (pm_register_data_type)(source), 0);  // 1:0

    return err_flag;
}


pm_err_flag_type pm_rgb_enable
(
  uint8               pmic_chip,
  pm_rgb_which_type   rgb,
  uint32              rgb_mask,
  boolean             enable
)
{
    pm_err_flag_type err_flag = PM_ERR_FLAG__SUCCESS;
    pm_rgb_data_type *rgb_ptr = pm_rgb_get_data(pmic_chip);
    pm_register_address_type reg_rgb_en_ctl = 0;
    pm_register_address_type periph_index = (pm_register_address_type)rgb;
    pm_register_data_type rgb_en_ctl_val;

    if (rgb_ptr == NULL)
    {
      return PM_ERR_FLAG__FEATURE_NOT_SUPPORTED;
    }
    if (periph_index >= rgb_ptr->num_of_peripherals)
    {
      return PM_ERR_FLAG_INVALID_PARAMETER;
    }
   
    reg_rgb_en_ctl = ADDRESS(en_ctl);
    
	rgb_en_ctl_val = (enable) ?(rgb_mask << 5) : 0x00;
	rgb_mask = rgb_mask << 5;
    err_flag |= pm_comm_write_byte_mask(SLAVE_ID, reg_rgb_en_ctl, rgb_mask, rgb_en_ctl_val, 0);
    return err_flag;
}


pm_err_flag_type pm_rgb_get_status
(
  uint8               pmic_chip,
  pm_rgb_which_type   rgb,
  pm_rgb_status_type  *status
)
{
    pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
    pm_rgb_data_type *rgb_ptr = pm_rgb_get_data(pmic_chip);
    pm_register_address_type periph_index = (pm_register_address_type)rgb;

    pm_register_address_type reg_rgb_en_ctl = 0;
    pm_register_data_type en_ctl_val = 0;
   
    if (rgb_ptr == NULL)
    {
      return PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
    }
    if (periph_index >= rgb_ptr->num_of_peripherals)
    {
      return PM_ERR_FLAG_INVALID_PARAMETER;
    }

    reg_rgb_en_ctl = ADDRESS(en_ctl);

    err_flag  |= pm_comm_read_byte(SLAVE_ID, reg_rgb_en_ctl, &en_ctl_val, 0);

    status->enabled_mask = (en_ctl_val & (1 << 7)) ? PM_RGB_SEGMENT_R : 0;
    status->enabled_mask |= (en_ctl_val & (1 << 6)) ? PM_RGB_SEGMENT_G : 0;
    status->enabled_mask |= (en_ctl_val & (1 << 5)) ? PM_RGB_SEGMENT_B : 0;
    
    return err_flag;
}


/*! \file
 *  \n
 *  \brief  pwm_V6_Config.h 
 *  \details  
 *  \n &copy; Copyright 2012, 2014 QUALCOMM Technologies, Inc. All Rights Reserved
 */

/* =======================================================================
                             Edit History
  This section contains comments describing changes made to this file.
  Notice that changes are listed in reverse chronological order.


when        who     what, where, why
--------    ---     ---------------------------------------------------------- 
08/20/14    al      Updating comm lib
08/29/14    al      KW fixes
05/20/14    al      Architecture update
05/09/14    va      Using common debug and assert Marco
10/16/12    al	    removed unimplemented irq
07/24/12    al      New file
========================================================================== */
/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_pwm_driver.h"
#include "CoreVerify.h"
#include "pm_comm.h"

/*===========================================================================

                        STATIC VARIABLES 

===========================================================================*/

/* Static global variable to store the PWM driver data */
static pm_pwm_data_type *pm_pwm_data_arr[PM_MAX_NUM_PMICS];

static pm_pwm_register_info_type pwm_reg = 
{
	.peripheral_offset = 0x100,
	.pwm_size_clk = 0x41,         
    .pwm_freq_prediv_clk = 0x42,      
    .pwm_type_config = 0x043,          
    .pwm_value_lsb = 0x044,              
    .pwm_value_msb = 0x045,              
    .enable_control = 0x046,             
    .pwm_sync = 0x047,                   
    .sec_access = 0x0D0,                 
    .perph_reset_ctl1 = 0x0D8,         
    .perph_reset_ctl2 = 0x0D9,         
    .perph_reset_ctl3 = 0x0DA,         
    .perph_reset_ctl4 = 0x0DB,         
    .test1 = 0x0E2,         
    .test2 = 0x0E3,         
};
/*===========================================================================

                        FUNCTION DEFINITIONS

===========================================================================*/
void pm_pwm_driver_init(pm_comm_info_type *comm_ptr, peripheral_info_type *peripheral_info, uint8 pmic_index)
{
    pm_pwm_data_type *pwm_ptr = NULL;

    pwm_ptr = pm_pwm_data_arr[pmic_index];

    if (NULL == pwm_ptr)
    {
        pm_malloc( sizeof(pm_pwm_data_type), (void**)&pwm_ptr);
                                                    
        /* Assign Comm ptr */
        pwm_ptr->comm_ptr = comm_ptr;

        /* PWM Register Info - Obtaining Data through dal config */
        pwm_ptr->pwm_reg_table = &pwm_reg;
        CORE_VERIFY_PTR(pwm_ptr->pwm_reg_table);

		pwm_ptr->base_address = peripheral_info->base_address;
        pwm_ptr->num_of_peripherals = pm_target_information_get_periph_count_info(PM_PROP_PWM_NUM, pmic_index);
        CORE_VERIFY(pwm_ptr->num_of_peripherals != 0);

        pm_pwm_data_arr[pmic_index] = pwm_ptr;
    }
}

pm_pwm_data_type* pm_pwm_get_data(uint8 pmic_index)
{
    if(pmic_index < PM_MAX_NUM_PMICS)
    {
        return pm_pwm_data_arr[pmic_index];
    }
    return NULL;
}

uint8 pm_pwm_get_num_peripherals(uint8 pmic_index)
{
  if((pmic_index < PM_MAX_NUM_PMICS)
     && (pm_pwm_data_arr[pmic_index] !=NULL)
    )
  {
      return pm_pwm_data_arr[pmic_index]->num_of_peripherals;
  }

  return 0;
}


/*! \file
*  
*  \brief  pm_app_rgb_led.c
*  \details Implementation file for rgb led resourece type.
*    
*  &copy; Copyright 2013-2018 QUALCOMM Technologies Incorporated, All Rights Reserved
*/

/*===========================================================================

EDIT HISTORY FOR MODULE

This document is created by a code generator, therefore this section will
not contain comments describing changes made to the module.

$Header: //components/rel/boot.xf/4.1/QcomPkg/Library/PmicLib/app/rgb/src/pm_app_rgb.c#3 $ 
when       who     what, where, why
--------   ---     ---------------------------------------------------------- 
12/17/14   pxm    Update pm_rgb_led_config and add pm_rgb_led_enable API
06/24/14   aab     Cleaned up and added support for PMI8994
03/13/13   aab     Creation
===========================================================================*/

/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_rgb.h"
#include "pm_lpg.h"
#include "pm_pwm.h"
#include "pm_err_flags.h"
#include "pm_version.h"
#include "pm_target_information.h"
#include "CoreVerify.h"
#include "pm_app_rgb.h"
/**Get PWM channel corresponding to RGB segment; Each color has unique bit set which can be used to get the PWM channel from target specific config
For RGB_SEGMENT_R = 0x04 -> PM_PWM_RESOURCE_PWM_1
	RGB_SEGMENT_G = 0x02 -> PM_PWM_RESOURCE_PWM_2
	RGB_SEGMENT_B = 0x01 -> PM_PWM_RESOURCE_PWM_3
**/
static uint32 pm_get_pwm_channel_id(uint32 rgb_mask)
{
	return (rgb_mask > 1)? 1 + pm_get_pwm_channel_id(rgb_mask/2): 0;
}

pm_err_flag_type pm_rgb_led_config
(
    uint32                     rgb_mask,
    uint32                     dim_level,
    boolean                    enable_rgb
)
{
    pm_err_flag_type err_flag = PM_ERR_FLAG__SUCCESS;
	boolean is_rgb_periph_present = FALSE; 
	uint32 device_index;
	pm_pwm_resource_type pwm_channel;
	    
	if(rgb_mask != PM_RGB_SEGMENT_R && rgb_mask != PM_RGB_SEGMENT_G && rgb_mask != PM_RGB_SEGMENT_B)
    {
        return PM_ERR_FLAG_INVALID_PARAMETER;
    }
	//Get PWM channel corresponding to passed RGB segment 
	pm_rgb_specific_data_type *cfg_ptr =  (pm_rgb_specific_data_type *)pm_target_information_get_specific_info(PM_PROP_RGB_SPECIFIC_DATA);
    CORE_VERIFY_PTR(cfg_ptr);
	
	device_index = cfg_ptr->rgb_pmic;
	is_rgb_periph_present = cfg_ptr->is_rgb_periph_present;
	pwm_channel = cfg_ptr->led_pwm_rsc[pm_get_pwm_channel_id(rgb_mask)];
	
    if(pwm_channel >= PM_PWM_RESOURCE_PWM_INVALID)
    {
        return PM_ERR_FLAG_INVALID_PARAMETER;
    }

    if(dim_level > PM_RGB_DIM_LEVEL_MAX)
    {
        return PM_ERR_FLAG_INVALID_PARAMETER;
    }

    if(enable_rgb) 
    {
        err_flag = pm_pwm_clock_config(device_index, pwm_channel, PM_PWM_SIZE__9BIT, PM_PWM_CLK__19_2_MHZ, PM_PWM_PRE_DIV_1 , PM_PWM_FREQ_EXPO_5 );  //Select 19.2 MHz clock
        if (err_flag != PM_ERR_FLAG__SUCCESS) return err_flag;

        err_flag = pm_pwm_glitch_removal(device_index, pwm_channel, FALSE); //glitch removal
        if (err_flag != PM_ERR_FLAG__SUCCESS) return err_flag;

        err_flag = pm_pwm_set_pwm_value(device_index, pwm_channel, dim_level);  //Configure DIM level 0x100
        if (err_flag != PM_ERR_FLAG__SUCCESS) return err_flag;

        err_flag = pm_pwm_enable_pwm(device_index, pwm_channel, TRUE); //enable PWM
        if (err_flag != PM_ERR_FLAG__SUCCESS) return err_flag;
    }
	else
	{
		err_flag = pm_pwm_enable_pwm(device_index, pwm_channel, FALSE); //disable PWM
        if (err_flag != PM_ERR_FLAG__SUCCESS) return err_flag;
	}
	if(is_rgb_periph_present)
	{
    err_flag = pm_rgb_enable(device_index, PM_RGB_1, rgb_mask, enable_rgb); //Turn ON/OFF RGB LED
	}
    return err_flag;
}


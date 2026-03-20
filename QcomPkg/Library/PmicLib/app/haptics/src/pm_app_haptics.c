/*! \file
*  
*  \brief  pm_app_haptics.c
*  \details Implementation file for rgb led resourece type.
*    
*  &copy; Copyright 2017 QUALCOMM Technologies Incorporated, All Rights Reserved
*/

/*===========================================================================

EDIT HISTORY FOR MODULE

This document is created by a code generator, therefore this section will
not contain comments describing changes made to the module.


when       who     what, where, why
--------   ---     ---------------------------------------------------------- 
04/26/17   aab     Creation
===========================================================================*/

/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_err_flags.h"
#include "pm_resources_and_types.h"
#include "pm_haptics.h"
#include "pm_app_haptics.h"
#include "pm_target_information.h"
#include "device_info.h"
#include "CoreVerify.h"
#include "pm_haptics_driver.h"
#include "pm_vib_driver.h"

pm_err_flag_type  
pm_app_haptics_vib_ctrl(pm_on_off_type state) 
{ 
   pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS; 
   pm_haptics_vibrate_type vibrate = PM_HAPTICS_INVALID;
   uint16 pm_vib_drv_volt = 0;
   boolean enable = FALSE;
   uint8 pmic_index = 0;
   // Get pmic index for haptics peripheral
   pm_device_index_type *device_index_ptr = pm_target_information_get_specific_info(PM_PROP_PM_DEVICE_INDEX_DATA);;
   CORE_VERIFY_PTR(device_index_ptr);
   pmic_index = device_index_ptr->haptics_pmic_index;
   
   //check if haptics/vib present on this pmic
   pm_haptics_data_type *haptics_ptr = pm_haptics_get_data(pmic_index);
   pm_vib_data_type *vib_ptr = pm_vib_get_data(pmic_index);
   if(NULL == haptics_ptr && NULL == vib_ptr)
   {
	   	return PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
   }
   
   if ((state != PM_ON) && (state != PM_OFF))
   {
      return PM_ERR_FLAG_INVALID_PARAMETER; 
   }
   
   if(haptics_ptr != NULL)
   {
	   vibrate = (state == PM_ON)? PM_HAPTICS_PLAY : PM_HAPTICS_PAUSE;
	   err_flag |= pm_haptics_play(pmic_index, vibrate);
	   err_flag |= pm_haptics_enable(pmic_index, state); 
   }
   else if(vib_ptr != NULL)
   {
	   pm_vib_drv_volt = (state == PM_ON)? 3000 : 1200;
	   enable = (state == PM_ON)? TRUE : FALSE;
	   err_flag |= pm_vib_set_volt(pmic_index,PM_VIB__1,pm_vib_drv_volt);
	   err_flag |= pm_vib_enable(pmic_index,PM_VIB__1,PM_VIB_MODE__MANUAL,enable);
   }
   else
   {
	   return PM_ERR_FLAG_FEATURE_NOT_SUPPORTED;
   }
   
   return err_flag; 
}


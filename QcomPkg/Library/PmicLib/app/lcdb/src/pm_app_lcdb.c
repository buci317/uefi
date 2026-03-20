/*! \file
*  
*  \brief  pm_app_lcdb.c
*  \details Implementation file for LCDB resource type.
*    
*  &copy; Copyright 2020 QUALCOMM Technologies Incorporated, All Rights Reserved
*/

/*===========================================================================

EDIT HISTORY FOR MODULE

This document is created by a code generator, therefore this section will
not contain comments describing changes made to the module.

when       who     what, where, why
--------   ---     ---------------------------------------------------------- 
05/12/20   st      Add api to support lcdb soft start(CR2484868).
===========================================================================*/

/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_lcdb.h"
#include "pm_err_flags.h"
#include "pm_utils.h"
#include "pm_target_information.h"
#include "CoreVerify.h"

pm_err_flag_type pm_lcdb_set_output_volt_soft_start
(
  uint32 device_index, 
  int32 ldo_mv, 
  int32 ncp_mv, 
  boolean symmetry_ok 
)
{
  pm_err_flag_type err_flag = PM_ERR_FLAG_SUCCESS;
  int32 curr_ldo_volt = 0;
  int32 curr_ncp_volt = 0;
  boolean vreg_ok = FALSE;
  pm_lcdb_specific_data_type *cfg_ptr =  (pm_lcdb_specific_data_type *)pm_target_information_get_specific_info (PM_PROP_LCDB_SPECIFIC_DATA);
  CORE_VERIFY_PTR(cfg_ptr);
	
  /**If soft start is not needed or requested voltage is below 4.5V then directly set the voltage; no delay required**/
  if((FALSE == cfg_ptr->lcdb_soft_start_needed) || (ldo_mv <= cfg_ptr->lcdb_ldo_min_volt && ncp_mv <= cfg_ptr->lcdb_ncp_min_volt))
  {
    err_flag |= pm_lcdb_set_output_volt(device_index, ldo_mv, ncp_mv, symmetry_ok);
	return err_flag;
  }
    
  /** start with setting the min voltage, enable LCDB and wait for delay specified in target config **/
  err_flag |= pm_lcdb_set_boost_output_volt(device_index, ldo_mv, ncp_mv, symmetry_ok);
  err_flag |= pm_lcdb_set_ldo_ncp_output_volt(device_index, cfg_ptr->lcdb_ldo_min_volt, cfg_ptr->lcdb_ncp_min_volt, symmetry_ok);
  
  err_flag |= pm_lcdb_config_enable_ctrl(device_index, PM_LCDB_ENABLE_CTL_MODULE_EN, TRUE);
  pm_busy_wait(cfg_ptr->lcdb_wait_time*1000); //10ms
  
  err_flag |= pm_lcdb_vreg_ok(device_index, &vreg_ok);
  if(err_flag == PM_ERR_FLAG_SUCCESS && vreg_ok != TRUE)
  {
    return PM_ERR_FLAG_FAILURE;
  }
	
  curr_ldo_volt =  cfg_ptr->lcdb_ldo_min_volt;
  curr_ncp_volt =  cfg_ptr->lcdb_ncp_min_volt;
	
  /** Increase voltage in steps with delay of 1ms **/
  while( ldo_mv > curr_ldo_volt && ncp_mv < curr_ncp_volt)
  {
	curr_ldo_volt = curr_ldo_volt + cfg_ptr->lcdb_step_size;
	curr_ncp_volt = curr_ncp_volt - cfg_ptr->lcdb_step_size;
		
	err_flag |= pm_lcdb_set_ldo_ncp_output_volt(device_index, curr_ldo_volt, curr_ncp_volt, symmetry_ok);
		
	pm_busy_wait(1000);
  }
	
  return err_flag;
}

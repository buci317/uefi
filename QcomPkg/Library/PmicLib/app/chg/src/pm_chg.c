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
#include "pm_schg_typec.h"
#include "pm_schg_usb.h"
#include "pm_schg_chgr.h"
#include "pm_schg_batif.h"
#include "pm_qgauge.h"
#include "pm_app_chgr.h"
#include "pm_bmd.h"
#include "pm_log_utils.h"

#include "pm_target_information.h" 
#include "CoreVerify.h"
#include "adc.h"
#include "pm_device.h"

uint8 pm_chg_get_pmic_index(void)
{
  if( (pm_is_target_pre_silicon() == TRUE) && (pm_is_pmic_present(PMIC_A) == FALSE) )
  {
    //During Presil for Rumi with no Pmic dc return Primary Pmic index
    return 0; 
  }
  else
  {
     pm_sbl_schg_specific_data_type *chg_param_ptr = (pm_sbl_schg_specific_data_type*)pm_target_information_get_specific_info(PM_PROP_SBL_CHG_SPECIFIC_DATA);
     CORE_VERIFY_PTR(chg_param_ptr);
     return chg_param_ptr->pmic_index_charger;
  }
}

 pm_err_flag_type pm_chg_get_typec_status(pm_chg_typec_status_type* typec_status)
{
  return PM_ERR_FLAG_SUCCESS;
}

pm_err_flag_type pm_chg_get_usb_plugin_status(boolean* usb_plugin_state)
{
  return PM_ERR_FLAG_SUCCESS;
} 
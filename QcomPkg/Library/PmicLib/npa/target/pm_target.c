/*! \file pm_target_information.c
*  
*  \brief This file contains target specific PMIC settings common across processors.
*  \n   
*  &copy; Copyright 2012-2014 QUALCOMM Technologies Incorporated, All Rights Reserved
*/

/*===========================================================================

                        EDIT HISTORY FOR MODULE

  This document is created by a code generator, therefore this section will
  not contain comments describing changes made to the module.

$Header: //components/rel/boot.xf/4.1/QcomPkg/Library/PmicLib/npa/target/pm_target.c#1 $ 

===========================================================================*/

/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_target.h"
#include "CoreVerify.h"
#include "DALSys.h"
#include "pm_dal_prop_ids.h"
#include "pm_target_information.h"
/*===========================================================================

                        STATIC VARIABLES 

===========================================================================*/\
static pm_npa_pam_data_type *pam_data = NULL;
pm_npa_pam_data_type *pm_pam_data = NULL;

void
pm_target_info_init(void)
{
  pm_pam_data = pm_target_get_pam_data();
  CORE_VERIFY_PTR(pm_pam_data);
  }
pm_npa_pam_data_type*
pm_target_get_pam_data(void)
{
  pam_data = (pm_npa_pam_data_type*)
            pm_target_information_get_specific_info(PM_PROP_PAM_DATA);
  return pam_data;
}

pm_npa_pam_data_type*
pm_target_info_pam_data(void)
{
  return pm_pam_data;
}


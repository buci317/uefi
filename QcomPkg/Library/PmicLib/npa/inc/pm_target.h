#ifndef __PM_TARGET_H__
#define __PM_TARGET_H__

/*! \file pm_target.h 
*  \n
*  \brief
*  \n  
*  \n &copy; Copyright 2018 QUALCOMM Technologies Incorporated, All Rights Reserved
*/

/*===========================================================================

                EDIT HISTORY FOR MODULE

  This document is created by a code generator, therefore this section will
  not contain comments describing changes made to the module over time.

$Header: //components/rel/boot.xf/4.1/QcomPkg/Library/PmicLib/npa/inc/pm_target.h#1 $ 

===========================================================================*/
#include "pm_err_flags.h"
#include "pm_npa_device.h"
/*===========================================================================

                     FUNCTION DECLARATION 

===========================================================================*/


/*! \brief Returns pointer to correct pam data based on platform
 *  \param[in] None
 *
 *  \return Pointer to pam data
 */
pm_npa_pam_data_type*
pm_target_get_pam_data(void);

/*! \brief Gets pam data pointer
 *  
 *  \return Pam data pointer
 */
pm_npa_pam_data_type*
pm_target_info_pam_data(void);

/*! \brief This function initializes the target/PMIC related information.
 *  \param[in] None
 *
 *  \return None.
 *
 *  <b>Dependencies</b>
 *  \li DAL framework.
 */
void 
pm_target_info_init(void);

/*! \brief This function returns the target specific props information for the parameter specified property id.
 *
 *  \param[in] prop_id: Property id.
 *
 *  \return A pointer to the information.
 *
 *  <b>Dependencies</b>
 *  \li pm_init() .
 */
void* 
pm_target_info_get_prop_info(const char* prop_id);

#endif //__PM_TARGET_H__



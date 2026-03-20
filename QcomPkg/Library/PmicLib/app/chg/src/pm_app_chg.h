#ifndef __PM_APP_CHG_H__
#define __PM_APP_CHG_H__

/*! \file
*  \n
*  \brief  pm_app_chg.h PMIC charger app RELATED DECLARATION 
*  \details  This header file contains functions and variable declarations 
*  to support Qualcomm charger module.
*  \n &copy; Copyright 2020 QUALCOMM Technologies Incorporated, All Rights Reserved.
*/

/* =======================================================================
                                Edit History
This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.


when        who    what, where, why
--------    ---    ---------------------------------------------------------- 
02/20/2020  xp     Initial version. 
========================================================================== */

/*===========================================================================

                        INCLUDE FILES

===========================================================================*/
#include "com_dtypes.h"
#include "pm_err_flags.h"
#include "pm_resources_and_types.h"
#include "UsbSharedLib.h"
/*===========================================================================

                        TYPE DEFINITIONS

===========================================================================*/

/*
 * Init for charger application. All the functions here should be called after this.
 */
pm_err_flag_type pm_app_chg_init();



pm_err_flag_type pm_app_chg_apply_charger_config(void);



void pm_app_chg_get_debug_board_id_min_max(uint32* min, uint32* max);

pm_err_flag_type pm_app_chg_check_weak_battery_status();

pm_err_flag_type pm_app_chg_configure_icl(qusb_chg_detect_type usb_charger_type);

pm_err_flag_type pm_app_chg_configure_vph_tracking();

#endif /*__PM_APP_CHG_H__*/


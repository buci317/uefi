#ifndef __PM_CHG_H__
#define __PM_CHG_H__

/*! \file
*  \n
*  \brief  pm_chg.h PMIC-SCHG MODULE RELATED DECLARATION 
*  \details  This header file contains common functions and variable declarations 
*  to support Qualcomm PMIC SCHG (Switch-Mode Battery Charger) module.
*  The structure, pm_chg_info_type, defined in this file is shared with XBL Core.
*  \n &copy; Copyright 2016-2020 QUALCOMM Technologies Inc, All Rights Reserved
*/

/* =======================================================================
                                Edit History
This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.


when       who    what, where, why
--------   ---    ---------------------------------------------------------- 
03/05/18   va     adding uefi charger fw mode flag for charger fw
07/01/16   aab    Initial version. 
========================================================================== */
#include "com_dtypes.h"
#include "pm_err_flags.h"


/*===========================================================================

                        TYPE DEFINITIONS 

===========================================================================*/

typedef struct
{
  uint32  version;        /**< Version Info */
  int32   sbl_entry_mV;   /**< XBL loader entry Mv*/
  int32   sbl_entry_soc;  /**< XBL loader entry Soc; if in case the integrity bit is already set */
  int32   uefi_entry_mV;  /**< XBL Core Entry Mv*/
  int32   uefi_entry_soc; /**< XBL Core entry Soc */
  int32   uefi_exit_mV;   /**< XBL Core exit Mv*/
  int32   uefi_exit_soc;  /**< XBL Core Exit Soc */
  uint32  uefi_charger_fw_mode; /**< uefi_charger_fw_mode */
}pm_chg_info_type;
typedef enum
{
  PM_CHARGER_PORT_SDP_CHARGER,    // Standard Downstream Port
  PM_CHARGER_PORT_OCP_CHARGER,    // Other charging port
  PM_CHARGER_PORT_CDP_CHARGER,    // Charging Downstream Port
  PM_CHARGER_PORT_DCP_CHARGER,    // Dedicated Charging Port
  PM_CHARGER_PORT_FLOAT_CHARGER,  // Float charging port
  PM_CHARGER_PORT_QC_2P0_CHARGER, // Quick charger 2.0
  PM_CHARGER_PORT_QC_3P0_CHARGER, // Quick charger 3.0
  PM_CHARGER_PORT_TYPE_INVALID
} pm_chg_charger_port_type;

typedef enum
{
  PM_CHG_TYPEC_ORIENTATION_RESERVED,
  PM_CHG_TYPEC_ORIENTATION_PLUG_UNFLIP,      // CC1 is connected
  PM_CHG_TYPEC_ORIENTATION_PLUG_FLIP,        // CC2 is connected
  PM_CHG_TYPEC_ORIENTATION_PLUG_OPEN,
  PM_CHG_TYPEC_ORIENTATION_PLUG_INVALID
} pm_chg_typec_orientation;
typedef enum
{
  PM_CHG_TYPEC_ROLE_NONE,
  PM_CHG_TYPEC_ROLE_DFP,
  PM_CHG_TYPEC_ROLE_UFP,
  PM_CHG_TYPEC_ROLE_INVALID
} pm_chg_typec_port_role_type;
typedef enum
{
  PM_TYPEC_CURR_ADV_RESERVED,
  PM_TYPEC_CURR_ADV_2A,           // Current advertisement 3.0A
  PM_TYPEC_CURR_ADV_1P5A,         // Current advertisement 1.5A
  PM_TYPEC_CURR_ADV_STD,          // Current advertisement STD TypeC USB Power
  PM_TYPEC_CURR_ADV_INVALID,
}pm_chg_typec_curr_adv_type;
typedef enum
{
  PM_CHG_TYPEC_UFP_RESERVED,
  PM_CHG_TYPEC_UFP_UNATTACHED,                  // OPEN OPEN
  PM_CHG_TYPEC_UFP_ATTACHED,                    // RD OPEN
  PM_CHG_TYPEC_UFP_NOT_ATTACHED_POWER_CABLE,    // RA OPEN
  PM_CHG_TYPEC_UFP_ATTACHED_POWER_CABLE,        // RD RA
  PM_CHG_TYPEC_UFP_AUDIO_ADAPTER,               // RA RA
  PM_CHG_TYPEC_UFP_DEBUG_ACCESSORY,             // RD RD
  PM_CHG_TYPEC_UFP_INVALID
} pm_chg_typec_ufp_type;
typedef struct
{
  pm_chg_typec_orientation        cc_out_sts;
  pm_chg_typec_curr_adv_type      dfp_curr_adv;
  pm_chg_typec_ufp_type           ufp_conn_type;
  boolean                         vbus_sts;
  boolean                         vbus_err_sts;
  boolean                         debounce_done_sts;
  boolean                         vconn_oc_sts;
  boolean                         ccout_out_hiz_sts;
} pm_chg_typec_status_type;


typedef struct
{
  uint32 min_in_ohm;
  uint32 max_in_ohm;
} pm_chg_debug_board_batt_id_range_type;

typedef struct
{
  int32 too_hot_afp_threshold;
  boolean enable_afp_hot;
  int32 too_cold_afp_threshold;
  boolean enable_afp_cold;
} pm_chg_afp_threshold_type;

typedef struct
{
  uint32 pmic_index_charger;
  uint32 dead_battery_threshold;
  pm_chg_debug_board_batt_id_range_type debug_board_id_range;
  pm_chg_afp_threshold_type afp;
} pm_chg_charger_config_type;

pm_err_flag_type pm_chg_is_battery_present(boolean* present);

pm_err_flag_type pm_chg_get_charger_port_type(pm_chg_charger_port_type* charger_type);

pm_err_flag_type pm_chg_get_vbatt(uint32* voltage_in_mv);

pm_err_flag_type pm_chg_get_ibatt(int32* current_in_ma);

//pm_err_flag_type pm_chg_typec_get_port_role(pm_chg_typec_port_role_type* role);

pm_err_flag_type pm_chg_get_typec_status(pm_chg_typec_status_type* typec_status);

pm_err_flag_type pm_chg_is_debug_board_present(boolean* present);

pm_err_flag_type pm_chg_is_charging_ongoing(boolean* charging);

pm_err_flag_type pm_chg_enable_usb_charging(boolean enable);

uint8 pm_chg_get_pmic_index(void);

pm_err_flag_type pm_chg_suspend_usbin(boolean suspend);

pm_err_flag_type pm_app_chg_batteryless_boot_config(void);

pm_err_flag_type pm_chg_get_usb_plugin_status(boolean* usb_plugin_state);


#endif /* __PM_CHG_H__ */


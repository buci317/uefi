#ifndef __PM_SCPQ_BATIF_H__
#define __PM_SCPQ_BATIF_H__

/*! \file
 *  \n
 *  \brief  pm_scpq_batif.h PMIC-SCPQ MODULE RELATED DECLARATION
 *  \details  This header file contains functions and variable declarations
 *  to support Qualcomm PMIC SCPQ BAT IF (Switch-Mode Battery Charger) module. The
 *  Switched-Mode Battery Charger (SCPQ OTG) module includes a buck regulated
 *  battery charger with integrated switches. The SCPQ OTG module, along with the
 *  Over Voltage Proection (OVP) module will majorly be used by charger
 *  appliation for charging Li-Ion batteries with high current (up to 2A).
 *  \n &copy;
 *  Copyright (c) 2020 Qualcomm Technologies, Inc.  All Rights Reserved.
 *  Qualcomm Technologies Proprietary and Confidential.
 */

/*===========================================================================

                        EDIT HISTORY FOR MODULE


when        who    what, where, why
--------    ---    ----------------------------------------------------------
12/02/19    zzx    Initial revision
========================================================================== */
#include "com_dtypes.h"
#include "pm_err_flags.h"
#include "pm_resources_and_types.h"

/*===========================================================================

                        TYPE DEFINITIONS

===========================================================================*/


/*! \enum pm_scpq_irq_bit_field_type
   \brief different types of irq bit fields of by smbch_bat_if irq module
*/
typedef enum {
  PM_SCPQ_BATIF_BAT_TEMP,
  PM_SCPQ_BATIF_BAT_THERM_OR_ID_MISSING,
  PM_SCPQ_BATIF_BAT_LOW,
  PM_SCPQ_BATIF_BAT_OV,
  PM_SCPQ_BATIF_BSM_ACTIVE,
  PM_SCPQ_BATIF_BATIF_5,
  PM_SCPQ_BATIF_BATIF_6,
  PM_SCPQ_BATIF_BATIF_7,
  PM_SCPQ_BATIF_IRQ_INVALID
}pm_scpq_batif_irq_type;

typedef enum {
  PM_SCPQ_BAT_MISS_SRC_CFG_PIN_SRC_EN,
  PM_SCPQ_BAT_MISS_SRC_CFG_INVALID
}pm_scpq_batif_bat_miss_src_cfg_type;

typedef enum {
  PM_SCPQ_BATIF_LOW_BATTERY_THRESH_3P4,
  PM_SCPQ_BATIF_LOW_BATTERY_THRESH_3P5,
  PM_SCPQ_BATIF_LOW_BATTERY_THRESH_3P6,
  PM_SCPQ_BATIF_LOW_BATTERY_THRESH_3P7,
  PM_SCPQ_BATIF_LOW_BATTERY_THRESH_INVALID
}pm_scpq_batif_low_battery_threshold;

typedef enum
{
	PM_SCPQ_BATIF_JEITA_THRESHOLD_HOT,            /** <Soft Hot Jeita Threshold              >*/
	PM_SCPQ_BATIF_JEITA_THRESHOLD_COLD,           /** <Soft Cold Jeita Threshold             >*/
	PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_HOT,        /** <Hard Hot Jeita Threshold              >*/
	PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_COLD,       /** <Hard COld Jeita Threshold             >*/
	PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_HOT_AFP,    /** <AFP Hot Jeita Threshold               >*/
	PM_SCPQ_BATIF_JEITA_THRESHOLD_TOO_COLD_AFP,   /** <AFP Cold Jeita Threshold              >*/
	PM_SCPQ_BATIF_JEITA_THRESHOLD_INVALID         /** < Invalid                              >*/
}pm_scpq_batif_jeita_threshold_type;

typedef enum
{
  PM_SCPQ_BATIF_JEITA_AFP_COLD = 6,
  PM_SCPQ_BATIF_JEITA_AFP_HOT  = 7,
  PM_SCPQ_BATIF_JEITA_INVALID
}pm_scpq_batif_jeita_en_cfg_type;

typedef struct
{
  boolean bat_temp_status_afp_cold;
  boolean bat_temp_status_too_cold;
  boolean bat_temp_status_cool;
  boolean bat_temp_status_warm;
  boolean bat_temp_status_too_hot;
  boolean bat_temp_status_afp_hot;
  boolean reserved1;
  boolean reserved2;
}pm_scpq_batif_bat_temp_status;
/*===========================================================================

                 SCPQ BAT_IF DRIVER FUNCTION PROTOTYPES

===========================================================================*/

/*Enable Pmic Ship Mode */
/**
 * @brief This function Enables Pmic Ship Mode.
 *
 * @details
 *  This function Enables Pmic Ship Mode.
 *
 * @param[in] pmic_index:  The pmic_index of charger module.
 *
 * @return  pm_err_flag_type
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 *
 */
pm_err_flag_type pm_scpq_batif_enable_shipmode(uint32 pmic_index);

/**
 * @brief This function enables automatic fault protection 
 * 
 * @details
 *  This function enables automatic fault protection 
 * 
 * @param[in] pmic_index:  The pmic_index of charger module.
 *
 * @return  pm_err_flag_type 
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 *
 */
pm_err_flag_type pm_scpq_batif_enable_afp(uint32 pmic_index);

/**
 * @brief This function enables IRQ
 *
 * @details
 *  This function enables IRQ
 *
 * @param[in] pmic_index:  The pmic_index of charger module.
 * @param[in] irq:         Refer #pm_scpq_batif_irq_type for details.
 *
 *
 * @return  pm_err_flag_type
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 *
 */
pm_err_flag_type pm_scpq_batif_irq_enable(uint32 pmic_index, pm_scpq_batif_irq_type irq, boolean enable);


/**
 * @brief This function clears the SCPQ irq
 *
 * @details
 *  This function clears the SCPQ irq
 *
 * @param[in] pmic_index:  The pmic_index of charger module.
 * @param[in] irq:         Refer #pm_scpq_batif_irq_type for details.
 *
 *
 * @return  pm_err_flag_type
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 *
 */
pm_err_flag_type pm_scpq_batif_irq_clear(uint32  pmic_index, pm_scpq_batif_irq_type irq);

/**
 * @brief This function configures the SCPQ irq trigger
 *
 * @details
 *  This function configures the SCPQ irq trigger
 *
 * @param[in] pmic_index:  The pmic_index of charger module.
 * @param[in] irq:         Refer #pm_scpq_batif_irq_type for details.
 *
 *
 * @return  pm_err_flag_type
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 *
 */
pm_err_flag_type pm_scpq_batif_irq_set_trigger(uint32 pmic_index, pm_scpq_batif_irq_type irq, pm_irq_trigger_type trigger);


/**
 * @brief This function configures the SCPQ for irq
 *
 * @details
 *  This function configures the SCPQ for irq
 *
 * @param[in] pmic_index:  The pmic_index of charger module.
 * @param[in] irq:         Refer #pm_scpq_batif_irq_type for details
 *
 *
 * @return  pm_err_flag_type
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 *
 */
pm_err_flag_type pm_scpq_batif_irq_status(uint32 pmic_index, pm_scpq_batif_irq_type irq, pm_irq_status_type type, boolean *status);


/**
 * @brief This function configures battery missing source
 *
 * @details
 *  This function configures battery missing source
 *
 * @param[in] pmic_index:    The pmic_index of charger module.
 * @param[in] bat_miss_cfg:  Battery missing config type, Refer #pm_scpq_batif_bat_miss_src_cfg_type for details
 * @param[in] enable:        FALSE: 0, TRUE: 1
 *
 * @return  pm_err_flag_type
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 *
 */
pm_err_flag_type pm_scpq_batif_cfg_batt_missing_src(uint32 pmic_index, pm_scpq_batif_bat_miss_src_cfg_type bat_miss_cfg, boolean enable);

/**
 * @brief This function sets jeita thds 
 * 
 * @details
 *  This function sets jeita thds  
 * 
 * @param[in] pmic_index:  The pmic_index of charger module.
 *            threshold_type : pm_schgl_batif_jeita_threshold_type
 * @return  pm_err_flag_type 
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 */
pm_err_flag_type pm_scpq_batif_set_jeita_threshold_value(uint32 pmic_index, pm_scpq_batif_jeita_threshold_type threshold_type, uint32 jeita_threshold);

/**
 * @brief This function set jeita too hot/cold enable or not
 * 
 * @details
 *  This function sets SCHG_L_BATIF_JEITA_EN_CFG
 * 
 * @param[in] pmic_index:  The pmic_index of charger module.
 *            threshold_type : pm_schgl_batif_jeita_en_cfg_type
 * @return  pm_err_flag_type 
 *          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
 *          version of the PMIC.
 *          PM_ERR_FLAG_SUCCESS               = SUCCESS.
 */
pm_err_flag_type pm_scpq_batif_jeita_en_cfg(uint32 device_index, pm_scpq_batif_jeita_en_cfg_type jeita_cfg_type, boolean enable);

/**
* @brief This function gets battery temp  status
*
* @details
*  This function ction gets battery temp  statu
*
* @param[in] pmic_device_index.  Primary: 0 Secondary: 1
* @param[in] status_type         battery temp status type
*                                See pm_schg_batif_bat_temp_status_type for details
* @param[out] enable.             FALSE: 0 TRUE: 1
*
* @return  pm_err_flag_type
*          PM_ERR_FLAG_FEATURE_NOT_SUPPORTED = Feature not available on this
*          version of the PMIC.
*          PM_ERR_FLAG_SUCCESS               = SUCCESS.
*
*/
pm_err_flag_type pm_scpq_batif_get_bat_temp_status(uint32 pmic_index, pm_scpq_batif_bat_temp_status *status);

pm_err_flag_type pm_scpq_batif_set_low_batt_detect_threshold(uint32 pmic_index, pm_scpq_batif_low_battery_threshold lbt_cfg);


#endif /* __PM_SCPQ_BATIF_H__*/


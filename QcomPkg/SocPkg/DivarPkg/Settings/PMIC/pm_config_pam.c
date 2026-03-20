
/*! \file  pm_config_pam.c
 *  
 *  \brief  File Contains the PMIC NPA PAM Data
 *  \details  This file contains the PAM data for the PMIC NPA layer.
 *  
 *    Platform: Divar.xx.1.0
 *    Revision: Divar.XX.1.0-APPS-00001
 *    Template Version: 
 *    $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Settings/PMIC/pm_config_pam.c#3 $ 
 *    $DateTime: 2022/02/06 11:08:05 $  $Author: pwbldsvc $
 *  
 *  &copy; Copyright  2015-2019  Qualcomm Technologies Incorporated, All Rights Reserved
 */

/*===========================================================================

                        INCLUDE HEADER FILES

===========================================================================*/

#include "pm_npa_device.h"
#include "pm_npa_device_clk_buff.h"
#include "pm_npa_device_ldo.h"
#include "pm_npa_device_smps.h"
#include "pmapp_npa.h"
#include "npa_remote_resource.h"

/*===========================================================================

                        MACRO DEFINITIONS

===========================================================================*/

#define PMIC_NPA_CLIENT_NODE_DISP_EXT_DP "/node/pmic/client/disp_ext_dp"
#define PMIC_NPA_CLIENT_NODE_DISP_PRIM "/node/pmic/client/disp_prim"
#define PMIC_NPA_CLIENT_NODE_USB_HS1 "/node/pmic/client/usb_hs1"
#define PMIC_NPA_CLIENT_NODE_USB_SS1 "/node/pmic/client/usb_ss1"
/*===========================================================================

                        VARIABLES DEFINITION

===========================================================================*/

/*************************** DISP_EXT_DP Client ***************************/

static const pm_npa_ldo_kvps
pm_pam_disp_ext_dp_a_ldo18 [] =
{
   // Mode: PMIC_NPA_MODE_ID_GENERIC_OFF
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_DISABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_STANDBY
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_ACTIVE
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_NPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
};
static const pm_npa_ldo_kvps
pm_pam_disp_ext_dp_a_ldo4 [] =
{
   // Mode: PMIC_NPA_MODE_ID_GENERIC_OFF
   // Comments: DISCONNECT: Can use for slotted sleep. LDOs OFF.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_DISABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_STANDBY
   // Comments: SUSPEND: For bus suspend conditions. LDOs in LPM. Can use in Airplane sleep mode.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_ACTIVE
   // Comments: NPM: Cable connected and not suspended., Fully powered. LDOs in NPM
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_NPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
};

static const pm_npa_pam_client_cfg_type
pm_pam_disp_ext_dp_rails_info [] =
{
   {
      (void*)pm_pam_disp_ext_dp_a_ldo4,
      PM_NPA_VREG_LDO
   },
   {
      (void*)pm_pam_disp_ext_dp_a_ldo18,
      PM_NPA_VREG_LDO
   },
 
};

static npa_node_dependency
pm_pam_deps_disp_ext_dp [] =
{
      PMIC_NPA_NODE_DEP_LIST( A,  ldo, 4 ),
      PMIC_NPA_NODE_DEP_LIST( A,  ldo, 18 ),
};

/*************************** DISP_PRIM Client ***************************/

static const pm_npa_ldo_kvps
pm_pam_disp_prim_a_ldo18 [] =
{
   // Mode: PMIC_NPA_MODE_ID_GENERIC_OFF
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_DISABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_STANDBY
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_ACTIVE
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_NPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
};

static const pm_npa_ldo_kvps
pm_pam_disp_prim_a_ldo4 [] =
{
   // Mode: PMIC_NPA_MODE_ID_GENERIC_OFF
   // Comments: DISCONNECT: Can use for slotted sleep. LDOs OFF.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_DISABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_STANDBY
   // Comments: SUSPEND: For bus suspend conditions. LDOs in LPM. Can use in Airplane sleep mode.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_ACTIVE
   // Comments: NPM: Cable connected and not suspended., Fully powered. LDOs in NPM
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_NPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
};

static const pm_npa_pam_client_cfg_type
pm_pam_disp_prim_rails_info [] =
{
   {
      (void*)pm_pam_disp_prim_a_ldo4,
      PM_NPA_VREG_LDO
   },
   {
      (void*)pm_pam_disp_prim_a_ldo18,
      PM_NPA_VREG_LDO
   },
   
};

static npa_node_dependency
pm_pam_deps_disp_prim [] =
{
    PMIC_NPA_NODE_DEP_LIST( A,  ldo, 4 ),
    PMIC_NPA_NODE_DEP_LIST( A,  ldo, 18 ),
};

/*************************** USB_HS1 Client ***************************/

static const pm_npa_ldo_kvps
pm_pam_usb_hs1_a_ldo4 [] =
{
   // Mode: PMIC_NPA_MODE_ID_GENERIC_OFF
   // Comments: DISCONNECT: Can use for slotted sleep. LDOs OFF.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_DISABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_STANDBY
   // Comments: SUSPEND: For bus suspend conditions. LDOs in LPM. Can use in Airplane sleep mode.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_ACTIVE
   // Comments: NPM: Cable connected and not suspended., Fully powered. LDOs in NPM
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_NPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 880000, /**< [X uV] -> max aggregation. */
    },
};
static const pm_npa_ldo_kvps
pm_pam_usb_hs1_a_ldo12 [] =
{
   // Mode: PMIC_NPA_MODE_ID_GENERIC_OFF
   // Comments: DISCONNECT: Can use for slotted sleep. LDOs OFF.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_DISABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1800000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_STANDBY
   // Comments: SUSPEND: For bus suspend conditions. LDOs in LPM. Can use in Airplane sleep mode.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1800000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_ACTIVE
   // Comments: NPM: Cable connected and not suspended., Fully powered. LDOs in NPM
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_NPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1800000, /**< [X uV] -> max aggregation. */
    },
};
static const pm_npa_ldo_kvps
pm_pam_usb_hs1_a_ldo15 [] =
{
   // Mode: PMIC_NPA_MODE_ID_GENERIC_OFF
   // Comments: DISCONNECT: Can use for slotted sleep. LDOs OFF.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_DISABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 3128000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_STANDBY
   // Comments: SUSPEND: For bus suspend conditions. LDOs in LPM. Can use in Airplane sleep mode.
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 3128000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_ACTIVE
   // Comments: NPM: Cable connected and not suspended., Fully powered. LDOs in NPM
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_NPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 3128000, /**< [X uV] -> max aggregation. */
    },
};
static const pm_npa_pam_client_cfg_type
pm_pam_usb_hs1_rails_info [] =
{
   {
      (void*)pm_pam_usb_hs1_a_ldo4,
      PM_NPA_VREG_LDO
   },
   {
      (void*)pm_pam_usb_hs1_a_ldo12,
      PM_NPA_VREG_LDO
   },
   {
      (void*)pm_pam_usb_hs1_a_ldo15,
      PM_NPA_VREG_LDO
   },
};

static npa_node_dependency
pm_pam_deps_usb_hs1 [] =
{
      PMIC_NPA_NODE_DEP_LIST( A,  ldo, 4 ),
      PMIC_NPA_NODE_DEP_LIST( A,  ldo, 12 ),
      PMIC_NPA_NODE_DEP_LIST( A,  ldo, 15 ),
};

/*************************** USB_SS1 Client ***************************/

static const pm_npa_ldo_kvps
pm_pam_usb_ss1_a_ldo18 [] =
{
   // Mode: PMIC_NPA_MODE_ID_GENERIC_OFF
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_DISABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_STANDBY
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_LPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
   // Mode: PMIC_NPA_MODE_ID_GENERIC_ACTIVE
   {
      PM_NPA_KEY_SOFTWARE_ENABLE, 4, PM_NPA_GENERIC_ENABLE,  /**< [Disable (default), Enable] -> max aggregation (left to right). */
      PM_NPA_KEY_LDO_SOFTWARE_MODE, 4, PM_NPA_VREG_MODE_NPM,  /**< [Retention, LPM (default), NPM] -> max aggregation (left to right). */
      PM_NPA_KEY_MICRO_VOLT, 4, 1232000, /**< [X uV] -> max aggregation. */
    },
};

static const pm_npa_pam_client_cfg_type
pm_pam_usb_ss1_rails_info [] =
{
   {
      (void*)pm_pam_usb_ss1_a_ldo18,
      PM_NPA_VREG_LDO
   },
};

static npa_node_dependency
pm_pam_deps_usb_ss1 [] =
{
      PMIC_NPA_NODE_DEP_LIST( A,  ldo, 18 ),
};

/*************************** NPA NODE RESOURCE ***************************/

pm_npa_node_resource_info 
pm_npa_pam_node_rsrcs [] =
{
   {
      PMIC_NPA_GROUP_ID_DISP_EXT_DP, // Resource Name
      PMIC_NPA_MODE_ID_GENERIC_ACTIVE,   // Maximum Value
      NPA_RESOURCE_SINGLE_CLIENT | NPA_RESOURCE_DRIVER_UNCONDITIONAL, // Resource Attribute
      (void*) pm_pam_disp_ext_dp_rails_info, // Resource User Data
      PMIC_NPA_CLIENT_NODE_DISP_EXT_DP, // Node Name
      NPA_NODE_DEFAULT, // Node Attributes
      NULL,
      pm_pam_deps_disp_ext_dp, // Node Dependency
      NPA_ARRAY_SIZE(pm_pam_deps_disp_ext_dp),  // Deps Count
   },
   {
      PMIC_NPA_GROUP_ID_DISP_PRIM, // Resource Name
      PMIC_NPA_MODE_ID_GENERIC_ACTIVE,   // Maximum Value
      NPA_RESOURCE_SINGLE_CLIENT | NPA_RESOURCE_DRIVER_UNCONDITIONAL, // Resource Attribute
      (void*) pm_pam_disp_prim_rails_info, // Resource User Data
      PMIC_NPA_CLIENT_NODE_DISP_PRIM, // Node Name
      NPA_NODE_DEFAULT, // Node Attributes
      NULL,
      pm_pam_deps_disp_prim, // Node Dependency
      NPA_ARRAY_SIZE(pm_pam_deps_disp_prim),  // Deps Count
   },
   {
      PMIC_NPA_GROUP_ID_USB_HS1, // Resource Name
      PMIC_NPA_MODE_ID_GENERIC_ACTIVE,   // Maximum Value
      NPA_RESOURCE_SINGLE_CLIENT | NPA_RESOURCE_DRIVER_UNCONDITIONAL, // Resource Attribute
      (void*) pm_pam_usb_hs1_rails_info, // Resource User Data
      PMIC_NPA_CLIENT_NODE_USB_HS1, // Node Name
      NPA_NODE_DEFAULT, // Node Attributes
      NULL,
      pm_pam_deps_usb_hs1, // Node Dependency
      NPA_ARRAY_SIZE(pm_pam_deps_usb_hs1),  // Deps Count
   },
   {
      PMIC_NPA_GROUP_ID_USB_SS1, // Resource Name
      PMIC_NPA_MODE_ID_GENERIC_ACTIVE,   // Maximum Value
      NPA_RESOURCE_SINGLE_CLIENT | NPA_RESOURCE_DRIVER_UNCONDITIONAL, // Resource Attribute
      (void*) pm_pam_usb_ss1_rails_info, // Resource User Data
      PMIC_NPA_CLIENT_NODE_USB_SS1, // Node Name
      NPA_NODE_DEFAULT, // Node Attributes
      NULL,
      pm_pam_deps_usb_ss1, // Node Dependency
      NPA_ARRAY_SIZE(pm_pam_deps_usb_ss1),  // Deps Count
   },
};

static uint32 num_of_pam_rsrcs = sizeof(pm_npa_pam_node_rsrcs) / sizeof(pm_npa_node_resource_info);


/*************************** Device Layer Resources ***************************/

static pm_npa_remote_name_type
pmic_npa_clk_remote_resources [] =
{
};

static pm_npa_remote_resource_type
pmic_npa_remote_clk = 
{
      pmic_npa_clk_remote_resources,
      sizeof(pmic_npa_clk_remote_resources) / sizeof(pm_npa_remote_name_type)
};

static pm_npa_remote_name_type
pmic_npa_ldo_remote_resources [] =
{
   { PMIC_DEV_RSRC_NAME_VEC_IN( A, ldo, 4), "ldoa\x04\x00\x00\x00" },
   { PMIC_DEV_RSRC_NAME_VEC_IN( A, ldo, 12), "ldoa\x0C\x00\x00\x00" },
   { PMIC_DEV_RSRC_NAME_VEC_IN( A, ldo, 15), "ldoa\x0F\x00\x00\x00" },
   { PMIC_DEV_RSRC_NAME_VEC_IN( A, ldo, 18), "ldoa\x12\x00\x00\x00" },
};

static pm_npa_remote_resource_type
pmic_npa_remote_ldo = 
{
      pmic_npa_ldo_remote_resources,
      sizeof(pmic_npa_ldo_remote_resources) / sizeof(pm_npa_remote_name_type)
};

static pm_npa_remote_name_type
pmic_npa_smps_remote_resources [] =
{
};

static pm_npa_remote_resource_type
pmic_npa_remote_smps = 
{
      pmic_npa_smps_remote_resources,
      sizeof(pmic_npa_smps_remote_resources) / sizeof(pm_npa_remote_name_type)
};

/****************************** PAM data ************************************/
pm_npa_pam_data_type 
pm_pam_data =
{
  .pm_npa_pam_rsrcs            = pm_npa_pam_node_rsrcs,
  .num_of_pam_rsrcs            = &num_of_pam_rsrcs,
  .pmic_npa_remote_clk         = &pmic_npa_remote_clk,
  .pmic_npa_remote_ldo         = &pmic_npa_remote_ldo,
  .pmic_npa_remote_smps        = &pmic_npa_remote_smps,
};



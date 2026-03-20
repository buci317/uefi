#ifndef __DDR_PHY_CONFIG_H_LPDDR3__
#define __DDR_PHY_CONFIG_H_LPDDR3__


/*==============================================================================
                      Warning: This file is auto-generated
================================================================================
		Copyright (c) 2020 Qualcomm Technologies, Inc.  All Rights Reserved.
==============================================================================*/
/*==============================================================================
                                  INCLUDES
==============================================================================*/
#include "ddr_common.h"

#if defined(DSF_LPDDR3)
/*==============================================================================
                                  DATA
==============================================================================*/
extern uint32 (*ddr_phy_dq_config_base_lpddr3)[2];
extern uint32 (*ddr_phy_ca_config_base_lpddr3)[2];
extern uint32 (*ddr_cc_config_base_lpddr3)[2];

/* extern uint32 (*ddr_phy_dq_lp4x_config_base)[2];
extern uint32 (*ddr_phy_ca_lp4x_config_base)[2]; */

extern uint32 (*ddr_phy_dq_config_delta_base_lpddr3)[2];
extern uint32 (*ddr_phy_ca_config_delta_base_lpddr3)[2];
extern uint32 (*ddr_cc_config_delta_base_lpddr3)[2];

/*==============================================================================
                                  FUNCTIONS
==============================================================================*/
void ddr_phy_dq_set_config_lpddr3
(
  uint32 offset,
  uint32 (*ddr_phy_dq_config_base_lpddr3)[2]//, uint32 (*ddr_phy_dq_lp4x_config_base)[2]
);

void ddr_phy_ca_set_config_lpddr3
(
  uint32 offset,
  uint32 (*ddr_phy_ca_config_base_lpddr3)[2]//, uint32 (*ddr_phy_ca_lp4x_config_base)[2]
);

void ddr_cc_set_config_lpddr3
(
  uint32 offset,
  uint32 (*ddr_cc_config_base_lpddr3)[2]//ryelure, uint32 (*ddr_cc_config_lpddr4x)[2]
);

void ddr_phy_dq_set_config_delta_lpddr3
(
  uint32 offset,
  uint32 (*ddr_phy_dq_config_delta_base_lpddr3)[2]//, uint32 (*ddr_phy_dq_lp4x_config_base)[2]
);

void ddr_phy_ca_set_config_delta_lpddr3
(
  uint32 offset,
  uint32 (*ddr_phy_ca_config_delta_base_lpddr3)[2]//, uint32 (*ddr_phy_ca_lp4x_config_base)[2]
);

void ddr_cc_set_config_delta_lpddr3
(
  uint32 offset,
  uint32 (*ddr_cc_config_delta_base_lpddr3)[2]//ryelure, uint32 (*ddr_cc_config_lpddr4x)[2]
);
#endif
#endif

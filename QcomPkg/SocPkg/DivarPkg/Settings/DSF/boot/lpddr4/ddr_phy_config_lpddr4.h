#ifndef __DDR_PHY_CONFIG_H_LPDDR4__
#define __DDR_PHY_CONFIG_H_LPDDR4__


/*==============================================================================
                      Warning: This file is auto-generated
================================================================================
                   Copyright 2014 Qualcomm Technologies Incorporated
                              All Rights Reserved
                     Qualcomm Confidential and Proprietary
==============================================================================*/
/*==============================================================================
                                  INCLUDES
==============================================================================*/
#include "ddr_common.h"

#if !defined(DSF_LPDDR3)
/*==============================================================================
                                  DATA
==============================================================================*/
extern uint32 (*ddr_phy_dq_config_base_lpddr4)[2];
extern uint32 (*ddr_phy_ca_config_base_lpddr4)[2];
extern uint32 (*ddr_cc_config_base_lpddr4)[2];

//extern uint32 (*ddr_phy_dq_lp4x_config_base)[2];
//extern uint32 (*ddr_phy_ca_lp4x_config_base)[2];
extern uint32 (*ddr_phy_dq_config_base_lpddr4y)[2];
extern uint32 (*ddr_phy_ca_config_base_lpddr4y)[2];


/*==============================================================================
                                  FUNCTIONS
==============================================================================*/
void ddr_phy_dq_set_config_lpddr4
(
  uint32 offset,
  uint32 (*ddr_phy_dq_config_base_lpddr4)[2]//, uint32 (*ddr_phy_dq_lp4x_config_base)[2]
);

void ddr_phy_ca_set_config_lpddr4
(
  uint32 offset,
  uint32 (*ddr_phy_ca_config_base_lpddr4)[2]//, uint32 (*ddr_phy_ca_lp4x_config_base)[2]
);

void ddr_cc_set_config_lpddr4
(
  uint32 offset,
  uint32 (*ddr_cc_config_base_lpddr4)[2]//ryelure, uint32 (*ddr_cc_config_lpddr4x)[2]
);
/*lpddr4y SE_MODE*/
void ddr_phy_dq_set_config_lpddr4y
(
  uint32 offset,
  uint32 (*ddr_phy_dq_config_base_lpddr4y)[2]//, uint32 (*ddr_phy_dq_lp4x_config_base)[2]
);

void ddr_phy_ca_set_config_lpddr4y
(
  uint32 offset,
  uint32 (*ddr_phy_ca_config_base_lpddr4y)[2]//, uint32 (*ddr_phy_ca_lp4x_config_base)[2]
);

#endif
#endif


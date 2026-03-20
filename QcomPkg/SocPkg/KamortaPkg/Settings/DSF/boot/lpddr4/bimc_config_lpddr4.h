#ifndef __BIMC_CONFIG_H_LPDDR4__
#define __BIMC_CONFIG_H_LPDDR4__


/*==============================================================================
                      Warning: This file is auto-generated
================================================================================
		Copyright (c) 2020 Qualcomm Technologies, Inc.  All Rights Reserved.
==============================================================================*/
/*==============================================================================
                                  INCLUDES
==============================================================================*/
#include "ddrss.h"
#include "ddr_common.h"

#if !defined(DSF_LPDDR3)
/*==============================================================================
                                  DATA
==============================================================================*/
extern uint32 (*bimc_global0_config_base_lpddr4)[2];
extern uint32 (*bimc_scmo_config_base_lpddr4)[2];
extern uint32 (*bimc_dpe_config_base_lpddr4)[2] ;
extern uint32 (*bimc_shke_config_base_lpddr4)[2];
extern uint32 (*bimc_dtts_config_base_lpddr4)[2];
/* 
extern uint32 (*bimc_global0_config_ch_delta)[2];
extern uint32 (*bimc_scmo_config_ch_delta)[2];
extern uint32 (*bimc_dpe_config_ch_delta)[2] ;
extern uint32 (*bimc_shke_config_ch_delta)[2];
extern uint32 (*bimc_dtts_config_ch_delta)[2];

extern uint32 (*bimc_global0_config_delta)[2];
extern uint32 (*bimc_scmo_config_delta)[2];
extern uint32 (*bimc_dpe_config_delta)[2] ;
extern uint32 (*bimc_shke_config_delta)[2];
extern uint32 (*bimc_dtts_config_delta)[2];
 */
/*==============================================================================
                                  FUNCTIONS
==============================================================================*/
void bimc_set_config_lpddr4
(
  DDR_STRUCT *ddr,
  uint32 offset,
  uint32 (*bimc_config_base_lpddr4)[2]//, uint32 (*bimc_config_ch_delta)[2], uint32 (*bimc_config_delta)[2]
);


#endif
#endif 

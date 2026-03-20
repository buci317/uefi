#ifndef __BRIC_CONFIG_H__
#define __BRIC_CONFIG_H__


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


/*==============================================================================
                                  DATA
==============================================================================*/
extern uint32 (*bric_masterport_config_base)[2];

extern uint32 (*bric_slaveway_config_base)[2];

extern uint32 (*bric_slaveway_default_config_base)[2] ;

extern uint32 (*bric_arbiter_config_base)[2];

extern uint32 (*bric_redirect_config_base)[2];



extern uint32 (*bric_masterport_config_delta)[2];

extern uint32 (*bric_slaveway_config_delta)[2];

extern uint32 (*bric_slaveway_default_config_delta)[2] ;

extern uint32 (*bric_arbiter_config_delta)[2];

extern uint32 (*bric_redirect_config_delta)[2];





/*==============================================================================

                                  FUNCTIONS

==============================================================================*/

void bric_set_config

(

  DDR_STRUCT *ddr,

  uint32 offset,

  uint32 (*bric_config_base)[2], uint32 (*bric_config_delta)[2]

);







#endif

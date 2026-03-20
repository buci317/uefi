#ifndef __HALCLKHUAYRAPLL_H__
#define __HALCLKHUAYRAPLL_H__
/*
==============================================================================

FILE:         HALclkHuayraPLL.h

DESCRIPTION:
  Internal, chipset specific PLL definitions for the clock HAL module.

==============================================================================

                             Edit History

$Header: //components/rel/boot.xf/4.1/QcomPkg/Library/HALclkSharedLib/HALclkHuayraPLL.h#3 $

when        who     what, where, why
--------    ---     -----------------------------------------------------------
04/07/14    sr      Created.
24/01/20  amarsing  Updating Macro's, as per new Register and field names.

==============================================================================
    Copyright (c) 2014 QUALCOMM Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR
==============================================================================
*/

/*============================================================================

                     INCLUDE FILES FOR MODULE

============================================================================*/

#include "HALclkInternal.h"


/* ============================================================================
**    Definitions
** ==========================================================================*/


/*
 * PLL register offsets.
 */
#define HWIO_PLL_MODE_OFFS                                                                 0x00000000
#define HWIO_PLL_L_VAL_OFFS                                                                0x00000004
#define HWIO_PLL_ALPHA_VAL_OFFS                                                            0x00000008
#define HWIO_PLL_USER_CTL_OFFS                                                             0x0000000c
#define HWIO_PLL_CONFIG_CTL_OFFS                                                           0x00000010
#define HWIO_PLL_CONFIG_CTL_U_OFFS                                                         0x00000014
#define HWIO_PLL_TEST_CTL_OFFS                                                             0x0000001c
#define HWIO_PLL_TEST_CTL_U_OFFS                                                           0x00000020

/*
 * PLL_MODE register definitions.
 */
#define HWIO_PLL_MODE_PLL_LOCK_DET_BMSK                                                    0x80000000
#define HWIO_PLL_MODE_PLL_LOCK_DET_SHFT                                                          0x1f
#define HWIO_PLL_MODE_PLL_VOTE_FSM_RESET_BMSK                                                0x200000
#define HWIO_PLL_MODE_PLL_VOTE_FSM_RESET_SHFT                                                    0x15
#define HWIO_PLL_MODE_PLL_VOTE_FSM_ENA_BMSK                                                  0x100000
#define HWIO_PLL_MODE_PLL_VOTE_FSM_ENA_SHFT                                                      0x14
#define HWIO_PLL_MODE_PLL_BIAS_COUNT_BMSK                                                     0xfc000
#define HWIO_PLL_MODE_PLL_BIAS_COUNT_SHFT                                                         0xe
#define HWIO_PLL_MODE_PLL_LOCK_COUNT_BMSK                                                      0x3f00
#define HWIO_PLL_MODE_PLL_LOCK_COUNT_SHFT                                                         0x8
#define HWIO_PLL_MODE_PLL_RESET_N_BMSK                                                            0x4
#define HWIO_PLL_MODE_PLL_RESET_N_SHFT                                                            0x2
#define HWIO_PLL_MODE_PLL_BYPASSNL_BMSK                                                           0x2
#define HWIO_PLL_MODE_PLL_BYPASSNL_SHFT                                                           0x1
#define HWIO_PLL_MODE_PLL_OUTCTRL_BMSK                                                            0x1
#define HWIO_PLL_MODE_PLL_OUTCTRL_SHFT                                                            0x0

/*
 * PLL_L_VAL register definitions.
 */
#define HWIO_PLL_L_VAL_PLL_L_BMSK                                                                0xff
#define HWIO_PLL_L_VAL_PLL_L_SHFT                                                                 0x0

/*
 * PLL_ALPHA_VAL register definitions.
 */
#define HWIO_PLL_ALPHA_VAL_PLL_ALPHA_VAL_BMSK                                                  0xffff
#define HWIO_PLL_ALPHA_VAL_PLL_ALPHA_VAL_SHFT                                                     0x0

/*
 * PLL_USER_CTL register definitions.
 */
#define HWIO_PLL_USER_CTL_PLL_FRAC_MODE_EN_BMSK                                             0x1000000
#define HWIO_PLL_USER_CTL_PLL_FRAC_MODE_EN_SHFT                                                  0x18
#define HWIO_PLL_USER_CTL_PRE_DIV2_ENABLE_BMSK                                                 0x1000
#define HWIO_PLL_USER_CTL_PRE_DIV2_ENABLE_SHFT                                                    0xc
#define HWIO_PLL_USER_CTL_POST_DIV_CONTROL_BMSK                                                 0x300
#define HWIO_PLL_USER_CTL_POST_DIV_CONTROL_SHFT                                                   0x8
#define HWIO_PLL_USER_CTL_PLLOUT_LV_EARLY_ENABLE_BMSK                                             0x8
#define HWIO_PLL_USER_CTL_PLLOUT_LV_EARLY_ENABLE_SHFT                                             0x3
#define HWIO_PLL_USER_CTL_PLLOUT_LV_AUX2_ENABLE_BMSK                                              0x4
#define HWIO_PLL_USER_CTL_PLLOUT_LV_AUX2_ENABLE_SHFT                                              0x2
#define HWIO_PLL_USER_CTL_PLLOUT_LV_AUX_ENABLE_BMSK                                               0x2
#define HWIO_PLL_USER_CTL_PLLOUT_LV_AUX_ENABLE_SHFT                                               0x1
#define HWIO_PLL_USER_CTL_PLLOUT_LV_MAIN_ENABLE_BMSK                                              0x1
#define HWIO_PLL_USER_CTL_PLLOUT_LV_MAIN_ENABLE_SHFT                                              0x0

/*
 * PLL_TEST_CTL register definitions.
 */
#define HWIO_PLL_TEST_CTL_STAY_IN_CFA_BMSK                                                    0x10000
#define HWIO_PLL_TEST_CTL_STAY_IN_CFA_SHFT                                                       0x10


/* ============================================================================
**    External Definitions
** ==========================================================================*/


/* ============================================================================
**    Functions
** ==========================================================================*/

#endif  /* __HALCLKHUAYRAPLL_H__ */

/*
==============================================================================

FILE:         ClockBSP.c

DESCRIPTION:
  This file contains the clock driver BSP data.

  Auto-generated from the following IPCat controller releases:

    SM6225v1 (divar_1.0):
      PLL_HSR   : 3.0
      GCC       : divar_gcc_z_divar_clk_ctl_1.0_p3q2r23_fp12 [divar_gcc.r4]
      MAPSS_CC  : divar_mapss_cc_mapss_1.1.2_p3q3r4.3_fp2 [divar_mapss_cc.r0]


  Generated using the following clockdrivergen settings:

CLOCKDRIVERGEN_CONFIG = \
{'filter_warning': 'sw',
 'generators': [{'options': {'clock_flags': {'gpll0': ['DO_NOT_DISABLE']},
                             'code_section': {'clock_sdi': ['gcc_bimc_ddr_cpll0_root_clk_src']},
                             'env': ['boot', 'rpm'],
                             'explicit_ownership': True,
                             'ignore_env_for_pll_settings': True,
                             'include_ClockBSPExtern.h': True,
                             'include_HALclkPLLSettings.h': True,
                             'include_HALclkTest.c': False,
                             'include_all_freqs': ['.*sdc.*', '.*bimc_ddr.*'],
                             'include_boot_enable_list': True,
                             'include_clocks': False,
                             'include_control': False,
                             'include_debug_mux': False,
                             'include_default_freqs': False,
                             'include_domain_array': False,
                             'include_fmax': False,
                             'include_only_fmax': {'.*': ['nominal']},
                             'include_only_freqs': {'.*qup.*wrap._s.*': [7372800,
                                                                         14745600,
                                                                         19200000]},
                             'include_pllout_hw_ctl': False,
                             'include_power_domains': False,
                             'include_source_map': False,
                             'include_source_name': False,
                             'include_unique_id': False,
                             'include_voltage_control': False,
                             'include_xo_voting': False,
                             'no_static_scope': ['.*']},
                 'output_dir': '.',
                 'type': 'dalclock'}],
 'target': ['Divar']}

==============================================================================

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/ClockTargetLib/ClockBSP.c#5 $

==============================================================================
            Copyright (c) 2021 QUALCOMM Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR
==============================================================================

*/


/*=========================================================================
      Include Files
==========================================================================*/

#include "ClockBSP.h"
#include "HALclkHWIO.h"
#include "HALhwio.h"


/*=========================================================================
      Externs
==========================================================================*/


/*=========================================================================
      Data Declarations
==========================================================================*/


/*=========================================================================
      Source Register Settings
==========================================================================*/

__attribute__((section("CLOCK_SDI_RODATA")))
static const ClockSourceRegSettingsType ClockSourceRegSettings_GCC_GPLL0[] =
{
  {
    .HALSettings = {
      .nConfigCtl   = 0x20485699,
      .nConfigCtl1  = 0x00002261,
      .nConfigCtl2  = 0x329A299C,
      .nTestCtl     = 0x00000000,
      .nTestCtl1    = 0x00000000,
      .nTestCtl2    = 0x00000000,
      .nUserCtl     = 0x00000001,
      .nUserCtl1    = 0x00000805,
      .nUserCtl2    = 0x00000000,
    },
  },
};

static const ClockSourceRegSettingsType ClockSourceRegSettings_MAPSSCC_MAPSSCCPLL[] =
{
  {
    .HALSettings = {
      .nConfigCtl   = 0x60008F64,
      .nConfigCtl1  = 0x0001C808,
      .nConfigCtl2  = 0x00000000,
      .nConfigCtl3  = 0x04000780,
      .nTestCtl     = 0x0088C496,
      .nTestCtl1    = 0x60000000,
      .nTestCtl2    = 0x44210030,
      .nTestCtl3    = 0x00000398,
      .nUserCtl     = 0x00000103,
      .nUserCtl1    = 0x00250002,
    },
  },
};


/*=========================================================================
      Source BSP
==========================================================================*/

/*
 * ClockSourceBSP_GCC_GPLL0
 *
 * Used by:
 *   ClockSource_GCC_GPLL0
 */
__attribute__((section("CLOCK_SDI_RODATA")))
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL0[] =
{
  {  600000000,  { 0, 0, 1, 31,  0x00004000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {.Lucid.nEven = 2, .Lucid.nOdd = 3} }, RAIL_VOLTAGE_LEVEL_MIN_SVS,   },
};
__attribute__((section("CLOCK_SDI_RODATA")))
static const ClockSourceFreqConfigType ClockSourceBSPCal_GCC_GPLL0[] =
{
  { 1305600000,  { 0, 0, 1, 68,  0x00000000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS_L1,    },
};

/*
 * ClockSourceBSP_GCC_GPLL1
 *
 * Used by:
 *   ClockSource_GCC_GPLL1
 */
__attribute__((section("CLOCK_SDI_RODATA")))
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL1[] =
{
  {  451200000,  { 0, 0, 1, 23,  0x00008000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_MIN_SVS,   },
  {  547200000,  { 0, 0, 1, 28,  0x00008000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_MIN_SVS,   },
};

/*
 * ClockSourceBSP_GCC_GPLL2
 *
 * Used by:
 *   ClockSource_GCC_GPLL2
 */
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL2[] =
{
  {  451200000,  { 0, 0, 1, 23,  0x00008000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_MIN_SVS,   },
  {  547200000,  { 0, 0, 1, 28,  0x00008000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_MIN_SVS,   },
};

/*
 * ClockSourceBSP_GCC_GPLL3
 *
 * Used by:
 *   ClockSource_GCC_GPLL3
 */
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL3[] =
{
  { 1066000000,  { 0, 0, 1, 55,  0x00008555, HAL_CLK_PLL_FRAC_MODE_ALPHA, {.Lucid.nEven = 2}           }, RAIL_VOLTAGE_LEVEL_SVS,       },
};

/*
 * ClockSourceBSP_GCC_GPLL4
 *
 * Used by:
 *   ClockSource_GCC_GPLL4
 */
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL4[] =
{
  {  806400000,  { 0, 0, 1, 42,  0x00000000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS,       },
};

/*
 * ClockSourceBSP_GCC_GPLL5
 *
 * Used by:
 *   ClockSource_GCC_GPLL5
 */
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL5[] =
{
  {  933000000,  { 0, 0, 1, 48,  0x00009800, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS,       },
};

/*
 * ClockSourceBSP_GCC_GPLL6
 *
 * Used by:
 *   ClockSource_GCC_GPLL6
 */
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL6[] =
{
  {  768000000,  { 0, 0, 1, 40,  0x00000000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {.Lucid.nEven = 2}           }, RAIL_VOLTAGE_LEVEL_SVS,       },
};

/*
 * ClockSourceBSP_GCC_GPLL7
 *
 * Used by:
 *   ClockSource_GCC_GPLL7
 */
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL7[] =
{
  {  808000000,  { 0, 0, 1, 42,  0x00001555, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS,       },
};

/*
 * ClockSourceBSP_MAPSSCC_MAPSSCCPLL
 *
 * Used by:
 *   ClockSource_MAPSSCC_MAPSSCCPLL
 */
static const ClockSourceFreqConfigType ClockSourceBSP_MAPSSCC_MAPSSCCPLL[] =
{
  {   19200000,  { 0, 0, 1, 1,   0x00000000, HAL_CLK_PLL_FRAC_MODE_UNKNOWN, {{0}}                      }, RAIL_VOLTAGE_LEVEL_OFF,       },
};


/*=========================================================================
      Sources
==========================================================================*/

__attribute__((section("CLOCK_SDI_DATA")))
ClockSourceNodeType ClockSource_GCC_GPLL0 =
{
  .nFlags       = CLOCK_FLAG_DO_NOT_DISABLE |
                  CLOCK_FLAG_INTERNAL_CONTROL,
  .aBSP         = ClockSourceBSP_GCC_GPLL0,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL0),
  .nConfigMask  = CLOCK_CONFIG_PLL_EVEN_OUTPUT_ENABLE |
                  CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL0_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x1},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_GCC_GPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_GCC_GPLL0),
  .pRegSettings               = ClockSourceRegSettings_GCC_GPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_GCC_GPLL0),
};

__attribute__((section("CLOCK_SDI_DATA")))
ClockSourceNodeType ClockSource_GCC_GPLL1 =
{
  .nFlags       = CLOCK_FLAG_INTERNAL_CONTROL,
  .aBSP         = ClockSourceBSP_GCC_GPLL1,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL1),
  .nConfigMask  = CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL1_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x2},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_GCC_GPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_GCC_GPLL0),
  .pRegSettings               = ClockSourceRegSettings_GCC_GPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_GCC_GPLL0),
};

ClockSourceNodeType ClockSource_GCC_GPLL2 =
{
  .nFlags       = 0x0,
  .aBSP         = ClockSourceBSP_GCC_GPLL2,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL2),
  .nConfigMask  = CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL2_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x4},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_GCC_GPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_GCC_GPLL0),
  .pRegSettings               = ClockSourceRegSettings_GCC_GPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_GCC_GPLL0),
};

ClockSourceNodeType ClockSource_GCC_GPLL3 =
{
  .nFlags       = 0x0,
  .aBSP         = ClockSourceBSP_GCC_GPLL3,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL3),
  .nConfigMask  = CLOCK_CONFIG_PLL_EVEN_OUTPUT_ENABLE |
                  CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL3_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x8},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_GCC_GPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_GCC_GPLL0),
  .pRegSettings               = ClockSourceRegSettings_GCC_GPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_GCC_GPLL0),
};

ClockSourceNodeType ClockSource_GCC_GPLL4 =
{
  .nFlags       = CLOCK_FLAG_INTERNAL_CONTROL,
  .aBSP         = ClockSourceBSP_GCC_GPLL4,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL4),
  .nConfigMask  = CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL4_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x10},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_GCC_GPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_GCC_GPLL0),
  .pRegSettings               = ClockSourceRegSettings_GCC_GPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_GCC_GPLL0),
};

ClockSourceNodeType ClockSource_GCC_GPLL5 =
{
  .nFlags       = 0x0,
  .aBSP         = ClockSourceBSP_GCC_GPLL5,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL5),
  .nConfigMask  = CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL5_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x20},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_GCC_GPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_GCC_GPLL0),
  .pRegSettings               = ClockSourceRegSettings_GCC_GPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_GCC_GPLL0),
};

ClockSourceNodeType ClockSource_GCC_GPLL6 =
{
  .nFlags       = CLOCK_FLAG_INTERNAL_CONTROL,
  .aBSP         = ClockSourceBSP_GCC_GPLL6,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL6),
  .nConfigMask  = CLOCK_CONFIG_PLL_EVEN_OUTPUT_ENABLE |
                  CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL6_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x40},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_GCC_GPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_GCC_GPLL0),
  .pRegSettings               = ClockSourceRegSettings_GCC_GPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_GCC_GPLL0),
};

ClockSourceNodeType ClockSource_GCC_GPLL7 =
{
  .nFlags       = CLOCK_FLAG_INTERNAL_CONTROL,
  .aBSP         = ClockSourceBSP_GCC_GPLL7,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL7),
  .nConfigMask  = CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL7_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x80},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_GCC_GPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_GCC_GPLL0),
  .pRegSettings               = ClockSourceRegSettings_GCC_GPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_GCC_GPLL0),
};

ClockSourceNodeType ClockSource_MAPSSCC_MAPSSCCPLL =
{
  .nFlags       = CLOCK_FLAG_INTERNAL_CONTROL,
  .aBSP         = ClockSourceBSP_MAPSSCC_MAPSSCCPLL,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_MAPSSCC_MAPSSCCPLL),
  .nConfigMask  = 0x0,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(MAPSS_CC_PLL_MODE),
  },
  .pCalibrationFreqConfig     = ClockSourceBSP_MAPSSCC_MAPSSCCPLL,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSP_MAPSSCC_MAPSSCCPLL),
  .pRegSettings               = ClockSourceRegSettings_MAPSSCC_MAPSSCCPLL,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_MAPSSCC_MAPSSCCPLL),
};


static ClockSourceNodeType *aSources[] =
{
  &ClockSource_GCC_GPLL0,
  &ClockSource_GCC_GPLL1,
  &ClockSource_GCC_GPLL2,
  &ClockSource_GCC_GPLL3,
  &ClockSource_GCC_GPLL4,
  &ClockSource_GCC_GPLL5,
  &ClockSource_GCC_GPLL6,
  &ClockSource_GCC_GPLL7,
  &ClockSource_MAPSSCC_MAPSSCCPLL,
};


/*=========================================================================
      Domain BSP
==========================================================================*/

/*
 * ClockDomainBSP_GCC_GCCACC
 *
 * Used by:
 *   ClockDomain_GCC_GCCACC
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCACC[] =
{
  {  200000000, &ClockSource_GCC_GPLL0,                   { 2,     3,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP29_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCBIMCDDRCPLL0ROOT
 *
 * Used by:
 *   ClockDomain_GCC_GCCBIMCDDRCPLL0ROOT
 *   ClockDomain_GCC_GCCBIMCDDRCPLL1ROOT
 */
__attribute__((section("CLOCK_SDI_DATA")))
static ClockMuxConfigType ClockDomainBSP_GCC_GCCBIMCDDRCPLL0ROOT[] =
{
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0x00 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {  200000000, &ClockSource_GCC_GPLL0,                   { 1,     6,     0,     0,     0x01 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP38_CLKGEN_ACGC_CLK */
  {  300000000, &ClockSource_GCC_GPLL0,                   { 1,     4,     0,     0,     0x02 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP38_CLKGEN_ACGC_CLK */
  {  451200000, &ClockSource_GCC_GPLL1,                   { 4,     2,     0,     0,     0x03 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    {{0}}, &ClockSourceBSP_GCC_GPLL1[ 0] /* 451.0  */ },          /* Mux[4] = GPLL1_OUT_MAIN */
  {  547200000, &ClockSource_GCC_GPLL1,                   { 4,     2,     0,     0,     0x04 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    {{0}}, &ClockSourceBSP_GCC_GPLL1[ 1] /* 547.0  */ },          /* Mux[4] = GPLL1_OUT_MAIN */
};

/*
 * ClockDomainBSP_GCC_GCCCE1
 *
 * Used by:
 *   ClockDomain_GCC_GCCCE1
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCCE1[] =
{
  {  192000000, &ClockSource_GCC_GPLL6,                   { 4,     4,     0,     0,     0x03 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[4] = GCC_GPLL6_OUT_EVEN_PWRGRP2_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCCOMPUTEAXI
 *
 * Used by:
 *   ClockDomain_GCC_GCCCOMPUTEAXI
 *   ClockDomain_GCC_GCCIPA2X
 *   ClockDomain_GCC_GCCMMUTCU
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCCOMPUTEAXI[] =
{
  {  384000000, &ClockSource_GCC_GPLL6,                   { 4,     2,     0,     0,     0x04 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[4] = GCC_GPLL6_OUT_EVEN_PWRGRP6_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCCONFIGNOC
 *
 * Used by:
 *   ClockDomain_GCC_GCCCONFIGNOC
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCCONFIGNOC[] =
{
  {   75000000, &ClockSource_GCC_GPLL0,                   { 2,     8,     0,     0,     0x05 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP25_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCCPUSSGNOC
 *
 * Used by:
 *   ClockDomain_GCC_GCCCPUSSGNOC
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCCPUSSGNOC[] =
{
  {  806400000, &ClockSource_GCC_GPLL4,                   { 5,     2,     0,     0,     0x04 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[5] = GCC_GPLL4_OUT_MAIN_PWRGRP1_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCCPUSSGPLL0
 *
 * Used by:
 *   ClockDomain_GCC_GCCCPUSSGPLL0
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCCPUSSGPLL0[] =
{
  {  300000000, &ClockSource_GCC_GPLL0,                   { 1,     4,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP3_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCMMSSQMCORE
 *
 * Used by:
 *   ClockDomain_GCC_GCCMMSSQMCORE
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCMMSSQMCORE[] =
{
  {  300000000, &ClockSource_GCC_GPLL0,                   { 2,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP26_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCMSSQ6BIMCAXI
 *
 * Used by:
 *   ClockDomain_GCC_GCCMSSQ6BIMCAXI
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCMSSQ6BIMCAXI[] =
{
  {  600000000, &ClockSource_GCC_GPLL0,                   { 1,     2,     0,     0,     0x04 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP4_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCQUPV3WRAP0CORE2X
 *
 * Used by:
 *   ClockDomain_GCC_GCCQUPV3WRAP0CORE2X
 *   ClockDomain_GCC_GCCSYSNOC
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCQUPV3WRAP0CORE2X[] =
{
  {  200000000, &ClockSource_GCC_GPLL0,                   { 2,     3,     0,     0,     0x05 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP26_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCQUPV3WRAP0S0
 *
 * Used by:
 *   ClockDomain_GCC_GCCQUPV3WRAP0S0
 *   ClockDomain_GCC_GCCQUPV3WRAP0S1
 *   ClockDomain_GCC_GCCQUPV3WRAP0S2
 *   ClockDomain_GCC_GCCQUPV3WRAP0S3
 *   ClockDomain_GCC_GCCQUPV3WRAP0S4
 *   ClockDomain_GCC_GCCQUPV3WRAP0S5
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCQUPV3WRAP0S0[] =
{
  {    7372800, &ClockSource_GCC_GPLL0,                   { 2,     2,     384,   15625, 0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP35_CLKGEN_ACGC_CLK */
  {   14745600, &ClockSource_GCC_GPLL0,                   { 2,     2,     768,   15625, 0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP35_CLKGEN_ACGC_CLK */
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0x00 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
};

/*
 * ClockDomainBSP_GCC_GCCRPM
 *
 * Used by:
 *   ClockDomain_GCC_GCCRPM
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCRPM[] =
{
  {  600000000, &ClockSource_GCC_GPLL0,                   { 1,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP6_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_CPUSSAHB
 *
 * Used by:
 *   ClockDomain_GCC_CPUSSAHB
 */
static ClockMuxConfigType ClockDomainBSP_GCC_CPUSSAHB[] =
{
  {  50000000, &ClockSource_GCC_GPLL0,                   { 2,     12,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[1] = GCC_GPLL0_OUT_EARLY_PWRGRP6_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCSDCC1APPS
 *
 * Used by:
 *   ClockDomain_GCC_GCCSDCC1APPS
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCSDCC1APPS[] =
{
  {     144000, NULL,                                     { 0,     32,    3,     25,    0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {     400000, NULL,                                     { 0,     24,    1,     4,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {   20000000, &ClockSource_GCC_GPLL0,                   { 2,     10,    1,     3,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP31_CLKGEN_ACGC_CLK */
  {   25000000, &ClockSource_GCC_GPLL0,                   { 2,     12,    1,     2,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP31_CLKGEN_ACGC_CLK */
  {   50000000, &ClockSource_GCC_GPLL0,                   { 2,     12,    0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP31_CLKGEN_ACGC_CLK */
  {  100000000, &ClockSource_GCC_GPLL0,                   { 2,     6,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP31_CLKGEN_ACGC_CLK */
  {  192000000, &ClockSource_GCC_GPLL6,                   { 4,     4,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS_L1,     },                                                            /* Mux[4] = GCC_GPLL6_OUT_EVEN_PWRGRP2_CLKGEN_ACGC_CLK */
  {  384000000, &ClockSource_GCC_GPLL6,                   { 4,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS_L1,     },                                                            /* Mux[4] = GCC_GPLL6_OUT_EVEN_PWRGRP2_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCSDCC1ICECORE
 *
 * Used by:
 *   ClockDomain_GCC_GCCSDCC1ICECORE
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCSDCC1ICECORE[] =
{
  {   75000000, &ClockSource_GCC_GPLL0,                   { 2,     8,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP27_CLKGEN_ACGC_CLK */
  {  100000000, &ClockSource_GCC_GPLL0,                   { 2,     6,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP27_CLKGEN_ACGC_CLK */
  {  150000000, &ClockSource_GCC_GPLL0,                   { 2,     4,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP27_CLKGEN_ACGC_CLK */
  {  200000000, &ClockSource_GCC_GPLL0,                   { 1,     6,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS_L1,     },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP38_CLKGEN_ACGC_CLK */
  {  300000000, &ClockSource_GCC_GPLL0,                   { 2,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS_L1,     },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP27_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCSDCC2APPS
 *
 * Used by:
 *   ClockDomain_GCC_GCCSDCC2APPS
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCSDCC2APPS[] =
{
  {     400000, NULL,                                     { 0,     24,    1,     4,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {   25000000, &ClockSource_GCC_GPLL0,                   { 2,     24,    0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP30_CLKGEN_ACGC_CLK */
  {   50000000, &ClockSource_GCC_GPLL0,                   { 2,     12,    0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP30_CLKGEN_ACGC_CLK */
  {  100000000, &ClockSource_GCC_GPLL0,                   { 2,     6,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP30_CLKGEN_ACGC_CLK */
  {  202000000, &ClockSource_GCC_GPLL7,                   { 3,     8,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS_L1,     },                                                            /* Mux[3] = GPLL7_OUT_MAIN */
};

/*
 * ClockDomainBSP_GCC_GCCSNOCPERIPH
 *
 * Used by:
 *   ClockDomain_GCC_GCCSNOCPERIPH
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCSNOCPERIPH[] =
{
  {  100000000, &ClockSource_GCC_GPLL0,                   { 2,     6,     0,     0,     0x05 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP17_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCSYSNOCGCAXI
 *
 * Used by:
 *   ClockDomain_GCC_GCCSYSNOCGCAXI
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCSYSNOCGCAXI[] =
{
  {  300000000, &ClockSource_GCC_GPLL0,                   { 2,     2,     0,     0,     0x05 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP15_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCSYSNOCLPASS
 *
 * Used by:
 *   ClockDomain_GCC_GCCSYSNOCLPASS
 *   ClockDomain_GCC_GCCSYSNOCMONAQSFAXI
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCSYSNOCLPASS[] =
{
  {  384000000, &ClockSource_GCC_GPLL6,                   { 4,     2,     0,     0,     0x05 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[4] = GCC_GPLL6_OUT_EVEN_PWRGRP4_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCUFSPHYAXI
 *
 * Used by:
 *   ClockDomain_GCC_GCCUFSPHYAXI
 *   ClockDomain_GCC_GCCUSB30PRIMMASTER
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCUFSPHYAXI[] =
{
  {  200000000, &ClockSource_GCC_GPLL0,                   { 1,     6,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP14_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCUFSPHYICECORE
 *
 * Used by:
 *   ClockDomain_GCC_GCCUFSPHYICECORE
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCUFSPHYICECORE[] =
{
  {  300000000, &ClockSource_GCC_GPLL0,                   { 2,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP28_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCUFSPHYUNIPROCORE
 *
 * Used by:
 *   ClockDomain_GCC_GCCUFSPHYUNIPROCORE
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCUFSPHYUNIPROCORE[] =
{
  {  150000000, &ClockSource_GCC_GPLL0,                   { 2,     4,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP28_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_MAPSSCC_MAPSSCCAODBG
 *
 * Used by:
 *   ClockDomain_MAPSSCC_MAPSSCCAODBG
 *   ClockDomain_MAPSSCC_MAPSSCCSPMIAODSER
 */
static ClockMuxConfigType ClockDomainBSP_MAPSSCC_MAPSSCCAODBG[] =
{
  {   19200000, &ClockSource_MAPSSCC_MAPSSCCPLL,          { 3,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_RET,        },                                                            /* Mux[3] = MAPSS_CC_PLL_OUT_MAIN */
};


/*=========================================================================
      Domain Source Maps
==========================================================================*/


/*=========================================================================
      Domain FMAX
==========================================================================*/


/*=========================================================================
      Domains
==========================================================================*/

ClockDomainNodeType ClockDomain_GCC_GCCACC =
{
  .aBSP      = ClockDomainBSP_GCC_GCCACC,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCACC),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_ACC_CMD_RCGR),
  },
};

__attribute__((section("CLOCK_SDI_DATA")))
ClockDomainNodeType ClockDomain_GCC_GCCBIMCDDRCPLL0ROOT =
{
  .aBSP      = ClockDomainBSP_GCC_GCCBIMCDDRCPLL0ROOT,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCBIMCDDRCPLL0ROOT),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_BIMC_DDR_CPLL0_ROOT_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCBIMCDDRCPLL1ROOT =
{
  .aBSP      = ClockDomainBSP_GCC_GCCBIMCDDRCPLL0ROOT,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCBIMCDDRCPLL0ROOT),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_BIMC_DDR_CPLL1_ROOT_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCCE1 =
{
  .aBSP      = ClockDomainBSP_GCC_GCCCE1,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCCE1),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_CE1_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCCOMPUTEAXI =
{
  .aBSP      = ClockDomainBSP_GCC_GCCCOMPUTEAXI,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCCOMPUTEAXI),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_COMPUTE_AXI_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCCONFIGNOC =
{
  .aBSP      = ClockDomainBSP_GCC_GCCCONFIGNOC,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCCONFIGNOC),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_CONFIG_NOC_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCCPUSSGNOC =
{
  .aBSP      = ClockDomainBSP_GCC_GCCCPUSSGNOC,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCCPUSSGNOC),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_CPUSS_GNOC_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCCPUSSGPLL0 =
{
  .aBSP      = ClockDomainBSP_GCC_GCCCPUSSGPLL0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCCPUSSGPLL0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_CPUSS_GPLL0_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCIPA2X =
{
  .aBSP      = ClockDomainBSP_GCC_GCCCOMPUTEAXI,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCCOMPUTEAXI),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_IPA_2X_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCMMSSQMCORE =
{
  .aBSP      = ClockDomainBSP_GCC_GCCMMSSQMCORE,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCMMSSQMCORE),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_MMSS_QM_CORE_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCMMUTCU =
{
  .aBSP      = ClockDomainBSP_GCC_GCCCOMPUTEAXI,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCCOMPUTEAXI),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_MMU_TCU_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCMSSQ6BIMCAXI =
{
  .aBSP      = ClockDomainBSP_GCC_GCCMSSQ6BIMCAXI,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCMSSQ6BIMCAXI),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_MSS_Q6_BIMC_AXI_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCQUPV3WRAP0CORE2X =
{
  .aBSP      = ClockDomainBSP_GCC_GCCQUPV3WRAP0CORE2X,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCQUPV3WRAP0CORE2X),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_QUPV3_WRAP0_CORE_2X_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCQUPV3WRAP0S0 =
{
  .aBSP      = ClockDomainBSP_GCC_GCCQUPV3WRAP0S0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCQUPV3WRAP0S0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_QUPV3_WRAP0_S0_CMD_RCGR),
    .nMNDWidth  = 16,
    .nDFSStates = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCQUPV3WRAP0S1 =
{
  .aBSP      = ClockDomainBSP_GCC_GCCQUPV3WRAP0S0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCQUPV3WRAP0S0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_QUPV3_WRAP0_S1_CMD_RCGR),
    .nMNDWidth  = 16,
    .nDFSStates = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCQUPV3WRAP0S2 =
{
  .aBSP      = ClockDomainBSP_GCC_GCCQUPV3WRAP0S0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCQUPV3WRAP0S0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_QUPV3_WRAP0_S2_CMD_RCGR),
    .nMNDWidth  = 16,
    .nDFSStates = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCQUPV3WRAP0S3 =
{
  .aBSP      = ClockDomainBSP_GCC_GCCQUPV3WRAP0S0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCQUPV3WRAP0S0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_QUPV3_WRAP0_S3_CMD_RCGR),
    .nMNDWidth  = 16,
    .nDFSStates = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCQUPV3WRAP0S4 =
{
  .aBSP      = ClockDomainBSP_GCC_GCCQUPV3WRAP0S0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCQUPV3WRAP0S0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_QUPV3_WRAP0_S4_CMD_RCGR),
    .nMNDWidth  = 16,
    .nDFSStates = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCQUPV3WRAP0S5 =
{
  .aBSP      = ClockDomainBSP_GCC_GCCQUPV3WRAP0S0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCQUPV3WRAP0S0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_QUPV3_WRAP0_S5_CMD_RCGR),
    .nMNDWidth  = 16,
    .nDFSStates = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCRPM =
{
  .aBSP      = ClockDomainBSP_GCC_GCCRPM,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCRPM),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_RPM_CMD_RCGR),
    .nMNDWidth  = 16,
  },
};

ClockDomainNodeType ClockDomain_GCC_CPUSSAHB =
{
  .aBSP      = ClockDomainBSP_GCC_CPUSSAHB,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_CPUSSAHB),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_CPUSS_AHB_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCSDCC1APPS =
{
  .aBSP      = ClockDomainBSP_GCC_GCCSDCC1APPS,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCSDCC1APPS),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SDCC1_APPS_CMD_RCGR),
    .nMNDWidth  = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCSDCC1ICECORE =
{
  .aBSP      = ClockDomainBSP_GCC_GCCSDCC1ICECORE,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCSDCC1ICECORE),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SDCC1_ICE_CORE_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCSDCC2APPS =
{
  .aBSP      = ClockDomainBSP_GCC_GCCSDCC2APPS,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCSDCC2APPS),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SDCC2_APPS_CMD_RCGR),
    .nMNDWidth  = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCSNOCPERIPH =
{
  .aBSP      = ClockDomainBSP_GCC_GCCSNOCPERIPH,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCSNOCPERIPH),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SNOC_PERIPH_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCSYSNOC =
{
  .aBSP      = ClockDomainBSP_GCC_GCCQUPV3WRAP0CORE2X,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCQUPV3WRAP0CORE2X),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SYS_NOC_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCSYSNOCGCAXI =
{
  .aBSP      = ClockDomainBSP_GCC_GCCSYSNOCGCAXI,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCSYSNOCGCAXI),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SYS_NOC_GC_AXI_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCSYSNOCLPASS =
{
  .aBSP      = ClockDomainBSP_GCC_GCCSYSNOCLPASS,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCSYSNOCLPASS),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SYS_NOC_LPASS_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCSYSNOCMONAQSFAXI =
{
  .aBSP      = ClockDomainBSP_GCC_GCCSYSNOCLPASS,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCSYSNOCLPASS),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SYS_NOC_MONAQ_SF_AXI_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCUFSPHYAXI =
{
  .aBSP      = ClockDomainBSP_GCC_GCCUFSPHYAXI,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCUFSPHYAXI),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_UFS_PHY_AXI_CMD_RCGR),
    .nMNDWidth  = 8,
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCUFSPHYICECORE =
{
  .aBSP      = ClockDomainBSP_GCC_GCCUFSPHYICECORE,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCUFSPHYICECORE),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_UFS_PHY_ICE_CORE_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCUFSPHYUNIPROCORE =
{
  .aBSP      = ClockDomainBSP_GCC_GCCUFSPHYUNIPROCORE,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCUFSPHYUNIPROCORE),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_GCC_GCCUSB30PRIMMASTER =
{
  .aBSP      = ClockDomainBSP_GCC_GCCUFSPHYAXI,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCUFSPHYAXI),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_USB30_PRIM_MASTER_CMD_RCGR),
    .nMNDWidth  = 8,
  },
};

ClockDomainNodeType ClockDomain_MAPSSCC_MAPSSCCAODBG =
{
  .aBSP      = ClockDomainBSP_MAPSSCC_MAPSSCCAODBG,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_MAPSSCC_MAPSSCCAODBG),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(MAPSS_CC_AODBG_CMD_RCGR),
  },
};

ClockDomainNodeType ClockDomain_MAPSSCC_MAPSSCCSPMIAODSER =
{
  .aBSP      = ClockDomainBSP_MAPSSCC_MAPSSCCAODBG,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_MAPSSCC_MAPSSCCAODBG),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(MAPSS_CC_SPMI_AOD_SER_CMD_RCGR),
  },
};



/*=========================================================================
      Remote NPA Resources
==========================================================================*/
#if 0
static ClockRemoteNodeType aRemoteNodes[] =
{
  {
    .Resource = {
      .local_resource_name  = "/clk/bimc",
      .remote_resource_name = "clk2\x00\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/ce1",
      .remote_resource_name = "ce\x00\x00\x00\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/cnoc",
      .remote_resource_name = "clk1\x01\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/dcvs.ena",
      .remote_resource_name = "clk0\x02\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "State",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/ipa",
      .remote_resource_name = "ipa\x00\x00\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/mmnrt",
      .remote_resource_name = "mmxi\x00\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/mmrt",
      .remote_resource_name = "mmxi\x01\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/qdss",
      .remote_resource_name = "clk0\x01\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "Enable/Disable",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/qup",
      .remote_resource_name = "qup\x00\x00\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/shub",
      .remote_resource_name = "clk2\x01\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/snoc",
      .remote_resource_name = "clk1\x02\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/snoc_gc",
      .remote_resource_name = "clk1\x03\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/snoc_lpass",
      .remote_resource_name = "clk1\x05\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/clk/snoc_periph",
      .remote_resource_name = "clk1\x00\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "KHz",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/ipa/pc",
      .remote_resource_name = "clk0\x03\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "Enable/Disable",
      .max                  = NPA_MAX_STATE,
    },
  },
  {
    .Resource = {
      .local_resource_name  = "/xo/cxo",
      .remote_resource_name = "clk0\x00\x00\x00\x00",
      .protocol_type        = "/protocol/rpm/rpm",
      .plugin               = &npa_max_plugin,
      .driver_fcn           = npa_remote_resource_local_aggregation_driver_fcn,
      .units                = "Enable/Disable",
      .max                  = NPA_MAX_STATE,
    },
  },
  
};
#endif


/*=========================================================================
      Enable Lists
==========================================================================*/

static uintptr_t aPDEnable[] =
{
  HWIO_ADDR(GCC_BIMC_GDSCR),
  HWIO_ADDR(GCC_IPA_GDSCR),
  HWIO_ADDR(GCC_MM_NRT_GDSCR),
  HWIO_ADDR(GCC_MM_RT_GDSCR),
};

static uintptr_t aBranchEnable[] =
{
  // HWIO_ADDR(GCC_AHB_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_BIMC_CFG_AHB_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_BIMC_DTTS_XO_CBCR),
  HWIO_ADDR(GCC_BIMC_GPU_AXI_CBCR),
  HWIO_ADDR(GCC_BIMC_MMNOC_HF_QX_CBCR),
  HWIO_ADDR(GCC_BIMC_MMNOC_SF_QX_CBCR),
  HWIO_ADDR(GCC_BIMC_MSS_Q6_AXI_CBCR),
  HWIO_ADDR(GCC_BIMC_SLEEP_CBCR),
  // HWIO_ADDR(GCC_BIMC_SYSNOC_AXI_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_BIMC_SYSNOC_M_AXI_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_BIMC_TCU_CBCR),
  HWIO_ADDR(GCC_BIMC_XO_CBCR),
  // HWIO_ADDR(GCC_CFG_NOC_AHB_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_CFG_NOC_MONAQ_AHB_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_CFG_NOC_WEST_AHB_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_CNOC_PERIPH_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_CNOC_PERIPH_WEST_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_CONFIG_NOC_EAST_AHB_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_CONFIG_NOC_NORTH_AHB_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_DCC_AHB_CBCR),
  // HWIO_ADDR(GCC_DDRSS_CFG_AHB_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_GPU_MEMNOC_GFX_CBCR),
  // HWIO_ADDR(GCC_IMEM_CFG_AHB_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_IPA_2X_CBCR),
  HWIO_ADDR(GCC_IPA_AHB_CBCR),
  HWIO_ADDR(GCC_IPA_CBCR),
  HWIO_ADDR(GCC_IPA_SLEEP_CBCR),
  // HWIO_ADDR(GCC_LPASS_AGGRE_TBU_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_MM_SNOC_NRT_QX_CBCR),
  HWIO_ADDR(GCC_MM_SNOC_QOSGEN_EXTREF_CBCR),
  HWIO_ADDR(GCC_MM_SNOC_RT_QX_CBCR),
  HWIO_ADDR(GCC_MM_SNOC_TBU_NRT_CBCR),
  HWIO_ADDR(GCC_MM_SNOC_TBU_RT_CBCR),
  HWIO_ADDR(GCC_MMNRT_THROTTLE_CBCR),
  HWIO_ADDR(GCC_MMRT_THROTTLE_CBCR),
  HWIO_ADDR(GCC_MMSS_QM_AHB_CBCR),
  HWIO_ADDR(GCC_MMSS_QM_CORE_CBCR),
  // HWIO_ADDR(GCC_MMU_TCU_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_NOC_CENTER_DCD_XO_CBCR),
  HWIO_ADDR(GCC_NOC_EAST_DCD_XO_CBCR),
  HWIO_ADDR(GCC_NOC_MONAQ_DCD_XO_CBCR),
  HWIO_ADDR(GCC_NOC_NORTH_DCD_XO_CBCR),
  HWIO_ADDR(GCC_NOC_WEST_DCD_XO_CBCR),
  HWIO_ADDR(GCC_PIMEM_AHB_CBCR),
  HWIO_ADDR(GCC_PIMEM_AXI_CBCR),
  HWIO_ADDR(GCC_RBCPR_CX_AHB_CBCR),
  HWIO_ADDR(GCC_RBCPR_CX_CBCR),
  HWIO_ADDR(GCC_RBCPR_MX_AHB_CBCR),
  HWIO_ADDR(GCC_RBCPR_MX_CBCR),
  // HWIO_ADDR(GCC_SEC_CTRL_ACC_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SEC_CTRL_AHB_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SEC_CTRL_BOOT_ROM_PATCH_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SEC_CTRL_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SEC_CTRL_SENSE_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_SLEEP_CBCR),
  // HWIO_ADDR(GCC_SNOC_PERIPH_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SNOC_PERIPH_WEST_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_SNOC_QOSGEN_EXTREF_CBCR),
  // HWIO_ADDR(GCC_SYS_NOC_AHB_CFG_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SYS_NOC_AXI_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SYS_NOC_COMPUTE_SF_AXI_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SYS_NOC_EAST_AXI_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_SYS_NOC_GC_AXI_CBCR),
  // HWIO_ADDR(GCC_SYS_NOC_IPA_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SYS_NOC_MONAQ_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SYS_NOC_MONAQ_SF_AXI_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SYS_NOC_SF_TCU_CBCR), /* Defaults on. */
  // HWIO_ADDR(GCC_SYS_NOC_WEST_AXI_CBCR), /* Defaults on. */
  HWIO_ADDR(GCC_TURING_TBU0_CBCR),
  // HWIO_ADDR(GCC_XO_CBCR), /* Defaults on. */
  /* Added Manually As target crashed Pre-sil validations without enabling below */
  HWIO_ADDR(GCC_MSS_Q6_BIMC_AXI_CBCR),
  HWIO_ADDR(GCC_MSS_Q6_BIMC_AXI_PIPE_CBCR),
  HWIO_ADDR(GCC_DDR_DIM_SLEEP_CBCR),
  HWIO_ADDR(GCC_DDR_DIM_CFG_CBCR),
  HWIO_ADDR(GCC_AHB2PHY_USB_CBCR),
  HWIO_ADDR(GCC_MCCC_CFG_AHB_CBCR),
  HWIO_ADDR(GCC_TURING_THROTTLE_XO_CBCR), // required for QMIP enablement
  HWIO_ADDR(GCC_GPU_THROTTLE_XO_CBCR), // required for QMIP enablement
  /*Extra take care */
  HWIO_ADDR(GCC_SDCC1_ICE_CORE_CBCR), // required for secure boot
  //HWIO_ADDR(GCC_AHB2PHY_CSI_CBCR), controlled in the hlos

//***************************************//  
  HWIO_ADDR(GCC_SYS_NOC_MONAQ_BDG_CENTER_CBCR),
  HWIO_ADDR(GCC_SYS_NOC_EAST_BDG_CENTER_AXI_CBCR),
  HWIO_ADDR(GCC_CFG_NOC_WEST_BDG_CENTER_AHB_CBCR),
  HWIO_ADDR(GCC_CONFIG_NOC_EAST_BDG_CENTER_AHB_CBCR),
  HWIO_ADDR(GCC_CM_PHY_REFGEN0_CBCR),
  HWIO_ADDR(GCC_CM_PHY_REFGEN2_CBCR),
  HWIO_ADDR(GCC_QREFS_VBG_CAL_CBCR),
  HWIO_ADDR(GCC_AHB2PHY_1_CBCR),
  HWIO_ADDR(GCC_AHB2PHY_0_CBCR),

  
  
};

static HAL_clk_RegisterMaskType aBranchVote[] =
{
  /*
   * gcc_bimc_cpuss_axi_clk
   * gcc_ce1_ahb_clk
   * gcc_ce1_axi_clk
   * gcc_ce1_clk
   * gcc_imem_axi_clk
   * gcc_msg_ram_ahb_clk
   * gcc_prng_ahb_clk
   * gcc_tcsr_ahb_clk
   * gcc_tlmm_clk
   * gcc_tlmm_east_ahb_clk
   * gcc_tlmm_south_ahb_clk
   * gcc_tlmm_west_ahb_clk
   */
   { HWIO_ADDR(GCC_BOOT_CLK_BRANCH_ENA_VOTE), 0x10871FA },

  /*
   * gcc_qupv3_wrap0_core_2x_clk
   * gcc_qupv3_wrap0_core_clk
   * gcc_qupv3_wrap1_core_2x_clk
   * gcc_qupv3_wrap1_core_clk
   * gcc_qupv3_wrap_0_m_ahb_clk
   * gcc_qupv3_wrap_0_s_ahb_clk
   * gcc_qupv3_wrap_1_m_ahb_clk
   * gcc_qupv3_wrap_1_s_ahb_clk
   */
   { HWIO_ADDR(GCC_BOOT_CLK_BRANCH_ENA_VOTE_1), 0x03C0 },
};

/*=========================================================================
      Main BSP
==========================================================================*/

ClockBSPType ClockBSP =
{
  .aSources          = aSources,
  .nNumSources       = SIZEOF_ARRAY(aSources),
  .nFlags            = 0x0,
  .SafeMuxConfig     = { 0, 2, 0, 0 },
  .aPDEnable         = aPDEnable,
  .nNumPDEnables     = SIZEOF_ARRAY(aPDEnable),
  //.aRemoteNodes      = aRemoteNodes,
  //.nNumRemoteNodes   = SIZEOF_ARRAY(aRemoteNodes),
  .aBranchEnable     = aBranchEnable,
  .nNumBranchEnables = SIZEOF_ARRAY(aBranchEnable),
  .aBranchVote       = aBranchVote,
  .nNumBranchVotes   = SIZEOF_ARRAY(aBranchVote),
};


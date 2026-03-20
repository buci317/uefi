/*
==============================================================================

FILE:         ClockBSP.c

DESCRIPTION:
  This file contains the clock driver BSP data.

  Auto-generated from the following IPCat controller releases:

    SM6225v1 (divar_1.0):
      PLL_HSR   : 1.0
      GCC       : divar_gcc_z_divar_clk_ctl_1.0_p3q2r23_fp12 [divar_gcc.r1]


  Generated using the following clockdrivergen settings:

CLOCKDRIVERGEN_CONFIG = \
{'filter_warning': 'sw',
 'generators': [{'options': {'env': 'ramdump',
                             'explicit_ownership': True,
                             'include_HALclkTest.c': False,
                             'include_control': False,
                             'include_debug_mux': False,
                             'include_unique_id': False,
                             'include_voltage_control': False,
                             'include_xo_voting': False},
                 'output_dir': 'ClockRamDumpLib',
                 'type': 'dalclock'}],
 'target': ['Divar']}

==============================================================================

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/ClockTargetLib/ClockRamDumpLib/ClockBSP.c#3 $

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

static const ClockSourceRegSettingsType ClockSourceRegSettings_DISPCC_DISPCCPLL0[] =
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


/*=========================================================================
      Source BSP
==========================================================================*/

/*
 * ClockSourceBSP_DISPCC_DISPCCPLL0
 *
 * Used by:
 *   ClockSource_DISPCC_DISPCCPLL0
 */
static const ClockSourceFreqConfigType ClockSourceBSP_DISPCC_DISPCCPLL0[] =
{
  {  615000000,  { 0, 0, 1, 32,  0x00000800, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_MIN_SVS,   },
  {  747000000,  { 0, 0, 1, 38,  0x0000E800, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS,       },
  {  766000000,  { 0, 0, 1, 39,  0x0000E555, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS,       },
  {  940000000,  { 0, 0, 1, 48,  0x0000F555, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS,       },
  { 1120000000,  { 0, 0, 1, 58,  0x00005555, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS_L1,    },
};
static const ClockSourceFreqConfigType ClockSourceBSPCal_DISPCC_DISPCCPLL0[] =
{
  { 1305600000,  { 0, 0, 1, 68,  0x00000000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {{0}}                      }, RAIL_VOLTAGE_LEVEL_SVS_L1,    },
};

/*
 * ClockSourceBSP_GCC_GPLL0
 *
 * Used by:
 */
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL0[] =
{
  {  600000000,  { 0, 0, 1, 31,  0x00004000, HAL_CLK_PLL_FRAC_MODE_ALPHA, {.Lucid.nEven = 2, .Lucid.nOdd = 3} }, RAIL_VOLTAGE_LEVEL_MIN_SVS,   },
};

/*
 * ClockSourceBSP_GCC_GPLL3
 *
 * Used by:
 */
static const ClockSourceFreqConfigType ClockSourceBSP_GCC_GPLL3[] =
{
  { 1066000000,  { 0, 0, 1, 55,  0x00008555, HAL_CLK_PLL_FRAC_MODE_ALPHA, {.Lucid.nEven = 2}           }, RAIL_VOLTAGE_LEVEL_SVS,       },
};


/*=========================================================================
      Sources
==========================================================================*/

static ClockSourceNodeType ClockSource_DISPCC_DISPCCPLL0 =
{
  .szName       = "disp_cc_pll0",
  .nFlags       = CLOCK_FLAG_INTERNAL_CONTROL,
  .aBSP         = ClockSourceBSP_DISPCC_DISPCCPLL0,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_DISPCC_DISPCCPLL0),
  .nConfigMask  = 0x0,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(DISP_CC_PLL0_MODE),
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_DISPCC_DISPCCPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_DISPCC_DISPCCPLL0),
  .pRegSettings               = ClockSourceRegSettings_DISPCC_DISPCCPLL0,
  .nRegSettingsLen            = SIZEOF_ARRAY(ClockSourceRegSettings_DISPCC_DISPCCPLL0),
};

static ClockSourceNodeType ClockSource_GCC_GPLL0 =
{
  .szName       = "gpll0",
  .nFlags       = CLOCK_FLAG_INTERNAL_CONTROL |
                  CLOCK_FLAG_READ_ONLY,
  .aBSP         = ClockSourceBSP_GCC_GPLL0,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL0),
  .nConfigMask  = CLOCK_CONFIG_PLL_EVEN_OUTPUT_ENABLE |
                  CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL0_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x1},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_DISPCC_DISPCCPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_DISPCC_DISPCCPLL0),
};

static ClockSourceNodeType ClockSource_GCC_GPLL3 =
{
  .szName       = "gpll3",
  .nFlags       = CLOCK_FLAG_INTERNAL_CONTROL |
                  CLOCK_FLAG_READ_ONLY,
  .aBSP         = ClockSourceBSP_GCC_GPLL3,
  .nBSPLen      = SIZEOF_ARRAY(ClockSourceBSP_GCC_GPLL3),
  .nConfigMask  = CLOCK_CONFIG_PLL_EVEN_OUTPUT_ENABLE |
                  CLOCK_CONFIG_PLL_FSM_MODE_ENABLE,
  .eDisableMode = HAL_CLK_SOURCE_DISABLE_MODE_STANDBY,
  .HALSource = {
    .nAddr          = HWIO_ADDR(GCC_GPLL3_MODE),
    .VoterRegister  = {HWIO_ADDR(GCC_PROC_CLK_PLL_ENA_VOTE), 0x8},
  },
  .pCalibrationFreqConfig     = ClockSourceBSPCal_DISPCC_DISPCCPLL0,
  .nCalibrationFreqConfigLen  = SIZEOF_ARRAY(ClockSourceBSPCal_DISPCC_DISPCCPLL0),
};


static ClockSourceNodeType *aSources[] =
{
  &ClockSource_DISPCC_DISPCCPLL0,
  &ClockSource_GCC_GPLL0,
  &ClockSource_GCC_GPLL3,
};


/*=========================================================================
      Domain BSP
==========================================================================*/

/*
 * ClockDomainBSP_DISPCC_DISPCCMDSSAHB
 *
 * Used by:
 *   ClockDomain_DISPCC_DISPCCMDSSAHB
 */
static ClockMuxConfigType ClockDomainBSP_DISPCC_DISPCCMDSSAHB[] =
{
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {   37500000, NULL,                                     { 4,     16,    0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[4] = GCC_DISP_GPLL0_CLK */
  {   75000000, NULL,                                     { 4,     8,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[4] = GCC_DISP_GPLL0_CLK */
};

/*
 * ClockDomainBSP_DISPCC_DISPCCMDSSESC0
 *
 * Used by:
 *   ClockDomain_DISPCC_DISPCCMDSSESC0
 *   ClockDomain_DISPCC_DISPCCMDSSVSYNC
 */
static ClockMuxConfigType ClockDomainBSP_DISPCC_DISPCCMDSSESC0[] =
{
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
};

/*
 * ClockDomainBSP_DISPCC_DISPCCMDSSMDP
 *
 * Used by:
 *   ClockDomain_DISPCC_DISPCCMDSSMDP
 */
static ClockMuxConfigType ClockDomainBSP_DISPCC_DISPCCMDSSMDP[] =
{
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {  200000000, NULL,                                     { 4,     3,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[4] = GCC_DISP_GPLL0_CLK */
  {  300000000, NULL,                                     { 4,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[4] = GCC_DISP_GPLL0_CLK */
  {  383000000, &ClockSource_DISPCC_DISPCCPLL0,           { 1,     4,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS_L1,     {{0}}, &ClockSourceBSP_DISPCC_DISPCCPLL0[ 2] /* 766.0  */ },  /* Mux[1] = DISP_CC_PLL0_OUT_MAIN */
  {  470000000, &ClockSource_DISPCC_DISPCCPLL0,           { 1,     4,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_NOM,        {{0}}, &ClockSourceBSP_DISPCC_DISPCCPLL0[ 3] /* 940.0  */ },  /* Mux[1] = DISP_CC_PLL0_OUT_MAIN */
  {  560000000, &ClockSource_DISPCC_DISPCCPLL0,           { 1,     4,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_TUR,        {{0}}, &ClockSourceBSP_DISPCC_DISPCCPLL0[ 4] /* 1120.0 */ },  /* Mux[1] = DISP_CC_PLL0_OUT_MAIN */
};

/*
 * ClockDomainBSP_DISPCC_DISPCCMDSSROT
 *
 * Used by:
 *   ClockDomain_DISPCC_DISPCCMDSSROT
 */
static ClockMuxConfigType ClockDomainBSP_DISPCC_DISPCCMDSSROT[] =
{
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {  200000000, NULL,                                     { 4,     3,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[4] = GCC_DISP_GPLL0_CLK */
  {  300000000, NULL,                                     { 4,     2,     0,     0,     0xFF }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[4] = GCC_DISP_GPLL0_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCCONFIGNOC
 *
 * Note: These frequencies are used by domains possibly under DFS control. The
 *       DFS-enable state will be detected during init. If under DFS control,
 *       the domain will dynamically allocate its own BSP array and populate
 *       it with configurations detected from the DFS registers.
 *
 * Used by:
 *   ClockDomain_GCC_GCCCONFIGNOC
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCCONFIGNOC[] =
{
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0x00 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {   33333333, &ClockSource_GCC_GPLL0,                   { 2,     18,    0,     0,     0x02 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP25_CLKGEN_ACGC_CLK */
  {   37500000, &ClockSource_GCC_GPLL0,                   { 2,     16,    0,     0,     0x03 }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP25_CLKGEN_ACGC_CLK */
  {   75000000, &ClockSource_GCC_GPLL0,                   { 2,     8,     0,     0,     0x05 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP25_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCMMSNOCNRTQX
 *
 * Note: These frequencies are used by domains possibly under DFS control. The
 *       DFS-enable state will be detected during init. If under DFS control,
 *       the domain will dynamically allocate its own BSP array and populate
 *       it with configurations detected from the DFS registers.
 *
 * Used by:
 *   ClockDomain_GCC_GCCMMSNOCNRTQX
 *   ClockDomain_GCC_GCCMMSNOCRTQX
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCMMSNOCNRTQX[] =
{
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0x00 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {  150000000, &ClockSource_GCC_GPLL0,                   { 2,     4,     0,     0,     0x01 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP19_CLKGEN_ACGC_CLK */
  {  240000000, &ClockSource_GCC_GPLL0,                   { 1,     5,     0,     0,     0x02 }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP8_CLKGEN_ACGC_CLK */
  {  300000000, &ClockSource_GCC_GPLL0,                   { 2,     2,     0,     0,     0x03 }, RAIL_VOLTAGE_LEVEL_SVS_L1,     },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP19_CLKGEN_ACGC_CLK */
  {  355333333, &ClockSource_GCC_GPLL3,                   { 6,     6,     0,     0,     0x04 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[6] = GCC_GPLL3_OUT_MAIN_PWRGRP7_CLKGEN_ACGC_CLK */
  {  426400000, &ClockSource_GCC_GPLL3,                   { 6,     5,     0,     0,     0x05 }, RAIL_VOLTAGE_LEVEL_TUR,        },                                                            /* Mux[6] = GCC_GPLL3_OUT_MAIN_PWRGRP7_CLKGEN_ACGC_CLK */
};

/*
 * ClockDomainBSP_GCC_GCCSNOCPERIPH
 *
 * Note: These frequencies are used by domains possibly under DFS control. The
 *       DFS-enable state will be detected during init. If under DFS control,
 *       the domain will dynamically allocate its own BSP array and populate
 *       it with configurations detected from the DFS registers.
 *
 * Used by:
 *   ClockDomain_GCC_GCCSNOCPERIPH
 */
static ClockMuxConfigType ClockDomainBSP_GCC_GCCSNOCPERIPH[] =
{
  {   19200000, NULL,                                     { 0,     2,     0,     0,     0x00 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[0] = BI_TCXO */
  {   33333333, &ClockSource_GCC_GPLL0,                   { 2,     18,    0,     0,     0x02 }, RAIL_VOLTAGE_LEVEL_LOW_SVS,    },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP17_CLKGEN_ACGC_CLK */
  {   50000000, &ClockSource_GCC_GPLL0,                   { 2,     12,    0,     0,     0x03 }, RAIL_VOLTAGE_LEVEL_SVS,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP17_CLKGEN_ACGC_CLK */
  {   75000000, &ClockSource_GCC_GPLL0,                   { 2,     8,     0,     0,     0x04 }, RAIL_VOLTAGE_LEVEL_SVS_L1,     },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP17_CLKGEN_ACGC_CLK */
  {  100000000, &ClockSource_GCC_GPLL0,                   { 2,     6,     0,     0,     0x05 }, RAIL_VOLTAGE_LEVEL_NOM,        },                                                            /* Mux[2] = GCC_GPLL0_OUT_EVEN_PWRGRP17_CLKGEN_ACGC_CLK */
  {  133333333, &ClockSource_GCC_GPLL0,                   { 1,     9,     0,     0,     0x06 }, RAIL_VOLTAGE_LEVEL_TUR,        },                                                            /* Mux[1] = GCC_GPLL0_OUT_MAIN_PWRGRP1_CLKGEN_ACGC_CLK */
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

static ClockDomainNodeType ClockDomain_DISPCC_DISPCCMDSSAHB =
{
  .aBSP      = ClockDomainBSP_DISPCC_DISPCCMDSSAHB,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_DISPCC_DISPCCMDSSAHB),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(DISP_CC_MDSS_AHB_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_DISPCC_DISPCCMDSSBYTE0 =
{
  .aBSP      = NULL,
  .nBSPLen   = 0,
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(DISP_CC_MDSS_BYTE0_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_DISPCC_DISPCCMDSSESC0 =
{
  .aBSP      = ClockDomainBSP_DISPCC_DISPCCMDSSESC0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_DISPCC_DISPCCMDSSESC0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(DISP_CC_MDSS_ESC0_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_DISPCC_DISPCCMDSSMDP =
{
  .aBSP      = ClockDomainBSP_DISPCC_DISPCCMDSSMDP,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_DISPCC_DISPCCMDSSMDP),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(DISP_CC_MDSS_MDP_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_DISPCC_DISPCCMDSSPCLK0 =
{
  .aBSP      = NULL,
  .nBSPLen   = 0,
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(DISP_CC_MDSS_PCLK0_CMD_RCGR),
    .nMNDWidth  = 8,
  },
};

static ClockDomainNodeType ClockDomain_DISPCC_DISPCCMDSSROT =
{
  .aBSP      = ClockDomainBSP_DISPCC_DISPCCMDSSROT,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_DISPCC_DISPCCMDSSROT),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(DISP_CC_MDSS_ROT_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_DISPCC_DISPCCMDSSVSYNC =
{
  .aBSP      = ClockDomainBSP_DISPCC_DISPCCMDSSESC0,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_DISPCC_DISPCCMDSSESC0),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(DISP_CC_MDSS_VSYNC_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_DISPCC_DISPCCPLLTESTMUX =
{
  .aBSP      = NULL,
  .nBSPLen   = 0,
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = 0,
  },
};

static ClockDomainNodeType ClockDomain_GCC_CLOCKDRIVERGENNOSOURCE =
{
  .aBSP      = NULL,
  .nBSPLen   = 0,
  .nFlags    = CLOCK_FLAG_READ_ONLY,
  .HALDomain = {
    .nCGRAddr   = 0,
  },
};

static ClockDomainNodeType ClockDomain_GCC_GCCCONFIGNOC =
{
  .aBSP      = ClockDomainBSP_GCC_GCCCONFIGNOC,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCCONFIGNOC),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_CONFIG_NOC_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_GCC_GCCMMSNOCNRTQX =
{
  .aBSP      = ClockDomainBSP_GCC_GCCMMSNOCNRTQX,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCMMSNOCNRTQX),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_MM_SNOC_NRT_QX_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_GCC_GCCMMSNOCRTQX =
{
  .aBSP      = ClockDomainBSP_GCC_GCCMMSNOCNRTQX,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCMMSNOCNRTQX),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_MM_SNOC_RT_QX_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_GCC_GCCSLEEP =
{
  .aBSP      = NULL,
  .nBSPLen   = 0,
  .nFlags    = CLOCK_FLAG_READ_ONLY,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SLEEP_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_GCC_GCCSNOCPERIPH =
{
  .aBSP      = ClockDomainBSP_GCC_GCCSNOCPERIPH,
  .nBSPLen   = SIZEOF_ARRAY(ClockDomainBSP_GCC_GCCSNOCPERIPH),
  .nFlags    = 0x0,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_SNOC_PERIPH_CMD_RCGR),
  },
};

static ClockDomainNodeType ClockDomain_GCC_GCCXO =
{
  .aBSP      = NULL,
  .nBSPLen   = 0,
  .nFlags    = CLOCK_FLAG_READ_ONLY,
  .HALDomain = {
    .nCGRAddr   = HWIO_ADDR(GCC_XO_CMD_RCGR),
  },
};


static ClockDomainNodeType *aDomains[] =
{
  &ClockDomain_DISPCC_DISPCCMDSSAHB,
  &ClockDomain_DISPCC_DISPCCMDSSBYTE0,
  &ClockDomain_DISPCC_DISPCCMDSSESC0,
  &ClockDomain_DISPCC_DISPCCMDSSMDP,
  &ClockDomain_DISPCC_DISPCCMDSSPCLK0,
  &ClockDomain_DISPCC_DISPCCMDSSROT,
  &ClockDomain_DISPCC_DISPCCMDSSVSYNC,
  &ClockDomain_DISPCC_DISPCCPLLTESTMUX,
  &ClockDomain_GCC_CLOCKDRIVERGENNOSOURCE,
  &ClockDomain_GCC_GCCCONFIGNOC,
  &ClockDomain_GCC_GCCMMSNOCNRTQX,
  &ClockDomain_GCC_GCCMMSNOCRTQX,
  &ClockDomain_GCC_GCCSLEEP,
  &ClockDomain_GCC_GCCSNOCPERIPH,
  &ClockDomain_GCC_GCCXO,
};


/*=========================================================================
      Clocks
==========================================================================*/

static ClockNodeType aClocks[] =
{
  /*-----------------------------------------------------------------------*/
  /* ClockDomain_DISPCC_DISPCCMDSSAHB                                      */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_mdss_ahb_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSAHB,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_AHB_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_non_gdsc_ahb_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSAHB,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_NON_GDSC_AHB_CBCR), HWIO_ADDR(DISP_CC_MDSS_RSCC_BCR), {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_rscc_ahb_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSAHB,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_RSCC_AHB_CBCR), HWIO_ADDR(DISP_CC_MDSS_RSCC_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_DISPCC_DISPCCMDSSBYTE0                                    */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_mdss_byte0_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSBYTE0,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_BYTE0_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_byte0_intf_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSBYTE0,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_BYTE0_INTF_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_DISPCC_DISPCCMDSSESC0                                     */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_mdss_esc0_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSESC0,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_ESC0_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_DISPCC_DISPCCMDSSMDP                                      */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_mdss_mdp_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSMDP,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_MDP_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_mdp_lut_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSMDP,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_MDP_LUT_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_spdm_mdp_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSMDP,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_SPDM_MDP_CBCR), HWIO_ADDR(DISP_CC_MDSS_SPDM_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_DISPCC_DISPCCMDSSPCLK0                                    */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_mdss_pclk0_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSPCLK0,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_PCLK0_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_spdm_pclk0_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSPCLK0,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_SPDM_PCLK0_CBCR), HWIO_ADDR(DISP_CC_MDSS_SPDM_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_DISPCC_DISPCCMDSSROT                                      */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_mdss_rot_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSROT,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_ROT_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_spdm_rot_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSROT,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_SPDM_ROT_CBCR), HWIO_ADDR(DISP_CC_MDSS_SPDM_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_DISPCC_DISPCCMDSSVSYNC                                    */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_mdss_rscc_vsync_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSVSYNC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_RSCC_VSYNC_CBCR), HWIO_ADDR(DISP_CC_MDSS_RSCC_BCR), {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_vsync_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCMDSSVSYNC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_VSYNC_CBCR), HWIO_ADDR(DISP_CC_MDSS_CORE_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_DISPCC_DISPCCPLLTESTMUX                                   */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_pll_test_clk",
    .pDomain   = &ClockDomain_DISPCC_DISPCCPLLTESTMUX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_PLL_TEST_CBCR), 0, {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_GCC_CLOCKDRIVERGENNOSOURCE                                */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_debug_clk",
    .pDomain   = &ClockDomain_GCC_CLOCKDRIVERGENNOSOURCE,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_DEBUG_CBCR), 0, {0, 0} },
    },
  },
  {
    .szName    = "disp_cc_mdss_spdm_debug_clk",
    .pDomain   = &ClockDomain_GCC_CLOCKDRIVERGENNOSOURCE,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_MDSS_SPDM_DEBUG_CBCR), HWIO_ADDR(DISP_CC_MDSS_SPDM_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_disp_gpll0_div_clk_src",
    .pDomain   = &ClockDomain_GCC_CLOCKDRIVERGENNOSOURCE,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { 0, HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE), 0x100000} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_GCC_GCCCONFIGNOC                                          */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "gcc_camera_ahb_clk",
    .pDomain   = &ClockDomain_GCC_GCCCONFIGNOC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_CAMERA_AHB_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_disp_ahb_clk",
    .pDomain   = &ClockDomain_GCC_GCCCONFIGNOC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_DISP_AHB_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_qmip_camera_nrt_ahb_clk",
    .pDomain   = &ClockDomain_GCC_GCCCONFIGNOC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_QMIP_CAMERA_NRT_AHB_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE_1), 0x1} },
    },
  },
  {
    .szName    = "gcc_qmip_camera_rt_ahb_clk",
    .pDomain   = &ClockDomain_GCC_GCCCONFIGNOC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_QMIP_CAMERA_RT_AHB_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE_1), 0x4} },
    },
  },
  {
    .szName    = "gcc_qmip_disp_ahb_clk",
    .pDomain   = &ClockDomain_GCC_GCCCONFIGNOC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_QMIP_DISP_AHB_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE_1), 0x2} },
    },
  },
  {
    .szName    = "gcc_qmip_video_vcodec_ahb_clk",
    .pDomain   = &ClockDomain_GCC_GCCCONFIGNOC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_QMIP_VIDEO_VCODEC_AHB_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE), 0x2000000} },
    },
  },
  {
    .szName    = "gcc_video_ahb_clk",
    .pDomain   = &ClockDomain_GCC_GCCCONFIGNOC,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_VIDEO_AHB_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_GCC_GCCMMSNOCNRTQX                                        */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "gcc_cam_throttle_nrt_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCNRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_CAM_THROTTLE_NRT_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE), 0x8000000} },
    },
  },
  {
    .szName    = "gcc_mm_snoc_nrt_qx_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCNRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_MM_SNOC_NRT_QX_CBCR), HWIO_ADDR(GCC_MM_NRT_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_mm_snoc_tbu_nrt_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCNRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_MM_SNOC_TBU_NRT_CBCR), HWIO_ADDR(GCC_MM_NRT_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_mmnrt_throttle_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCNRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_MMNRT_THROTTLE_CBCR), HWIO_ADDR(GCC_MM_NRT_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_video_axi0_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCNRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_VIDEO_AXI0_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_video_throttle_core_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCNRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_VIDEO_THROTTLE_CORE_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE), 0x10000000} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_GCC_GCCMMSNOCRTQX                                         */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "gcc_cam_throttle_rt_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_CAM_THROTTLE_RT_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE), 0x4000000} },
    },
  },
  {
    .szName    = "gcc_disp_hf_axi_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_DISP_HF_AXI_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_disp_throttle_core_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_DISP_THROTTLE_CORE_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {HWIO_ADDR(GCC_PROC_CLK_BRANCH_ENA_VOTE_1), 0x20} },
    },
  },
  {
    .szName    = "gcc_mm_snoc_rt_qx_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_MM_SNOC_RT_QX_CBCR), HWIO_ADDR(GCC_MM_RT_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_mm_snoc_tbu_rt_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_MM_SNOC_TBU_RT_CBCR), HWIO_ADDR(GCC_MM_RT_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_mmrt_throttle_clk",
    .pDomain   = &ClockDomain_GCC_GCCMMSNOCRTQX,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_MMRT_THROTTLE_CBCR), HWIO_ADDR(GCC_MM_RT_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_GCC_GCCSLEEP                                              */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_sleep_clk",
    .pDomain   = &ClockDomain_GCC_GCCSLEEP,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_SLEEP_CBCR), 0, {0, 0} },
    },
  },
  {
    .szName    = "gcc_disp_sleep_clk",
    .pDomain   = &ClockDomain_GCC_GCCSLEEP,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_DISP_SLEEP_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_GCC_GCCSNOCPERIPH                                         */
  /*-----------------------------------------------------------------------*/

  /*
   * Fake clock added with domain name since there are no actual branches
   * on the domain. Used to control frequency.
   */
  {
    .szName    = "gcc_snoc_periph_clk_src",
    .pDomain   = &ClockDomain_GCC_GCCSNOCPERIPH,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { 0, 0, {0, 0} },
    },
  },

  /*-----------------------------------------------------------------------*/
  /* ClockDomain_GCC_GCCXO                                                 */
  /*-----------------------------------------------------------------------*/
  {
    .szName    = "disp_cc_xo_clk",
    .pDomain   = &ClockDomain_GCC_GCCXO,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(DISP_CC_XO_CBCR), 0, {0, 0} },
    },
  },
  {
    .szName    = "gcc_camera_xo_clk",
    .pDomain   = &ClockDomain_GCC_GCCXO,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_CAMERA_XO_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_disp_xo_clk",
    .pDomain   = &ClockDomain_GCC_GCCXO,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_DISP_XO_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_mm_snoc_qosgen_extref_clk",
    .pDomain   = &ClockDomain_GCC_GCCXO,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_MM_SNOC_QOSGEN_EXTREF_CBCR), HWIO_ADDR(GCC_MM_RT_BCR), {0, 0} },
    },
  },
  {
    .szName    = "gcc_video_xo_clk",
    .pDomain   = &ClockDomain_GCC_GCCXO,
    .nFlags    = 0x0,
    .HALClock  = {
      .mRegisters   = { HWIO_ADDR(GCC_VIDEO_XO_CBCR), HWIO_ADDR(GCC_MMSS_BCR), {0, 0} },
    },
  },
};


/*=========================================================================
      Power Domains
==========================================================================*/

static ClockPowerDomainNodeType aPowerDomains[] =
{
  {
    .szName         = "disp_cc_mdss_core_gdsc",
    .nFlags         = 0x0,
    .HALPowerDomain = {
      .nGDSCRAddr   = HWIO_ADDR(DISP_CC_MDSS_CORE_GDSCR),
    },
  },
  {
    .szName         = "gcc_mm_nrt_gdsc",
    .nFlags         = 0x0,
    .HALPowerDomain = {
      .nGDSCRAddr   = HWIO_ADDR(GCC_MM_NRT_GDSCR),
    },
  },
  {
    .szName         = "gcc_mm_rt_gdsc",
    .nFlags         = 0x0,
    .HALPowerDomain = {
      .nGDSCRAddr   = HWIO_ADDR(GCC_MM_RT_GDSCR),
    },
  },
};


#if 0
/*=========================================================================
      Remote NPA Resources
==========================================================================*/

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
      Main BSP
==========================================================================*/

ClockBSPType ClockBSP =
{
  .aClocks           = aClocks,
  .nNumClocks        = SIZEOF_ARRAY(aClocks),
  .aDomains          = aDomains,
  .nNumDomains       = SIZEOF_ARRAY(aDomains),
  .aSources          = aSources,
  .nNumSources       = SIZEOF_ARRAY(aSources),
  .aPowerDomains     = aPowerDomains,
  .nNumPowerDomains  = SIZEOF_ARRAY(aPowerDomains),
  .nFlags            = 0x0,
  .SafeMuxConfig     = { 0, 2, 0, 0 },
  //.aRemoteNodes      = aRemoteNodes,
  //.nNumRemoteNodes   = SIZEOF_ARRAY(aRemoteNodes),
};


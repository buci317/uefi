#ifndef __MDSSPlatform_6xx_H__
#define __MDSSPlatform_6xx_H__
/*=============================================================================
 
  File: MDSSPlatform_6xx.h

  Internal header file for MDSS 6xx library


  Copyright (c) 2019-2021 Qualcomm Technologies, Inc.  All Rights Reserved.
  Confidential and Proprietary - Qualcomm Technologies, Inc.
=============================================================================*/

/*===========================================================================

                     INCLUDE FILES FOR MODULE

===========================================================================*/
#include "MDPLib_i.h"

/*===========================================================================
                                Defines 
===========================================================================*/
#define RES_MAX_FAMILY_MAJOR                         7
#define RES_MAX_FAMILY_MINOR6XX                      11
#define XO_DEFAULT_FREQ_IN_HZ                        19200000 

/*=========================================================================
     MDSS 6.x.x Tables
==========================================================================*/
MDPExternalClockEntry            sDSI0ExtClocks_6xx[] = 
{
  {"disp_cc_mdss_esc0_clk",          0, 1, 0, 0, 0, 0},     // Index 0 : primary source :XO , Secondary source : dsi pll
  {"disp_cc_mdss_pclk0_clk",         1, 0, 0, 0, 0, 0},     // Index 1 : Source DSI0_PLL
  {"disp_cc_mdss_byte0_clk",         1, 0, 0, 0, 0, 0},     // Index 2 : Source DSI0_PLL
  {"disp_cc_mdss_byte0_intf_clk",    1, 0, 2, 0, 0, 0},     // Index 3 : Source DSI0_PLL
  {"disp_cc_mdss_byte0_div_clk_src", 0, 0, 0, 0, 0, 0, 1},
  {"\0",                             0, 0, 0, 0, 0, 0},
};

MDPExternalClockEntry            sDSI1ExtClocks_6xx[] = 
{
  {"disp_cc_mdss_esc1_clk",          0, 1, 0, 0, 0, 0},     // Index 0 : primary source :XO , Secondary source : dsi pll
  {"disp_cc_mdss_pclk1_clk",         2, 0, 0, 0, 0, 0},     // Index 1 : Source DSI1_PLL
  {"disp_cc_mdss_byte1_clk",         2, 0, 0, 0, 0, 0},     // Index 2 : Source DSI1_PLL
  {"disp_cc_mdss_byte1_intf_clk",    2, 0, 2, 0, 0, 0},     // Index 3 : Source DSI1_PLL
  {"disp_cc_mdss_byte1_div_clk_src", 0, 0, 0, 0, 0, 0, 1},
  {"\0",                             0, 0, 0, 0, 0, 0},  
};

MDPExternalClockEntry            sDSI0ExtClocks_610x[] = 
{
  {"disp_cc_mdss_esc0_clk",          0, 1, 0, 0, 0, 0},     // Index 0 : primary source :XO , Secondary source : dsi pll
  {"disp_cc_mdss_pclk0_clk",         1, 0, 0, 0, 0, 0},     // Index 1 : Source DSI0_PLL
  {"disp_cc_mdss_byte0_clk",         1, 0, 0, 0, 0, 0},     // Index 2 : Source DSI0_PLL
  {"disp_cc_mdss_byte0_intf_clk",    1, 0, 2, 0, 0, 0},     // Index 3 : Source DSI0_PLL
  {"disp_cc_mdss_byte0_div_clk_src", 0, 0, 0, 0, 0, 0, 2},
  {"\0",                             0, 0, 0, 0, 0, 0},
};

MDPExternalClockEntry            sDSI1ExtClocks_610x[] = 
{
  {"disp_cc_mdss_esc1_clk",          0, 1, 0, 0, 0, 0},     // Index 0 : primary source :XO , Secondary source : dsi pll
  {"disp_cc_mdss_pclk1_clk",         2, 0, 0, 0, 0, 0},     // Index 1 : Source DSI1_PLL
  {"disp_cc_mdss_byte1_clk",         2, 0, 0, 0, 0, 0},     // Index 2 : Source DSI1_PLL
  {"disp_cc_mdss_byte1_intf_clk",    2, 0, 2, 0, 0, 0},     // Index 3 : Source DSI1_PLL
  {"disp_cc_mdss_byte1_div_clk_src", 0, 0, 0, 0, 0, 0, 2},
  {"\0",                             0, 0, 0, 0, 0, 0},  
};

/*For Dual DSI Split display, DSI0/DSI1 share same PLL-- DSI0_PLL */
MDPExternalClockEntry            sDSI1SharedSourceExtClocks_6xx[] = 
{
  {"disp_cc_mdss_esc1_clk",           0, 1, 0, 0, 0, 0},     // Index 0 : primary source :XO , Secondary source : dsi pll
  {"disp_cc_mdss_pclk1_clk",          1, 0, 0, 0, 0, 0},     // Index 1 : Source DSI0_PLL
  {"disp_cc_mdss_byte1_clk",          1, 0, 0, 0, 0, 0},     // Index 2 : Source DSI0_PLL
  {"disp_cc_mdss_byte1_intf_clk",     1, 0, 2, 0, 0, 0},     // Index 3 : Source DSI0_PLL
  {"disp_cc_mdss_byte0_div_clk_src",  0, 0, 0, 0, 0, 0, 2},
  {"\0",                              0, 0, 0, 0, 0, 0},  
}; 

/* MDSS Clock list for MDSS 6.x.x */
const MDPClockEntry MDSSClocks_6xx[] =
{
  {"gcc_disp_hf_axi_clk",           240000000, NULL, 0x0}, /* SVS */ 
  {"disp_cc_mdss_ahb_clk",                  0, NULL, 0x0},
  {"disp_cc_mdss_mdp_clk",          383000000, NULL, 0x0}, /* SVS */
  {"disp_cc_mdss_vsync_clk",        0,         NULL, 0x0},
  {"\0",                            0,         NULL, 0x0}
};

/* DSI0 Clock list
*/
const MDPClockEntry DSI0Clocks_6xx[] =
{
  {"disp_cc_mdss_esc0_clk",         0, NULL, 0x0},
  {"disp_cc_mdss_byte0_clk",        0, NULL, 0x0},
  {"disp_cc_mdss_byte0_intf_clk",   0, NULL, 0x0},
  {"disp_cc_mdss_byte0_div_clk_src",0, NULL, MDP_CLOCKFLAG_CDIV},
  {"disp_cc_mdss_pclk0_clk",        0, NULL, 0x0},
  {"\0"                    ,        0, NULL, 0x0}
};

/* DSI1 Clock list
*/
const MDPClockEntry DSI1Clocks_6xx[] =
{
  {"disp_cc_mdss_esc1_clk",         0, NULL, 0x0},
  {"disp_cc_mdss_byte1_clk",        0, NULL, 0x0},
  {"disp_cc_mdss_byte1_intf_clk",   0, NULL, 0x0},
  {"disp_cc_mdss_byte1_div_clk_src",0, NULL, MDP_CLOCKFLAG_CDIV},
  {"disp_cc_mdss_pclk1_clk",        0, NULL, 0x0},
  {"\0"                    ,        0, NULL, 0x0}
};


/* Disp CC XO clock
*/
const MDPClockEntry DispCcXoClk_6xx[] =
{
  {"gcc_disp_ahb_clk",           0, NULL, MDP_CLOCKFLAG_SHARED},
  {"gcc_disp_throttle_core_clk", 0, NULL, MDP_CLOCKFLAG_SHARED},
  {"disp_cc_xo_clk",             0, NULL, MDP_CLOCKFLAG_SHARED},
  {"\0", 0, NULL}
};

/* MDSS power domain list
*/
const MDPPowerDomainEntry MDSS6xxPowerDomain[] = 
{
  {"mdss_core_gdsc",        0x0},
  {"\0",                    0x0}
};

/* Disp CC XO clock
*/
const MDPClockEntry DispCcXoClk_610x[] =
{
  {"disp_cc_mdss_ahb_clk",           0, NULL, MDP_CLOCKFLAG_SHARED},
  {"gcc_disp_throttle_core_clk",     0, NULL, MDP_CLOCKFLAG_SHARED},
  {"disp_cc_xo_clk",                 0, NULL, MDP_CLOCKFLAG_SHARED},
  {"\0",                             0, NULL}
};

/* MDSS power domain list
*/
const MDPPowerDomainEntry MDSS610xPowerDomain[] = 
{
  {"disp_cc_mdss_core_gdsc",        0x0},
  {"\0",                            0x0}
};

/* MDSS resource list for MDSS 6.x.0
*/
const MDP_ResourceList sMDP6xxResources =
{
  (MDPPowerDomainEntry*) &MDSS6xxPowerDomain,   /* Power domain    */
  (MDPClockEntry*)       &DispCcXoClk_6xx,      /* DISP_CC clocks  */
  (MDPClockEntry*)       &MDSSClocks_6xx,       /* MDP clocks      */
  (MDPClockEntry*)       &DSI0Clocks_6xx,       /* DSI clocks      */
                         NULL,                  /* DSI clocks      */
                         NULL,
                         NULL,                  /* DP1 clocks      */
                         NULL                   /* EDP clocks      */
};

/* MDSS resource list for MDSS 6.x.0
*/
const MDP_ResourceList sMDP610xResources =
{
  (MDPPowerDomainEntry*) &MDSS610xPowerDomain,   /* Power domain    */
  (MDPClockEntry*)       &DispCcXoClk_610x,      /* DISP_CC clocks  */
  (MDPClockEntry*)       &MDSSClocks_6xx,        /* MDP clocks      */
  (MDPClockEntry*)       &DSI0Clocks_6xx,        /* DSI clocks      */
                         NULL,                   /* DSI clocks      */
                         NULL,                   
                         NULL,                   /* DP1 clocks      */
                         NULL                    /* EDP clocks      */
};

/* MDP External resource list for MDSS 6.x.x
*/
const MDP_ExtClockResourceList sMDP6xxExtClockResources =
{
  (MDPExternalClockEntry*)   &sDSI0ExtClocks_6xx,               /* DSI0 Ext clocks      */
                             NULL,                              /* DSI1 Ext clocks      */
                             NULL,                              /* DSI shared clocks for dual DSI */
                             NULL,                              /* DP0 Ext clocks      */
                             NULL,                              /* DP1 Ext clocks      */
                             NULL                               /* EDP Ext clocks      */
};

/* MDP External resource list for MDSS 6.x.x
*/
const MDP_ExtClockResourceList sMDP610xExtClockResources =
{
  (MDPExternalClockEntry*)   &sDSI0ExtClocks_610x,              /* DSI0 Ext clocks      */
                             NULL,                              /* DSI1 Ext clocks      */
                             NULL,                              /* DSI shared clocks for dual DSI */
                             NULL,                              /* DP0 Ext clocks      */
                             NULL,                              /* DP1 Ext clocks      */
                             NULL                               /* EDP Ext clocks      */
};

/* Display resource list - MDSS 6.3.0
*/
const DisplayResourceList sDisplayMDP63xResources =
{
  (MDP_ResourceList*)          &sMDP6xxResources,             /* MDP Resources      */
  (MDP_ExtClockResourceList*)  &sMDP6xxExtClockResources,     /* MDP Ext Resources  */
};

/* Display resource list - MDSS 6.5.0
*/
const DisplayResourceList sDisplayMDP65xResources =
{
  (MDP_ResourceList*)          &sMDP6xxResources,             /* MDP Resources      */
  (MDP_ExtClockResourceList*)  &sMDP6xxExtClockResources,     /* MDP Ext Resources  */
};

/* Display resource list - MDSS 6.10.0
*/
const DisplayResourceList sDisplayMDP610xResources =
{
  (MDP_ResourceList*)          &sMDP610xResources,              /* MDP Resources      */
  (MDP_ExtClockResourceList*)  &sMDP610xExtClockResources,     /* MDP Ext Resources  */
};

/*=========================================================================
       Top level Tables
 ==========================================================================*/
/* Reesource list for MDSS 6xx
*/
const MDP_HwMinorFamilyResourceList asHarwareFamilyMinor[RES_MAX_FAMILY_MINOR6XX] = {
  {MDSS_DEVICE_VERSION_06_00, NULL},                                               /* MDSS Family 6.0.x           */
  {MDSS_DEVICE_VERSION_06_01, NULL},                                               /* MDSS Family 6.1.x           */
  {MDSS_DEVICE_VERSION_06_02, NULL},                                               /* MDSS Family 6.2.x,  Rennell */
  {MDSS_DEVICE_VERSION_06_03, (DisplayResourceList*)&sDisplayMDP63xResources},     /* MDSS Family 6.3.x,  Kamorta */
  {MDSS_DEVICE_VERSION_06_04, NULL},                                               /* MDSS Family 6.4.x,          */
  {MDSS_DEVICE_VERSION_06_05, (DisplayResourceList*)&sDisplayMDP65xResources},     /* MDSS Family 6.5.x,  Agatti  */
  {MDSS_DEVICE_VERSION_06_06, NULL},                                               /* MDSS Family 6.6.x,          */
  {MDSS_DEVICE_VERSION_06_07, NULL},                                               /* MDSS Family 6.7.x,          */
  {MDSS_DEVICE_VERSION_06_08, NULL},                                               /* MDSS Family 6.8.x,          */
  {MDSS_DEVICE_VERSION_06_09, NULL},                                               /* MDSS Family 6.9.x,          */
  {MDSS_DEVICE_VERSION_06_10, (DisplayResourceList*)&sDisplayMDP610xResources},    /* MDSS Family 6.10.x, Divar   */
};

/* MDP resource list  based on MDP major version. 
*/
const MDP_HwMajorFamilyResourceList asHarwareFamilyMajor[RES_MAX_FAMILY_MAJOR] = {
    {NULL},                                                     /* MDSS Family 0xx   */
    {NULL},                                                     /* MDSS Fmaily 1xx (Badger Family)       */
    {NULL},                                                     /* MDSS Family 2xx   */
    {NULL},                                                     /* MDSS Family 3xx   */
    {NULL},                                                     /* MDSS Fmaily 4xx (Napali Family)  */
    {NULL},                                                     /* MDSS Fmaily 5xx (Hana/Poipu Family)  */
    {(MDP_HwMinorFamilyResourceList*)&asHarwareFamilyMinor},    /* MDSS Fmaily 6xx (Kona Family)  */
};

#endif // __MDSSPlatform_6xx_H__
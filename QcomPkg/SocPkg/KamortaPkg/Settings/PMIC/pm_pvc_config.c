/*! \file
*  \n
*  \brief  pm_pvc_config.c
*  \n
*  \n This file contains pmic configuration data specific for SPMI Controller's
      Peripheral for SDM845 device..
*  \n
*  \n &copy; Copyright 2015-2019 Qualcomm Technologies Incorporated, All Rights Reserved
*/
/* =======================================================================
Edit History
This section contains comments describing changes made to this file.
Notice that changes are listed in reverse chronological order.

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Settings/PMIC/pm_pvc_config.c#4 $

when       who    what, where, why
--------   ---    ----------------------------------------------------------
03/22/18   aab    Updated MGPI2 Negative edge data to: 0xC0
12/19/17   aab    Updated MGPI configuration for SDM855 Target 
02/01/17   aab    Supported SDM845 target.  Added SPMI,PVC, MGPI and VIOCTL configurations
08/25/15   vtw    Created.
========================================================================== */

/*-------------------------------------------------------------------------
* Include Files
* ----------------------------------------------------------------------*/

#include "SpmiCfg.h"
#include "odm_features.h"

/*-------------------------------------------------------------------------
* Preprocessor Definitions and Constants
* ----------------------------------------------------------------------*/

/* Converts a PVC port index to an overall PMIC Arbiter port index */
#define PVC_PORT_TO_PMIC_ARB_PORT(p) (p+1)

/*   Port assignment in Kamorta   */
#define APPS0_PORT      0   /* APPS Port 0  */
#define APPS1_PORT      1   /* APPS Port 1  */
#define MGPI_PVC_PORT   6   /* UICC MGPI port 6  */

/*-------------------------------------------------------------------------
* Static Variable Definitions
* ----------------------------------------------------------------------*/

/*
 * pm_pvc_apps0_addr
 *
 * PVC port addr for APPS0 Gold cluster.
 */
SpmiCfg_Ppid pm_pvc_apps0_addr[] =
{
  {0x1, 0x1440}, /* Waimea, S1_CTRL_VSET_LB  s1 and s2 are ganged here */
  {0x1, 0x1441}, /* Waimea, S1_CTRL_VSET_UB */
  {0x1, 0x1445}, /* Waimea, S1_CTRL_MODE_CTL */
  {0x1, 0x1446}  /* Waimea, S1_CTRL_EN_CTL */
};

const SpmiCfg_PvcPortCfg pm_pvc_apps0_cfg = {APPS0_PORT, SPMI_ACCESS_PRIORITY_LOW, pm_pvc_apps0_addr, sizeof(pm_pvc_apps0_addr)/sizeof(SpmiCfg_Ppid)};

/*
 * pm_pvc_apps1_addr
 *
 * PVC port addr for APPS1 Silver cluster block.
 */
SpmiCfg_Ppid pm_pvc_apps1_addr[] =
{
  {0x1, 0x1440}, /* Waimea, S1_CTRL_VSET_LB  s1 and s2 are ganged here */
  {0x1, 0x1441}, /* Waimea, S1_CTRL_VSET_UB */
  {0x1, 0x1445}, /* Waimea, S1_CTRL_MODE_CTL */
  {0x1, 0x1446}  /* Waimea, S1_CTRL_EN_CTL */
};

const SpmiCfg_PvcPortCfg pm_pvc_apps1_cfg = {APPS1_PORT, SPMI_ACCESS_PRIORITY_LOW, pm_pvc_apps1_addr, sizeof(pm_pvc_apps1_addr)/sizeof(SpmiCfg_Ppid)};

/*
 * pm_pvc_mgpi_addr
 *
 * PVC port addr for UICC MGPI block.
 */
SpmiCfg_Ppid pm_pvc_mgpi_addr[] =
{
  {0x1, 0x5246}, /* MGPI0 , L19A_EN_CTL UICC1 */
  {0x1, 0x5346}, /* MGPI1 , L20A_EN_CTL UICC2 */
  {0x1, 0x5546}, /* MGPI2 , SD card removal detection. Default disabled unless for QRD     */
  {0x0, 0x096A}, /* MGPI3 , WLAN/BT(WLAN_SW_EN_CTRL), PBS Seq */
  {0x0, 0x5449}, /* MGPI4 , NFC, RFCLK1 */
  {0x0, 0x096B}, /* MGPI5 , LPI_PWR_SEQ  */
  {0x0, 0x0967}, /* MGPI6 , Wcss_pwr_req, RFCLK2 PC and PBS Seq */
  {0x0, 0x0965}  /* MGPI7 , CXO_EN LNBBCLK1_PC*/  
};

const SpmiCfg_PvcPortCfg pm_pvc_uicc_mgpi_cfg = {MGPI_PVC_PORT, SPMI_ACCESS_PRIORITY_LOW, pm_pvc_mgpi_addr, sizeof(pm_pvc_mgpi_addr)/sizeof(SpmiCfg_Ppid)};

/*
 * pm_arb_pvc_cfg
 *
 * PMIC Arbiter PVC ports config.
 */
const SpmiCfg_PvcPortCfg* pm_arb_pvc_port_cfg[] = {&pm_pvc_apps0_cfg, &pm_pvc_apps1_cfg, &pm_pvc_uicc_mgpi_cfg};

uint32 pm_arb_pvc_port_cfg_size[] = {sizeof(pm_arb_pvc_port_cfg) / sizeof(SpmiCfg_PvcPortCfg*)};



/*
 * pm_mgpi_port_cfg
 *
 * PMIC MGPI ports config.  //TODO
 */
const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_0_cfg = 
{
  0,                 /* MGPI Port id */
  MGPI_PVC_PORT,     /* PVC Port id */
  FALSE,             /* Positive edge enable */
  0,                 /* Positive edge PVC port address index */
  0,                 /* Positive edge data */
  TRUE,              /* Negative edge enable */
  0,                 /* Negative edge PVC port address index */
  0,                 /* Negative edge data */
  FALSE,             /* MUX Sel Valid Flag*/
  0,                 /* MUX Sel Value */
};

const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_1_cfg = 
{
  1,                /* MGPI Port id */
  MGPI_PVC_PORT,    /* PVC Port id */
  FALSE,            /* Positive edge enable */
  0,                /* Positive edge PVC port address index */
  0,                /* Positive edge data */
  TRUE,             /* Negative edge enable */
  1,                /* Negative edge PVC port address index */
  0,                /* Negative edge data */
  FALSE,            /* MUX Sel Valid Flag*/
  0                 /* MUX Sel Value */
};
#if defined(ODM_PROJECT_MC561) || defined(ODM_PROJECT_MC541) || defined(ODM_PROJECT_MT5610)
const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_2_cfg =
{
  2,                 /* MGPI Port id */
  MGPI_PVC_PORT,     /* PVC Port id */
  FALSE,              /* Positive edge enable */
  2,                 /* Positive edge PVC port address index */
  0,                 /* Positive edge data */
  FALSE,             /* Negative edge enable */
  0,                 /* Negative edge PVC port address index */
  0,                 /* Negative edge data */
  TRUE,              /* MUX Sel Valid Flag*/
  0                  /* MUX Sel Value */
};
#else
const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_2_cfg = 
{
  2,                 /* MGPI Port id */
  MGPI_PVC_PORT,     /* PVC Port id */
  TRUE,              /* Positive edge enable */
  2,                 /* Positive edge PVC port address index */
  0,                 /* Positive edge data */
  FALSE,             /* Negative edge enable */
  0,                 /* Negative edge PVC port address index */
  0,                 /* Negative edge data */
  TRUE,              /* MUX Sel Valid Flag*/
  0                  /* MUX Sel Value */
};
#endif
const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_3_cfg = 
{
  3,                 /* MGPI Port id */
  MGPI_PVC_PORT,     /* PVC Port id */
  TRUE,              /* Positive edge enable */
  3,                 /* Positive edge PVC port address index */
  1,                 /* Positive edge data */
  TRUE,              /* Negative edge enable */
  3,                 /* Negative edge PVC port address index */
  0,                 /* Negative edge data */
  TRUE,              /* MUX Sel Valid Flag*/
  0                  /* MUX Sel Value */
};

const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_4_cfg = 
{
  4,                 /* MGPI Port id */
  MGPI_PVC_PORT,     /* PVC Port id */
  TRUE,              /* Positive edge enable */
  4,                 /* Positive edge PVC port address index */
  0xC0,              /* Positive edge data */
  TRUE,              /* Negative edge enable */
  4,                 /* Negative edge PVC port address index */
  0,                 /* Negative edge data */
  TRUE,              /* MUX Sel Valid Flag*/
  0                  /* MUX Sel Value */
};

const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_5_cfg = 
{
  5,                 /* MGPI Port id */
  MGPI_PVC_PORT,     /* PVC Port id */
  TRUE,              /* Positive edge enable */
  5,                 /* Positive edge PVC port address index */
  0,                 /* Positive edge data */
  TRUE,              /* Negative edge enable */
  5,                 /* Negative edge PVC port address index */
  1,                 /* Negative edge data */
  FALSE,             /* MUX Sel Valid Flag*/
  0                  /* MUX Sel Value */
};

const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_6_cfg = 
{
  6,                 /* MGPI Port id */
  MGPI_PVC_PORT,     /* PVC Port id */
  TRUE,              /* Positive edge enable */
  6,                 /* Positive edge PVC port address index */
  1,                 /* Positive edge data */
  TRUE,              /* Negative edge enable */
  6,                 /* Negative edge PVC port address index */
  0,                 /* Negative edge data */
  FALSE,             /* MUX Sel Valid Flag*/
  0                  /* MUX Sel Value */
};

const SpmiBusCfg_MgpiPortCfg pm_mgpi_port_7_cfg = 
{
  7,                 /* MGPI Port id */
  MGPI_PVC_PORT,     /* PVC Port id */
  TRUE,              /* Positive edge enable */
  7,                 /* Positive edge PVC port address index */
  1,                 /* Positive edge data */
  TRUE,              /* Negative edge enable */
  7,                 /* Negative edge PVC port address index */
  0,                 /* Negative edge data */
  FALSE,             /* MUX Sel Valid Flag*/
  0                  /* MUX Sel Value */
};
const SpmiBusCfg_MgpiPortCfg* pm_mgpi_port_cfg[] = {&pm_mgpi_port_0_cfg, &pm_mgpi_port_1_cfg, &pm_mgpi_port_2_cfg, &pm_mgpi_port_3_cfg, &pm_mgpi_port_4_cfg, &pm_mgpi_port_5_cfg, &pm_mgpi_port_6_cfg,&pm_mgpi_port_7_cfg};

uint32 pm_mgpi_port_cfg_size[] = {sizeof(pm_mgpi_port_cfg) / sizeof(SpmiBusCfg_MgpiPortCfg*)};


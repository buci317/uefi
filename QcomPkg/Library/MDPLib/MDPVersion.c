/*=============================================================================
 
  File: MDPLIb.c
 
  Source file for MDP functions
  
 
  Copyright (c) 2011-2019, 2021 Qualcomm Technologies, Inc.  All Rights Reserved.
  Qualcomm Technologies Proprietary and Confidential.
=============================================================================*/
#include "MDPLib.h"
#include "MDPLib_i.h"
#include "MDPSystem.h"

/*=========================================================================
     Default Defines
==========================================================================*/

/* Maximum number of minor versions supported */
#define MDP_MAX_MINOR_VERSION            11
  
              
/*=========================================================================
     Local Static Variables
==========================================================================*/



/*=========================================================================
     Local Static Functions
==========================================================================*/

/* MDSS5xx Resolution Capabilities
*/
static const MDP_ResolutionCaps sResolutionCaps_MDSS6xx =
{
    2,     /* uMinLayerWidth  */
    2,     /* uMinLayerHeight */
    2160,  /* uMaxLayerWidth  */
    2048,  /* uMaxLayerHeight */
};

/**************************************************************
* MDSS5xx PP (Ping-Pong) Capabilities
*
* Note: set MDP_PINGPONG_CAP_PINGPONG_SPLIT in uPPFeatureFlags to enable pingpong-split
*************************************************************/
static const MDP_PingPongCaps sPPCaps_MDSS6xx[HAL_MDP_PINGPONG_MAX] =
{
    /* bSupported, uMaxWidth, uPPFeatureFlags */
    { FALSE,       0,         0 },                                // HAL_MDP_PING_PONG_NONE
    { TRUE,        2560,      0 },  // HAL_MDP_PING_PONG_0
    { FALSE,       0,         0 },                                // HAL_MDP_PING_PONG_1
    { FALSE,       0,         0 },                                // HAL_MDP_PING_PONG_2
    { FALSE,       0,         0 },                                // HAL_MDP_PING_PONG_3
    { FALSE,       0,         0 },                                // HAL_MDP_PING_PONG_4
};



/* Slave PingPong Buffer ID for PP split for all MDP versions
*/
static const HAL_MDP_PingPongId *PingPongSplitSlaveMapInfo[MDP_MAX_MINOR_VERSION] =
 {
    NULL,                           /* MDSS 6.0.0  */
    NULL,                           /* MDSS 6.1.0  */
    NULL,                           /* MDSS 6.2.0  */
    NULL,                           /* MDSS 6.3.0  */
    NULL,                           /* MDSS 6.4.0  */
    NULL,                           /* MDSS 6.5.0  */
	NULL,                           /* MDSS 6.6.0  */
    NULL,                           /* MDSS 6.7.0  */
    NULL,                           /* MDSS 6.8.0  */
	NULL,                           /* MDSS 6.9.0  */
    NULL,                           /* MDSS 6.10.0 */
};


/* MDSS53x Device Capabilities
 */
static const MDP_DeviceCaps sDeviceCaps_MDSS63x =
{
  &sResolutionCaps_MDSS6xx,
  &sPPCaps_MDSS6xx[0]
};


/* MDSS53x Device Capabilities
 */
static const MDP_DeviceCaps sDeviceCaps_MDSS65x =
{
  &sResolutionCaps_MDSS6xx,
  &sPPCaps_MDSS6xx[0]
};

/* MDSS610x Device Capabilities
 */
static const MDP_DeviceCaps sDeviceCaps_MDSS610x =
{
  &sResolutionCaps_MDSS6xx,
  &sPPCaps_MDSS6xx[0]
};


/* MDP Device caps  for all MDP versions
 */
/* MDP Device caps  for all MDP versions
 */
static const MDP_DeviceCaps *Device6xCapInfo[MDP_MAX_MINOR_VERSION] =
{
  NULL,                           /* MDSS 6.0.0  */
  NULL,                           /* MDSS 6.1.0  */
  NULL,                           /* MDSS 6.2.0  */
  &sDeviceCaps_MDSS63x,           /* MDSS 6.3.0  */
  NULL,                           /* MDSS 6.4.0  */
  &sDeviceCaps_MDSS65x,           /* MDSS 6.5.0  */
  NULL,                           /* MDSS 6.6.0  */
  NULL,                           /* MDSS 6.7.0  */
  NULL,                           /* MDSS 6.8.0  */
  NULL,                           /* MDSS 6.9.0  */
  &sDeviceCaps_MDSS610x,          /* MDSS 6.10.0 */
};

/*=========================================================================
      Public APIs
==========================================================================*/

MDP_Status MDPInitHwPrivateInfo(MDP_HwPrivateInfo *pHwPrivateInfo)
{
  MDP_Status          eStatus             = MDP_STATUS_OK;
  HAL_MDP_HwInfo      sHwInfo; 

  if (HAL_MDSS_STATUS_SUCCESS != HAL_MDP_ReadVersionInfo(&(pHwPrivateInfo->sMDPVersionInfo), &sHwInfo))
  {
     eStatus = MDP_STATUS_HW_ERROR;
  }
  else if ((pHwPrivateInfo->sMDPVersionInfo.uMinorVersion >= MDP_MAX_MINOR_VERSION) ||
           (NULL == Device6xCapInfo[pHwPrivateInfo->sMDPVersionInfo.uMinorVersion]))
  {
    // Invalid or unsupported hardware version
    eStatus = MDP_STATUS_NOT_SUPPORTED;
  }
  else
  {
    // MDP Device Caps
    pHwPrivateInfo->pDeviceCaps = Device6xCapInfo[pHwPrivateInfo->sMDPVersionInfo.uMinorVersion];

    // MDP PingPong buffer split slave ID mapping table
    pHwPrivateInfo->pPPSplitSlaveMap = PingPongSplitSlaveMapInfo[pHwPrivateInfo->sMDPVersionInfo.uMinorVersion];
  }

  return eStatus;
}


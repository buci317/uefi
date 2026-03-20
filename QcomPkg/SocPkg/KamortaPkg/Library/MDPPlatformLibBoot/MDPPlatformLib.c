/*=============================================================================
 
  File: MDPPlatformLib.c
 
  MDP platform specific functions
  
  Copyright (c) 2016-2020 Qualcomm Technologies, Inc.
  All Rights Reserved.
  Confidential and Proprietary - Qualcomm Technologies, Inc.
=============================================================================*/

#ifdef __cplusplus
extern "C" {
#endif

#include <PlatformInfo.h>
#include <Library/PcdLib.h>
#include <api/pmic/pm/pm_lcdb.h>
#include <api/pmic/pm/pm_wled.h>
#include <api/pmic/pm/pm_pwm.h>
#include <api/pmic/pm/pm_gpio.h>
#include <api/pmic/pm/pm_ldo.h>
#include <api/pmic/pm/pm_smps.h>
#include <api/pmic/pm/pm_boot.h>
#include <api/pmic/pm/pm_version.h>
#include "MDPTypes.h"
#include "MDPPlatformLib.h"
#include "MDPSystem.h"
#include "DDITlmm.h"
#include "pmapp_npa.h"
#include "npa.h"
#include "boot_extern_platforminfo_interface.h"

/* -----------------------------------------------------------------------
** Defines
** ----------------------------------------------------------------------- */
#define PCD_PANEL_TYPE_OEM                1

#define DSI_READ_ADDRESS_SIZE             2
#define DSI_READ_READBACK_SIZE            8

#define PLATFORM_PANEL_ID_MAX_COMMANDS    3       // maximum panel ID read commands

// PMIC Device Indices
#define PMIC_A                            0
#define PMIC_B                            1

#define PMIC_IBBLAB_READYTIME             25      // Maximum of milliseconds to wait for IBB/LAB to stabilize (Can be up to 8.8ms +/-16%)

/* SM6125 Main Panel CDP specific defines
*/
#define DEFAULT_DISP_RESET_GPIO           82   //GPIO number for LCD0_RESET
#define DEFAULT_DISP_TE_GPIO              81   //GPIO number for TE
#define DEFAULT_TOUCH_GPIO                71   //Integrated controller for Touch & display needs this gpio to be pulled up in Kamorta for reset

/* -----------------------------------------------------------------------
** Types
** ----------------------------------------------------------------------- */

/* Panel command ID list for dynamic panel detection
*/

typedef struct {
  uint8      address[DSI_READ_ADDRESS_SIZE];                                        // DCS command for panel ID
  uint8      expectedReadback[DSI_READ_READBACK_SIZE];                              // expected readback
} PlatformPanelIDCommandInfo;

/* Dynamic panel ID detection entry 
 */
typedef struct {
  uint8                         uCmdType;                                             // data type for panel ID DSI read
  uint32                        uTotalRetry;                                          // number of retry if DSI read fails
  PlatformPanelIDCommandInfo    panelIdCommands[PLATFORM_PANEL_ID_MAX_COMMANDS];      // commands for panel ID and expected readback
  uint32                        uLaneRemapOrder;                                      // Lane remap order
  const int8                   *psPanelCfg;                                           // pointer to the panel configuration
  uint32                        uPanelCfgSize;                                        // size of panel configuration data
  uint32                        uFlags;                                               // flags to set clock config for now, can set other config in future
} PlatformDSIDetectParams;

/* Power configuration 
 */
typedef struct
{
  MDP_PmicModuleControlType     ePMICSecondaryPower[MDP_DISPLAY_MAX];                 // Configuration for PMIC based secondary power source
} Panel_PowerCtrlParams;
/* NPA Client info
*/
typedef struct
{
  char*                         cResourceName;
  char*                         cClientName;
}NPAClientName;

/* -----------------------------------------------------------------------
** Local functions
** ----------------------------------------------------------------------- */

/* Platform detection 
*/
static MDP_Status ReadPlatformIDAndChipID(EFI_PLATFORMINFO_PLATFORM_INFO_TYPE *pPlatformInfo, EFIChipInfoIdType *pChipSetId, EFIChipInfoFamilyType *pChiSetFamily);


/* 8998 Main Panel CDP Functions
*/
static MDP_Status Panel_CDP_PowerUp(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
static MDP_Status Panel_CDP_PowerDown(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
static MDP_Status Panel_CDP_Reset(void);
static MDP_Status Panel_CDP_BacklightLevel(MDP_Display_IDType eDisplayId, BacklightConfigType *pBacklightConfig);
static MDP_Status Panel_CDP_PeripheralPower(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams, bool32 bPowerUp);
static void Panel_IBBLAB_WaitForReady();

/* Main Panel CDP/MTP Functions
*/


/* General helper functions */
MDP_Status SetDefaultGPIOState(GpioStateType *pGPIOList);


/*===========================================================================
 Local Configuration Definitions
 ===========================================================================*/
/******************************************************************
 *                Truly FHD+ TD4330                                 *
 *                                                                 *
 *                   1080x2280                                     *
 *                   Single-DSI                                    *
 *                   Video mode                                    *
 *******************************************************************/
const static int8 Truly_td4330_v2_fhd_vid_xmldata[] =
"<?xml version=\"1.0\" encoding=\"utf-8\"?>"
"<PanelName>TD4330Video</PanelName>"
"<PanelDescription>TD4330 video mode dsi truly panel</PanelDescription>"
"<Group id=\"Active Timing\">"
" <HorizontalActive>1080</HorizontalActive>"
" <HorizontalFrontPorch>40</HorizontalFrontPorch>"
" <HorizontalBackPorch>40</HorizontalBackPorch>"
" <HorizontalSyncPulse>20</HorizontalSyncPulse>"
" <HorizontalSyncSkew>0</HorizontalSyncSkew>"
" <HorizontalLeftBorder>0</HorizontalLeftBorder>"
" <HorizontalRightBorder>0</HorizontalRightBorder>"
" <VerticalActive>2280</VerticalActive>"
" <VerticalFrontPorch>10</VerticalFrontPorch>"
" <VerticalBackPorch>6</VerticalBackPorch>"
" <VerticalSyncPulse>2</VerticalSyncPulse>"
" <VerticalSyncSkew>0</VerticalSyncSkew>"
" <VerticalTopBorder>0</VerticalTopBorder>"
" <VerticalBottomBorder>0</VerticalBottomBorder>"
"</Group>"
"<Group id=\"Display Interface\">"
" <InterfaceType>8</InterfaceType>"
" <InterfaceColorFormat>3</InterfaceColorFormat>"
"</Group>"
"<Group id=\"DSI Interface\">"
" <DSIChannelId>1</DSIChannelId>"
" <DSIVirtualId>0</DSIVirtualId>"
" <DSIColorFormat>36</DSIColorFormat>"
" <DSITrafficMode>1</DSITrafficMode>"
" <DSILanes>4</DSILanes>"
" <DSILP11AtInit>True</DSILP11AtInit>"
" <DSILowPowerModeInBLLPEOF>True</DSILowPowerModeInBLLPEOF>"
" <DSILowPowerModeInBLLP>True</DSILowPowerModeInBLLP>"
" <DSIRefreshRate>0x3C0000</DSIRefreshRate>"
" <DSICmdSwapInterface>False</DSICmdSwapInterface>"
" <DSICmdUsingTrigger>False</DSICmdUsingTrigger>"
" <DSIControllerMapping>\n"
"  00\n"
" </DSIControllerMapping>\n"
"</Group>"
"<DSIInitSequence>"
" 29 B0 00\n"
" 29 B6 30 6B 00 06 03 0A 13 1A 6C 18 19 02\n"
" 29 B7 51 00 00 00\n"
" 29 B8 57 3D 19 BE 1E 0A 0A\n"
" 29 B9 6F 3D 28 BE 3C 14 0A\n"
" 29 BA B5 33 41 BE 64 23 0A\n"
" 29 BB 44 26 C3 1F 19 06 03 C0 00 00 10\n"
" 29 BC 32 4C C3 52 32 1F 03 F2 00 00 13\n"
" 29 BD 24 68 C3 AA 3F 32 03 FF 00 00 25\n"
" 29 BE 00 00 00 00 00 00 00 00 00 00 00 00\n"
" 29 C0 00 DC 00 DC 04 08 E8 00 04 00 03 78\n"
" 29 C1 30 00 00 11 11 00 00 00 22 00 05 20 FA 00 08 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n"
" 29 C2 06 E0 6E 01 03 00 02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 11 00 00 00 00 04 A0 C9 00 00 00 00 00 00 48 EB 00 00 01 00 00 00 11 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 11 00 00 00 00 00 00 DC 00 00 00 00 04 00 08 EF 00 00 00 00 00 11 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n"
" 29 C3 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 AA AA AA 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n"
" 29 C4 00 4C 00 3F 00 83 00 00 87 86 85 84 00 00 00 00 00 61 5D 5F 00 5E 60 62 00 00 00 02 00 83 00 00 87 86 85 84 00 00 00 00 00 61 5D 5F 00 5E 60 62 FF FF FF FF FF FF 00 0F 0E 00 0F 0E 00 00 00 00 00 00 00 0F EE 00 0F EE 00 00 E0 00 00 E0 0E 00 00 00 0E 00 00 00 00 00 FF 57 00 00 00 00 00 00 00\n"
" 29 C5 08 00 00 00 00\n"
" 29 C6 02 0A 08 FC FF FF FF 00 00 13 01 F0 0C 06 01 43 43 43 00 00 00 01 77 09 28 28 06 01 43 43 43 00 00 00 01 61 00 00 00 1C 01 00 00 00 00 00 00 00 00 00 00 00 00 20 20 00 00\n"
" 29 C7 00 00 00 E0 01 E9 02 7E 02 05 02 90 02 F6 02 40 02 5C 02 77 02 C8 02 1B 02 5B 02 BD 02 27 02 C3 03 54 03 D8 03 FF 00 00 00 E0 01 E9 02 7E 02 05 02 90 02 F6 02 40 02 5C 02 77 02 C8 02 1B 02 5B 02 BD 02 27 02 C3 03 54 03 D8 03 FF\n"
" 29 C8 41 00 FF FA 00 FF 00 00 FE F6 FE E9 00 00 FF F7 FB E1 00 00 00 00 00 FF 00 00 FF FA 00 FF 00 FE F6 FE E9 00 FF F7 FB E1 00 00 00 00 FF 00 FF FA 00 FF 00 FE F6 FE E9 00 FF F7 FB E1 00 00 00 00 FF\n"
" 29 C9 00 FF FA 00 FF 00 00 FE F6 FE E9 00 00 FF F7 FB E1 00 00 00 00 00 FF 00\n"
" 29 CA 1C FC FC FC 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n"
" 29 CC 00 00 4D 8B 55 4D 8B AA 4D 8B\n"
" 29 CD 00\n"
" 29 CE 5D 40 49 53 59 5E 63 68 6E 74 7E 8A 98 A8 BB D0 E7 FF 04 00 04 04 42 04 69 5A 40 11 F4 00 00 84 FA 00 00\n"
" 29 CF 00 00 80 46 61 00\n"
" 29 D0 F6 95 11 B1 55 CF 00 F6 D3 11 F0 01 12 CF 02 20 11\n"
" 29 D1 D3 D3 33 33 07 03 3B 33 77 37 77 37 35 77 07 77 F7 33 73 07 33 33 03 33 1B 03 32 3D 0A 30 13 13 20 00\n"
" 29 D2 00 00 07 00\n"
" 29 D3 03 00 00 00 00 00 00 0F 00 57 00 00 32 00 00 1A 70 01 19 80 01 01 F0 02 00 E0 06 FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF FF F7 FF\n"
" 29 E5 03 00 00 00\n"
" 29 D5 02 42 02 42 02 DC 02 DC\n"
" 29 D6 C0\n"
" 29 D7 21 10 52 52 00 B6 04 FD 00 B6 04 FD 00 82 80 83 84 85 83 80 84 45 85 85 85 87 04 06 02 04 04 07 10 0C 0B 0A 0A 07 06 00 08 00 00 00 00 00 00 00 00\n"
" 29 DD 30 06 23 65\n"
" 29 DE 00 00 00 0F FF 00 00 00 00 00 00 10\n"
" 29 E3 FF\n"
" 29 E6 00 00 00 00 00 00\n"
" 29 E7 50 04 00 00 00 00 00 00 00 00\n"
" 29 E8 00 01 23 00\n"
" 29 EA 01 02 47 80 47 00 00 00 05 00 12 60 02 47 80 47 00 00 00 00 13 60 00 11 00 30 10 21 02\n"
" 29 EB 00 00 00 00 01 00 11\n"
" 29 EC 00 00 00\n"
" 29 ED 01 01 02 02 02 02 00 00 00 00 00 00 0A 00 00 00 00 10 00 18 00 18 00 B0 00 00 00 00 00 DA 10 00\n"
" 29 EE 03 0F 00 00 00 00 40 1F 00 00 0F F2 3F 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 10 01 00 09 01 8C D8 EF 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 1F 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n"
" 29 EF 00 70 4A 08 D0 00 00 00 00 3C 3C 3C 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 70 4A 08 D0 00 00 00 00 3C 3C 3C 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 03 08 EC 50 10 00 10 00 0A 0A 00 00 00 00 10 0F 00 03 51 00 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 03 08 EC\n"
" 29 B0 03\n"
" 29 B0 04\n"
" 29 D6 00\n"
" 39 51 FF F0\n"
" 39 53 0C\n"
" 39 55 00\n"
" 39 35 00\n"
" 39 2A 00 00 04 37\n"
" 39 2B 00 00 08 E7\n"
" 05 29 00\n"
" FF FF\n"
" 05 11 00\n"
" FF FF\n"
" </DSIInitSequence>"
"<DSITermSequence>\n"
" 05 28\n"
" FF 32\n"
" 05 10\n"
" FF 96\n"
"</DSITermSequence>\n"
"<TLMMGPIODefaultHigh>0x47</TLMMGPIODefaultHigh>\n"
"<Group id='Backlight Configuration'>"
" <BacklightType>1</BacklightType>\n"
" <BacklightPmicControlType>2</BacklightPmicControlType>\n"
" <DisplayResetInfo>0 10 10000 10000 0</DisplayResetInfo>\n"
"</Group>\n";


/*
* Dummy panel configuration, default fallback mode.
*
*/
const static int8 dummy_xmldata[] =
"<?xml version=\"1.0\" encoding=\"utf-8\"?>"
"    <PanelName>VirtioDSI</PanelName>"
"    <PanelDescription>DSI Model (640x480 24bpp)</PanelDescription>"
"    <Group id=\"Active Timing\">"
"        <HorizontalActive units=\"Dot Clocks\">640</HorizontalActive>"
"        <HorizontalFrontPorch units=\"Dot Clocks\">13</HorizontalFrontPorch>"
"        <HorizontalBackPorch units=\"Dot Clocks\">14</HorizontalBackPorch>"
"        <HorizontalSyncPulse units=\"Dot Clocks\">15</HorizontalSyncPulse>"
"        <HorizontalSyncSkew units=\"Dot Clocks\">0</HorizontalSyncSkew>"
"        <HorizontalLeftBorder units=\"Dot Clocks\">0</HorizontalLeftBorder>"
"        <HorizontalRightBorder units=\"Dot Clocks\">0</HorizontalRightBorder>"
"        <VerticalActive units=\"Dot Clocks\">480</VerticalActive>"
"        <VerticalFrontPorch units=\"Lines\">11</VerticalFrontPorch>"
"        <VerticalBackPorch units=\"Lines\">12</VerticalBackPorch>"
"        <VerticalSyncPulse units=\"Lines\">13</VerticalSyncPulse>"
"        <VerticalSyncSkew units=\"Lines\">0</VerticalSyncSkew>"
"        <VerticalTopBorder units=\"Lines\">0</VerticalTopBorder>"
"        <VerticalBottomBorder units=\"Lines\">0</VerticalBottomBorder>"
"        <InvertDataPolarity>False</InvertDataPolarity>"
"        <InvertVsyncPolairty>False</InvertVsyncPolairty>"
"        <InvertHsyncPolarity>False</InvertHsyncPolarity>"
"        <BorderColor>0x0</BorderColor>"   
"    </Group>"
"    <Group id=\"Display Interface\">"
"        <InterfaceType units=\"QDI_DisplayConnectType\">8</InterfaceType>"
"        <InterfaceColorFormat units=\"QDI_PixelFormatType\">3</InterfaceColorFormat>"
"    </Group>"
"    <Group id=\"DSI Interface\">"
"        <DSIChannelId units=\"DSI_Channel_IDType\">1</DSIChannelId>"     
"        <DSIVirtualId units=\"DSI_Display_VCType\">0</DSIVirtualId>"     
"        <DSIColorFormat units=\"DSI_ColorFormatType\">36</DSIColorFormat>"     
"        <DSITrafficMode units=\"DSI_TrafficModeType\">0</DSITrafficMode>"
"        <DSILanes units=\"integer\">2</DSILanes>"
"        <DSIHsaHseAfterVsVe units=\"Bool\">False</DSIHsaHseAfterVsVe>"
"        <DSILowPowerModeInHFP units=\"Bool\">False</DSILowPowerModeInHFP>"
"        <DSILowPowerModeInHBP units=\"Bool\">False</DSILowPowerModeInHBP>"
"        <DSILowPowerModeInHSA units=\"Bool\">False</DSILowPowerModeInHSA>"
"        <DSILowPowerModeInBLLPEOF units=\"Bool\">False</DSILowPowerModeInBLLPEOF>"
"        <DSILowPowerModeInBLLP units=\"Bool\">False</DSILowPowerModeInBLLP>"
"        <DSIRefreshRate>0x3c0000</DSIRefreshRate>" 
"    </Group>"
"        <DisplayPrimaryFlags>0x2</DisplayPrimaryFlags>"
"    <DSIInitSequence>"
"    32 00 00\n"
"    </DSIInitSequence>";

/*===========================================================================
Function Definitions
===========================================================================*/

/* ---------------------------------------------------------------------- */
/**
** FUNCTION: PlatformClientInit()
** 
** DESCRIPTION:
**        Initialize NPA client
**
*//* -------------------------------------------------------------------- */
static MDP_Status PlatformClientInit(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status    eStatus = MDP_STATUS_OK;

  return eStatus;
}



/* ---------------------------------------------------------------------- */
/**
** FUNCTION: Panel_CDP_PowerUp()
** 
** DESCRIPTION:
**        Panel power up sequence for CDP
**
*/ /* -------------------------------------------------------------------- */
static MDP_Status Panel_CDP_PowerUp(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status        eStatus        = MDP_STATUS_OK;

  return eStatus;
  if (MDP_STATUS_OK != (eStatus =  PlatformClientInit(eDisplayId, pPowerParams)))
  {
    MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayLib: Failed to initialize handle for Primary display NPA node.\n");
  }
  else
  {
    DALGpioSignalType uGPIOCfg = 0;

    if (PM_ERR_FLAG__SUCCESS != pm_smps_volt_level(PMIC_A, PM_SMPS_5, 856000, TRUE))
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Error configuring LDO-S5A to 0.856V\n");
    }
	
    if (PM_ERR_FLAG__SUCCESS != pm_ldo_volt_level(PMIC_A, PM_LDO_18, 1232000, TRUE))
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Error configuring LDO L18A to 1.232V\n");
    }
	if (PM_ERR_FLAG__SUCCESS != pm_ldo_sw_enable(PMIC_A, PM_SMPS_5, PM_ON, TRUE))
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Error enabling PM_SMPS_5\n");
    }
	if (PM_ERR_FLAG__SUCCESS != pm_ldo_sw_enable(PMIC_A, PM_LDO_18, PM_ON, TRUE))
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Error enabling PM_LDO_18\n");
    }

    MDP_OSAL_DELAYMS(10);   /* delay 10ms to allow power grid to settle */

    uGPIOCfg = (DALGpioSignalType)DAL_GPIO_CFG(DEFAULT_DISP_TE_GPIO, 3, DAL_GPIO_INPUT, DAL_GPIO_NO_PULL, DAL_GPIO_LOW_VALUE);
    Tlmm_ConfigGpioGroup(DAL_TLMM_GPIO_ENABLE, &uGPIOCfg, 1);

    uGPIOCfg = (DALGpioSignalType)DAL_GPIO_CFG_OUT(DEFAULT_TOUCH_GPIO, 0, DAL_GPIO_OUTPUT, DAL_GPIO_NO_PULL, DAL_GPIO_16MA, DAL_GPIO_HIGH_VALUE);
    Tlmm_ConfigGpioGroup(DAL_TLMM_GPIO_ENABLE, &uGPIOCfg, 1);
  }

  return eStatus;
}


/* ---------------------------------------------------------------------- */
/**
** FUNCTION: Panel_CDP_PowerDown()
** 
** DESCRIPTION:
**        Panel power down sequence for CDP
**
*/ /* -------------------------------------------------------------------- */
static MDP_Status Panel_CDP_PowerDown(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status          eStatus      = MDP_STATUS_OK;
  DALGpioSignalType   uGPIOCfg     = 0;

  uGPIOCfg = (DALGpioSignalType)DAL_GPIO_CFG_OUT(DEFAULT_DISP_RESET_GPIO, 0, DAL_GPIO_OUTPUT, DAL_GPIO_NO_PULL, DAL_GPIO_16MA, DAL_GPIO_LOW_VALUE);
  Tlmm_ConfigGpioGroup(DAL_TLMM_GPIO_ENABLE, &uGPIOCfg, 1);

  return eStatus;
}

/* ---------------------------------------------------------------------- */
/**
** FUNCTION: Panel_CDP_Reset()
** 
** DESCRIPTION:
**        Panel reset sequence for CDP
**
*/ /* -------------------------------------------------------------------- */
MDP_Status Panel_CDP_Reset(void)
{
  MDP_Status          eStatus     = MDP_STATUS_OK;
  DALGpioSignalType   uGPIOCfg    = 0;
    
  MDP_OSAL_DELAYMS(10);

  uGPIOCfg = (DALGpioSignalType)DAL_GPIO_CFG_OUT(DEFAULT_DISP_RESET_GPIO, 0, DAL_GPIO_OUTPUT, DAL_GPIO_NO_PULL, DAL_GPIO_16MA, DAL_GPIO_HIGH_VALUE);
  Tlmm_ConfigGpioGroup(DAL_TLMM_GPIO_ENABLE, &uGPIOCfg, 1);

  MDP_OSAL_DELAYMS(10);
  uGPIOCfg = (DALGpioSignalType)DAL_GPIO_CFG_OUT(DEFAULT_DISP_RESET_GPIO, 0, DAL_GPIO_OUTPUT, DAL_GPIO_NO_PULL, DAL_GPIO_16MA, DAL_GPIO_LOW_VALUE);
  Tlmm_ConfigGpioGroup(DAL_TLMM_GPIO_ENABLE, &uGPIOCfg, 1);

  MDP_OSAL_DELAYMS(10);
    
  uGPIOCfg = (DALGpioSignalType)DAL_GPIO_CFG_OUT(DEFAULT_DISP_RESET_GPIO, 0, DAL_GPIO_OUTPUT, DAL_GPIO_NO_PULL, DAL_GPIO_16MA, DAL_GPIO_HIGH_VALUE);
  Tlmm_ConfigGpioGroup(DAL_TLMM_GPIO_ENABLE, &uGPIOCfg, 1);
  
  MDP_OSAL_DELAYMS(10);
  return eStatus;
}

/* ---------------------------------------------------------------------- */
/**
** FUNCTION: Panel_CDP_PeripheralPower()
** 
** DESCRIPTION:
**        Secondary power sequence for other PMIC modules such as IBB/LAB
**
*/ /* -------------------------------------------------------------------- */
static MDP_Status Panel_CDP_PeripheralPower(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams, bool32 bPowerUp)
{
  MDP_Status                    eStatus = MDP_STATUS_OK;
  pm_err_flag_type              pErr    = PM_ERR_FLAG__SUCCESS;
  return eStatus; 
   if (MDP_PMIC_MODULE_CONTROLTYPE_IBB_LAB_LCD == pPowerParams->ePMICSecondaryPower[eDisplayId])
   {
      if (TRUE == bPowerUp)
      {
         if (PM_ERR_FLAG__SUCCESS != pm_lcdb_set_output_volt_soft_start(PMIC_B, 5500,-5500, TRUE))
         {
           MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: Lcdb 5.5V failed\n");
         }

         // Wait for IBB/LAB to become ready
         Panel_IBBLAB_WaitForReady();

         MDP_OSAL_DELAYMS(10);		 
		 pErr = pm_gpio_config_digital_output (PMIC_B,
  	                             PM_GPIO_6,
  	                             PM_GPIO_OUT_BUFFER_CONFIG_CMOS,
  	                             PM_GPIO_VIN0,
  	                             PM_GPIO_SOURCE_GND,
  	                             PM_GPIO_OUT_BUFFER_LOW,
  	                             1);
         if (pErr != PM_ERR_FLAG__SUCCESS)
		 {
            MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: set PM_GPIO_6 failed \n");
            eStatus = MDP_STATUS_FAILED;
		 }								 
		 else if (PM_ERR_FLAG__SUCCESS != (pErr = pm_pwm_clock_config (PMIC_A,
                                                          PM_PWM_RESOURCE_PWM_1,
                                                          PM_PWM_SIZE__9BIT,
                                                          PM_PWM_CLK__19_2_MHZ,
														  1,
														  2)))
		 {
           MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: pm_pwm_clock_config failed\n");
           eStatus = MDP_STATUS_FAILED;
		 }
         else if (PM_ERR_FLAG__SUCCESS !=  (pErr = pm_pwm_enable_pwm(PMIC_A,
                                                          PM_PWM_RESOURCE_PWM_1,
                                                          (boolean)TRUE)))
         {
            MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: pm_pwm_enable_pwm failed\n");
            eStatus = MDP_STATUS_FAILED;
         }
     }
     else
     {
       // ********** Brightness Power-down Sequence **********
       // Power down
       if (PM_ERR_FLAG__SUCCESS !=   pm_lcdb_config_enable_ctrl(PMIC_B, PM_LCDB_ENABLE_CTL_MODULE_EN, FALSE))
       {
         MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: Error to disable LCDB\n");
         eStatus = MDP_STATUS_FAILED;
       }
       if (PM_ERR_FLAG__SUCCESS !=  (pErr = pm_pwm_enable_pwm(0,
                                            PM_PWM_RESOURCE_PWM_1,
                                            (boolean)FALSE)))
       {
         MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: pm_pwm_enable_pwm (disable) failed\n");
         eStatus = MDP_STATUS_FAILED;
       }
     }
   }
   else
   {
      /* do nothing for amoled panel */
   }
  
    return eStatus;
}


/* ---------------------------------------------------------------------- */
/**
** FUNCTION: Panel_CDP_BacklightLevel()
**
** DESCRIPTION:
**
*/ /* -------------------------------------------------------------------- */
static MDP_Status Panel_CDP_BacklightLevel(MDP_Display_IDType eDisplayId, BacklightConfigType *pBacklightConfig)
{
  MDP_Status             eStatus                 = MDP_STATUS_OK;
  pm_err_flag_type       pErr                    = PM_ERR_FLAG__SUCCESS;
  uint32                 uBrightnessValue        = (511 * pBacklightConfig->uLevel) / 100;

  if (PM_ERR_FLAG__SUCCESS !=  (pErr = pm_pwm_set_pwm_value(PMIC_A, 
                                                            PM_PWM_RESOURCE_PWM_1,
                                                            uBrightnessValue)))
  {
    MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: pm_pwm_set_pwm_value failed\n");
    eStatus = MDP_STATUS_FAILED;
  }
  
  return eStatus;
}

/* ---------------------------------------------------------------------- */
/**
** FUNCTION: Panel_IBBLAB_WaitForReady()
** 
** DESCRIPTION:
**  Polling loop to wait for IBB/LAB modules to be ready.
**  VDISN, VDISP will reach the proper voltage upon ready.
**/
static void Panel_IBBLAB_WaitForReady()
{

  boolean bLcdbStatus;
  
  uint32                uCount;

  for (uCount = 0; uCount < PMIC_IBBLAB_READYTIME; uCount++)
  {
    if (PM_ERR_FLAG__SUCCESS == pm_lcdb_vreg_ok(PMIC_B, &bLcdbStatus)) 
    {
      if (bLcdbStatus)
      {
        break;
      }
      else if (PMIC_IBBLAB_READYTIME == (uCount + 1))
      {
        MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: LAB/IBB GetStatus(LabVregOk) failed after %dms\n", PMIC_IBBLAB_READYTIME);
      }

      // Wait 1ms between checks
      MDP_OSAL_DELAYMS(1);
    }
    else
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: IBB/LAB GetStatus() Failed\n");
      break;
    }
  }
}

MDP_Status MDPPlatformConfigure(MDP_Display_IDType eDisplayId, MDPPlatformConfigType eConfig, MDPPlatformParams *pPlatformParams)
{
  MDP_Status  eStatus  = MDP_STATUS_OK;

  /* Static information, initial once during the first call */
  static MDPPlatformInfo        sPlatformInfo;
  static Panel_PowerCtrlParams  sPanelPowerCtrl;
  static bool32                 bInitFlag             = FALSE;
  static uint32                 uHardwareVersionMinor = 0;

  if (FALSE == bInitFlag)
  {
    MDP_OSAL_MEMZERO(&sPlatformInfo,    sizeof(MDPPlatformInfo));
    MDP_OSAL_MEMZERO(&sPanelPowerCtrl,  sizeof(Panel_PowerCtrlParams));
    bInitFlag = TRUE;
  }


  // Read the platform ID once
  if (FALSE == sPlatformInfo.bPlatformDetected)
  {
    if (MDP_STATUS_OK == ReadPlatformIDAndChipID(&sPlatformInfo.sEFIPlatformType, &sPlatformInfo.sEFIChipSetId, &sPlatformInfo.sEFIChipSetFamily))
    {
      UINT32 uPanelOverride = 0;

      sPlatformInfo.bPlatformDetected = TRUE;

      // Read the display panel ID override
      if ((MDP_STATUS_OK  == MDP_Display_GetVariable_Integer (PANEL_OVERRIDE_STRINGNAME, &uPanelOverride)) &&
          (uPanelOverride  > 0))
      {
        sPlatformInfo.uPanelIdOverride = (uint32) uPanelOverride;
      }

      // Parse sub-revision specific info to determine the platform type
      uHardwareVersionMinor = sPlatformInfo.sEFIPlatformType.version & 0xFF;
    }

  }

  switch (eConfig)
  {
  case MDPPLATFORM_CONFIG_SW_RENDERER:

    if ((EFI_PLATFORMINFO_TYPE_UNKNOWN == sPlatformInfo.sEFIPlatformType.platform) ||
        (EFI_PLATFORMINFO_TYPE_VIRTIO  == sPlatformInfo.sEFIPlatformType.platform) ||
        (EFI_PLATFORMINFO_TYPE_RUMI    == sPlatformInfo.sEFIPlatformType.platform) ||
        (TRUE == PcdGetBool(PcdDisplayForceSwRenderer)))
    {
      // Treat unknown platforms as a SW model only
      pPlatformParams->sPlatformInfo.bSWRender = TRUE;
      MDP_Log_Message(MDP_LOGLEVEL_WARN, "DisplayDxeBoot: SW renderer only\n");
    }
    else
    {
      pPlatformParams->sPlatformInfo.bSWRender = FALSE;
    }
    break;
  case MDPPLATFORM_CONFIG_GETPANELCONFIG:
    {
      pPlatformParams->sPlatformPanel.uDefaultVendor   = 0;
      pPlatformParams->sPlatformPanel.uDefaultRevision = 0;
      pPlatformParams->sPlatformPanel.uPanelId         = 0;

      // Retrieve panel configuration (could be dependent on the interface)
      switch (eDisplayId)
      {
      case MDP_DISPLAY_PRIMARY:
        switch (sPlatformInfo.sEFIPlatformType.platform)
        {
        case EFI_PLATFORMINFO_TYPE_CDP:
        case EFI_PLATFORMINFO_TYPE_MTP:
        case EFI_PLATFORMINFO_TYPE_QRD:
		case EFI_PLATFORMINFO_TYPE_IDP:
          pPlatformParams->sPlatformPanel.pPanelXMLConfig = (int8 *)Truly_td4330_v2_fhd_vid_xmldata;
          pPlatformParams->sPlatformPanel.uConfigSize 	  = sizeof(Truly_td4330_v2_fhd_vid_xmldata);
          pPlatformParams->sPlatformPanel.eSelectedPanel  = MDPPLATFORM_PANEL_TD4330_V2_TRULY_FHD_VIDEO;
          pPlatformParams->sPlatformPanel.uPanelId		  = 0x00008000;
          sPlatformInfo.uPrimaryPanelId					  = 0x00008000;
   
          break;
        default:
          pPlatformParams->sPlatformPanel.pPanelXMLConfig = (int8*)dummy_xmldata;
          pPlatformParams->sPlatformPanel.uConfigSize     = sizeof(dummy_xmldata);
          break;
        }
        break;

      case MDP_DISPLAY_EXTERNAL:
          pPlatformParams->sPlatformPanel.pPanelXMLConfig = (int8*)dummy_xmldata;
          pPlatformParams->sPlatformPanel.uConfigSize     = sizeof(dummy_xmldata);
          break;
      default:
        break;
      }
    }
    break;
  case MDPPLATFORM_CONFIG_POWERUP:
    {
      switch (eDisplayId)
      {
      case MDP_DISPLAY_PRIMARY:

        // Config based on the platform
        switch (sPlatformInfo.sEFIPlatformType.platform)
        {
        case EFI_PLATFORMINFO_TYPE_CDP:
        case EFI_PLATFORMINFO_TYPE_MTP:
        case EFI_PLATFORMINFO_TYPE_QRD:
		case EFI_PLATFORMINFO_TYPE_IDP:
          sPanelPowerCtrl.ePMICSecondaryPower[eDisplayId] = MDP_PMIC_MODULE_CONTROLTYPE_IBB_LAB_LCD;   // LCD Power Configuration (IBB/LAB)

          // Primary Power Sequence
          if (MDP_STATUS_OK != (eStatus = Panel_CDP_PowerUp(eDisplayId, &sPanelPowerCtrl)))
          {
            MDP_Log_Message(MDP_LOGLEVEL_WARN, "DisplayDxeBoot: Primary Power Up Sequence Failed (%d)\n", eStatus);
          }
          else if (MDP_STATUS_OK != (eStatus = Panel_CDP_PeripheralPower(eDisplayId, &sPanelPowerCtrl, TRUE)))  // Secondary Power Sequence
          {
            MDP_Log_Message(MDP_LOGLEVEL_WARN, "DisplayDxeBoot: Secondary Power Up Sequence Failed (%d)\n", eStatus);
          }
          break;

        default:
          break;
        }

        break;

      case MDP_DISPLAY_EXTERNAL:
        break;

      default:
        break;

      }

    }
    break;

  case MDPPLATFORM_CONFIG_POWERDOWN:
    {
       MDP_Log_Message(MDP_LOGLEVEL_WARN, "DisplayDxeBoot: Power Down not supported in this mode\n");
    }
    break;
  case MDPPLATFORM_CONFIG_SETBACKLIGHT:
    {
      // Handle backlight level
      switch (eDisplayId)
      {
      case MDP_DISPLAY_PRIMARY:
        switch (sPlatformInfo.sEFIPlatformType.platform)
        {
        case EFI_PLATFORMINFO_TYPE_CDP:
        case EFI_PLATFORMINFO_TYPE_MTP:
        case EFI_PLATFORMINFO_TYPE_QRD:
		case EFI_PLATFORMINFO_TYPE_IDP:
          eStatus = Panel_CDP_BacklightLevel(eDisplayId, &pPlatformParams->sBacklightConfig);
        default:
          break;
        }
        break;
      case MDP_DISPLAY_EXTERNAL:
        eStatus = MDP_STATUS_NOT_SUPPORTED;
        break;
      default:
        break;
      }
    }
    break;
  case MDPPLATFORM_CONFIG_GETPANELID:
    {
    }
    break;
  case MDPPLATFORM_CONFIG_GETPLATFORMINFO:
    {
      //
      // Return platform information
      //
      MDP_OSAL_MEMCPY(&pPlatformParams->sPlatformInfo, &sPlatformInfo, sizeof(MDPPlatformInfo));
    }
    break;
  case MDPPLATFORM_CONFIG_RESETPANEL:
    {
      // Handle power down
      switch (eDisplayId)
      {
      case MDP_DISPLAY_PRIMARY:

        // Config based on the platform
        switch (sPlatformInfo.sEFIPlatformType.platform)
        {
        case EFI_PLATFORMINFO_TYPE_CDP:
        case EFI_PLATFORMINFO_TYPE_MTP:
        case EFI_PLATFORMINFO_TYPE_QRD:
		case EFI_PLATFORMINFO_TYPE_IDP:
          eStatus = Panel_CDP_Reset();
        default:
          break;
        }

        break;
      case MDP_DISPLAY_EXTERNAL:
        eStatus = MDP_STATUS_NOT_SUPPORTED;
        break;
      default:
        break;
      }
    }
    break;

  case MDPPLATFORM_CONFIG_SETGPIOSTATE:
    {
      eStatus = SetDefaultGPIOState(&pPlatformParams->sGPIOState);
    }
    break;
      
  default:
    eStatus = MDP_STATUS_BAD_PARAM;
    break;
  }
  
  return eStatus;
}



/*===========================================================================
Private Function Definitions
===========================================================================*/

/* ---------------------------------------------------------------------- */
/**
** FUNCTION: ReadPlatformIDAndChipID()
** 
** DESCRIPTION:
**
*/ /* -------------------------------------------------------------------- */
static MDP_Status ReadPlatformIDAndChipID(EFI_PLATFORMINFO_PLATFORM_INFO_TYPE *pPlatformInfo, EFIChipInfoIdType *pChipSetId, EFIChipInfoFamilyType *pChipSetFamily)
{
  DalPlatformInfoPlatformInfoType      dalPlatformInfo;
  DALResult                            eDalStatus = DAL_SUCCESS;
  MDP_Status                           eStatus    = MDP_STATUS_OK;

  eDalStatus = boot_DalPlatformInfo_PlatformInfo(&dalPlatformInfo);
  if (eDalStatus != DAL_SUCCESS)
  {
     MDP_Log_Message(MDP_LOGLEVEL_ERROR, "Ramdump:Display:ReadPlatformIDAndChipId: Failed\n");

     eStatus    = MDP_STATUS_FAILED;
  }
  else
  {
    pPlatformInfo->platform = (EFI_PLATFORMINFO_PLATFORM_TYPE)dalPlatformInfo.platform;
    pPlatformInfo->version  = dalPlatformInfo.version;
    pPlatformInfo->subtype  = dalPlatformInfo.subtype;
    pPlatformInfo->fusion   = dalPlatformInfo.fusion;

    eDalStatus = boot_DalPlatformInfo_ChipId(pChipSetId);
    eDalStatus = boot_DalPlatformInfo_ChipFamily(pChipSetFamily);
  }


  return eStatus;
}

/****************************************************************************
*
** FUNCTION: SetDefaultGPIOState()
*/
/*!
* \brief
*   The \b SetDefaultGPIOState function toggles a list of GPIO's based on the requested configuration
**
* \retval MDP_Status
*
****************************************************************************/
MDP_Status SetDefaultGPIOState(GpioStateType *pGPIOList)
{
  MDP_Status          eStatus = MDP_STATUS_OK;

  if ((NULL == pGPIOList) ||
      (NULL == pGPIOList->pGPIOList))
  {
    eStatus = MDP_STATUS_BAD_PARAM;
  }
  else
  {
    // Handle each type of GPIO differently
    switch (pGPIOList->eGPIOType)
    {
    case MDPPLATFORM_GPIOTYPE_TLMM:
    {
      uint32              uCount;

      // Loop the list to configure all GPIOs.
      for (uCount = 0;uCount < pGPIOList->uListSize;uCount++)
      {
        // Only try to program GPIOs that are within range, TLMM Macro (EFI_GPIO_CFG) supports up to 0x3FF
        if (pGPIOList->pGPIOList[uCount] < 0x3FF)
        {

          DALGpioSignalType   uGPIOCfg = 0;
          uint32              uValue  = (pGPIOList->uState > 0) ? DAL_GPIO_HIGH_VALUE : DAL_GPIO_LOW_VALUE;

          uGPIOCfg = (DALGpioSignalType)DAL_GPIO_CFG_OUT(pGPIOList->pGPIOList[uCount], 0, DAL_GPIO_OUTPUT, DAL_GPIO_NO_PULL, DAL_GPIO_2MA, uValue);
          Tlmm_ConfigGpioGroup(DAL_TLMM_GPIO_ENABLE, &uGPIOCfg, 1);
        }
      }
    }
    break;
    default:
      // Others (PMIC, PMI) not supported
      break;
    }
  }

  return eStatus;
}

#ifdef __cplusplus
}
#endif

/*=============================================================================
 
  File: MDPPlatformLib.c
 
  MDP platform specific functions
  
  Copyright (c) 2016-2019 Qualcomm Technologies, Inc.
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

#define PMIC_IBBLAB_READYTIME             25      // Maximum of milliseconds to wait for IBB/LAB to stabilize (Can be up to 8.8ms +/-16%)

/* SM6125 Main Panel CDP specific defines
*/
#define DEFAULT_DISP_RESET_GPIO           82   //GPIO number for LCD0_RESET
#define DEFAULT_DISP_TE_GPIO              81   //GPIO number for TE
#define DEFAULT_TOUCH_GPIO                105  //Integrated controller for Touch & display needs this gpio to be pulled up in Agatti for reset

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
 *                Truly HD+ NT3625                                 *
 *                                                                 *
 *                   720x1520                                      *
 *                   Single-DSI                                    *
 *                   Video mode                                    *
 *******************************************************************/
const static int8 truly_nt36525_video_hdplus_panel[] =
"<?xml version=\"1.0\" encoding=\"utf-8\"?>"
"<PanelName>NT36525Video</PanelName>"
"<PanelDescription>NT36525 video mode hd+ dsi truly panel</PanelDescription>"
"<Group id=\"Active Timing\">"
" <HorizontalActive>720</HorizontalActive>"
" <HorizontalFrontPorch>80</HorizontalFrontPorch>"
" <HorizontalBackPorch>80</HorizontalBackPorch>"
" <HorizontalSyncPulse>20</HorizontalSyncPulse>"
" <HorizontalSyncSkew>0</HorizontalSyncSkew>"
" <HorizontalLeftBorder>0</HorizontalLeftBorder>"
" <HorizontalRightBorder>0</HorizontalRightBorder>"
" <VerticalActive>1520</VerticalActive>"
" <VerticalFrontPorch>8</VerticalFrontPorch>"
" <VerticalBackPorch>4</VerticalBackPorch>"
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
" <DSIControllerMapping>"
"  00\n"
" </DSIControllerMapping>"
"</Group>"
"<DSIInitSequence>"
" 15 FF 20 \n"
" 15 FB 01 \n"
" 15 05 A9 \n"
" 15 07 73 \n"
" 15 08 C1 \n"
" 15 0E 87 \n"
" 15 0F 55 \n"
" 15 1F 00 \n"
" 15 69 A9 \n"
" 15 6D 33 \n"
" 15 89 64 \n"
" 15 8A 64 \n"
" 15 8B 64 \n"
" 15 8C 64 \n"
" 15 95 EB \n"
" 15 96 EB \n"
" 15 FF 23 \n"
" 15 FB 01 \n"
" 15 12 AB \n"
" 15 15 F5 \n"
" 15 16 0B \n"
" 15 FF 24 \n"
" 15 FB 01 \n"
" 15 02 05 \n"
" 15 03 05 \n"
" 15 04 9F \n"
" 15 05 9F \n"
" 15 06 9E \n"
" 15 07 9E \n"
" 15 08 0C \n"
" 15 09 03 \n"
" 15 0A 0D \n"
" 15 0B 0E \n"
" 15 0C 0F \n"
" 15 0D 10 \n"
" 15 0E 11 \n"
" 15 0F 12 \n"
" 15 10 13 \n"
" 15 11 04 \n"
" 15 12 04 \n"
" 15 18 05 \n"
" 15 19 05 \n"
" 15 1A 9F \n"
" 15 1B 9F \n"
" 15 1C 9E \n"
" 15 1D 9E \n"
" 15 1E 0C \n"
" 15 1F 03 \n"
" 15 20 0D \n"
" 15 21 0E \n"
" 15 22 0F \n"
" 15 23 10 \n"
" 15 24 11 \n"
" 15 25 12 \n"
" 15 26 13 \n"
" 15 27 04 \n"
" 15 28 04 \n"
" 15 2F 0C \n"
" 15 30 40 \n"
" 15 33 40 \n"
" 15 34 0C \n"
" 15 37 77 \n"
" 15 3A 9A \n"
" 15 3B 95 \n"
" 15 3D 92 \n"
" 15 4D 15 \n"
" 15 4E 26 \n"
" 15 4F 37 \n"
" 15 50 48 \n"
" 15 51 84 \n"
" 15 52 73 \n"
" 15 53 62 \n"
" 15 54 51 \n"
" 15 55 86 \n"
" 15 56 78 \n"
" 15 5A 9A \n"
" 15 5B 95 \n"
" 15 5C 8F \n"
" 15 5D 0A \n"
" 15 5E 10 \n"
" 15 60 80 \n"
" 15 61 7C \n"
" 15 64 11 \n"
" 15 85 11 \n"
" 15 92 AD \n"
" 15 93 08 \n"
" 15 94 06 \n"
" 15 AB 00 \n"
" 15 AD 00 \n"
" 15 B0 05 \n"
" 15 B1 A9 \n"
" 15 FF 25 \n"
" 15 FB 01 \n"
" 15 0A 82 \n"
" 15 0B 9C \n"
" 15 0C 01 \n"
" 15 17 82 \n"
" 15 18 06 \n"
" 15 19 0F \n"
" 15 1F 9A \n"
" 15 20 95 \n"
" 15 23 05 \n"
" 15 24 A9 \n"
" 15 26 9A \n"
" 15 27 95 \n"
" 15 2A 05 \n"
" 15 2B A9 \n"
" 15 2F 80 \n"
" 15 40 10 \n"
" 15 41 80 \n"
" 15 42 A6 \n"
" 15 43 95 \n"
" 15 46 05 \n"
" 15 47 A9 \n"
" 15 4C 95 \n"
" 15 4E 95 \n"
" 15 4F A6 \n"
" 15 50 95 \n"
" 15 53 05 \n"
" 15 54 A9 \n"
" 15 55 05 \n"
" 15 56 A9 \n"
" 15 5A 80 \n"
" 15 5B 80 \n"
" 15 5D 9A \n"
" 15 5E 95 \n"
" 15 5F 9A \n"
" 15 60 95 \n"
" 15 61 9A \n"
" 15 62 95 \n"
" 15 65 05 \n"
" 15 66 A9 \n"
" 15 FF 26 \n"
" 15 FB 01 \n"
" 15 04 42 \n"
" 15 06 FF \n"
" 15 0C 0B \n"
" 15 0D 01 \n"
" 15 0E 02 \n"
" 15 0F 06 \n"
" 15 10 07 \n"
" 15 13 24 \n"
" 15 14 88 \n"
" 15 16 81 \n"
" 15 19 15 \n"
" 15 1A 0D \n"
" 15 1B 12 \n"
" 15 1C 82 \n"
" 15 1E AD \n"
" 15 1F AD \n"
" 15 24 00 \n"
" 15 2F 04 \n"
" 15 30 AD \n"
" 15 31 11 \n"
" 15 32 11 \n"
" 15 34 04 \n"
" 15 35 AD\n"
" 15 36 81\n"
" 15 37 67\n"
" 15 38 11\n"
" 15 3F 10\n"
" 15 40 AD\n"
" 15 58 D6\n"
" 15 59 D6\n"
" 15 5A D6\n"
" 15 5B AD\n"
" 15 5C 00\n"
" 15 5D 26\n"
" 15 5E 10\n"
" 15 63 9A\n"
" 15 64 95\n"
" 15 65 9A\n"
" 15 66 95\n"
" 15 67 9A\n"
" 15 68 95\n"
" 15 6B 00\n"
" 15 6D 00\n"
" 15 70 05\n"
" 15 71 D2\n"
" 15 73 9A\n"
" 15 74 95\n"
" 15 77 05\n"
" 15 78 D2\n"
" 15 7A 9A\n"
" 15 7B 95\n"
" 15 7E 05\n"
" 15 7F D2\n"
" 15 82 9A\n"
" 15 83 95\n"
" 15 84 9A\n"
" 15 85 95\n"
" 15 86 9A\n"
" 15 87 95\n"
" 15 8A 05\n"
" 15 8B A9\n"
" 15 8F 00\n"
" 15 90 00\n"
" 15 92 05\n"
" 15 93 F0\n"
" 15 99 0D\n"
" 15 9A 36\n"
" 15 9B 0C\n"
" 15 9C 9E\n"
" 15 FF 27\n"
" 15 FB 01\n"
" 15 13 00\n"
" 15 14 55\n"
" 15 FF 27\n"
" 15 FB 01\n"
" 15 9E 00\n"
" 15 FF 20\n"
" 15 FB 01\n"
" 29 B0 00 00 00 2E 00 65 00 8C 00 AA 00 C4 00 DA 00 ED\n"
" 29 B1 00 FE 01 36 01 5C 01 99 01 C3 02 03 02 33 02 34\n"
" 29 B2 02 64 02 98 02 C0 02 F1 03 10 03 47 03 53 03 64\n"
" 29 B3 03 76 03 8C 03 A6 03 C3 03 D9 03 FF\n"
" 29 B4 00 00 00 2E 00 65 00 8C 00 AA 00 C4 00 DA 00 ED\n"
" 29 B5 00 FE 01 36 01 5C 01 99 01 C3 02 03 02 33 02 34\n"
" 29 B6 02 64 02 98 02 C0 02 F1 03 10 03 47 03 53 03 64\n"
" 29 B7 03 76 03 8C 03 A6 03 C3 03 D9 03 FF\n"
" 29 B8 00 00 00 2E 00 65 00 8C 00 AA 00 C4 00 DA 00 ED\n"
" 29 B9 00 FE 01 36 01 5C 01 99 01 C3 02 03 02 33 02 34\n"
" 29 BA 02 64 02 98 02 C0 02 F1 03 10 03 47 03 53 03 64\n"
" 29 BB 03 76 03 8C 03 A6 03 C3 03 D9 03 FF\n"
" 15 FF 21\n"
" 15 FB 01\n"
" 29 B0 00 00 00 2E 00 65 00 8C 00 AA 00 C4 00 DA 00 ED\n"
" 29 B1 00 FE 01 36 01 5C 01 99 01 C3 02 03 02 33 02 34\n"
" 29 B2 02 64 02 98 02 C0 02 F1 03 10 03 47 03 53 03 64\n"
" 29 B3 03 76 03 8C 03 A6 03 C3 03 D9 03 FF\n"
" 29 B4 00 00 00 2E 00 65 00 8C 00 AA 00 C4 00 DA 00 ED\n"
" 29 B5 00 FE 01 36 01 5C 01 99 01 C3 02 03 02 33 02 34\n"
" 29 B6 02 64 02 98 02 C0 02 F1 03 10 03 47 03 53 03 64\n"
" 29 B7 03 76 03 8C 03 A6 03 C3 03 D9 03 FF\n"
" 29 B8 00 00 00 2E 00 65 00 8C 00 AA 00 C4 00 DA 00 ED\n"
" 29 B9 00 FE 01 36 01 5C 01 99 01 C3 02 03 02 33 02 34\n"
" 29 BA 02 64 02 98 02 C0 02 F1 03 10 03 47 03 53 03 64\n"
" 29 BB 03 76 03 8C 03 A6 03 C3 03 D9 03 FF\n"
" 15 FF 10\n"
" 15 FB 01\n"
" 15 BA 03\n"
" 05 11 00\n"
" FF FF\n"
" 05 29 00\n"
" FF FF\n"
"</DSIInitSequence>"
"<DSITermSequence>\n"
" 05 28\n"
" FF 32\n"
" 05 10\n"
" FF 96\n"
"</DSITermSequence>\n"
"<TLMMGPIODefaultHigh>0x47</TLMMGPIODefaultHigh>\n"
"<Group id='Backlight Configuration'>\n"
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

  if (MDP_STATUS_OK != (eStatus =  PlatformClientInit(eDisplayId, pPowerParams)))
  {
    MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayLib: Failed to initialize handle for Primary display NPA node.\n");
  }
  else
  {
    DALGpioSignalType uGPIOCfg = 0;

    if (PM_ERR_FLAG__SUCCESS != pm_smps_volt_level(PMIC_A, PM_LDO_1, 856000, TRUE))
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Error configuring LDO-1A to 0.856V\n");
    }
	
    if (PM_ERR_FLAG__SUCCESS != pm_ldo_volt_level(PMIC_A, PM_LDO_5, 1232000, TRUE))
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Error configuring LDO L5A to 1.232V\n");
    }
	if (PM_ERR_FLAG__SUCCESS != pm_ldo_sw_enable(PMIC_A, PM_LDO_5, PM_ON, TRUE))
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Error enabling PM_LDO_5\n");
    }
	if (PM_ERR_FLAG__SUCCESS != pm_ldo_sw_enable(PMIC_A, PM_LDO_1, PM_ON, TRUE))
    {
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Error enabling PM_LDO_1\n");
    }

    MDP_OSAL_DELAYMS(10);   /* delay 10ms to allow power grid to settle */

    uGPIOCfg = (DALGpioSignalType)DAL_GPIO_CFG(DEFAULT_DISP_TE_GPIO, 1, DAL_GPIO_INPUT, DAL_GPIO_NO_PULL, DAL_GPIO_LOW_VALUE);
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
  
   if (MDP_PMIC_MODULE_CONTROLTYPE_IBB_LAB_LCD == pPowerParams->ePMICSecondaryPower[eDisplayId])
   {
      if (TRUE == bPowerUp)
      {
         if (PM_ERR_FLAG__SUCCESS != pm_lcdb_set_output_volt(PMIC_A, 5500,-5500, TRUE))
         {
           MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: Lcdb 5.5V failed\n");
         }

         if (PM_ERR_FLAG__SUCCESS != pm_lcdb_config_enable_ctrl(PMIC_A, PM_LCDB_ENABLE_CTL_MODULE_EN, TRUE))
         {
           MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: Lcdb Enable failed\n");
         }

         // Wait for IBB/LAB to become ready
         Panel_IBBLAB_WaitForReady();

         MDP_OSAL_DELAYMS(10);		 
		
		if (PM_ERR_FLAG__SUCCESS != (pErr = pm_pwm_clock_config (PMIC_A,
                                                                       PM_PWM_RESOURCE_PWM_3,
                                                                       PM_PWM_SIZE__9BIT,
                                                                       PM_PWM_CLK__19_2_MHZ,
														               1,
														               2)))
		 {
           MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: pm_pwm_clock_config failed\n");
           eStatus = MDP_STATUS_FAILED;
		 }
         else if (PM_ERR_FLAG__SUCCESS !=  (pErr = pm_pwm_enable_pwm(PMIC_A,
                                                                     PM_PWM_RESOURCE_PWM_3,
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
       if (PM_ERR_FLAG__SUCCESS !=   pm_lcdb_config_enable_ctrl(PMIC_A, PM_LCDB_ENABLE_CTL_MODULE_EN, FALSE))
       {
         MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxeBoot: Error to disable LCDB\n");
         eStatus = MDP_STATUS_FAILED;
       }
       if (PM_ERR_FLAG__SUCCESS !=  (pErr = pm_pwm_enable_pwm(0,
                                                              PM_PWM_RESOURCE_PWM_3,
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
                                                            PM_PWM_RESOURCE_PWM_3,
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
    if (PM_ERR_FLAG__SUCCESS == pm_lcdb_vreg_ok(PMIC_A, &bLcdbStatus)) 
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
          pPlatformParams->sPlatformPanel.pPanelXMLConfig = (int8 *)truly_nt36525_video_hdplus_panel;
          pPlatformParams->sPlatformPanel.uConfigSize 	  = sizeof(truly_nt36525_video_hdplus_panel);
          pPlatformParams->sPlatformPanel.eSelectedPanel  = MDPPLATFORM_PANEL_NT36525_TRULY_HDPLUS_VIDEO;
          pPlatformParams->sPlatformPanel.uPanelId		  = 0x00008012;
          sPlatformInfo.uPrimaryPanelId					  = 0x00008012;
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

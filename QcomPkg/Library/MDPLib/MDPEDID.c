/*=============================================================================
 
  File: MDPEDID.c
 
  Source file for MDP panel detection and configuration
  
 
  Copyright (c) 2011-2019 Qualcomm Technologies, Inc.
  All Rights Reserved.
  Qualcomm Technologies Proprietary and Confidential.
=============================================================================*/
/*=========================================================================
      Include Files
==========================================================================*/

#include <Library/PcdLib.h>
#include <Library/QcomTargetLib.h>
#include "MDPTypes.h"
#include "MDPLib_i.h"
#include "MDPPlatformLib.h"
#include "MDPSystem.h"
#include "xmlparser.h"
#include "xmltags.h"
#include "string.h"
#include "MDPLib.h"
#include "odm_features.h"
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/UefiLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/QcomLib.h>
#include <Library/xml_attribute.h>
#include <Library/PrintLib.h>
#include <Library/BaseLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiApplicationEntryPoint.h>
project_feature_entry *g_project_feature_entry_t ;
uint32_t current_lcm_number;
uint32_t default_panel_index;
uint32_t dynamic_detect_flag;
uint32_t odm_data_is_valid = 0;
#endif
/*=========================================================================
      Local Defines
==========================================================================*/
/*=========================================================================
      Local Tables
==========================================================================*/

/* Panel configuration for each interface on the platform 
 */
static MDP_Panel_AttrType gPanelConfig;
static uint8       gDSIContorllerMapping[16];
uint8             *gpDSIInitSequenceBuffer  = NULL;
uint8             *gpDSITermSequenceBuffer  = NULL;
uint8             *gpDSIDscPpsBuffer        = NULL;
uint8             *gpI2CInitSequenceBuffer  = NULL;
uint8             *gpI2CTermSequenceBuffer  = NULL;

/* XML Tag parser
 */
XML_TagDefType sXmlTagsList[] = {
    // Display Panel interface configuration
    XML_CREATE_TAG_ENTRY("InterfaceType", XML_TAG_DATATYPE_INTEGER, gPanelConfig.ePhysConnect),
    XML_CREATE_TAG_ENTRY("PanelOrientation", XML_TAG_DATATYPE_INTEGER, gPanelConfig.ePhysPanelOrientation),
    XML_CREATE_TAG_ENTRY("InterfaceColorFormat", XML_TAG_DATATYPE_INTEGER, gPanelConfig.eColorFormat),
    XML_CREATE_TAG_ENTRY("HorizontalFrontPorch", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uHsyncFrontPorchDclk),
    XML_CREATE_TAG_ENTRY("HorizontalBackPorch", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uHsyncBackPorchDclk),
    XML_CREATE_TAG_ENTRY("HorizontalSyncPulse", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uHsyncPulseWidthDclk),
    XML_CREATE_TAG_ENTRY("HorizontalSyncSkew", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uHsyncSkewDclk),
    XML_CREATE_TAG_ENTRY("HorizontalActive", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uDisplayWidth),
    XML_CREATE_TAG_ENTRY("VerticalActive", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uDisplayHeight),
    XML_CREATE_TAG_ENTRY("VerticalFrontPorch", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uVsyncFrontPorchLns),
    XML_CREATE_TAG_ENTRY("VerticalBackPorch", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uVsyncBackPorchLns),
    XML_CREATE_TAG_ENTRY("VerticalSyncPulse", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uVsyncPulseWidthLns),
    XML_CREATE_TAG_ENTRY("HorizontalLeftBorder",  XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uHLeftBorderDClk),    
    XML_CREATE_TAG_ENTRY("HorizontalRightBorder", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uHRightBorderDClk),
    XML_CREATE_TAG_ENTRY("VerticalTopBorder",     XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uVTopBorderLines),
    XML_CREATE_TAG_ENTRY("VerticalBottomBorder",  XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uVBottomBorderLines),   
    XML_CREATE_TAG_ENTRY("BorderColor",           XML_TAG_DATATYPE_INTEGER, gPanelConfig.sActiveTiming.uBorderColorRgb888),   
    XML_CREATE_TAG_ENTRY("UnderflowColor",         XML_TAG_DATATYPE_INTEGER, gPanelConfig.uUnderflowColor),
    XML_CREATE_TAG_ENTRY("InvertDataPolarity", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.sActiveTiming.uDataEnInvertSignal),
    XML_CREATE_TAG_ENTRY("InvertVsyncPolairty", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.sActiveTiming.uVsyncInvertSignal),    
    XML_CREATE_TAG_ENTRY("InvertHsyncPolarity", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.sActiveTiming.uHsyncInvertSignal),
    XML_CREATE_TAG_ENTRY("PanelId", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uPanelId),
    // DSI Common Parameters    
    XML_CREATE_TAG_ENTRY("DSIRefreshRate", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uRefreshRate),
    XML_CREATE_TAG_ENTRY("DSIDynamicRefreshRates", XML_TAG_DATATYPE_HEX_LIST , gPanelConfig.uAttrs.sDsi.uDynamicRefreshRates),
    XML_CREATE_TAG_ENTRY("DSIBitClockFrequency", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uBitClockFrequency),    
    XML_CREATE_TAG_ENTRY("DSILanes", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDataLaneNum),
    XML_CREATE_TAG_ENTRY("DSICPhyMode", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bCPhyMode),
    XML_CREATE_TAG_ENTRY("DSIChannelId", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.eChannelId),
    XML_CREATE_TAG_ENTRY("DSIVirtualId", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.eDisplayVC),
    XML_CREATE_TAG_ENTRY("DSIColorFormat", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.eColorFormat),
    XML_CREATE_TAG_ENTRY("DSIPacketTransferHS", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bPacketTransferHS),
    XML_CREATE_TAG_ENTRY("DSIClockHSForceRequest", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uClockHSForceRequest),
    XML_CREATE_TAG_ENTRY("DSIHostLaneMapping", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uLaneRemap),
    XML_CREATE_TAG_ENTRY("DSILP11AtInit", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bLP11AtInit),    
    XML_CREATE_TAG_ENTRY("DSIPhyDCDCMode",        XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bPhyDCDCMode),
    XML_CREATE_TAG_ENTRY("DSIDisableEoTAfterHSXfer", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bDisableEotpAfterHSXfer),
    XML_CREATE_TAG_ENTRY("DSIControllerMapping", XML_TAG_DATATYPE_BINARY, gDSIContorllerMapping),
    XML_CREATE_TAG_ENTRY("DSIInterfaceMaster", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDsiInterfaceMaster),
    XML_CREATE_TAG_ENTRY("DSIFlags", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uFlags),
    //DSC compression
    XML_CREATE_TAG_ENTRY("DSIDSCEnable", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bDSCEnable),
    XML_CREATE_TAG_ENTRY("DSIDSCMajor", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDSCMajor),
    XML_CREATE_TAG_ENTRY("DSIDSCMinor", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDSCMinor),
    XML_CREATE_TAG_ENTRY("DSIDSCScr", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDSCScr),
    XML_CREATE_TAG_ENTRY("DSIDSCProfileID", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDSCProfileID),
    XML_CREATE_TAG_ENTRY("DSIDSCSliceHeight", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDSCSliceHeight),
    XML_CREATE_TAG_ENTRY("DSIDSCSliceWidth", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDSCSliceWidth),
    // DSI Timing parameters
    XML_CREATE_TAG_ENTRY("DSIAutoRefreshFrameNumDiv", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uAutoRefreshFrameNumDiv),
    XML_CREATE_TAG_ENTRY("DSIEnableAutoRefresh", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bEnableAutoRefresh),
    XML_CREATE_TAG_ENTRY("DSIInitMasterTime", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uInitMasterTime),
    XML_CREATE_TAG_ENTRY("DisplayResetGpio", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uResetGpio),
    XML_CREATE_TAG_ENTRY("DisplayResetInfo", XML_TAG_DATATYPE_HEX_LIST, gPanelConfig.uAttrs.sDsi.aResetInfo),
    XML_CREATE_TAG_ENTRY("DSIEscapeClockDivisor", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uEscapeClockDivisor),    
    XML_CREATE_TAG_ENTRY("DSIEscapeClockFrequency", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uEscapeClockDivisor),    
   // DSI PHY Timing parameters
    XML_CREATE_TAG_ENTRY("DSITimingHSZeroOverride",     XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingHSZeroOverride),
    XML_CREATE_TAG_ENTRY("DSITimingHSZeroValue",        XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingHSZeroValue),
    XML_CREATE_TAG_ENTRY("DSITimingHSExitOverride",     XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingHSExitOverride),
    XML_CREATE_TAG_ENTRY("DSITimingHSExitValue",        XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingHSExitValue),
    XML_CREATE_TAG_ENTRY("DSITimingHSPrepareOverride",  XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingHSPrepareOverride),
    XML_CREATE_TAG_ENTRY("DSITimingHSPrepareValue",     XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingHSPrepareValue),
    XML_CREATE_TAG_ENTRY("DSITimingHSTrailOverride",    XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingHSTrailOverride),
    XML_CREATE_TAG_ENTRY("DSITimingHSTrailValue",       XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingHSTrailValue),    
    XML_CREATE_TAG_ENTRY("DSITimingHSRequestOverride",  XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingHSRequestOverride),
    XML_CREATE_TAG_ENTRY("DSITimingHSRequestValue",     XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingHSRequestValue),
    XML_CREATE_TAG_ENTRY("DSITimingCLKZeroOverride",    XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingCLKZeroOverride),
    XML_CREATE_TAG_ENTRY("DSITimingCLKZeroValue",       XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingCLKZeroValue),
    XML_CREATE_TAG_ENTRY("DSITimingCLKTrailOverride",   XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingCLKTrailOverride),
    XML_CREATE_TAG_ENTRY("DSITimingCLKTrailValue",      XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingCLKTrailValue),
    XML_CREATE_TAG_ENTRY("DSITimingCLKPrepareOverride", XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingCLKPrepareOverride),
    XML_CREATE_TAG_ENTRY("DSITimingCLKPrepareValue",    XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingCLKPrepareValue),
    XML_CREATE_TAG_ENTRY("DSITimingCLKPreOverride",     XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingCLKPreOverride),
    XML_CREATE_TAG_ENTRY("DSITimingCLKPreValue",        XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingCLKPreValue),
    XML_CREATE_TAG_ENTRY("DSITimingCLKPostOverride",    XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingCLKPostOverride),
    XML_CREATE_TAG_ENTRY("DSITimingCLKPostValue",       XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingCLKPostValue),
    XML_CREATE_TAG_ENTRY("DSITimingTASureOverride",     XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingTASureOverride),
    XML_CREATE_TAG_ENTRY("DSITimingTASureValue",        XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingTASureValue),
    XML_CREATE_TAG_ENTRY("DSITimingTAGoOverride",       XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingTAGoOverride),
    XML_CREATE_TAG_ENTRY("DSITimingTAGoValue",          XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingTAGoValue),
    XML_CREATE_TAG_ENTRY("DSITimingTAGetOverride",      XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bTimingTAGetOverride),
    XML_CREATE_TAG_ENTRY("DSITimingTAGetValue",         XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uTimingTAGetValue),
    // DSI Video Mode Configuration
    XML_CREATE_TAG_ENTRY("DSITrafficMode",          XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.eTrafficMode),
    XML_CREATE_TAG_ENTRY("DSIHsaHseAfterVsVe",      XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bSendHsaHseAfterVsVe),
    XML_CREATE_TAG_ENTRY("DSILowPowerModeInHFP",    XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bLowPowerModeInHFP),
    XML_CREATE_TAG_ENTRY("DSILowPowerModeInHBP",    XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bLowPowerModeInHBP),
    XML_CREATE_TAG_ENTRY("DSILowPowerModeInHSA",    XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bLowPowerModeInHSA),
    XML_CREATE_TAG_ENTRY("DSILowPowerModeInBLLPEOF",XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bLowPowerModeInBLLPEOF),
    XML_CREATE_TAG_ENTRY("DSILowPowerModeInBLLP",   XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bLowPowerModeInBLLP),
    XML_CREATE_TAG_ENTRY("DSIForceCmdInVideoHS",    XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bForceCmdInVideoHS),
    // DSI Command Mode Configurations 
    XML_CREATE_TAG_ENTRY("DSICmdModeIdleTime",          XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uCommandModeIdleTime),
    XML_CREATE_TAG_ENTRY("DSICMDSwapInterface",         XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bSwapInterface),
    XML_CREATE_TAG_ENTRY("DSICMDUsingTrigger",          XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.bUsingTrigger),
    XML_CREATE_TAG_ENTRY("DSISlaveControllerSkewLines", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.iSlaveControllerSkewLines),
    XML_CREATE_TAG_ENTRY("DSICmdModePixelAlignment",    XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uCmdModePixelAlignment),
    // DSI TE Configuration (Command mode only)
    XML_CREATE_TAG_ENTRY("DSITECheckEnable",           XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.sTE.bTECheckEnable),
    XML_CREATE_TAG_ENTRY("DSITECheckSetDisable",       XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.sTE.bTECheckSetDisable),
    XML_CREATE_TAG_ENTRY("DSITEUsingDedicatedTEPin",   XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.uAttrs.sDsi.sTE.bDedicatedTEPin),
    XML_CREATE_TAG_ENTRY("DSITEvSyncStartPos",         XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.vSyncStartPos),
    XML_CREATE_TAG_ENTRY("DSITEvSyncContinueLines",    XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.vSyncContinueLines),
    XML_CREATE_TAG_ENTRY("DSITEvSyncStartLineDivisor", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.vSyncStartLineDivisor),
    XML_CREATE_TAG_ENTRY("DSITEvSyncPosSafetyMargin",  XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.vSyncPosSafetyMargin),
    XML_CREATE_TAG_ENTRY("DSITEvSyncBelowSafetyMargin",XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.vSyncBelowSafetyMargin),
    XML_CREATE_TAG_ENTRY("DSITEPercentVariance",       XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.vSyncPercentVariance),   
    XML_CREATE_TAG_ENTRY("DSITEvSyncRdPtrIrqLine",     XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.vSyncRdPtrIrqLine),
    XML_CREATE_TAG_ENTRY("DSITEvSyncSelect",           XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.vSyncSelect),
    XML_CREATE_TAG_ENTRY("DSITEvSyncInitVal",          XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.sTE.uVsyncInitValue),
    // DSI Strength configuration
    XML_CREATE_TAG_ENTRY("DSIDataStrengthLP", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDataStrengthLP),
    XML_CREATE_TAG_ENTRY("DSIDataStrengthHS", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uDataStrengthHS),
    XML_CREATE_TAG_ENTRY("DSIClockStrengthHS", XML_TAG_DATATYPE_INTEGER, gPanelConfig.uAttrs.sDsi.uClockStrengthHS),
    // DSI Panel init sequence 
    XML_CREATE_TAG_ENTRY("DSIInitSequence", XML_TAG_DATATYPE_BINARY, gpDSIInitSequenceBuffer),
    XML_CREATE_TAG_ENTRY("DSITermSequence", XML_TAG_DATATYPE_BINARY, gpDSITermSequenceBuffer),
    // I2C configuration  
    XML_CREATE_TAG_ENTRY("DSII2CSlaveAddressList", XML_TAG_DATATYPE_INTEGER_LIST, gPanelConfig.uAttrs.sDsi.sI2CConfig.aI2CSlaveAddressList),
    XML_CREATE_TAG_ENTRY("DSII2CI2CNumOfSlaves",   XML_TAG_DATATYPE_INTEGER,      gPanelConfig.uAttrs.sDsi.sI2CConfig.uI2CNumOfSlaves),
    XML_CREATE_TAG_ENTRY("DSII2CFrequency",        XML_TAG_DATATYPE_INTEGER,      gPanelConfig.uAttrs.sDsi.sI2CConfig.uI2CBusFrequency), 
    XML_CREATE_TAG_ENTRY("DSII2CGSBIPort",         XML_TAG_DATATYPE_INTEGER,      gPanelConfig.uAttrs.sDsi.sI2CConfig.uI2CGSBICore),
    XML_CREATE_TAG_ENTRY("DSII2COffsetLength",     XML_TAG_DATATYPE_INTEGER,      gPanelConfig.uAttrs.sDsi.sI2CConfig.uI2COffsetLengthInByte),
    // I2C init/term sequence
    XML_CREATE_TAG_ENTRY("I2CInitSequence", XML_TAG_DATATYPE_BINARY, gpI2CInitSequenceBuffer),
    XML_CREATE_TAG_ENTRY("I2CTermSequence", XML_TAG_DATATYPE_BINARY, gpI2CTermSequenceBuffer),
    // I2C and EDID configuration    
    XML_CREATE_TAG_ENTRY("DynamicEDIDEnabled",         XML_TAG_DATATYPE_BOOLEAN, gPanelConfig.sDynamicEDIDConfig.bDynamicEDIDEnabled),   
    XML_CREATE_TAG_ENTRY("DynamicEDIDI2CSlaveAddress", XML_TAG_DATATYPE_INTEGER, gPanelConfig.sDynamicEDIDConfig.uI2CAddress),   
    XML_CREATE_TAG_ENTRY("DynamicEDIDI2CFrequency",    XML_TAG_DATATYPE_INTEGER, gPanelConfig.sDynamicEDIDConfig.uI2CFrequency), 
    XML_CREATE_TAG_ENTRY("DynamicEDIDI2CGSBIPort",     XML_TAG_DATATYPE_INTEGER, gPanelConfig.sDynamicEDIDConfig.uI2CGSBIPort),  
    XML_CREATE_TAG_ENTRY("DynamicEDIDPTM",             XML_TAG_DATATYPE_INTEGER, gPanelConfig.sDynamicEDIDConfig.uPreferredTimingMode),  
    XML_CREATE_TAG_ENTRY("DynamicEDIDStartAddress",    XML_TAG_DATATYPE_INTEGER, gPanelConfig.sDynamicEDIDConfig.uStartAddress),
    // Backlight configuration
    XML_CREATE_TAG_ENTRY("BacklightType",              XML_TAG_DATATYPE_INTEGER, gPanelConfig.sBacklightConfig.eBacklightType),
    XML_CREATE_TAG_ENTRY("BacklightPmicControlType",   XML_TAG_DATATYPE_INTEGER, gPanelConfig.sBacklightConfig.uBacklightCntrl.eBacklightCtrl),
    XML_CREATE_TAG_ENTRY("BacklightDefault",           XML_TAG_DATATYPE_INTEGER, gPanelConfig.sBacklightConfig.uLevel),
    XML_CREATE_TAG_ENTRY("BacklightBitWidth",          XML_TAG_DATATYPE_INTEGER, gPanelConfig.sBacklightConfig.uNumBits),
    // MDP_DISPLAY_PRIMARY configuration flags
    XML_CREATE_TAG_ENTRY("DisplayPrimaryFlags",        XML_TAG_DATATYPE_INTEGER, gPanelConfig.eDisplayFlags),
    // Default GPIO state
    XML_CREATE_TAG_ENTRY_EX("TLMMGPIODefaultLow",         XML_TAG_DATATYPE_INTEGER_LIST, gPanelConfig.uDefaultGPIOState[0], 0xFF),
    XML_CREATE_TAG_ENTRY_EX("TLMMGPIODefaultHigh",        XML_TAG_DATATYPE_INTEGER_LIST, gPanelConfig.uDefaultGPIOState[1], 0xFF),
    // EDP Parameters
    XML_CREATE_TAG_ENTRY   ("EDPRefreshRate",          XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.uRefreshRate),
    XML_CREATE_TAG_ENTRY   ("EDPVoltageSwingLevel",    XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.uLaneSwingLevel),
    XML_CREATE_TAG_ENTRY   ("EDPPreemphasisLevel",     XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.uPreemphasisLevel),
    XML_CREATE_TAG_ENTRY   ("EDPNumberOfLanes",        XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.uNumberOfLanes),
    XML_CREATE_TAG_ENTRY   ("EDPLinkRate",             XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.uLinkRateInKhz),
    XML_CREATE_TAG_ENTRY   ("EDPMaxLinkRate",          XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.uMaxLinkRate),
    XML_CREATE_TAG_ENTRY   ("EDPTraining",             XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.eLinkTraining),
    XML_CREATE_TAG_ENTRY   ("EDPDPCDRead",             XML_TAG_DATATYPE_BOOLEAN,  gPanelConfig.uAttrs.sDp.bReadDPCD),
    XML_CREATE_TAG_ENTRY   ("EDPEDIDRead",             XML_TAG_DATATYPE_BOOLEAN,  gPanelConfig.uAttrs.sDp.bReadEDID),
    XML_CREATE_TAG_ENTRY   ("EDPHPDActiveLow",         XML_TAG_DATATYPE_BOOLEAN,  gPanelConfig.uAttrs.sDp.bHPDActiveLow),
    XML_CREATE_TAG_ENTRY   ("EDPPowerUpWaitInMs",      XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.uPowerupWaitinMs),
    XML_CREATE_TAG_ENTRY   ("EDPMaxAuxRetry ",         XML_TAG_DATATYPE_INTEGER,  gPanelConfig.uAttrs.sDp.uMaxAuxRetry),
};

/* Define the length of the tag list
 */
#define XML_TAGSLIST_LENGTH  (sizeof(sXmlTagsList)/sizeof(XML_TagDefType))
/*=========================================================================
      Public Functions
==========================================================================*/

/* ---------------------------------------------------------------------- */
/**
** FUNCTION: MDPDetectPanel()
** 
** DESCRIPTION:
**   Panel detection code, via XML, I2C or EDID
**
** ---------------------------------------------------------------------- */
MDP_Status MDPDetectPanel(MDP_Display_IDType eDisplayId, MDP_Panel_AttrType *pDisplayInfo)
{
  MDP_Status           eStatus                  = MDP_STATUS_OK;
  MDPPlatformParams    sPlatformParams;  
  MDP_LOG_FUNC_ENTRY("MDPDetectPanel()", eDisplayId);
  #if defined(USE_UEFI_FUNC_DEBUG)
  MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: MDPDetectPanel enter\n");
  #endif
  if ((NULL == gpDSIInitSequenceBuffer ) ||
      (NULL == gpDSITermSequenceBuffer ) || 
      (NULL == gpI2CInitSequenceBuffer)  || 
      (NULL == gpI2CTermSequenceBuffer))
  {
    eStatus = MDP_STATUS_NO_RESOURCES;
  }
  else
  {
    //Update XML tag list for dynamic allocated pointer.
    if(XML_PARSER_STATUS_BADPARAM == XML_UpdateTag(sXmlTagsList, XML_TAGSLIST_LENGTH,(uint8*)"DSIInitSequence",sizeof("DSIInitSequence"), gpDSIInitSequenceBuffer, MDP_DSI_COMMAND_BUFFER_SIZE ))
    {
      eStatus = MDP_STATUS_BAD_PARAM;
    }
    else if (XML_PARSER_STATUS_BADPARAM == XML_UpdateTag(sXmlTagsList, XML_TAGSLIST_LENGTH, (uint8*)"DSITermSequence",sizeof("DSITermSequence"), gpDSITermSequenceBuffer, MDP_DSI_COMMAND_BUFFER_SIZE ))
    {
      eStatus = MDP_STATUS_BAD_PARAM;
    }
    else if(XML_PARSER_STATUS_BADPARAM == XML_UpdateTag(sXmlTagsList, XML_TAGSLIST_LENGTH,(uint8*)"I2CInitSequence",sizeof("I2CInitSequence"), gpI2CInitSequenceBuffer, MDP_I2C_COMMAND_BUFFER_SIZE ))
    {
      eStatus = MDP_STATUS_BAD_PARAM;
    }
    else if(XML_PARSER_STATUS_BADPARAM == XML_UpdateTag(sXmlTagsList, XML_TAGSLIST_LENGTH,(uint8*)"I2CTermSequence",sizeof("I2CTermSequence"), gpI2CTermSequenceBuffer, MDP_I2C_COMMAND_BUFFER_SIZE ))
    {
      eStatus = MDP_STATUS_BAD_PARAM;
    }
    else  if (NULL == pDisplayInfo)
    {
      eStatus = MDP_STATUS_BAD_PARAM;
    }
    else if ((eDisplayId == pDisplayInfo->eDisplayId) && 
             (TRUE       == pDisplayInfo->bDetected))
    {
      // Platform already detected just continue
      eStatus = MDP_STATUS_OK;
    }
    else if (MDP_STATUS_OK != (eStatus = MDPPlatformConfigure(eDisplayId, MDPPLATFORM_CONFIG_GETPANELCONFIG, &sPlatformParams)))
    {
        MDP_Log_Message(MDP_LOGLEVEL_WARN, "MDPLib: MDPPlatformConfigure(MDPPLATFORM_CONFIG_GETPANELCONFIG) failed!\n");  
    }
    else if ((NULL == sPlatformParams.sPlatformPanel.pPanelXMLConfig) && 
             (0 == sPlatformParams.sPlatformPanel.uConfigSize))
    {
      // Platform configuration is NULL or invalid
      eStatus = MDP_STATUS_BAD_PARAM;   
      MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: Platform configuration does not exist!\n");  
    }
    else if (XML_PARSER_STATUS_OK == XML_Parser(sPlatformParams.sPlatformPanel.pPanelXMLConfig, sPlatformParams.sPlatformPanel.uConfigSize, sXmlTagsList, XML_TAGSLIST_LENGTH))
    {
        MDP_Panel_AttrType *pPanelInfo = &gPanelConfig;
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: Platform configuration does exist\n");
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
        #if defined(USE_ODM_REPLACE_ODM_DATA_DEBUG)
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: Platform configuration ----- before replace -----\n");
        //sActiveTiming
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: Width=%d\n", gPanelConfig.uDisplayWidth);
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: Height=%d\n", gPanelConfig.uDisplayHeight);
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: hfp=%d\n", gPanelConfig.sActiveTiming.uHsyncFrontPorchDclk);
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: hbp=%d\n", gPanelConfig.sActiveTiming.uHsyncBackPorchDclk);
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: hsync=%d\n", gPanelConfig.sActiveTiming.uHsyncPulseWidthDclk);
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: vfp=%d\n", gPanelConfig.sActiveTiming.uVsyncFrontPorchLns);
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: vbp=%d\n", gPanelConfig.sActiveTiming.uVsyncBackPorchLns);
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: vsync=%d\n", gPanelConfig.sActiveTiming.uVsyncPulseWidthLns);
        #endif

        if(g_project_feature_entry_t!=NULL){
            if((default_panel_index>=0)&&odm_data_is_valid){
                //sActiveTiming
                //gPanelConfig.ePhysConnect=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.ePhysConnect;
                //gPanelConfig.ePhysPanelOrientation=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.ePhysPanelOrientation;
                //gPanelConfig.eColorFormat=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.eColorFormat;
                gPanelConfig.sActiveTiming.uHsyncFrontPorchDclk=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uHsyncFrontPorchDclk;
                gPanelConfig.sActiveTiming.uHsyncBackPorchDclk=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uHsyncBackPorchDclk;
                gPanelConfig.sActiveTiming.uHsyncPulseWidthDclk=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uHsyncPulseWidthDclk;
                //gPanelConfig.sActiveTiming.uHsyncSkewDclk=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uHsyncSkewDclk;
                gPanelConfig.uDisplayWidth=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uDisplayWidth;
                gPanelConfig.uDisplayHeight=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uDisplayHeight;
                gPanelConfig.sActiveTiming.uVsyncFrontPorchLns=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uVsyncFrontPorchLns;
                gPanelConfig.sActiveTiming.uVsyncBackPorchLns=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uVsyncBackPorchLns;
                gPanelConfig.sActiveTiming.uVsyncPulseWidthLns=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uVsyncPulseWidthLns;
                //gPanelConfig.sActiveTiming.uHLeftBorderDClk=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uHLeftBorderDClk;
                //gPanelConfig.sActiveTiming.uHRightBorderDClk=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uHRightBorderDClk;
                //gPanelConfig.sActiveTiming.uVTopBorderLines=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uVTopBorderLines;
                //gPanelConfig.sActiveTiming.uVBottomBorderLines=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uVBottomBorderLines;
                //gPanelConfig.sActiveTiming.uBorderColorRgb888=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uBorderColorRgb888;
                //gPanelConfig.uUnderflowColor=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uUnderflowColor;
                //gPanelConfig.sActiveTiming.uDataEnInvertSignal=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uDataEnInvertSignal;
                //gPanelConfig.sActiveTiming.uVsyncInvertSignal=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uVsyncInvertSignal;
                //gPanelConfig.sActiveTiming.uHsyncInvertSignal=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sActiveTiming.uHsyncInvertSignal;
                //gPanelConfig.uPanelId=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uPanelId;
                ////uAttrs.sDp
                //gPanelConfig.uAttrs.sDsi.uRefreshRate=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uRefreshRate;
                ////gPanelConfig.uAttrs.sDsi.uDynamicRefreshRates=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDynamicRefreshRates;
                //gPanelConfig.uAttrs.sDsi.uBitClockFrequency=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uBitClockFrequency;
                //gPanelConfig.uAttrs.sDsi.uDataLaneNum=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDataLaneNum;
                //gPanelConfig.uAttrs.sDsi.bCPhyMode=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bCPhyMode;
                //gPanelConfig.uAttrs.sDsi.eChannelId=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.eChannelId;
                //gPanelConfig.uAttrs.sDsi.eDisplayVC=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.eDisplayVC;
                //gPanelConfig.uAttrs.sDsi.eColorFormat=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.eColorFormat;
                //gPanelConfig.uAttrs.sDsi.bPacketTransferHS=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bPacketTransferHS;
                //gPanelConfig.uAttrs.sDsi.uClockHSForceRequest=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uClockHSForceRequest;
                //gPanelConfig.uAttrs.sDsi.uLaneRemap=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uLaneRemap;
                //gPanelConfig.uAttrs.sDsi.bLP11AtInit=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bLP11AtInit;
                //gPanelConfig.uAttrs.sDsi.bPhyDCDCMode=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bPhyDCDCMode;
                //gPanelConfig.uAttrs.sDsi.bDisableEotpAfterHSXfer=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bDisableEotpAfterHSXfer;
                //gPanelConfig.uAttrs.sDsi.uDsiInterfaceMaster=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDsiInterfaceMaster;
                //gPanelConfig.uAttrs.sDsi.uFlags=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uFlags;
                //gPanelConfig.uAttrs.sDsi.bDSCEnable=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bDSCEnable;
                //gPanelConfig.uAttrs.sDsi.uDSCMajor=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDSCMajor;
                //gPanelConfig.uAttrs.sDsi.uDSCMinor=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDSCMinor;
                //gPanelConfig.uAttrs.sDsi.uDSCScr=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDSCScr;
                //gPanelConfig.uAttrs.sDsi.uDSCProfileID=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDSCProfileID;
                //gPanelConfig.uAttrs.sDsi.uDSCSliceHeight=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDSCSliceHeight;
                //gPanelConfig.uAttrs.sDsi.uDSCSliceWidth=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDSCSliceWidth;
                //gPanelConfig.uAttrs.sDsi.uAutoRefreshFrameNumDiv=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uAutoRefreshFrameNumDiv;
                //gPanelConfig.uAttrs.sDsi.bEnableAutoRefresh=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bEnableAutoRefresh;
                //gPanelConfig.uAttrs.sDsi.uInitMasterTime=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uInitMasterTime;
                ////gPanelConfig.uResetGpio=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uResetGpio;
                ////gPanelConfig.uAttrs.sDsi.aResetInfo=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.aResetInfo;
                //for (int i=0; i<MDP_RESET_INFO_NUM; i++)
                //{
                //    gPanelConfig.uAttrs.sDsi.aResetInfo[i] = g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.aResetInfo[i];
                //}
                //gPanelConfig.uAttrs.sDsi.uEscapeClockDivisor=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uEscapeClockDivisor;
                //gPanelConfig.uAttrs.sDsi.uEscapeClockDivisor=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uEscapeClockDivisor;
                //gPanelConfig.uAttrs.sDsi.bTimingHSZeroOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingHSZeroOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingHSZeroValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingHSZeroValue;
                //gPanelConfig.uAttrs.sDsi.bTimingHSExitOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingHSExitOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingHSExitValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingHSExitValue;
                //gPanelConfig.uAttrs.sDsi.bTimingHSPrepareOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingHSPrepareOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingHSPrepareValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingHSPrepareValue;
                //gPanelConfig.uAttrs.sDsi.bTimingHSTrailOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingHSTrailOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingHSTrailValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingHSTrailValue;
                //gPanelConfig.uAttrs.sDsi.bTimingHSRequestOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingHSRequestOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingHSRequestValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingHSRequestValue;
                //gPanelConfig.uAttrs.sDsi.bTimingCLKZeroOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingCLKZeroOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingCLKZeroValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingCLKZeroValue;
                //gPanelConfig.uAttrs.sDsi.bTimingCLKTrailOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingCLKTrailOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingCLKTrailValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingCLKTrailValue;
                //gPanelConfig.uAttrs.sDsi.bTimingCLKPrepareOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingCLKPrepareOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingCLKPrepareValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingCLKPrepareValue;
                //gPanelConfig.uAttrs.sDsi.bTimingCLKPreOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingCLKPreOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingCLKPreValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingCLKPreValue;
                //gPanelConfig.uAttrs.sDsi.bTimingCLKPostOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingCLKPostOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingCLKPostValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingCLKPostValue;
                //gPanelConfig.uAttrs.sDsi.bTimingTASureOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingTASureOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingTASureValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingTASureValue;
                //gPanelConfig.uAttrs.sDsi.bTimingTAGoOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingTAGoOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingTAGoValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingTAGoValue;
                //gPanelConfig.uAttrs.sDsi.bTimingTAGetOverride=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bTimingTAGetOverride;
                //gPanelConfig.uAttrs.sDsi.uTimingTAGetValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uTimingTAGetValue;
                //gPanelConfig.uAttrs.sDsi.eTrafficMode=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.eTrafficMode;
                //gPanelConfig.uAttrs.sDsi.bSendHsaHseAfterVsVe=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bSendHsaHseAfterVsVe;
                //gPanelConfig.uAttrs.sDsi.bLowPowerModeInHFP=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bLowPowerModeInHFP;
                //gPanelConfig.uAttrs.sDsi.bLowPowerModeInHBP=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bLowPowerModeInHBP;
                //gPanelConfig.uAttrs.sDsi.bLowPowerModeInHSA=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bLowPowerModeInHSA;
                //gPanelConfig.uAttrs.sDsi.bLowPowerModeInBLLPEOF=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bLowPowerModeInBLLPEOF;
                //gPanelConfig.uAttrs.sDsi.bLowPowerModeInBLLP=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bLowPowerModeInBLLP;
                //gPanelConfig.uAttrs.sDsi.bForceCmdInVideoHS=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bForceCmdInVideoHS;
                //gPanelConfig.uAttrs.sDsi.uCommandModeIdleTime=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uCommandModeIdleTime;
                //gPanelConfig.uAttrs.sDsi.bSwapInterface=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bSwapInterface;
                //gPanelConfig.uAttrs.sDsi.bUsingTrigger=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bUsingTrigger;
                //gPanelConfig.uAttrs.sDsi.bUsingTrigger=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.bUsingTrigger;
                //gPanelConfig.uAttrs.sDsi.uCmdModePixelAlignment=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uCmdModePixelAlignment;
                //gPanelConfig.uAttrs.sDsi.sTE.bTECheckEnable=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.bTECheckEnable;
                //gPanelConfig.uAttrs.sDsi.sTE.bTECheckSetDisable=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.bTECheckSetDisable;
                //gPanelConfig.uAttrs.sDsi.sTE.bDedicatedTEPin=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.bDedicatedTEPin;
                //gPanelConfig.uAttrs.sDsi.sTE.vSyncStartPos=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.vSyncStartPos;
                //gPanelConfig.uAttrs.sDsi.sTE.vSyncContinueLines=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.vSyncContinueLines;
                //gPanelConfig.uAttrs.sDsi.sTE.vSyncStartLineDivisor=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.vSyncStartLineDivisor;
                //gPanelConfig.uAttrs.sDsi.sTE.vSyncPosSafetyMargin=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.vSyncPosSafetyMargin;
                //gPanelConfig.uAttrs.sDsi.sTE.vSyncBelowSafetyMargin=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.vSyncBelowSafetyMargin;
                //gPanelConfig.uAttrs.sDsi.sTE.vSyncPercentVariance=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.vSyncPercentVariance;
                //gPanelConfig.uAttrs.sDsi.sTE.vSyncRdPtrIrqLine=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.vSyncRdPtrIrqLine;
                //gPanelConfig.uAttrs.sDsi.sTE.vSyncSelect=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.vSyncSelect;
                //gPanelConfig.uAttrs.sDsi.sTE.uVsyncInitValue=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.sTE.uVsyncInitValue;
                //gPanelConfig.uAttrs.sDsi.uDataStrengthLP=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDataStrengthLP;
                //gPanelConfig.uAttrs.sDsi.uDataStrengthHS=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uDataStrengthHS;
                //gPanelConfig.uAttrs.sDsi.uClockStrengthHS=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDsi.uClockStrengthHS;
                ////uAttrs.sDp
                //gPanelConfig.uAttrs.sDp.uRefreshRate=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.uRefreshRate;
                //gPanelConfig.uAttrs.sDp.uLaneSwingLevel=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.uLaneSwingLevel;
                //gPanelConfig.uAttrs.sDp.uPreemphasisLevel=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.uPreemphasisLevel;
                //gPanelConfig.uAttrs.sDp.uNumberOfLanes=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.uNumberOfLanes;
                //gPanelConfig.uAttrs.sDp.uLinkRateInKhz=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.uLinkRateInKhz;
                //gPanelConfig.uAttrs.sDp.uMaxLinkRate=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.uMaxLinkRate;
                //gPanelConfig.uAttrs.sDp.eLinkTraining=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.eLinkTraining;
                //gPanelConfig.uAttrs.sDp.bReadDPCD=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.bReadDPCD;
                //gPanelConfig.uAttrs.sDp.bReadEDID=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.bReadEDID;
                //gPanelConfig.uAttrs.sDp.bHPDActiveLow=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.bHPDActiveLow;
                //gPanelConfig.uAttrs.sDp.uPowerupWaitinMs=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.uPowerupWaitinMs;
                //gPanelConfig.uAttrs.sDp.uMaxAuxRetry=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.uAttrs.sDp.uMaxAuxRetry;
                ////sBacklightConfig
                //gPanelConfig.sBacklightConfig.eBacklightType=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sBacklightConfig.eBacklightType;
                //gPanelConfig.sBacklightConfig.uBacklightCntrl.eBacklightCtrl=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sBacklightConfig.uBacklightCntrl.eBacklightCtrl;
                //gPanelConfig.sBacklightConfig.uLevel=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sBacklightConfig.uLevel;
                //gPanelConfig.sBacklightConfig.uNumBits=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.sBacklightConfig.uNumBits;
                //gPanelConfig.eDisplayFlags=g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.eDisplayFlags;
            }
        }
        //MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: Platform configuration ----- stop replace -----\n");

        #if defined(USE_ODM_REPLACE_ODM_DATA_DEBUG)
        MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: %d %d, %d %d %d, %d %d %d\n",
            gPanelConfig.uDisplayWidth,
            gPanelConfig.uDisplayHeight,
            gPanelConfig.sActiveTiming.uHsyncFrontPorchDclk,
            gPanelConfig.sActiveTiming.uHsyncBackPorchDclk,
            gPanelConfig.sActiveTiming.uHsyncPulseWidthDclk,
            gPanelConfig.sActiveTiming.uVsyncFrontPorchLns,
            gPanelConfig.sActiveTiming.uVsyncBackPorchLns,
            gPanelConfig.sActiveTiming.uVsyncPulseWidthLns);
        #endif
#endif
        //set panel index
        pPanelInfo->eSelectedPanel = sPlatformParams.sPlatformPanel.eSelectedPanel;
        pPanelInfo->uNumInterfaces = MDP_INTERFACE_SINGLE;
        // Setup any display interface specific settings
        switch (pPanelInfo->ePhysConnect)
        {
        case MDP_DISPLAY_CONNECT_PRIMARY_DSI_VIDEO:
        case MDP_DISPLAY_CONNECT_PRIMARY_DSI_CMD:
        case MDP_DISPLAY_CONNECT_SECONDARY_DSI_VIDEO:
        case MDP_DISPLAY_CONNECT_SECONDARY_DSI_CMD:
        {
            XML_BinaryPacketType  sXMLBinaryData;
            uint8                *pSrc          = (uint8 *)gDSIContorllerMapping;
            uint8                *pDsiMapping   = NULL;
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
            if(!odm_data_is_valid)
#endif
              pPanelInfo->uAttrs.sDsi.pInitBuffer   = (void*)gpDSIInitSequenceBuffer;
            pPanelInfo->uAttrs.sDsi.pTermBuffer   = (void*)gpDSITermSequenceBuffer;
            pPanelInfo->uAttrs.sDsi.pDSCPpsBuffer = (void*)gpDSIDscPpsBuffer;
            // Check if there are any I2C slave addresses, if yes, then assume I2C initialization is required
            if (0 != pPanelInfo->uAttrs.sDsi.sI2CConfig.uI2CNumOfSlaves)
            {
              pPanelInfo->uAttrs.sDsi.sI2CConfig.pI2CInitSequence = gpI2CInitSequenceBuffer;
              pPanelInfo->uAttrs.sDsi.sI2CConfig.pI2CTermSequence = gpI2CTermSequenceBuffer;
            }
            // Use Unaligned Memory read from DSI Command buffer (Required for THUMB2 mode)
            MDP_ReadUnaligned_U32(&sXMLBinaryData.uPacketLength, pSrc);
            sXMLBinaryData.pData = (uint8* )&(((XML_BinaryPacketType*)pSrc)->pData);
            pDsiMapping = (uint8*)sXMLBinaryData.pData;
            if (TRUE == pPanelInfo->uAttrs.sDsi.bDSCEnable)
            {
              if ((1 > pPanelInfo->uAttrs.sDsi.uDSCMajor) ||
                  (1 > pPanelInfo->uAttrs.sDsi.uDSCMinor))
              {
                /* Reset to default DSC major and minor version */
                MDP_Log_Message(MDP_LOGLEVEL_WARN, "MDPDetectPanel: DSC major:%d minor:%d invalid, using default\n", pPanelInfo->uAttrs.sDsi.uDSCMajor, pPanelInfo->uAttrs.sDsi.uDSCMinor);
                pPanelInfo->uAttrs.sDsi.uDSCMajor = 1;
                pPanelInfo->uAttrs.sDsi.uDSCMinor = 1;
                pPanelInfo->uAttrs.sDsi.uDSCScr   = 0;
              }
            }
            pPanelInfo->uNumInterfaces = MDP_INTERFACE_SINGLE;
            if (0 == sXMLBinaryData.uPacketLength)
            {
                /* If Mapping is not defined, default to DSI controller 0*/
                pPanelInfo->uAttrs.sDsi.uControllerMapping[0]    = 0;
                pPanelInfo->uAttrs.sDsi.uControllerMappingMask   = 0x1;
                pPanelInfo->uAttrs.sDsi.uControllerSinglePrimary = DSI_0_SINGLE_PRIMARY;
            }
            else if (1 == sXMLBinaryData.uPacketLength)
            {
                pPanelInfo->uAttrs.sDsi.uControllerMapping[0]  = pDsiMapping[0];
                pPanelInfo->uAttrs.sDsi.uControllerMappingMask = 0x1;

                // Check is this is single DSI only with DSI1 controller as primary
                if (0x00 == pDsiMapping[0])
                {
                    pPanelInfo->uAttrs.sDsi.uControllerSinglePrimary = DSI_0_SINGLE_PRIMARY;
                }
                else
                {
                    pPanelInfo->uAttrs.sDsi.uControllerSinglePrimary = DSI_1_SINGLE_PRIMARY;
                }
            }
            else if( (0x00 == pDsiMapping[0]) && 
                     (0x01 == pDsiMapping[1]))
            {
                /* Enable Dual pipe if DSI panel is dual DSI panel */
                pPanelInfo->uAttrs.sDsi.uControllerMapping[0]   = pDsiMapping[0];
                pPanelInfo->uAttrs.sDsi.uControllerMapping[1]   = pDsiMapping[1];
                pPanelInfo->uAttrs.sDsi.uControllerMappingMask  = 0x3;
                pPanelInfo->uNumInterfaces                      = MDP_INTERFACE_DUAL;
            }
            else if ((0x01 == pDsiMapping[0]) &&
                     (0x00 == pDsiMapping[1]))
            {
                /* Enable Dual pipe if DSI panel is dual DSI panel */
                pPanelInfo->uAttrs.sDsi.uControllerMapping[0]  = pDsiMapping[0];
                pPanelInfo->uAttrs.sDsi.uControllerMapping[1]  = pDsiMapping[1];
                pPanelInfo->uAttrs.sDsi.uControllerMappingMask = 0x3;
                pPanelInfo->uNumInterfaces                     = MDP_INTERFACE_DUAL;
            }
            break;
        }
        case MDP_DISPLAY_CONNECT_DP:
        {
            MDPPanelGetEDID(pPanelInfo);
            break;
        }
        default:
            break;
        }
        // Only non-production mode should have this printed.
        if (PRODMODE_DISABLED)
        { 
            MDP_Log_Message(MDP_LOGLEVEL_WARN, "DisplayDxe: Panel ID:0x%08x [%a] \n", sPlatformParams.sPlatformPanel.uPanelId,
                                                                                            (MDP_PMIC_MODULE_CONTROLTYPE_IBB_LAB_OLED==sPlatformParams.sPlatformPanel.uPowerGridId)?"OLED":"LCD");
        }
        MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Resolution %dx%d (%d intf)\n", pPanelInfo->uDisplayWidth,
                                                                                      pPanelInfo->uDisplayHeight,
                                                                                      pPanelInfo->uNumInterfaces);
        /*
         * Perform a quick sanity check
         * for eDP, if both width and height are 0, then panel timing is derived from edid
         * so no sanity check for eDP
         */
        if ((pPanelInfo->ePhysConnect !=  MDP_DISPLAY_CONNECT_EDP) && 
            ((0 == pPanelInfo->uDisplayHeight) || (0 == pPanelInfo->uDisplayWidth)))
        {
            MDP_Log_Message(MDP_LOGLEVEL_WARN, "DisplayDxe: Invalid mode detected for panel id %i!\n", pDisplayInfo->eDisplayId);
            eStatus = MDP_STATUS_BAD_PARAM;
        }
        else
        {
            // Check panel orientation override
            MDP_OSAL_MEMZERO(&sPlatformParams, sizeof(MDPPlatformParams));
            if (MDP_STATUS_OK == MDPPlatformConfigure(MDP_DISPLAY_PRIMARY, MDPPLATFORM_CONFIG_GETPLATFORMINFO, &sPlatformParams))
            {
               if (sPlatformParams.sPlatformInfo.uPanelOrientationOverride != MDP_ROTATE_NONE)
               {
                  gPanelConfig.ePhysPanelOrientation = sPlatformParams.sPlatformInfo.uPanelOrientationOverride;
               }
            } 
            // Copy local to the caller's data structure      
            MDP_OSAL_MEMCPY(pDisplayInfo, pPanelInfo, sizeof(MDP_Panel_AttrType));
            // Report display is detected & set the display id
            pDisplayInfo->eDisplayId = eDisplayId;      
            pDisplayInfo->bDetected  = TRUE;
            // Check for sw rendering mode (used for invalid platforms)
            MDP_OSAL_MEMZERO(&sPlatformParams, sizeof(MDPPlatformParams));
            if (MDP_STATUS_OK == MDPPlatformConfigure(eDisplayId, MDPPLATFORM_CONFIG_SW_RENDERER, &sPlatformParams))
            { 
                pDisplayInfo->bSWRenderer = sPlatformParams.sPlatformInfo.bSWRender;
            }
            // Append PCB to primary flags to append any new flags
            pDisplayInfo->eDisplayFlags |= PcdGet32(PcdPrimaryFlags);
        }
    }
    else
    {
        // Parser failed
        MDP_Log_Message(MDP_LOGLEVEL_ERROR, "DisplayDxe: Invalid or missing XML configuration!\n");
        eStatus = MDP_STATUS_FAILED;
    }
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  MDP_Log_Message(MDP_LOGLEVEL_ERROR, "MDPLib: MDPDetectPanel exit\n");
  #endif
  MDP_LOG_FUNC_EXIT("MDPDetectPanel()");

  return eStatus;
}
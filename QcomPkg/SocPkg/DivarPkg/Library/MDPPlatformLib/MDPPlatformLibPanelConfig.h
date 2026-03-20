/*=============================================================================
 
  File: MDPPlatformLibPanelConfig.h

  MDP platform specific types

  Copyright (c) 2018-2020, 2022 Qualcomm Technologies, Inc.
  All Rights Reserved.
  Confidential and Proprietary - Qualcomm Technologies, Inc.
=============================================================================*/

#ifndef __MDP_PLATFORM_LIB_PANEL_CONFIG__H__
#define __MDP_PLATFORM_LIB_PANEL_CONFIG__H__

#include "MDPPlatformLibPanelCommon.h"
#include "odm_features.h"


/* Default platform panel functions - From MDPPlatformLibPanelCommon.c */
extern MDP_Status Panel_Default_PowerUp(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
extern MDP_Status Panel_Default_PowerDown(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
extern MDP_Status Panel_TD4330_FHD_PowerUp(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
extern MDP_Status Panel_TD4330_FHD_PowerDown(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
extern MDP_Status Panel_Default_Peripheral_Power(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams, bool32 bPowerUp);
extern MDP_Status Panel_Default_Brightness_Enable(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
extern MDP_Status Panel_Default_Brightness_Level(MDP_Display_IDType eDisplayId, BacklightConfigType *pBacklightConfig);
extern MDP_Status Panel_Default_Reset(MDPPlatformPanelResetInfo *pResetInfo);

/* MDPPlatformPanelFunctionTable Definition :
 * typedef struct
 * {
 *   // The default panel selected when setting up platform panel configuration.
 *   MDPPlatformPanelType ePanelSelected;
 *
 *   // The name of the configuration xml file for the panel selected.
 *   CHAR8               *pPanelXml;
 *
 *   // Panel power up function
 *   MDP_Status (*pPanel_PowerUp)           (MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
 *
 *   // Panel power down function
 *   MDP_Status (*pPanel_PowerDown)         (MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
 *
 *   // Panel reset function
 *   MDP_Status (*pPanel_Reset)             (MDPPlatformPanelResetInfo *pResetInfo);
 *
 *   // Panel peripheral power function
 *   MDP_Status (*pPanel_Peripheral_Power)  (MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams, bool32 bPowerUp);
 *
 *   // Panel brightness enable function
 *   MDP_Status (*pPanel_Brightness_Enable) (MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
 *
 *   // Panel brightness level control function
 *   MDP_Status (*pPanel_Brightness_Level)  (MDP_Display_IDType eDisplayId, BacklightConfigType *pBacklightConfig);
 * } MDPPlatformPanelFunctionTable;
 */
MDPPlatformPanelFunctionTable sMDPPlatformPanelFunction[MDPPLATFORM_PANEL_MAX] =
{
  {
    MDPPLATFORM_PANEL_NONE,                                 // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SIM_VIDEO_PANEL,                      // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SIM_DUALDSI_VIDEO_PANEL,              // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SIM_CMD_PANEL,                        // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SIM_DUALDSI_CMD_PANEL,                // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_TRULY_WQXGA_DSC_CMD,                  // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_TRULY_WQXGA_DSC_VIDEO,                // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_TRULY_WQXGA_DUALDSI_CMD,              // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_TRULY_WQXGA_DUALDSI_VIDEO,            // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SHARP_4K_DSC_CMD,                     // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SHARP_4K_DSC_VIDEO,                   // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SHARP_4K_EDP,                         // EDP is Not used
    NULL, NULL, NULL, NULL, NULL, NULL, NULL 
  },
  {
    MDPPLATFORM_PANEL_SHARP_1080P_CMD,                      // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_TRULY_1080P_CMD,                      // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_TRULY_1080P_VIDEO,                    // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_BOE_AMOLED_WQHD_DSC_CMD,              // ePanelSelected
	NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_BOE_AMOLED_WQHD_DSC_VIDEO,            // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_AUO_1080P_EDP,                        // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  { /* Talos Panel */
    MDPPLATFORM_PANEL_HX83112A_TRULY_FHD_VIDEO,            // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  { /* Talos Panel */
    MDPPLATFORM_PANEL_TD4328_TRULY_FHD_CMD,                // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  { /* Talos Panel */
    MDPPLATFORM_PANEL_TD4328_TRULY_FHD_VIDEO,              // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SIM_DSC_375_CMD_PANEL,               // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_SIM_DUAL_DSC_375_CMD_PANEL,          // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_BOE_AMOLED_FHD_DSC_CMD,              // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_TRULY_RM69298_AMOLED_FHD_CMD,        // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_TRULY_RM69298_AMOLED_FHD_VIDEO,       // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_R66451_AMOLED_HDPLUS_CMD,            // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
  {
    MDPPLATFORM_PANEL_R66451_AMOLED_HDPLUS_VIDEO,          // ePanelSelected
    NULL, NULL, NULL, NULL, NULL, NULL, NULL
  },
#if defined(ODM_PROJECT_SLM927)||defined(ODM_PROJECT_SLM927F)||defined(ODM_PROJECT_SLM927P)
#if defined(ODM_PROJECT_HXB_SLM927_LianDi)
  { /* Divar Panel */
    MDPPLATFORM_PANEL_CPT_ILI9881P_LIANDI_VIDEO,                                 // ePanelSelected
    "Panel_cpt_ili9881p_liandi_vid.xml",                                          // pPanelXmlConfig
    Panel_Default_PowerUp,                                    // pPanel_PowerUp
    Panel_Default_PowerDown,                                 // pPanel_PowerDown
    Panel_Default_Reset,                                     // pPanel_Reset
    NULL,
    Panel_Default_Brightness_Enable,                        // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level                          // pPanel_Brightness_Level
  },
#endif
#if defined(ODM_PROJECT_HXB_SLM927_XunZu_UFS)
  { /* Agatti Panel */
    MDPPLATFORM_PANEL_YUNTANG_1200P_VIDEO,             // ePanelSelected
    "Panel_yuntang_104_1200x2000_video.xml",                             // pPanelXmlConfig
    Panel_Default_PowerUp,                                                     // pPanel_PowerUp
    Panel_Default_PowerDown,                                               // pPanel_PowerDown
    Panel_Default_Reset,                                                       // pPanel_Reset
    NULL,
    Panel_Default_Brightness_Enable,                                   // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level                                         // pPanel_Brightness_Level
  },
  { /* Agatti Panel */
    MDPPLATFORM_PANEL_ICN9707_720P_VIDEO,             // ePanelSelected
    "Panel_cpt_icn9707_720p_vid.xml",                             // pPanelXmlConfig
    Panel_Default_PowerUp,                                                     // pPanel_PowerUp
    Panel_Default_PowerDown,                                               // pPanel_PowerDown
    Panel_Default_Reset,                                                       // pPanel_Reset
    NULL,
    Panel_Default_Brightness_Enable,                                   // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level                                         // pPanel_Brightness_Level
  },
#else
  { /* Divar Panel */
    MDPPLATFORM_PANEL_ST7703_720P_VIDEO,                                 // ePanelSelected
    "Panel_st7703_720p_vid.xml",                                          // pPanelXmlConfig
    Panel_Default_PowerUp,                                    // pPanel_PowerUp
    Panel_Default_PowerDown,                                 // pPanel_PowerDown
    Panel_Default_Reset,                                     // pPanel_Reset
    NULL,
    Panel_Default_Brightness_Enable,                        // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level                          // pPanel_Brightness_Level
  },
  { /* Divar Panel */
    MDPPLATFORM_PANEL_CPT_ILI9881P_720P_VIDEO,                                 // ePanelSelected
    "Panel_cpt_ili9881p_720p_vid.xml",                                          // pPanelXmlConfig
    Panel_Default_PowerUp,                                    // pPanel_PowerUp
    Panel_Default_PowerDown,                                 // pPanel_PowerDown
    Panel_Default_Reset,                                     // pPanel_Reset
    NULL,
    Panel_Default_Brightness_Enable,                        // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level                          // pPanel_Brightness_Level
  },
#endif
#else 
  { /* Divar Panel */
    MDPPLATFORM_PANEL_TD4330_V2_TRULY_FHD_CMD,	           // ePanelSelected
    "Panel_truly_td4330_fhd_cmd.xml",				       // pPanelXmlConfig
    Panel_TD4330_FHD_PowerUp,		     	               // pPanel_PowerUp
    Panel_TD4330_FHD_PowerDown,					           // pPanel_PowerDown
    Panel_Default_Reset,					               // pPanel_Reset
    Panel_Default_Peripheral_Power,				           // pPanel_Peripheral_Power
    Panel_Default_Brightness_Enable,				       // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level				           // pPanel_Brightness_Level
  },
  { /* Divar Panel */
    MDPPLATFORM_PANEL_TD4330_V2_TRULY_FHD_VIDEO, 		  // ePanelSelected
    "Panel_truly_td4330_fhd_vid.xml",				      // pPanelXmlConfig
    Panel_TD4330_FHD_PowerUp,					          // pPanel_PowerUp
    Panel_TD4330_FHD_PowerDown,					          // pPanel_PowerDown
    Panel_Default_Reset,					              // pPanel_Reset
    Panel_Default_Peripheral_Power,				          // pPanel_Peripheral_Power
    Panel_Default_Brightness_Enable,				      // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level				          // pPanel_Brightness_Level
  },
  { /* Divar Panel */
    MDPPLATFORM_PANEL_NT36525_TRULY_HDPLUS_VIDEO, 		  // ePanelSelected
    "Panel_truly_nt36525_hd_plus_vid.xml",				  // pPanelXmlConfig
    Panel_Default_PowerUp,					              // pPanel_PowerUp
    Panel_Default_PowerDown,					          // pPanel_PowerDown
    Panel_Default_Reset,					              // pPanel_Reset
    Panel_Default_Peripheral_Power,				          // pPanel_Peripheral_Power
    Panel_Default_Brightness_Enable,				      // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level				          // pPanel_Brightness_Level
  },
  { /* Divar Panel */
    MDPPLATFORM_PANEL_NT36672E_90HZ_FHD_PLUS_VIDEO, 	  // ePanelSelected
    "Panel_nt36672e_fhd_plus_90hz_vid.xml",				  // pPanelXmlConfig
    Panel_Default_PowerUp,					              // pPanel_PowerUp
    Panel_Default_PowerDown,					          // pPanel_PowerDown
    Panel_Default_Reset,					              // pPanel_Reset
    Panel_Default_Peripheral_Power,				          // pPanel_Peripheral_Power
    Panel_Default_Brightness_Enable,				      // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level				          // pPanel_Brightness_Level
  }, 
  { /* Divar Panel */
    MDPPLATFORM_PANEL_NT36672E_120HZ_FHD_PLUS_VIDEO,           // ePanelSelected
    "Panel_nt36672e_fhd_plus_120hz_vid.xml",                  // pPanelXmlConfig
    Panel_Default_PowerUp,                                    // pPanel_PowerUp
    Panel_Default_PowerDown,                                 // pPanel_PowerDown
    Panel_Default_Reset,                                     // pPanel_Reset
    Panel_Default_Peripheral_Power,                         // pPanel_Peripheral_Power
    Panel_Default_Brightness_Enable,                        // pPanel_Brightness_Enable
    Panel_Default_Brightness_Level                          // pPanel_Brightness_Level
  },
#endif 
};

#endif // __MDP_PLATFORM_LIB_PANEL_CONFIG__H__

#include <stdint.h>
#include <stdbool.h>

#define uint8_t unsigned char
#define uint32_t unsigned int
#define STRING_MAX_SIZE    64
#define LCM_DATA_MAX_SIZE  245//500
#define REG_ARRAY_MAX_SIZE 100
#define MDP_MAX_NUM_DYNAMIC_REFRESH 16
#define MDP_RESET_INFO_NUM 5 /* MDPPlatformPanelResetInfo - uResetGpio */
#define MDP_MAX_GPIO_LIST_ENTRIES 8
#define MIPI_CMDS_MAX_ROWS 256
#define MIPI_CMDS_MAX_COLUMNS 64
#define ODM_CHECK_FLAG 0x55
typedef  bool  ODM_bool32;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//odm data struce
//LCM DATA
typedef struct {
	uint32_t uHsyncPulseWidthDclk;
	uint32_t uHsyncBackPorchDclk;
	uint32_t uHsyncFrontPorchDclk;
	uint32_t uHsyncSkewDclk;
	uint32_t uHLeftBorderDClk;       /**< Number of left border pixels  */
	uint32_t uHRightBorderDClk;      /**< Number of right border pixels  */
	uint32_t uVsyncPulseWidthLns;
	uint32_t uVsyncBackPorchLns;
	uint32_t uVsyncFrontPorchLns;
	uint32_t uVTopBorderLines;       /**< Number of top border lines */
	uint32_t uVBottomBorderLines;    /**< Number of bottom border lines */
	uint32_t uBorderColorRgb888;     /**< Border color used when bordering an active region  */
	uint32_t uHsyncInvertSignal;
	uint32_t uVsyncInvertSignal;
	uint32_t uDataEnInvertSignal;
	uint32_t bInterlaced;
} OdmMDPActiveTimingType;

typedef struct
{
	uint32_t                        bTECheckEnable;
	/**< Enables the MDP tear check block. */
	uint32_t                        bTECheckSetDisable;
	/**< This parameter will override bTECheckEnable */
	uint32_t                        bDedicatedTEPin;
	/**< Indicates whether an external TE pin or an embedded TE pin is used. */
	/* MDP Vsync TE block configuration */
	uint32_t                        vSyncStartPos;
	/**< Line number from which the TE kick-off condition is evaluated for
		vertical synchronization. */
	uint32_t                        vSyncContinueLines;
	/**< Minimum number of lines the write pointer must be above the read
		pointer in order to continue line updates. */
	uint32_t                        vSyncStartLineDivisor;
	/**< Indicates the part of visible height to be used as the start
		threshold for vertical synchronization. */
	uint32_t                        vSyncPosSafetyMargin;
	/**< Optimizes the start position value for vertical synchronization. */
	uint32_t                        vSyncBelowSafetyMargin;
	/**< Optimizes the start threshold value for vertical synchronization. */
	uint32_t                        vSyncPercentVariance;
	/**< Percent by which the refresh rate is to be reduced to increase the
		vertical synchronization count. */
	uint32_t                        vSyncRdPtrIrqLine;
	/**< Read pointer to the IRQ line request for displaying vertical
		synchronization. */
	uint32_t                        vSyncSelect;
	/**< External Vsync source select. */
	uint32_t                        uVsyncInitValue;
	/**< Specify the init value to which the read pointer gets loaded at vsync edge */
	/* Reserved fields for future use */
	uint32_t                        uTEMode;                /**< Reserved. */
	uint32_t                        uTEPolarity;            /**< Reserved. */
	uint32_t                        uTEHSyncTriggerCount;   /**< Reserved. */
	uint32_t                        uTEMinVSyncWidth;       /**< Reserved. */
	uint32_t                        uTEMaxVSyncWidth;       /**< Reserved. */
} OdmDSIPanelTEInfo;

typedef struct
{
//	uint32_t aI2CSlaveAddressList[MDP_I2C_SLAVE_ID_NUM];     /**< I2C Slave address                           */
	uint32_t uI2CNumOfSlaves;                                /**< Number of Slave address                     */
	uint32_t uI2CBusFrequency;                               /**< I2C Frequency                               */
	uint32_t uI2CGSBICore;                                   /**< I2C QUP instance (must be between 1 to 12)  */
	/**< QUP can be found at go/IPCAT->GPIO MAPPING  */
	uint32_t uI2COffsetLengthInByte;                         /**< I2C register address offset length in byte  */
	uint8_t* pI2CInitSequence;                               /**< I2C initialization sequence buffer          */
	uint8_t* pI2CTermSequence;                               /**< I2C 	 sequence buffer             */
} ODM_MDP_I2C_Configuration;

typedef struct
{
	uint32_t uRefreshRate;                                      /**< Panel refresh rate in Q16.16 representation */
	uint32_t uDynamicRefreshRates[MDP_MAX_NUM_DYNAMIC_REFRESH]; /**< Panel dynamic refresh rate in Q16.16 representation*/
	uint32_t uBitClockFrequency;                                /**< DSI bit clock frequency in Hz (used to override uRefreshRate) */
	/* DSI Common Configuration */
	uint32_t eChannelId;                                        /**< Display Channel ID.  */
	uint32_t eDisplayVC;                                        /**< Virtual Channel ID.  */
	uint32_t eColorFormat;                                      /**< Panel Color Format.  */
	uint32_t uDataLaneNum;                                      /**< Number of data lane used */
	uint32_t uLaneRemap;                                        /**< Lane remap order*/
	ODM_bool32 bLP11AtInit;                                       /**< Force lanes to LP11 during panel reset */
	ODM_bool32 bCPhyMode;                                         /**< C-Phy */
	uint32_t uControllerSinglePrimary;                          /**< Controller is single DSI and Primary */
	uint32_t uDsiInterfaceMaster;                               /**< Indicate which interface as dsi master. 0x0: DSI 0 as master, 0x01: DSI 1 as master */
	/* DSI LS/HS Configuration */
	ODM_bool32 bPacketTransferHS;                                 /**< Force command transfers during high speed  */
	uint32_t uClockHSForceRequest;                              /**< Force clock lanes to be always be in HS */
	ODM_bool32 bDisableEotpAfterHSXfer;                           /**< disable appending EoTp at the end of each forward HS data burst, default is enabled */
	/* DSI Timing parameter overrides */
	ODM_bool32 bTimingHSZeroOverride;                             /* Timing override for THS_Zero */
	uint32_t uTimingHSZeroValue;                                /* THS_Zero value */
	ODM_bool32 bTimingHSExitOverride;                             /* Timing override for THS_Exit */
	uint32_t uTimingHSExitValue;                                /* THS_Exit value */
	ODM_bool32 bTimingHSPrepareOverride;                          /* Timing override for THS_Prepare */
	uint32_t uTimingHSPrepareValue;                             /* THS_Prepare value */
	ODM_bool32 bTimingHSTrailOverride;                            /* Timing override for THS_Trail */
	uint32_t uTimingHSTrailValue;                               /* THS_Trail value */
	ODM_bool32 bTimingHSRequestOverride;                          /* Timing override for THS_Request */
	uint32_t uTimingHSRequestValue;                             /* THS_Request value */
	ODM_bool32 bTimingCLKZeroOverride;                            /* Timing override for TClk_Zero */
	uint32_t uTimingCLKZeroValue;                               /* TClk_Zero value */
	ODM_bool32 bTimingCLKTrailOverride;                           /* Timing override for TClk_Trail */
	uint32_t uTimingCLKTrailValue;                              /* TClk_Trail value */
	ODM_bool32 bTimingCLKPrepareOverride;                         /* Timing override for TClk_Prepare */
	uint32_t uTimingCLKPrepareValue;                            /* TClk_Prepare value */
	ODM_bool32 bTimingCLKPreOverride;                             /* Timing override for TClk_Pre */
	uint32_t uTimingCLKPreValue;                                /* TClk_Pre value */
	ODM_bool32 bTimingCLKPostOverride;                            /* Timing override for TClk_Post */
	uint32_t uTimingCLKPostValue;                               /* TClk_Post value */
	ODM_bool32 bTimingTAGoOverride;                               /* Timing override for TTA_Go */
	uint32_t uTimingTAGoValue;                                  /* TTA_Go value */
	ODM_bool32 bTimingTASureOverride;                             /* Timing override for TTA_Sure */
	uint32_t uTimingTASureValue;                                /* TTA_Sure value */
	ODM_bool32 bTimingTAGetOverride;                              /* Timing override for TTA_Get */
	uint32_t uTimingTAGetValue;                                 /* TTA_Get value */
	uint32_t uInitMasterTime;                                   /* DSI init master time(ms) (init_master_time >= (init_slave_time + internal_delay) */
	/* Video Mode specific configuration */
	uint32_t eTrafficMode;                                      /**< DSI Video Traffic Mode     */
	ODM_bool32 bSendHsaHseAfterVsVe;                              /**< Send HSA(Horizontal Sync Active)&HSE(Horizontal Sync End) following VS(Vsync Active)/VE(Vsync End)? */
	ODM_bool32 bLowPowerModeInHFP;                                /**< LP11 in HFP (Horizontal Front Porch) period?                             */
	ODM_bool32 bLowPowerModeInHBP;                                /**< LP11 in HBP (Horizontal Back Porch ) period?                             */
	ODM_bool32 bLowPowerModeInHSA;                                /**< LP11 in HSA (Horizontal Sync Active) period?                             */
	ODM_bool32 bLowPowerModeInBLLPEOF;                            /**< LP11 in BLLP (Blanking or Low Power interval) period at end of frame?    */
	ODM_bool32 bLowPowerModeInBLLP;                               /**< LP11 in BLLP (Blanking or Low Power interval) period?                    */
	ODM_bool32 bForceCmdInVideoHS;                                /**< Force command packets in video high speed mode */
	/* Command Mode specific configuration */
	ODM_bool32 bSwapInterface;                                    /**< Map Prim DSI to secondary Interface?  */
	ODM_bool32 bUsingTrigger;                                     /**< Enable Trigger for this interface?    */
	ODM_bool32 bEnableAutoRefresh;                                /**< Enable Auto Refresh*/
	uint32_t uAutoRefreshFrameNumDiv;                           /**< Auto Refresh frame number for controlling frame rate.*/
	uint32_t uCommandModeIdleTime;                              /**< Idle time to be inserted between command mode MDP packets */
	int32_t  iSlaveControllerSkewLines;
	/**< Number of skewed lines between two controllers for dual-dsi use-case.
	if (iSlaveControllerSkewLines >  0), then master controller starts data transfer ahead of slave controller.
	if (iSlaveControllerSkewLines == 0), then master and slave controllers will start data transfer approximately at same time.
	if (iSlaveControllerSkewLines <  0), then master controller starts data transfer after slave controller. */
	/* Display Alignment Configuration (Dual DSI command mode only) */
	uint32_t uCmdModePixelAlignment;                            /**< 0:No alignment, 1:Align at start of frame, 2:Align at start of line */
	/* DSI TE Configuration (Command mode only) */
	OdmDSIPanelTEInfo  sTE;
	/* DSI Regulator mode */
	ODM_bool32 bPhyDCDCMode;                                      /**< DSI Regulator Mode: TRUE:DCDC or FALSE:LDO */
	/* DSI DSC Configuration */
	ODM_bool32 bDSCEnable;                                        /**< Display Stream Compression Enabled on panel */
	uint32_t uDSCMajor;                                         /**< Display Stream Compression major version */
	uint32_t uDSCMinor;                                         /**< Display Stream Compression minor version */
	uint32_t uDSCScr;                                           /**< Display Stream Compression SCR version */
	uint32_t uDSCProfileID;                                     /**< Display Stream Compression Profile ID supported by panel*/
	uint32_t uDSCCompressionRatio;                              /**< Display Stream Compression Ratio, This is dynamically generated */
	uint32_t uDSCSliceWidth;                                    /**< Display Stream Compression Slice Width*/
	uint32_t uDSCBpc;                                           /**< Display Stream Compression bits per component */
	uint32_t uDSCBpp;                                           /**< Display Stream Compression bits per pixel */
	uint32_t uDSCSliceHeight;                                   /**< Display Stream Compression Slice Height*/
	ODM_bool32 bDSCLayerMixSplit;                                 /**< Display Stream Compression Dual mixer Dual Pipe Configuration enabled */
	ODM_bool32 bDSCBlockPred;                                     /**< Display Stream Compression Block Prediction enabled */
	uint32_t uDSCEncTopoConfig;                                 /**< Display Stream Compression Topology Configuration */
	uint32_t uDSCEncodersNum;                                   /**< Display Stream Compression number of ecnoder used */
	uint32_t uDSC3DMux;                                         /**< Display Stream Compression through 3d mux */
	//HAL_MDP_DSC_EncoderConfigType   sDSCEncCfg;     /**< DSC Encoder Config */
	//HAL_MDP_DSC_EncoderPacketType   sDSCEncPktType; /**< DSC Encoder Packet Type */
	//HAL_MDP_DSC_EncParamsType       sDSCEncParams;  /**< DSC Encoder Params Type */
	/* DSI Controller Mapping Mode*/
	uint8_t  uControllerMapping[2];                             /**< Define which DSI controller(s) will be used for this DSI panel */
	uint32_t uControllerMappingMask;                            /**< Bit Mask for uControllerMapping, bit0 is for dsi0,  bit1 is for dsi1*/
	/* DSI Escape clock configuration */
	uint32_t uEscapeClockDivisor;                               /**< Divisor when escape clock is sourced from the PLL, default is 0, source from CXO */
	uint32_t uEscapeClockFreq;                                  /**< Escape clock frequency in Hz for timing adjustments, default is 0, CXO frequency */
	/* DSI Strength control */
	uint32_t uDataStrengthLP;                                   /**< Drive strength of the LP data signal, chipset specific, leave as zero for default */
	uint32_t uDataStrengthHS;                                   /**< Drive strength of the HS data signal, chipset specific, leave as zero for default */
	uint32_t uClockStrengthHS;                                  /**< Drive strength of the HS clock signal, chipset specific, leave as zero for default*/
	/* DSI Command buffer */
	void  *pInitBuffer;                                       /**< DSI Init Sequence Command buffer */
	void  *pTermBuffer;                                       /**< DSI Termination Sequence Command buffer */
	void  *pDSCPpsBuffer;                                     /**< DSI DSC PPS Command Buffer*/
	uint32_t aResetInfo[MDP_RESET_INFO_NUM];
	/* I2C Configuration */
	ODM_MDP_I2C_Configuration sI2CConfig;                         /**< I2C Configuration*/
	/* Miscellaneous DSI flags */
	MDP_PANEL_DSI_FlagsType uFlags;
} OdmDSIPanelInfoType;

typedef struct
{
	ODM_bool32 bDynamicEDIDEnabled;  /**< Enable dynamic EDID */
	uint32_t uI2CAddress;          /**< I2C Slave address */
	uint32_t uI2CFrequency;        /**< I2C Frequency */
	uint32_t uI2CGSBIPort;         /**< I2C GSBI Bus number */
	uint32_t uPreferredTimingMode; /**< Preferred Timing Mode */
	uint32_t uStartAddress;        /**< Starting address to read EDID info */
} ODM_MDP_EDID_Configuration;

typedef struct
{
	ODM_bool32                          bEnable;               /* Enable/disable the backlight/brightness power grid */
	uint32_t                          uLevel;                /* New brightness level in percentage, 0-100% */
	uint32_t                          uNumBits;              /* The bit width to control dcs brightness level, default is 8 for 8 bits */
	MDP_Panel_BacklightType         eBacklightType;        /* Configuration of the backlight interface module */
	union {
		MDP_PmicBacklightControlType  eBacklightCtrl;      /* PMIC module for backlight configuration  */
		ODM_MDP_I2C_Configuration         sI2CConfig;          /* I2C  module for backlight configuration  */
	} uBacklightCntrl;
} OdmBacklightConfigType;

typedef struct
{
	uint32_t uRefreshRate; /**< DP refresh rate in Q16.16 representation. */
	uint32_t uNumberOfLanes; /**< Number of DP link lanes to use */
	MDP_DP_LinkTrainingType eLinkTraining;        /**< Enable DP link training */
	ODM_bool32 bASSREnable; /**< Enable ASSR */
	ODM_bool32 bEnhancedFrameEnable; /**< Enable Enhanced Frame */
	uint32_t uMaxLinkRate; /**< Maximum acceptable link rate */
	ODM_bool32 bReadDPCD; /**< Flag to read DPCD from panel */
	ODM_bool32 bReadEDID; /**< Flag to read EDID from panel */
	uint32_t uLinkRateInKhz; /**< Desired Link rate in Khz     */
	ODM_bool32 bHPDActiveLow; /**< Indicate if HPD from panel in active low */
	uint32_t uPowerupWaitinMs; /**< Time to wait after panel powering up and before AUX operation.*/
	uint32_t uMaxAuxRetry; /**< Number of retry before AUX operation success.                 */
	uint32_t uLaneSwingLevel; /**< Lane voltage swing level                                      */
	uint32_t uPreemphasisLevel; /**< Lane pre-emphasis level                                       */
	ODM_bool32 bEnableSSCMode; /**< Enable SSC mode                                               */
} OdmDPPanelInfoType;

typedef struct
{
	uint8_t cmd_length;
	uint8_t cmd_data[MIPI_CMDS_MAX_COLUMNS];
}lcm_cmd_data;

#define MIPI_ID_REG_MAX 3
#define MIPI_ID_REG_ADDR_BYTES 2
#define MIPI_ID_REG_DATA_BYTES 8
typedef struct
{
	uint8_t panel_id_reg_addr[MIPI_ID_REG_ADDR_BYTES];
	uint8_t panel_id_reg_data[MIPI_ID_REG_DATA_BYTES];
}panel_id_cmd_data;

typedef struct
{
	char name[STRING_MAX_SIZE];
	OdmMDPActiveTimingType sActiveTiming; /**< Active Timing for video mode panels */
	MDP_DisplayConnectType ePhysConnect; /**< Physical connection of display. */
	MDP_RotateFlipType ePhysPanelOrientation; /**< physical panel orientation */
	uint32_t eColorFormat;
	uint32_t uUnderflowColor; /**< Underrun color */
	uint32_t uPanelId; /**< Panel id */
	uint32_t uDisplayWidth;
	uint32_t uDisplayHeight;
	union
	{
		OdmDSIPanelInfoType sDsi; /**< DSI Video/Command mode configuration */
		//OdmHDMIPanelInfoType sHdmi; /**< HDMI mode configuration */
		OdmDPPanelInfoType sDp; /**< DP mode configuration */
	} uAttrs;
	ODM_MDP_EDID_Configuration sDynamicEDIDConfig; /**< Dynamic EDID Configuration */
	MDP_Panel_FlagsType eDisplayFlags; /**< Miscellaneous display flags (See MDP_Panel_FlagsType). */
	uint32_t uDefaultGPIOState[2][MDP_MAX_GPIO_LIST_ENTRIES];/**< Table of default GPIO states for low-0 and high-1 */

	uint32_t gDSIContorllerMapping_number;
	uint8_t gDSIContorllerMapping[16];
	uint32_t gpDSIInitSequenceBuffer_rows;
	lcm_cmd_data project_panel_on_instance[MIPI_CMDS_MAX_ROWS];
	uint32_t gpDSITermSequenceBuffer_rows;
	lcm_cmd_data project_panel_off_instance[MIPI_CMDS_MAX_ROWS];
	panel_id_cmd_data panel_id_cmd_data_instance[MIPI_ID_REG_MAX];
	//uint8_t *gpDSIDscPpsBuffer;
	//uint8_t *gpI2CInitSequenceBuffer;
	//uint8_t *gpI2CTermSequenceBuffer;
	OdmBacklightConfigType sBacklightConfig; /**< Backlight configuration */
}project_panel_entry;


//IC DATA
/* typedef struct
{
	uint8_t reg_addr;
	uint8_t reg_data;
}ic_reg_data;
typedef struct
{
	char name[STRING_MAX_SIZE];
	uint32_t len;
	ic_reg_data ic_reg_data_instance[REG_ARRAY_MAX_SIZE];
}project_ic_entry; */


//LCM+IC think as one lcm
typedef struct
{
	uint32_t panel_index;
	/* uint32_t ic_index; */
	project_panel_entry project_panel_entry_instance;
	/* project_ic_entry project_ic_entry_instance; */
}project_panel_ic;

typedef struct
{
	uint32_t odm_data_valid_flag_first;
	uint32_t project_panel_ic_entry_size;
	uint32_t current_lcm_number;
	uint32_t default_panel_index;
	uint32_t dynamic_detect_flag;
	project_panel_ic project_panel_ic_entry_instance[LCM_DATA_MAX_SIZE];
	uint32_t odm_data_valid_flag_last;
} project_feature_entry;
/*============================================================================
  FILE:         TsensBsp.c

  OVERVIEW:     Auto-generated TSENS BSP
                * Chip: SDM4xx, version: all
                * Config file: TSENS_Agatti.xlsm, version: local_version
                * Config file format version: 4
                * Generator version: 1.6.0

                Copyright (c) 2020 Qualcomm Technologies, Inc.
                All Rights Reserved.
                Qualcomm Technologies Proprietary and Confidential.
============================================================================*/
/*----------------------------------------------------------------------------
 * Include Files
 * -------------------------------------------------------------------------*/
#include "TsensBsp.h"
#include "msmhwiobase.h"

/*----------------------------------------------------------------------------
 * Preprocessor Definitions and Constants
 * -------------------------------------------------------------------------*/
#define ARRAY_LENGTH(a) (sizeof(a) / sizeof((a)[0]))

/*----------------------------------------------------------------------------
 * Global Data Definitions
 * -------------------------------------------------------------------------*/
static const uint32 gauTbcbReqs0[] =
{
   /* Client 0: APC0_llm */
   0x18,
};

static const TsensControllerCfgType gaTsensControllerCfgs[] =
{
   /* Controller 0 */
   {
      .bPSHoldResetEn        = TRUE,
      .uPeriodActive         = 0,
      .uPeriodSleep          = 64,
      .bAutoAdjustPeriod     = TRUE,
      .uTSControl            = 0x1803c30,
      .uTSConfig             = 0x9,
      .bStandAlone           = FALSE,
      .uSidebandEnMask       = 0x3fe,
      .bPWMEn                = FALSE,
      .pucTsensSROTPhys      = (uint8 *)TSENS0_REG_BASE_PHYS,
      .uTsensSROTSize        = TSENS0_REG_BASE_SIZE,
      .pucTsensTMPhys        = (uint8 *)TSENS0_TM_REG_BASE_PHYS,
      .uTsensTMSize          = TSENS0_TM_REG_BASE_SIZE,
      .pauTbcbReqs           = gauTbcbReqs0,
      .uNumTbcbClients       = ARRAY_LENGTH(gauTbcbReqs0),
      .bWatchdogEn           = TRUE,
      .bWatchdogResetEn      = TRUE,
      .uWatchdogLoadVal      = 9850,
   },
};

static const TsensSensorCfgType gaTsensSensorCfgs[] =
{
   /* Sensor 0 */
   {
      .ucController                = 0,
      .ucChannel                   = 0,
      .ucSensorID                  = 0,
      .ucFuseIdx                   = 0,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 1 */
   {
      .ucController                = 0,
      .ucChannel                   = 1,
      .ucSensorID                  = 1,
      .ucFuseIdx                   = 1,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 2 */
   {
      .ucController                = 0,
      .ucChannel                   = 2,
      .ucSensorID                  = 2,
      .ucFuseIdx                   = 2,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 3 */
   {
      .ucController                = 0,
      .ucChannel                   = 3,
      .ucSensorID                  = 3,
      .ucFuseIdx                   = 3,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 4 */
   {
      .ucController                = 0,
      .ucChannel                   = 4,
      .ucSensorID                  = 4,
      .ucFuseIdx                   = 4,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 5 */
   {
      .ucController                = 0,
      .ucChannel                   = 5,
      .ucSensorID                  = 5,
      .ucFuseIdx                   = 5,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 6 */
   {
      .ucController                = 0,
      .ucChannel                   = 6,
      .ucSensorID                  = 6,
      .ucFuseIdx                   = 6,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 7 */
   {
      .ucController                = 0,
      .ucChannel                   = 7,
      .ucSensorID                  = 7,
      .ucFuseIdx                   = 7,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 8 */
   {
      .ucController                = 0,
      .ucChannel                   = 8,
      .ucSensorID                  = 8,
      .ucFuseIdx                   = 8,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },

   /* Sensor 9 */
   {
      .ucController                = 0,
      .ucChannel                   = 9,
      .ucSensorID                  = 9,
      .ucFuseIdx                   = 9,
      .eCal                        = TSENS_BSP_SENSOR_CAL_NORMAL,
      .nsCalPoint1CodeDefault      = 460,
      .nsCalPoint2CodeDefault      = 739,
      .nsThresholdMinDeciDegC      = TSENS_THRESHOLD_DISABLED,
      .nsThresholdLowerDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdUpperDeciDegC    = TSENS_THRESHOLD_DISABLED,
      .nsThresholdCriticalDeciDegC = TSENS_THRESHOLD_DISABLED,
      .nsThresholdMaxDeciDegC      = 1200,
   },
};

const TsensBspType TsensBsp[] =
{
   {
      .paControllerCfgs    = gaTsensControllerCfgs,
      .uNumControllers     = ARRAY_LENGTH(gaTsensControllerCfgs),
      .paSensorCfgs        = gaTsensSensorCfgs,
      .uNumSensors         = ARRAY_LENGTH(gaTsensSensorCfgs),
      .uSensorConvTime_us  = 30,
      .nCalPoint1DeciDegC  = 300,
      .nCalPoint2DeciDegC  = 1200,
      .uShift              = 10,
   }
};


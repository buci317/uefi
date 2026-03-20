/*============================================================================
  FILE:         VAdcSettings.c

  OVERVIEW:     Settings for VADC.

  DEPENDENCIES: None

                Copyright (c) 2017-2020 Qualcomm Technologies, Inc.
                All Rights Reserved.
                Qualcomm Technologies Proprietary and Confidential.
============================================================================*/
/*============================================================================
  EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.  Please
  use ISO format for dates.

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Settings/ADC/loader/VAdcSettings.c#2 $

  when        who  what, where, why
  ----------  ---  -----------------------------------------------------------
  2020-24-02   ms  Agatti BU Changes
  2017-11-10  jjo  Initial revision.

============================================================================*/
/*----------------------------------------------------------------------------
 * Include Files
 * -------------------------------------------------------------------------*/
#include "VAdcBsp.h"
#include "AdcInputs.h"

#include "odm_features.h"

/*----------------------------------------------------------------------------
 * Preprocessor Definitions and Constants
 * -------------------------------------------------------------------------*/
#define ARRAY_LENGTH(a) (sizeof(a) / sizeof((a)[0]))

/*----------------------------------------------------------------------------
 * Type Declarations
 * -------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
 * Static Function Declarations
 * -------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
 * Global Data Definitions
 * -------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
 * Static Variable Definitions
 * -------------------------------------------------------------------------*/
/*
 * System Thermistor Table
 *
 * The first column in the table is thermistor resistance R_T in ohms
 * and the second column is the temperature in degrees C.
 *
 *               VDD ___
 *                      |
 *                      >
 *                P_PU  <
 *                      >
 *                      |
 *                      |
 *                      |- - - V_T
 *                      |
 *                      >
 *                R_T   <   100 kOhms (NTCG104EF104FB)
 *                      >
 *                      |
 *                      |
 *                     Gnd
 *
 */
static const AdcMapPtInt32toInt32Type adcMap_NTCG104EF104FB[] =
{
   { 4251000, -40 },
   { 3004900, -35 },
   { 2148900, -30 },
   { 1553800, -25 },
   { 1135300, -20 },
   {  837800, -15 },
   {  624100, -10 },
   {  469100, -5 },
   {  355600, 0 },
   {  271800, 5 },
   {  209400, 10 },
   {  162500, 15 },
   {  127000, 20 },
   {  100000, 25 },
   {   79200, 30 },
   {   63200, 35 },
   {   50700, 40 },
   {   40900, 45 },
   {   33200, 50 },
   {   27100, 55 },
   {   22200, 60 },
   {   18300, 65 },
   {   15200, 70 },
   {   12600, 75 },
   {   10600, 80 },
   {    8890, 85 },
   {    7500, 90 },
   {    6360, 95 },
   {    5410, 100 },
   {    4620, 105 },
   {    3970, 110 },
   {    3420, 115 },
   {    2950, 120 },
   {    2560, 125 }
};

#if defined(ODM_PROJECT_SLM550) || defined(ODM_PROJECT_MC598)
static const AdcMapPtInt32toInt32Type adcMap_youboxun_10k[] =
{
   { 235830, -40 },
   { 173950, -35 },
   { 129920, -30 },
   { 98180, -25 },
   { 75020, -20 },
   { 57930, -15 },
   { 45170, -10 },
   { 35550, -5 },
   { 28220, 0 },
   { 22590, 5 },
   { 18230, 10 },
   { 14820, 15 },
   { 12130, 20 },
   { 10000, 25 },
   { 8290, 30 },
   { 6920, 35 },
   { 5810, 40 },
   { 4900, 45 },
   { 4160, 50 },
   { 3550, 55 },
   { 3040, 60 },
   { 2620, 65 },
   { 2260, 70 },
   { 1960, 75 },
   { 1710, 80 },
   { 1500, 85 },
   { 1310, 90 },
   { 1160, 95 },
   { 1020, 100 }
};
#endif

const AdcIntTableType gVAdcSysThermTable =
{
   .pTable  = adcMap_NTCG104EF104FB,
   .uLength = ARRAY_LENGTH(adcMap_NTCG104EF104FB),
};

#if defined(ODM_PROJECT_SLM550) || defined(ODM_PROJECT_MC598)
const AdcIntTableType gVAdcBatThermTable =
{
   .pTable  = adcMap_youboxun_10k,
   .uLength = ARRAY_LENGTH(adcMap_youboxun_10k),
};
#endif
/*----------------------------------------------------------------------------
 * PMI455 Settings
 * -------------------------------------------------------------------------*/
/*
 * VAdc channel configuration.
 */
const VAdcChannelConfigType gVAdcChannelsPMI455[] =
{
   /* VPH_PWR (VPH_PWR pin) */
   {
      .pszName                   = ADC_INPUT_VPH_PWR,
      .uAdcHardwareChannel       = 0x83,
      .eSettlingDelay            = VADC_SETTLING_DELAY_0_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_ABSOLUTE,
      .scalingFactor             = {1, 3},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_TO_MILLIVOLTS,
      .uPullUp                   = 0,
      .pIntTable                 = NULL,
   },

   /* BATT_THERM (default 100K) (BAT_THERM pin) */
   {
      .pszName                   = ADC_INPUT_BATT_THERM,
      .uAdcHardwareChannel       = 0x4a,
      .eSettlingDelay            = VADC_SETTLING_DELAY_100_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_RATIOMETRIC,
      .scalingFactor             = {1, 1},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_THERMISTOR,
      .uPullUp                   = 100000,
      .pIntTable                 = &gVAdcSysThermTable,
   },

   /* BATT_ID_OHMS (BAT_ID pin) */
   {
      .pszName                   = ADC_INPUT_BATT_ID_OHMS,
      .uAdcHardwareChannel       = 0x4b,
      .eSettlingDelay            = VADC_SETTLING_DELAY_100_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_RATIOMETRIC,
      .scalingFactor             = {1, 1},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_RESISTOR_DIVIDER,
      .uPullUp                   = 100000,
      .pIntTable                 = NULL,
   },

   /* BATT_THERM_PU_30K (BAT_THERM pin) */
   {
      .pszName                   = ADC_INPUT_BATT_THERM_PU_30K,
      .uAdcHardwareChannel       = 0x2a,
      .eSettlingDelay            = VADC_SETTLING_DELAY_100_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_RATIOMETRIC,
      .scalingFactor             = {1, 1},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_THERMISTOR,
      .uPullUp                   = 30000,
#if defined(ODM_PROJECT_SLM550) || defined(ODM_PROJECT_MC598)
      .pIntTable                 = &gVAdcBatThermTable,
#else
      .pIntTable                 = &gVAdcSysThermTable,
#endif
   },

   /* BATT_ID_OHMS_PU_30K (BAT_ID pin) */
   {
      .pszName                   = ADC_INPUT_BATT_ID_OHMS_PU_30K,
      .uAdcHardwareChannel       = 0x2b,
      .eSettlingDelay            = VADC_SETTLING_DELAY_100_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_RATIOMETRIC,
      .scalingFactor             = {1, 1},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_RESISTOR_DIVIDER,
      .uPullUp                   = 30000,
      .pIntTable                 = NULL,
   },

   /* BATT_THERM_PU_400K (BAT_THERM pin) */
   {
      .pszName                   = ADC_INPUT_BATT_THERM_PU_400K,
      .uAdcHardwareChannel       = 0x6a,
      .eSettlingDelay            = VADC_SETTLING_DELAY_100_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_RATIOMETRIC,
      .scalingFactor             = {1, 1},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_THERMISTOR,
      .uPullUp                   = 400000,
      .pIntTable                 = &gVAdcSysThermTable,
   },

   /* BATT_ID_OHMS_PU_400K (BAT_ID pin) */
   {
      .pszName                   = ADC_INPUT_BATT_ID_OHMS_PU_400K,
      .uAdcHardwareChannel       = 0x6b,
      .eSettlingDelay            = VADC_SETTLING_DELAY_100_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_RATIOMETRIC,
      .scalingFactor             = {1, 1},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_RESISTOR_DIVIDER,
      .uPullUp                   = 400000,
      .pIntTable                 = NULL,
   },

   /* VBATT (VBATT_SNS pin) */
   {
      .pszName                   = ADC_INPUT_VBATT,
      .uAdcHardwareChannel       = 0x84,
      .eSettlingDelay            = VADC_SETTLING_DELAY_0_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_ABSOLUTE,
      .scalingFactor             = {1, 3},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_TO_MILLIVOLTS,
      .uPullUp                   = 0,
      .pIntTable                 = NULL,
   },

   /* USB_IN (USB_IN pin) */
   {
      .pszName                   = ADC_INPUT_USB_IN,
      .uAdcHardwareChannel       = 0x8,
      .eSettlingDelay            = VADC_SETTLING_DELAY_0_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_ABSOLUTE,
      .scalingFactor             = {1, 16},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_TO_MILLIVOLTS,
      .uPullUp                   = 0,
      .pIntTable                 = NULL,
   },

   /* PMIC_TEMP2 (internal sensor) */
   {
      .pszName                   = ADC_INPUT_PMIC_TEMP2,
      .uAdcHardwareChannel       = 0x6,
      .eSettlingDelay            = VADC_SETTLING_DELAY_0_US,
      .eAverageMode              = VADC_AVERAGE_1_SAMPLE,
      .eDecimationRatio          = VADC_DECIMATION_RATIO_1024,
      .eCalMethod                = VADC_CAL_METHOD_ABSOLUTE,
      .scalingFactor             = {1, 1},  /* {num, den} */
      .eScalingMethod            = VADC_SCALE_DIE_TEMP_TO_MILLIDEGREES,
      .uPullUp                   = 0,
      .pIntTable                 = NULL,
   },

};

const uint32 guNumVAdcChannelsPMI455 = ARRAY_LENGTH(gVAdcChannelsPMI455);

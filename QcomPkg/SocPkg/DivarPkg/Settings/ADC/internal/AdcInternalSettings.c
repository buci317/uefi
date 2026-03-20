/*============================================================================
  FILE:         AdcInternalSettings.c

  OVERVIEW:     Internal settings for ADC.

  DEPENDENCIES: None

                Copyright (c) 2017-2018 Qualcomm Technologies, Inc.
                All Rights Reserved.
                Qualcomm Technologies Confidential and Proprietary.
============================================================================*/
/*============================================================================
  EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.  Please
  use ISO format for dates.

  when        who  what, where, why
  ----------  ---  -----------------------------------------------------------
  2017-11-16  jjo  Initial version.

============================================================================*/
/*----------------------------------------------------------------------------
 * Include Files
 * -------------------------------------------------------------------------*/
#include "AdcBsp.h"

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
 * 6225_PM6250_PM7xxxB
 */
static const AdcPhysicalDeviceType adcPhysicalDevices_6225_PM6250_PM7xxxB[] =
{
   {
      .pszDevName = "/vadc/pm6250",
   },

#ifndef ODM_SLM927_RF_HW_VER
//   {
//      .pszDevName = "/vadc/pm7xxxB",
//   },
#endif
};

const AdcBspType AdcBsp_6225_PM6250_PM7xxxB[] =
{
   {
      .paAdcPhysicalDevices = adcPhysicalDevices_6225_PM6250_PM7xxxB,
      .uNumDevices          = ARRAY_LENGTH(adcPhysicalDevices_6225_PM6250_PM7xxxB)
   }
};


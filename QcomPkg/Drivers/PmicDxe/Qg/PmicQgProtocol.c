/*! @file PmicQgProtocol.c
 *
 *  PMIC-QG MODULE RELATED DECLARATION
 *  This file contains functions and variable declarations to support
 *  the PMIC QG module.
 *
 *  Copyright (c) 2018 Qualcomm Technologies, Inc.  All Rights Reserved.
 *  Qualcomm Technologies Proprietary and Confidential.
 */

/*===========================================================================

                        EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.


when       who    what, where, why
--------   ---    ---------------------------------------------------------- 
07/24/18   pbitra  New File
===========================================================================*/

/*===========================================================================

                     INCLUDE FILES FOR MODULE

===========================================================================*/
/**
  EFI interfaces
 */
#include <Protocol/EFIPmicQg.h>

/**
  PMIC common interface file
 */
#include "PmicQg.h"

/*===========================================================================
                  EXTERNAL FUNCTION DECLARATIONS
===========================================================================*/
/**
  PMIC QG UEFI Protocol implementation
 */
EFI_QCOM_PMIC_QG_PROTOCOL PmicQgProtocolImplementation =
{
  PMIC_FG_REVISION,
  EFI_PmicQgInit,
  EFI_PmicQgGetBatteryStatus,
  EFI_PmicQgExit,  
  EFI_PmicQgDumpPeripheral,
  EFI_PmicQgGetPmicInfo,
};



/**
  @file  EFIQcomMpmTimer.h
  @brief MpmTimer Protocol for Qcom UEFI.
*/

/*=============================================================================
  Copyright (c) 2019 Qualcomm Technologies, Incorporated.
  All rights reserved.
  Qualcomm Technologies, Confidential and Proprietary.
=============================================================================*/

/*=============================================================================
                              EDIT HISTORY


 when       who     what, where, why
 --------   ---     -----------------------------------------------------------
 04/05/19   am      Created.

=============================================================================*/
#ifndef __EFIQCOMMPMTIMER_H__
#define __EFIQCOMMPMTIMER_H__

/*===========================================================================
  INCLUDE FILES
===========================================================================*/
#include <Base.h>

/*===========================================================================
  MACRO DECLARATIONS
===========================================================================*/

/*
 *   Document the version changes here
 *   V 1.0
 *      Initial version
 *
 * */
#define EFI_QCOM_MPMTIMER_INITIAL_VERSION 0x0000000000010000

/*  Qcom specific MpmTimer Protocol GUID definition */
#define EFI_QCOM_MPMTIMER_PROTOCOL_GUID \
   { 0xd1c12a7e, 0xd067, 0x4ca1, { 0xa8, 0xbe, 0xd4, 0x78, 0x72, 0xb2, 0x15, 0x4c } }

/*===========================================================================
  TYPE DEFINITIONS
===========================================================================*/


/**
  Get MpmTimer Counter

  @param  none

  @retval MpmTimer Tick value
  
**/
typedef
UINT64
(EFIAPI *EFI_MPMTIMER_GETCOUNTER)(VOID);

/**
  Get MpmTimer Clock Frequency in Hz

  @param  none

  @retval MpmTimer frequency in Hz
  
**/
typedef
UINT64
(EFIAPI *EFI_MPMTIMER_GETFREQUENCYINHZ)(VOID);


/** 
  QCOM MpmTimer Protocol  
  */
typedef struct _EFI_QCOM_MPMTIMER_PROTOCOL_
{
  UINT64                                Version;
  EFI_MPMTIMER_GETCOUNTER               GetCounter;
  EFI_MPMTIMER_GETFREQUENCYINHZ         GetFrequencyinHz;
} EFI_QCOM_MPMTIMER_PROTOCOL; 

#endif  /* __EFIQCOMMPMTIMER_H__ */


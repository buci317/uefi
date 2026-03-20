/*===============================================================================
  Copyright (c) 2019 Qualcomm Technologies, Inc.  All Rights Reserved.

  FILE:         QcomMpmTimerDxe.c
  DESCRIPTION:

  REVISION HISTORY
  when       who         what, where, why
  --------   ---         --------------------------------------------------------
  04/05/19   am          initial version

================================================================================*/

#include <Protocol/EFIQcomMpmTimer.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/PcdLib.h>
#include <Library/QcomLib.h>
#include <Library/UefiLib.h>
#include <Library/QcomBaseLib.h>

#define HWIO_IN_32(x) (*((volatile UINT32*)(x)))
#define HWIO_IN_64(x) (*((volatile UINT64*)(x)))
#define READ_TIMER_COUNTER(x) HWIO_IN_32(x)

/* Per SWI, timer will overflow after 2^31-1 = 2147483647 */
#define LOG_MAX_COUNT_VAL  2147483647
#define COUNTER_OVERFLOW   0xFFFFFFFF
#define RETRY_COUNT        1000

/*
Clock frequency is 32.768 KHz
*/
#define MPM_TIMER_FREQUENCY_IN_HZ   32768

/********************************************************************************
 *    Public protocol functions
 ********************************************************************************/
STATIC
UINT64
QcomMpmTimerGetCounter (VOID)
{
  volatile UINT64 curr_count;
  volatile UINT64 last_count;
  volatile UINT64 retry_count;

  retry_count = RETRY_COUNT;

  /*Grab current time count*/
  curr_count = READ_TIMER_COUNTER((UINTN)FixedPcdGet32(PcdTimeTickClkAddress));

  /*Keep grabbing the time until a stable count is given*/
  do
  {
    last_count = curr_count;
    curr_count = READ_TIMER_COUNTER((UINTN)FixedPcdGet32(PcdTimeTickClkAddress));

    retry_count--;
    if (retry_count == 0)
      return curr_count;

  } while (curr_count != last_count);

  if(curr_count < LOG_MAX_COUNT_VAL)
  {
    return curr_count;
  }
  else
    return COUNTER_OVERFLOW;
}

STATIC
UINT64
QcomMpmTimerGetFrequencyinHz (VOID)
{
  return MPM_TIMER_FREQUENCY_IN_HZ;
}

/**
  Qcom MpmTimer protocol definition
**/

STATIC EFI_QCOM_MPMTIMER_PROTOCOL QcomMpmTimerProtocol =
{
 .Version                = EFI_QCOM_MPMTIMER_INITIAL_VERSION,
 .GetCounter             = QcomMpmTimerGetCounter,
 .GetFrequencyinHz       = QcomMpmTimerGetFrequencyinHz,
};


/**
  The Entry Point for QcomMpmTimer module.

  @param[in] ImageHandle    The firmware allocated handle for the EFI image.
  @param[in] SystemTable    A pointer to the EFI System Table.

  @retval EFI_SUCCESS       The entry point is executed successfully.
  @retval other             Some error occurred when executing this entry point.

**/

EFI_STATUS EFIAPI
MpmTimerDxeEntry
(
  IN EFI_HANDLE ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
)
{
  EFI_HANDLE         Handle = NULL;
  EFI_STATUS         Status;

  Status = gBS->InstallProtocolInterface (&Handle,
                                           &gEfiQcomMpmTimerProtocolGuid,
                                           EFI_NATIVE_INTERFACE,
                                           (VOID **)&QcomMpmTimerProtocol
                                           );
  if (EFI_ERROR (Status))
    DEBUG((EFI_D_ERROR, "MpmTimerDxe protocol install error, Status = %d\n", Status));
  
  return Status;
}


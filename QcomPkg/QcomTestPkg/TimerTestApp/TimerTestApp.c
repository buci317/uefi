/** @file TimerTestApp.c
   
  Tests for Timer and Stall

Copyright (c) 2011-2012, 2015,2018 - 2019 Qualcomm Technologies Inc. All rights reserved.
Copyright (c) 2006 - 2016, Intel Corporation. All rights reserved.<BR>
This program and the accompanying materials 
are licensed and made available under the terms and conditions of the BSD License         
which accompanies this distribution.  The full text of the license may be found at        
http://opensource.org/licenses/bsd-license.php                                            
THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,                     
WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED. 
  
**/

/*=============================================================================
                              EDIT HISTORY


 when       who     what, where, why
 --------   ---     -----------------------------------------------------------
 04/08/19   am      Using Mpm timer as the reference timer
 07/13/15   al      Changing TPL_NOTIFY to TPL_CALLBACK
 06/27/12   pbi     Updated for timetick changes
 07/30/11   sy      Adding TestInterface Library
 03/10/11   EBR     Created test for Timer and Stall

=============================================================================*/

#include <Uefi.h>
#include <Library/PcdLib.h>
#include <Library/UefiLib.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/TestInterface.h>
#include <Library/QcomUtilsLib.h>
#include <Protocol/EFIQcomMpmTimer.h>

#define COUNTER_OVERFLOW   0xFFFFFFFF
/**
Used to handle the 1 second event test
*/
EFI_EVENT TimerEvent;

/**
  Converts the timeticks passed into useconds. 
   
  @param[in] tick_start Starting Tick 
  @param[in] tick_end   Ending Tick 
  @param[in] FreqinHz   Frequency in Hz 
   
  @return Time passed between the two ticks in useconds 
**/
UINT64
EFIAPI microseconds_passed (UINT64 tick_start, UINT64 tick_end, UINT64 FreqinHz)
{
  UINT64 uSeconds;
  uSeconds = tick_end - tick_start;
  uSeconds = MultU64x32 (uSeconds, 1000000);
  uSeconds = DivU64x32 (uSeconds, FreqinHz);
  return uSeconds;
}

/**
  The user Entry Point for Application. The user code starts with this function
  as the real entry point for the application.

  @param[in] ImageHandle    The firmware allocated handle for the EFI image.  
  @param[in] SystemTable    A pointer to the EFI System Table.
  
  @retval EFI_SUCCESS       The entry point is executed successfully.
  @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
TimerTestMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  UINTN                       EventIndex;
  EFI_STATUS                  Status;
  EFI_QCOM_MPMTIMER_PROTOCOL *pQcomMpmTimerProtocol = NULL;
  UINT64                      microseconds_taken;
  UINT64                      deviation;
  UINT64                      MpmTimerStartTick = 0;
  UINT64                      MpmTimerEndTick = 0;
  UINT64                      MpmTimerFreqinHz = 0;
  CHAR8                       *AppName = "FV1:\\QcomMpmTimerDxe";
  UINTN                       Argc = 1;

  TEST_START("TimerTest");

  // Locate the MpmTimer protocol
  Status = gBS->LocateProtocol (&gEfiQcomMpmTimerProtocolGuid,
                                NULL,
                                (VOID **) &pQcomMpmTimerProtocol);
  if (EFI_ERROR (Status))
  {
    // Launch the MpmTimer Dxe from Main FV
    Status = LaunchApp(Argc, &AppName);
    if (EFI_ERROR (Status))
    {
      DEBUG((EFI_D_ERROR, "LaunchApp error, Status: %r\n", Status));
      TestStatus("TimerTest",Status);
      TEST_STOP("TimerTest");
      return Status;
    }

    Status = gBS->LocateProtocol (&gEfiQcomMpmTimerProtocolGuid,
                                NULL,
                                (VOID **) &pQcomMpmTimerProtocol);
    if (EFI_ERROR (Status))
    {
      DEBUG((EFI_D_ERROR, "MpmTimerProtocol error, Status: %r\n", Status));
      TestStatus("TimerTest",Status);
      TEST_STOP("TimerTest");
      return Status;
    }
  }

  //
  // Create the timer event to implement a timer
  //
  Status = gBS->CreateEvent (
                  EVT_TIMER,
                  TPL_CALLBACK,
                  NULL,
                  NULL,
                  &TimerEvent
                  );
  if(EFI_ERROR (Status)) {
    TestStatus("TimerTest",Status);
    TEST_STOP("TimerTest");
    return Status;
  }

  // Retrieve the Mpm timer frequency in Hz
  MpmTimerFreqinHz = pQcomMpmTimerProtocol->GetFrequencyinHz();

  AsciiPrint("Registering Timer Event: 100 ms relative timer\n");
  AsciiPrint("Waiting for 100 ms\n");

  gBS->SetTimer(TimerEvent, TimerRelative, 1000000);
  MpmTimerStartTick = pQcomMpmTimerProtocol->GetCounter();
  gBS->WaitForEvent(1, &TimerEvent, &EventIndex);
  MpmTimerEndTick = pQcomMpmTimerProtocol->GetCounter();
  
  AsciiPrint("100 ms timer event signaled\n");
  
  if ((MpmTimerStartTick == COUNTER_OVERFLOW || MpmTimerEndTick == COUNTER_OVERFLOW) ||\
      (MpmTimerStartTick == 0 || MpmTimerEndTick == 0))
  {
    DEBUG((EFI_D_ERROR, "MpmTimerProtocol counter overflow or returned zero"));
    Status = EFI_UNSUPPORTED;
    TestStatus("TimerTest",Status);
    TEST_STOP("TimerTest");
    return Status;
  }
  
  microseconds_taken = microseconds_passed (MpmTimerStartTick, MpmTimerEndTick, MpmTimerFreqinHz);
  deviation = microseconds_taken - 100000;
  
  AsciiPrint("Deviation from 100 ms was (in usec): %d\n", (UINT32)deviation);

  // Test Stall
  AsciiPrint("Stalling for 100 ms\n");
  
  MpmTimerStartTick = pQcomMpmTimerProtocol->GetCounter();
  gBS->Stall(100000);
  MpmTimerEndTick = pQcomMpmTimerProtocol->GetCounter();
  
  AsciiPrint("100 ms stall complete\n");
  
  if ((MpmTimerStartTick == COUNTER_OVERFLOW || MpmTimerEndTick == COUNTER_OVERFLOW) ||\
      (MpmTimerStartTick == 0 || MpmTimerEndTick == 0))
  {
    DEBUG((EFI_D_ERROR, "MpmTimerProtocol counter overflow or returned zero"));
    Status = EFI_UNSUPPORTED;
    TestStatus("TimerTest",Status);
    TEST_STOP("TimerTest");
    return Status;
  }
  
  microseconds_taken = microseconds_passed (MpmTimerStartTick, MpmTimerEndTick, MpmTimerFreqinHz);
  deviation = microseconds_taken - 100000;
  
  AsciiPrint("Deviation from 100 ms was (in usec): %d\n", (UINT32)deviation);

  TestStatus("TimerTest",Status);
  TEST_STOP("TimerTest");
  
  return Status;
}

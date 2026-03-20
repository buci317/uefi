/** @file CprhDxe.c

  This file implements CPRH EFI protocol interface.

  Copyright (c) 2017-2018, Qualcomm Technologies, Inc. All rights 
  reserved. 

**/

/*=========================================================================
      Include Files
==========================================================================*/

#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/EFIDALSYSProtocol.h>
#include <Protocol/EFIDisplayPwr.h>
#include <Library/BaseMemoryLib.h>
#include <Library/QcomLib.h>
#include <Library/QcomBaseLib.h>
#include <Library/CPR.h>

/*=========================================================================
      Globals and prototypes
==========================================================================*/
/* Interface for Display Protocol status access */
EFI_DISPLAY_POWER_PROTOCOL *dispPwrProto    = NULL;
VOID *DisplayPowerNotificationToken         = NULL;
EFI_EVENT DisplayPowerNotificationEvent     = (EFI_EVENT)NULL;
EFI_DISPLAY_POWER_STATE ePowerState         = EfiDisplayPowerStateOff;    

VOID
DisplayPowerInstalledNotification(
    IN EFI_EVENT   Event,
    IN VOID        *Context
    )
{
    EFI_STATUS              Status;

    Status = gBS->LocateProtocol(&gEfiDisplayPowerStateProtocolGuid,
                                  NULL,
                                  (VOID**) &dispPwrProto);
    ASSERT_EFI_ERROR(Status);

    Status = dispPwrProto->GetDisplayPowerState(NULL, &ePowerState);
}

/**
 * Entry point for the CPR DXE driver.
 */
EFI_STATUS
EFIAPI
CPRDxeEntryPoint(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    DALSYS_InitMod(NULL);

    Status = gBS->LocateProtocol(&gEfiDisplayPowerStateProtocolGuid,
                                  NULL,
                                  (VOID**) &dispPwrProto);
    if (EFI_ERROR(Status))
    {
        Status = gBS->CreateEvent(EVT_NOTIFY_SIGNAL, TPL_CALLBACK,
                                DisplayPowerInstalledNotification,
                                NULL, &DisplayPowerNotificationEvent);
        ASSERT_EFI_ERROR (Status);

        Status = gBS->RegisterProtocolNotify(&gEfiDisplayPowerStateProtocolGuid,
                                    DisplayPowerNotificationEvent,
                                    (VOID *)&DisplayPowerNotificationToken);
        ASSERT_EFI_ERROR (Status);
    }
    else
    {
        Status = dispPwrProto->GetDisplayPowerState(NULL, &ePowerState);

        //Initialize CPR
        cpr_init();
    }

    return Status;
}

/** @file MinidumpTADxe.c
   
  Implementation for Minidump TA Loading.

#  Copyright (c) 2020 Qualcomm Technologies, Inc.  All Rights Reserved.
#  Qualcomm Technologies Proprietary and Confidential.
**/

#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiCfgLib.h>
#include <Protocol/EFIVariableServices.h>
#include <Protocol/EFIDebug.h>
#include <Protocol/EFIScm.h>
#include <Library/MinidumpTALib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

EFI_STATUS
EFIAPI
MinidumpTADxeInitialize (
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
  )
{
  EFI_STATUS Status = EFI_SUCCESS;
  BOOLEAN EnableMinidumpTALoadVar = FALSE;
  UINTN VarSize = sizeof (EnableMinidumpTALoadVar);
  BOOLEAN EnableMinidumpTALoad = FALSE;

  /* if the variable EnableMinidumpTALoadVar exists, do what the variable tells.
       assume variabledxe is loaded already */
    Status = gRT->GetVariable (L"MinidumpTALoad", &gQcomTokenSpaceGuid,
                               NULL, &VarSize, (UINT8*)&EnableMinidumpTALoadVar);

    if (EFI_ERROR(Status) || (!EnableMinidumpTALoadVar))
    {
      DEBUG((EFI_D_ERROR, "MinidumpTADxe: Minidump TA loading not enabled.\n"));
	  return EFI_LOAD_ERROR;
    }
	if (Status == EFI_SUCCESS)
    {
      if (EnableMinidumpTALoadVar)
	  {
        EnableMinidumpTALoad = TRUE;
		DEBUG((EFI_D_ERROR, "MinidumpTADxe: Minidump TA loading enabled.\n"));
	  }
	  else
		  DEBUG((EFI_D_ERROR, "MinidumpTADxe: Minidump TA loading disabled.\n"));
     // break;
    }
	
  /* Check if Minidump TA loading enabled */
  /*Status = GetConfigValue ("MinidumpTALoadingCfg", &MinidumpTALoadingCfg);
  if ((EFI_ERROR(Status)) || (MinidumpTALoadingCfg == 0))
  {
    DEBUG((EFI_D_ERROR, "MinidumpTADxe: Minidump TA loading not enabled.\n"));
    return EFI_LOAD_ERROR;
  }*/
  
  /* Load and initialize the MinidumpTALoad */
  if (EnableMinidumpTALoad)
  {
	  Status = MinidumpTALoad();
	  if (EFI_ERROR(Status))
	  {
		DEBUG((EFI_D_ERROR, "MinidumpTADxe: Minidump TA loading failed.\n"));
		return Status;
	  }
  }
  return Status;
}

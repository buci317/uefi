#include "Uefi.h"
#include <Library/BdsTargetLib.h>

EFI_STATUS OverrideAblLoadAddr(UINTN *Addr)
{
  if (Addr == NULL)
    return EFI_INVALID_PARAMETER;

  *Addr = 0x5FA00000;
  // *Addr = 0x9F800000;
  return EFI_SUCCESS;
}

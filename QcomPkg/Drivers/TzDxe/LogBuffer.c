/** @file  

               LogBuffer.c

GENERAL DESCRIPTION
  This library sets up log buffer and display the content in log buffer

	
  Copyright (c) 2018 Copyright Qualcomm Technologies, Inc.  All Rights Reserved.
  Qualcomm Technologies Proprietary and Confidential.

*/

/*===========================================================================
                             EDIT HISTORY
  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.



 when       who      what, where, why
 --------   ---      ----------------------------------------------------------
 02/08/18   shl      Initial version

===========================================================================*/

#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UncachedMemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/EFIScm.h>
#include <Include/scm_qsee_interface.h>
#include <Library/SerialPortLib.h>
#include "LogBuffer.h"
#include "QcomLib.h"

/*===========================================================================

                     DEFINITIONS AND CONSTANTS

===========================================================================*/

UINT64 *log_buffer = NULL;

EFI_STATUS QseeRegisterLogBuffer()
{
  QCOM_SCM_PROTOCOL           *QcomScmProtocol   = NULL;
  qsee_register_log_buffer_t *qsee_syscallp;
  UINT32 app_id = 0;
  EFI_STATUS              Status;
  UINT64 *log = NULL;

  Status = gBS->LocateProtocol (&gQcomScmProtocolGuid, NULL, (VOID**)&QcomScmProtocol);
  if (Status != EFI_SUCCESS)
  {
    return Status;
  }

  qsee_syscallp= (qsee_register_log_buffer_t*)AllocatePool(sizeof(qsee_register_log_buffer_t));
  if (NULL == qsee_syscallp)
  {
     DEBUG((EFI_D_WARN, "Failed to allocate memory:(size=%d)\n", sizeof(qsee_register_log_buffer_t)));
     return EFI_OUT_OF_RESOURCES;
  }

  log = (UINT64 *)UncachedAllocatePool(QSEE_LOG_BUF_SIZE);
  if (NULL == log)
  {
     Status =  EFI_OUT_OF_RESOURCES;
     DEBUG ((EFI_D_WARN, "Failed to allocate uncached memory:(size=%d)\n", QSEE_LOG_BUF_SIZE));
     goto Exit;
  }

  SetMem(qsee_syscallp, sizeof(qsee_register_log_buffer_t), 0x0);
  qsee_syscallp->log_buffer_addr = (UINT32)log;
  qsee_syscallp->log_buffer_size = (UINT32)QSEE_LOG_BUF_SIZE;

  Status = QcomScmProtocol->ScmSendCommand(QcomScmProtocol,
                                           APP_REGISTER_LOG_BUF_COMMAND,
                                           &(app_id),
                                           qsee_syscallp,
                                           sizeof(qsee_register_log_buffer_t),
                                           NULL,
                                           0);

  if (Status != EFI_SUCCESS) 
  {
      DEBUG((EFI_D_WARN, "Failed to send register log buffer commnd: %d\n", Status));
      goto Exit;
  }

  log_buffer = log;
  Status = EFI_SUCCESS;

Exit:
  if(log)
    UncachedSafeFreePool(log);
  FreePool(qsee_syscallp);
  return Status;
}


EFI_STATUS DisplayQseeLog(UINT32 startOffset, UINT32 endOffset)
{
  EFI_STATUS   ret = EFI_SUCCESS;
  UINT32       MaxBufSize = 0;
  UINT32       LogBufSize = 0;
  UINT32       LogBufFirstHalf = 0;
  void        *pLogBuf = NULL;
  tzdbg_log_t *log = (tzdbg_log_t *)log_buffer;

  MaxBufSize = QSEE_LOG_BUF_SIZE - sizeof(struct tzdbg_log_pos_t);
  if (startOffset < endOffset)
  {
    LogBufSize = endOffset - startOffset;
    pLogBuf = AllocatePool(LogBufSize);
    if (NULL == pLogBuf)
    {
      ret = EFI_DEVICE_ERROR;
      DEBUG ((EFI_D_ERROR, "Failed to alloc buffer to print TZ Log:%u\n", LogBufSize));
      goto Exit;
    }
    SetMem(pLogBuf, LogBufSize, 0);
    CopyMem(pLogBuf, (void *)(log->log_buf + startOffset), LogBufSize);
  }
  else if ( endOffset < startOffset)
  {
    LogBufSize =  MaxBufSize - (startOffset - endOffset);
    LogBufFirstHalf = MaxBufSize - startOffset;
    pLogBuf = AllocatePool(LogBufSize);
    if (NULL == pLogBuf)
    {
      ret = EFI_DEVICE_ERROR;
      DEBUG ((EFI_D_ERROR, "Failed to alloc buffer to print TZ Log:%u\n", LogBufSize));
      goto Exit;
    }
    SetMem(pLogBuf, LogBufSize, 0);
    CopyMem(pLogBuf, (void *)(log->log_buf + startOffset), LogBufFirstHalf);
    CopyMem((void *)(pLogBuf+ LogBufFirstHalf), log->log_buf, endOffset);
  }
  else //endOffset == startOffset (no log is updated)
  {
    ret = EFI_SUCCESS;
    goto Exit;
  }

  SerialPortWrite((UINT8 *)pLogBuf, (UINTN)(LogBufSize));
  FreePool(pLogBuf);
Exit:
  return ret;
}


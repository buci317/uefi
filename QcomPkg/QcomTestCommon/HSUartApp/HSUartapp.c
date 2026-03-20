/** @file HSUartapp.c

  HSUART Application

             Copyright (c) 2021 Qualcomm Technologies Incorporated.
                              All Rights Reserved.
                     Qualcomm Confidential and Proprietary

**/

/*=============================================================================
                              EDIT HISTORY


 when       who     what, where, why
 --------   ---     -----------------------------------------------------------
 11/26/20   PCR     Created

=============================================================================*/
#include "HSUartapp.h"
#include <Protocol/EFIHSUart.h>


/* HSUART Transfer Context */
#define TRANSFER_DIRECTION_READ  1
#define TRANSFER_DIRECTION_WRITE 0

#define DATA_SIZE 256

static UINT8 wbuf[DATA_SIZE];
static UINT8 rbuf[DATA_SIZE];

/* Command Line Types */
 typedef enum
{

  TRANSFER_DIRECTION,
  LOOP_COUNT,
  CMD_INVALID,
} command_option;

/* Command Parameters */
typedef struct
{
  UINT16 transfer_length;
  UINT16 loop_count;
  UINT32 transfer_direction;
} slave_context;

static slave_context sctxt;

slave_context *get_slave_context (UINTN argc, CHAR8 **argv);
VOID hsuart_test_hex_stream_to_buf (UINT8 *buffer, const CHAR8 *stream, UINT16 *length);
VOID hsuart_test_hex_dump (IN UINT8 *buffer, IN UINT32 length);

static void hsuart_test_cmd_help (void)
{
  /* EFI_D_ERROR will print always */

  DEBUG((EFI_D_ERROR,"\nhsuarttest v1.0\n"));

  DEBUG((EFI_D_ERROR,"Copyright (c) 2020 Qualcomm Technologies, Inc.\n"));
  DEBUG((EFI_D_ERROR,"             All Rights Reserved.\n"));
  DEBUG((EFI_D_ERROR,"     Qualcomm Confidential and Proprietary\n"));

  DEBUG((EFI_D_ERROR,"\nUsage:\n"));
  DEBUG((EFI_D_ERROR,"  start hsuarttest.efi \"[OPTIONS]\"\n"));

  DEBUG((EFI_D_ERROR,"\nDescription:\n"));
  DEBUG((EFI_D_ERROR,"  Read or Write from an HSUART slave on a particular HSUART core. If\n"));
  DEBUG((EFI_D_ERROR,"  a generic test, the maximum data that can be written or read\n"));
  DEBUG((EFI_D_ERROR,"  is limited to 256 bytes.\n"));

  DEBUG((EFI_D_ERROR,"\nOPTIONS:\n"));
  DEBUG((EFI_D_ERROR,"  -h, --help                 Print this help text\n"));
  DEBUG((EFI_D_ERROR,"  -r, --read <length>        Length of bytes to be read\n"));
  DEBUG((EFI_D_ERROR,"  -w, --write <hex_stream>   Hex stream: no spaces and no 0x\n"));
  DEBUG((EFI_D_ERROR,"  -l, --loop <iterations>    Number of iterations to run the test for\n"));

  DEBUG((EFI_D_ERROR,"\nExamples:\n"));
  DEBUG((EFI_D_ERROR,"  // Write 5 bytes to HSUart\n"));
  DEBUG((EFI_D_ERROR,"  start HSUartTest \"-w 0000C0FFEE\"\n\n"));
  DEBUG((EFI_D_ERROR,"  // Read 10 bytes from HSUart.\n"));
  DEBUG((EFI_D_ERROR,"  start HSUartTest \"-r 10\"\n\n"));

}

slave_context *get_slave_context (UINTN argc, CHAR8 **argv)
{
  UINT32 index = 0;

  while (index < argc)
  {
    command_option CmdOp = CMD_INVALID;

    if ((AsciiStriCmp (*(argv + index), "--read") == 0)  ||
             (AsciiStriCmp (*(argv + index), "--write") == 0) ||
             (AsciiStriCmp (*(argv + index), "-r") == 0)      ||
             (AsciiStriCmp (*(argv + index), "-w") == 0))
    {
      CmdOp = TRANSFER_DIRECTION;
    }
    else if ((AsciiStriCmp (*(argv + index), "--loop") == 0) ||
             (AsciiStriCmp (*(argv + index), "-l") == 0))
    {
      CmdOp = LOOP_COUNT;
    }

    switch (CmdOp)
    {

      case TRANSFER_DIRECTION:
        if ((AsciiStriCmp (*(argv + index), "--read") == 0) ||
            (AsciiStriCmp (*(argv + index), "-r") == 0))
        {
          sctxt.transfer_direction = TRANSFER_DIRECTION_READ;
        }
        else
        {
          sctxt.transfer_direction = TRANSFER_DIRECTION_WRITE;
        }

        index++;

        if (sctxt.transfer_direction == TRANSFER_DIRECTION_READ)
        {
          sctxt.transfer_length = (UINT16) AsciiStrDecimalToUintn (*(argv + index));
          if (sctxt.transfer_length > DATA_SIZE)
          {
            sctxt.transfer_length = DATA_SIZE;
          }
        }
        else
        {
          hsuart_test_hex_stream_to_buf (wbuf, *(argv + index), &sctxt.transfer_length);
        }
        break;

      case LOOP_COUNT:
        index++;
        sctxt.loop_count = (UINT16) AsciiStrDecimalToUintn (*(argv + index));
        break;
       
      case CMD_INVALID:
      default:
        DEBUG((EFI_D_ERROR,"Invalid command line option: %a\n", *(argv + index)));
        break;
    }

    if (CmdOp == CMD_INVALID)
    {
      return NULL;
    }

    index++;
  }

  return &sctxt;
}

UINT8 hsuart_test_slave (void)
{
  UINT8 istatus;
  UINT32    i                = 0;
  EFI_QCOM_HSUART_PROTOCOL *HSUartIo = NULL;

 istatus = gBS->LocateProtocol(&gQcomHSUartProtocolGuid, NULL, (VOID **) &HSUartIo);
 if (EFI_SUCCESS != istatus)
 {
   DEBUG((EFI_D_ERROR, "HSUartTest Protocol not found PCR %d\n", istatus));
   TestStatus("HSUartTest",istatus);
   TEST_STOP("HSUartTest");
   return istatus;
 }
   DEBUG((EFI_D_ERROR, "HSUartTest Protocol  found PCR %d\n", istatus));
 if (NULL == HSUartIo)
 {
   DEBUG((EFI_D_ERROR, "HSUartTest Io NULL\n"));
   TestStatus("HSUartTest",EFI_DEVICE_ERROR);
   TEST_STOP("HSUartTest");
   return (UINT8)EFI_DEVICE_ERROR;
 }
   DEBUG((EFI_D_ERROR, "HSUartTest Io not NULL\n"));
  /* Initialize the HSUart Core */
  istatus = HSUartIo->open();
    DEBUG((EFI_D_ERROR, "Open status to initialize HSUart %d\n", istatus));
  if (EFI_SUCCESS != istatus)
  {
    DEBUG((EFI_D_ERROR, "Failed to initialize HSUart %d\n", istatus));
    goto error;
  }

  /* Initialize Buffers */
  for (i = 0; i < DATA_SIZE; i++)
  {
    rbuf[i] = 0;
  }

  if (sctxt.loop_count == 0)
  {
    sctxt.loop_count = 1;
  }

  for (i = 0; i < sctxt.loop_count; i++)
  {
    if (sctxt.transfer_direction == TRANSFER_DIRECTION_READ)
    {
      istatus = (UINT8)HSUartIo->read(rbuf, sctxt.transfer_length);
      if ((UINT8)sctxt.transfer_length != istatus)
      {
        DEBUG((EFI_D_ERROR, "Generic Read Failed %d transfer_length status %d %d\n", (uint32) istatus, (UINT8)sctxt.transfer_length, istatus));
        hsuart_test_hex_dump (rbuf, sctxt.transfer_length);
        istatus = 1;
        goto error;
      }
      else
      {
        DEBUG((EFI_D_ERROR, "Data read\n"));
        hsuart_test_hex_dump (rbuf, sctxt.transfer_length);
        istatus = EFI_SUCCESS;
      }
    }
    else
    {
      /* Loopback enabled */
    	//performing
     
      istatus = (UINT8)HSUartIo->write(wbuf, sctxt.transfer_length);
      if ((UINT8)sctxt.transfer_length != istatus)
      {
        DEBUG((EFI_D_ERROR, "UART Write Failed %d\n", (uint32) istatus));
        goto error;
      }
      else
      {
        DEBUG((EFI_D_ERROR, "Data written\n"));
        hsuart_test_hex_dump (wbuf, sctxt.transfer_length);
      }
     
      istatus = (UINT8)HSUartIo->read(rbuf, sctxt.transfer_length);
      if ((UINT8)sctxt.transfer_length != istatus)
      {
          DEBUG((EFI_D_ERROR, "Generic Read Failed %d transfer_length status %d %d\n", (uint32) istatus, (UINT8)sctxt.transfer_length, istatus));
          hsuart_test_hex_dump (rbuf, sctxt.transfer_length);
               istatus = 1;
        goto error;
      }
      else
      {
         DEBUG((EFI_D_ERROR, "Data read\n"));
        hsuart_test_hex_dump (rbuf, sctxt.transfer_length);
        istatus = EFI_SUCCESS;
      }
    }
  }

error:
DEBUG((EFI_D_ERROR, "closing to DeInitialize HSUart %d\n", istatus));

  if (EFI_SUCCESS != HSUartIo->close())
  {
    DEBUG((EFI_D_ERROR, "Failed to DeInitialize HSUart %d\n", istatus));
  }

  return istatus;
}

UINT8 hsuart_test_generic(UINTN argc, CHAR8 **argv)
{
  UINT8 istatus = 1;


  if ((AsciiStriCmp (*argv, "--help") == 0) ||
      (AsciiStriCmp (*argv, "-h")     == 0))
  {
    hsuart_test_cmd_help ();
  }
  else if (NULL != get_slave_context (argc, argv))
  {
   
    istatus = hsuart_test_slave();
  }
  else
  {
    DEBUG((EFI_D_ERROR, "Invalid Command Line options. Available Options are:\n"));
    hsuart_test_cmd_help ();
  }

  return istatus;
}

VOID hsuart_test_hex_dump (IN UINT8 *buffer, IN UINT32 length)
{
  UINT32 i = 0;

  DEBUG((EFI_D_ERROR, "\n"));
  for (i = 0; i < length; i++)
  {
    if (!(i & 7))
    {
      DEBUG((EFI_D_ERROR, "\n"));
    }
    DEBUG((EFI_D_ERROR, "%02x ", buffer[i]));
  }
  DEBUG((EFI_D_ERROR, "\n\n"));
}

VOID hsuart_test_hex_stream_to_buf (UINT8 *buffer, const CHAR8 *stream, UINT16 *length)
{
  UINT16 i = 0;
  CHAR8 hex_chars[5];

  *length = AsciiStrLen (stream) >> 1;
  if (*length > DATA_SIZE)
  {
    *length = DATA_SIZE;
  }
  hex_chars[0] = '0';
  hex_chars[1] = 'x';
  hex_chars[4] = '\0';

  for (i = 0; i < *length; i++)
  {
    hex_chars[2] = *(stream + (i << 1));
    hex_chars[3] = *(stream + (i << 1) + 1);
    buffer[i] = (UINT8) AsciiStrHexToUintn(hex_chars);
  }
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
EFIAPI HSUARTTestMain (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  UINTN  argc;
  CHAR8  **argv = NULL;

  EFI_STATUS  status = EFI_DEVICE_ERROR;
  UINT8 istatus = 1;

  TEST_START("HSUART Test");

  status = GetCmdLineArgs (ImageHandle, &argc, &argv);
  if (status != EFI_SUCCESS)
  {
    goto error;
  }

  istatus = hsuart_test_generic (argc, argv);

error:

  if (istatus != EFI_SUCCESS)
  {
     status = EFI_DEVICE_ERROR;
  }

  TestStatus("HSUART TEST", status);
  TEST_STOP ("HSUART Test");

  return status;
}

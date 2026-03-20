/*=============================================================================
 
  File: MDPPlatformLib.c
 
  MDP platform specific functions
  
  Copyright (c) 2011-2020 Qualcomm Technologies, Inc.
  All Rights Reserved.
  Confidential and Proprietary - Qualcomm Technologies, Inc.
=============================================================================*/

#ifdef __cplusplus
extern "C" {
#endif

#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/UefiLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Protocol/EFIPmicGpio.h>
#include <Protocol/EFIPmicClkBuff.h>
#include <Protocol/EFITlmm.h>
#include <Protocol/EFIPmicLpg.h>
#include <Protocol/EFIPmicGpio.h>
#include <Protocol/EFIPmicVreg.h>
#include <Protocol/EFIPmicWled.h>
#include <Protocol/EFIPmicIbb.h>
#include <Protocol/EFIPmicLab.h>
#include "DDIChipInfo.h"
#include "MDPTypes.h"
#include "MDPPlatformLib.h"
#include "MDPPlatformLibPanelConfig.h"
#include "MDPSystem.h"
#include "DisplayUtils.h"
#include "npa.h"
#include "pmapp_npa.h"
#include "DDITlmm.h"
#include "HALDSILib.h"
#include "odm_features.h"
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
#include "../../../../Library/MDPLib/MDPLib_i.h"
#include <Library/xml_attribute.h>
#include <Library/PrintLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Guid/EventGroup.h>
#include <Protocol/BlockIo.h>
#include <Protocol/DiskIo.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/EFIUsbDevice.h>
#include <Library/QcomLib.h>
#include "string.h"
extern uint32_t panel_gpDSIInitSequenceBuffer_rows;
extern lcm_cmd_data panel_on_instance[MIPI_CMDS_MAX_ROWS];
extern uint32_t panel_gpDSITermSequenceBuffer_rows;
extern lcm_cmd_data panel_off_instance[MIPI_CMDS_MAX_ROWS];
extern CHAR8 odm_prim_panel_name[STRING_MAX_SIZE];
extern uint32_t current_lcm_number;
extern uint32_t default_panel_index;
extern uint32_t dynamic_detect_flag;
extern uint32_t odm_data_is_valid;
#endif
#if defined(ODM_PROJECT_HXB_SLM927D_GuangHong)
#include <Library/PrintLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Guid/EventGroup.h>
#include <Protocol/BlockIo.h>
#include <Protocol/DiskIo.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/EFIUsbDevice.h>
#include <Library/QcomLib.h>
#include "string.h"
#endif
/* -----------------------------------------------------------------------
** Defines
** ----------------------------------------------------------------------- */
  #define RB2_PANEL_SWITCH_GPIO             53      // RB2 panel switch gpio
/*Modify for task id 62775 start */
#if defined(ODM_PROJECT_MC549S)
extern BOOLEAN LCD_FLAG;
#endif
/*Modify for task id 62775 end */  

/* -----------------------------------------------------------------------
** Local functions
** ----------------------------------------------------------------------- */

/* Platform detection 
 */
static MDP_Status ReadPlatformIDAndChipID(EFI_PLATFORMINFO_PLATFORM_INFO_TYPE *pPlatformInfo, EFIChipInfoIdType *pChipSetId, EFIChipInfoFamilyType *pChiSetFamily);
static MDP_Status DynamicDSIPanelDetection(MDPPlatformPanelInfo *pPlatformPanel, uint32 *puPanelID, PlatformDSIDetectParams *pPanelList, uint32 uPanelCnt);

/* General helper functions
 */
static void       SetupPlatformPanelConfig(MDP_Display_IDType eDisplayId, MDPPlatformPanelInfo *pPlatformPanel, MDPPlatformInfo *pPlatformInfo, bool32 *pDetectPanel);
static MDP_Status GetPanelXmlConfig(MDPPlatformPanelInfo *pPlatformPanel);
static MDP_Status FindPanelIndex(MDPPlatformPanelInfo *pPlatformPanel);
static MDP_Status SetDefaultGPIOState(GpioStateType *pGPIOList);
static EFI_STATUS GetDisplayGpioValue(uint32 uGpioNum, TLMM_ValueType *pGpioValue);

/* External display default functions
 */
extern MDP_Status ExternalPanel_Default_PowerUp(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
extern MDP_Status ExternalPanel_Default_PowerDown(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams);
extern bool32     DP_USBPlugInvertedOrientation(void);

#if defined(ODM_PROJECT_MC561)
// < !-- Modify for MC561 add ili9881d panel
static char ili9881d_720p_video_read_id_cmd[4] = {0xFF, 0x98, 0x81, 0x06};
//  Modify for  MC561 add ili9881d panel -->
#endif
/*===========================================================================
 Local Configuration Definitions
 ===========================================================================*/

/*
* Dummy panel configuration, default fallback mode.
*
*/
const static int8 dummy_xmldata[] =
"<?xml version=\"1.0\" encoding=\"utf-8\"?>"
"    <PanelName>VirtioDSI</PanelName>"
"    <PanelDescription>DSI Model (640x480 24bpp)</PanelDescription>"
"    <Group id=\"Active Timing\">"
"        <HorizontalActive>640</HorizontalActive>"
"        <HorizontalFrontPorch>13</HorizontalFrontPorch>"
"        <HorizontalBackPorch>14</HorizontalBackPorch>"
"        <HorizontalSyncPulse>15</HorizontalSyncPulse>"
"        <HorizontalSyncSkew>0</HorizontalSyncSkew>"
"        <HorizontalLeftBorder>0</HorizontalLeftBorder>"
"        <HorizontalRightBorder>0</HorizontalRightBorder>"
"        <VerticalActive>480</VerticalActive>"
"        <VerticalFrontPorch>11</VerticalFrontPorch>"
"        <VerticalBackPorch>12</VerticalBackPorch>"
"        <VerticalSyncPulse>13</VerticalSyncPulse>"
"        <VerticalSyncSkew>0</VerticalSyncSkew>"
"        <VerticalTopBorder>0</VerticalTopBorder>"
"        <VerticalBottomBorder>0</VerticalBottomBorder>"
"        <InvertDataPolarity>False</InvertDataPolarity>"
"        <InvertVsyncPolairty>False</InvertVsyncPolairty>"
"        <InvertHsyncPolarity>False</InvertHsyncPolarity>"
"        <BorderColor>0x0</BorderColor>"   
"    </Group>"
"    <Group id=\"Display Interface\">"
"        <InterfaceType>8</InterfaceType>"
"        <InterfaceColorFormat>3</InterfaceColorFormat>"
"    </Group>"
"    <Group id=\"DSI Interface\">"
"        <DSIChannelId>1</DSIChannelId>"
"        <DSIVirtualId>0</DSIVirtualId>"
"        <DSIColorFormat>36</DSIColorFormat>"
"        <DSITrafficMode>0</DSITrafficMode>"
"        <DSILanes>3</DSILanes>"
"        <DSIHsaHseAfterVsVe>False</DSIHsaHseAfterVsVe>"
"        <DSILowPowerModeInHFP>False</DSILowPowerModeInHFP>"
"        <DSILowPowerModeInHBP>False</DSILowPowerModeInHBP>"
"        <DSILowPowerModeInHSA>False</DSILowPowerModeInHSA>"
"        <DSILowPowerModeInBLLPEOF>False</DSILowPowerModeInBLLPEOF>"
"        <DSILowPowerModeInBLLP>False</DSILowPowerModeInBLLP>"
"        <DSIRefreshRate>0x3c0000</DSIRefreshRate>"
"    </Group>"
"        <DisplayPrimaryFlags>0x2</DisplayPrimaryFlags>"
"    <DSIInitSequence>"
"    32 00 00\n"
"    </DSIInitSequence>";

#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
#define MAX_GPT_NAME_SIZE 72
#define STRING_SIZE 32
#define MAX_LUNS 8

extern EFI_GUID gEfiUfsLU0Guid;
extern EFI_GUID gEfiUfsLU1Guid;
extern EFI_GUID gEfiUfsLU2Guid;
extern EFI_GUID gEfiUfsLU3Guid;
extern EFI_GUID gEfiUfsLU4Guid;
extern EFI_GUID gEfiUfsLU5Guid;
extern EFI_GUID gEfiUfsLU6Guid;
extern EFI_GUID gEfiUfsLU7Guid;
STATIC UINT32 MaxLuns;
 struct StoragePartInfo {
   HandleInfo HandleInfoList[128];
   UINT32 MaxHandles;
 };
struct StoragePartInfo Ptable[MAX_LUNS];

CHAR16 Pname[MAX_GPT_NAME_SIZE]=L"odm";
 // UFS LUN GUIDs
extern EFI_GUID gEfiEmmcUserPartitionGuid;
extern project_feature_entry *g_project_feature_entry_t ;

EFI_STATUS
EnumeratePartitions (VOID)
{
  EFI_STATUS Status;
  PartiSelectFilter HandleFilter;
  UINT32 Attribs = 0;
  UINT32 i;
  EFI_GUID LunGuids[] = {
      gEfiUfsLU0Guid, gEfiUfsLU1Guid, gEfiUfsLU2Guid, gEfiUfsLU3Guid,
      gEfiUfsLU4Guid, gEfiUfsLU5Guid, gEfiUfsLU6Guid, gEfiUfsLU7Guid,
  };
  gBS->SetMem ((VOID *)Ptable, (sizeof (struct StoragePartInfo) * MAX_LUNS), 0);
  /* By default look for emmc partitions if not found look for UFS */
  Attribs |= BLK_IO_SEL_MATCH_ROOT_DEVICE;
  Ptable[0].MaxHandles = sizeof(Ptable[0].HandleInfoList) / sizeof((VOID *)Ptable[0].HandleInfoList);
  HandleFilter.PartitionType = NULL;
  HandleFilter.VolumeName = NULL;
  HandleFilter.RootDeviceType = &gEfiEmmcUserPartitionGuid;
  Status = GetBlkIOHandles (Attribs, &HandleFilter, &Ptable[0].HandleInfoList[0], &Ptable[0].MaxHandles);
  if (Status == EFI_SUCCESS && Ptable[0].MaxHandles > 0) {
    MaxLuns = 1;
  }
  /* If the media is not emmc then look for UFS */
  else if (EFI_ERROR (Status) || Ptable[0].MaxHandles == 0) {
    /* By default max 8 luns are supported but HW could be configured to use
     * only few of them or all of them
     * Based on the information read update the MaxLuns to reflect the max
     * supported luns */
    for (i = 0; i < MAX_LUNS; i++) {
      Ptable[i].MaxHandles = sizeof(Ptable[i].HandleInfoList) / sizeof((VOID *)Ptable[i].HandleInfoList);
      HandleFilter.PartitionType = NULL;
      HandleFilter.VolumeName = NULL;
      HandleFilter.RootDeviceType = &LunGuids[i];
      Status =
          GetBlkIOHandles (Attribs, &HandleFilter, &Ptable[i].HandleInfoList[0],
                           &Ptable[i].MaxHandles);
      /* If we fail to get block for a lun that means the lun is not configured
       * and unsed, ignore the error
       * and continue with the next Lun */
      if (EFI_ERROR (Status)) {
        DEBUG ((EFI_D_ERROR,
                "Error getting block IO handle for %d lun, Lun may be unused\n",
                i));
        continue;
      }
    }
    MaxLuns = i;
  } else {
    DEBUG ((EFI_D_ERROR, "Error populating block IO handles\n"));
    return EFI_NOT_FOUND;
  }
  return Status;
}

EFI_STATUS
PartitionGetInfo (
  IN CHAR16 *PartitionName,
  OUT EFI_BLOCK_IO_PROTOCOL **BlockIo,
  OUT EFI_HANDLE **Handle
  )
{
  EFI_STATUS               Status;
  UINT16                   i;
  UINT32 j;
  EFI_PARTITION_ENTRY     *PartEntry;
  Status = EnumeratePartitions();
  if (Status != EFI_SUCCESS)
    return Status;
  for (i = 0; i < MaxLuns; i++)
  {
     for (j = 0; j < Ptable[i].MaxHandles; j++) {
       Status = gBS->HandleProtocol (Ptable[i].HandleInfoList[j].Handle, &gEfiPartitionRecordGuid, (VOID **)&PartEntry);
       if (EFI_ERROR (Status)) {
         continue;
       }
       if (!(StrCmp (PartitionName, PartEntry->PartitionName))) {
         *BlockIo = Ptable[i].HandleInfoList[j].BlkIo;
         *Handle = Ptable[i].HandleInfoList[j].Handle;
         return Status;
       }
     }
  }
  DEBUG ((EFI_D_ERROR, "Partition not found : %s\n", PartitionName));
  return EFI_NOT_FOUND;
}
EFI_STATUS
ReadOdm_Infomation (void)
{
  EFI_STATUS Status = EFI_SUCCESS;
  project_feature_entry  *project_feature_entry_tmp_pointer;
  EFI_BLOCK_IO_PROTOCOL *BlockIo = NULL;
  EFI_HANDLE *Handle = NULL;
  UINT32 BlkSz = 0;
  CHAR8 *FsBlkBuffer = NULL;
  UINT32 odm_data_size = 0;
  UINT32 CircleCount = 0;
  UINT32 i = 0;
  UINT32 rem = 0;
  Status = PartitionGetInfo (Pname, &BlockIo, &Handle);
  if (Status != EFI_SUCCESS) {
    DEBUG ((EFI_D_ERROR, "odm Failed to Info for odmconfig partition\n"));
    return EFI_LOAD_ERROR ;
  }
  if (!BlockIo) {
    DEBUG ((EFI_D_ERROR, "odm BlockIo for odmconfig is corrupted\n"));
    return EFI_LOAD_ERROR;
  }
  BlkSz = BlockIo->Media->BlockSize;//get bolck size: emmc 512 Byte, ufs 4096 Byte
  FsBlkBuffer = AllocatePool (BlkSz);
  if (!FsBlkBuffer) {
    DEBUG ((EFI_D_ERROR, "odm Failed to allocate buffer for superblock odmconfig\n"));
    goto Exit1;
  }
  gBS->SetMem (FsBlkBuffer, BlkSz, 0);

//get all odm data, and MDP_OSAL_MEMCPY to memory
  odm_data_size = sizeof(project_feature_entry);
  CircleCount = odm_data_size / BlkSz;
  rem = odm_data_size % BlkSz;
  MDP_OSAL_DELAYMS(10);
  project_feature_entry_tmp_pointer = AllocatePool(odm_data_size);//g_project_feature_entry.project_panel_ic_entry_size)
  if (!project_feature_entry_tmp_pointer) {
    DEBUG ((EFI_D_ERROR, "odm ReadOdm_Infomation Failed to allocate buffer for project_feature_entry_tmp_pointer\n"));
    goto Exit2;
  }
  gBS->SetMem ((VOID *)project_feature_entry_tmp_pointer, odm_data_size, 0);
  g_project_feature_entry_t = project_feature_entry_tmp_pointer;
  MDP_OSAL_DELAYMS(10);
  for(i = 0; i < CircleCount; i++)
  {
    BlockIo->ReadBlocks (BlockIo, BlockIo->Media->MediaId, i, BlkSz, FsBlkBuffer);
    MDP_OSAL_MEMCPY ((CHAR8 *)(project_feature_entry_tmp_pointer) + i*BlkSz, FsBlkBuffer, BlkSz);
  }
  if (rem > 0) {
    BlockIo->ReadBlocks (BlockIo, BlockIo->Media->MediaId, CircleCount, BlkSz, FsBlkBuffer);
    MDP_OSAL_MEMCPY ((CHAR8 *)(project_feature_entry_tmp_pointer) + CircleCount*BlkSz, FsBlkBuffer, rem);
  }
  MDP_OSAL_DELAYMS(10);
  FreePool(FsBlkBuffer);
  return Status;
Exit2:
  FreePool(project_feature_entry_tmp_pointer);
  DEBUG ((EFI_D_ERROR, "odm ReadOdm_Infomation release project_feature_entry_tmp_pointer\n"));
Exit1:
  FreePool(FsBlkBuffer);
  DEBUG ((EFI_D_ERROR, "odm ReadOdm_Infomation release FsBlkBuffer\n"));
  return Status;
}
#endif

#if defined(ODM_PROJECT_HXB_SLM927D_GuangHong)
#define MAX_GPT_NAME_SIZE 72
#define STRING_SIZE 128
#define PCBA_SIZE 8
#define MAX_LUNS 8

extern EFI_GUID gEfiUfsLU0Guid;
extern EFI_GUID gEfiUfsLU1Guid;
extern EFI_GUID gEfiUfsLU2Guid;
extern EFI_GUID gEfiUfsLU3Guid;
extern EFI_GUID gEfiUfsLU4Guid;
extern EFI_GUID gEfiUfsLU5Guid;
extern EFI_GUID gEfiUfsLU6Guid;
extern EFI_GUID gEfiUfsLU7Guid;
STATIC UINT32 MaxLuns;
 struct StoragePartInfo {
   HandleInfo HandleInfoList[128];
   UINT32 MaxHandles;
 };
struct StoragePartInfo Ptable[MAX_LUNS];
CHAR8 StrGpiotest[STRING_SIZE];
CHAR16 Pname[MAX_GPT_NAME_SIZE]=L"ssign";
 // UFS LUN GUIDs
extern EFI_GUID gEfiEmmcUserPartitionGuid;

typedef struct
{
    uint8_t logo_flag[STRING_SIZE];
}project_feature_entry;

EFI_STATUS
EnumeratePartitions (VOID)
{
  EFI_STATUS Status;
  PartiSelectFilter HandleFilter;
  UINT32 Attribs = 0;
  UINT32 i;
  EFI_GUID LunGuids[] = {
      gEfiUfsLU0Guid, gEfiUfsLU1Guid, gEfiUfsLU2Guid, gEfiUfsLU3Guid,
      gEfiUfsLU4Guid, gEfiUfsLU5Guid, gEfiUfsLU6Guid, gEfiUfsLU7Guid,
  };
  gBS->SetMem ((VOID *)Ptable, (sizeof (struct StoragePartInfo) * MAX_LUNS), 0);

  /* By default look for emmc partitions if not found look for UFS */
  Attribs |= BLK_IO_SEL_MATCH_ROOT_DEVICE;

  Ptable[0].MaxHandles = sizeof(Ptable[0].HandleInfoList) / sizeof(HandleInfo);
  HandleFilter.PartitionType = NULL;
  HandleFilter.VolumeName = NULL;
  HandleFilter.RootDeviceType = &gEfiEmmcUserPartitionGuid;

  Status =
      GetBlkIOHandles (Attribs, &HandleFilter, &Ptable[0].HandleInfoList[0],
                       &Ptable[0].MaxHandles);
  if (Status == EFI_SUCCESS && Ptable[0].MaxHandles > 0) {
    MaxLuns = 1;
  }
  /* If the media is not emmc then look for UFS */
  else if (EFI_ERROR (Status) || Ptable[0].MaxHandles == 0) {
    /* By default max 8 luns are supported but HW could be configured to use
     * only few of them or all of them
     * Based on the information read update the MaxLuns to reflect the max
     * supported luns */
    for (i = 0; i < MAX_LUNS; i++) {
      Ptable[i].MaxHandles = sizeof(Ptable[i].HandleInfoList) / sizeof(HandleInfo);
      HandleFilter.PartitionType = NULL;
      HandleFilter.VolumeName = NULL;
      HandleFilter.RootDeviceType = &LunGuids[i];

      Status =
          GetBlkIOHandles (Attribs, &HandleFilter, &Ptable[i].HandleInfoList[0],
                           &Ptable[i].MaxHandles);
      /* If we fail to get block for a lun that means the lun is not configured
       * and unsed, ignore the error
       * and continue with the next Lun */
      if (EFI_ERROR (Status)) {
        DEBUG ((EFI_D_ERROR,
                "Error getting block IO handle for %d lun, Lun may be unused\n",
                i));
        continue;
      }
    }
    MaxLuns = i;
  } else {
    DEBUG ((EFI_D_ERROR, "Error populating block IO handles\n"));
    return EFI_NOT_FOUND;
  }

  return Status;
}
EFI_STATUS
PartitionGetInfo (
  IN CHAR16 *PartitionName,
  OUT EFI_BLOCK_IO_PROTOCOL **BlockIo,
  OUT EFI_HANDLE **Handle
  )
{
  EFI_STATUS               Status;
  UINT16                   i;
  UINT32 j;
  EFI_PARTITION_ENTRY     *PartEntry;

  Status = EnumeratePartitions();
  if (Status != EFI_SUCCESS)
    return Status;

  for (i = 0; i < MaxLuns; i++)
  {
     for (j = 0; j < Ptable[i].MaxHandles; j++) {
       Status =
           gBS->HandleProtocol (Ptable[i].HandleInfoList[j].Handle,
                                &gEfiPartitionRecordGuid, (VOID **)&PartEntry);
       if (EFI_ERROR (Status)) {
         continue;
       }

       if (!(StrCmp (PartitionName, PartEntry->PartitionName))) {
         *BlockIo = Ptable[i].HandleInfoList[j].BlkIo;
         *Handle = Ptable[i].HandleInfoList[j].Handle;
         return Status;
       }
     }
  }

  DEBUG ((EFI_D_ERROR, "Partition not found : %s\n", PartitionName));
  return EFI_NOT_FOUND;
}

CHAR8*
ExtractLogoFlagValue(CHAR8* buffer, UINTN bufferSize)
{
  CHAR8* logoFlagPtr = NULL;
  CHAR8* valueStart = NULL;
  
  for (UINTN i = 0; i < bufferSize - 9; i++) {
    if (CompareMem(buffer + i, "logo_flag", 9) == 0) {
      logoFlagPtr = buffer + i + 9;
      break;
    }
  }
  
  if (!logoFlagPtr) {
    DEBUG((EFI_D_ERROR, "logo_flag not found in partition data\n"));
    return NULL;
  }
  
  valueStart = logoFlagPtr;
  while (valueStart < buffer + bufferSize && 
         (*valueStart < '0' || *valueStart > '9')) {
    valueStart++;
  }
  
  if (valueStart >= buffer + bufferSize || *valueStart < '0' || *valueStart > '9') {
    DEBUG((EFI_D_ERROR, "No numeric value found after logo_flag\n"));
    return NULL;
  }
  
  CHAR8* valueEnd = valueStart;
  while (valueEnd < buffer + bufferSize && 
         *valueEnd >= '0' && *valueEnd <= '9') {
    valueEnd++;
  }
  
  UINTN valueLen = valueEnd - valueStart;
  CHAR8* value = AllocatePool(valueLen + 1);
  if (value) {
    CopyMem(value, valueStart, valueLen);
    value[valueLen] = '\0';
    DEBUG((EFI_D_ERROR, "Extracted logo_flag value: %a\n", value));
    return value;
  }
  
  return NULL;
}

EFI_STATUS
ReadOdm_gpiotest_Info(CHAR8* StrGpiotest, UINT32 Len)
{
  EFI_STATUS Status = EFI_SUCCESS;
  EFI_BLOCK_IO_PROTOCOL* BlockIo = NULL;
  EFI_HANDLE* Handle = NULL;
  UINT32 BlkSz = 0;
  CHAR8* FsBlkBuffer = NULL;
  CHAR8* logoFlagValue = NULL;
  
  DEBUG((EFI_D_ERROR, "Starting ReadOdm_gpiotest_Info...\n"));
  
  StrGpiotest[0] = '\0';
  
  Status = PartitionGetInfo(Pname, &BlockIo, &Handle);
  DEBUG((EFI_D_ERROR, "PartitionGetInfo returned: %r\n", Status));
  
  if (EFI_ERROR(Status) || !BlockIo) {
    DEBUG((EFI_D_ERROR, "Failed to get BlockIo for ssign partition: %r\n", Status));
    return EFI_NOT_FOUND;
  }

  if (!BlockIo->Media->MediaPresent) {
    DEBUG((EFI_D_ERROR, "Media not present for ssign partition\n"));
    return EFI_NO_MEDIA;
  }

  BlkSz = BlockIo->Media->BlockSize;
  if (BlkSz == 0) {
    DEBUG((EFI_D_ERROR, "Invalid block size: 0\n"));
    return EFI_DEVICE_ERROR;
  }

  UINTN totalSize = BlkSz * 64;
  FsBlkBuffer = AllocatePool(totalSize);
  if (!FsBlkBuffer) {
    DEBUG((EFI_D_ERROR, "Failed to allocate buffer for ssign partition\n"));
    return EFI_OUT_OF_RESOURCES;
  }

  for (UINTN i = 0; i < 64; i++) {
    Status = BlockIo->ReadBlocks(
      BlockIo,
      BlockIo->Media->MediaId,
      i,
      BlkSz,
      FsBlkBuffer + (i * BlkSz)
    );
    
    if (EFI_ERROR(Status)) {
      DEBUG((EFI_D_ERROR, "ReadBlocks at offset %d returned: %r\n", i, Status));
      break;
    }
  }

  FsBlkBuffer[totalSize - 1] = '\0';
 
  DEBUG((EFI_D_ERROR, "ASCII content of partition data:\n"));
  for (UINTN i = 0; i < MIN(totalSize, 512); i++) {
    if (i % 64 == 0) DEBUG((EFI_D_ERROR, "\n"));
    if (FsBlkBuffer[i] >= 32 && FsBlkBuffer[i] <= 126) {
      DEBUG((EFI_D_ERROR, "%c", FsBlkBuffer[i]));
    } else {
      DEBUG((EFI_D_ERROR, "."));
    }
  }
  DEBUG((EFI_D_ERROR, "\n"));
  
  logoFlagValue = ExtractLogoFlagValue(FsBlkBuffer, totalSize);
  if (logoFlagValue) {
    UINTN copyLen = 0;
    while (logoFlagValue[copyLen] && copyLen < Len - 1) {
      StrGpiotest[copyLen] = logoFlagValue[copyLen];
      copyLen++;
    }
    StrGpiotest[copyLen] = '\0';
    
    DEBUG((EFI_D_ERROR, "Final logo_flag value: %a\n", StrGpiotest));
    FreePool(logoFlagValue);
  } else {
    DEBUG((EFI_D_ERROR, "Failed to extract logo_flag value from partition data\n"));
    
    CHAR8* lineStart = FsBlkBuffer;
    while (lineStart < FsBlkBuffer + totalSize && 
           (*lineStart < '0' || *lineStart > '9')) {
      lineStart++;
    }
    
    if (lineStart < FsBlkBuffer + totalSize && *lineStart >= '0' && *lineStart <= '9') {
      UINTN copyLen = 0;
      while (lineStart[copyLen] >= '0' && lineStart[copyLen] <= '9' && copyLen < Len - 1) {
        StrGpiotest[copyLen] = lineStart[copyLen];
        copyLen++;
      }
      StrGpiotest[copyLen] = '\0';
      
      DEBUG((EFI_D_ERROR, "Using first numeric value as logo_flag: %a\n", StrGpiotest));
    }
  }
  
  FreePool(FsBlkBuffer);
  return Status;
}
#endif

#if defined(ODM_PROJECT_HXB_SLM927D_GuangHong)
#include "smem_type.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "smem.h"
#include "../../../Library/MDPLib/MDPDataPartition_i.h"
int guanghong_board_id = 0;
VOID Get_Meige_BoardID(VOID);
VOID Get_Meige_BoardID(VOID)
{
  uint32* meig_smem_board_id = NULL;
  uint32  microvolts_size = 0; 
  meig_smem_board_id = smem_get_addr(SMEM_ID_VENDOR2, &microvolts_size);
  *meig_smem_board_id = (uint32_t)strtoul(StrGpiotest, NULL, 10); 
  guanghong_board_id = *meig_smem_board_id;
  DEBUG ((EFI_D_ERROR, "wwl guanghong_board_id is %d,meig_smem_board_id is %d\n",guanghong_board_id, *meig_smem_board_id));
}
#endif

/***************************************************************************
Dynamic panel detect list:
    -- first entry contains default panel

At SDM845 panel detection base on platform subtype
   -- use Truly 2k panel
       --- dual dsi (without dsc) video and cmd mode
       --- single dsi with DSC video and cmd mode

***************************************************************************/
static PlatformDSIDetectParams uefiPanelList[] = {
#if defined(ODM_PROJECT_MC531)
	{
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
		{{0xDA, 0x00},									   // address to read ID1
		{0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
		},
		{{0xDB, 0x00},									   // address to read ID2
		{0x91, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
		},
		{{0xDC, 0x00},										 // address to read ID3
		{0x1f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
		}
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_FC11910_720P_VIDEO,          // eSelectedPanel 
      0                                                      // uFlags
    },
	
#elif defined(ODM_PROJECT_MC558S)
	{
     0x06,                                                  // uCmdType
     0x05,                                                  // total number of retry on failures
     {
      {{0xDA},                                              // address to read ID1
      {0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}         // expected readback
      },
      {{0xA1},                                              // address to read ID1
      {0x88, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}         // expected readback
      }
     },
     0,                                                      // Lane remap order {0, 1, 2, 3}
     NULL,                                                   // psPanelCfg (panel configuration)
     0,                                                      // uPanelCfgSize
     MDPPLATFORM_PANEL_CPT_ST7701S_480P_VIDEO,               // eSelectedPanel
     0                                                      // uFlags
    },
    {
     0x06,                                                  // uCmdType
     0x05,                                                  // total number of retry on failures
     {
      {{0xDA},                                              // address to read ID1
      {0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}         // expected readback
      },
      {{0xDB},                                               // address to read ID2
      {0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}         // expected readback
      },
      {{0xDC},                                                 // address to read ID3
      {0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}         // expected readback
      }
     },
     0,                                                      // Lane remap order {0, 1, 2, 3}
     NULL,                                                   // psPanelCfg (panel configuration)
     0,                                                      // uPanelCfgSize
     MDPPLATFORM_PANEL_CPT_ST7701S_HLK_480P_VIDEO,               // eSelectedPanel
     0                                                      // uFlags
    },
    {
     0x06,                                                  // uCmdType
     0x05,                                                  // total number of retry on failures
     {
      {{0xDA},                                              // address to read ID1
      {0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}         // expected readback
      },
      {{0xA1},                                              // address to read ID1
      {0x99, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}         // expected readback
      }
     },
     0,                                                      // Lane remap order {0, 1, 2, 3}
     NULL,                                                   // psPanelCfg (panel configuration)
     0,                                                      // uPanelCfgSize
     MDPPLATFORM_PANEL_CPT_ST7701S_HSD_480P_VIDEO,               // eSelectedPanel
     0                                                      // uFlags
    },
#elif defined(ODM_PROJECT_MC541)
	{
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB},                                       // address to read ID2
        {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_AXS15260_480P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
  {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB},                                       // address to read ID2
        {0x95, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC},                                       // address to read ID3
        {0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_GC9503CV_480P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
  },
	{
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA},                                       // address to read ID1
        {0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB},                                       // address to read ID2
        {0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC},                                       // address to read ID3
        {0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_ST7701S_480P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
#elif defined(ODM_PROJECT_MT5610)
        {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB},                                       // address to read ID2
        {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_ILI9882Q_720P_VIDEO,              // eSelectedPanel
      0                                                      // uFlags
 },
#elif defined(ODM_PROJECT_MC549S)
  {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB},                                       // address to read ID2
        {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_CPT_ILI9881D_HELITAI_720P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
  {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA},                                       // address to read ID1
        {0xF4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB},                                       // address to read ID2
        {0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC},                                       // address to read ID3
        {0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_CPT_HX8394F_720P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
  {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB},                                       // address to read ID2
        {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_CPT_ILI9881D_720P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
	
#elif defined(ODM_PROJECT_MC561)
  {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xF0, 0x00},                                       // address to read ID1
        {0x98, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }, 
        {{0xF1, 0x00},                                       // address to read ID2
        {0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xF2, 0x00},                                       // address to read ID3
        {0x5C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_ILI9881C_VIDEO,          // eSelectedPanel 
      0                                                      // uFlags
    },

    {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xF0, 0x00},                                       // address to read ID1
        {0x98, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }, 
        {{0xF1, 0x00},                                       // address to read ID2
        {0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xF2, 0x00},                                       // address to read ID3
        {0x0D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_ILI9881D_720P_VIDEO,          // eSelectedPanel 
      0                                                      // uFlags
    },
     {
      0x06,                                                                                              // uCmdType
      0x05,                                                                                              // total number of retry on failures
      {
                {{0x04, 0x00},                                                                           // address to read ID1
                {0x38, 0x21, 0x1f, 0x00, 0x00, 0x00, 0x00, 0x00}         // expected readback
                },
      },
      0,                                                                                                         // Lane remap order {0, 1, 2, 3}
      NULL,                                                                                              // psPanelCfg (panel configuration)
      0,                                                                                                         // uPanelCfgSize
      MDPPLATFORM_PANEL_ST7703I_VIDEO,                    // eSelectedPanel
      0                                                                                                          // uFlags
   },
#elif defined(ODM_PROJECT_HXB_SNM927D_TianBu)
#if defined(ODM_PROJECT_HXB_SNM927D_TianBu_768p)
	{
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA, 0x00},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }, 
        {{0xDB, 0x00},                                       // address to read ID2
        {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC, 0x00},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_TIANBU_768P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
#elif defined(ODM_PROJECT_HXB_SNM927D_TianBu_1080p)
	{
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA, 0x00},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }, 
        {{0xDB, 0x00},                                       // address to read ID2
        {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC, 0x00},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_TIANBU_1080P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
#endif
#elif defined(ODM_PROJECT_SLM927D) || defined(ODM_PROJECT_MC5002) || defined(ODM_PROJECT_SLM927M) || defined(ODM_PROJECT_SLM927ML)
#if defined(ODM_PROJECT_SLM927D_XunZu)||defined(ODM_PROJECT_HXB_SLM927M_XunZu)||defined(ODM_PROJECT_HXB_SLM927ML_XunZu)
    {
       0x06,                                                  // uCmdType
       0x05,                                                  // total number of retry on failures
       {
         {{0x01, 0x00},                                       // address to read ID1
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
         },
         {{0x02, 0x00},                                       // address to read ID2
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
         },
         {{0x03, 0x00},                                       // address to read ID3
         {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
         }
       },
       0,                                                     // Lane remap order {0, 1, 2, 3}
       NULL,                                                  // psPanelCfg (panel configuration)
       0,                                                     // uPanelCfgSize
       MDPPLATFORM_PANEL_ICN9707_720P_VIDEO,        		      // eSelectedPanel
       0                                                      // uFlags
     },
#elif defined(ODM_PROJECT_HXB_SLM927D_GuangHong)
    {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA, 0x00},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB, 0x00},                                       // address to read ID2
       {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC, 0x00},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_FT7707NG5D_720P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
#else
    {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA, 0x00},                                       // address to read ID1
        {0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDB, 0x00},                                       // address to read ID2
        {0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC, 0x00},                                       // address to read ID3
        {0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_ST7703_720P_VIDEO,              // eSelectedPanel
      0                                                      // uFlags
    },
    {
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA, 0x00},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }, 
        {{0xDB, 0x00},                                       // address to read ID2
        {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC, 0x00},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_CPT_ILI9881P_720P_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
#endif
#else
    /* Panel #0 - TD43330 single dsi video fhd*/
    {  
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA, 0x00},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }, 
        {{0xDB, 0x00},                                       // address to read ID2
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC, 0x00},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_TD4330_V2_TRULY_FHD_VIDEO,              // eSelectedPanel 
      0                                                      // uFlags
    },
    {  
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA, 0x00},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }, 
        {{0xDB, 0x00},                                       // address to read ID2
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC, 0x00},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_TD4330_V2_TRULY_FHD_CMD,                // eSelectedPanel 
      0                                                      // uFlags
    },
	{  
      0x06,                                                  // uCmdType
      0x05,                                                  // total number of retry on failures
      {
        {{0xDA, 0x00},                                       // address to read ID1
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }, 
        {{0xDB, 0x00},                                       // address to read ID2
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        },
        {{0xDC, 0x00},                                       // address to read ID3
        {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}     // expected readback
        }
      },
      0,                                                     // Lane remap order {0, 1, 2, 3}
      NULL,                                                  // psPanelCfg (panel configuration)
      0,                                                     // uPanelCfgSize
      MDPPLATFORM_PANEL_NT36525_TRULY_HDPLUS_VIDEO,          // eSelectedPanel 
      0                                                      // uFlags
    },
#endif
};


/*
* List of supported panels. The ones with XML data have UEFI support and the rest are only supported by kernel.  These are applicable for fastboot overrides of the
* panel configuration.
* 
*/
const PanelDTInfoType fastBootPanelList[] =
{
  /*Supported Panels*/
  PANEL_CREATE_ENTRY("dsi_ili9882q_720p_video",    MDPPLATFORM_PANEL_ILI9882Q_720P_VIDEO,   "qcom,mdss_dsi_ili9882q_video:",        DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,                DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,                             DISP_MODE_SINGLE_DSI,                                             DISP_MODE_SINGLE_DSI),
#if defined(ODM_PROJECT_MC531)
  PANEL_CREATE_ENTRY("fc11910_720p_video",   MDPPLATFORM_PANEL_FC11910_720P_VIDEO,   "qcom,mdss_dsi_fc11910_720p_video:", DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
#endif
#if defined(ODM_PROJECT_MC558S)
  PANEL_CREATE_ENTRY("st7701s_hsd_cpt_480p_video",	 MDPPLATFORM_PANEL_CPT_ST7701S_HSD_480P_VIDEO,	"qcom,mdss_dsi_cpt_st7701s_hsd_480p_video:",   DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,								  DISP_MODE_SINGLE_DSI, 								DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("st7701s_hlk_cpt_480p_video",	 MDPPLATFORM_PANEL_CPT_ST7701S_HLK_480P_VIDEO,	"qcom,mdss_dsi_cpt_st7701s_hlk_480p_video:",   DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,								  DISP_MODE_SINGLE_DSI, 								DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("st7701s_cpt_480p_video",	 MDPPLATFORM_PANEL_CPT_ST7701S_480P_VIDEO,	"qcom,mdss_dsi_cpt_st7701s_480p_video:",   DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,								  DISP_MODE_SINGLE_DSI, 								DISP_MODE_SINGLE_DSI),
#endif
  PANEL_CREATE_ENTRY("dsi_st7701s_480p_video",    MDPPLATFORM_PANEL_ST7701S_480P_VIDEO,       "qcom,mdss_dsi_st7701s_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("dsi_gc9503cv_480p_video",    MDPPLATFORM_PANEL_GC9503CV_480P_VIDEO,       "qcom,mdss_dsi_gc9503cv_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("dsi_axs15260_480p_video",    MDPPLATFORM_PANEL_AXS15260_480P_VIDEO,       "qcom,mdss_dsi_axs15260_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
#if defined(ODM_PROJECT_MC549S)
  PANEL_CREATE_ENTRY("ili9881d_helitai_cpt_720p_video",   MDPPLATFORM_PANEL_CPT_ILI9881D_HELITAI_720P_VIDEO,  "qcom,mdss_dsi_cpt_claa053wd41_3xb_ili9881d_helitai_720p_video:",   DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,							     DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("hx8394f_cpt_720p_video",   MDPPLATFORM_PANEL_CPT_HX8394F_720P_VIDEO,  "qcom,mdss_dsi_cpt_hx8394f_720p_video:",   DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,								DISP_MODE_SINGLE_DSI,								  DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("ili9881d_cpt_720p_video",   MDPPLATFORM_PANEL_CPT_ILI9881D_720P_VIDEO,  "qcom,mdss_dsi_cpt_ili9881d_720p_video:",   DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,							     DISP_MODE_SINGLE_DSI),
#endif
#if defined(ODM_PROJECT_MC561) 
  PANEL_CREATE_ENTRY("st7703i_video",              MDPPLATFORM_PANEL_ST7703I_VIDEO,             "qcom,mdss_dsi_st7703i_video:",             DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("dsi_ili9881d_720p_video",    MDPPLATFORM_PANEL_ILI9881D_720P_VIDEO,       "qcom,mdss_dsi_ili9881d_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("dsi_ili9881c_video",         MDPPLATFORM_PANEL_ILI9881C_VIDEO,            "qcom,mdss_dsi_ili9881c_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,                						   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
#endif
#if defined(ODM_PROJECT_HXB_SLM927D_GuangHong)
  PANEL_CREATE_ENTRY("dsi_ft7707ng5d_720p_video",    MDPPLATFORM_PANEL_FT7707NG5D_720P_VIDEO,       "qcom,mdss_dsi_ft7707ng5d_zhunyi_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,                             DISP_MODE_SINGLE_DSI,                                 DISP_MODE_SINGLE_DSI),
 #endif
  PANEL_CREATE_ENTRY("dsi_tianbu_1080p_video",    MDPPLATFORM_PANEL_TIANBU_1080P_VIDEO,       "qcom,mdss_dsi_cpt_claa053wd41_3xb_ili9881p_720p_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),    
  PANEL_CREATE_ENTRY("dsi_tianbu_768p_video",    MDPPLATFORM_PANEL_TIANBU_768P_VIDEO,       "qcom,mdss_dsi_cpt_claa053wd41_3xb_ili9881p_720p_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("truly_td4330_fhd_cmd",       MDPPLATFORM_PANEL_TD4330_V2_TRULY_FHD_CMD,	  "qcom,mdss_dsi_td4330_truly_v2_cmd:",       DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("truly_td4330_fhd_vid",       MDPPLATFORM_PANEL_TD4330_V2_TRULY_FHD_VIDEO,   "qcom,mdss_dsi_td4330_truly_v2_video:",     DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,								 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("truly_nt36525_hdplus_vid",   MDPPLATFORM_PANEL_NT36525_TRULY_HDPLUS_VIDEO,  "qcom,mdss_dsi_nt36525_truly_video:",       DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE,PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI, 							   DISP_MODE_SINGLE_DSI,							     DISP_MODE_SINGLE_DSI),
  
  PANEL_CREATE_ENTRY("r66451_amoled_hd_plus_cmd",  MDPPLATFORM_PANEL_R66451_AMOLED_HDPLUS_CMD,    "qcom,mdss_dsi_r66451_hd_plus_90hz_cmd:",   DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,  DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER),
  PANEL_CREATE_ENTRY("r66451_amoled_hd_plus_vid",  MDPPLATFORM_PANEL_R66451_AMOLED_HDPLUS_VIDEO,  "qcom,mdss_dsi_r66451_hd_plus_90hz_video:", DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,  DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER),
  PANEL_CREATE_ENTRY("ext_bridge_1080p_vid",       MDPPLATFORM_PANEL_EXT_BRIDGE_1080P_VIDEO,      "qcom,mdss_dsi_ext_bridge_1080p:",          DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,  DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER),
  PANEL_CREATE_ENTRY("ili9881c_720p_vid",          MDPPLATFORM_PANEL_ILI9881C_720P_VIDEO,         "qcom,mdss_dsi_ili9881c_720p_video:",       DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,  DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER),
  PANEL_CREATE_ENTRY("ili9881p_cpt_720p_video",     MDPPLATFORM_PANEL_CPT_ILI9881P_720P_VIDEO,     "qcom,mdss_dsi_cpt_claa053wd41_3xb_ili9881p_720p_video:",         	 DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE, DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,                              DISP_MODE_SINGLE_DSI,                                 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("st7703_720p_video",           MDPPLATFORM_PANEL_ST7703_720P_VIDEO,     	   "qcom,mdss_dsi_st7703_720p_video:",         	     DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE, DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,                              DISP_MODE_SINGLE_DSI,                                 DISP_MODE_SINGLE_DSI),
  PANEL_CREATE_ENTRY("icn9707_720p_video",           MDPPLATFORM_PANEL_ICN9707_720P_VIDEO,     	   "qcom,mdss_dsi_panel_icn9707_720p_video:",         	     DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE, DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI,                              DISP_MODE_SINGLE_DSI,                                 DISP_MODE_SINGLE_DSI),
  /*Simulation panels */
  /*sim video*/
  PANEL_CREATE_ENTRY("sim_vid_panel",              MDPPLATFORM_PANEL_SIM_VIDEO_PANEL,             "qcom,mdss_dsi_sim_video:",                 DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,  DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER),
  /*sim dualdsi video*/ 
  PANEL_CREATE_ENTRY("sim_dual_vid_panel",         MDPPLATFORM_PANEL_SIM_DUALDSI_VIDEO_PANEL,     "qcom,mdss_dsi_dual_sim_video:",            DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_DUAL_DSI   | DISP_MODE_SKIP_BOOTLOADER,  DISP_MODE_DUAL_DSI   | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_DUAL_DSI   | DISP_MODE_SKIP_BOOTLOADER),
  /*sim CMD*/                                                                                                                                 
  PANEL_CREATE_ENTRY("sim_cmd_panel",              MDPPLATFORM_PANEL_SIM_CMD_PANEL,               "qcom,mdss_dsi_sim_cmd:",                   DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,  DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_SINGLE_DSI | DISP_MODE_SKIP_BOOTLOADER),
  /*sim dualdsi CMD*/                                                                                                                         
  PANEL_CREATE_ENTRY("sim_dual_cmd_panel",         MDPPLATFORM_PANEL_SIM_DUALDSI_CMD_PANEL,       "qcom,mdss_dsi_dual_sim_cmd:",              DISP_INTF_DSI, DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_DUAL_DSI   | DISP_MODE_SKIP_BOOTLOADER,  DISP_MODE_DUAL_DSI   | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_DUAL_DSI   | DISP_MODE_SKIP_BOOTLOADER),
																																		      
  /*End of Table, DO NOT ADD PANEL BELOW THIS*/                                                                                               
  PANEL_CREATE_ENTRY("",                           MDPPLATFORM_PANEL_NONE,                         "",                                        DISP_INTF_NONE,                                  DISP_TOPOLOGY_CONFIG_NONE,  DISP_TIMING_CONFIG_NONE, PLL_OVERRIDE_NONE, DISP_MODE_NONE,                                    DISP_MODE_DUAL_DSI   | DISP_MODE_SKIP_BOOTLOADER,     DISP_MODE_DUAL_DSI   | DISP_MODE_SKIP_BOOTLOADER),
};

/*===========================================================================
Function Definitions
===========================================================================*/

/**********************************************************************************************
*
* FUNCTION: PlatformClientInit()
*
* DESCRIPTION:
*   Initialize NPA client.
*
***********************************************************************************************/
MDP_Status PlatformClientInit(MDP_Display_IDType eDisplayId, Panel_PowerCtrlParams *pPowerParams)
{
  MDP_Status    Status = MDP_STATUS_OK;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: PlatformClientInit enter\n"));
  #endif
#if defined(ODM_PROJECT_HXB_SLM927D_GuangHong)    
  if (EFI_SUCCESS != ReadOdm_gpiotest_Info(StrGpiotest, sizeof (StrGpiotest))) {
    DEBUG ((EFI_D_ERROR, "guanghong Error Finding board serial\n"));
  }
  DEBUG ((EFI_D_ERROR, "wwl guanghong StrGpiotest: %s\n", StrGpiotest)); 
    uint32* meig_smem_board_id = NULL;
    meig_smem_board_id = smem_alloc(SMEM_ID_VENDOR2, sizeof(uint32));
    Get_Meige_BoardID();
    MDP_DataPartitionInit();
#endif
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
  uint32_t odm_data_valid_flag_first;
  uint32_t odm_data_valid_flag_last;
  if (EFI_SUCCESS != ReadOdm_Infomation()) {
    DEBUG ((EFI_D_ERROR, "DisplayDxe: Error callback ReadOdm_Infomation\n"));
  }
  current_lcm_number =g_project_feature_entry_t->current_lcm_number;
  default_panel_index =g_project_feature_entry_t->default_panel_index;
  dynamic_detect_flag =g_project_feature_entry_t->dynamic_detect_flag;
  odm_data_valid_flag_first =g_project_feature_entry_t->odm_data_valid_flag_first;
  odm_data_valid_flag_last =g_project_feature_entry_t->odm_data_valid_flag_last;
  odm_data_is_valid = ((odm_data_valid_flag_first==ODM_CHECK_FLAG)&&(odm_data_valid_flag_last==ODM_CHECK_FLAG))?1:0;
  if(!odm_data_is_valid){
    dynamic_detect_flag = 0;
    DEBUG ((EFI_D_ERROR, "odm data is invalid\n"));
  }
#endif

  NPAClientName aNPAClientName[MDP_DISPLAY_MAX] =
  {
    {PMIC_NPA_GROUP_ID_DISP_PRIM,     "DisplayPrim"},
    {PMIC_NPA_GROUP_ID_DISP_SEC,      "DisplaySec"},
    {PMIC_NPA_GROUP_ID_DISP_EXT_DP,   "DisplayExt"},
  };

  if (eDisplayId >= MDP_DISPLAY_MAX )
  {
    DEBUG ((EFI_D_ERROR, "DisplayDxe: Unsupported Display ID for power init.\n"));
    Status =  MDP_STATUS_FAILED;
  }
  else if (NULL == pPowerParams->sNPAClient[eDisplayId])
  {
    pPowerParams->sNPAClient[eDisplayId] = npa_create_sync_client( aNPAClientName[eDisplayId].cResourceName, aNPAClientName[eDisplayId].cClientName, NPA_CLIENT_REQUIRED); 
    
    if (NULL == pPowerParams->sNPAClient[eDisplayId])
    {
      DEBUG ((EFI_D_ERROR, "DisplayDxe: Failed to retrieve NPA Display Handle for Display ID %x.\n", eDisplayId ));
      Status =  MDP_STATUS_FAILED;
    }
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: PlatformClientInit exit\n"));
  #endif
  return Status;
}


/**********************************************************************************************
*
* FUNCTION: Panel_CheckOverride()
*
* DESCRIPTION:
*   Check if the panel was overridden by ABL (apps boot loader) and if so check 
*   if the overridden panel is supported by this platform.
*
*   This function has 1 of 3 outcomes
*   1. Panel is supported by both bootloader & kernel 
*      - Set matching xmlconfig
*   2. panel is only supported in kernel 
*      - Return dummyconfig, since sw rendering was already selected during initialization in this scenario
*   3. panel override is not set or the panel is not supported by bootloader & kernel
*      - Return FALSE to trigger panel detection
*
***********************************************************************************************/
static bool32 Panel_CheckOverride(MDP_Display_IDType eDisplayId, MDPPlatformPanelInfo *pPlatformPanel, MDPPlatformInfo *pPlatformInfo)
{
  Display_UtilsParamsType* pDisplayOverride = Display_Utils_GetParams();
  bool32                   bRet             = FALSE;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_CheckOverride enter\n"));
  #endif
  if ((NULL == pDisplayOverride))
  {
    /* do nothing */
  }
  else if ((pDisplayOverride->uFlags & (DISP_MODE_SKIP_BOOTLOADER | DISP_MODE_PANEL_NONE)))
  {
	/* panel select "none" */
        bRet = TRUE;
        pPlatformInfo->bSWRender = TRUE;
  }
  else if ((NULL != pDisplayOverride->sPrimary.psDTInfo)        &&
      (MDPPLATFORM_PANEL_NONE < pDisplayOverride->sPrimary.psDTInfo->ePanel))
  {
    // Lookup panel
    int32 i = PANEL_LIST_LENGTH(fastBootPanelList) - 1;

    while (0 <= i)
    {
      if (pDisplayOverride->sPrimary.psDTInfo->ePanel == fastBootPanelList[i].ePanel)
      {
        // Match found
        bRet = TRUE;
        pPlatformPanel->eSelectedPanel = fastBootPanelList[i].ePanel;

        if (pDisplayOverride->uFlags & DISP_MODE_SKIP_BOOTLOADER)
        {
          pPlatformInfo->bSWRender = TRUE;
          DEBUG((EFI_D_ERROR, "DisplayDxe: Panel override <%a> in skip mode\n", pDisplayOverride->sPrimary.shortName));
        }
        else
        {
          DEBUG((EFI_D_ERROR, "DisplayDxe: Panel override <%a>\n", pDisplayOverride->sPrimary.shortName));
        }
        break;
      }
      i--;
    }
  }
  else if(NULL == pDisplayOverride->sPrimary.psDTInfo)
  {
    uint32 uShortNameLen = AsciiStrLen(pDisplayOverride->sPrimary.shortName);
    if(uShortNameLen > 0)
    {
      /*panel not found in panel list, but shortName is not empty, still consider it as override*/
      pPlatformPanel->eSelectedPanel = MDPPLATFORM_PANEL_NONE;
      pPlatformInfo->bSWRender       = TRUE;
      bRet                           = TRUE;
    }
    else
    {
      /* using default panel if shortName is empty, actually the logic will never enter this branch, 
       * if shortName is empty, pDisplayOverride will be NULL.
       */
      pPlatformInfo->bSWRender = FALSE;
      bRet                     = FALSE;
    }
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: Panel_CheckOverride exit\n"));
  #endif
  return bRet;
}
  

/**********************************************************************************************
*
* FUNCTION: DynamicDSIPanelDetection()
*
* DESCRIPTION:
*   Detect DSI panels by doing a DSI read specific to each panels.
*   This function could be used as sample for OEM to detect DSI panels, 
*   it is not a complete implementation of all possible combinations of read
*   commands that could be needed for this detection.
*   
*   Return success only if a DSI panel was correctly detected and the information 
*   is updated in pPlatformParams->sPlatformPanel
*
***********************************************************************************************/
#if defined(ODM_LOGO_USE_ODM_SAVE_PANEL_INFO)
static MDP_Status DynamicDSIPanelDetection(MDPPlatformPanelInfo *pPlatformPanel, uint32 *puPanelID, PlatformDSIDetectParams *pPanelList, uint32 uPanelCnt)
{
  MDP_Status             Status                = MDP_STATUS_NOT_SUPPORTED;
  bool32                 bDumpPanelId          = FALSE;
  int i=0;
  int j=0;
  int k=0;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: DynamicDSIPanelDetection enter\n"));
  #endif
  if(dynamic_detect_flag){
  if (MDP_STATUS_OK == DSIDriver_MinimalInit())          // do minimal DSI init
  {
    uint8       panelID[PLATFORM_PANEL_ID_MAX_COMMANDS];
    uint32      uPanelIndex;
    bool32      bMatch         = FALSE;
    uint32      uPrevClkConfig = 0;

    // go through all possible panels
    uPanelCnt = current_lcm_number;
    for (uPanelIndex = 0; uPanelIndex < uPanelCnt; uPanelIndex++)
    {
      uint8     readback[DSI_READ_READBACK_SIZE];
      uint32    readSize                          = sizeof(readback);
      int       iCommandIndex                     = 0;
      uint32    uClkConfig                        = (MDPPLATFORM_PANEL_DETECT_FLAG_CLOCK_FORCEHS & pPanelList[uPanelIndex].uFlags);
      if (uPrevClkConfig != uClkConfig){
        if (MDP_STATUS_OK != DSIDriver_ConfigClockLane(uClkConfig)){
          DEBUG((EFI_D_ERROR, "Display: DSIDriver_ConfigClockLane failed\n"));
        }
        uPrevClkConfig = uClkConfig;
      }
      if (MDP_STATUS_OK != DSIDriver_RemapLane(pPanelList[uPanelIndex].uLaneRemapOrder)){
        DEBUG((EFI_D_WARN, "Display: DSIDriver_RemapLane failed\n"));
      }
      if (TRUE == bDumpPanelId){
        DsiPanelDumpRegisters();
        bDumpPanelId = FALSE;
      }
      MDP_OSAL_MEMZERO(panelID, PLATFORM_PANEL_ID_MAX_COMMANDS);

      for(i = 0; i<MIPI_ID_REG_MAX; i++){
          for (j=0; j<MIPI_ID_REG_ADDR_BYTES; j++)
              pPanelList[uPanelIndex].panelIdCommands[i].address[j] = g_project_feature_entry_t->project_panel_ic_entry_instance[uPanelIndex].project_panel_entry_instance.panel_id_cmd_data_instance[i].panel_id_reg_addr[j];
          for (k=0; k<MIPI_ID_REG_DATA_BYTES; k++)
              pPanelList[uPanelIndex].panelIdCommands[i].expectedReadback[k] = g_project_feature_entry_t->project_panel_ic_entry_instance[uPanelIndex].project_panel_entry_instance.panel_id_cmd_data_instance[i].panel_id_reg_data[k];
      }
      pPanelList[uPanelIndex].uCmdType = 0x06;
      pPanelList[uPanelIndex].uTotalRetry = 0x05;
      pPanelList[uPanelIndex].eSelectedPanel=MDPPLATFORM_PANEL_ICN9707_720P_VIDEO;
      #if defined(USE_ODM_REPLACE_ODM_DYNAMIC_DETECT_DEBUG)
      DEBUG((EFI_D_ERROR, "Dynamic-Detected enable, 0x%02x 0x%02x\n", uPanelIndex, pPanelList[uPanelIndex].panelIdCommands[0].address[0], pPanelList[uPanelIndex].panelIdCommands[0].address[1]));
      #endif

      for(iCommandIndex = 0; iCommandIndex<PLATFORM_PANEL_ID_MAX_COMMANDS; iCommandIndex++)
      {
        uint32 uRetryCount = 0;
        if ((0 == pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].address[0]) && (0 == pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].address[1]) ){
          #if defined(USE_ODM_REPLACE_ODM_DYNAMIC_DETECT_DEBUG)
          DEBUG((EFI_D_ERROR, "Display detect panel[%d]reg[%d] ivalid, break\n", uPanelIndex, iCommandIndex));
          #endif
          break;
        }
        bMatch = FALSE;
        uRetryCount = 0;
        do{
          MDP_OSAL_MEMZERO(&readback[0], readSize);
          readSize = sizeof(readback);
          Status = DSIDriver_Read(pPanelList[uPanelIndex].uCmdType, pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].address, sizeof(pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].address), readback, &readSize);
          //DEBUG((EFI_D_ERROR, "Display detect uRetryCount-%d, readSize-%d, Status-%d\n", uRetryCount, readSize, Status));
          uRetryCount++;
        } while((uRetryCount < pPanelList[uPanelIndex].uTotalRetry) && ((MDP_STATUS_OK != Status) || (0 == readSize)));
        if ((uRetryCount <= pPanelList[uPanelIndex].uTotalRetry) && (0 != readSize)){
            #if defined(USE_ODM_REPLACE_ODM_DYNAMIC_DETECT_DEBUG)
            for (unsigned char i = 0; i < readSize; i++)
                DEBUG((EFI_D_ERROR, "%02x,", readback[i]));
            for (unsigned char j = 0; j < readSize; j++)
            #endif
                DEBUG((EFI_D_ERROR, "%02x,", pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].expectedReadback[j]));
          if (0 == CompareMem(readback, pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].expectedReadback, readSize)){
            panelID[iCommandIndex] = readback[0];
            bMatch = TRUE;
          }
        }
        if(FALSE == bMatch){
          //DEBUG((EFI_D_ERROR, "dispaly>>> panle match failed !\n"));
          break;
        }
      }
      //DEBUG((EFI_D_ERROR, "Display detect stop, bMatch=%d\n", bMatch));
      if(TRUE == bMatch){
        pPlatformPanel->eSelectedPanel  = pPanelList[uPanelIndex].eSelectedPanel;
        *puPanelID = (panelID[0]<<16) | (panelID[1]<<8) | (panelID[2]);
        Status     = MDP_STATUS_OK;
        //DEBUG((EFI_D_ERROR, "Detected panel id ok, puPanelID=%08x\n", *puPanelID));
        default_panel_index = uPanelIndex;
        DEBUG((EFI_D_ERROR, "Detected panel ok, default_panel_index=%d\n", default_panel_index));
        break;
      }else{
        #if defined(USE_ODM_REPLACE_ODM_DYNAMIC_DETECT_DEBUG)
        DEBUG((EFI_D_ERROR, "Dynamic-Detected panel Failed\n"));
        #endif
        Status = MDP_STATUS_FAILED;
      }
    }
    // Close the DSI context opened in DSIDriver_MinimalInit()
    DSIDriver_Close();
  }
  }else{
    DEBUG((EFI_D_ERROR, "Dynamic-Detected disable\n"));
    Status = MDP_STATUS_FAILED;
  }

  //replace odm data: on/off command buffer, panel name
  if(odm_data_is_valid){
    panel_gpDSIInitSequenceBuffer_rows = g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.gpDSIInitSequenceBuffer_rows;
    for (i=0; i<panel_gpDSIInitSequenceBuffer_rows; i++)
    {
      panel_on_instance[i].cmd_length = g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.project_panel_on_instance[i].cmd_length;
      for(j=0;j<panel_on_instance[i].cmd_length;j++)
        panel_on_instance[i].cmd_data[j] = g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.project_panel_on_instance[i].cmd_data[j];
    }
    panel_gpDSITermSequenceBuffer_rows = g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.gpDSIInitSequenceBuffer_rows;
    for (i=0; i<panel_gpDSITermSequenceBuffer_rows; i++)
    {
      panel_off_instance[i].cmd_length = g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.project_panel_off_instance[i].cmd_length;
      for(j=0;j<panel_off_instance[i].cmd_length;j++)
        panel_off_instance[i].cmd_data[j] = g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.project_panel_off_instance[i].cmd_data[j];
    }
    AsciiStrCpy (odm_prim_panel_name, g_project_feature_entry_t->project_panel_ic_entry_instance[default_panel_index].project_panel_entry_instance.name);
  }

  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: DynamicDSIPanelDetection exit\n"));
  #endif
  return Status;
}
#else
static MDP_Status DynamicDSIPanelDetection(MDPPlatformPanelInfo *pPlatformPanel, uint32 *puPanelID, PlatformDSIDetectParams *pPanelList, uint32 uPanelCnt)
{
  MDP_Status             Status                = MDP_STATUS_NOT_SUPPORTED;
  bool32                 bDumpPanelId          = FALSE;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: DynamicDSIPanelDetection enter\n"));
  #endif
  if (MDP_STATUS_OK == DSIDriver_MinimalInit())          // do minimal DSI init
  {
    uint8       panelID[PLATFORM_PANEL_ID_MAX_COMMANDS];
    uint32      uPanelIndex;
    bool32      bMatch         = FALSE;
    uint32      uPrevClkConfig = 0; 

    // go through all possible panels
    for (uPanelIndex = 0; uPanelIndex < uPanelCnt; uPanelIndex++)
    {
      uint8     readback[DSI_READ_READBACK_SIZE];
      uint32    readSize                          = sizeof(readback);
      int       iCommandIndex                     = 0;
      uint32    uClkConfig                        = (MDPPLATFORM_PANEL_DETECT_FLAG_CLOCK_FORCEHS & 
                                                     pPanelList[uPanelIndex].uFlags);

      // Check if there is any change in the clock config and set it accordingly
      if (uPrevClkConfig != uClkConfig)
      {
        if (MDP_STATUS_OK != DSIDriver_ConfigClockLane(uClkConfig))
        {
          DEBUG((EFI_D_ERROR, "Display: DSIDriver_ConfigClockLane failed\n"));
        }
        
        uPrevClkConfig = uClkConfig;
      }

      // Reprogram the DSI lane swap based on remap order
      if (MDP_STATUS_OK != DSIDriver_RemapLane(pPanelList[uPanelIndex].uLaneRemapOrder))
      {
        DEBUG((EFI_D_WARN, "Display: DSIDriver_RemapLane failed\n"));
      }

      // Allow debug option to scan panel registers (used to help generate a uniquie panel ID for detection)
      if (TRUE == bDumpPanelId)
      {
        DsiPanelDumpRegisters();
        // Dump just once
        bDumpPanelId = FALSE;
      }

      // clear the panel ID
      MDP_OSAL_MEMZERO(panelID, PLATFORM_PANEL_ID_MAX_COMMANDS);

      #if defined(ODM_PROJECT_MC561)
       DSIDriver_Write(0x29,ili9881d_720p_video_read_id_cmd,sizeof(ili9881d_720p_video_read_id_cmd));
      #endif

      // for each possible panel ID read
      for(iCommandIndex = 0; iCommandIndex<PLATFORM_PANEL_ID_MAX_COMMANDS; iCommandIndex++)
      {
        uint32         uRetryCount = 0;

        // if read command is 0, then stop reading panel ID
        if ((0 == pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].address[0]) &&
            (0 == pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].address[1]) )
        {
          break;
        }
        // DSI read
        bMatch = FALSE;

        uRetryCount = 0;
        do
        {
          // clear the readback buffer
          MDP_OSAL_MEMZERO(&readback[0], readSize);
          readSize = sizeof(readback);
          Status = DSIDriver_Read(pPanelList[uPanelIndex].uCmdType, 
                                  pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].address, 
                                  sizeof(pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].address), 
                                  readback, 
                                  &readSize);

          uRetryCount++;
        } while((uRetryCount < pPanelList[uPanelIndex].uTotalRetry) && 
               ((MDP_STATUS_OK != Status)                           ||
                (0 == readSize)));

        if ((uRetryCount <= pPanelList[uPanelIndex].uTotalRetry) &&
            (0 != readSize))
        {
          // Read was successful, now check the data is what we expect
            DEBUG((EFI_D_ERROR, "\n====Read panel id from ID's register,readsize=%d===\n", readSize));
            for (unsigned char i = 0; i < readSize; i++)
                DEBUG((EFI_D_ERROR, "%02x,", readback[i]));
            DEBUG((EFI_D_ERROR, "\n=====Get panel id from panellist=======\n"));
            for (unsigned char j = 0; j < readSize; j++)
                DEBUG((EFI_D_ERROR, "%02x,", pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].expectedReadback[j]));
            //DEBUG((EFI_D_ERROR, "\n++++++++++++\n"));
          if (0 == CompareMem(readback, pPanelList[uPanelIndex].panelIdCommands[iCommandIndex].expectedReadback, readSize))
          {
            panelID[iCommandIndex] = readback[0];    // store the first byte of readback as panel ID
            bMatch                 = TRUE;                       // mark one panel ID matched
          }
        }

        // if any panel ID is not matched, then go to detect next panel in the list
        if(FALSE == bMatch)
        {
          DEBUG((EFI_D_ERROR, "dispaly>>> panle match failed !\n"));
          break;
        }
      }

      // if all panel IDs are matched for a specific panel, store settings and stop
      if(TRUE == bMatch)
      {
        // store matched panel configuration xml data
		/*Modify for task id 62775 start */
		#if defined(ODM_PROJECT_MC549S)
		if(uPanelIndex == 0 )  //LCD1 and LCD3 panel id
		{
   		   if( LCD_FLAG == 1)  //LCD1 and LCD3 board ID pin
     		     uPanelIndex = 2;
		}
		#endif
        pPlatformPanel->eSelectedPanel  = pPanelList[uPanelIndex].eSelectedPanel;
		DEBUG((EFI_D_ERROR, "uPanelIndex=%d\n", uPanelIndex));
		/*Modify for task id 62775 end */

        // return the final combined panel ID
        *puPanelID = (panelID[0]<<16) | (panelID[1]<<8) | (panelID[2]);
        Status     = MDP_STATUS_OK;
        DEBUG((EFI_D_ERROR, "Detected panel id:%08x\n", *puPanelID));
        break;
      }
      else
      {
        DEBUG((EFI_D_ERROR, "Dynamic-Detected panel Failed\n"));
        Status = MDP_STATUS_FAILED;
      }
    }

    // Close the DSI context opened in DSIDriver_MinimalInit()
    DSIDriver_Close();
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: DynamicDSIPanelDetection exit\n"));
  #endif
  return Status;
}
#endif
/**********************************************************************************************
*
* FUNCTION: PlatformConfigRemap()
*
* DESCRIPTION:
*   Remapping of the platform configuration enumeration based on platform properties.
*
***********************************************************************************************/
static MDPPlatformConfigType PlatformConfigRemap(MDPPlatformInfo *pPlatformConfig, MDPPlatformConfigType eConfig)
{
  MDPPlatformConfigType eRemappedConfig;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: PlatformConfigRemap enter\n"));
  #endif
  // In SW render mode bypass all configuration that manipulate the hardware
  if ((NULL !=  pPlatformConfig) && 
      (TRUE == pPlatformConfig->bSWRender))
  {
    switch (eConfig)
    {
      case MDPPLATFORM_CONFIG_POWERUP:
      case MDPPLATFORM_CONFIG_POWERDOWN:
      case MDPPLATFORM_CONFIG_SETBACKLIGHT:
      case MDPPLATFORM_CONFIG_RESETPANEL:
      case MDPPLATFORM_CONFIG_SETGPIOSTATE:
        
        // In SW render mode don't execute these hardware configurations
        eRemappedConfig = MDPPLATFORM_CONFIG_BYPASS;
        
        break;
     default:
      
        // Default mapping (output = input)
        eRemappedConfig = eConfig;
        
        break;
   }
 }
 else
 {
    // Default mapping (output = input)
    eRemappedConfig = eConfig;
 }
 #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: PlatformConfigRemap exit\n"));
  #endif
 return eRemappedConfig;
}


/**********************************************************************************************
*
* FUNCTION: MDPPlatformConfigure()
*
* DESCRIPTION:
*   The function is used to configure display, control power and brightness etc.
*
***********************************************************************************************/
MDP_Status MDPPlatformConfigure(MDP_Display_IDType eDisplayId, MDPPlatformConfigType eConfig, MDPPlatformParams *pPlatformParams)
{
  MDP_Status               eStatus               = MDP_STATUS_OK;
  MDPPlatformConfigType    ePlatformConfig;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: MDPPlatformConfigure enter\n"));
  #endif
  /* Static information, initial once during the first call */
  static bool32                 bInitFlag        = FALSE;
  static bool32                 bDetectPanel     = FALSE;
  static bool32                 bPanelConfigDone = FALSE;
  static MDPPlatformInfo        sPlatformInfo;
  static Panel_PowerCtrlParams  sPanelPowerCtrl;
  static MDPPlatformPanelInfo   sPlatformPanel;

  if (FALSE == bInitFlag)
  {
    MDP_OSAL_MEMZERO(&sPlatformInfo,    sizeof(MDPPlatformInfo));
    MDP_OSAL_MEMZERO(&sPanelPowerCtrl,  sizeof(Panel_PowerCtrlParams));
    MDP_OSAL_MEMZERO(&sPlatformPanel,   sizeof(MDPPlatformPanelInfo));
    bInitFlag = TRUE;
  }

  // Get remapped platform configuration enum
  ePlatformConfig = PlatformConfigRemap(&sPlatformInfo, eConfig);

  // Read the platform ID once
  if (FALSE == sPlatformInfo.bPlatformDetected)
  {
    if (MDP_STATUS_OK == ReadPlatformIDAndChipID(&sPlatformInfo.sEFIPlatformType, &sPlatformInfo.sEFIChipSetId, &sPlatformInfo.sEFIChipSetFamily))
    {
      UINT32 uPanelOverride = 0;  

      sPlatformInfo.bPlatformDetected = TRUE;

      // Read the display panel ID override, it will be checked later during detection
      if ((MDP_STATUS_OK  == MDP_Display_GetVariable_Integer (PANEL_OVERRIDE_STRINGNAME, &uPanelOverride)) &&
          (uPanelOverride  > 0))
      {
        sPlatformInfo.uPanelIdOverride = (uint32) uPanelOverride;
      }
    }
  }

  switch (ePlatformConfig)
  {
  case MDPPLATFORM_CONFIG_SW_RENDERER:

    /* Setup display panel configurations according to CDT */
    if (FALSE == bPanelConfigDone)
    {
        SetupPlatformPanelConfig(eDisplayId, &sPlatformPanel, &sPlatformInfo, &bDetectPanel);
        bPanelConfigDone = TRUE;
        if (MDP_STATUS_OK != FindPanelIndex(&sPlatformPanel))
        {
            DEBUG((EFI_D_ERROR, "DisplayDxe: FindPanelIndex: No Panel Id=%d found\n", sPlatformPanel.eSelectedPanel));
        }
    }

    if (NULL == pPlatformParams)
    {
      eStatus = MDP_STATUS_BAD_PARAM;
    }
    else if (TRUE == sPlatformInfo.bSWRender)
    {
      // SW Render mode is enabled already, just return the status
      pPlatformParams->sPlatformInfo.bSWRender = TRUE;
    }
    else if ((EFI_PLATFORMINFO_TYPE_UNKNOWN == sPlatformInfo.sEFIPlatformType.platform) ||
             (EFI_PLATFORMINFO_TYPE_VIRTIO  == sPlatformInfo.sEFIPlatformType.platform) ||
             (TRUE == pPlatformParams->sPlatformInfo.bSWRenderOverrride) ||
             (TRUE == PcdGetBool(PcdDisplayForceSwRenderer)))
    {
      // Force SW render mode for emulation and unknown platforms
      pPlatformParams->sPlatformInfo.bSWRender = TRUE;
      // Store that an override has been requested by the caller
      sPlatformInfo.bSWRenderOverrride         = pPlatformParams->sPlatformInfo.bSWRenderOverrride;
      // Cache that SW Rendering is enabled
      sPlatformInfo.bSWRender                  = TRUE;
      DEBUG((EFI_D_ERROR, "DisplayDxe: SW renderer mode enabled!\n"));
    }
    else
    {
      // Force SW render mode off
      sPlatformInfo.bSWRender                  = FALSE;      
      // Report SW render mode is disabled
      pPlatformParams->sPlatformInfo.bSWRender = FALSE;
    }
    break;
  case MDPPLATFORM_CONFIG_GETPANELCONFIG:
    {
      if (NULL == pPlatformParams)
      {
        eStatus = MDP_STATUS_BAD_PARAM;
      }
      else
      {
        // Retrieve panel configuration (could be dependent on the interface)
        switch (eDisplayId)
        {
        case MDP_DISPLAY_PRIMARY:
          {
            uint32                    uPanelID   = 0;
            PlatformDSIDetectParams  *pPanelList = &uefiPanelList[0];
            uint32                    uPanelCnt  = PANEL_LIST_LENGTH(uefiPanelList);

            if ((TRUE          == bDetectPanel) &&
                (MDP_STATUS_OK == DynamicDSIPanelDetection(&sPlatformPanel, &uPanelID, pPanelList, uPanelCnt)))
            {
              /* Detected */
              sPlatformPanel.uPanelId       = uPanelID;
              sPlatformInfo.uPrimaryPanelId = uPanelID;

              /*
               * need redo mapping eSelectedPanle to uSelectedPanleIndex in case of newer
               * eSelectedPanel detected 
               */
              if (MDP_STATUS_OK != FindPanelIndex(&sPlatformPanel))
              {
                  DEBUG((EFI_D_ERROR, "DisplayDxe: FindPanelIndex: No Panel Id=%d found\n", sPlatformPanel.eSelectedPanel));
              }
            }

            // Get the panel xml configurations.
            if(MDP_STATUS_OK != GetPanelXmlConfig(&sPlatformPanel))
            {
              pPlatformParams->sPlatformPanel.pPanelXMLConfig = (int8 *)dummy_xmldata;
              pPlatformParams->sPlatformPanel.uConfigSize     = sizeof (dummy_xmldata);
              pPlatformParams->sPlatformPanel.eSelectedPanel  = sPlatformPanel.eSelectedPanel;
            }
            else
            {
              /* Copy the panel configurations to pPlatformParams->sPlatformPanel */
              MDP_OSAL_MEMCPY(&pPlatformParams->sPlatformPanel, &sPlatformPanel, sizeof(MDPPlatformPanelInfo));
            }
          }
          break;
  
        case MDP_DISPLAY_EXTERNAL: 
          switch (PcdGet32(PcdExtDisplayType))
          {
            case PCD_EXTERNAL_DISPLAY_DP:
              pPlatformParams->sDPConfig.bInvertPlugPolarity = DP_USBPlugInvertedOrientation();
              
              // For Nazgul, DP Phy lane to pad connection is the reverse of DP alt mode over usb type-c spec defined mapping
              pPlatformParams->sDPConfig.bReversePhyDataPath = TRUE;
              break;
          
            default:
              break;
          }
          break;
  
        default:
          break;
        }
      }
    }
    break;
  
  case MDPPLATFORM_CONFIG_POWERUP:
    {
      switch (eDisplayId)
      {
      case MDP_DISPLAY_PRIMARY:
        // Config based on the platform
        switch (sPlatformInfo.sEFIPlatformType.platform)
        {
        case EFI_PLATFORMINFO_TYPE_CDP:
        case EFI_PLATFORMINFO_TYPE_MTP:
        case EFI_PLATFORMINFO_TYPE_QRD:
        case EFI_PLATFORMINFO_TYPE_IDP:
		case EFI_PLATFORMINFO_TYPE_ATP:
        {
          // Primary Power Sequence
          if (NULL != sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_PowerUp)
          {
            if (MDP_STATUS_OK != (eStatus = sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_PowerUp(eDisplayId, &sPanelPowerCtrl)))
            {
              DEBUG((EFI_D_WARN, "DisplayDxe: Primary Power Up Sequence failed (%d)\n", eStatus));
            }
          }

          if (NULL != sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Peripheral_Power)
          {
            if (MDP_STATUS_OK != (eStatus = sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Peripheral_Power(eDisplayId, &sPanelPowerCtrl, TRUE)))
            {
              DEBUG((EFI_D_WARN, "DisplayDxe: Secondary Power Up Sequence failed (%d)\n", eStatus));
            }
          }
          break;

        }
        default:
          break;
        }
        break;

      case MDP_DISPLAY_EXTERNAL:
        // Config based on the platform
        switch (sPlatformInfo.sEFIPlatformType.platform)
        {
        case EFI_PLATFORMINFO_TYPE_CDP:
        case EFI_PLATFORMINFO_TYPE_MTP:
        case EFI_PLATFORMINFO_TYPE_QRD:
        case EFI_PLATFORMINFO_TYPE_IDP:
		case EFI_PLATFORMINFO_TYPE_ATP:
          eStatus = ExternalPanel_Default_PowerUp(eDisplayId, &sPanelPowerCtrl);
          break;

        default:
          break;
        }
        break;

      default:
        break;
      }
    }
    break;
    case MDPPLATFORM_CONFIG_GETPANELDTINFO:
    {
      if (NULL == pPlatformParams)
      {
        eStatus = MDP_STATUS_BAD_PARAM;
      }
      else
      {
        pPlatformParams->psPanelDTInfo = (PanelDTInfoType*)&fastBootPanelList;
      }
      break;
  
    }
    case MDPPLATFORM_CONFIG_GETPANELLIST:
      {
        if (NULL == pPlatformParams)
        {
          eStatus = MDP_STATUS_BAD_PARAM;
        }
        else
        {
          uint32 i = 0;
          
          while (MDPPLATFORM_PANEL_NONE != fastBootPanelList[i].ePanel)
          {
            //Copy Panel ID
            pPlatformParams->sPanelList.ePanel[i] = fastBootPanelList[i].ePanel;
            i++; 
          }
  
          pPlatformParams->sPanelList.uCount = i;
        }
      }
      break;
    
  case MDPPLATFORM_CONFIG_GETPANELSUPPORTFLAGS:
    {
      if (NULL == pPlatformParams)
      {
        eStatus = MDP_STATUS_BAD_PARAM;
      }
      else
      {
        //Lookup panel
        int32 i = PANEL_LIST_LENGTH(fastBootPanelList) - 1;
        while (0 <= i)
        {
          if (pPlatformParams->sPanelSupport.ePanel == fastBootPanelList[i].ePanel)
          {
            if ((DISP_TOPOLOGY_CONFIG_NONE == pPlatformParams->sPanelSupport.uModeIndex) ||
                (pPlatformParams->sPanelSupport.uModeIndex > DISPLAY_MODE_MAX))
            {
              pPlatformParams->sPanelSupport.uFlags = fastBootPanelList[i].uModeFlags[0];
            }
            else
            {
              pPlatformParams->sPanelSupport.uFlags = fastBootPanelList[i].uModeFlags[pPlatformParams->sPanelSupport.uModeIndex-1];
            }
            break;
          }
          i--;
        }
      }
    }
    break;
  case MDPPLATFORM_CONFIG_POWERDOWN:
    {
      // Handle power down
      switch (eDisplayId)
      {
      case MDP_DISPLAY_PRIMARY:
  
        // Config based on the platform
        switch (sPlatformInfo.sEFIPlatformType.platform)
        {
        case EFI_PLATFORMINFO_TYPE_CDP:
        case EFI_PLATFORMINFO_TYPE_MTP:
        case EFI_PLATFORMINFO_TYPE_QRD:
        case EFI_PLATFORMINFO_TYPE_IDP:
		case EFI_PLATFORMINFO_TYPE_ATP:
          if (NULL != sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_PowerDown)
          {
            if (MDP_STATUS_OK != (eStatus = sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_PowerDown(eDisplayId, &sPanelPowerCtrl)))
            {
              DEBUG((EFI_D_WARN, "DisplayDxe: Primary Power Down Sequence failed (%d)\n", eStatus));
            }
          }

          /* Secondary Power Sequence */
          if (NULL != sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Peripheral_Power)
          {
            if (MDP_STATUS_OK != (eStatus = sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Peripheral_Power(eDisplayId, &sPanelPowerCtrl, FALSE)))
            {
              DEBUG((EFI_D_WARN, "DisplayDxe: Secondary Power Down Sequence failed (%d)\n", eStatus));
            }
          }

          sPanelPowerCtrl.bBacklightEnabled = FALSE; /* wled is turned off */
          break;

        default:
          break;
        }
        break;

      case MDP_DISPLAY_EXTERNAL:
        // Config based on the platform
        switch (sPlatformInfo.sEFIPlatformType.platform)
        {
        case EFI_PLATFORMINFO_TYPE_CDP:
        case EFI_PLATFORMINFO_TYPE_MTP:
        case EFI_PLATFORMINFO_TYPE_QRD:
        case EFI_PLATFORMINFO_TYPE_IDP:
		case EFI_PLATFORMINFO_TYPE_ATP:
          eStatus = ExternalPanel_Default_PowerDown(eDisplayId, &sPanelPowerCtrl);
          break;
        default:
          break;
        }
        break;
      default:
        break;
      }
    }
    break;

  case MDPPLATFORM_CONFIG_SETBACKLIGHT:
    {
      if (NULL == pPlatformParams)
      {
        eStatus = MDP_STATUS_BAD_PARAM;
      }
      else
      {
        // Handle backlight level
        switch (eDisplayId)
        {
        case MDP_DISPLAY_PRIMARY:
          switch (sPlatformInfo.sEFIPlatformType.platform)
          {
          case EFI_PLATFORMINFO_TYPE_CDP:
          case EFI_PLATFORMINFO_TYPE_MTP:
          case EFI_PLATFORMINFO_TYPE_QRD:
          case EFI_PLATFORMINFO_TYPE_IDP:
          case EFI_PLATFORMINFO_TYPE_ATP:
            if (FALSE == sPanelPowerCtrl.bBacklightEnabled)
            {
              if (NULL != sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Brightness_Enable)
              {
                if (MDP_STATUS_OK != (eStatus = sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Brightness_Enable(eDisplayId, &sPanelPowerCtrl)))
                {
                  DEBUG((EFI_D_WARN, "MDPPlatformConfig: Backlight enabled failed\n"));
                }
              }

              sPanelPowerCtrl.bBacklightEnabled = TRUE;
            }

            if (NULL != sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Brightness_Level)
            {
              if (MDP_STATUS_OK != (eStatus = sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Brightness_Level(eDisplayId, &pPlatformParams->sBacklightConfig)))
              {
                DEBUG((EFI_D_WARN, "MDPPlatformConfig: Backlight level control failed\n"));
              }
            }
            break;

          default:
            break;
          }
          break;
        case MDP_DISPLAY_EXTERNAL:
          eStatus = MDP_STATUS_NOT_SUPPORTED;
          break;
        default:
          break;
        }
      }
    }
    break;

  case MDPPLATFORM_CONFIG_GETPANELID:
    {
    }
    break;

  case MDPPLATFORM_CONFIG_GETPLATFORMINFO:
    {
      if (NULL == pPlatformParams)
      {
        eStatus = MDP_STATUS_BAD_PARAM;
      }
      else
      {
        //
        // Return platform information
        //
        MDP_OSAL_MEMCPY(&pPlatformParams->sPlatformInfo, &sPlatformInfo, sizeof(MDPPlatformInfo));
      }
    }
    break;

  case MDPPLATFORM_CONFIG_RESETPANEL:
    {
      if (NULL == pPlatformParams)
      {
        eStatus = MDP_STATUS_BAD_PARAM;
      }
      else
      {
         if (pPlatformParams->sPlatformPanelReset.uResetGpio == 0)
         {
           sPanelPowerCtrl.uResetGpio = DEFAULT_DISP_RESET_GPIO;
           pPlatformParams->sPlatformPanelReset.uResetGpio = DEFAULT_DISP_RESET_GPIO;
         }
         else 
         {
           sPanelPowerCtrl.uResetGpio = pPlatformParams->sPlatformPanelReset.uResetGpio;
         }
         switch (eDisplayId)
         {
         case MDP_DISPLAY_PRIMARY:
  
           // Config based on the platform
           switch (sPlatformInfo.sEFIPlatformType.platform)
           {
           case EFI_PLATFORMINFO_TYPE_CDP:
           case EFI_PLATFORMINFO_TYPE_MTP:
           case EFI_PLATFORMINFO_TYPE_QRD:
           case EFI_PLATFORMINFO_TYPE_IDP:
		   case EFI_PLATFORMINFO_TYPE_ATP:
             if (NULL != sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Reset)
             {
               if (MDP_STATUS_OK != (eStatus = sMDPPlatformPanelFunction[sPlatformPanel.uSelectedPanelIndex].pPanel_Reset(&pPlatformParams->sPlatformPanelReset)))
               {
                DEBUG((EFI_D_WARN, "MDPPlatformConfig: Panel reset failed (%d)\n", eStatus));
               }
             }
             break;
           default:
             break;
           }
  
           break;
         case MDP_DISPLAY_EXTERNAL:
           eStatus = MDP_STATUS_NOT_SUPPORTED;
           break;
         default:
           break;
         }
      }
    }
    break;

  case MDPPLATFORM_CONFIG_SETGPIOSTATE:
    {
      if (NULL == pPlatformParams)
      {
        eStatus = MDP_STATUS_BAD_PARAM;
      }
      else
      {
        eStatus = SetDefaultGPIOState(&pPlatformParams->sGPIOState);
      }
    }
    break;

  case MDPPLATFORM_CONFIG_GETPANELXMLINFO:
    {
      if (NULL == pPlatformParams)
      {
        eStatus = MDP_STATUS_BAD_PARAM;
      }
      else
      {
        // Return the raw xml information if it is within range.
        if (pPlatformParams->sPanelXMLInfo.uIndex >= PANEL_LIST_LENGTH(uefiPanelList))
        {
          eStatus = MDP_STATUS_FAILED;
        }
        else
        {
          MDPPlatformPanelInfo sPlatformPanelInfo;

          MDP_OSAL_MEMZERO(&sPlatformPanelInfo, sizeof(MDPPlatformPanelInfo));
          sPlatformPanelInfo.eSelectedPanel = uefiPanelList[pPlatformParams->sPanelXMLInfo.uIndex].eSelectedPanel;
          if (MDP_STATUS_OK != FindPanelIndex(&sPlatformPanelInfo))
          {
              DEBUG((EFI_D_ERROR, "DisplayDxe: GETPANELXMLINFO: FindPanelIndex: No Panel Id=%d found\n", sPlatformPanelInfo.eSelectedPanel));
          }

          if(MDP_STATUS_OK == GetPanelXmlConfig(&sPlatformPanelInfo))
          {
            pPlatformParams->sPanelXMLInfo.pPanelXMLConfig = (int8*)sPlatformPanelInfo.pPanelXMLConfig;
            pPlatformParams->sPanelXMLInfo.uPanelXMLSize   = sPlatformPanelInfo.uConfigSize;
          }
          else
          {
            pPlatformParams->sPanelXMLInfo.pPanelXMLConfig = (int8 *)dummy_xmldata;
            pPlatformParams->sPanelXMLInfo.uPanelXMLSize   = sizeof (dummy_xmldata);
          }
        }
      }
    }
    break;

  case MDPPLATFORM_CONFIG_BYPASS:
    {
      // SW Render Bypass mode
      eStatus = MDP_STATUS_OK;
    }
    break; 

  default:
    eStatus = MDP_STATUS_BAD_PARAM;
    break;
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: MDPPlatformConfigure exit\n"));
  #endif
  return eStatus;
}


/*===========================================================================
Private Function Definitions
===========================================================================*/

/**********************************************************************************************
*
* FUNCTION: ReadPlatformIDAndChipID()
*
* DESCRIPTION:
*   Read the platform info.
*
***********************************************************************************************/
static MDP_Status ReadPlatformIDAndChipID(EFI_PLATFORMINFO_PLATFORM_INFO_TYPE *pPlatformInfo, EFIChipInfoIdType *pChipSetId, EFIChipInfoFamilyType *pChipSetFamily)
{
  MDP_Status                           eStatus                = MDP_STATUS_OK;
  EFI_PLATFORMINFO_PROTOCOL            *hPlatformInfoProtocol;
  EFI_CHIPINFO_PROTOCOL                *hChipInfoProtocol;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: ReadPlatformIDAndChipID enter\n"));
  #endif
  if (EFI_SUCCESS == gBS->LocateProtocol(&gEfiPlatformInfoProtocolGuid,
                                         NULL,
                                         (VOID **)&hPlatformInfoProtocol))
  {
    if (EFI_SUCCESS != hPlatformInfoProtocol->GetPlatformInfo(hPlatformInfoProtocol, pPlatformInfo))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: gEfiPlatformInfoProtocolGuid->GetPlatformInfo() failed.\n"));

      eStatus = MDP_STATUS_FAILED;
    }
  }
  else
  {
    DEBUG((EFI_D_WARN, "DisplayDxe: gEfiPlatformInfoProtocolGuid protocol failed.\n"));

    eStatus = MDP_STATUS_FAILED;
  }

  if (EFI_PLATFORMINFO_TYPE_UNKNOWN == pPlatformInfo->platform)
  {
    pPlatformInfo->platform = EFI_PLATFORMINFO_TYPE_VIRTIO;
  }

  // Read the chipset ID
  if (EFI_SUCCESS == gBS->LocateProtocol(&gEfiChipInfoProtocolGuid,
                                         NULL,
                                         (VOID **)&hChipInfoProtocol))
  {
    if (EFI_SUCCESS != hChipInfoProtocol->GetChipId(hChipInfoProtocol, pChipSetId))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: gEfiChipInfoProtocolGuid->GetChipId() failed. \n"));

      eStatus = MDP_STATUS_FAILED;
    }

    if (EFI_SUCCESS != hChipInfoProtocol->GetChipFamily(hChipInfoProtocol, pChipSetFamily))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: gEfiChipInfoProtocolGuid->GetChipFamily() failed. \n"));

      eStatus = MDP_STATUS_FAILED;
    }
  }
  else
  {
    DEBUG((EFI_D_WARN, "DisplayDxe: gEfiChipInfoProtocolGuid protocol failed.\n"));

    eStatus = MDP_STATUS_FAILED;
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: ReadPlatformIDAndChipID exit\n"));
  #endif
  return eStatus;
}


/**********************************************************************************************
*
* FUNCTION: SetDefaultGPIOState()
*
* DESCRIPTION:
*   The function toggles a list of GPIO's based on the requested configuration.
*
****************************************************************************/
static MDP_Status SetDefaultGPIOState(GpioStateType *pGPIOList)
{
  MDP_Status          eStatus = MDP_STATUS_OK;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: SetDefaultGPIOState enter\n"));
  #endif
  if ((NULL == pGPIOList) ||
      (NULL == pGPIOList->pGPIOList))
  {
    eStatus = MDP_STATUS_BAD_PARAM;
  }
  else
  {
    // Handle each type of GPIO differently
    switch (pGPIOList->eGPIOType)
    {
      case MDPPLATFORM_GPIOTYPE_TLMM:
         {
           EFI_TLMM_PROTOCOL   *TLMMProtocol;        

           if (EFI_SUCCESS == gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void**)&TLMMProtocol))
           {
             uint32 uCount;          

             // Loop the list to configure all GPIOs.
             for (uCount=0;uCount<pGPIOList->uListSize;uCount++)
             {
                // Only try to program GPIOs that are within range, TLMM Macro (EFI_GPIO_CFG) supports up to 0x3FF
                if (pGPIOList->pGPIOList[uCount] < 0x3FF) 
                {
                  uint32 uValue = (pGPIOList->uState>0)?GPIO_HIGH_VALUE:GPIO_LOW_VALUE;
                  
                  // Setup GPIO
                  if (EFI_SUCCESS != TLMMProtocol->ConfigGpio((UINT32)EFI_GPIO_CFG(pGPIOList->pGPIOList[uCount], 0, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_2MA), TLMM_GPIO_ENABLE))
                  {
                    DEBUG((EFI_D_ERROR, "DisplayDxe: Error configuring TLMM GPIO%d\n", uCount));

                  }

                  // Setup Output
                  if (EFI_SUCCESS != TLMMProtocol->GpioOut((UINT32)EFI_GPIO_CFG(pGPIOList->pGPIOList[uCount], 0, GPIO_OUTPUT, GPIO_NO_PULL, GPIO_2MA), uValue))
                  {
                    DEBUG((EFI_D_ERROR, "DisplayDxe: Error configuring TLMM GPIO%d\n", uCount));
                  }              
                }
             }
           }
           else
           {
             eStatus = MDP_STATUS_NO_RESOURCES;
           }
         }
         break;
	   case MDPPLATFORM_GPIOTYPE_PMIC:
         {
           EFI_QCOM_PMIC_GPIO_PROTOCOL  *PmicGpioProtocol = NULL;
		   
           if (EFI_SUCCESS != gBS->LocateProtocol(&gQcomPmicGpioProtocolGuid, NULL, (VOID **)&PmicGpioProtocol))
           {
             DEBUG((EFI_D_ERROR, "DisplayDxe: Locate PMIC GPIO protocol failed!\n"));
             eStatus = MDP_STATUS_NO_RESOURCES;
           }
           else if (NULL == PmicGpioProtocol)
           {
             eStatus = MDP_STATUS_NO_RESOURCES;
           }
           else
           {
             uint32 uCount = 0;
             uint32 uValue = 0;
		   
             // Loop the list to configure all GPIOs.
             for (uCount=0;uCount<pGPIOList->uListSize;uCount++)
             {
               // Only try to program GPIOs that are within range, TLMM Macro (EFI_GPIO_CFG) supports up to 0x3FF
               if (pGPIOList->pGPIOList[uCount] < 0x3FF)
               {
                 uValue = (pGPIOList->uState>0) ? EFI_PM_GPIO_OUT_BUFFER_HIGH : EFI_PM_GPIO_OUT_BUFFER_LOW;
		   
                 PmicGpioProtocol->ConfigDigitalOutput(PM632_INDEX,
                                                      (EFI_PM_GPIO_WHICH_TYPE)(pGPIOList->pGPIOList[uCount] - 1),
                                                       EFI_PM_GPIO_OUT_BUFFER_CONFIG_CMOS,
                                                       EFI_PM_GPIO_VIN1,
                                                       EFI_PM_GPIO_SOURCE_GND,
                                                       uValue,
                                                       1
                                                      );
               }
             }
           }
         }  
        break;
      default:
          // Others (PMIC, PMI) not supported
         break;
    }
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: SetDefaultGPIOState exit\n"));
  #endif
  return eStatus;
}

/**********************************************************************************************
*
* FUNCTION: FindPanelIndex()
*
* DESCRIPTION:
*   The function convert panel id into Index to panel table index
*
***********************************************************************************************/
static MDP_Status FindPanelIndex(MDPPlatformPanelInfo *pPlatformPanel)
{
    MDP_Status eStatus                        = MDP_STATUS_NO_RESOURCES;
    MDPPlatformPanelFunctionTable *panelTable = sMDPPlatformPanelFunction;
    UINT32  uIndex                            = 0;
    #if defined(USE_UEFI_FUNC_DEBUG)
    DEBUG((EFI_D_ERROR, "DisplayDxe: FindPanelIndex enter\n"));
    #endif
    for (uIndex = 0; uIndex < MDPPLATFORM_PANEL_MAX; uIndex++)
    {
        if (panelTable == NULL)
        {
             break;
        }
        else if (panelTable->ePanelSelected == pPlatformPanel->eSelectedPanel)
        {
             pPlatformPanel->uSelectedPanelIndex = uIndex;
             eStatus     = MDP_STATUS_OK;
             break;
        }
        panelTable++;
    }
    #if defined(USE_UEFI_FUNC_DEBUG)
    DEBUG((EFI_D_ERROR, "DisplayDxe: FindPanelIndex exit\n"));
    #endif
    return eStatus;
}


/**********************************************************************************************
*
* FUNCTION: GetPanelXmlConfig()
*
* DESCRIPTION:
*   The function can get the panel xml configurations.
*
***********************************************************************************************/
static MDP_Status GetPanelXmlConfig (MDPPlatformPanelInfo *pPlatformPanel)
{
  MDP_Status    eStatus            = MDP_STATUS_OK;
  UINT32        uRetSize           = 0;
  UINT8        *pFileBuffer        = NULL;
  UINT32        uBufferSize        = 0;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: GetPanelXmlConfig enter\n"));
  #endif

  if ((NULL                  == pPlatformPanel) ||
      (MDPPLATFORM_PANEL_MAX <= pPlatformPanel->uSelectedPanelIndex))
  {
    eStatus = MDP_STATUS_NO_RESOURCES;
  }
  else if (NULL == sMDPPlatformPanelFunction[pPlatformPanel->uSelectedPanelIndex].pPanelXml)
  {
    eStatus = MDP_STATUS_NO_RESOURCES;
  }
  else if (EFI_SUCCESS != Display_Utils_LoadFile(sMDPPlatformPanelFunction[pPlatformPanel->uSelectedPanelIndex].pPanelXml,
                                                &pFileBuffer,
                                                &uBufferSize,
                                                &uRetSize))
  {
    eStatus = MDP_STATUS_FAILED;
  }
  else if (NULL != pFileBuffer)
  {
    pPlatformPanel->pPanelXMLConfig = (int8 *)pFileBuffer;
    pPlatformPanel->uConfigSize     = uRetSize;
  }
  else
  {
    /* Read null from the file, just return with fail status */
    eStatus = MDP_STATUS_FAILED;
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: GetPanelXmlConfig exit\n"));
  #endif
  return eStatus;
}


/**********************************************************************************************
*
* FUNCTION: SetupPlatformPanelConfig()
*
* DESCRIPTION:
*   The function can get the display panel that is being used.
*
***********************************************************************************************/
static void SetupPlatformPanelConfig(MDP_Display_IDType    eDisplayId,
                                     MDPPlatformPanelInfo *pPlatformPanel,
                                     MDPPlatformInfo      *pPlatformInfo,
                                     bool32               *pDetectPanel)
{
  PlatformDSIDetectParams *pPanelList = NULL;
  uint32                   uPanelCnt  = 0;
  uint32                   uPanelID   = 0;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: SetupPlatformPanelConfig enter\n"));
  #endif
  if (NULL == pPlatformPanel)
  {
    DEBUG((EFI_D_ERROR, "DisplayDxe: The platform panel info is NULL\n"));
  }
  else if (TRUE == Panel_CheckOverride(eDisplayId, pPlatformPanel, pPlatformInfo))
  {
    //Use configuration set by panel override
  }
  else if (TRUE == pPlatformInfo->bSWRender)
  {
    //use dummy panel for sw rendering
    pPlatformPanel->eSelectedPanel = MDPPLATFORM_PANEL_NONE;
  }
  else
  {
    // Parse sub-revision specific info to determine the platform type
    uint32 uHardwareVersionSubtype = pPlatformInfo->sEFIPlatformType.subtype;

    // Report the proper information depending on the display.
    switch (pPlatformInfo->sEFIPlatformType.platform)
    {
    case EFI_PLATFORMINFO_TYPE_CDP:
    case EFI_PLATFORMINFO_TYPE_MTP:
    case EFI_PLATFORMINFO_TYPE_IDP:
    case EFI_PLATFORMINFO_TYPE_QRD:
        if (uHardwareVersionSubtype == 0x05)
        {
          TLMM_ValueType  eGpioValue = GPIO_HIGH_VALUE;

          if ((EFI_SUCCESS     == GetDisplayGpioValue(RB2_PANEL_SWITCH_GPIO, &eGpioValue)) &&
             (GPIO_LOW_VALUE  == eGpioValue))
          {
             pPlatformPanel->eSelectedPanel = MDPPLATFORM_PANEL_EXT_BRIDGE_1080P_VIDEO;
          }
          else
          {
            pPlatformPanel->eSelectedPanel = MDPPLATFORM_PANEL_ILI9881C_720P_VIDEO;
          }
          break;
       }
    case EFI_PLATFORMINFO_TYPE_ATP:
      pPanelList = &uefiPanelList[0]; // Panel #0 -  TD4330 single dsi video fhd
      uPanelCnt  = PANEL_LIST_LENGTH(uefiPanelList);

      // If the panel ID override is enabled and within range, force that panel configuration.
      if ((pPlatformInfo->uPanelIdOverride & PANEL_OVERRIDE_ENABLE_MASK) &&
          (PANEL_OVERRIDE_PANELID(pPlatformInfo->uPanelIdOverride) < uPanelCnt))
      {
        pPanelList                     = &uefiPanelList[PANEL_OVERRIDE_PANELID(pPlatformInfo->uPanelIdOverride)];
        DEBUG((EFI_D_ERROR, "DisplayDxe: Panel override enabled (Index: %d ID:0x%x)\n", PANEL_OVERRIDE_PANELID(pPlatformInfo->uPanelIdOverride), uPanelID));
      }
      else if (uHardwareVersionSubtype == 0x03)  //#panel 2: nt36525 truly video panel
      {
        pPanelList = &uefiPanelList[2]; 
        uPanelCnt  = 1;
      }
      else
      {
        // No override and it is not SW render - select default panel for power up and trigger dynamic detection
        *pDetectPanel                  = TRUE;
      }

      pPlatformPanel->eSelectedPanel   = pPanelList->eSelectedPanel;
      #if defined(ODM_PROJECT_MC561)||defined(ODM_PROJECT_MC541) || defined(ODM_PROJECT_MT5610)
      uPanelID                         = ((pPanelList->panelIdCommands[0].expectedReadback[0] << 16) |
                                          (pPanelList->panelIdCommands[1].expectedReadback[0] << 8) |
                                           pPanelList->panelIdCommands[2].expectedReadback[0]);
      #else
      uPanelID                         = ((pPanelList->panelIdCommands[1].expectedReadback[0] << 8) |
                                            pPanelList->panelIdCommands[2].expectedReadback[0]);
      #endif
      pPlatformPanel->uPanelId         = uPanelID;
      pPlatformInfo->uPrimaryPanelId   = uPanelID;
      break;

    case EFI_PLATFORMINFO_TYPE_RUMI:
    default:
      pPlatformPanel->eSelectedPanel = MDPPLATFORM_PANEL_NONE;
        break;
      }
   }
   #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: SetupPlatformPanelConfig exit\n"));
  #endif
}

/**********************************************************************************************
*
* FUNCTION: GetDisplayGpioValue()
*
* DESCRIPTION:
*   The function can get the display gpio value.
*
***********************************************************************************************/
static EFI_STATUS GetDisplayGpioValue(uint32 uGpioNum, TLMM_ValueType *pGpioValue)
{
  EFI_STATUS           eStatus       = EFI_SUCCESS;
  EFI_TLMM_PROTOCOL   *TLMMProtocol  = NULL;
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: GetDisplayGpioValue enter\n"));
  #endif
  if ((NULL         ==  pGpioValue) ||
      (EFI_SUCCESS  !=  gBS->LocateProtocol(&gEfiTLMMProtocolGuid, NULL, (void **)&TLMMProtocol)))
  {
    DEBUG((EFI_D_WARN, "DisplayDxe: Invalid gpio value parameter or Locate TLMM protocol failed!\n"));
    eStatus = EFI_INVALID_PARAMETER;
  }
  else
  {
    UINT32 uGpioConfig = (UINT32)EFI_GPIO_CFG(uGpioNum, 0, GPIO_INPUT, GPIO_NO_PULL, GPIO_2MA);

    if (EFI_SUCCESS != (eStatus = TLMMProtocol->ConfigGpio(uGpioConfig, TLMM_GPIO_ENABLE)))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Configure display GPIO(%d) failed with status(%d)!\n", uGpioNum, eStatus));
    }

    if (EFI_SUCCESS != (eStatus = TLMMProtocol->GpioIn(uGpioConfig, pGpioValue)))
    {
      DEBUG((EFI_D_WARN, "DisplayDxe: Get display GPIO(%d) value failed with status(%d)!\n", uGpioNum, eStatus));
    }
  }
  #if defined(USE_UEFI_FUNC_DEBUG)
  DEBUG((EFI_D_ERROR, "DisplayDxe: GetDisplayGpioValue exit\n"));
  #endif
  return eStatus;
}

#ifdef __cplusplus
}
#endif

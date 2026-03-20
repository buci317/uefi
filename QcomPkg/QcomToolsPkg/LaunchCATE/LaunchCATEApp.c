/*
   =====================================================================================
 */
/*
   @file LaunchCATEApp.c

 */
/* 
   ===================================================================================
   Copyright (c) 2019 QUALCOMM Technologies Incorporated.  
   All Rights Reserved.
   QUALCOMM Technologies Proprietary and Confidential.
   ===================================================================================
   when         who     what, where, why
   --------     ---     ----------------------------------------------------------------
   06/20/2019   VG     Initial version.
   ===================================================================================
 */

#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Library/TestInterface.h>
#include <Library/GuidedFvLib.h>
#include "Library/MountFvLib.h"
#include <Library/QcomLib.h>


typedef enum
{
	CATE_SUCCESS = 0,
	CATE_ERROR_CATEFV_MNT_FAILED = 1,
	CATE_ERROR_CATECNTFV_MNT_FAILED = 2,
	CATE_SUCCESS_CATEFV_ALREADY_MOUNTED = 3,
	CATE_SUCCESS_CATECNTFV_ALREADY_MOUNTED = 4,
} cate_status;

EFI_STATUS LaunchCateDxes( VOID )
{ 	
	EFI_STATUS Status = EFI_NOT_FOUND;	
	//Start CATEDxe
	Status = LaunchAppFromGuidedFv(&gCateFvGuid, "CATEDxe",NULL);
	if (Status != EFI_SUCCESS){ 
		AsciiPrint("ERROR: Failed to launch CateDxe: %s\n");
	}
	//Start GlinkDxe
	Status = LaunchAppFromGuidedFv(&gCateFvGuid, "GlinkDxe",NULL);
	if (Status != EFI_SUCCESS){ 
		AsciiPrint("ERROR: Failed to launch GlinkDxe\n");		
	}
	//Start CateSampleDxe
	Status = LaunchAppFromGuidedFv(&gCateFvGuid, "CateSampleDxe",NULL);
	if (Status != EFI_SUCCESS){
		AsciiPrint("ERROR: Failed to launch CateSampleDxe\n");
	}
	return Status;
}

EFI_STATUS MountCatePartitions( VOID )
{
	EFI_STATUS Status = EFI_NOT_FOUND;
	EFI_STATUS Status1;

	//Mount CateFv
	if (!GuidedFvIsMounted(&gCateFvGuid)){
		Status = AuthAndMountFvFromPartition(NULL, "catefv", NULL);
		if (Status != EFI_SUCCESS){
			Status = CATE_ERROR_CATEFV_MNT_FAILED;
			return Status;
		}else{
			Status1 = LaunchCateDxes();
			if (Status1 == EFI_SUCCESS) {
				AsciiPrint("Launched CATE DXE's Successfully\n");
			}else{
				AsciiPrint("Failed to Launch CATE DXE's \n");
			}	
		}
	}else{
		Status = CATE_SUCCESS_CATEFV_ALREADY_MOUNTED;
	}

	//Mount Catecontentfv
	if (!GuidedFvIsMounted(&gSocPlatTestsFvGuid)){
		Status = AuthAndMountFvFromPartition(NULL,"catecontentfv", NULL);
		if (Status != EFI_SUCCESS){
			Status = CATE_ERROR_CATECNTFV_MNT_FAILED;
			return Status;
		}else{
			//Mount boot_b
			Status1 = AuthAndMountFvFromPartition(NULL,"boot_b", NULL);
			if (Status1 != EFI_SUCCESS)
			{
				AsciiPrint("ERROR: Failed to mount boot_b , Require to flash tzapps.fv to boot_b\n");
			}
		}
	}
	else{

		Status = CATE_SUCCESS_CATECNTFV_ALREADY_MOUNTED;
	}

	return Status;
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
LaunchCATEAppMain (
		IN EFI_HANDLE        ImageHandle,
		IN EFI_SYSTEM_TABLE  *SystemTable
		)
{
	EFI_STATUS  Status;

	Status = MountCatePartitions();
	if(Status == CATE_ERROR_CATECNTFV_MNT_FAILED) {
		AsciiPrint("ERROR: Failed to mount catecontentfv , Require to flash soc_tests.fv to catecontentfv \n");
	}else if(Status == CATE_ERROR_CATEFV_MNT_FAILED) {
		AsciiPrint("ERROR: Failed to mount catefv, Require to load QcomCate.fv to catefv....\n");
	}else if ((Status == CATE_SUCCESS_CATECNTFV_ALREADY_MOUNTED) || (Status == CATE_SUCCESS_CATEFV_ALREADY_MOUNTED))
	{
		AsciiPrint("CATE Partitions Already Mounted \n");
	}else{
		AsciiPrint("CATE Partitions Mounted Successfully\n");
	}

	return Status;
}

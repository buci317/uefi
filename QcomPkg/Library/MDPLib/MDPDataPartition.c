/*============================================================================

File:MDPDataPartition.c

Source file for MDP Data Partition Manager
  
 
  Copyright (c) 2018 Qualcomm Technologies, Inc.  All Rights Reserved.
  Qualcomm Technologies Proprietary and Confidential.
=============================================================================*/
#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/ArmLib.h>
#include <Library/QcomLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UncachedMemoryAllocationLib.h>
#include "MDPDataPartition_i.h"
#include "MDPSystem.h"
#include "DisplayUtils.h"
#include "HALDSILib.h"
#include "MDPLib_i.h"
#include "odm_features.h"

#if defined(ODM_PROJECT_HXB_SLM927D_GuangHong)
#include "MDPPlatformLib.h"
#endif

#if defined(ODM_LOGO_USE_SPLASH_IMG)
	
	/*=========================================================================
	       Default Defines
	  ==========================================================================*/
	
	
	/*=========================================================================
	       Local static Variables
	  ==========================================================================*/
	
	/* 
	   *  Partition Header info 
	   */
	static DPM_HeaderType    gPartitionHeader;
	
	/* 
	   *  Block IO Handles for the data partition
	   */
	static DPM_IOHandleType  gBlockIOHandle;
	
	/* 
		*  List of display variables that are persistent - terminated by empty string
		*/
	static CHAR16            gPersistentVariables[DPM_VARIABLES_MAX][DPM_VARIABLE_NAME_MAX_LEN] = {
		  DISPVAR_PANEL_OVERRIDE,
		  L"",
		};

/*=========================================================================
        Public APIs
  ==========================================================================*/
extern EFI_GUID gQcomTokenSpaceGuid;
extern EFI_GUID gEfiEmmcUserPartitionGuid;
extern EFI_GUID gEfiUfsLU4Guid;

/*=========================================================================
       Local static Functions
  ==========================================================================*/

/* Forward declarations */
static uint8      CalculateChecksum(void *pData, uint32 uSize);
static EFI_STATUS SaveVariables(void);

/****************************************************************************
  *
  ** FUNCTION: GetVariableInternal()
  */
/*!
  * \brief
  *   Helper function to get a boot service variable data. The function checks
  *   data size and allocates memory accordingly and returns data & data size.
  *
  * \param [in] pVariableName   - Name of the boot service variable
  *        [out] ppValue        - data pointer
  *        [out] puSize         - data size
  *
  * \retval EFI_STATUS
  *
  ****************************************************************************/
static EFI_STATUS GetVariableInternal(CHAR16 *pVariableName, void **ppValue, uint32 *puSize)
{
	EFI_STATUS eStatus     = EFI_SUCCESS;
	UINTN      uBufferSize = 0;

	/*
	     * The variable is queried as follows.
	     * Step 1: Get data size for the Variable
	     * Step 2: Allocate memory
	     * Step 3: Get variable using the pointer to the allocated memory
	     */

	*puSize = 0;

	if (EFI_SUCCESS != (eStatus = MDP_GetBootServiceVariableSize(pVariableName, &uBufferSize)))
	{
		/* Variable not found. Dont print error since this could be expected in normal situations
		        * if a feature is not used 
		        */
	}
	else if (NULL == (*ppValue = UncachedAllocateZeroPool(uBufferSize)))
	{
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to allocate %d bytes for variable <%s>\n", uBufferSize, pVariableName));
		eStatus = EFI_OUT_OF_RESOURCES;
	}
	else if (EFI_SUCCESS != (eStatus = MDP_GetBootServiceVariable(pVariableName, *ppValue, &uBufferSize)))
	{
		/* Since variable exists and buffer was allocated this is an error */
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to get boot service variable <%s>. Reason %r\n", pVariableName, eStatus));

		/* Free memory*/
		UncachedSafeFreePool(*ppValue);
	}
	else
	{
		*puSize = (uint32) uBufferSize;
	}

	return eStatus;
}

/****************************************************************************
  *
  ** FUNCTION: EnumeratePartitions()
  */
/*!
  * \brief
  *   Enumerates the display partition memory and gets the block IO handles
  *
  * \param [out] pHandles    - Array of handles
  *        [in]  uMaxHandles - Max number of handles that the array can hold
  *        [out] pNumHandles - Actual number of handles retrieved
  *
  * \retval EFI_STATUS
  *
  ****************************************************************************/
static EFI_STATUS EnumeratePartitions(HandleInfo *pHandles, UINT32 uMaxHandles, UINT32* pNumHandles)
{
	UINT32            Attribs       = 0;
	EFI_STATUS        eStatus;
	PartiSelectFilter HandleFilter;
	UINT32            HandleCount;

	/* Check for EMMC */
	Attribs                     |= BLK_IO_SEL_MATCH_ROOT_DEVICE;
	HandleCount                 =  uMaxHandles;
	HandleFilter.PartitionType  =  0;
	HandleFilter.VolumeName     =  0;
	HandleFilter.RootDeviceType =  &gEfiEmmcUserPartitionGuid;

	/* Get Handles */
	eStatus = GetBlkIOHandles(Attribs, &HandleFilter, pHandles, &HandleCount);

	/* If EMMC failed, then check for UFS */
	if (EFI_ERROR(eStatus) || HandleCount == 0)
	{
		HandleCount                 = uMaxHandles;
		HandleFilter.PartitionType  = 0;
		HandleFilter.VolumeName     = 0;
		HandleFilter.RootDeviceType = &gEfiUfsLU4Guid;

		eStatus = GetBlkIOHandles(Attribs, &HandleFilter, pHandles, &HandleCount);
	}
	if (EFI_SUCCESS == eStatus)
	{
		/* Block IO handles retrieved successfully*/
		*pNumHandles = HandleCount;
	}

	return eStatus;
}

/****************************************************************************
  *
  ** FUNCTION: CalculateChecksum()
  */
/*!
  * \brief
  *   Calculate the checksum for specified data. The 8-bit addition of all 
  *   data bytes and the checksum value will be 0.
  *
  * \param [in] pData    - Data pointer
  *        [in] uSize    - Data size
  *
  * \retval checksum value
  *
  ****************************************************************************/
static uint8 CalculateChecksum(void *pData, uint32 uSize)
{
	uint32 sum      = 0;
	uint32 checksum = 0;
	uint32 i;

	/* add all bytes*/
	for (i = 0; i < uSize; i++)
	{
		sum += ((uint8 *)pData)[i];
	}
	/* checksum*/
	checksum = 256 - (sum & 0xFF);

	/* only the LSB will have non-zero value*/
	return (uint8)(checksum&0xFF);
}

/****************************************************************************
  *
  ** FUNCTION: InitializeHeader()
  */
/*!
  * \brief
  *   Initialize the Partition header structure with Magic string and
  *   version
  *
  * \param [in] pHeader    - Pointer to header structure
  *
  * \retval None
  *
  ****************************************************************************/
static void InitializeHeader(DPM_HeaderType *pHeader)
{
	/* Zero */
	MDP_OSAL_MEMZERO(pHeader, sizeof(DPM_HeaderType));

	/* Magic */
	pHeader->magic = DPM_MAGIC;

	/* Version */
	pHeader->versionMajor = DPM_MAJOR_VERSION;
	pHeader->versionMinor = DPM_MINOR_VERSION;

}

/****************************************************************************
  *
  ** FUNCTION: ValidateVariableHeader()
  */
/*!
  * \brief
  *   Validate the variable header
  *
  * \param [in] pVarHdr    - Pointer to header structure
  *
  * \retval EFI_STATUS
  *
  ****************************************************************************/
static EFI_STATUS ValidateVariableHeader(DPM_VariableInfoType *pVarHdr)
{
	EFI_STATUS eStatus  = EFI_SUCCESS;
	uint32     uDataEnd = pVarHdr->dataOffset + pVarHdr->dataSize;

	/* Validate offset & size */
	if ((uDataEnd          <= pVarHdr->dataOffset) || //checks datasize & uDataEnd wrap around 
			(DPM_VARDATA_START >  pVarHdr->dataOffset) ||
			(DPM_VARDATA_END   <= pVarHdr->dataOffset) ||
			(DPM_VARDATA_START >  uDataEnd)            ||
			(DPM_VARDATA_END   <= uDataEnd))
	{
		/* Data out of bounds - Error */
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed header validation for <%a>: offset %d size %d\n", pVarHdr->name,
					pVarHdr->dataSize, pVarHdr->dataOffset));

		eStatus = EFI_VOLUME_CORRUPTED;
	}
	/* Make sure variable name is null terminated */
	else if ('\0' != pVarHdr->name[DPM_VARIABLE_NAME_MAX_LEN - 1])
	{
		/* Name not null terminated */
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed header validation for <%a>: name not terminated\n", pVarHdr->name));

		eStatus = EFI_VOLUME_CORRUPTED;
	}

	return eStatus;
}

/****************************************************************************
  *
  ** FUNCTION: ValidatePartitionHeader()
  */
/*!
  * \brief
  *   Validate the partition header
  *
  * \param [in] pHeader    - Pointer to header structure
  *
  * \retval EFI_STATUS
  *
  ****************************************************************************/
static EFI_STATUS ValidatePartitionHeader(DPM_HeaderType *pHeader)
{
	EFI_STATUS eStatus = EFI_VOLUME_CORRUPTED;

	/*Check Magic */
	if (DPM_MAGIC != pHeader->magic)
	{
		/* Magic check failed */
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed partition header validation: Magic 0x%x\n",
					pHeader->magic));
	}
	else if (DPM_MAJOR_VERSION != pHeader->versionMajor)
	{
		/* Major version mismatch */
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed partition header validation: Major Version %d (Expected = %d)\n", 
					pHeader->versionMajor, DPM_MAJOR_VERSION));
	}
	else if (DPM_MINOR_VERSION < pHeader->versionMinor)
	{
		/* Minor version mismatch */
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed partition header validation: Minor Version %d  (Expected > %d)\n",
					pHeader->versionMinor, DPM_MINOR_VERSION));
	}
	else if (DPM_VARDATA_END < (pHeader->size + DPM_VARDATA_START))
	{
		/* Possible corruption - data size overrun */
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed partition header validation: Data size %d exceeds limit.\n", 
					pHeader->size));
	}
	else if (DPM_VARIABLES_MAX < pHeader->count)
	{
		/* Possible corruption - variable count over max */
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed partition header validation: Variable count %d exceeds %d\n", 
					pHeader->count, DPM_VARIABLES_MAX));
	}
	else
	{
		eStatus = EFI_SUCCESS;
	}
	return eStatus;
}

/****************************************************************************
  *
  ** FUNCTION: ReadVariable()
  */
/*!
  * \brief
  *   Reads variable from partition & validates checksum
  *   It allocates memory for data. The caller should free it when done.
  *
  * \param [in]  pVarHdr    - Variable header
  *        [out] ppVarData  - Data pointer 
  *
  * \retval EFI_STATUS
  *
  ****************************************************************************/
static EFI_STATUS ReadVariable(DPM_VariableInfoType *pVarHdr, void** ppVarData)
{
	EFI_STATUS eStatus = EFI_SUCCESS;

	if (NULL == gBlockIOHandle.pDiskIo)
	{
		DEBUG((EFI_D_ERROR, "MDPDataPartition: ReadVariable Failed. DiskIO is not initialized yet!\n"));
		eStatus = EFI_OUT_OF_RESOURCES;
	}
	else
	{
		void                 *pData     = NULL;
		EFI_DISK_IO_PROTOCOL *pDiskIo;
		uint32                checksum;
		UINT32                mediaId;

		pDiskIo = gBlockIOHandle.pDiskIo;
		mediaId = gBlockIOHandle.MediaId;

		/*Verify Variable*/
		if (EFI_SUCCESS != (eStatus = ValidateVariableHeader(pVarHdr)))
		{
			/* The variable header is corrupted */
		}
		/* Allocate Data */
		else if (NULL == (pData = UncachedAllocateZeroPool(pVarHdr->dataSize)))
		{
			DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to allocate %d bytes for variable <%a>\n", 
						pVarHdr->dataSize, pVarHdr->name));

			/* Unable to allocate buffer */
			eStatus = EFI_OUT_OF_RESOURCES;
		}
		else
		{
			/* Read data */
			if (EFI_SUCCESS != (eStatus = pDiskIo->ReadDisk(pDiskIo, mediaId, pVarHdr->dataOffset, pVarHdr->dataSize, pData)))
			{
				DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to read data for variable <a> from partition: Reason %r\n", 
							pVarHdr->name, eStatus));
			}
			/* Calculate Checksum */
			else if (pVarHdr->checksum != (checksum = CalculateChecksum(pData, pVarHdr->dataSize)))
			{
				/* Checksum mismatch */
				DEBUG((EFI_D_ERROR, "Failed checksum validation for variable <%a>. Expected %d Actual %d\n", pVarHdr->name,
							checksum, pVarHdr->checksum));

				eStatus = EFI_VOLUME_CORRUPTED;
			}
			else
			{
				/* Read Variable succeeded. Update data pointer*/
				*ppVarData = pData;

				eStatus    = EFI_SUCCESS;  
			}

			if (EFI_SUCCESS != eStatus)
			{
				/* Failed after memory was allocated. So free memory here*/
				UncachedSafeFreePool(pData);

				*ppVarData = NULL;
			}
		}
	}

	return eStatus;
}


/****************************************************************************
  *
  ** FUNCTION: ReadAndSetVariables()
  */
/*!
  * \brief
  *   Parse the partition header structure to get all persistent variables
  *   and set boot services variable
  *
  * \param [in] pHeader    - Pointer to header structure
  *
  * \retval EFI_STATUS
  *
  ****************************************************************************/
static EFI_STATUS ReadAndSetVariables(DPM_HeaderType *pHeader)
{
	EFI_STATUS eStatus = EFI_SUCCESS;

	if (NULL == gBlockIOHandle.pDiskIo)
	{
		DEBUG((EFI_D_ERROR, "MDPDataPartition: ReadAndSetVariables Failed:. DiskIO is not initialized yet!\n"));
		eStatus = EFI_OUT_OF_RESOURCES;
	}
	else
	{
		void                 *pVarData                            = NULL;
		uint32                i                                   = 0;
		DPM_VariableInfoType *pVarHdr;
		CHAR16                sVarName[DPM_VARIABLE_NAME_MAX_LEN];

		/* Iterate through the list of persistent variables*/
		for (i = 0; i < pHeader->count; i++)
		{
			pVarHdr = &pHeader->variableInfo[i];

			if (EFI_SUCCESS != ReadVariable(pVarHdr, &pVarData))
			{
				/* Variable read failed. Ignore and continue*/
			}
			else
			{
				MDP_OSAL_MEMZERO(sVarName, sizeof(sVarName));
				AsciiStrToUnicodeStr(pVarHdr->name, sVarName);

				/* Set Boot Service Variable */
				eStatus = MDP_SetBootServiceVariable(sVarName, pVarData, pVarHdr->dataSize);

				if (EFI_SUCCESS != eStatus)
				{
					DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to set variable <%s>. Reason %r\n", sVarName, eStatus));
				}

				/* Free Pool*/
				UncachedSafeFreePool(pVarData);
			}

			pVarData = NULL;
		}
	}

	return eStatus;
}

/****************************************************************************
  *
  ** FUNCTION: SaveVariables()
  */
/*!
  * \brief
  *   Get all boot service variables that are marked for persistency and save
  *   them in the partition
  *
  * \param None
  *
  * \retval EFI_STATUS
  *
  ****************************************************************************/
static EFI_STATUS SaveVariables()
{
	EFI_STATUS eStatus = EFI_SUCCESS;

	if (NULL == gBlockIOHandle.pDiskIo)
	{
		DEBUG((EFI_D_ERROR, "MDPDataPartition: SaveVariables Failed. DiskIO is not initialized yet!\n"));
		eStatus = EFI_OUT_OF_RESOURCES;
	}
	else
	{
		VOID                 *pBuffer         = NULL;
		uint32                uVarIndex       = 0;
		uint32                i               = 0;
		uint32                dataStart;
		uint32                uChecksum;
		EFI_DISK_IO_PROTOCOL *pDiskIo;
		UINT32                mediaId;
		DPM_VariableInfoType *psVarInfo;
		uint32                uDataSize;
		DPM_HeaderType        sHeader;
		CHAR16               *pVariableName;
		uint32                uAvailable;

		pDiskIo = gBlockIOHandle.pDiskIo;
		mediaId = gBlockIOHandle.MediaId;

		/* Initialize header structure */
		InitializeHeader(&sHeader);

		dataStart  = DPM_VARDATA_START;
		uAvailable = DPM_VARDATA_END - DPM_VARDATA_START;

		/* 
		         * Traverse thru LUT and get all variables. 
		         * List terminated by an empty string
		         */
		for (i = 0; i < DPM_VARIABLES_MAX; i++)
		{
			pVariableName = gPersistentVariables[i];

			if (*pVariableName == L'\0')
			{
				/* Done iterating through variables - Exit now */
				break;
			}

			if (DPM_VARDATA_END <= dataStart)
			{
				DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to save all display variables. Ran out of space after %d variables\n", i));
				break;
			}

			/*update available size */
			uAvailable = DPM_VARDATA_END - dataStart;

			/* Get Environment Variable */
			eStatus = GetVariableInternal(pVariableName, &pBuffer, &uDataSize);

			/* Check if variable is set. If not, just move on to the next variable */
			if ((EFI_SUCCESS == eStatus) &&
					(NULL        != pBuffer) &&
					(0           <  uDataSize))
			{
				uChecksum = CalculateChecksum(pBuffer, uDataSize);

				psVarInfo = &sHeader.variableInfo[uVarIndex];

				/* Name */
				UnicodeStrToAsciiStr(pVariableName, psVarInfo->name);

				/* Offset */
				psVarInfo->dataOffset = dataStart;

				/* Data Size */
				psVarInfo->dataSize = uDataSize;

				/* Checksum */
				psVarInfo->checksum = uChecksum;

				/* Check if data size is too large */
				if (uDataSize > uAvailable)
				{
					DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to save variable <%a>. Data size(%d) > Available(%d)\n", 
								psVarInfo->name, uDataSize, uAvailable));

					/* continue with next variable */
				}
				/* Write data */
				else if (EFI_SUCCESS != (eStatus = pDiskIo->WriteDisk(pDiskIo, mediaId, dataStart, uDataSize, pBuffer)))
				{
					/* Write to disk failed. Break out */
					DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to write variable %d bytes to partition offset 0x%x. Reason: %r\n",
								uDataSize, dataStart, eStatus));

				}
				else
				{
					/* Next variable index */
					uVarIndex++;

					/* data offset for next variable. */
					dataStart += uDataSize;

					/* Adjust alignment */
					dataStart =  DPM_ALIGN(dataStart, DPM_DATA_ALIGNMENT);

				}

				/* Free allocated memory*/
				UncachedSafeFreePool(pBuffer);
			}
		}

		/* Update Variable count & Total Size */
		sHeader.count = uVarIndex;
		sHeader.size  = (dataStart - DPM_VARDATA_START);

		/* Write Header */
		eStatus = pDiskIo->WriteDisk(pDiskIo, mediaId, 0, sizeof(sHeader), &sHeader);
		if(EFI_ERROR(eStatus))
		{
			DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to write partition header to display partition. Reason: %r\n", eStatus));
		}
	}

	return eStatus;
}


/*=========================================================================
       Public functions
  ==========================================================================*/

/****************************************************************************
  *
  ** FUNCTION: MDP_DataPartitionInit()
  */
/*!
  * \brief
  *   Reads display data partition and sets boot services variables
  *
  * \param None
  *
  * \retval EFI_STATUS
  *
  ****************************************************************************/
EFI_STATUS  MDP_DataPartitionInit()
{
	UINT32               HandleCount                      = 0;
	HandleInfo           BlkIoHandle[DPM_MAX_PARTITIONS];
	EFI_STATUS           eStatus;

	MDP_OSAL_MEMZERO(&gBlockIOHandle, sizeof(DPM_IOHandleType));

	/*Get PartitionHandles*/
	eStatus = EnumeratePartitions(BlkIoHandle, DPM_MAX_PARTITIONS, &HandleCount);
	if (EFI_SUCCESS != eStatus)
	{
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Unable to enumerate partitions. Reason %r\n", eStatus));
	}
	else
	{
		EFI_HANDLE           *pHandle        = NULL;
		BOOLEAN               PartitionFound;
		UINT32                i;
		EFI_PARTITION_ENTRY  *PartEntry;
		UINT32                PartitionSize;

		/* Look for display partition */
		PartitionFound = FALSE;

		for (i = 0; i < HandleCount; i++)
		{
			eStatus = gBS->HandleProtocol(BlkIoHandle[i].Handle, &gEfiPartitionRecordGuid, (VOID **)&PartEntry);

			if (EFI_SUCCESS != eStatus)
			{
				DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to get partition info for block #%d: Reason %r\n", i, eStatus));
				continue;
			}

			if (StrnCmp(PartEntry->PartitionName, DPM_PARTITION_NAME, StrLen(DPM_PARTITION_NAME)) == 0)
			{
				PartitionFound         = TRUE;
				pHandle                = BlkIoHandle[i].Handle;
				gBlockIOHandle.MediaId = BlkIoHandle[i].BlkIo->Media->MediaId;
				PartitionSize          = (BlkIoHandle[i].BlkIo->Media->LastBlock + 1) * BlkIoHandle[i].BlkIo->Media->BlockSize;
				break;
			}
		}

		DEBUG((EFI_D_ERROR, "MDP_DataPartitionInit: splash PartitionFound=%d\n",PartitionFound));

		if ((!PartitionFound) || 
				(PartitionSize < DPM_SPLASH_IMAGE_OFFSET))
		{
			DEBUG((EFI_D_ERROR, "MDPDataPartition: Display partition <%s> not found\n", DPM_PARTITION_NAME));
			eStatus = EFI_NOT_FOUND;
		}
		else if (EFI_SUCCESS != (eStatus = gBS->OpenProtocol(pHandle,
						&gEfiDiskIoProtocolGuid,
						(VOID **)&gBlockIOHandle.pDiskIo,
						gImageHandle,
						NULL,
						EFI_OPEN_PROTOCOL_GET_PROTOCOL
						)))
		{
			DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to get open protocol from partition. Reason: %r\n", eStatus));
			gBlockIOHandle.pDiskIo = NULL;
		}
		else if (EFI_SUCCESS != (eStatus = gBlockIOHandle.pDiskIo->ReadDisk(gBlockIOHandle.pDiskIo, 
						gBlockIOHandle.MediaId,
						0, 
						sizeof(gPartitionHeader), 
						(VOID *)&gPartitionHeader)))
		{
			DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to read partition header. Reason: %r\n", eStatus));
		}
		else
		{
			UINT32       MaxImageSize  = PartitionSize - DPM_SPLASH_IMAGE_OFFSET;
			EFI_STATUS   eSplashStatus;

			/* Validate header */
			if (EFI_SUCCESS != (eStatus = ValidatePartitionHeader(&gPartitionHeader)))
			{
				DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to validate partition header. Reason: %r\n", eStatus));
			}
			else if (EFI_SUCCESS != (eStatus = ReadAndSetVariables(&gPartitionHeader)))
			{
				DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to set boot services variables. Reason: %r\n", eStatus));
			}

			/* Check splash image - when splash image is flashed the partition header is overwritten.
			   +      So this should be checked even if other validations fail */
#if defined(ODM_PROJECT_HXB_SLM927D_GuangHong)
if(guanghong_board_id == 2){
            if(EFI_SUCCESS != (eSplashStatus = ValidateSplashImage(gBlockIOHandle.pDiskIo,
                            gBlockIOHandle.MediaId,
                            DPM_SPLASH_IMAGE_OFFSET_1,
                            MaxImageSize)))
            {   
                DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed splash image validation. Reason %r\n", eSplashStatus));
            }   
}else if(guanghong_board_id == 3){
            if(EFI_SUCCESS != (eSplashStatus = ValidateSplashImage(gBlockIOHandle.pDiskIo,
                            gBlockIOHandle.MediaId,
                            DPM_SPLASH_IMAGE_OFFSET_2,
                            MaxImageSize)))
            {
                DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed splash image validation. Reason %r\n", eSplashStatus));
            }
}else{
            if(EFI_SUCCESS != (eSplashStatus = ValidateSplashImage(gBlockIOHandle.pDiskIo,
                            gBlockIOHandle.MediaId,
                            DPM_SPLASH_IMAGE_OFFSET,
                            MaxImageSize)))
            {
                DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed splash image validation. Reason %r\n", eSplashStatus));
            }
}
#else
			if(EFI_SUCCESS != (eSplashStatus = ValidateSplashImage(gBlockIOHandle.pDiskIo,
							gBlockIOHandle.MediaId,
							DPM_SPLASH_IMAGE_OFFSET,
							MaxImageSize)))
			{
				DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed splash image validation. Reason %r\n", eSplashStatus));
			}
#endif
		}
	}
	return eStatus;

}

/****************************************************************************
  *
  ** FUNCTION: MDP_StorePLLCodes()
  */
/*!
  * \brief
  *   This function get the pllcodes and stores it to framebuffer for kernel to 
  *   further read
  *  
  * \param [in] pBuffer       - Pointer to the place where pll codes will be stored
           [in] uBufferSize   - Buffer size that can be used for storing pll codes
  
  * \retval None
  *
  ****************************************************************************/
void MDP_StorePLLCodes(void *pBuffer, uint32 uBufferSize)
{
	MDP_Status           eStatus      = MDP_STATUS_FAILED;
	MDP_PLLCodesInfo     sPllCodesInfo[MDP_MAX_NUM_DSI_DEVICE];
	uint32 i                          = 0;

	MDP_OSAL_MEMSET(&sPllCodesInfo[0], 0, sizeof(sPllCodesInfo));
	if (NULL == pBuffer)
	{
		MDP_Log_Message(MDP_LOGLEVEL_ERROR, "Error: NULL pointer for pBuffer\n");
	}
	else if (sizeof(sPllCodesInfo) > uBufferSize)
	{
		MDP_Log_Message(MDP_LOGLEVEL_ERROR, "Error: Not enough splash memory to store pll codes\n");
	}
	else
	{
		for (i = 0; i < MDP_MAX_NUM_DSI_DEVICE; i++)
		{
			if (MDP_STATUS_OK == DSIDriver_GetCalibrationCodes(i, &sPllCodesInfo[i]))
			{
				eStatus = MDP_STATUS_OK;
			}
		}

		if (MDP_STATUS_OK == eStatus)
		{
			/* copy pll codes to begining of splash memory*/
			MDP_OSAL_MEMCPY((void *) pBuffer, sPllCodesInfo, sizeof(sPllCodesInfo));
		}
		else
		{
			MDP_Log_Message(MDP_LOGLEVEL_ERROR, "Error: fail to get DSI pll codes\n");
		}
	}
}

/****************************************************************************
  *
  ** FUNCTION: MDP_DataPartitionExit()
  */
/*!
  * \brief
  *   Queries all persistent boot services variables and saves them in the
  *   display partition
  *
  * \param None
  *
  * \retval None
  *
  ****************************************************************************/
void  MDP_DataPartitionExit()
{
	EFI_STATUS        eStatus;
	UINT32            uSplashAddr      = 0;
	UINT32            uSplashSize      = 0;
	uintPtr           uPllCodesAddr    = 0;
	UINT32            uPllCodesMaxSize = MDP_MAX_PLLCODES_SIZE;

	/* Callback on Reboot - Save all persistent variables */
	if (EFI_SUCCESS != (eStatus = SaveVariables()))
	{
		DEBUG((EFI_D_ERROR, "MDPDataPartition: Failed to save display boot service variables. Reason: %r\n", eStatus));
	}

	/* Save PLL codes to last 4K of framebuffer for kernel to read */
	if(EFI_SUCCESS == (eStatus = Display_Utils_GetContinuousSplashInfo(&uSplashAddr, &uSplashSize)))
	{
		if (uSplashSize > uPllCodesMaxSize)
		{
			uPllCodesAddr = uSplashAddr + uSplashSize - uPllCodesMaxSize;
			MDP_StorePLLCodes((void*)uPllCodesAddr, uPllCodesMaxSize);
		}
	}

}
#endif

									
									

#ifndef __MDPDATAPARTITION_I_H__
#define __MDPDATAPARTITION_I_H__
/*=============================================================================
 
  File: MDPDataPartition_i.h
 
  Internal header file for MDP Data Partition manager
  
 
  Copyright (c) 2016, 2018 Qualcomm Technologies, Inc.  All Rights Reserved.
  Qualcomm Technologies Proprietary and Confidential.
=============================================================================*/

/*===========================================================================

                     INCLUDE FILES FOR MODULE

===========================================================================*/
#include <Uefi.h>
#include <Protocol/BlockIo.h>
#include <Protocol/DiskIo.h>

/*===========================================================================
                                Defines 
===========================================================================*/

#define DPM_MAGIC                 0x48504444   //44:'D' 44:'D' 50:'P' 48:'H' 
#define DPM_PARTITION_NAME        L"splash"    //name from partition.xml in META
#define DPM_MAJOR_VERSION         0x1          //Major revision number 
#define DPM_MINOR_VERSION         0x0          //Minor revision number
#define DPM_MAX_PARTITIONS        128          //Maximum number of partitions  
#define DPM_VARDATA_START         0x0400       //1k bytes for pllcodes
#define DPM_VARDATA_END           0x4000       //15k bytes for Data
#define DPM_VARIABLES_MAX         8            //Max number of variables supported 
#define DPM_VARIABLE_NAME_MAX_LEN 64           //Maximum length for variable names 
#define DPM_SPLASH_IMAGE_OFFSET   0x4000       //Data offset for splash image in partition
#define DPM_SPLASH_IMAGE_OFFSET_1   0x353C36
#define DPM_SPLASH_IMAGE_OFFSET_2   0x6A386C
#define DPM_DATA_ALIGNMENT        64           //Byte alignment for data offset addresses 

/* Alignment macro to align to the next available multiple */
#define DPM_ALIGN(_x_,_a_)        (((_x_) + ((_a_) - 1)) & ~((_a_) - 1))

/* 
*  Data Partition Variable Header
*/
typedef struct {
	CHAR8  name[DPM_VARIABLE_NAME_MAX_LEN];               //Variable name
	uint32 dataOffset;                                    //Offset wrt start of partition
	uint32 dataSize;                                      //Data size in bytes
	uint32 checksum;                                      //Data checksum
	uint32 flags;                                         //Internal flags
} DPM_VariableInfoType;


/* 
 *  Data Partition Header
 */
typedef struct {
	uint32               magic;                           //Magic Number
	uint16               versionMajor;                    //Major Version
	uint16               versionMinor;                    //Minor Version
	uint32               size;                            //Total size
	uint32               count;                           //Number of variables
	uint32               reserved;                        //Reserved
	DPM_VariableInfoType variableInfo[DPM_VARIABLES_MAX]; //Variable header array
} DPM_HeaderType;

/* 
 *  DDP information 
 */
typedef struct {
	EFI_DISK_IO_PROTOCOL    *pDiskIo;                     //Disk Handle
	UINT32                   MediaId;                     //Media ID
} DPM_IOHandleType;



/*===========================================================================

  Globals

  ===========================================================================*/


/*===========================================================================

  MDP Data Partition Functions

  ===========================================================================*/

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
EFI_STATUS  MDP_DataPartitionInit (void);

/****************************************************************************
 *
 ** FUNCTION: MDP_DataPartitionExit()
 */
/*!
 * \brief
 *   Queries all persistent boot services variables and saves them in the
 *   display partition. Must be called before reboot in the callback for
 *   the variables to be persistent.
 *
 * \param None
 *
 * \retval None
 *
 ****************************************************************************/
void MDP_DataPartitionExit (void);

#endif // __MDPDATAPARTITION_I_H__


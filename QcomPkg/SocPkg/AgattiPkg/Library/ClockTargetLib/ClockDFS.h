#ifndef __CLOCKDFS_H__
#define __CLOCKDFS_H__

/*=========================================================================

                    C L O C K   D E V I C E   D R I V E R
               
        B O A R D   S U P P O R T   P A C K A G E   D E F I N I T I O N S

GENERAL DESCRIPTION
  This file contains the BSP interface definitions for the
  MSM DAL Clock Device Driver.

EXTERNALIZED FUNCTIONS

INITIALIZATION AND SEQUENCING REQUIREMENTS
  None.
==============================================================================

==============================================================================
            Copyright (c) 2018 QUALCOMM Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR
==============================================================================

==========================================================================*/

/*==========================================================================

                        EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.
 
$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/ClockTargetLib/ClockDFS.h#5 $

when       who     what, where, why 
--------   ---     --------------------------------------------------------- 
10/15/18   avk      Initial release.

==========================================================================*/ 

/*=========================================================================
      Includes
==========================================================================*/


#include "ClockDefs.h"
#include "HALclk.h"
#include "HALclkInternal.h"
#include "DDIChipInfo.h"
#include "voltage_level.h"
#include "npa.h"
#include "npa_resource.h"
#include "ClockBoot.h"

/*=========================================================================
      Constants & Macros & Typedefs
==========================================================================*/

#define DFS_CTRL_PERF_STATE_BMSK                   ( HWIO_GCC_SYS_NOC_DFS_CTRL_PERF_STATE_BMSK          )
#define DFS_CTRL_PERF_STATE_SHFT                   ( HWIO_GCC_SYS_NOC_DFS_CTRL_PERF_STATE_SHFT          )
#define DFS_CTRL_PERF_CHANGE_DONE_BMSK             ( HWIO_GCC_SYS_NOC_DFS_CTRL_PERF_CHANGE_DONE_BMSK    )
#define DFS_CTRL_PERF_CHANGE_DONE_SHFT             ( HWIO_GCC_SYS_NOC_DFS_CTRL_PERF_CHANGE_DONE_SHFT    )
#define DFS_CTRL_PERF_CHANGE_REQ_BMSK              ( HWIO_GCC_SYS_NOC_DFS_CTRL_PERF_CHANGE_REQ_BMSK     )
#define DFS_CTRL_PERF_CHANGE_REQ_SHFT              ( HWIO_GCC_SYS_NOC_DFS_CTRL_PERF_CHANGE_REQ_SHFT     )
#define DFS_CTRL_POST_WORK_DONE_BMSK               ( HWIO_GCC_SYS_NOC_DFS_CTRL_POST_WORK_DONE_BMSK      )
#define DFS_CTRL_POST_WORK_DONE_SHFT               ( HWIO_GCC_SYS_NOC_DFS_CTRL_POST_WORK_DONE_SHFT      )
#define DFS_CTRL_POST_WORK_REQ_BMSK                ( HWIO_GCC_SYS_NOC_DFS_CTRL_POST_WORK_REQ_BMSK       )
#define DFS_CTRL_POST_WORK_REQ_SHFT                ( HWIO_GCC_SYS_NOC_DFS_CTRL_POST_WORK_REQ_SHFT       )
#define DFS_CTRL_PRE_WORK_DONE_BMSK                ( HWIO_GCC_SYS_NOC_DFS_CTRL_PRE_WORK_DONE_BMSK       )
#define DFS_CTRL_PRE_WORK_DONE_SHFT                ( HWIO_GCC_SYS_NOC_DFS_CTRL_PRE_WORK_DONE_SHFT       )
#define DFS_CTRL_PRE_WORK_REQ_BMSK                 ( HWIO_GCC_SYS_NOC_DFS_CTRL_PRE_WORK_REQ_BMSK        )
#define DFS_CTRL_PRE_WORK_REQ_SHFT                 ( HWIO_GCC_SYS_NOC_DFS_CTRL_PRE_WORK_REQ_SHFT        )
#define DFS_CTRL_PWR_COLLAPSE_DONE_BMSK            ( HWIO_GCC_SYS_NOC_DFS_CTRL_PWR_COLLAPSE_DONE_BMSK   )
#define DFS_CTRL_PWR_COLLAPSE_DONE_SHFT            ( HWIO_GCC_SYS_NOC_DFS_CTRL_PWR_COLLAPSE_DONE_SHFT   )
#define DFS_CTRL_PWR_COLLAPSE_REQ_BMSK             ( HWIO_GCC_SYS_NOC_DFS_CTRL_PWR_COLLAPSE_REQ_BMSK    )
#define DFS_CTRL_PWR_COLLAPSE_REQ_SHFT             ( HWIO_GCC_SYS_NOC_DFS_CTRL_PWR_COLLAPSE_REQ_SHFT    )
#define DFS_CTRL_CLK_DISABLE_DONE_BMSK             ( HWIO_GCC_SYS_NOC_DFS_CTRL_CLK_DISABLE_DONE_BMSK    )
#define DFS_CTRL_CLK_DISABLE_DONE_SHFT             ( HWIO_GCC_SYS_NOC_DFS_CTRL_CLK_DISABLE_DONE_SHFT    )
#define DFS_CTRL_CLK_DISABLE_REQ_BMSK              ( HWIO_GCC_SYS_NOC_DFS_CTRL_CLK_DISABLE_REQ_BMSK     )
#define DFS_CTRL_CLK_DISABLE_REQ_SHFT              ( HWIO_GCC_SYS_NOC_DFS_CTRL_CLK_DISABLE_REQ_SHFT     )

/* Clock DFS Module require Macros */

#define CLOCK_DFS_BIMC_RCG_IDX                             0
#define CLOCK_DFS_CE_RCG_IDX                               0
#define CLOCK_DFS_CNOC_RCG_IDX                             0
#define CLOCK_DFS_SNOC_PERIPH_RCG_IDX                      1
#define CLOCK_DFS_IPA_RCG_IDX                              0
#define CLOCK_DFS_MMNRT_RCG_IDX                            0
#define CLOCK_DFS_MMRT_RCG_IDX                             0
#define CLOCK_DFS_QUP_RCG_IDX                              0
#define CLOCK_DFS_CPU_GNOC_RCG_IDX                         0
#define CLOCK_DFS_GPU_BIMC_RCG_IDX   					   1
#define CLOCK_DFS_MMU_TCU_RCG_IDX                          2
#define CLOCK_DFS_MSS_Q6_RCG_IDX                           3
#define CLOCK_DFS_SNOC_RCG_IDX                             0
#define CLOCK_DFS_SNOC_GC_RCG_IDX                          1
#define CLOCK_DFS_SNOC_LPASS_RCG_IDX                       2
#define CLOCK_DFS_SNOC_MONAQ_RCG_IDX                       3
#define CLOCK_DFS_QPIC_CORE_IOM_RCG_IDX                    0
#define CLOCK_DFS_QPIC_CORE_RCG_IDX						   0
#define CLOCK_DFS_PKA_RCG_IDX							   0
#define CLOCK_DFS_HWKM_RCG_IDX							   0


#define CLOCK_DFS_LPDDR4Y_PERF_LEVELS                       11
#define CLOCK_DFS_LPDDR3_PERF_LEVELS                        8
//#define CLOCK_DFS_BIMC_GCC_PERF_LEVELS                      4
#define CLOCK_DFS_CE_PERF_LEVELS                            4
#define CLOCK_DFS_CNOC_PERF_LEVELS                          7
#define CLOCK_DFS_IPA_PERF_LEVELS                           6
#define CLOCK_DFS_MMNRT_PERF_LEVELS                         6
#define CLOCK_DFS_MMRT_PERF_LEVELS                          6
#define CLOCK_DFS_QUPV3_PERF_LEVELS                         6
#define CLOCK_DFS_SHUB_PERF_LEVELS                          7
#define CLOCK_DFS_SNOC_PERF_LEVELS                          7
#define CLOCK_DFS_QPICIO_PERF_LEVELS                        5
#define CLOCK_DFS_QPIC_PERF_LEVELS							4
#define CLOCK_DFS_PKAW_PERF_LEVELS							6
#define CLOCK_DFS_HWKM_PERF_LEVELS							5

#define DFS_SUP_MAX_RAILS                             2

/*
 * ClockVRegLevelType
 *
 * List of voltage levels that a client can request.  Note that the
 * enumeration values map to railway_corner and used in railway_corner_vote API .
 */

typedef enum
{
  CLOCK_VREG_LEVEL_OFF              = RAILWAY_NO_REQUEST,
  CLOCK_VREG_LEVEL_RETENTION        = RAILWAY_RETENTION,
  CLOCK_VREG_LEVEL_LOW_MINUS        = RAILWAY_SVS_LOW,
  CLOCK_VREG_LEVEL_LOW              = RAILWAY_SVS,
  CLOCK_VREG_LEVEL_LOW_PLUS         = RAILWAY_SVS_HIGH,
  CLOCK_VREG_LEVEL_NOMINAL          = RAILWAY_NOMINAL,
  CLOCK_VREG_LEVEL_NOMINAL_PLUS     = RAILWAY_NOMINAL_L1,
  CLOCK_VREG_LEVEL_HIGH            = RAILWAY_TURBO,
} ClockVRegLevelType;

typedef enum{
  CLOCK_DFS_BIMC_VCD_IDX =0,
  CLOCK_DFS_CE_VCD_IDX,
  CLOCK_DFS_CNOC_VCD_IDX,
  CLOCK_DFS_HWKM_VCD_IDX,
  CLOCK_DFS_IPA_VCD_IDX,
  CLOCK_DFS_MMNRT_VCD_IDX,
  CLOCK_DFS_MMRT_VCD_IDX,
  CLOCK_DFS_PKAW_VCD_IDX,
  CLOCK_DFS_QPIC_VCD_IDX,
  CLOCK_DFS_QUPV3_VCD_IDX,
  CLOCK_DFS_SHUB_VCD_IDX,
  CLOCK_DFS_SNOC_VCD_IDX,
  CLOCK_DFS_MAX_VCD_IDX,
}ClockDfsVcdType;

typedef struct
{
  uint32                      nFreqKHz;
  uint32                      eVRegLevel;
//  ClockVRegLevelType          eVRegLevel;
//  ChipInfoVersionType         nChipVersion;
//  ChipInfoFamilyType          nFamily;
} ClockDFSMuxConfigType;

typedef struct
{
  uint32                      nFreqKHz;
  uint32                      nDddr_supported;
  uint32                      eVRegLevel;
  uint32                      eEBIVRegLevel;
  uint32                      eMode;
//  ClockVRegLevelType          eVRegLevel;     // This is for Cx rail
//  ClockVRegLevelType          eEBIVRegLevel;  // This is for EBI/Mx rail
//  ClockDDRMode                eMode;          // GCC or DDRCC Mode
//  ChipInfoVersionType         nChipVersion;
//  ChipInfoFamilyType          nFamily;
} ClockDFSBIMCMuxConfigType;

typedef struct
{
  uint32 eVCDNum;
  uint32 nDFSCtrlAddr;
  uint32 nDFSCmdAddr;
  uint32 nFlags;
  uint8 nMinPerfLevel;
  uint8 nMaxPerfLevel;
  uint8 nCurPerfLevel;
  uint8 nPrevPerfLevel;
  uint8 nPreXOPerfLevel;
  uint8 nNumOfRCGs;
  uint8 nNumOfPerfLvls;
  uint8 reserved;
  uint8 aPerfReqs[7];
  uint8 nCurRCGIdx;
  uint64 pBSPTable;
}ClockDFSType;

typedef struct 
{
  uint8 nMinLevel;
  uint8 nMaxLevel;
}ClockDFSMinMaxType;
/*=========================================================================
      Function Prototypes
==========================================================================*/
void Clock_InitDFSRegisters(void);
void Clock_DFSGenericSwitchFunc(uint32 eVCD, uint32 nReqPerfLevel);
void Clock_DFSBIMCSwitchFunc(uint32 eVCD, uint32 nReqPerfLevel);
void Clock_DFSIPASwitchFunc(uint32 eVCD, uint32 nReqPerfLevel);
void Clock_InitBIMCPlan(void);
void Clock_DFSSwitch(uint32 eVCDIDX, ClockBootPerfLevelType ePerfLevel);
#endif  /* __CLOCKDFS_H__ */ 



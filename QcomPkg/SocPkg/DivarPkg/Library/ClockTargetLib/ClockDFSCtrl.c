/*
===========================================================================
  @file Clock_DFSCtrl.c

  This file provides clock initialization for the Apps.
===========================================================================

                             Edit History


when      who           what, where, why
--------  ------------  ------------------------------------------------------
10/07/18  avk           Initial Divar revision, branched from Kona.

==============================================================================
            Copyright (c) 2018 QUALCOMM Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR

==============================================================================
*/

/*=========================================================================
      Include Files
==========================================================================*/
#include "ClockBSP.h"
#include "ClockBoot.h"
#include "HALclkHWIO.h"
#include "railway.h"
#include "busywait.h"
#include "ClockDriver.h"
#include "ddr_drivers.h"
#include "XBLConfig.h"
#include "boot_logger.h"
#include "ChipInfoDefs.h"
#include "ChipInfo.h"

/*=========================================================================
      Macro Definitions
==========================================================================*/

#define ISSUE_DIASBLE_PC_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal & ~DFS_CTRL_PWR_COLLAPSE_REQ_BMSK);

#define ISSUE_ENABLE_PC_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal | DFS_CTRL_PWR_COLLAPSE_REQ_BMSK);

#define ISSUE_DISABLE_CLK_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal | DFS_CTRL_CLK_DISABLE_REQ_BMSK);

#define ISSUE_ENABLE_CLK_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal & ~DFS_CTRL_CLK_DISABLE_REQ_BMSK);

#define DRIVE_PERF_LEVEL(nDFSCtrlAddr, nReqPerfLevel)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      nDFSCtrlVal &= ~DFS_CTRL_PERF_STATE_BMSK;\
                                      nDFSCtrlVal |= nReqPerfLevel << DFS_CTRL_PERF_STATE_SHFT;\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal);

#define ISSUE_PRE_WORK_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal | DFS_CTRL_PRE_WORK_REQ_BMSK);

#define CLR_PRE_WORK_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal & ~DFS_CTRL_PRE_WORK_REQ_BMSK);

#define ISSUE_PERF_CHANGE_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal | DFS_CTRL_PERF_CHANGE_REQ_BMSK);

#define CLR_PERF_CHANGE_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal & ~DFS_CTRL_PERF_CHANGE_REQ_BMSK);


#define ISSUE_POST_WORK_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal | DFS_CTRL_POST_WORK_REQ_BMSK);

#define CLR_POST_WORK_REQ(nDFSCtrlAddr)    nDFSCtrlVal = inp32(nDFSCtrlAddr);\
                                      outp32(nDFSCtrlAddr, nDFSCtrlVal & ~DFS_CTRL_POST_WORK_REQ_BMSK);

#define WAIT_TILL_CLEAR(nDFSCtrlAddr, bitfiled)  while( inp32(nDFSCtrlAddr)&bitfiled );
#define WAIT_TILL_SET(nDFSCtrlAddr, bitfiled)  while( (inp32(nDFSCtrlAddr)& bitfiled) == 0 );


#define IS_GCC_MODE(nPerf)  ((inp32(aVoteAddr + 0x4 *nPerf) & HWIO_GCC_RPMH_BIMC_PERF0_ENA_VOTE_GCC_MODE_BMSK)? 1:0)

#define XBL_CONFIG_SIZE                512
/*=========================================================================
     Externs
==========================================================================*/

extern boolean Boot_Clock_DCD;

/*=========================================================================
      Data
==========================================================================*/

ClockVRegLevelType aClockRailwayLUT[]=
{
/*  CLOCK_BOOT_PERF_NONE     */  CLOCK_VREG_LEVEL_OFF,
/*  CLOCK_BOOT_PERF_MIN      */  CLOCK_VREG_LEVEL_LOW_MINUS,
/*  CLOCK_BOOT_PERF_NOMINAL  */  CLOCK_VREG_LEVEL_NOMINAL,
/*  CLOCK_BOOT_PERF_MAX      */  CLOCK_VREG_LEVEL_HIGH,
/*  CLOCK_BOOT_PERF_DEFAULT  */  CLOCK_VREG_LEVEL_NOMINAL,

};

#define CLOCK_INIT_PERF_LEVELS            .nMinPerfLevel   =  0x0,       \
                                          .nCurPerfLevel   =  0x0,       \
                                          .nPrevPerfLevel  = 0xFF,       \
                                          .nPreXOPerfLevel = 0xFF        \

const ClockDFSBIMCMuxConfigType BIMCVCDTable [1][CLOCK_DFS_LPDDR4Y_PERF_LEVELS]=
{
[CLOCK_DFS_BIMC_RCG_IDX] ={
                             {     19200, 0, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    200000, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    300000, 0, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    451200, 0, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    547200, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    681600, 0, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW,          CLOCK_DDR_MODE_DDRCC,},
                             {    768000, 1, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW,          CLOCK_DDR_MODE_DDRCC,},
                             {   1017600, 1, CLOCK_VREG_LEVEL_LOW,	        CLOCK_VREG_LEVEL_NOMINAL,      CLOCK_DDR_MODE_DDRCC,},
                             {   1353600, 0, CLOCK_VREG_LEVEL_NOMINAL,      CLOCK_VREG_LEVEL_HIGH,         CLOCK_DDR_MODE_DDRCC,},
                             {   1555200, 1, CLOCK_VREG_LEVEL_NOMINAL,      CLOCK_VREG_LEVEL_HIGH,         CLOCK_DDR_MODE_DDRCC,},
                             {   1804800, 1, CLOCK_VREG_LEVEL_HIGH,		    CLOCK_VREG_LEVEL_HIGH_PLUS,	   CLOCK_DDR_MODE_DDRCC,},
							 {   2092800, 1, CLOCK_VREG_LEVEL_HIGH_PLUS,    CLOCK_VREG_LEVEL_HIGH_PLUS,    CLOCK_DDR_MODE_DDRCC,},
                         },
};

ClockDFSType ClockDFSBIMC =
{
.eVCDNum = CLOCK_DFS_BIMC_VCD_IDX,
.nDFSCtrlAddr= HWIO_ADDR(GCC_BIMC_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_BIMC_CH0_CMD_DFSR),
.pBSPTable = (uint64)BIMCVCDTable,
.nNumOfRCGs = 1,
.nNumOfPerfLvls = CLOCK_DFS_LPDDR4Y_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_LPDDR4Y_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};

const ClockDFSBIMCMuxConfigType BIMCVCDTableAD_LPDDR4 [1][CLOCK_DFS_LPDDR4Y_PERF_LEVELS]=
{
[CLOCK_DFS_BIMC_RCG_IDX] ={
                             {     19200, 0, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    200000, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    300000, 0, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    451200, 0, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    547200, 1, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    681600, 0, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW,          CLOCK_DDR_MODE_DDRCC,},
                             {    768000, 1, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW,          CLOCK_DDR_MODE_DDRCC,},
                             {   1017600, 1, CLOCK_VREG_LEVEL_LOW,	        CLOCK_VREG_LEVEL_NOMINAL,      CLOCK_DDR_MODE_DDRCC,},
                             {   1353600, 0, CLOCK_VREG_LEVEL_NOMINAL,      CLOCK_VREG_LEVEL_HIGH,         CLOCK_DDR_MODE_DDRCC,},
                             {   1555200, 1, CLOCK_VREG_LEVEL_NOMINAL,      CLOCK_VREG_LEVEL_HIGH,         CLOCK_DDR_MODE_DDRCC,},
                             {   1804800, 1, CLOCK_VREG_LEVEL_HIGH,         CLOCK_VREG_LEVEL_HIGH_PLUS,	   CLOCK_DDR_MODE_DDRCC,},
			     {   2092800, 1, CLOCK_VREG_LEVEL_HIGH_PLUS,    CLOCK_VREG_LEVEL_HIGH_PLUS,    CLOCK_DDR_MODE_DDRCC,},
                         },
};

const ClockDFSBIMCMuxConfigType BIMCVCDTableAD_LPDDR3 [1][CLOCK_DFS_LPDDR3_PERF_LEVELS]=
{
[CLOCK_DFS_BIMC_RCG_IDX] ={
                             {     19200, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    200000, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    300000, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    451200, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    547200, 1, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    681600, 1, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW,          CLOCK_DDR_MODE_DDRCC,},
                             {    768000, 1, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW,          CLOCK_DDR_MODE_DDRCC,},
                             {    931200, 1, CLOCK_VREG_LEVEL_LOW_PLUS,     CLOCK_VREG_LEVEL_LOW_PLUS,     CLOCK_DDR_MODE_DDRCC,},
                         },
};

const ClockDFSBIMCMuxConfigType BIMCVCDTable1 [1][CLOCK_DFS_LPDDR3_PERF_LEVELS]=
{
[CLOCK_DFS_BIMC_RCG_IDX] ={
                             {     19200, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    200000, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    300000, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    451200, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    547200, 1, CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_VREG_LEVEL_LOW_MINUS,    CLOCK_DDR_MODE_GCC,},
                             {    681600, 1, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW,          CLOCK_DDR_MODE_DDRCC,},
                             {    768000, 1, CLOCK_VREG_LEVEL_LOW,          CLOCK_VREG_LEVEL_LOW,          CLOCK_DDR_MODE_DDRCC,},
                             {    931200, 1, CLOCK_VREG_LEVEL_LOW_PLUS,     CLOCK_VREG_LEVEL_LOW_PLUS,     CLOCK_DDR_MODE_DDRCC,},
                         },
};

const ClockDFSMuxConfigType CEVCDTable[1][CLOCK_DFS_CE_PERF_LEVELS]=
{
[CLOCK_DFS_CE_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     19200, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     85714, CLOCK_VREG_LEVEL_LOW,},
                             {    192000, CLOCK_VREG_LEVEL_NOMINAL,},
                         },
};
                             
ClockDFSType ClockDFSCE =
{
.eVCDNum = CLOCK_DFS_CE_VCD_IDX,
.nDFSCtrlAddr = HWIO_ADDR(GCC_CE_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_CE_CMD_DFSR),
.pBSPTable = (uint64)CEVCDTable,
.nNumOfRCGs = 1,
.nNumOfPerfLvls = CLOCK_DFS_CE_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_CE_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};


const ClockDFSMuxConfigType CNOCVCDTable[2][CLOCK_DFS_CNOC_PERF_LEVELS]=
{
[CLOCK_DFS_CNOC_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     19200, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     33333, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     37500, CLOCK_VREG_LEVEL_LOW,},
                             {     37500, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {     75000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {     75000, CLOCK_VREG_LEVEL_HIGH,},
                         },
[CLOCK_DFS_SNOC_PERIPH_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     19200, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     33333, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     50000, CLOCK_VREG_LEVEL_LOW,},
                             {     75000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    100000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    133333, CLOCK_VREG_LEVEL_HIGH,},
                         },
};
                             
ClockDFSType ClockDFSCNOC =
{
.eVCDNum = CLOCK_DFS_CNOC_VCD_IDX,
.nDFSCtrlAddr = HWIO_ADDR(GCC_CNOC_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_CNOC_CMD_DFSR),
.pBSPTable = (uint64)CNOCVCDTable,
.nNumOfRCGs = 2,
.nNumOfPerfLvls = CLOCK_DFS_CNOC_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_CNOC_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};


const ClockDFSMuxConfigType IPAVCDTable[1][CLOCK_DFS_IPA_PERF_LEVELS]=
{
[CLOCK_DFS_IPA_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    100000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    200000, CLOCK_VREG_LEVEL_LOW,},
                             {    300000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    384000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    466500, CLOCK_VREG_LEVEL_HIGH,},
                         },
};
                             
ClockDFSType ClockDFSIPA =
{
.eVCDNum = CLOCK_DFS_IPA_VCD_IDX,
.nDFSCtrlAddr = HWIO_ADDR(GCC_IPA_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_IPA_CMD_DFSR),
.pBSPTable = (uint64)IPAVCDTable,
.nNumOfRCGs = 1,
.nNumOfPerfLvls = CLOCK_DFS_IPA_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_IPA_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};

const ClockDFSMuxConfigType MMNRTVCDTable[1][CLOCK_DFS_MMNRT_PERF_LEVELS]=
{
[CLOCK_DFS_MMNRT_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    150000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    240000, CLOCK_VREG_LEVEL_LOW,},
                             {    300000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    355333, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    426400, CLOCK_VREG_LEVEL_HIGH,},
                         },
};
ClockDFSType ClockDFSMMNRT =
{
.eVCDNum = CLOCK_DFS_MMNRT_VCD_IDX,
.nDFSCtrlAddr = HWIO_ADDR(GCC_MMNRT_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_MMNRT_CMD_DFSR),
.pBSPTable = (uint64)MMNRTVCDTable,
.nNumOfRCGs = 1,
.nNumOfPerfLvls = CLOCK_DFS_MMNRT_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_MMNRT_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};

const ClockDFSMuxConfigType MMRTVCDTable[1][CLOCK_DFS_MMRT_PERF_LEVELS]=
{
[CLOCK_DFS_MMRT_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    150000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    240000, CLOCK_VREG_LEVEL_LOW,},
                             {    300000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    355333, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    426400, CLOCK_VREG_LEVEL_HIGH,},
                         },
};
ClockDFSType ClockDFSMMRT =
{
.eVCDNum = CLOCK_DFS_MMRT_VCD_IDX,
.nDFSCtrlAddr = HWIO_ADDR(GCC_MMRT_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_MMRT_CMD_DFSR),
.pBSPTable = (uint64)MMRTVCDTable,
.nNumOfRCGs = 1,
.nNumOfPerfLvls = CLOCK_DFS_MMRT_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_MMRT_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};

const ClockDFSMuxConfigType QUPV3VCDTable[1][CLOCK_DFS_QUPV3_PERF_LEVELS]=
{
[CLOCK_DFS_QUP_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     19200, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     50000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    100000, CLOCK_VREG_LEVEL_LOW,},
                             {    150000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    200000, CLOCK_VREG_LEVEL_NOMINAL,},
                         },
};
ClockDFSType ClockDFSQUPV3 =
{
.eVCDNum = CLOCK_DFS_QUPV3_VCD_IDX,
.nDFSCtrlAddr = HWIO_ADDR(GCC_QUPV3_CORE_2X_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_QUPV3_CORE_2X_CMD_DFSR),
.pBSPTable = (uint64)QUPV3VCDTable,
.nNumOfRCGs = 1,
.nNumOfPerfLvls = CLOCK_DFS_QUPV3_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_QUPV3_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};

const ClockDFSMuxConfigType SHUBVCDTable[4][CLOCK_DFS_SHUB_PERF_LEVELS]=
{
[CLOCK_DFS_COMPUTE_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    150000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    200000, CLOCK_VREG_LEVEL_LOW,},
                             {    300000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    384000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    533000, CLOCK_VREG_LEVEL_HIGH,},
                         },
[CLOCK_DFS_CPU_GNOC_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    300000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    466500, CLOCK_VREG_LEVEL_LOW,},
                             {    600000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    806400, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    933000, CLOCK_VREG_LEVEL_HIGH,},
                         },
[CLOCK_DFS_MMU_TCU_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    150000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    200000, CLOCK_VREG_LEVEL_LOW,},
                             {    300000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    384000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    533000, CLOCK_VREG_LEVEL_HIGH,},
                         },
[CLOCK_DFS_MSS_Q6_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    300000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    403200, CLOCK_VREG_LEVEL_LOW,},
                             {    426400, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    600000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    710666, CLOCK_VREG_LEVEL_HIGH,},
                         },
};
ClockDFSType ClockDFSSHUB =
{
.eVCDNum = CLOCK_DFS_SHUB_VCD_IDX,  
.nDFSCtrlAddr = HWIO_ADDR(GCC_SHUB_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_SHUB_CMD_DFSR),
.pBSPTable = (uint64)SHUBVCDTable,
.nNumOfRCGs = 4,
.nNumOfPerfLvls = CLOCK_DFS_SHUB_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_SHUB_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};

//Below voltage levels needs to checked. Manually updated as per IPCAT.
const ClockDFSMuxConfigType SNOCVCDTable[3][CLOCK_DFS_SNOC_PERF_LEVELS]=
{
[CLOCK_DFS_SNOC_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     19200, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     75000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    120000, CLOCK_VREG_LEVEL_LOW,},
                             {    150000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    200000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    240000, CLOCK_VREG_LEVEL_HIGH,},
                         },
[CLOCK_DFS_SNOC_GC_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     19200, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     75000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    150000, CLOCK_VREG_LEVEL_LOW,},
                             {    150000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    300000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    355333, CLOCK_VREG_LEVEL_HIGH,},
                         },
[CLOCK_DFS_SNOC_LPASS_RCG_IDX] ={
                             {         0, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {     19200, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    100000, CLOCK_VREG_LEVEL_LOW_MINUS,},
                             {    200000, CLOCK_VREG_LEVEL_LOW,},
                             {    200000, CLOCK_VREG_LEVEL_LOW_PLUS,},
                             {    384000, CLOCK_VREG_LEVEL_NOMINAL,},
                             {    533000, CLOCK_VREG_LEVEL_HIGH,},
                         },
};
ClockDFSType ClockDFSSNOC =
{
.eVCDNum = CLOCK_DFS_SNOC_VCD_IDX,
.nDFSCtrlAddr = HWIO_ADDR(GCC_SYS_NOC_DFS_CTRL),
.nDFSCmdAddr = HWIO_ADDR(GCC_RPMH_SYS_NOC_CMD_DFSR),
.pBSPTable = (uint64)SNOCVCDTable,
.nNumOfRCGs = 3,
.nNumOfPerfLvls = CLOCK_DFS_SNOC_PERF_LEVELS,
.nMaxPerfLevel = CLOCK_DFS_SNOC_PERF_LEVELS-1,
 CLOCK_INIT_PERF_LEVELS,
};


 ClockDFSType *pDFSDataTables[] =
{
 &ClockDFSBIMC,
 &ClockDFSCE,
 &ClockDFSCNOC,
 &ClockDFSIPA,
 &ClockDFSMMNRT,
 &ClockDFSMMRT,
 &ClockDFSQUPV3,
 &ClockDFSSHUB,
 &ClockDFSSNOC,
 0,
};
 
void *pClockPlanTables[] =
{
 (void *)&BIMCVCDTable,
 (void *)&CEVCDTable,
 (void *)&CNOCVCDTable,
 (void *)&IPAVCDTable,
 (void *)&MMNRTVCDTable,
 (void *)&MMRTVCDTable,
 (void *)&QUPV3VCDTable,
 (void *)&SHUBVCDTable,
 (void *)&SNOCVCDTable,
 0,
};


/* The current rate of the DDR clock in kHz */
static uint32 nDDRSpeedKHz = 200000;

/*=========================================================================
      Function Definitions
=========================================================================*/

uint8 Clock_ConvertVoltToPerfLevel(ClockDFSType *pDFS, uint16 volt)
{
  uint8 eVCDNum = pDFS->eVCDNum;
  uint8 i =0;
  ClockDFSMuxConfigType *pClkPlan = (ClockDFSMuxConfigType *)pDFSDataTables[eVCDNum]->pBSPTable;
  ClockDFSBIMCMuxConfigType *pBimcClkPlan = (ClockDFSBIMCMuxConfigType *)pDFSDataTables[eVCDNum]->pBSPTable;


  while ( i < pDFSDataTables[eVCDNum]->nNumOfPerfLvls )
  {
    if(eVCDNum == CLOCK_DFS_BIMC_VCD_IDX)
    {
      if(pBimcClkPlan[i].eVRegLevel <= volt) 
      {
        i++; continue;
      }
      break;
    }
    else if(pClkPlan[i].eVRegLevel <= volt) 
    {
      i++; continue;
    }
    break;
  }

  return i-1;
}

uint16 (*xblconfiglocal)[11];

  /* 
  * Volt
  * Boot_Clock_DCD
  * ClockDFSBIMC
  * ClockDFSCE
  * ClockDFSCONC
  * ClockDFSIPA
  * ClockDFSMMNRT
  * ClockDFSMMRT
  * ClockDFSQUPV3
  * ClockDFSSHUB
  * ClockDFSSNOC
  * 
  */

void Clock_SetMinMax(void)
{
  uint8 i=0, nMinVal, nMaxVal;
  uint16 perfvalue = 0;
  uint16 volt = (*xblconfiglocal)[0];/* read from xbl_config */
  Boot_Clock_DCD = (*xblconfiglocal)[1];

  /* Take care for unsupported lower voltages */
  if(volt != 0xffff)
  {
    while(pDFSDataTables[i])
    {
      perfvalue = Clock_ConvertVoltToPerfLevel(pDFSDataTables[i], volt);
      pDFSDataTables[i]->nMinPerfLevel = perfvalue;
      pDFSDataTables[i]->nMaxPerfLevel = perfvalue;
      i++;
    }
    return;
  }

  while(pDFSDataTables[i])
  {
    perfvalue = (*xblconfiglocal)[i+2];
    nMinVal = perfvalue >> 8;
    nMaxVal = perfvalue;

    if( nMinVal >= pDFSDataTables[i]->nNumOfPerfLvls ||
        nMaxVal >= pDFSDataTables[i]->nNumOfPerfLvls )
    {
		i++;
		continue;
    }

    pDFSDataTables[i]->nMinPerfLevel = nMinVal;
    pDFSDataTables[i]->nMaxPerfLevel = nMaxVal;
    i++;
  }
  return;
}

/* =========================================================================
**  Function : Clock_XBLConfigInit
** =========================================================================*/

void Clock_XBLConfigInit(void)
{

  uint32 xbl_cfg_h=0,read_offset=0,xbl_cfg_size = 0;
  xblconfig_status_type xblcfg_err_flag = XBLCONFIG_SUCCESS;
  DALResult eResult = DAL_ERROR;
   
  // XBLConfig Initialization
  xblcfg_err_flag |= xblconfig_open("/clockxblconfig", &xbl_cfg_h, &xbl_cfg_size);
  if(xblcfg_err_flag == XBLCONFIG_SUCCESS)
  {
    eResult = DALSYS_Malloc(XBL_CONFIG_SIZE,(void *)&xblconfiglocal);
    if(eResult == DAL_SUCCESS)
    {
      xblcfg_err_flag |= xblconfig_read(xbl_cfg_h, read_offset, xbl_cfg_size, xblconfiglocal);
      if((xblcfg_err_flag == XBLCONFIG_SUCCESS) && (xbl_cfg_size != 0) )
      {
        Clock_SetMinMax();
      }
      else
      {
        boot_log_message("Unable to parse the Clock XBLConfig data from binary");
        return;
      }
    }
    else
    {
      boot_log_message("Unable to allocate memory for Clock XBLConfig buffer");
      return;
    }
    xblcfg_err_flag |= xblconfig_close(xbl_cfg_h);
    if(xblcfg_err_flag != XBLCONFIG_SUCCESS)
    {
      boot_log_message("Unable to close the XBLConfig binary");
    }
  }
}

/* =========================================================
**  Function : Clock_InitBIMCPlan()
** =======================================================*/
/* Choose the appropriate clockplan table based on the DDR type being used.
 * @param None
 * @return None
*/

void Clock_InitBIMCPlan(void)
{
  DDR_TYPE ddr_type;
  ddr_type = ddr_get_ddr_type();
  ChipInfoSKUInfoType SKUInfo;

  if (CHIPINFO_SUCCESS == ChipInfo_GetSKU(&SKUInfo))
  {
    if(SKUInfo.eSKU == CHIPINFO_SKU_AD )
    {
      ClockDFSBIMC.pBSPTable      = (uint64)(&BIMCVCDTableAD_LPDDR4);
      ClockDFSBIMC.nNumOfPerfLvls = (sizeof(BIMCVCDTableAD_LPDDR4))/(sizeof(BIMCVCDTableAD_LPDDR4[0][0]));
      ClockDFSBIMC.nMaxPerfLevel  = ClockDFSBIMC.nNumOfPerfLvls-1 ;
      pClockPlanTables[CLOCK_DFS_BIMC_VCD_IDX] = (void*)&BIMCVCDTableAD_LPDDR4;
    }
  }

  if(ddr_type == DDR_TYPE_LPDDR3)
  {
    ClockDFSBIMC.pBSPTable      = (uint64)(&BIMCVCDTable1);
    ClockDFSBIMC.nNumOfPerfLvls = (sizeof(BIMCVCDTable1))/(sizeof(BIMCVCDTable1[0][0]));
    ClockDFSBIMC.nMaxPerfLevel  = CLOCK_DFS_LPDDR3_PERF_LEVELS-1 ;
    pClockPlanTables[CLOCK_DFS_BIMC_VCD_IDX] = (void*)&BIMCVCDTable1;

    if (CHIPINFO_SUCCESS == ChipInfo_GetSKU(&SKUInfo))
    {
      if(SKUInfo.eSKU == CHIPINFO_SKU_AD )
      {
        ClockDFSBIMC.pBSPTable      = (uint64)(&BIMCVCDTableAD_LPDDR3);
        ClockDFSBIMC.nNumOfPerfLvls = (sizeof(BIMCVCDTableAD_LPDDR3))/(sizeof(BIMCVCDTableAD_LPDDR3[0][0]));
        ClockDFSBIMC.nMaxPerfLevel  = CLOCK_DFS_LPDDR3_PERF_LEVELS-1 ;
        pClockPlanTables[CLOCK_DFS_BIMC_VCD_IDX] = (void*)&BIMCVCDTableAD_LPDDR3;
      }
    }
  }

  return;
}
/* =========================================================
**  Function : Clock_SetDDRMinMax()
** =======================================================*/
/* 
 * Function is used for setting minimum and maximum DDR speed.
 *
 * @param 
 *   nDDRMin - Minimum DDR speed index.
 *   nDDRMax - Maximum DDR speed index.
 * @return 
 *   TRUE  - Min and Max are in supporting range
 *   FALSE - Min and Max are NOT in supporting range.  No setting effective.
 */
boolean Clock_SetDDRMinMax( uint8 nDDRMin, uint8 nDDRMax )
{
  uint32 nMaxperLvls = ClockDFSBIMC.nNumOfPerfLvls-1;

  /* Check if Min and Max are in supportive range */
  if ( (nDDRMin > nMaxperLvls) || (nDDRMin > nMaxperLvls) )
  {
    return FALSE;
  }

  /* Over-write Max if it is higher than supportive levels */
  if ( nDDRMax > nMaxperLvls )
  {
    nDDRMax = nMaxperLvls;
  }
  ClockDFSBIMC.nMinPerfLevel = nDDRMin;
  ClockDFSBIMC.nMaxPerfLevel = nDDRMax;

  return TRUE;
}


/* =========================================================
**  Function : Clock_GetDDRMinMax()
** =======================================================*/
/* 
 * Function is used for getting minimum and maximum DDR level index.
 *
 * @param 
 *   pDDRMin - Pointer to Minimum DDR speed index.
 *   pDDRMax - Pointer to Maximum DDR speed index.
 * @return 
 *   None
 */
void Clock_GetDDRMinMax( uint8 *pDDRMin, uint8 *pDDRMax )
{
  *pDDRMin = ClockDFSBIMC.nMinPerfLevel;
  *pDDRMax = ClockDFSBIMC.nMaxPerfLevel;
}



/* =========================================================
**  Function : Clock_DDRSpeed()
** =======================================================*/
/* 
 * @param None
 * @return The clock rate of DDR in kHz
 */
uint32 Clock_DDRSpeed()
{
  return nDDRSpeedKHz;
}


/* ============================================================================
**  Function : Clock_BIMCQuery
** ============================================================================
*/
/*!
 
  This function lets the client query the BIMC frequency plan and the number 
  of supported frequencies.
  @return
  NONE
  @dependencies
  None.

*/
void Clock_BIMCQuery(ClockQueryType nQuery, void* pResource)
{
  uint32 nIdx;
  uint32 *pnData;
  ClockPlanType *pBimcClkPlan;
  ClockDFSBIMCMuxConfigType *pClkPlanTable = (ClockDFSBIMCMuxConfigType *)(ClockDFSBIMC.pBSPTable);

  /* Return early if no output buffer is given. */
  if ( pResource == NULL )  return;
  switch ( nQuery )
  {
    case CLOCK_RESOURCE_QUERY_NUM_PERF_LEVELS:
      pnData = (uint32 *)pResource;
      *pnData = ClockDFSBIMC.nNumOfPerfLvls;
      break;

    case CLOCK_RESOURCE_QUERY_ALL_FREQ_KHZ:
      pBimcClkPlan = (ClockPlanType*)pResource;

      for ( nIdx =0; nIdx < ClockDFSBIMC.nNumOfPerfLvls; nIdx++ )
      {
        pBimcClkPlan[nIdx].nFreqKHz   = pClkPlanTable[nIdx].nFreqKHz;
        pBimcClkPlan[nIdx].eVRegLevel = (railway_corner)(pClkPlanTable[nIdx].eVRegLevel); /* Sharing VDDCX Corner only */
        pBimcClkPlan[nIdx].eMode      = pClkPlanTable[nIdx].eMode;
      }
      break;

    default:
      return;
  }
}

/* =========================================================================
**  Function : Clock_SetBIMCSpeed
** =========================================================================*/
/*!
    Switch DDR and the related BIMC roots to the requested frequency

    @param -  nFreqHz [in] Frequency to search for in the table
    @return - FALSE on fail, TRUE on success

    @dependencies
    None.

    @sa None
*/
boolean Clock_SetBIMCSpeed(uint32 nFreqKHz )
{
  ClockDFSBIMCMuxConfigType *pClkPlanTable = (ClockDFSBIMCMuxConfigType *)(ClockDFSBIMC.pBSPTable);
  uint8 nIdx = ClockDFSBIMC.nMinPerfLevel;

  while( nIdx < ClockDFSBIMC.nMaxPerfLevel && pClkPlanTable[nIdx].nFreqKHz < nFreqKHz)
  {
    nIdx++;
  }

  Clock_DFSBIMCSwitchFunc(CLOCK_DFS_BIMC_VCD_IDX, nIdx);
  nDDRSpeedKHz = pClkPlanTable[nIdx].nFreqKHz;

  return TRUE;
}

ClockDFSMinMaxType aDFSMinMaxTable [CLOCK_DFS_MAX_VCD_IDX] =
{
  {0x0, CLOCK_DFS_LPDDR4Y_PERF_LEVELS -1 },
  {0x0, CLOCK_DFS_CE_PERF_LEVELS      -1 },
  {0x0, CLOCK_DFS_CNOC_PERF_LEVELS    -1 },
  {0x0, CLOCK_DFS_IPA_PERF_LEVELS     -1 },
  {0x0, CLOCK_DFS_MMNRT_PERF_LEVELS   -1 },
  {0x0, CLOCK_DFS_MMRT_PERF_LEVELS    -1 },
  {0x0, CLOCK_DFS_QUPV3_PERF_LEVELS   -1 },
  {0x0, CLOCK_DFS_SHUB_PERF_LEVELS    -1 },
  {0x0, CLOCK_DFS_SNOC_PERF_LEVELS    -1 },
};

void Clock_DFSSwitch(uint32 eVCDNum, ClockBootPerfLevelType ePerfLevel)
{

  ClockDFSType *pDFSInfo;
  ClockDFSMuxConfigType *pClkPlanTable;
  uint32 nPerfLvl;

  if(eVCDNum >= CLOCK_DFS_MAX_VCD_IDX) return;
 
  pDFSInfo= pDFSDataTables[eVCDNum];
  pClkPlanTable = (ClockDFSMuxConfigType *) (pDFSInfo->pBSPTable);
  uint32 nMaxPerfLevel = pDFSInfo->nMaxPerfLevel;
  uint32 nMinPerfLevel =  pDFSInfo->nMinPerfLevel;
  ClockVRegLevelType eVregLvl =  aClockRailwayLUT[ePerfLevel];

  /* Adjust the request to fit in the supported clockplan */
  if(eVregLvl < pClkPlanTable[nMinPerfLevel].eVRegLevel) eVregLvl = pClkPlanTable[nMinPerfLevel].eVRegLevel;
  if(eVregLvl > pClkPlanTable[nMaxPerfLevel].eVRegLevel) eVregLvl = pClkPlanTable[nMaxPerfLevel].eVRegLevel;
  
  nPerfLvl = nMinPerfLevel;
  while( nPerfLvl < pDFSInfo->nNumOfPerfLvls && pClkPlanTable[nPerfLvl].eVRegLevel <= eVregLvl)
  {
    nPerfLvl++;
  }
  //if(nPerfLvl == pDFSInfo->nNumOfPerfLvls || eVregLvl > pClkPlanTable[nPerfLvl].eVRegLevel) nPerfLvl--;
  nPerfLvl--;

  Clock_DFSGenericSwitchFunc(eVCDNum, nPerfLvl);
  return;
}

void Clock_DFSGenericSwitchFunc(uint32 eVCD, uint32 nReqPerfLevel)
{
  ClockDFSType *pDFSInfo = pDFSDataTables[eVCD];
  ClockDFSMuxConfigType *pClkPlanTable = (ClockDFSMuxConfigType *) (pDFSInfo->pBSPTable);
  
  uint64 nDFSCtrlAddr = pDFSInfo->nDFSCtrlAddr;
  uint32 nDFSCtrlVal;
  uint32 nCurPerfLevel = pDFSInfo->nCurPerfLevel;
  railway_corner eReqVRegLvl;
  
  if(eVCD == CLOCK_DFS_BIMC_VCD_IDX || eVCD == CLOCK_DFS_IPA_VCD_IDX || eVCD >= CLOCK_DFS_MAX_VCD_IDX) return;

  /* Adjust the PerfLevel to supported MaxPerfLevel */
  if (nReqPerfLevel > pDFSInfo->nMaxPerfLevel) nReqPerfLevel = pDFSInfo->nMaxPerfLevel;

  /* 1. If requested PerfLevel is equivalent to Current PerfLevel return */
  if(nCurPerfLevel == nReqPerfLevel) return;

  eReqVRegLvl = (railway_corner)(pClkPlanTable[nReqPerfLevel].eVRegLevel);

  /* 2. Switch the Cx/Mx/EBI Rails if requested PerfLevel is Higher Corner */
  if(pClkPlanTable[nCurPerfLevel].eVRegLevel < pClkPlanTable[nReqPerfLevel].eVRegLevel)
  {
    if(!Clock_SwitchRail(CLOCK_RAIL_CX, eReqVRegLvl, CLOCK_RAIL_CLIENT_BOOT)) return;
  }

  if(nCurPerfLevel == 0)
  {
    /* Turn ON the Clocks by removing the disable signal */
    ISSUE_ENABLE_CLK_REQ(nDFSCtrlAddr);
    WAIT_TILL_CLEAR(nDFSCtrlAddr, DFS_CTRL_CLK_DISABLE_DONE_BMSK);

    /* Turn ON the GDSCRs associated with the VCD */
    ISSUE_DIASBLE_PC_REQ(nDFSCtrlAddr);
    WAIT_TILL_CLEAR(nDFSCtrlAddr, DFS_CTRL_PWR_COLLAPSE_DONE_BMSK);
  }

  /* 4. Drive the Perf state to the Requested level. */
  DRIVE_PERF_LEVEL(nDFSCtrlAddr, nReqPerfLevel);

  /* 5. Turn on the required PLLs */
  ISSUE_PRE_WORK_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PRE_WORK_DONE_BMSK);
  CLR_PRE_WORK_REQ(nDFSCtrlAddr);

  /* 6. Update the RCG Mux Config */
  ISSUE_PERF_CHANGE_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PERF_CHANGE_DONE_BMSK); /* Poll Till the PERF_CHANGE_DONE bit is set */
  CLR_PERF_CHANGE_REQ(nDFSCtrlAddr);

  /* 7. Remove the vote from the previous PLL */
  ISSUE_POST_WORK_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_POST_WORK_DONE_BMSK);/* Poll Till the POST_WORK_DONE bit is set */
  CLR_POST_WORK_REQ(nDFSCtrlAddr);

  if(nReqPerfLevel == 0)
  {
    /* Turn OFF the GDSCRs associated with the VCD */
    ISSUE_ENABLE_PC_REQ(nDFSCtrlAddr);
    WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PWR_COLLAPSE_DONE_BMSK); /* Poll Till the PWR_COLLAPSE_DONE bit is set */

    /* Turn OFF the Clocks by asserting the disable signal */
    ISSUE_DISABLE_CLK_REQ(nDFSCtrlAddr);
    WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_CLK_DISABLE_DONE_BMSK);  /* Poll Till the CLK_DISABLE_DONE bit is set */
  }

  /* 8. Switch the Cx/Mx/EBI Rails if requested PerfLevel is Lower Corner */
  if(pClkPlanTable[nCurPerfLevel].eVRegLevel  > pClkPlanTable[nReqPerfLevel].eVRegLevel)
  {
    if(!Clock_SwitchRail(CLOCK_RAIL_CX, eReqVRegLvl, CLOCK_RAIL_CLIENT_BOOT)) return;
  }

  pDFSInfo->nCurPerfLevel = nReqPerfLevel;
  return;

}


void Clock_DFSBIMCSwitchFunc(uint32 eVCD, uint32 nReqPerfLevel)
{
  ClockDFSType *pDFSInfo = &ClockDFSBIMC;
  ClockDFSBIMCMuxConfigType *pClkPlanTable = (ClockDFSBIMCMuxConfigType *)(pDFSInfo->pBSPTable);
  static uint32 nNextCPLLxClk              = 0; /* Initial switch always happens from CPLL1 to CPLL0 */
  uint64 nDFSCtrlAddr =pDFSInfo->nDFSCtrlAddr;
  uint32 nCurPerfLevel = pDFSInfo->nCurPerfLevel;
  uintnt nCPLLx[]                          = { HWIO_ADDR(GCC_BIMC_DDR_CPLL0_CBCR),
                                               HWIO_ADDR(GCC_BIMC_DDR_CPLL1_CBCR) };
  railway_corner eReqVRegLvl, eReqEBILvl;
  uint32 nDFSCtrlVal;
  static boolean bIsDDRInitDone = FALSE;

  if(eVCD != CLOCK_DFS_BIMC_VCD_IDX) {/*assert here*/ return;}

  /* 1. If requested PerfLevel is equivalent to Current PerfLevel return */
  //if( nCurPerfLevel == nReqPerfLevel) return;

  /* Adjust the PerfLevel to supported MaxPerfLevel */
  if (nReqPerfLevel > pDFSInfo->nMaxPerfLevel) nReqPerfLevel = pDFSInfo->nMaxPerfLevel;

  if( pClkPlanTable[nCurPerfLevel].eMode == CLOCK_DDR_MODE_DDRCC && 
      pClkPlanTable[nReqPerfLevel].eMode == CLOCK_DDR_MODE_GCC )
  {
    nNextCPLLxClk = 0;
  }

  eReqVRegLvl = (railway_corner)(pClkPlanTable[nReqPerfLevel].eVRegLevel);
  eReqEBILvl  = (railway_corner)(pClkPlanTable[nReqPerfLevel].eEBIVRegLevel);

  /* 2. Switch the Cx/Mx/EBI Rails if requested PerfLevel is Higher Corner */
  if(pClkPlanTable[nCurPerfLevel].eEBIVRegLevel < pClkPlanTable[nReqPerfLevel].eEBIVRegLevel)
  {
    Clock_SwitchRail(CLOCK_RAIL_MX, eReqEBILvl, CLOCK_RAIL_CLIENT_DDR);
  }
  if(pClkPlanTable[nCurPerfLevel].eVRegLevel < pClkPlanTable[nReqPerfLevel].eVRegLevel)
  {
    Clock_SwitchRail(CLOCK_RAIL_CX, eReqVRegLvl, CLOCK_RAIL_CLIENT_DDR);
  }

  if(nCurPerfLevel == 0) /*Assuming bimc_power_restore = 1 */
  {
    /* Turn ON the Clocks by removing the disable signal */
    ISSUE_ENABLE_CLK_REQ(nDFSCtrlAddr);
    WAIT_TILL_CLEAR(nDFSCtrlAddr, DFS_CTRL_CLK_DISABLE_DONE_BMSK);       /* Poll Till the CLK_DISABLE_DONE bit is cleared */
#if 0  /*Enabled in the Clock_DebugInit */
    /* Turn ON the GDSCRs associated with the VCD */
    HWIO_OUTF(GCC_BIMC_GDSCR, SW_COLLAPSE, 0);
    while(HWIO_INF(GCC_BIMC_GDSCR, PWR_ON) == 0);  // loop while off
#endif
    /* DUMMY SWITCH: Turn ON the GDSCRs associated with the VCD */
    ISSUE_DIASBLE_PC_REQ(nDFSCtrlAddr);
    WAIT_TILL_CLEAR(nDFSCtrlAddr, DFS_CTRL_PWR_COLLAPSE_DONE_BMSK);      /* Poll Till the PWR_COLLAPSE_DONE bit is cleared */
  }

  if(pClkPlanTable[nReqPerfLevel].eMode == CLOCK_DDR_MODE_GCC)
  {
    Clock_ToggleClock(nCPLLx[nNextCPLLxClk], CLK_TOGGLE_ENABLE);
  }

  DRIVE_PERF_LEVEL(nDFSCtrlAddr, nReqPerfLevel);
  /* 5. Turn on the required PLLs and switch the RCG mux as well */
  ISSUE_PRE_WORK_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PRE_WORK_DONE_BMSK);       /* Poll Till the PRE_WORK_DONE bit is set */
  CLR_PRE_WORK_REQ(nDFSCtrlAddr);

  if( bIsDDRInitDone == TRUE )
  {
    /* 6. MCCC Clock Switch should be carried out here */
  ddr_pre_clock_switch( pClkPlanTable[nCurPerfLevel].nFreqKHz, pClkPlanTable[nReqPerfLevel].nFreqKHz, SDRAM_INTERFACE_0);
  ddr_clock_switch( pClkPlanTable[nCurPerfLevel].nFreqKHz, pClkPlanTable[nReqPerfLevel].nFreqKHz, SDRAM_INTERFACE_0);
  ddr_post_clock_switch( pClkPlanTable[nCurPerfLevel].nFreqKHz, pClkPlanTable[nReqPerfLevel].nFreqKHz, SDRAM_INTERFACE_0);
  }

  /* 6. DUMMY SWITCH: Update the RCG Mux Config */
  ISSUE_PERF_CHANGE_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PERF_CHANGE_DONE_BMSK);    /* Poll Till the PERF_CHANGE_DONE bit is set */
  CLR_PERF_CHANGE_REQ(nDFSCtrlAddr);

  /* 7. Remove the vote from the previous PLL */
  ISSUE_POST_WORK_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_POST_WORK_DONE_BMSK);      /* Poll Till the POST_WORK_DONE bit is set */
  CLR_POST_WORK_REQ(nDFSCtrlAddr);

  /* Turn off previous CPLLx i.e, CPLLx that is required to be ON in the next switch */
  Clock_ToggleClock(nCPLLx[1-nNextCPLLxClk], CLK_TOGGLE_DISABLE);


  if(nReqPerfLevel == 0)
  {
#if 0
    /* Turn ON the GDSCRs associated with the VCD */
    HWIO_OUTF(GCC_BIMC_GDSCR, SW_COLLAPSE, 1);
    while(HWIO_INF(GCC_BIMC_GDSCR, PWR_ON));
#endif

    /* DUMMY SWITCH: Turn OFF the GDSCRs associated with the VCD */
    ISSUE_ENABLE_PC_REQ(nDFSCtrlAddr);
    WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PWR_COLLAPSE_DONE_BMSK); /* Poll Till the PWR_COLLAPSE_DONE bit is set */

    /* Turn OFF the Clocks by asserting the disable signal */
    ISSUE_DISABLE_CLK_REQ(nDFSCtrlAddr);
    WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_CLK_DISABLE_DONE_BMSK);  /* Poll Till the CLK_DISABLE_DONE bit is set */

    Clock_ToggleClock(HWIO_ADDR(GCC_BIMC_DDR_CPLL0_CBCR), CLK_TOGGLE_DISABLE);
    Clock_ToggleClock(HWIO_ADDR(GCC_BIMC_DDR_CPLL1_CBCR), CLK_TOGGLE_DISABLE);
  }

  /* 8. Switch the Cx/Mx/EBI Rails if requested PerfLevel is Lower Corner */
  if(pClkPlanTable[nCurPerfLevel].eVRegLevel > pClkPlanTable[nReqPerfLevel].eVRegLevel)
  {
    Clock_SwitchRail(CLOCK_RAIL_CX, eReqVRegLvl, CLOCK_RAIL_CLIENT_DDR);
  }
  if(pClkPlanTable[nCurPerfLevel].eEBIVRegLevel > pClkPlanTable[nReqPerfLevel].eEBIVRegLevel)
  {
    Clock_SwitchRail(CLOCK_RAIL_MX, eReqEBILvl, CLOCK_RAIL_CLIENT_DDR);
  }

  nNextCPLLxClk = 1 - nNextCPLLxClk;  /* Record the CPLLx for next switch */
  pDFSInfo->nCurPerfLevel = nReqPerfLevel;

  if(bIsDDRInitDone == FALSE) bIsDDRInitDone = TRUE;

  return;
}


void Clock_DFSIPASwitchFunc(uint32 eVCD, uint32 nReqPerfLevel)
{
  if(eVCD != CLOCK_DFS_IPA_VCD_IDX ) return;

  ClockDFSType *pDFSInfo = pDFSDataTables[eVCD];
  ClockDFSMuxConfigType *pClkPlanTable = (ClockDFSMuxConfigType *) (pDFSInfo->pBSPTable);
  uint64 nDFSCtrlAddr = pDFSInfo->nDFSCtrlAddr;
  uint32 nDFSCtrlVal;
  uint32 nCurPerfLevel = pDFSInfo->nCurPerfLevel;
  railway_corner eReqVRegLvl;

  /* Adjust the PerfLevel to supported MaxPerfLevel */
  if (nReqPerfLevel > pDFSInfo->nMaxPerfLevel) nReqPerfLevel = pDFSInfo->nMaxPerfLevel;

  /* 1. If requested PerfLevel is equivalent to Current PerfLevel return */
  if(nCurPerfLevel == nReqPerfLevel) return;

  eReqVRegLvl = (railway_corner)(pClkPlanTable[nReqPerfLevel].eVRegLevel);

  /* 2. Switch the Cx/Mx/EBI Rails if requested PerfLevel is Higher Corner */
  if(pClkPlanTable[nCurPerfLevel].eVRegLevel < pClkPlanTable[nReqPerfLevel].eVRegLevel)
  {
    if(!Clock_SwitchRail(CLOCK_RAIL_CX, eReqVRegLvl, CLOCK_RAIL_CLIENT_BOOT)) return;
  }

  if(nCurPerfLevel == 0)
  {
    /* Turn ON the Clocks by removing the disable signal */
    ISSUE_ENABLE_CLK_REQ(nDFSCtrlAddr);
    WAIT_TILL_CLEAR(nDFSCtrlAddr, DFS_CTRL_CLK_DISABLE_DONE_BMSK);

    /* Turn ON the GDSCRs associated with the VCD */
    ISSUE_DIASBLE_PC_REQ(nDFSCtrlAddr);
    WAIT_TILL_CLEAR(nDFSCtrlAddr, DFS_CTRL_PWR_COLLAPSE_DONE_BMSK);
    
    /* Below steps to executed before first change of PERF_STATE after power-on of GDSC */
    HWIO_OUTF(GCC_IPA_MISC, RESTORE_REQ, 1);
    while(HWIO_INF(GCC_IPA_MISC, RESTORE_ACK) == 0);
    HWIO_OUTF(GCC_IPA_MISC, RESTORE_REQ, 0);
  }

  /* 4. Drive the Perf state to the Requested level. */
  DRIVE_PERF_LEVEL(nDFSCtrlAddr, nReqPerfLevel);

  /* 5. Turn on the required PLLs */
  ISSUE_PRE_WORK_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PRE_WORK_DONE_BMSK);
  CLR_PRE_WORK_REQ(nDFSCtrlAddr);

  /* 6. Update the RCG Mux Config */
  ISSUE_PERF_CHANGE_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PERF_CHANGE_DONE_BMSK); /* Poll Till the PERF_CHANGE_DONE bit is set */
  CLR_PERF_CHANGE_REQ(nDFSCtrlAddr);

  /* 7. Remove the vote from the previous PLL */
  ISSUE_POST_WORK_REQ(nDFSCtrlAddr);
  WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_POST_WORK_DONE_BMSK);/* Poll Till the POST_WORK_DONE bit is set */
  CLR_POST_WORK_REQ(nDFSCtrlAddr);

  if(nReqPerfLevel == 0)
  {
    /* Below steps to executed before power-off sequence of GDSC */
    HWIO_OUTF(GCC_IPA_MISC, PC_REQ, 1);
    while(HWIO_INF(GCC_IPA_MISC, PC_ACK) == 0);
    HWIO_OUTF(GCC_IPA_MISC, PC_REQ, 0);

    /* Turn OFF the GDSCRs associated with the VCD */
    ISSUE_ENABLE_PC_REQ(nDFSCtrlAddr);
    WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_PWR_COLLAPSE_DONE_BMSK); /* Poll Till the PWR_COLLAPSE_DONE bit is set */

    /* Turn OFF the Clocks by asserting the disable signal */
    ISSUE_DISABLE_CLK_REQ(nDFSCtrlAddr);
    WAIT_TILL_SET(nDFSCtrlAddr, DFS_CTRL_CLK_DISABLE_DONE_BMSK);  /* Poll Till the CLK_DISABLE_DONE bit is set */
  }

  /* 8. Switch the Cx/Mx/EBI Rails if requested PerfLevel is Lower Corner */
  if(pClkPlanTable[nCurPerfLevel].eVRegLevel > pClkPlanTable[nReqPerfLevel].eVRegLevel)
  {
    if(!Clock_SwitchRail(CLOCK_RAIL_CX, eReqVRegLvl, CLOCK_RAIL_CLIENT_BOOT)) return;
  }

  pDFSInfo->nCurPerfLevel = nReqPerfLevel;

  return;
}
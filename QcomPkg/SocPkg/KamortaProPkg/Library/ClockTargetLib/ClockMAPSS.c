/**
==============================================================================
  @file ClockMAPSS.c

  Clock functions for enable and share data to MAPSS.

  Copyright (c) 2018 QUALCOMM Technologies, Inc.  All Rights Reserved.  
  QUALCOMM Proprietary and Confidential.

==============================================================================


==============================================================================

                            EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.

  $Header: //components/dev/boot.xf/4.1/apyata.boot.xf.4.1.kmf/QcomPkg/SocPkg/KamortaPkg/Library/ClockTargetLib/ClockMAPSS.c#1 $

  when      who     what, where, why
  --------  ------  ------------------------------------------------------
  12/18/18  avk   Initial Kamorta revision.

==============================================================================
*/


/*==========================================================================

                               INCLUDE FILES

===========================================================================*/
#include "HALclkHWIO.h"
#include "ClockBSP.h"
#include "ClockBSPExtern.h"
#include "ClockDriver.h"
#include "boot_util.h"
#include "smem.h"
#include "ddr_drivers.h"
#include "busywait.h"
#include "CoreMsgRam.h"
#include "HALclkPLLSettings.h"
#include "ClockDFS.h"

/*=========================================================================
                       MACRO DEFINITIONS
==========================================================================*/
#define CLOCK_SMEM_VERSION 1

#define PIKA_CONFIG_CTL_VAL 0x400730001CE3D586ULL
#define PIKA_TEST_CTL_VAL   0x001E000000400000ULL
#define PIKA_USER_CTL_U_VAL 0x00250022

/*
 * Max Pika lock time. Max lock time with calibration is expected to be 275us.
 */
#define PIKA_PLL_LOCK_TIMEOUT_US 600

/*=========================================================================
      Data
==========================================================================*/
typedef struct
{
  uint16  nVersion;         /* A version number to verify matching XBL and RPM data structures */
  uint16  nNumVCDs;         /* Number of VCDs */
  uint16  nDFSInfoOffset;   /* Offset to DFSInfo start address */
  uint16  nClkPlanOffset;   /* Offset to VCDs Clockplans start address */
  uint32  nReserved;        /* Reserved */
} Clock_SMEMInfoType;

/*=========================================================================
      Function Prototypes
==========================================================================*/
boolean Clock_ShareDataToRPM( void );
/*===========================================================================
                      FUNCTION DECLARATIONS
===========================================================================*/

/* =========================================================================
**  Function : Clock_EnableMAPSSPPLL
** =========================================================================*/
/**
  Enable AOP_PLL1.
*/

static boolean Clock_EnableMAPSSPPLL
(
  void
)
{
  ClockSourceNodeType *pSource = &ClockSource_MAPSSCC_MAPSSCCPLL;
  const HAL_clk_SourceRegSettingsType *pRegSettings;
  uint32 nTimeout = 0;

  pRegSettings = Clock_GetSourceRegSettings(pSource);
  if (pRegSettings)
  {
    HWIO_OUT(MAPSS_CC_PLL_USER_CTL,      pRegSettings->nUserCtl);
    HWIO_OUT(MAPSS_CC_PLL_USER_CTL_U,    pRegSettings->nUserCtl1);
    HWIO_OUT(MAPSS_CC_PLL_CONFIG_CTL,    pRegSettings->nConfigCtl);
    HWIO_OUT(MAPSS_CC_PLL_CONFIG_CTL_U,  pRegSettings->nConfigCtl1);
    HWIO_OUT(MAPSS_CC_PLL_TEST_CTL,      pRegSettings->nTestCtl);
    HWIO_OUT(MAPSS_CC_PLL_TEST_CTL_U,    pRegSettings->nTestCtl1);
  }

  HWIO_OUT(MAPSS_CC_PLL_L_VAL, 0xA );

  /* Select internal DCO (internally generated 38.4MHz) for output. */
  HWIO_OUTF(MAPSS_CC_PLL_USER_CTL_U, INTERNAL_CLOCK_SELECTION, 2);
  /*
   * 2^CAL_SCALING * F_xo = F_dco. In this case, F_xo is 19.2MHz and F_dco
   * is 38.4MHz, so set CAL_SCALING to 1.
   */
  HWIO_OUTF(MAPSS_CC_PLL_USER_CTL_U, CAL_SCALING, 1);

#if 0
  uint32 nVal;
  nVal = pRegSettings->nUserCtl1;
  /* Select startup oscillator for input. */
  nVal |= HWIO_FVAL(PLL_USER_CTL_U , INITIAL_INPUT_CLOCK_MUX, 2);

  /* Select internal DCO (internally generated 38.4MHz) for output. */
  nVal |= HWIO_FVAL(PLL_USER_CTL_U , INTERNAL_CLOCK_SELECTION, 2);
  /*
   * Select XO initially by default and allow pll_clock_select to toggle
   * between XO and the internal clock. These values are important for
   * power collapse to work properly. After power collapse the PLL will
   * be in bypass, so it needs to default to XO otherwise everything
   * downstream will be unclocked. The RSC can't control these bits,
   * so they must be set once and never changed.
   */
  nVal |= HWIO_FVAL(PLL_USER_CTL_U, INITIAL_OUTPUT_CLOCK_MUX, 1); /*HSR saying 0x2 but talos using 0x1 check this */
  nVal |= HWIO_FVAL(PLL_USER_CTL_U, REF_CLK_AT_OUT, 0);
  /*
   * 2^CAL_SCALING * F_xo = F_dco. In this case, F_xo is 19.2MHz and F_dco
   * is 38.4MHz, so set CAL_SCALING to 1.
   */
  nVal |= HWIO_FVAL(PLL_USER_CTL_U, CAL_SCALING, 1);
  HWIO_OUT(PLL_USER_CTL_U, nVal);
#endif

  /* Enable the PLL. */

  /* below register writes for controlling the PLL opmode in sw */
  HWIO_OUTF(MAPSS_CC_PLL_OUTCTRL,SEL_OPMODE,1);

  HWIO_OUTF(MAPSS_CC_PLL_OPMODE, PLL_OPMODE, 1);
  HWIO_OUTF(MAPSS_CC_PLL_MODE,   PLL_RESET_N, 1);
  HWIO_OUTF(MAPSS_CC_PLL_MODE,   PLL_CLK_XO_PRESENT, 1);

  /* Wait for lock, after which the PLL will be calibrated. */
  while (HWIO_INF(MAPSS_CC_PLL_MODE , PLL_LOCK_DET) == 0)
  {
    if (nTimeout++ >= PIKA_PLL_LOCK_TIMEOUT_US)
    {
      return FALSE;
    }

    busywait(1);
  }

  /* Switch to the internally generated clock and enable the outputs. */
  HWIO_OUTF(MAPSS_CC_PLL_MODE , PLL_CLOCK_SELECT, 1);
  HWIO_OUTF(MAPSS_CC_PLL_MODE , PLL_OUTCTRL, 1);

  /* below register to control operational mode in hw */
  HWIO_OUTF(MAPSS_CC_PLL_OUTCTRL,SEL_OPMODE,0);

  pSource->nReferenceCount += 1;
  pSource->nFlags |= CLOCK_FLAG_INITIALIZED;
  return TRUE;

} /* END Clock_EnableMAPSSPPLL */

/* ============================================================================
**  Function : Clock_ConfigAOP
** ============================================================================
*/
/*!
    This function is used for config all necessary clocks, PLLs and saving 
  clock performance settings and DDR info into shared memory (SMEM) for sharing 
  with AOP.
  
  @param
    None
    
  @return
    None
   
  @dependencies
    None.

*/
boolean Clock_ConfigMAPSS( void )
{

  /* Enable MAPSS PLL */
  if ( Clock_EnableMAPSSPPLL() == FALSE ) return FALSE;


  /* Switch all AOP XO source clocks to AOP PLL1 */ 
  Clock_SetDomainBootFMax(&ClockDomain_MAPSSCC_MAPSSCCAODBG);
  Clock_SetDomainBootFMax(&ClockDomain_MAPSSCC_MAPSSCCSPMIAODSER);

  /* Enable the SPMI and other POR OFF MAPSS clocks here */
  HWIO_OUTF(MAPSS_CC_SPMI_CFG_AHB_CBCR, CLK_ENABLE, 1);
  HWIO_OUTF(MAPSS_CC_SPMI_SER_CBCR, CLK_ENABLE, 1);
  HWIO_OUTF(MAPSS_CC_SPMI_AOD_SER_CBCR, CLK_ENABLE, 1);
  HWIO_OUTF(MAPSS_CC_SPMI_AHB_BRIDGE_CBCR, CLK_ENABLE, 1);
  HWIO_OUTF(MAPSS_CC_DAPBUS_CBCR, CLK_ENABLE, 1);
  HWIO_OUTF(MAPSS_CC_APB_CBCR, CLK_ENABLE, 1);
  HWIO_OUTF(MAPSS_CC_AT_CBCR, CLK_ENABLE, 1);

  /* Store DFS related config data to SMEM for sharing with RPM */
  return Clock_ShareDataToRPM();
}
/* ============================================================================
**  Function : Clock_ShareDataToRPM
** ============================================================================
*/
/*!
  This function is used for saving dfs clock configurations levels into SMEM
  for sharing with RPM.  RPM needs to know for its clock driver operations
  
  @param
    None
    
  @return
    None
   
  @dependencies
    None.

*/
boolean Clock_ShareDataToRPM( void )
{
  extern ClockDFSType *pDFSDataTables[];
  Clock_SMEMInfoType* pSMEMInfo;
  uint32 nTip, nSize;
  uint32 smem_size;
  uint32 i;

  smem_size = sizeof(Clock_SMEMInfoType) + sizeof(ClockDFSType) * CLOCK_DFS_MAX_VCD_IDX;
  smem_size += pDFSDataTables[0]->nNumOfPerfLvls * pDFSDataTables[0]->nNumOfRCGs * sizeof(ClockDFSBIMCMuxConfigType);
  i=1;
  while(pDFSDataTables[i]) 
  {
    smem_size += pDFSDataTables[i]->nNumOfPerfLvls * pDFSDataTables[i]->nNumOfRCGs * sizeof(ClockDFSMuxConfigType);
    i++;
  }

  char *pSMEM = smem_alloc(SMEM_CLOCK_INFO, smem_size);

  if(pSMEM == NULL) return FALSE;

  /* Store SMEMInfo */
  pSMEMInfo = (Clock_SMEMInfoType*) pSMEM;
  pSMEMInfo->nVersion = CLOCK_SMEM_VERSION;
  pSMEMInfo->nNumVCDs = CLOCK_DFS_MAX_VCD_IDX;
  pSMEMInfo->nDFSInfoOffset = sizeof(Clock_SMEMInfoType);
  pSMEMInfo->nClkPlanOffset = pSMEMInfo->nDFSInfoOffset + sizeof(ClockDFSType) * CLOCK_DFS_MAX_VCD_IDX;

  /* Store DFSInfo data */
  nTip = sizeof(Clock_SMEMInfoType);
  nSize = sizeof(ClockDFSType);
  i=0;
  while(pDFSDataTables[i])
  {
    qmemscpy( (pSMEM+nTip), (smem_size - nTip), pDFSDataTables[i], nSize);
    nTip += nSize;
    i++;
  }

  /* Store BIMC Clock Plan Data */
  nSize = pDFSDataTables[0]->nNumOfPerfLvls * pDFSDataTables[0]->nNumOfRCGs * sizeof(ClockDFSBIMCMuxConfigType);
  qmemscpy( (pSMEM+nTip), (smem_size - nTip), (void*)pDFSDataTables[0]->pBSPTable, nSize);
  nTip += nSize;

  /* Store rest of the VCDs Clock Plan Data */
  i=1;
  while(pDFSDataTables[i])
  {
    nSize = pDFSDataTables[i]->nNumOfPerfLvls * pDFSDataTables[i]->nNumOfRCGs * sizeof(ClockDFSMuxConfigType);
    qmemscpy( (pSMEM+nTip), (smem_size - nTip), (void*)pDFSDataTables[i]->pBSPTable, nSize);
    nTip += nSize;
    i++;
  }

  if ( nTip == smem_size )
    return TRUE;
  else
    return FALSE;
}

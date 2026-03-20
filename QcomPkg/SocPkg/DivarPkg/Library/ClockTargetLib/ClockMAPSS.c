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

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/ClockTargetLib/ClockMAPSS.c#3 $

  when      who     what, where, why
  --------  ------  ------------------------------------------------------
  12/18/18  avk   Initial Divar revision.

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
/*
 * Max Pika lock time. Max lock time with calibration is expected to be 275us.
 */
#define TWEETY_PLL_LOCK_TIMEOUT_US 600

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
  uint32 nK = 0;

  pRegSettings = Clock_GetSourceRegSettings(pSource);
  if (pRegSettings)
  {
    HWIO_OUT(MAPSS_CC_PLL_USER_CTL,      pRegSettings->nUserCtl);
    HWIO_OUT(MAPSS_CC_PLL_USER_CTL_U,    pRegSettings->nUserCtl1);
    HWIO_OUT(MAPSS_CC_PLL_CONFIG_CTL,    pRegSettings->nConfigCtl);
    HWIO_OUT(MAPSS_CC_PLL_CONFIG_CTL_U,  pRegSettings->nConfigCtl1);
	HWIO_OUT(MAPSS_CC_PLL_CONFIG_CTL_U1, pRegSettings->nConfigCtl2);
	HWIO_OUT(MAPSS_CC_PLL_CONFIG_CTL_U2, pRegSettings->nConfigCtl3);
    HWIO_OUT(MAPSS_CC_PLL_TEST_CTL,      pRegSettings->nTestCtl);
    HWIO_OUT(MAPSS_CC_PLL_TEST_CTL_U,    pRegSettings->nTestCtl1);
	HWIO_OUT(MAPSS_CC_PLL_TEST_CTL_U1,   pRegSettings->nTestCtl2);
	HWIO_OUT(MAPSS_CC_PLL_TEST_CTL_U2,   pRegSettings->nTestCtl3);
  }

  /*
   * Apply 2 point calibration to the PLL
   */
  nK = HWIO_INF(QFPROM_CORR_CALIB_ROW19_LSB , MAPSS_K);
  if (nK)
  {
  HWIO_OUTF(MAPSS_CC_PLL_CONFIG_CTL_U2, TEMPCOMP_K_DEFAULT, nK);
  HWIO_OUTF(MAPSS_CC_PLL_TEST_CTL_U1,
            FORCE_DCO_PCAL_VALUE,
            HWIO_INF(QFPROM_CORR_QC_SPARE_REG18_LSB , MAPSS_DCOPCODE));
  HWIO_OUTF(MAPSS_CC_PLL_TEST_CTL_U1, DISABLE_DCO_PCAL, 1);
  HWIO_OUTF(MAPSS_CC_PLL_TEST_CTL_U1,
            FORCE_TDO_PCAL_VALUE,
            HWIO_INF(QFPROM_CORR_QC_SPARE_REG18_LSB, MAPSS_TDOPCODE));
  HWIO_OUTF(MAPSS_CC_PLL_TEST_CTL_U1, DISABLE_TDO_PCAL, 1);
  }
  
  HWIO_OUT(MAPSS_CC_PLL_L_VAL, 0xA);

  /* Select internal DCO (internally generated 38.4MHz) for output. */
  HWIO_OUTF(MAPSS_CC_PLL_USER_CTL_U, INTERNAL_CLOCK_SELECTION, 2);

  /* Enable the PLL. */
  /* below register writes for controlling the PLL opmode in sw */
  HWIO_OUTF(MAPSS_CC_PLL_OUTCTRL,SEL_OPMODE,1);

  HWIO_OUTF(MAPSS_CC_PLL_OPMODE, PLL_OPMODE, 1);
  HWIO_OUTF(MAPSS_CC_PLL_MODE,   PLL_RESET_N, 1);
  HWIO_OUTF(MAPSS_CC_PLL_MODE,   PLL_CLK_XO_PRESENT, 1);

  /* Wait for lock, after which the PLL will be calibrated. */
  while (HWIO_INF(MAPSS_CC_PLL_MODE, PLL_LOCK_DET) == 0)
  {
    if (nTimeout++ >= TWEETY_PLL_LOCK_TIMEOUT_US)
    {
      return FALSE;
    }

    busywait(1);
  }

  /* Enable outputs. */
	//HWIO_OUTF(MAPSS_CC_PLL_USER_CTL, POST_DIV_RATIO_EVEN, 1); /* div-2 */
	//HWIO_OUTF(MAPSS_CC_PLL_USER_CTL, PLLOUT_EVEN, 1);
	HWIO_OUTF(MAPSS_CC_PLL_USER_CTL, PLLOUT_MAIN, 1);


  /* Switch to the internally generated clock and enable the outputs. */
	HWIO_OUTF(MAPSS_CC_PLL_MODE, PLL_OUTCTRL, 1);
	HWIO_OUTF(MAPSS_CC_PLL_MODE, PLL_CLOCK_SELECT, 1);

  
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

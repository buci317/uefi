/**
==============================================================================
  @file ClockAppsBSP.c

  BSP data for SM7150

  Copyright (c) 2018 QUALCOMM Technologies, Inc.  All Rights Reserved.  
  QUALCOMM Proprietary and Confidential.

==============================================================================


==============================================================================

                            EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/ClockLib/ClockAppsBSP.c#2 $
  $DateTime: 2021/06/02 05:02:07 $
  $Author: pwbldsvc $

==============================================================================
*/


/*=========================================================================
      Include Files
==========================================================================*/

#include "ClockAppsBSP.h"
#include "ClockApps.h"
#include "HALhwio.h"
#include "../HALclkLib/HALclkHWIO.h"

#include "CoreVerify.h"

/*=========================================================================
      Externals
==========================================================================*/
extern uint32 Clock_CpuStub;


/*=========================================================================
      Data
==========================================================================*/

/*
 * Performance level configuration data for the Silver Cluster clock.
 * This table is a placeholder and is updated at runtime.
 */
static ClockAppsBSPCPUConfigType ClockAppsBSPConfigSilverCluster;
  /*
 * Performance level configuration data for the Gold Cluster clock.
 * This table is a placeholder and is updated at runtime.
   */
static ClockAppsBSPCPUConfigType ClockAppsBSPConfigGoldCluster;

/*
 * Apps BSP data.
 */
static ClockAppsBSPType ClockAppsBSPConfig =
{
  /* .aCPUConfig = */
  {
    {
       .szName                 =  "apcs_gold_sysleaf_clk",
       .pConfig                =  &ClockAppsBSPConfigSilverCluster,
    },
    {
       .szName                 =  "apcs_silver_sysleaf_clk",
       .pConfig                =  &ClockAppsBSPConfigGoldCluster,
    },
  },
   .aClockOSMLut               =  {},
};

/*=========================================================================
     Functions
==========================================================================*/

/* =========================================================================
**  Function : Clock_ReadOSMLutData
** =========================================================================*/
/*
  Reads the OSM LUT from the OSM hardware.
*/

static DALResult Clock_ReadOSMLutData
(
  ClockDrvCtxt     *pDrvCtxt,
  ClockAppsCPUType  eCPU
)
{
  uint32  nRowNumber;

  for (nRowNumber = 0; nRowNumber < CLOCK_OSM_LUT_MAX_ROWS; nRowNumber++)
  {
    if (!HAL_clk_OSM_LUT_READ_FREQUENCY(
          (HAL_clk_APCSCPUType)eCPU,
          nRowNumber,
		  &ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].nClockSource,
		  &ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].lval))
    {
      return DAL_ERROR;
    }

    if (!HAL_clk_OSM_LUT_READ_VOLTAGE(
          (HAL_clk_APCSCPUType)eCPU,
          nRowNumber,
		  &ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].nOpenLoopVoltage))
    {
      return DAL_ERROR;
    }
  }

  return DAL_SUCCESS;

} /* END Clock_ReadOSMLutData */


/* =========================================================================
**  Function : Clock_SaveOSMLutData
** =========================================================================*/
/*
  Saves the OSM LUT data from the hardware and parces it into the frequency
  and voltage tables.
*/

static DALResult Clock_SaveOSMLutData
(
  ClockDrvCtxt     *pDrvCtxt,
  ClockAppsCPUType  eCPU
)
{
	uint32                nRowNumber = 0,nMaxPublishedPerfLevel = 0;
  ClockAppsClusterType  eCluster;
	uint32                nPrevLval = 0, nPrevVoltage = 0;

  switch (eCPU)
  {
    case CLOCK_APPS_CPU_C0:
		eCluster = CLOCK_APPS_CPU_CLUSTER_C0;
		break;

    case CLOCK_APPS_CPU_C1:
		eCluster = CLOCK_APPS_CPU_CLUSTER_C1;
		break;

    default:
      ULOG_RT_PRINTF_0 (pDrvCtxt->hClockLog,
			"DALSYS_LOGEVENT_FATAL_ERROR: Invalid clock domain detected by Clock_SaveOSMLutData.");
		ERR_FATAL("Clock_SaveOSMLutData", 0, 0, 0);
      return DAL_ERROR_INTERNAL;
  }

  /* Count the number of valid performance levels programmed into the OSM LUT. */
  for (nRowNumber = 0; nRowNumber < CLOCK_OSM_LUT_MAX_ROWS; nRowNumber++)
  {
    /* Identify duplicate rows -- frequency and voltage pairs identical to the previous. */
		if ((ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].lval == nPrevLval &&
			ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].nOpenLoopVoltage == nPrevVoltage) ||
			(ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].lval == 0 &&
			ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].nOpenLoopVoltage == 0))
    {
      break;
    }
		nPrevLval = ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].lval;
		nPrevVoltage = ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].nOpenLoopVoltage;
      nMaxPublishedPerfLevel++;
		if (ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].nClockSource == 0)
    {
			ClockAppsBSPConfig.aCPUConfig[eCluster].pConfig->aPerfConfig[nRowNumber].nFreqHz = 300000000;
      }
      else
      {
			ClockAppsBSPConfig.aCPUConfig[eCluster].pConfig->aPerfConfig[nRowNumber].nFreqHz =
				ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].lval * 19200000;
    }
		ClockAppsBSPConfig.aCPUConfig[eCluster].pConfig->aPerfConfig[nRowNumber].nVoltageUV =
			ClockAppsBSPConfig.aClockOSMLut[eCPU][nRowNumber].nOpenLoopVoltage * 1000;		
  }
  if (nMaxPublishedPerfLevel > 0)
  {
    nMaxPublishedPerfLevel--;
  }
  ClockAppsBSPConfig.aCPUConfig[eCluster].pConfig->nMaxPerfLevel = nMaxPublishedPerfLevel;

  return DAL_SUCCESS;

} /* END Clock_SaveOSMLutData */


/* =========================================================================
**  Function : Clock_InitAppsBSP
** =========================================================================*/
/*
  See ClockAppsBSP.h
*/

DALResult Clock_InitAppsBSP
(
  ClockDrvCtxt *pDrvCtxt
)
{
  ClockAppsCPUType   eCPU;

  if (Clock_CpuStub)
  {
    return CLOCK_SUCCESS;
  }
  
  /*-----------------------------------------------------------------------*/
  /* Read data programmed into the Operation State Manager (OSM) by Trust  */
  /* Zone clock driver and recreate the corresponding frequency and        */
  /* voltage plan tables.                                                  */
  /*-----------------------------------------------------------------------*/

  /* Read the OSM hardware to get the values from the OSM LUT. */
  for (eCPU = CLOCK_APPS_CPU_C0; eCPU < CLOCK_APPS_CPU_TOTAL; eCPU++)
  {
    if (Clock_ReadOSMLutData(pDrvCtxt, eCPU) != DAL_SUCCESS)
    {
      return DAL_ERROR;
    }
    if (Clock_SaveOSMLutData(pDrvCtxt, eCPU) != DAL_SUCCESS)
    {
      return DAL_ERROR;
    }
  }

  return DAL_SUCCESS;

} /* END Clock_InitAppsBSP */


/* =========================================================================
**  Function : Clock_GetAppsBSP
** =========================================================================*/
/*
  See ClockAppsBSP.h
*/

ClockAppsBSPType *Clock_GetAppsBSP
(
  void
)
{
  return &ClockAppsBSPConfig;

} /* END Clock_GetAppsBSP */

/* =========================================================================
**  Function : Clock_MapPerfLevelToFrequency
** =========================================================================*/
/**
  See ClockApps.h
*/

uint32 Clock_MapPerfLevelToFrequency
(
  ClockDrvCtxt     *pDrvCtxt,
  ClockAppsCPUType  eCPU,
  uint32            nPerfLevel
)
{
  ClockAppsCtxtType         *pAppsCtxt = (ClockAppsCtxtType *)pDrvCtxt->pImageCtxt;

  /*-----------------------------------------------------------------------*/
  /* Get the frequency associated with the perf level                                             */
  /*-----------------------------------------------------------------------*/
  if(pAppsCtxt)
  {
	  return pAppsCtxt->aCPU[eCPU].pBSPConfig->pConfig->aPerfConfig[nPerfLevel].nFreqHz;
  }
  return 0;

} /* END Clock_MapPerfLevelToFrequency */


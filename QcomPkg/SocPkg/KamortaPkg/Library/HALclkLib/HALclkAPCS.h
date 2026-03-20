#ifndef __HALCLKAPCS_H__
#define __HALCLKAPCS_H__

/**
==============================================================================
  @file HALclkAPCS.h

  Header APCS specific for HAL functions

  Copyright (c) 2018 QUALCOMM Technologies, Inc.  All Rights Reserved.  
  QUALCOMM Proprietary and Confidential.

==============================================================================


==============================================================================

                            EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Library/HALclkLib/HALclkAPCS.h#3 $

  when      who     what, where, why
  --------  ------  ------------------------------------------------------
  05/22/18  avk   Initial SM7150 revision.

==============================================================================
*/

/* ============================================================================
**    Include files
** ==========================================================================*/

#include "HALclkInternal.h"


/* ============================================================================
**    Definitions
** ==========================================================================*/

/*
 * OSM definitions
 */
#define OSM_LUT_MAX_ROWS  40


/* ============================================================================
**    Typedefs
** ==========================================================================*/

/**
 * Enumeration of CPU/Clusters.
 */
typedef enum
{
  HAL_CLK_APCS_CPU_CLUSTER0,
  HAL_CLK_APCS_CPU_CLUSTER1,
  HAL_CLK_APCS_CPU_TOTAL,

  HAL_ENUM_32BITS(CLK_APCS_CPU)
} HAL_clk_APCSCPUType;

/**
  * CLOCK Defect parts which are required in HAL clock Init
 */
typedef struct
{
  uint32 nGPUDefective;
  uint32 nNPUDefective;
}HAL_clk_DefectiveType;

/* ============================================================================
**    Functions
** ==========================================================================*/

/* ===========================================================================
**  Function : HAL_clk_OSM_LUT_READ_VCINDEX
**
** ======================================================================== */
/**
  Read the Active Perf Level index in LUT for particular CPU Cluster.

  @param eCore      [in]  -- CPU cluster to read.
  @param nIndex     [out] --  Active Perf Level index in LUT (of the CPU cluster).

  @return
  TRUE  -- Frequency read successfully.
  FALSE -- Failed to read LUT Index for any reason.

  @dependencies
  None.
*/
boolean HAL_clk_OSM_LUT_READ_VCINDEX
(
  HAL_clk_APCSCPUType  eCore,
  uint32               *nIndex
);

/* ===========================================================================
**  Function : HAL_clk_OSM_LUT_READ_FREQUENCY
**
** ======================================================================== */
/**
  Read the programmed data of the specified row of the OSM Look-Up-Table
  Frequency values.

  @param eCore              [in]  -- CPU cluster to read.
  @param nRow               [in]  -- Row of the OSM Look-Up-Table to read.
  @param nPllSource [out] -- Clock Source value read.
  @param nLVal      [out] -- PLL L-Value value read.

  @return
  TRUE  -- Configuration read successfully.
  FALSE -- Failed to read configuration for any reason.

  @dependencies
  None.
*/

boolean HAL_clk_OSM_LUT_READ_FREQUENCY
(
  HAL_clk_APCSCPUType  eCore,
  uint32               nRow,
  uint32              *nClkSource,
  uint32              *nLVal
);

/* ===========================================================================
**  Function : HAL_clk_OSM_LUT_READ_VOLTAGE
**
** ======================================================================== */
/**
Read the programed data of the specified row of the OSM Look-Up-Table
Voltage values.

  @param eCore  [in]  -- CPU cluster to read.
  @param nRow   [in]  -- Row of the OSM Look-Up-Table to read.
@param nOpenLoopVoltage [out] -- Open Loop Voltage value read.

  @return
  TRUE  -- Configuration read successfully.
  FALSE -- Failed to read configuration for any reason.

  @dependencies
  None.
*/

boolean HAL_clk_OSM_LUT_READ_VOLTAGE
(
  HAL_clk_APCSCPUType eCore,
  uint32              nRow,
uint32              *nOpenLoopVoltage
);

/* ===========================================================================
**  Function : HAL_clk_OSM_SET_DESIRED_PERF_LEVEL
**
** ======================================================================== */
/**
  Governor's request for a specific performance state.

  @param eCore  [in] -- CPU cluster to affect.
  @param nIndex [in] -- Index into the OSM LUT.

  @return
  TRUE  -- Operation succeeded.
  FALSE -- Operation failed for any reason.

  @dependencies
  OSM must be programmed and enabled prior to this call.
*/

boolean HAL_clk_OSM_SET_DESIRED_PERF_LEVEL
(
  HAL_clk_APCSCPUType eCore,
  uint32              nIndex
);


/* ===========================================================================
**  HAL_clk_InitMiscGfxRegisters
**
** ======================================================================== */

void HAL_clk_InitMiscRegisters
(
  void
);


#endif


/**
==============================================================================
  @file HALclkAPCS.c

  This file contains the clock HAL code to control the APCS clocks.

  Copyright (c) 2018 QUALCOMM Technologies, Inc.  All Rights Reserved.  
  QUALCOMM Proprietary and Confidential.

==============================================================================


==============================================================================

                            EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Library/HALclkLib/HALclkAPCS.c#3 $

  when      who     what, where, why
  --------  ------  ------------------------------------------------------
  05/22/18  avk   Initial SM7150 revision.

==============================================================================
*/

/*============================================================================

                     INCLUDE FILES FOR MODULE

============================================================================*/


#include <HALhwio.h>

#include "HALclkInternal.h"
#include "HALclkGeneric.h"
#include "HALclkHWIO.h"
#include "HALclkAPCS.h"


/*============================================================================

             DEFINITIONS AND DECLARATIONS FOR MODULE

=============================================================================*/
#define HAL_CLK_OSM_READ_PERF_LEVEL_COUNTER  200

/*============================================================================

               FUNCTION DEFINITIONS FOR MODULE

============================================================================*/


/* ===========================================================================
**  Function : HAL_clk_OSM_LUT_READ_VCINDEX
**
** ======================================================================== */
boolean HAL_clk_OSM_LUT_READ_VCINDEX
(
  HAL_clk_APCSCPUType   eCore,
  uint32               *nIndex
)
{
  volatile boolean    bValid;
  uint32              nCount = HAL_CLK_OSM_READ_PERF_LEVEL_COUNTER;

  do
  {
    switch(eCore)
    {
      case HAL_CLK_APCS_CPU_CLUSTER0:
        bValid = HWIO_INF(OSM_RAIL0_CLKDOM0_PSTATE_STATUS, VALID);
        break;

      case HAL_CLK_APCS_CPU_CLUSTER1:
        bValid = HWIO_INF(OSM_RAIL0_CLKDOM1_PSTATE_STATUS, VALID);
        break;

      default:
        return FALSE;
    }
  } while ((--nCount) && bValid);

  if (FALSE == bValid)
  {
    *nIndex = 0;
    return FALSE;
  }

  switch(eCore)
  {
    case HAL_CLK_APCS_CPU_CLUSTER0:
      *nIndex = HWIO_INF(OSM_RAIL0_CLKDOM0_REQ_GEN_OUTPUT_STATUS1, REMAP_LUT_INDEX);
      break;

    case HAL_CLK_APCS_CPU_CLUSTER1:
      *nIndex = HWIO_INF(OSM_RAIL0_CLKDOM1_REQ_GEN_OUTPUT_STATUS1, REMAP_LUT_INDEX);
      break;

    default:
      return FALSE;
  }
  return TRUE;

} /* END HAL_clk_OSM_LUT_READ_VCINDEX */


/* ===========================================================================
**  Function : HAL_clk_OSM_LUT_READ_FREQUENCY
**
** ======================================================================== */

boolean HAL_clk_OSM_LUT_READ_FREQUENCY
(
  HAL_clk_APCSCPUType eCore,
  uint32              nRow,
  uint32              *nClkSource,
  uint32              *nLVal
)
{
  /* Sanity check */
  if (eCore      >= HAL_CLK_APCS_CPU_TOTAL ||
      nRow       >= OSM_LUT_MAX_ROWS       ||
      nClkSource == NULL                   ||
      nLVal      == NULL                   )
  {
    return FALSE;
  }

  /* Read program from the hardware. */
  switch(eCore)
  {
    case HAL_CLK_APCS_CPU_CLUSTER0:
      *nClkSource = HWIO_INFI(OSM_RAIL0_CLKDOM0_DCVS_LUT_ENTRYr_FREQUENCY, nRow, PLL_SRC);
      *nLVal      = HWIO_INFI(OSM_RAIL0_CLKDOM0_DCVS_LUT_ENTRYr_FREQUENCY, nRow, LVAL);
      break;

    case HAL_CLK_APCS_CPU_CLUSTER1:
      *nClkSource = HWIO_INFI(OSM_RAIL0_CLKDOM1_DCVS_LUT_ENTRYr_FREQUENCY, nRow, PLL_SRC);
      *nLVal      = HWIO_INFI(OSM_RAIL0_CLKDOM1_DCVS_LUT_ENTRYr_FREQUENCY, nRow, LVAL);
      break;

    default:
      return FALSE;
  }

  return TRUE;

} /* END HAL_clk_OSM_LUT_READ_FREQUENCY */

/* ===========================================================================
**  Function : HAL_clk_OSM_LUT_READ_VOLTAGE
**
** ======================================================================== */

boolean HAL_clk_OSM_LUT_READ_VOLTAGE
(
HAL_clk_APCSCPUType eCore,
uint32              nRow,
uint32              *nOpenLoopVoltage
)
{
  /* Sanity check */
  if (eCore              >= HAL_CLK_APCS_CPU_TOTAL ||
      nRow               >= OSM_LUT_MAX_ROWS       ||
      nOpenLoopVoltage == NULL)
  {
    return FALSE;
  }

  /* Program the hardware. */
  switch(eCore)
  {
    case HAL_CLK_APCS_CPU_CLUSTER0:
      *nOpenLoopVoltage = HWIO_INFI(OSM_RAIL0_CLKDOM0_DCVS_LUT_ENTRYr_VOLTAGE, nRow, OPEN_LOOP_VOLTAGE);
      break;

    case HAL_CLK_APCS_CPU_CLUSTER1:
      *nOpenLoopVoltage = HWIO_INFI(OSM_RAIL0_CLKDOM1_DCVS_LUT_ENTRYr_VOLTAGE, nRow, OPEN_LOOP_VOLTAGE);
      break;

  default:
    return FALSE;
  }

  return TRUE;

} /* END HAL_clk_OSM_LUT_READ_VOLTAGE */


/* ===========================================================================
**  Function : HAL_clk_OSM_SET_DESIRED_PERF_LEVEL
**
** ======================================================================== */

boolean HAL_clk_OSM_SET_DESIRED_PERF_LEVEL
(
  HAL_clk_APCSCPUType eCore,
  uint32              nIndex
)
{
  uintnt  nOffset = 0; 
  uintnt  nAddress; 
  uint32  nValue;

  /* Sanity check */
  if (eCore  >= HAL_CLK_APCS_CPU_TOTAL ||
      nIndex >= OSM_LUT_MAX_ROWS       )
  {
    return FALSE;
  }

  switch(eCore)
  {
    case HAL_CLK_APCS_CPU_CLUSTER0:
      /* Prepare the address and the data. */
      nAddress = HWIO_ADDRI(OSM_RAIL0_CLKDOM0_COREd_PERF_STATE_DESIRED, 0) - nOffset;
      nValue   = HWIO_FVAL (OSM_RAIL0_CLKDOM0_COREd_PERF_STATE_DESIRED, OS_REQUEST, nIndex);
      /* Program the hardware. */
      outpdw(nAddress, nValue);
      break;

    case HAL_CLK_APCS_CPU_CLUSTER1:
      /* Prepare the address and the data. */
      nAddress = HWIO_ADDRI(OSM_RAIL0_CLKDOM1_COREd_PERF_STATE_DESIRED, 0) - nOffset;
      nValue   = HWIO_FVAL (OSM_RAIL0_CLKDOM1_COREd_PERF_STATE_DESIRED, OS_REQUEST, nIndex);
      /* Program the hardware. */
      outpdw(nAddress, nValue);
      break;

    default:
      return FALSE;
  }

  return TRUE;

} /* END HAL_clk_OSM_SET_DESIRED_PERF_LEVEL */


/* ===========================================================================
**  HAL_clk_InitMiscGfxRegisters
**
** ======================================================================== */

void HAL_clk_InitMiscRegisters
(
void
)
{

} /* HAL_clk_InitMiscGfxRegisters */


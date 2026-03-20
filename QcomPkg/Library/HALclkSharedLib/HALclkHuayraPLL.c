/*
==============================================================================

FILE:         HALclkHuayraPLL.c

DESCRIPTION:
  This file contains the clock HAL code for the Huayra PLL control.
  These PLLs are of the Huayra PLL variety.

==============================================================================

                             Edit History

$Header: //components/rel/boot.xf/4.1/QcomPkg/Library/HALclkSharedLib/HALclkHuayraPLL.c#3 $

when       who     what, where, why
--------   ---     -----------------------------------------------------------
06/07/14   sr      Created

==============================================================================
    Copyright (c) 2014-2015 QUALCOMM Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR
==============================================================================
*/

/*============================================================================

                     INCLUDE FILES FOR MODULE

============================================================================*/


#include "HALhwio.h"
#include "HALclkHuayraPLL.h"
#include "HALclkGenericPLL.h"


/*============================================================================

             DEFINITIONS AND DECLARATIONS FOR MODULE

=============================================================================*/

/*
 * Source control functions.  These can be used if some of the control
 * needs to be overridden by a specific PLL.
 */
static boolean HAL_clk_HuayraPLLEnable          ( HAL_clk_SourceDescType *pSource, HAL_clk_SourceDisableModeType eMode, void *pData );
static void    HAL_clk_HuayraPLLDisable         ( HAL_clk_SourceDescType *pSource, HAL_clk_SourceDisableModeType eMode, void *pData );
static boolean HAL_clk_HuayraPLLIsEnabled       ( HAL_clk_SourceDescType *pSource );
static void    HAL_clk_HuayraPLLConfig          ( HAL_clk_SourceDescType *pSource, HAL_clk_SourceConfigType eConfig );
static boolean HAL_clk_HuayraPLLConfigPLL       ( HAL_clk_SourceDescType *pSource, const HAL_clk_PLLConfigType *pmConfig, HAL_clk_SourceConfigMode eMode );
static void    HAL_clk_HuayraPLLDetectPLLConfig ( HAL_clk_SourceDescType *pSource, HAL_clk_PLLConfigType *pmConfig );
static boolean HAL_clk_HuayraPLLIsCalibrated    ( HAL_clk_SourceDescType *pSource );
static void    HAL_clk_HuayraPLLSetRegSettings  ( HAL_clk_SourceDescType *pSource,  const HAL_clk_SourceRegSettingsType *pmSettings);
static boolean HAL_clk_HuayraPLLIsPLLConfigEqual( const HAL_clk_PLLConfigType  *pConfigA, const HAL_clk_PLLConfigType  *pConfigB);
/* ============================================================================
**    Definitions
** ==========================================================================*/


/*
 * HAL_CLK_PLL_MODE_*
 *
 * Definitions for configuring the PLLn_MODE register.
 */
#define HAL_CLK_PLL_MODE_ACTIVE  \
  (HWIO_FMSK(PLL_MODE, PLL_OUTCTRL)  | \
   HWIO_FMSK(PLL_MODE, PLL_BYPASSNL) | \
   HWIO_FMSK(PLL_MODE, PLL_RESET_N))

/*
 * Definitions for configuring the PLL in FSM Mode
 */
#define HAL_CLK_PLL_BIAS_COUNT_VAL   (0x6 << HWIO_SHFT(PLL_MODE, PLL_BIAS_COUNT))
#define HAL_CLK_PLL_LOCK_COUNT_VAL   (0x0 << HWIO_SHFT(PLL_MODE, PLL_LOCK_COUNT))

/*
 * HAL_CLK_PLL_INIT_TIME_US
 *
 * Init time in microseconds after de-asserting PLL reset (normal mode).
 */
#define HAL_CLK_PLL_INIT_TIME_US 5

/*
 * HAL_CLK_PLL_WARMUP_TIME_US
 *
 * Warm-up time in microseconds after turning on the PLL.
 */
#define HAL_CLK_PLL_WARMUP_TIME_US 50

/*
 * HAL_CLK_LOCK_TIMEOUT_US
 *
 * Timeout in usec for PLL_LOCK_DET to get set.
 */
#define HAL_CLK_LOCK_TIMEOUT_US 200

/*
 * Chip family IDs.
 */
#define HAL_CLK_CHIP_FAMILY_ISTARI 56
#define HAL_CLK_CHIP_FAMILY_HAWKER 61

/*
 * Magic Number Definitions for configuring the PLL droop detecton feature
 */
#define MAGIC_NUMBER_MDD_USER_CTL       0x2b00c40a
#define MAGIC_NUMBER_MDD_USER_CTL_U     0x0801e72c
#define MAGIC_NUMBER_MDD_CONFIG_CTL     0x33c01036
#define MAGIC_NUMBER_MDD_TEST_CTL       0x00000088
#define MAGIC_NUMBER_PLL_CONFIG_CTL     0x0000e000
#define MAGIC_NUMBER_PLL_CONFIG_CTL_U   0x00004000


/* ============================================================================
**    Data Declarations
** ==========================================================================*/

/*
 * HAL_clk_HuayraPLLControl
 *
 * Control function array for the Huayra PLLs.
 */
HAL_clk_SourceControlType HAL_clk_HuayraPLLControl =
{
  .Enable           = HAL_clk_HuayraPLLEnable,
  .Disable          = HAL_clk_HuayraPLLDisable,
  .IsEnabled        = HAL_clk_HuayraPLLIsEnabled,
  .Config           = HAL_clk_HuayraPLLConfig,
  .ConfigPLL        = HAL_clk_HuayraPLLConfigPLL,
  .DetectPLLConfig  = HAL_clk_HuayraPLLDetectPLLConfig,
  .EnableVote       = NULL,
  .DisableVote      = NULL,
  .IsVoteEnabled    = NULL,
  .IsPLLConfigEqual = HAL_clk_HuayraPLLIsPLLConfigEqual,
  .IsCalibrated     = HAL_clk_HuayraPLLIsCalibrated,
  .SetCalConfig     = NULL,
  .SetRegSettings   = HAL_clk_HuayraPLLSetRegSettings,
};


/*============================================================================

               FUNCTION DEFINITIONS FOR MODULE

============================================================================*/

/* ===========================================================================
**  HAL_clk_NeedQCTDD02019439
**
**  Determine if QCTDD02019439 workaround is needed for this chip version.
**
** ======================================================================== */

static boolean HAL_clk_NeedQCTDD02019439 (void)
{
  return
    (HAL_clk_GetChipFamily() == HAL_CLK_CHIP_FAMILY_HAWKER) ||
    (HAL_clk_GetChipFamily() == HAL_CLK_CHIP_FAMILY_ISTARI &&
     HAL_clk_GetChipVersion() < HAL_CLK_CHIP_VERSION(3, 0));

} /* END HAL_clk_NeedQCTDD02019439 */


/* ===========================================================================
**  HAL_clk_HuayraPLLPostDivToHW
**
** ======================================================================== */

static uint32 HAL_clk_HuayraPLLPostDivToHW (uint32 nDivider)
{
  switch (nDivider)
  {
    case 0:
    case 1:   return 0;
    case 2:   return 1;
    case 4:   return 3;
    case 8:   return 2;
    default:
      return 2;
  }

} /* END HAL_clk_HuayraPLLPostDivToHW */


/* ===========================================================================
**  HAL_clk_HuayraPLLPostDivFromHW
**
** ======================================================================== */

static uint32 HAL_clk_HuayraPLLPostDivFromHW (uint32 nDivider)
{
  switch (nDivider)
  {
    case 0:   return 1;
    case 1:   return 2;
    case 2:   return 8;
    case 3:   return 4;
    default:
      return 1;
  }

} /* END HAL_clk_HuayraPLLPostDivFromHW */



/* ===========================================================================
**  HAL_clk_HuayraPLLEnable
**
** ======================================================================== */

static boolean HAL_clk_HuayraPLLEnable
(
  HAL_clk_SourceDescType        *pSource,
  HAL_clk_SourceDisableModeType  eMode,
  void                          *pData
)
{
  uint32                  nModeVal;
  boolean                 bResult;

  /*
   * Check if PLL is already enabled and return
   */
  if (HAL_clk_HuayraPLLIsEnabled(pSource))
  {
    return TRUE;
  }

  /*
   * Read current modevalue.
   */
  nModeVal  = HAL_CLK_PLL_HWIO_IN(PLL_MODE, pSource);

  /*
   * De-assert PLL bypass.
   * This latches L, Alpha, and AlphaU values.
   */
  nModeVal |= HWIO_FMSK(PLL_MODE, PLL_BYPASSNL);
  HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);

  /*
   * Wait for PLL init time
   */
  HAL_clk_BusyWait(HAL_CLK_PLL_INIT_TIME_US);

  /*
   * De-assert PLL reset.
   */
  nModeVal |= HWIO_FMSK(PLL_MODE, PLL_RESET_N);
  HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);

  /*
   * Wait for the PLL to lock within the timeout period.
   */
  bResult =
    HAL_clk_ValidateRegSetTimeout(
      HAL_CLK_PLL_HWIO_ADDR(PLL_MODE, pSource),
      HWIO_FMSK(PLL_MODE, PLL_LOCK_DET),
      HAL_CLK_LOCK_TIMEOUT_US);

  /*
   * Return immediately if the lock detect failed.
   */
  if (!bResult)
  {
    ERR_FATAL("HAL_clk_HuayraPLLEnable Lock Failure", 0, 0, 0);
    return FALSE;
  }

  /*
   * Put the PLL in active mode
   */
  nModeVal |= HWIO_FMSK(PLL_MODE, PLL_OUTCTRL);
  HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);

  return TRUE;

} /* END HAL_clk_HuayraPLLEnable */


/* ===========================================================================
**  HAL_clk_HuayraPLLDisable
**
** ======================================================================== */

static void HAL_clk_HuayraPLLDisable
(
  HAL_clk_SourceDescType        *pSource,
  HAL_clk_SourceDisableModeType  eMode,
  void                          *pData
)
{
  uint32                  nModeVal;

  /*
   * The Huayra PLL's only support full enable/disable mode.
   */
  if (eMode != HAL_CLK_SOURCE_DISABLE_MODE_NORMAL)
  {
    ERR_FATAL("HAL_clk_HuayraPLLDisable Invalid Parameter", 0, 0, 0);
    return;
  }

  /*
   * Read current mode value.
   */
  nModeVal = HAL_CLK_PLL_HWIO_IN(PLL_MODE, pSource);

  /*
   * De-assert the OUTCTL field.
   */
  nModeVal &= ~HWIO_FMSK(PLL_MODE, PLL_OUTCTRL);
  HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);

  /*
   * Wait 2 ticks of the output main clock.
   */
  HAL_clk_BusyWait(1);

  /*
   * Put the PLL in reset mode
   */
  nModeVal &= ~(HWIO_FMSK(PLL_MODE, PLL_RESET_N) |
                HWIO_FMSK(PLL_MODE, PLL_BYPASSNL));
  HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);

} /* END HAL_clk_HuayraPLLDisable */


/* ===========================================================================
**  HAL_clk_HuayraPLLIsEnabled
**
** ======================================================================== */

static boolean HAL_clk_HuayraPLLIsEnabled
(
  HAL_clk_SourceDescType *pSource
)
{
  uint32 nModeVal;

  /*
   * Read current mode value.
   */
  nModeVal = HAL_CLK_PLL_HWIO_IN(PLL_MODE, pSource);

  /*
   * Check whether the PLL is enabled.
   */
  return ((nModeVal & HAL_CLK_PLL_MODE_ACTIVE) == HAL_CLK_PLL_MODE_ACTIVE);

} /* END HAL_clk_HuayraPLLIsEnabled */


/* ===========================================================================
**  HAL_clk_HuayraPLLConfig
**
** ======================================================================== */

static void HAL_clk_HuayraPLLConfig
(
  HAL_clk_SourceDescType   *pSource,
  HAL_clk_SourceConfigType  eConfig
)
{
  /*
   * Take action.
   */
  switch (eConfig)
  {
    case HAL_CLK_CONFIG_PLL_FSM_MODE_ENABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_MODE, pSource, PLL_VOTE_FSM_ENA, 1);
      break;

    case HAL_CLK_CONFIG_PLL_FSM_MODE_DISABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_MODE, pSource, PLL_VOTE_FSM_ENA, 0);
      break;

    case HAL_CLK_CONFIG_PLL_AUX_OUTPUT_DISABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_USER_CTL, pSource, PLLOUT_LV_AUX_ENABLE, 0);
      break;

    case HAL_CLK_CONFIG_PLL_AUX_OUTPUT_ENABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_USER_CTL, pSource, PLLOUT_LV_AUX_ENABLE, 1);
      break;

    case HAL_CLK_CONFIG_PLL_AUX2_OUTPUT_DISABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_USER_CTL, pSource, PLLOUT_LV_AUX2_ENABLE, 0);
      break;

    case HAL_CLK_CONFIG_PLL_AUX2_OUTPUT_ENABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_USER_CTL, pSource, PLLOUT_LV_AUX2_ENABLE, 1);
      break;

    case HAL_CLK_CONFIG_PLL_EARLY_OUTPUT_ENABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_USER_CTL, pSource, PLLOUT_LV_EARLY_ENABLE, 1);
      break;

    case HAL_CLK_CONFIG_PLL_EARLY_OUTPUT_DISABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_USER_CTL, pSource, PLLOUT_LV_EARLY_ENABLE, 0);
      break;

    case HAL_CLK_CONFIG_PLL_MAIN_OUTPUT_ENABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_USER_CTL, pSource, PLLOUT_LV_MAIN_ENABLE, 1);
      break;

    case HAL_CLK_CONFIG_PLL_MAIN_OUTPUT_DISABLE:
      HAL_CLK_PLL_HWIO_OUTF(PLL_USER_CTL, pSource, PLLOUT_LV_MAIN_ENABLE, 0);
      break;
    default:
      ERR_FATAL("HAL_clk_HuayraPLLConfig Invalid Parameter", 0, 0, 0);
      break;
  }

} /* END HAL_clk_HuayraPLLConfig */


/* ===========================================================================
**  HAL_clk_HuayraPLLConfigPLLNormal
**
** ======================================================================== */

static boolean HAL_clk_HuayraPLLConfigPLLNormal
(
  HAL_clk_SourceDescType      *pSource,
  const HAL_clk_PLLConfigType *pConfig
)
{
  uint32  nModeVal, nUserVal;
  uint32  nPLLInFSMMode = 0;
  boolean bPLLEnabled = FALSE;

  /*
   * Check PLL mode.
   */
  nPLLInFSMMode = HAL_CLK_PLL_HWIO_IN(PLL_MODE, pSource) &
    HWIO_FMSK(PLL_MODE, PLL_VOTE_FSM_ENA);
  bPLLEnabled = HAL_clk_HuayraPLLIsEnabled(pSource);

  /*
   * Disable the PLL.
   */
  if (bPLLEnabled)
  {
    HAL_clk_HuayraPLLDisable(pSource, HAL_CLK_SOURCE_DISABLE_MODE_NORMAL, NULL);
  }

  /*
   * Read the PLLx_Mode value
   */
  nModeVal  = HAL_CLK_PLL_HWIO_IN(PLL_MODE, pSource);

  /*
   * Disable FSM Mode
   */
  if (nPLLInFSMMode != 0)
  {
    nModeVal &= ~HWIO_FMSK(PLL_MODE, PLL_VOTE_FSM_ENA);
    HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);
  }

  /*
   * Program L/Alpha/AlphaU values.
   */
  HAL_CLK_PLL_HWIO_OUT(PLL_L_VAL, pSource, pConfig->nL);
  HAL_CLK_PLL_HWIO_OUT(PLL_ALPHA_VAL, pSource, pConfig->nFracVal);

  /*
   * Get the CONFIG value and clear out fields we will configure.
   */
  nUserVal  =  HAL_CLK_PLL_HWIO_IN(PLL_USER_CTL, pSource);
  nUserVal &= ~(HWIO_FMSK(PLL_USER_CTL, PLL_FRAC_MODE_EN) |
                HWIO_FMSK(PLL_USER_CTL, PRE_DIV2_ENABLE) |
                HWIO_FMSK(PLL_USER_CTL, POST_DIV_CONTROL));

  /*
   * Program the inclk_sel value (div-1, div-2, mul-2 on rising edge, or mul-2 on falling edge).
   */
  if (pConfig->nPreDiv <= 4 && pConfig->nPreDiv > 0)
  {
    nUserVal |= HWIO_FVAL(PLL_USER_CTL, PRE_DIV2_ENABLE, (pConfig->nPreDiv - 1));
  }
  /*
   * Program the post-div value (div-1, 2, and 4 are supported)
   */
  if ((pConfig->PostDivs.Huayra.nMain == 1) || (pConfig->PostDivs.Huayra.nMain == 2) || (pConfig->PostDivs.Huayra.nMain == 4))
  {
    nUserVal |= HWIO_FVAL(PLL_USER_CTL, POST_DIV_CONTROL, 
	(pConfig->PostDivs.Huayra.nMain - 1));
  }

  /*
   *  Check fractional output or integer output.
   */
  if (pConfig->nFracVal != 0)
  {
    nUserVal |= HWIO_FMSK(PLL_USER_CTL, PLL_FRAC_MODE_EN);
  }

  /*
   * Finally program the USER_CTL register.
   */
  HAL_CLK_PLL_HWIO_OUT(PLL_USER_CTL, pSource, nUserVal);

  /*
   * If there is an address for a voting register, then the PLL is in
   * FSM voteable mode. In this case, the enable sequence is handled in
   * hardware, guided by the BIAS and LOCK counts.
   */
  if (nPLLInFSMMode)
  {
    /*
     * Put the FSM in reset.
     */
    nModeVal |= HWIO_FMSK(PLL_MODE, PLL_VOTE_FSM_RESET);
    HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);

    /*
     * Program the FSM portion of the mode register.
   */
    nModeVal &= ~HWIO_FMSK(PLL_MODE, PLL_BIAS_COUNT);
    nModeVal &= ~HWIO_FMSK(PLL_MODE, PLL_LOCK_COUNT);

    nModeVal |= HAL_CLK_PLL_BIAS_COUNT_VAL;
    nModeVal |= HAL_CLK_PLL_LOCK_COUNT_VAL;

    nModeVal |= HWIO_FMSK(PLL_MODE, PLL_VOTE_FSM_ENA);
  /*
     * Finally program the Mode register.
   */
    HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);

    /*
     * Take the FSM out of reset.
     */
    nModeVal &= ~HWIO_FMSK(PLL_MODE, PLL_VOTE_FSM_RESET);
    HAL_CLK_PLL_HWIO_OUT(PLL_MODE, pSource, nModeVal);
  }

  /*
   * Enable the PLL if it was on before and not in FSM mode (in FSM
   * mode this function is not used).
   */
  if (bPLLEnabled && nPLLInFSMMode == 0)
  {
    HAL_clk_HuayraPLLEnable(pSource, HAL_CLK_SOURCE_DISABLE_MODE_NORMAL, NULL);
  }

  return TRUE;

} /* END HAL_clk_HuayraPLLConfigPLLNormal */


/* ===========================================================================
**  HAL_clk_HuayraPLLConfigPLLSlew
**
**  Returns:
**    boolean - TRUE if successfully configured.
**              FALSE if unable to detect that the PLL successfully locked.
** ======================================================================== */

static boolean HAL_clk_HuayraPLLConfigPLLSlew
(
  HAL_clk_SourceDescType      *pSource,
  const HAL_clk_PLLConfigType *pConfig
)
{
  uint32                  nTestVal = 0;
  boolean                 bResult;

  /*
   * Override CFA.
   */
  if (HAL_clk_NeedQCTDD02019439())
  {
    nTestVal = HAL_CLK_PLL_HWIO_IN(PLL_TEST_CTL, pSource);
    nTestVal |= HWIO_FVAL(PLL_TEST_CTL, STAY_IN_CFA, 1);
    HAL_CLK_PLL_HWIO_OUT(PLL_TEST_CTL, pSource, nTestVal);
  }

  /*
   * Program L value.
   */
  HAL_CLK_PLL_HWIO_OUT(PLL_L_VAL, pSource, pConfig->nL);

  /*
   * Wait at least 8 reference clock cycles and remove CFA override.
   */
  if (HAL_clk_NeedQCTDD02019439())
  {
    HAL_clk_BusyWait(1);
    nTestVal &= ~HWIO_FMSK(PLL_TEST_CTL, STAY_IN_CFA);
    HAL_CLK_PLL_HWIO_OUT(PLL_TEST_CTL, pSource, nTestVal);
  }

  /*
   * Wait for 11 or more PLL clk_ref ticks for PLL_LOCK_DET to transition to 0.
   * When using a reference clock of XO, the wait requirement is 570 ns.
   */
  HAL_clk_BusyWait(1);

  /*
   * Wait for the PLL to lock during the 15 us timeout period.
   */
  bResult =
    HAL_clk_ValidateRegSetTimeout(
      HAL_CLK_PLL_HWIO_ADDR(PLL_MODE, pSource),
      HWIO_FMSK(PLL_MODE, PLL_LOCK_DET),
      HAL_CLK_LOCK_TIMEOUT_US);

  if (!bResult)
  {
    ERR_FATAL("HAL_clk_HuayraPLLConfigPLLSlew Lock Failure", 0, 0, 0);
  }

  return bResult;

} /* END HAL_clk_HuayraPLLConfigPLLSlew */

/* ===========================================================================
**  HAL_clk_HuayraPLLConfigPLL
**
** ======================================================================== */

static boolean HAL_clk_HuayraPLLConfigPLL
(
  HAL_clk_SourceDescType      *pSource,
  const HAL_clk_PLLConfigType *pConfig,
  HAL_clk_SourceConfigMode     eMode
)
{
  boolean bResult = FALSE;

  switch (eMode)
  {
    case HAL_CLK_SOURCE_CONFIG_MODE_NORMAL:
      bResult = HAL_clk_HuayraPLLConfigPLLNormal(pSource, pConfig);
      break;
    case HAL_CLK_SOURCE_CONFIG_MODE_SLEW:
      bResult = HAL_clk_HuayraPLLConfigPLLSlew(pSource, pConfig);
      break;
    default:
    ERR_FATAL("HAL_clk_HuayraPLLConfigPLL Invalid Parameter", 0, 0, 0);
      break;
  }

  return bResult;

} /* END HAL_clk_HuayraPLLConfigPLL */


/* ===========================================================================
**  HAL_clk_HuayraPLLDetectPLLConfig
**
** ======================================================================== */

static void HAL_clk_HuayraPLLDetectPLLConfig
(
  HAL_clk_SourceDescType *pSource,
  HAL_clk_PLLConfigType  *pConfig
)
{
  uint32 nConfigVal;
  
   /*
   * Read current L, Alpha, and AlphaU values.
   */
  pConfig->nL = HAL_CLK_PLL_HWIO_IN(PLL_L_VAL, pSource);
  pConfig->nFracVal |= HAL_CLK_PLL_HWIO_IN(PLL_ALPHA_VAL, pSource);

  /*
   * Get the pre and post dividers.
   */
  nConfigVal = HAL_CLK_PLL_HWIO_IN(PLL_USER_CTL, pSource);
  pConfig->nPreDiv = ((nConfigVal & HWIO_FMSK(PLL_USER_CTL, PRE_DIV2_ENABLE))
                   >> HWIO_SHFT(PLL_USER_CTL, PRE_DIV2_ENABLE)) + 1;
  pConfig->PostDivs.Huayra.nMain = ((nConfigVal & HWIO_FMSK(PLL_USER_CTL, POST_DIV_CONTROL))
                    >> HWIO_SHFT(PLL_USER_CTL, POST_DIV_CONTROL)) + 1;

} /* END HAL_clk_HuayraPLLDetectPLLConfig */




/* ===========================================================================
**  HAL_clk_AgeraPLLIsCalibrated
**
** ======================================================================== */

static boolean HAL_clk_HuayraPLLIsCalibrated
(
  HAL_clk_SourceDescType *pSource
)
{
  /* No calibration required. */
  return TRUE;

} /* HAL_clk_AgeraPLLIsCalibrated */


/* ===========================================================================
**  HAL_clk_HuayraPLLSetRegSettings
**
** ======================================================================== */

static void HAL_clk_HuayraPLLSetRegSettings
(
  HAL_clk_SourceDescType              *pSource,
  const HAL_clk_SourceRegSettingsType *pmSettings
)
{
  HAL_CLK_PLL_HWIO_OUT(PLL_CONFIG_CTL,  pSource, pmSettings->nConfigCtl);
  HAL_CLK_PLL_HWIO_OUT(PLL_CONFIG_CTL_U,  pSource, pmSettings->nConfigCtl1);
  HAL_CLK_PLL_HWIO_OUT(PLL_TEST_CTL,    pSource, pmSettings->nTestCtl);
  HAL_CLK_PLL_HWIO_OUT(PLL_TEST_CTL_U,    pSource, pmSettings->nTestCtl1);
  HAL_CLK_PLL_HWIO_OUT(PLL_USER_CTL,    pSource, pmSettings->nUserCtl);

} /* END HAL_clk_HuayraPLLSetRegSettings */


/* ===========================================================================
**  HAL_clk_HuayraPLLIsPLLConfigEqual
**
** ======================================================================== */

static boolean HAL_clk_HuayraPLLIsPLLConfigEqual
(
  const HAL_clk_PLLConfigType  *pConfigA,
  const HAL_clk_PLLConfigType  *pConfigB
)
{
  uint32 nMainDivA, nMainDivB;

  if (HAL_clk_GenericIsPLLConfigEqual(pConfigA, pConfigB))
  {
    /* Treat div-0 and div-1 as the same thing. */
    nMainDivA = MAX(1, pConfigA->PostDivs.Huayra.nMain);
    nMainDivB = MAX(1, pConfigB->PostDivs.Huayra.nMain);

    if (nMainDivA == nMainDivB)
    {
      return TRUE;
    }
  }

  return FALSE;

} /* END HAL_clk_HuayraPLLIsPLLConfigEqual */


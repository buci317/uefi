/**
==============================================================================

  @file ClockSDI.c
  
  Clock functions for support System Debug Image driver.  Since SDI image is
  required to be every small memory footprint, clock drivers only brings in
  necessary code to support it.

  Copyright (c) 2018 QUALCOMM Technologies, Inc.  All Rights Reserved.  
  QUALCOMM Proprietary and Confidential.

==============================================================================


==============================================================================

                            EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/ClockTargetLib/ClockSDI.c#3 $

  when      who     what, where, why
  --------  ------  ------------------------------------------------------
  10/15/18  avk   Initial Divar revision, branched from Kona.

==============================================================================
*/


/*==========================================================================

                               INCLUDE FILES

===========================================================================*/
#include "HALclkHWIO.h"
#include "ClockDriver.h"
#include "ClockBSPExtern.h"
#include "../../../../Library/BusyWaitLib/TimerHWIO.h"
/*=========================================================================
                       MACRO DEFINITIONS
==========================================================================*/
#define SDI_QTIMER_AC_BASE                 0x0F120000
#define SDI_QTIMER_BASE                    0x0F121000
#define SDI_QTIMER_FRAME                   0x0



#define PLL_CONFIG_CTL_VAL                                      0x20485699
#define PLL_CONFIG_CTL_U_VAL                                    0x00002261
#define PLL_CONFIG_CTL_U1_VAL                                   0x329A299C
#define PLL_TEST_CTL_VAL                                        0x00000000
#define PLL_TEST_CTL_U_VAL                                      0x00000000
#define PLL_TEST_CTL_U1_VAL                                     0x00000000
#define PLL_USER_CTL_VAL                                        0x00000001
#define PLL_USER_CTL_U_VAL                                      0x00000805
#define PLL_USER_CTL_U1_VAL                                     0x00000000


#define HWIO_PLL_MODE_OFFS                 (HWIO_ADDR(GCC_GPLL0_MODE) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_L_VAL_OFFS                (HWIO_ADDR(GCC_GPLL0_L_VAL) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_CAL_L_VAL_OFFS            (HWIO_ADDR(GCC_GPLL0_CAL_L_VAL) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_USER_CTL_OFFS             (HWIO_ADDR(GCC_GPLL0_USER_CTL) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_USER_CTL_U_OFFS           (HWIO_ADDR(GCC_GPLL0_USER_CTL_U) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_USER_CTL_U1_OFFS          (HWIO_ADDR(GCC_GPLL0_USER_CTL_U1) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_CONFIG_CTL_OFFS           (HWIO_ADDR(GCC_GPLL0_CONFIG_CTL) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_CONFIG_CTL_U_OFFS         (HWIO_ADDR(GCC_GPLL0_CONFIG_CTL_U) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_CONFIG_CTL_U1_OFFS        (HWIO_ADDR(GCC_GPLL0_CONFIG_CTL_U1) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_TEST_CTL_OFFS             (HWIO_ADDR(GCC_GPLL0_TEST_CTL) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_TEST_CTL_U_OFFS             (HWIO_ADDR(GCC_GPLL0_TEST_CTL_U) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_TEST_CTL_U1_OFFS          (HWIO_ADDR(GCC_GPLL0_TEST_CTL_U1) - HWIO_ADDR(GCC_GPLL0_MODE))
#define HWIO_PLL_ALPHA_VAL_OFFS             (HWIO_ADDR(GCC_GPLL0_ALPHA_VAL) - HWIO_ADDR(GCC_GPLL0_MODE))

#define CLOCK_PLL_MODE_ACTIVE  \
  (HWIO_FMSK(GCC_GPLL0_MODE, PLL_OUTCTRL)  | \
   HWIO_FMSK(GCC_GPLL0_MODE, PLL_RESET_N))
 
/*
 * Definitions for configuring the PLL in FSM Mode
 */
#define CLOCK_PLL_BIAS_COUNT_VAL  (0x1 << HWIO_SHFT(GCC_GPLL0_MODE, PLL_BIAS_COUNT))
#define CLOCK_PLL_LOCK_COUNT_VAL  (0x0 << HWIO_SHFT(GCC_GPLL0_MODE, PLL_LOCK_COUNT))

#define CLK_ENABLE_MSK 0x00000001
#define CLK_OFF_MSK    0x80000000


/*
 * LUCID PLL definitions (GPLL0 is Lucid type in SDM845).
 */
#define LUCID_PLL_MODE                  GCC_GPLL0_MODE
#define LUCID_PLL_L_VAL                 GCC_GPLL0_L_VAL
#define LUCID_PLL_CAL_L_VAL             GCC_GPLL0_CAL_L_VAL
#define LUCID_PLL_USER_CTL              GCC_GPLL0_USER_CTL
#define LUCID_PLL_USER_CTL_U            GCC_GPLL0_USER_CTL_U
#define LUCID_PLL_USER_CTL_U1           GCC_GPLL0_USER_CTL_U1
#define LUCID_PLL_CONFIG_CTL            GCC_GPLL0_CONFIG_CTL
#define LUCID_PLL_CONFIG_CTL_U          GCC_GPLL0_CONFIG_CTL_U
#define LUCID_PLL_CONFIG_CTL_U1         GCC_GPLL0_CONFIG_CTL_U1
#define LUCID_PLL_TEST_CTL              GCC_GPLL0_TEST_CTL
#define LUCID_PLL_TEST_CTL_U            GCC_GPLL0_TEST_CTL_U
#define LUCID_PLL_TEST_CTL_U1           GCC_GPLL0_TEST_CTL_U1
#define LUCID_PLL_ALPHA_VAL             GCC_GPLL0_ALPHA_VAL

#define LUCID_PLL_REG_ADDR_BASE         LUCID_PLL_MODE
#define LUCID_PLL_REG_ADDR_OFFS(reg) \
    (HWIO_ADDR(LUCID_##reg) - HWIO_ADDR(LUCID_PLL_REG_ADDR_BASE))

#define LUCID_PLL_OPMODE_STANDBY        0x0
#define LUCID_PLL_OPMODE_RUN            0x1
#define LUCID_PLL_OPMODE_FREEZE         0x3

#define LUCID_PLL_CALIB_MODE_ALWAYS     0x0
#define LUCID_PLL_CALIB_MODE_NEVER      0x1
#define LUCID_PLL_CALIB_MODE_AUTOMATIC  0x2

#define LUCID_PLL_FRAC_MODE_ALPHA       0x0
#define LUCID_PLL_FRAC_MODE_M_OVER_N    0x1

#define LUCID_PLL_M_N_FRAC(nM, nN) \
    ((((uint8)(nM)) << 8) | ((uint8)(nN)))

#define LUCID_PLL_MODE_ACTIVE  \
    (HWIO_FMSK(LUCID_PLL_MODE, PLL_OUTCTRL) | \
     HWIO_FMSK(LUCID_PLL_MODE, PLL_RESET_N))

#define LUCID_PLL_IS_ACTIVE(nModeVal) \
    CLK_BITS_ARE_SET(nModeVal, LUCID_PLL_MODE_ACTIVE)

#define LUCID_USER_CTL_U_VAL      0x00000805

/*
 *  PLL register offsets.
 */
#if defined(HWIO_GCC_GPLL0_MODE_ADDR)
  #define GPLL_OFFS(x)  (HWIO_ADDR(GCC_GPLL0_##x) - HWIO_ADDR(GCC_GPLL0_MODE))
  #define GPLL_FMSK(x,m)  HWIO_FMSK(GCC_GPLL0_##x, m)
  #define GPLL_SHFT(x,m)  HWIO_SHFT(GCC_GPLL0_##x, m)
#else
  #error "No BASE PLL definitions found in HWIO."
#endif
	
/*
 * ClockConfigPLLType
 *
 * Parameters used for configuring a source that is a PLL.
 *
 *  nPLLModeAddr  - The address of the PLL MODE register.
 *  nVoteAddr     - The address of the PLL voting register. Set to NULL for 
 *                  non-FSM mode.
 *  nVoteMask     - The mask of the voting bit.
 *  eVCO          - The internal VCO to use.
 *  nPreDiv       - The pre-divider value (generally 1 or 2).
 *  nPostDiv      - The post-divider value 
 *  nL            - The L value for the PLL.  The PLL output frequency is derived
 *                  as out_freq = ((in_freq / nPreDiv) * (L + M/N)) / nPostDiv.
 *  nM            - The M value (see above).
 *  nN            - The N value (see above).
 *  nAlpha        - The Alpha(prog) value. For the 20nm PLLs, the output frequency is
 *                  derived as :
 *                  out_freq = ((in_freq / nPreDiv) * (L + ALPHAfrac)) / nPostDiv.
 *                  ALPHAprog = 2^b x ALPHAfrac where 'b' is 40 for Prius and 40 for Tesla.
 */
typedef struct ClockSDIConfigPLL
{
  uintnt nPLLModeAddr;
  uintnt nVoteAddr;
  uint32 nVoteMask;
  uint32 nCalibCtrl;
  uint8  nPreDiv;
  uint8  nPostDivOdd;
  uint8  nPostDivEven;
  uint16 nL;
  uint32 nCalibrationL;
  uint32 nFracVal;
  uint32 nFracFormat;
  uint32 nConfigCtl;
  uint32 nConfigCtl_U;
  uint32 nConfigCtl_U1;
  uint32 nTestCtl;
  uint32 nTestCtl_U;
  uint32 nTestCtl_U1;
  uint32 nUserCtl;
  uint32 nUserCtl_U;
  uint32 nUserCtl_U1;
  
} ClockSDIConfigPLLType;

/*
 * ClockSDIConfigMuxType
 *
 * Parameters used for configuring a standard clock multiplexer.
 *
 *  nCMDRCGRAddr - The address of the CMD RCGR register.
 *  eSource     - The source to use.
 *  nDiv2x      - The integer (2 * divider) value to use.
 *  nM          - The M value for any M/N counter, or 0 to bypass.
 *  nN          - The N value for any M/N counter.
 *  n2D         - Twice the D value for any M/N counter.
 */
typedef struct ClockSDIConfigMux
{
  uintnt nCMDRCGRAddr;
  uint32 eSource;   // Originally 'ClockSourceType'.
  uint32 nDiv2x;
} ClockSDIConfigMuxType;

/*
 * ClockSDI_CBCRtoggleType
 *
 * A type to choose the the operation on clocks(enable/disable).
 */
typedef enum{
  CLK_SDI_TOGGLE_DISABLE    = 0,
  CLK_SDI_TOGGLE_ENABLE     = 1,
  NUM_CLK_SDI_TOGGLE_TYPES
} ClockSDI_CBCRtoggleType;


/*
 * NOT_2D / NOT_N_MINUS_M
 *
 * Macros to return the inverted value of the 2D field or (N - M)
 * in a type 1 mux structure.  Used to prepare the value for writing
 * to the hardware register field.
 */
#define NOT_2D(mux)         (~(mux)->n2D)
#define NOT_N_MINUS_M(mux)  (~((mux)->nN - (mux)->nM))

/*
 * HALF_DIVIDER
 *
 * Macro to return the normalized half divider for a given mux structure.
 * NOTE: Expecting (2 * divider) value as input.
 */
#define HALF_DIVIDER(mux)  ((mux)->nDiv2x ? (((mux)->nDiv2x) - 1) : 0)

/*
 * PLL lock timeout (2x max locking time).
 */
#define CLOCK_PLL_LOCK_TIMEOUT_US 200



/* Definitions for generalizing clock configuration */
#define CLOCK_CMD_CFG_UPDATE_FMSK   HWIO_FMSK(GCC_SDCC2_APPS_CMD_RCGR, UPDATE)

#define CLOCK_CFG_REG_OFFSET        (HWIO_ADDR(GCC_SDCC2_APPS_CFG_RCGR)-HWIO_ADDR(GCC_SDCC2_APPS_CMD_RCGR))
#define CLOCK_CFG_RCGR_SRC_SEL_FMSK  HWIO_FMSK(GCC_SDCC2_APPS_CFG_RCGR, SRC_SEL)
#define CLOCK_CFG_RCGR_SRC_SEL_SHFT  HWIO_SHFT(GCC_SDCC2_APPS_CFG_RCGR, SRC_SEL)
#define CLOCK_CFG_RCGR_SRC_DIV_FMSK  HWIO_FMSK(GCC_SDCC2_APPS_CFG_RCGR, SRC_DIV)
#define CLOCK_CFG_RCGR_SRC_DIV_SHFT  HWIO_SHFT(GCC_SDCC2_APPS_CFG_RCGR, SRC_DIV)

#define CLOCK_CFG_RCGR_MODE_FMSK     HWIO_FMSK(GCC_SDCC2_APPS_CFG_RCGR, MODE)
#define CLOCK_CFG_RCGR_MODE_SHFT     HWIO_SHFT(GCC_SDCC2_APPS_CFG_RCGR, MODE)
#define CLOCK_CFG_RCGR_MODE_DUAL_EDGE_VAL  0x2
#define CLOCK_CFG_RCGR_MODE_BYPASS_VAL     0x0

#define CLOCK_M_REG_OFFSET         (HWIO_ADDR(GCC_SDCC2_APPS_M)-HWIO_ADDR(GCC_SDCC2_APPS_CMD_RCGR))
#define CLOCK_N_REG_OFFSET         (HWIO_ADDR(GCC_SDCC2_APPS_N)-HWIO_ADDR(GCC_SDCC2_APPS_CMD_RCGR))
#define CLOCK_D_REG_OFFSET         (HWIO_ADDR(GCC_SDCC2_APPS_D)-HWIO_ADDR(GCC_SDCC2_APPS_CMD_RCGR))





/*=========================================================================
      Data 
==========================================================================*/

/* GPLL0 @ 600 MHz (general purpose PLL). */
static ClockSDIConfigPLLType ClockSDI_GPLL0 =
{
  .nPLLModeAddr  =  HWIO_ADDR(GCC_GPLL0_MODE),
  .nVoteAddr     =  HWIO_ADDR(GCC_SPARE_GPLL_ENA_VOTE), 
  .nVoteMask     =  HWIO_FMSK(GCC_SPARE_GPLL_ENA_VOTE, GPLL0),
  .nCalibCtrl    =  2, /* 2 = Automatic */
  .nPreDiv       =  1,
  .nPostDivOdd   =  3,
  .nPostDivEven  =  2,
  .nL            =  31,
  .nCalibrationL =  0,
  .nFracVal      =  0x4000,
  .nFracFormat   =  0, /* 0 = Alpha */
  .nConfigCtl    =  PLL_CONFIG_CTL_VAL,
  .nConfigCtl_U  =  PLL_CONFIG_CTL_U_VAL,
  .nConfigCtl_U1 =  PLL_CONFIG_CTL_U1_VAL,
  .nTestCtl      =  PLL_TEST_CTL_VAL,
  .nTestCtl_U    =  PLL_TEST_CTL_U_VAL,
  .nTestCtl_U1   =  PLL_TEST_CTL_U1_VAL,
  .nUserCtl      =  PLL_USER_CTL_VAL,
  .nUserCtl_U    =  PLL_USER_CTL_U_VAL,
  .nUserCtl_U1   =  PLL_USER_CTL_U1_VAL,
};

static ClockSDIConfigPLLType ClockSDI_GPLL4 =
{
  .nPLLModeAddr  =  HWIO_ADDR(GCC_GPLL4_MODE),
  .nVoteAddr     =  HWIO_ADDR(GCC_SPARE_GPLL_ENA_VOTE), 
  .nVoteMask     =  HWIO_FMSK(GCC_SPARE_GPLL_ENA_VOTE, GPLL4),
  .nCalibCtrl    =  2, /* 2 = Automatic */
  .nPreDiv       =  1,
  .nPostDivOdd   =  0,
  .nPostDivEven  =  0,
  .nL            =  42,
  .nCalibrationL =  0,
  .nFracVal      =  0,
  .nFracFormat   =  0, /* 0 = Alpha */
  .nConfigCtl    =  PLL_CONFIG_CTL_VAL,
  .nConfigCtl_U  =  PLL_CONFIG_CTL_U_VAL,
  .nConfigCtl_U1 =  PLL_CONFIG_CTL_U1_VAL,
  .nTestCtl      =  PLL_TEST_CTL_VAL,
  .nTestCtl_U    =  PLL_TEST_CTL_U_VAL,
  .nTestCtl_U1   =  PLL_TEST_CTL_U1_VAL,
  .nUserCtl      =  PLL_USER_CTL_VAL,
  .nUserCtl_U    =  PLL_USER_CTL_U_VAL,
  .nUserCtl_U1   =  PLL_USER_CTL_U1_VAL,
};


/*=========================================================================
      Function Prototypes
==========================================================================*/
static boolean ClockSDI_TriggerUpdate ( uintnt cmdReg, uintnt nMask );
static boolean ClockSDI_ToggleClock   ( uintnt CBCR_addr, ClockSDI_CBCRtoggleType toggle_clk );
static boolean ClockSDI_ConfigurePLL  ( const ClockSDIConfigPLLType *pConfig );
static boolean ClockSDI_ConfigMux     ( const ClockSDIConfigMuxType *pConfig );
static boolean ClockSDI_EnablePLL     ( const ClockSDIConfigPLLType *pConfig );


/*===========================================================================
                      FUNCTION DECLARATIONS
===========================================================================*/ 


/*===========================================================================

                           DATA DEFINITIONS

============================================================================*/
/*Holds the QTimer frequency */
static UINT32       QTimerFreq;

/*=============================================================================

FUNCTION SDI_busywait_init
 
=============================================================================*/
boolean SDI_busywait_init(void)
{
  /* Provide access control to QTimer registers*/
  HWIO_QTMR_AC_CNTACR_n_OUTI(SDI_QTIMER_AC_BASE,SDI_QTIMER_FRAME,
                              HWIO_QTMR_AC_CNTACR_n_RMSK);
  QTimerFreq =  HWIO_QTMR_CNTFRQ_IN(SDI_QTIMER_BASE);

  return TRUE;

}/* END busywaitSDI_init */


/*==========================================================================

  FUNCTION      SDI_busywait
==========================================================================*/
void SDI_busywait
(
  UINT32 pause_time_us
)
{
  UINT32   start_count, delay_count;

  start_count = in_dword(SDI_QTIMER_BASE);
  /*
   * Perform the delay and handle potential overflows of the timer.
   */

  delay_count = (pause_time_us * (uint64)QTimerFreq)/1000000;
  while ((HWIO_QTMR_CNTPCT_LO_IN(SDI_QTIMER_BASE) - start_count) < delay_count);

  return;
} /* END busywait */


/* =========================================================================
**  Function : ClockSDI_TriggerUpdate
** =========================================================================*/
/*!
    Clock switch and wait for UPDATE bit to complete

    @param cmdReg - Address of the CBCR register

    TRUE -- CBCR programming successful.
    FALSE -- CBCR programming failed.

    @dependencies
    None.

    @sa None
*/
static boolean ClockSDI_TriggerUpdate(uintnt cmdReg, uintnt nMask)
{
  uintnt nVal;

  nVal = inp32(cmdReg) | nMask;

  /* Trigger CMD_REG:UPDATE */
  outp32(cmdReg, nVal);

  /* Wait for CMD_REG:UPDATE to clear, showing the clock switch is complete */
  while (inp32(cmdReg) & nMask);

    return TRUE;
  }


/* =========================================================================
**  Function : ClockSDI_ToggleClock
** =========================================================================*/
/*!
    Enable/Disable a Clock and poll for CLK_OFF BIT. 

    @param CBCR_addr - Address of the CBCR register
           enable :-  enable/disable the CBCR 
    TRUE -- CBCR programming successful.
    FALSE -- CBCR programming failed.

    @dependencies
    None.

    @sa None
   */
static boolean ClockSDI_ToggleClock(uintnt CBCR_addr, ClockSDI_CBCRtoggleType toggle_clk)
{
  uintnt CBCR_value;
  
  if(toggle_clk >= NUM_CLK_SDI_TOGGLE_TYPES) return FALSE;

  CBCR_value = inp32(CBCR_addr);
  
  if(toggle_clk == CLK_SDI_TOGGLE_ENABLE)  
  {
    CBCR_value = CBCR_value | CLK_ENABLE_MSK;
    outp32(CBCR_addr, CBCR_value);  
    do
  {
      CBCR_value = inp32(CBCR_addr);
    }while((CBCR_value & CLK_OFF_MSK) != 0);

  }
  else
  {
    CBCR_value = CBCR_value & ~CLK_ENABLE_MSK;
    outp32(CBCR_addr, CBCR_value);  
    do
  {
      CBCR_value = inp32(CBCR_addr);
    }while((CBCR_value & CLK_OFF_MSK) == 0);
  }
  return TRUE;
}

/* =========================================================================
**  Function : ClockSDI_ConfigurePLL
** =========================================================================*/
/**
  Configures a PLL.

  @param *pConfig [in] -- PLL configuration

*/
static boolean ClockSDI_ConfigurePLL(const ClockSDIConfigPLLType *pConfig)
{
  uint64 nModeAddr;
  uint32 nUserCtlVal, nUserCtlValU;
  uint32 nModeVal = 0;

  if ( (pConfig == NULL) || (pConfig->nPLLModeAddr == 0) )
  {
    return FALSE;
  }

  //pConfig->bConfig = TRUE;
  nModeAddr = pConfig->nPLLModeAddr;
  nModeVal = inp32(nModeAddr);

   /* Return if the PLL is manually enabled. */
  if ( LUCID_PLL_IS_ACTIVE(nModeVal)  ||
       CLK_BITS_ARE_SET(nModeVal, HWIO_FMSK(LUCID_PLL_MODE, PLL_VOTE_FSM_ENA) |
                                  HWIO_FMSK(LUCID_PLL_MODE, PLL_ACTIVE_FLAG)) )
  {
    return TRUE;
  }


  /* Clear all bits to put PLL in reset, bypass and output disabled. */
  outp32(nModeAddr, 0x0);

  /* Set CONFIG_CTL and TEST_CTL */
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_CONFIG_CTL),    pConfig->nConfigCtl);
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_CONFIG_CTL_U),  pConfig->nConfigCtl_U);
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_CONFIG_CTL_U1), pConfig->nConfigCtl_U1);
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_TEST_CTL),      pConfig->nTestCtl);
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_TEST_CTL_U),    pConfig->nTestCtl_U);
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_TEST_CTL_U1), pConfig->nTestCtl_U1);

  /* Program L, ALPHA_VAL, and CAL_L. */
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_L_VAL), pConfig->nL);
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_ALPHA_VAL), pConfig->nFracVal);
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_CAL_L_VAL), pConfig->nCalibrationL);

  /* Get the UserCtlVal value and clear out fields we will configure. */
  nUserCtlVal = inp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_USER_CTL));
  nUserCtlVal &= ~(HWIO_FMSK(LUCID_PLL_USER_CTL, PRE_DIV_RATIO)       |
                   HWIO_FMSK(LUCID_PLL_USER_CTL, POST_DIV_RATIO_EVEN) |
                   HWIO_FMSK(LUCID_PLL_USER_CTL, POST_DIV_RATIO_ODD));

  nUserCtlValU = inp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_USER_CTL_U));
  nUserCtlValU |= LUCID_USER_CTL_U_VAL;
  nUserCtlValU &= ~(HWIO_FMSK(LUCID_PLL_USER_CTL_U, FRAC_FORMAT_SEL) |
                    HWIO_FMSK(LUCID_PLL_USER_CTL_U, CALIB_CTRL));


  /* Program the pre-div value (div-1 to div-2). */
  if ( (pConfig->nPreDiv <= 2) && (pConfig->nPreDiv > 0) )
  {
    nUserCtlVal |= ((pConfig->nPreDiv - 1) << HWIO_SHFT(LUCID_PLL_USER_CTL, PRE_DIV_RATIO));
  }


  /* Enable any outputs for this PLL */
  nUserCtlVal |= HWIO_FMSK(LUCID_PLL_USER_CTL, PLLOUT_MAIN);
  /*
   * Program the post-div ODD  value (div-1, 3, 5 and 7 are supported)
   */
  if ((pConfig->nPostDivOdd == 3) || (pConfig->nPostDivOdd == 5) ||
      (pConfig->nPostDivOdd == 7))
  {
    nUserCtlVal |= ((pConfig->nPostDivOdd) << HWIO_SHFT(LUCID_PLL_USER_CTL, POST_DIV_RATIO_ODD));
  }
	nUserCtlVal |= HWIO_FMSK(LUCID_PLL_USER_CTL, PLLOUT_ODD);

  /*
   * Program the post-div EVEN  value (div-1, 2, 4 and 8 are supported)
   */
  if ((pConfig->nPostDivEven == 2) || (pConfig->nPostDivEven == 4) ||
      (pConfig->nPostDivEven == 8))
  {
    nUserCtlVal |= ((pConfig->nPostDivEven - 1) << HWIO_SHFT(LUCID_PLL_USER_CTL, POST_DIV_RATIO_EVEN));
  }
	nUserCtlVal |= HWIO_FMSK(LUCID_PLL_USER_CTL, PLLOUT_EVEN);


  /* Program the PLL_USER_CTL register. */
  outp32(nModeAddr + LUCID_PLL_REG_ADDR_OFFS(PLL_USER_CTL), nUserCtlVal);
  

  /*
   * If there is an address for a voting register, then the PLL is in
   * FSM voteable mode. In this case, the enable sequence is handled in
   * hardware, guided by the BIAS and LOCK counts.
   */
  if ( pConfig->nVoteAddr != 0 )
  {
    nModeVal = HWIO_FMSK(LUCID_PLL_MODE, PLL_RESET_N);

    /* Put the FSM in reset. */
    nModeVal |= HWIO_FMSK(LUCID_PLL_MODE, PLL_VOTE_FSM_RESET);
    outp32(nModeAddr, nModeVal);

    /* Program the FSM portion of the mode register. */
    nModeVal &= ~HWIO_FMSK(LUCID_PLL_MODE, PLL_BIAS_COUNT);
    nModeVal &= ~HWIO_FMSK(LUCID_PLL_MODE, PLL_LOCK_COUNT);
  nModeVal |= CLOCK_PLL_BIAS_COUNT_VAL;
  nModeVal |= CLOCK_PLL_LOCK_COUNT_VAL;
    nModeVal |= HWIO_FMSK(LUCID_PLL_MODE, PLL_VOTE_FSM_ENA);

    /* Finally program the Mode register. */
    outp32(nModeAddr, nModeVal);

    /* Take the FSM out of reset. */
    nModeVal &= ~HWIO_FMSK(LUCID_PLL_MODE, PLL_VOTE_FSM_RESET);
  outp32(nModeAddr, nModeVal);
  }

  return TRUE;
}



/* =========================================================================
**  Function : ClockSDI_ConfigMux
** =========================================================================*/
/*!
    Configure a clock mux. 

    @param pConfig -  [IN] Clock mux config structure
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/

static boolean ClockSDI_ConfigMux (const ClockSDIConfigMuxType *pConfig)
{
  uintnt nCmdRCGRAddr, nCfgRCGRAddr;
  uint32 nCmdRCGRVal,  nCfgRCGRVal;
  uint32 nSource  = 0;

  nSource = pConfig->eSource;

  nCmdRCGRAddr = pConfig->nCMDRCGRAddr;
  nCmdRCGRVal  = inp32(nCmdRCGRAddr);
  nCfgRCGRAddr = pConfig->nCMDRCGRAddr + CLOCK_CFG_REG_OFFSET;
  nCfgRCGRVal  = inp32(nCfgRCGRAddr);

  /* Clear the fields. */
  nCfgRCGRVal &= ~(CLOCK_CFG_RCGR_SRC_SEL_FMSK |
                  CLOCK_CFG_RCGR_SRC_DIV_FMSK |
                  CLOCK_CFG_RCGR_MODE_FMSK);

  /* Program the source and divider values. */
  nCfgRCGRVal |= (nSource << CLOCK_CFG_RCGR_SRC_SEL_SHFT)
                  & CLOCK_CFG_RCGR_SRC_SEL_FMSK;
  nCfgRCGRVal |= ((HALF_DIVIDER(pConfig) << CLOCK_CFG_RCGR_SRC_DIV_SHFT)
                  & CLOCK_CFG_RCGR_SRC_DIV_FMSK);

  /* Write the final CFG register value. */
  outp32(nCfgRCGRAddr, nCfgRCGRVal);

  /* Trigger the update. */
  nCmdRCGRVal |= CLOCK_CMD_CFG_UPDATE_FMSK;
  outp32(nCmdRCGRAddr, nCmdRCGRVal);

  /* Wait until update finishes. */
  while ( inp32(nCmdRCGRAddr) & CLOCK_CMD_CFG_UPDATE_FMSK );

  return TRUE;
}



/* ============================================================================
**  Function : ClockSDI_EnablePLL
** ============================================================================
*/
/*!
    Enable a PLL.  If it is voteable, it will be set for FSM mode
    and voted for using the vote register. Doesn't configure the PLL.

    @param pConfig -  [IN] PLL configuration structure
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
static boolean ClockSDI_EnablePLL(const ClockSDIConfigPLLType *pConfig)
{
  uint64 nModeAddr, nVoteAddr;
  uint32 nModeVal, nVoteVal = 0;
  //uint32 nTimeout = 0;

  if ( (pConfig == NULL) || (pConfig->nPLLModeAddr == 0) )
  {
    return FALSE;
  }

  nModeAddr = pConfig->nPLLModeAddr;
  nVoteAddr = pConfig->nVoteAddr;
  nModeVal  = inp32(nModeAddr);

  /* Return if the PLL is manually enabled. */
  if ( LUCID_PLL_IS_ACTIVE(nModeVal) )
    {
    return TRUE;
     }

  /* Return if the PLL is FSM voteable and voted for. */
  if(nVoteAddr != 0) {
    nVoteVal = inp32(nVoteAddr);
  }
  if (nModeVal & HWIO_FMSK(LUCID_PLL_MODE, PLL_VOTE_FSM_ENA))
  {
    if ( CLK_BITS_ARE_SET(nVoteVal, pConfig->nVoteMask) )
    {
      if( CLK_BITS_ARE_SET(nModeVal, HWIO_FMSK(LUCID_PLL_MODE, PLL_ACTIVE_FLAG)) )
      {
     return TRUE;
      }
    }
  }

  /*
   * Configure the PLL (if not in FSM mode).
   */
  if ( (nModeVal & HWIO_FMSK(LUCID_PLL_MODE, PLL_VOTE_FSM_ENA)) == 0)
  {
    if ( !ClockSDI_ConfigurePLL(pConfig) ) return FALSE;
  }

   /*
   * Enable the PLL. If there is an address for a voting register, then the
   * PLL is in FSM voteable mode. In this case, the enable sequence is
   * handled in hardware, guided by the BIAS and LOCK counts.
    */
  if ( nVoteAddr != 0 )
    {
    outp32(nVoteAddr, nVoteVal | pConfig->nVoteMask);

    /* Wait for the PLL to go active. */
    while ( CLK_BITS_ARE_CLR(inp32(nModeAddr), HWIO_FMSK(LUCID_PLL_MODE, PLL_ACTIVE_FLAG)) )
    {
      // SDI does not appear to have busywait()
      // if ( nTimeout++ >= CLOCK_PLL_LOCK_TIMEOUT_US )
      // {
      //   return FALSE;
      // }

      // busywait(1);
    }
    }
    else
    {
    // There is no support in SDI for a non-FSM PLL.
    // Lack of a calibrated busywait() is problematic.
      return FALSE;
    }

    return TRUE;
}


/*=========================================================================
      Data 
==========================================================================*/

/*=========================================================================
      Function Prototypes
==========================================================================*/

/*===========================================================================
                      FUNCTION DECLARATIONS
===========================================================================*/ 

/* ========================================================================
**  Function : Clock_ConfigureDDR
** ======================================================================*/
/*
    Description: Configure all clocks needed for DDR configuration.  This
    extension API is used for bootup and emergency download mode.

    @param None
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_ConfigureDDR( void )
{
  uint32 mask;
  uint32 nRPMCfg = HWIO_IN(GCC_RPM_CFG_RCGR);

  SDI_busywait_init();

  ClockSDI_EnablePLL( &ClockSDI_GPLL0);
  ClockSDI_EnablePLL( &ClockSDI_GPLL4);
  HWIO_OUTF(GCC_GPLL0_USER_CTL, PLLOUT_EVEN, 1);
  HWIO_OUTF(GCC_GPLL0_USER_CTL, PLLOUT_ODD, 1);
  
  /* Adding the WA for RPM CODE RAM corruption in the SDI Pass-1 */
  if (HWIO_INF(GCC_RPM_CFG_RCGR, SRC_SEL) != 0x0)
{
  //Keep bus clock at xo..
  HWIO_OUTF(GCC_RPM_CFG_RCGR, SRC_SEL, 0x0);
  HWIO_OUTF(GCC_RPM_CFG_RCGR, SRC_DIV, 0x0);
  HWIO_OUTF(GCC_RPM_CMD_RCGR, UPDATE, 0x1);
  while(HWIO_INF(GCC_RPM_CMD_RCGR, UPDATE) == 0x1);
}
  ClockSDI_ToggleClock(HWIO_GCC_SLEEP_CBCR_ADDR, CLK_SDI_TOGGLE_DISABLE);
  HWIO_OUTF(GCC_RPM_BUS_AHB_CBCR, CLK_ARES, 1);
  while(HWIO_INF(GCC_RPM_BUS_AHB_CBCR, CLK_OFF) == 0);
  HWIO_OUTF(GCC_CNOC_MST_RPM_AHB_CBCR, CLK_ARES, 1);
  while(HWIO_INF(GCC_CNOC_MST_RPM_AHB_CBCR, CLK_OFF) == 0);

  ClockSDI_ToggleClock(HWIO_GCC_SLEEP_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  SDI_busywait(500);
  HWIO_OUTF(GCC_RPM_BUS_AHB_CBCR, CLK_ARES, 0);
  while(HWIO_INF(GCC_RPM_BUS_AHB_CBCR, CLK_OFF) == 1);
  HWIO_OUTF(GCC_CNOC_MST_RPM_AHB_CBCR, CLK_ARES, 0);
  while(HWIO_INF(GCC_CNOC_MST_RPM_AHB_CBCR, CLK_OFF) == 1);
  SDI_busywait(500);

if (HWIO_INF(GCC_RPM_CFG_RCGR, SRC_SEL) != 0x0)
{
  //Restore bus clock to previous value..
  HWIO_OUT(GCC_RPM_CFG_RCGR, nRPMCfg);
  HWIO_OUTF(GCC_RPM_CMD_RCGR, UPDATE, 0x1);
  while(HWIO_INF(GCC_RPM_CMD_RCGR, UPDATE) == 0x1);
}
  ClockSDIConfigMuxType clkCfgDDR = {HWIO_ADDR(GCC_BIMC_DDR_CPLL0_ROOT_CMD_RCGR), 1, 6}; // 200 MHz
  ClockSDIConfigMuxType clkCfgSnocGC = {HWIO_ADDR(GCC_SYS_NOC_GC_AXI_CMD_RCGR), 1, 4}; // 300 MHz
  ClockSDIConfigMuxType clkCfgCpuGnoc = {HWIO_ADDR(GCC_CPUSS_GNOC_CMD_RCGR), 5, 0}; // 806 MHz
  ClockSDIConfigMuxType clkCfgComputeAxi = {HWIO_ADDR(GCC_COMPUTE_AXI_CMD_RCGR), 5, 4}; // 403.2 MHz


  ClockSDI_ConfigMux( &clkCfgDDR );
  ClockSDI_ConfigMux( &clkCfgSnocGC );
  ClockSDI_ConfigMux( &clkCfgCpuGnoc );
  ClockSDI_ConfigMux( &clkCfgComputeAxi );
  
  /* Wait for the RPM clocks to be ON. This is required for succesful RPM-DATA-RAM access without data flickering */

  //HWIO_OUTF(GCC_RPM_PROC_HCLK_CBCR, CLK_ENABLE, 0);
  //HWIO_OUTF(GCC_RPM_BUS_AHB_CBCR, CLK_ENABLE, 0);
  HWIO_OUTF(GCC_RPM_BUS_AHB_CBCR, WAKEUP, 4);
  while(HWIO_INF(GCC_RPM_PROC_FCLK_CBCR, CLK_OFF));
  while(HWIO_INF(GCC_RPM_PROC_HCLK_CBCR, CLK_OFF));
  while(HWIO_INF(GCC_RPM_BUS_AHB_CBCR, CLK_OFF));
  while(HWIO_INF(GCC_RPM_MST_M2_CNOC_AHB_CBCR, CLK_OFF));
  while(HWIO_INF(GCC_CNOC_MST_RPM_AHB_CBCR, CLK_OFF));
  while(HWIO_INF(GCC_RPM_TIMER_CBCR, CLK_OFF));
  while(HWIO_INF(GCC_RPM_SLEEP_CBCR, CLK_OFF));

  /* Enable all MemNOC clocks */
  ClockSDI_ToggleClock(HWIO_GCC_MCCC_CFG_AHB_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_PIMEM_AHB_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_PIMEM_AXI_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_SYS_NOC_GC_AXI_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);

  
  /* Enable the necessary voteable APSS and BIMC related clocks */
  mask =
    HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, IMEM_AXI_CLK_ENA) | 
    HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, CPUSS_GNOC_CLK_ENA) | 
    HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, CPUSS_AHB_CLK_ENA) |
    HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, BIMC_CPUSS_AXI_CLK_ENA) |
    HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, SYS_NOC_CPUSS_AHB_CLK_ENA) |
    HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, MSG_RAM_AHB_CLK_ENA);

  HWIO_OUTM(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, mask, mask);

  HWIO_OUTF(GCC_MM_NRT_GDSCR, SW_COLLAPSE, 0);
  while( HWIO_INF(GCC_MM_NRT_GDSCR, PWR_ON) == 0);

  HWIO_OUTF(GCC_MM_RT_GDSCR, SW_COLLAPSE, 0);
  while( HWIO_INF(GCC_MM_RT_GDSCR, PWR_ON) == 0);

  ClockSDI_ToggleClock(HWIO_GCC_DDRSS_CFG_AHB_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_DDR_DIM_CFG_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_DDR_DIM_SLEEP_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);

  /* Enable all possible BIMC and DDR clocks */
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_MMNOC_SF_QX_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_MMNOC_HF_QX_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
//  ClockSDI_ToggleClock(HWIO_GCC_BIMC_CPUSS_AXI_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE); vote-able clock
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_XO_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_CFG_AHB_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_SLEEP_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_SYSNOC_AXI_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_SYSNOC_M_AXI_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_DTTS_XO_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_MSS_Q6_BIMC_AXI_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_MSS_Q6_BIMC_AXI_PIPE_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_GPU_AXI_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_TCU_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_MSS_Q6_AXI_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);

  ClockSDI_ToggleClock(HWIO_GCC_SNOC_QOSGEN_EXTREF_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  //ClockSDI_ToggleClock(HWIO_GCC_MM_SNOC_QOSGEN_EXTREF_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE); 
  ClockSDI_ToggleClock(HWIO_GCC_BIMC_DDR_CPLL0_CBCR_ADDR, CLK_SDI_TOGGLE_ENABLE);
  
  

  return TRUE;
}


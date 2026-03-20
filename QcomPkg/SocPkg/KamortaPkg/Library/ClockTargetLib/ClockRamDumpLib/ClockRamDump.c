/**
==============================================================================
  @file ClockRamDump.c

  Clock functions for the XBL RAM Dump image, which primarily supports a 
  video splash screen.

==============================================================================

                             Edit History


when      who           what, where, why
--------  ------------  ------------------------------------------------------
06/07/16  bc            Initial MSM8998 revision, new file

==============================================================================
            Copyright (c) 2016-2019 QUALCOMM Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR
==============================================================================
*/


/*==========================================================================

                               INCLUDE FILES

===========================================================================*/
#include "HALclkHWIO.h"
#include "ClockDriver.h"
#include "ClockBSP.h"
#include <string.h>
#include "busywait.h"
#include "HALclkPLLSettings.h"
#include "ClockDFS.h"

/*=========================================================================
                       MACRO DEFINITIONS
==========================================================================*/
#define DIV(div) ((int)2*div)
#define ARRAY_LEN(a) (sizeof(a)/sizeof(a[0]))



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



/*=========================================================================
      Data
==========================================================================*/

extern ClockBSPType ClockBSP;

/*=========================================================================
      Function Prototypes
==========================================================================*/
  


/*===========================================================================
                      FUNCTION DECLARATIONS
===========================================================================*/


void Clock_DFSDisplaySwitchFunc(uint64 nDFSCtrlAddr, uint32 nReqPerfLevel)
{
  uint32 nDFSCtrlVal;
  uint32 nCurPerfLevel = (inp32(nDFSCtrlAddr)>>HWIO_GCC_SYS_NOC_DFS_CTRL_PERF_STATE_SHFT)&0xF;

  /* 1. If requested PerfLevel is equivalent to Current PerfLevel return */
  if(nCurPerfLevel == nReqPerfLevel) return;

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

  return;

}


/*!

  This function initializes the MMSS clock sources.

  @dependencies
  None.

*/
static int Clock_RD_InitSources( void )
{
  static byte source_init_complete = FALSE;
  int i;

  /*
  * Below List of gcc-clocks and power domains are used by ramdump/splash screen driver.
  * Refer BOOT.XF.4.0/QcomPkg/Library/MDPLib/MDSSPlatform_5xx.h file and contact Display team
  *
  * 1. gcc_disp_ahb_clk
  * 2. gcc_disp_hf_axi_clk
  *
  * 1. mdss_core_gdsc 
  */

  if( source_init_complete == FALSE)
  {
    HWIO_OUTF(DISP_CC_MDSS_CORE_GDSCR, SW_COLLAPSE, 0);
	/*Making the cdiv zero to keep disp_cc_mdss_byte0_intf_clk at same frequency as 
	disp_cc_mdss_byte0_clk according to display team request.*/
	HWIO_OUTF(DISP_CC_MDSS_BYTE0_DIV_CDIVR, CLK_DIV, 0);
    /*Display throttle clock is a vote-able clock, hence Enabling it here*/
    HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1, DISP_THROTTLE_CORE_CLK_ENA, 1);
    HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, DISP_GPLL0_DIV_CLK_SRC_ENA, 1);

    /* Be sure that DISP_CC is available */
    Clock_DFSDisplaySwitchFunc(HWIO_ADDR(GCC_MMRT_DFS_CTRL), 3);
    Clock_DFSDisplaySwitchFunc(HWIO_ADDR(GCC_MMNRT_DFS_CTRL), 3);

    Clock_ToggleClock(HWIO_ADDR(GCC_DISP_AHB_CBCR), CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_ADDR(GCC_DISP_HF_AXI_CBCR), CLK_TOGGLE_ENABLE);

    Clock_ToggleClock(HWIO_ADDR(GCC_MMSS_AT_CBCR), CLK_TOGGLE_ENABLE);

    for (i = 0; i < ClockBSP.nNumSources; i++)
    {
      if( Clock_EnableSource(ClockBSP.aSources[i]) != TRUE) return FALSE;
    }

    source_init_complete = TRUE;
  }
  return TRUE;
}

/* FUNCTION: Clock_RD_GetClockID
 *   Input Parameter: char *sClockName -- clock name to return the ID
 *   Return Value : 
 *     Success : A clock ID in the range 0 .. number_of_clocks
 *     Failure : -1
 */
int     Clock_RD_GetClockID( const char *sClockName)
{
  int i;

  if( sClockName == NULL) return -1;

  for (i = 0; i < ClockBSP.nNumClocks; i++)
  {
    if(!strcmp(sClockName, ClockBSP.aClocks[i].szName))
    {
      return i;
    }
  }
  return -1;
};


/* FUNCTION: Clock_RD_EnableClock
 *   Input Parameter: int nClockID -- Use GetClockID() to return this for the clock in question 
 *   Return Value : TRUE=Success, FALSE=Failure or bad parameter
 * 
 * This assumes a standard CBCR (non-votable) with CLK_EN in bit 0 */
boolean Clock_RD_EnableClock( int nClockID )
{
  uintnt nCBCRAddr;

  if( nClockID < 0 || nClockID >= ClockBSP.nNumClocks) return FALSE;

  Clock_RD_InitSources();
  nCBCRAddr = ClockBSP.aClocks[nClockID].HALClock.mRegisters.nBranchAddr;
  return Clock_ToggleClock(nCBCRAddr, CLK_TOGGLE_ENABLE);
}


/* FUNCTION: Clock_RD_DisableClock
 *   Input Parameter: int nClockID -- Use GetClockID() to return this for the clock in question 
 *   Return Value : TRUE=Success, FALSE=Failure or bad parameter
 * 
 * This assumes a standard CBCR (non-votable) with CLK_EN in bit 0 */
boolean Clock_RD_DisableClock( int nClockID )
{
  uintnt nCBCRAddr;

  if( nClockID < 0 || nClockID >= ClockBSP.nNumClocks) return FALSE;

  nCBCRAddr = ClockBSP.aClocks[nClockID].HALClock.mRegisters.nBranchAddr;
  return Clock_ToggleClock(nCBCRAddr, CLK_TOGGLE_DISABLE);
}


/* FUNCTION: Clock_RD_IsClockEnabled
 *   Input Parameter: int nClockID -- Use GetClockID() to return this for the clock in question 
 *   Return Value : TRUE=clock is enabled, FALSE=clock is disable
 *
 * Note: This only tells you the state of the control.  After you enable a clock, it takes
 * a few cycles for it to turn on which will be indicated by IsClockOn().  If something
 * goes wrong with a clock enable, then it could be Enabled but not On, or Disabled but not Off.
 *
 * This assumes a standard CBCR (non-votable) with CLK_EN in bit 0 */
boolean Clock_RD_IsClockEnabled( int nClockID )
{
  uintnt nCBCRAddr;

  if( nClockID < 0 || nClockID >= ClockBSP.nNumClocks) return FALSE;

  nCBCRAddr = ClockBSP.aClocks[nClockID].HALClock.mRegisters.nBranchAddr;
  return (inp32(nCBCRAddr) & 0x1);
}


/* FUNCTION: Clock_RD_IsClockOn
 *   Input Parameter: int nClockID -- Use GetClockID() to return this for the clock in question 
 *   Return Value : TRUE=clock is on, FALSE=clock is off
 * 
 * This assumes a standard CBCR (non-votable) with CLK_OFF in bit 31 */
boolean Clock_RD_IsClockOn( int nClockID )
{
  uintnt nCBCRAddr;

  if( nClockID < 0 || nClockID >= ClockBSP.nNumClocks) return FALSE;

  nCBCRAddr = ClockBSP.aClocks[nClockID].HALClock.mRegisters.nBranchAddr;
  return (inp32(nCBCRAddr)>>31) == 0;
}

/* FUNCTION: Clock_RD_SetClockFreqKHz
 *   Input Parameter: nClockID -- Use GetClockID() to return this for the clock in question 
 *   Input Parameter: nFreqKHz -- The frequency to use.  If this frequency is either
 *     0 or 19200, CXO will be used.  Otherwise, the one frequency in the table is used.
 *   Return Value : TRUE=Success, FALSE=Failed
 *
 * This assumes a standard CBCR (non-votable) with CLK_OFF in bit 31 */
boolean Clock_RD_SetClockFreqKHz( int nClockID, uint32 nFreqKHz )
{
  ClockDomainNodeType *pDomain;

  /* One time initialize the MMSS PLLs */
  Clock_RD_InitSources();

  if( nClockID < 0 || nClockID >= ClockBSP.nNumClocks) return FALSE;

  pDomain = ClockBSP.aClocks[nClockID].pDomain;
  return Clock_SetDomainFreq(pDomain, nFreqKHz);
}


/* FUNCTION: Clock_RD_SelectExternalSource
 *   Input Parameter: nClockID -- Use GetClockID() to return this for the clock in question 
 *   Input Parameter: nSource, nDivider, nM, nN, nD : This gives the client the ability 
 *    to choose their external source with a divider, similar to the DDIClock function.
 *
 *   Return Value : TRUE=Success, FALSE=Failed
 */
boolean Clock_RD_SelectExternalSource( int nClockID, uint32 nFreqHz, uint32 nSource, uint32  nDivider,
                                       uint32  nM,  uint32  nN,  uint32  n2D)
{
  HAL_clk_ClockMuxConfigType muxConfig = {0};
  ClockDomainNodeType *pDomain;

  Clock_RD_InitSources();

  if( nClockID < 0 || nClockID >= ClockBSP.nNumClocks) return FALSE;

  pDomain = ClockBSP.aClocks[nClockID].pDomain;

  muxConfig.nMuxSel = nSource;
  muxConfig.nDiv2x  = nDivider;
  muxConfig.nM      = nM;
  muxConfig.nN      = nN;

  return Clock_ConfigMux(&pDomain->HALDomain, &muxConfig);
}


/* FUNCTION: Clock_RD_GetClockPowerDomainID
 *   Input Parameter: char *sClockName -- clock domain to return the ID
 *   Return Value : 
 *     Success : A clock ID in the range 0x1000 .. 0x1000+number_of_domains
 *     Failure : -1
 *   The Domain IDs are offset by DOMAIN_OFFSET (0x1000) to keep these distinct
 *   from the clock IDs which start at 0.
 */
int     Clock_RD_GetClockPowerDomainID( const char *sClockDomain )
{
  int i;

  if( sClockDomain == NULL) return -1;

  for (i = 0; i < ClockBSP.nNumPowerDomains; i++)
  {
    if (!strcmp(sClockDomain, ClockBSP.aPowerDomains[i].szName))
    {
      return i;
    }
  }
  return -1;
};


/* FUNCTION: Clock_RD_EnableClockPowerDomain
 *   Input Parameter: int nClockDomainID -- Use GetClockPowerDomainID() to get a valid ID
 *   Return Value : TRUE=Success, FALSE=Failed
 */
boolean Clock_RD_EnableClockPowerDomain( int nClockDomainID )
{
  int i = nClockDomainID;
  uintnt nGDSCRAddr;
  int loops = 200;

  if( i < 0 || i >= ClockBSP.nNumPowerDomains) return FALSE;

  nGDSCRAddr = ClockBSP.aPowerDomains[i].HALPowerDomain.nGDSCRAddr;
  outp32(nGDSCRAddr, inp32(nGDSCRAddr) & ~0x1);

  while( (loops > 0) &&  ((inp32(nGDSCRAddr) >> 31) == 0)) {
    loops--;
    busywait(1);
  }
  return (loops != 0);
}


/* FUNCTION: Clock_RD_DisableClockPowerDomain
 *   Input Parameter: int nClockDomainID -- Use GetClockPowerDomainID() to get a valid ID
 *   Return Value : TRUE=Success, FALSE=Failed
 */
boolean Clock_RD_DisableClockPowerDomain( int nClockDomainID )
{
  int i = nClockDomainID;
  uintnt nGDSCRAddr;

  if( i < 0 || i >= ClockBSP.nNumPowerDomains) return FALSE;

  nGDSCRAddr = ClockBSP.aPowerDomains[i].HALPowerDomain.nGDSCRAddr;
  outp32(nGDSCRAddr, inp32(nGDSCRAddr) | 0x1);

  return TRUE;
}

// #define CLK_RD_UNIT_TEST
#ifdef CLK_RD_UNIT_TEST
/* I expect some fails here.  External sources will not be configured
 * during this test */
volatile int Clock_RD_successes = 0;
volatile int Clock_RD_fails = 0;

void Clock_RD_Test(void)
{
  int i, id;
  boolean result;

  /* gcc_disp_xo_clk is necessary for MDP GDSCR to enable */
  result = Clock_RD_EnableClock( Clock_RD_GetClockID("gcc_disp_xo_clk") );
  /* Enable the Power Domains */
  for(i = 0; i< ARRAY_LEN(Clock_RD_MMSS_Domains); i++)
  {
    id = Clock_RD_GetClockPowerDomainID( Clock_RD_MMSS_Domains[i].sDomainName );
    result = Clock_RD_EnableClockPowerDomain( id );
    if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    //boolean Clock_RD_DisableClockPowerDomain( int nClockDomainID )
  }

  /* Test the Clock APIs */
  for(i = 0; i< ARRAY_LEN(Clock_RD_MMSS_ClockCfg); i++)
  {
    id = Clock_RD_GetClockID(Clock_RD_MMSS_ClockCfg[i].sClockName);
    if(id >= 0) { Clock_RD_successes++; } else { Clock_RD_fails++; };

    result = Clock_RD_IsClockEnabled( id );
    if(result == FALSE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    result = Clock_RD_IsClockOn( id );
    if(result == FALSE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    result = Clock_RD_EnableClock( id );
    if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    result = Clock_RD_IsClockEnabled( id );
    if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    result = Clock_RD_IsClockOn( id );
    if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    result = Clock_RD_DisableClock( id );
    if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    result = Clock_RD_IsClockEnabled( id );
    if(result == FALSE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    result = Clock_RD_IsClockOn( id );
    if(result == FALSE) { Clock_RD_successes++; } else { Clock_RD_fails++; };

    result = Clock_RD_EnableClock( id );
    if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };

    /* There is only one config, so you can give three things here.
     * 19200 (CXO) or 0 (also CXO) and anything else, which will select whatever 
     * it has in the table.  If the table lists CXO, you get CXO anyway. */
    if(Clock_RD_MMSS_ClockCfg[id].sMuxCfg.eSource != SRC_EXT1)
    {
      result = Clock_RD_SetClockFreqKHz(id, 100000); 
      if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    }
   
  }

  // Unit testing ext clock sources is problematic because the DSI PLLs and such
  // are the property of the DSI driver and PHY and I cannot turn them on.
  {
    const char *ext_clocks[] =
    {
       "disp_cc_mdss_pclk0_clk", 
       "disp_cc_mdss_byte0_clk", 
       "disp_cc_mdss_byte0_intf_clk", 
       "disp_cc_mdss_pclk1_clk", 
       "disp_cc_mdss_byte1_clk", 
       "disp_cc_mdss_byte1_intf_clk", 
    };

    for(i = 0; i< ARRAY_LEN(ext_clocks); i++)
    {
      /* This will set 19.2 MHz */
      id = Clock_RD_GetClockID(ext_clocks[i]);
      result = Clock_RD_SelectExternalSource( id, 0, 0, 2, 0, 0, 0 );
      if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };
    }
  }

  // Try source 1.  This will fail.
  id = Clock_RD_GetClockID( "disp_cc_mdss_byte0_intf_clk" );
  result = Clock_RD_SelectExternalSource( id, 0, 1, 2, 0, 0, 0 );
  if(result == TRUE) { Clock_RD_successes++; } else { Clock_RD_fails++; };

}
#endif


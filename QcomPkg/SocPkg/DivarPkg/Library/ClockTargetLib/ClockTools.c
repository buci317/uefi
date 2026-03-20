/**
==============================================================================

  @file ClockTools.c

  This file provides clock initialization for starting SDCC clocks at boot.

  Copyright (c) 2016-2018 QUALCOMM Technologies, Inc.  All Rights Reserved.  
  QUALCOMM Proprietary and Confidential.

==============================================================================


==============================================================================

                            EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/ClockTargetLib/ClockTools.c#2 $

  when      who     what, where, why
  --------  ------  ------------------------------------------------------
  02/08/17  vphan   Support QUP V3 clock set frequency
  11/11/16  vphan   Initial SDM845 revision, branched from MSM8998.

==============================================================================
*/

/*=========================================================================
      Include Files
==========================================================================*/
#include "HALclkHWIO.h"
#include "ClockBSP.h"
#include "ClockBSPExtern.h"
#include "ClockDriver.h"

/*=========================================================================
      Data
==========================================================================*/

struct Clock_QUPClock
{
  ClockDomainNodeType *pDomain;
  uint32 nCBCRReg;
};

const struct Clock_QUPClock Clock_QUPClocks[CLK_QUPV3_NUM_CLKS] = 
{
  { 0 },
  { &ClockDomain_GCC_GCCQUPV3WRAP0S0, HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1, QUPV3_WRAP0_S0_CLK_ENA) },
  { &ClockDomain_GCC_GCCQUPV3WRAP0S1, HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1, QUPV3_WRAP0_S1_CLK_ENA) },
  { &ClockDomain_GCC_GCCQUPV3WRAP0S2, HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1, QUPV3_WRAP0_S2_CLK_ENA) },
  { &ClockDomain_GCC_GCCQUPV3WRAP0S3, HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1, QUPV3_WRAP0_S3_CLK_ENA) },
  { &ClockDomain_GCC_GCCQUPV3WRAP0S4, HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1, QUPV3_WRAP0_S4_CLK_ENA) },
  { &ClockDomain_GCC_GCCQUPV3WRAP0S5, HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1, QUPV3_WRAP0_S5_CLK_ENA) },
  { 0 },
  { 0 },
  { 0 },
  { 0 },
  { 0 },
  { 0 },
  { 0 },
  { 0 },
};

struct Clock_SDCCClock
{
  ClockDomainNodeType *pDomain;
  uint32 nApps;
  uint32 nAHB;
};

const struct Clock_SDCCClock Clock_SDCCClocks[CLK_SDC_NUM_CLKS] = 
{ 
  { 0 },
  { &ClockDomain_GCC_GCCSDCC1APPS, HWIO_ADDR(GCC_SDCC1_APPS_CBCR), HWIO_ADDR(GCC_SDCC1_AHB_CBCR) },
  { &ClockDomain_GCC_GCCSDCC2APPS, HWIO_ADDR(GCC_SDCC2_APPS_CBCR), HWIO_ADDR(GCC_SDCC2_AHB_CBCR) },
};


const uint32 Clock_SDCLegacyMapping[CLOCK_BOOT_PERF_NUM] =
{
  0,       /* PERF NONE           */
  400,     /* MIN     - 400KHz    */
  25000,   /* NOMINAL - 25MHz     */
  50000,   /* MAX     - 50MHz     */
  25000    /* DEFAULT - 25MHz     */
};


void Clock_SetVotableClock( uintnt nVoteRegs, uintnt nField, boolean bEnable )
{
  uintnt nRegVal = inp32( nVoteRegs );

  if ( bEnable )
  {
    nRegVal |= nField;
  }
  else
  {
    nRegVal &= ~(nField);
  }
  outp32 ( nVoteRegs, nRegVal );
}

/* ============================================================================
**  Function : Clock_SetQUPV3Frequency
** ============================================================================
*/
/*!
    Set QUP V3 clock frequency.

    @param 
      eClock   - QUPV3 index 
      nFreqHz  - Clock frequency in Hz

    @return
    TRUE -- Set frequency success
    FALSE -- Set frequency failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_SetQUPV3Frequency(ClockQUPV3Type eClock, uint32 nFreqHz)
{
  const struct Clock_QUPClock *pQUP;
  uint32 nFreqKHz = nFreqHz / 1000;
  
  if (eClock >= CLK_QUPV3_NUM_CLKS)
  {
    return FALSE;
  }

  pQUP = &Clock_QUPClocks[eClock];
  if (!pQUP->pDomain)
  {
    return FALSE;
  }

  if (!Clock_SetDomainFreq(pQUP->pDomain, nFreqKHz))
  {
    return FALSE;
  }

  Clock_SetVotableClock(HWIO_ADDR(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1), pQUP->nCBCRReg, TRUE);
  return TRUE;
}

/* ============================================================================
**  Function : Clock_DisableQUPV3Clock
** ============================================================================
*/
/*!
    Disable QUP V3 clock.

    @param 
      eClock   - QUPV3 index 

    @return
      TRUE -- Disable success
      FALSE -- Disable failed.

    @dependencies
      None.

    @sa None
*/
boolean Clock_DisableQUPV3Clock(ClockQUPV3Type eClock)
{

  /* Check for valid support QUPV3 clocks */
  if ( (eClock >= CLK_QUPV3_NUM_CLKS) || (Clock_QUPClocks[eClock].nCBCRReg == 0) )
  {
    return FALSE;
  }

  Clock_SetVotableClock ( HWIO_ADDR(GCC_APCS_CLOCK_BRANCH_ENA_VOTE_1), Clock_QUPClocks[eClock].nCBCRReg, FALSE );
  return TRUE;
}

/* ============================================================================
**  Function : Clock_SetSDCClockFrequencyExt
** ============================================================================
*/
/*!
    Configure SDC clock to a specific perf level.

    @param eClockPerfLevel   -  [IN] Clock frequency level
           eClock            -  [IN] SDC clock to configure
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
uint32 Clock_SetSDCClockFrequencyExt
(
  uint32 nFreqKHz,
  ClockSDCType eClock
)
{
  const struct Clock_SDCCClock *pSDCC;

  if (eClock >= CLK_SDC_NUM_CLKS)
  {
    return FALSE;
  }

  pSDCC = &Clock_SDCCClocks[eClock];
  if (!pSDCC->pDomain)
  {
    return FALSE;
  }

  if (!Clock_SetDomainFreq(pSDCC->pDomain, nFreqKHz))
  {
    return FALSE;
  }

  /*
  NOC clocks that are required to be ON to access SDCC1 from Apps
  * gcc_sys_noc_axi_clk - POR-ON
  * gcc_sys_noc_ahb_cfg_clk - POR-ON
  * gcc_cfg_noc_ahb_clk - POR-ON
  * gcc_cfg_noc_west_ahb_clk - POR-ON
  * gcc_cnoc_periph_west_clk - POR-ON
  * gcc_snoc_periph_west_clk (for SDC1 master) - POR-ON

  NOC clocks that are required to be ON to access SDCC2 from Apps
  * gcc_sys_noc_axi_clk - POR-ON
  * gcc_sys_noc_ahb_cfg_clk - POR-ON
  * gcc_cfg_noc_ahb_clk - POR-ON
  * gcc_cnoc_periph_clk - POR-ON
  * gcc_snoc_periph_clk (for SDC2 master) - POR-ON
  */

  if (!Clock_ToggleClock(pSDCC->nApps, CLK_TOGGLE_ENABLE) ||
      !Clock_ToggleClock(pSDCC->nAHB, CLK_TOGGLE_ENABLE))
  {
    return FALSE;
  }

  return TRUE;
}


/* ============================================================================
**  Function : Clock_SetSDCClockFrequency
** ============================================================================
*/
/*!
    Configure SDC clock to a specific perf level.

    @param eClockPerfLevel   -  [IN] SDC Clock perf level
           eClock            -  [IN] SDC clock to configure
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_SetSDCClockFrequency
(
  ClockBootPerfLevelType ePerfLevel,
  ClockSDCType eClock
)
{
  if(ePerfLevel >= CLOCK_BOOT_PERF_NUM) return FALSE;
 
  return Clock_SetSDCClockFrequencyExt( Clock_SDCLegacyMapping[ePerfLevel], eClock);

} /* END Clock_SetSDCClockFrequency */


/* ========================================================================
**  Function : Clock_ReplaceUSBBootClockEnable
** ======================================================================*/
/*
    Description: The register GCC_USB_BOOT_CLOCK_CTL turns on all the clocks
    necessary to access USB from the APPS.  This function must be ported
    on every new MSM.  It replaces that single register with all the clock
    enables that it replaced.  This allows for fine grained control of these
    clocks on an individual basis.

    @param None
    @return None

    @dependencies
    None.

    @sa None
*/
void Clock_ReplaceUSBBootClockEnable()
{

  /*
  * List of clocks that are enabled by CLK_ENABLE bit of GCC_USB_BOOT_CLOCK_CTL
  * -OFF indicates POR OFF, so turning them ON, before clearing the CLK_ENABLE of GCC_USB_BOOT_CLOCK_CTL
  * gcc_sys_noc_axi_clk
  * gcc_sys_noc_ahb_cfg_clk
  * gcc_sys_noc_monaq_sf_axi_clk
  * gcc_snoc_periph_clk
  * gcc_sys_noc_compute_sf_axi_clk
  * gcc_snoc_periph_west_clk
  * gcc_sys_noc_lpass_axi_clk
  * gcc_sys_noc_ipa_clk
  * gcc_sys_noc_usb3_prim_axi_clk
  * gcc_cfg_noc_ahb_clk
  * gcc_cfg_noc_usb3_prim_axi_clk           -OFF
  * gcc_cnoc_periph_west_clk
  * gcc_usb30_prim_master_clk               -OFF
  * gcc_usb30_prim_sleep_clk                -OFF
  * gcc_usb30_prim_mock_utmi_clk            -OFF
  * gcc_usb3_prim_phy_com_aux_clk           -OFF
  * gcc_usb3_prim_phy_pipe_clk              -OFF
  * gcc_ahb2phy_csi_clk                     -OFF
  * gcc_ahb2phy_usb_clk                     -OFF
  * gcc_mss_mfab_axis_clk                   -OFF
  * gcc_mss_q6_msmpu_cfg_ahb_clk
  */

  if ( HWIO_INF(GCC_USB_BOOT_CLOCK_CTL, CLK_ENABLE) != 0 )
  {
    Clock_ToggleClock(HWIO_GCC_CFG_NOC_USB3_PRIM_AXI_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_USB30_PRIM_MASTER_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_USB30_PRIM_SLEEP_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_USB30_PRIM_MOCK_UTMI_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_USB3_PRIM_PHY_COM_AUX_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    
    /* Don't poll this clock since it sources from PHY which may not be out of reset yet */
    HWIO_OUTF(GCC_USB3_PRIM_PHY_PIPE_CBCR, CLK_ENABLE, CLK_TOGGLE_ENABLE);
    
    Clock_ToggleClock(HWIO_GCC_AHB2PHY_CSI_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_AHB2PHY_USB_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_MSS_MFAB_AXIS_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    
    /* Now disable the master boot control, allowing each of those above to replace */
    HWIO_OUTF(GCC_USB_BOOT_CLOCK_CTL, CLK_ENABLE, 0);
  }
}


/* ========================================================================
**  Function : Clock_ReplaceUFSBootClockEnable
** ======================================================================*/
/*
    Description: The register GCC_UFS_PHY_BOOT_CLOCK_CTL turns on all the clocks
    necessary to access UFS from the APPS.  This function must be ported
    on every new MSM.  It replaces that single register with all the clock
    enables that it replaced.  This allows for fine grained control of these
    clocks on an individual basis.

    @param None
    @return None

    @dependencies
    None.

    @sa None
*/
void Clock_ReplaceUFSBootClockEnable()
{

  /*
  * List of clocks that are enabled by CLK_ENABLE bit of GCC_UFS_PHY_BOOT_CLOCK_CTL
  * -OFF indicates POR OFF, so turning them ON, before clearing the CLK_ENABLE of GCC_UFS_PHY_BOOT_CLOCK_CTL
  * gcc_sys_noc_axi_clk
  * gcc_sys_noc_monaq_clk
  * gcc_sys_noc_east_axi_clk
  * gcc_sys_noc_west_axi_clk
  * gcc_sys_noc_ufs_phy_axi_clk        - OFF
  * gcc_qupv3_wrap_0_m_ahb_clk         - OFF
  * gcc_qupv3_wrap_1_m_ahb_clk         - OFF
  * gcc_ufs_phy_axi_clk                - OFF
  * gcc_ufs_phy_ahb_clk                - OFF
  * gcc_ufs_phy_tx_symbol_0_clk        - OFF
  * gcc_ufs_phy_rx_symbol_0_clk        - OFF
  * gcc_ufs_phy_axi_clk_src
  * gcc_ufs_phy_unipro_core_clk        - OFF
  * gcc_ufs_phy_ice_core_clk           - OFF
  * gcc_ufs_phy_phy_aux_clk            - OFF
  */

  if ( HWIO_INF(GCC_UFS_PHY_BOOT_CLOCK_CTL, CLK_ENABLE) != 0 )
  { 
    Clock_ToggleClock(HWIO_GCC_SYS_NOC_UFS_PHY_AXI_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_QUPV3_WRAP_0_M_AHB_CBCR_ADDR, CLK_TOGGLE_ENABLE);
   // Clock_ToggleClock(HWIO_GCC_QUPV3_WRAP_1_M_AHB_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_UFS_PHY_AXI_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_UFS_PHY_AHB_CBCR_ADDR, CLK_TOGGLE_ENABLE);

    /* External sources driving the clocks, so don't poll for the CLK_OFF bit */
    HWIO_OUTF(GCC_UFS_PHY_TX_SYMBOL_0_CBCR, CLK_ENABLE, 1);
    HWIO_OUTF(GCC_UFS_PHY_RX_SYMBOL_0_CBCR, CLK_ENABLE, 1);
	HWIO_OUTF(GCC_UFS_PHY_RX_SYMBOL_1_CBCR, CLK_ENABLE, 1);	

    Clock_ToggleClock(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_ADDR, CLK_TOGGLE_ENABLE);
    Clock_ToggleClock(HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_ADDR, CLK_TOGGLE_ENABLE);

    /* Now disable the master boot control, allowing each of those above to replace */
    HWIO_OUTF(GCC_UFS_PHY_BOOT_CLOCK_CTL, CLK_ENABLE, 0);
  }
}


/* ============================================================================
**  Function : Clock_EnableUSB
** ============================================================================
*/
/*!
  Enable/Disable USB clocks.
*/
static boolean Clock_EnableUSB (boolean bEnable)
{
  Clock_CBCRtoggleType eToggle = bEnable ? CLK_TOGGLE_ENABLE : CLK_TOGGLE_DISABLE;

  /*
  * NoC Clocks that are required to be ON to access card from Apps
  * gcc_sys_noc_axi_clk- POR-ON
  * gcc_sys_noc_ahb_cfg_clk- POR-ON
  * gcc_cfg_noc_ahb_clk- POR-ON
  * gcc_cfg_noc_usb3_prim_axi_clk -- OFF
  * gcc_cfg_noc_west_ahb_clk (for USB PHY also)- POR-ON
  * gcc_sys_noc_usb3_prim_axi_clk (For USB master)- POR-ON
  */

  /* Don't poll this clock since it sources from PHY which may not be out of reset yet */
  HWIO_OUTF(GCC_USB3_PRIM_PHY_PIPE_CBCR, CLK_ENABLE, bEnable);

  if( !Clock_ToggleClock(HWIO_GCC_CFG_NOC_USB3_PRIM_AXI_CBCR_ADDR, eToggle)) return FALSE;
  if( !Clock_ToggleClock(HWIO_GCC_USB30_PRIM_MASTER_CBCR_ADDR, eToggle)) return FALSE;
  if( !Clock_ToggleClock(HWIO_GCC_USB30_PRIM_MOCK_UTMI_CBCR_ADDR, eToggle)) return FALSE;
  if( !Clock_ToggleClock(HWIO_GCC_USB30_PRIM_SLEEP_CBCR_ADDR, eToggle)) return FALSE;
  if( !Clock_ToggleClock(HWIO_GCC_USB3_PRIM_PHY_COM_AUX_CBCR_ADDR, eToggle)) return FALSE;
  if( !Clock_ToggleClock(HWIO_GCC_AHB2PHY_USB_CBCR_ADDR, eToggle)) return FALSE;

  return TRUE;
}

/* ============================================================================
**  Function : Clock_InitUSB
** ============================================================================
*/
/*!
    Configure USB clocks.

    @param None.
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_InitUSB(void)
{
  if (!Clock_SetDomainFreq(&ClockDomain_GCC_GCCUSB30PRIMMASTER, 200000))
  {
    return FALSE;
  }
  //if (!Clock_SetDomainFreq(&ClockDomain_GCC_GCCUSB30PRIMMOCKUTMI, 60000))
 // {
 //   return FALSE;
//  }

  return Clock_EnableUSB(TRUE);

} /* END Clock_InitUSB */


/* ============================================================================
**  Function : Clock_USB30_PipeClkSrcSel
** ============================================================================
*/
/*!
    Select USB3 PIPE clock source.

    @param eSrc -  [IN] Clock source choice for the USB3.0 PHY
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.
    @dependencies  None.
    @sa None
*/
boolean Clock_USB30_PipeClkSrcSel(ClockUSB30PipeClkSrcType eSrc)
{
  boolean Success = FALSE;
  if(eSrc < CLOCK_USB30_SRC_INVALID)
  {
    HWIO_OUTF( GCC_USB3_PRIM_PHY_PIPE_MUXR, MUX_SEL, eSrc); 
    Success = TRUE;
  }
  return TRUE;
}  /* END Clock_USB30_PipeClkSrcSel */


/* ============================================================================
**  Function : Clock_Usb30EnableSWCollapse
** ============================================================================
*/
/*!
    Enable SW Collapse for USB30

    @param Enable/Disable.
    @return
    TRUE always

    @dependencies
    None.

    @sa None
   */
boolean Clock_Usb30EnableSWCollapse(boolean enable)
{
  /* Enable/Disable SW PowerCollapse for USB30 */
  HWIO_OUTF(GCC_USB30_PRIM_GDSCR, SW_COLLAPSE, enable ? 1:0 );
  return TRUE;
}


/* ============================================================================
**  Function : Clock_Usb30GetSWCollapse
** ============================================================================
*/
/*!
    Returns the status of SW Collapse for USB30

    @param None
    @return
    TRUE if enabled
    FALSE if disabled

    @dependencies
    None.

    @sa None
*/
boolean Clock_Usb30GetSWCollapse(void)
{
  uint8 sw_collapse = HWIO_INF(GCC_USB30_PRIM_GDSCR, SW_COLLAPSE);
  return (sw_collapse ? TRUE : FALSE);
}


/* ============================================================================
**  Function : Clock_DisableUSB
** ============================================================================
*/
/*!
    Disable USB clocks.

    @param None.
    @return
    TRUE -- Disable was successful.
    FALSE -- Disable failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_DisableUSB(void)
{
  return Clock_EnableUSB(FALSE);

} /* END Clock_DisableUSB */


/* ========================================================================
**  Function : Clock_UFSInit
** ======================================================================*/
/*!
    Get the requested clock frequency in hertz.

    @param
      ePerfLevel [in]  - Performance level

    @return
      True - Success init UFS clocks

    @dependencies
    None.

    @sa None
*/

boolean Clock_UFSInit( ClockBootPerfLevelType ePerfLevel )  
{
  static ClockBootPerfLevelType eCurrLevel = CLOCK_BOOT_PERF_NONE;
  Clock_CBCRtoggleType enable;
  
   //gcc_ufs_phy_ice_core_clk' is not gated when UFS is in Auto-Hibernate mode. Doc CR QCTDD08282269	
   HWIO_OUTF(GCC_UFS_PHY_ICE_CORE_CBCR,SW_ONLY_EN, 0);

  /* Don't switch performance level if it has been set previously */
  if ( eCurrLevel == ePerfLevel )
  {
    return TRUE;
  }
  eCurrLevel = ePerfLevel;

  if(ePerfLevel >= CLOCK_BOOT_PERF_NUM) return FALSE;

  if ( ePerfLevel == CLOCK_BOOT_PERF_NONE )
  {
    /* Disable UFS clocks before disabling the power domain. */
    enable = CLK_TOGGLE_DISABLE;
  }
  else
  {
    /* Enable UFS clocks after enabling the power domain. */
    enable = CLK_TOGGLE_ENABLE;

    Clock_PowerDomainEnable( HWIO_GCC_UFS_PHY_GDSCR_ADDR ); /* default Powered ON */
  }

  /* 
  * NoC Clocks that are required to be ON to access card from Apps
  * gcc_sys_noc_axi_clk- POR-ON
  * gcc_sys_noc_ahb_cfg_clk- POR-ON
  * gcc_cfg_noc_ahb_clk- POR-ON
  * gcc_sys_noc_ufs_phy_axi_clk (For UFS master)- POR-OFF
  */

  Clock_ToggleClock(HWIO_GCC_SYS_NOC_UFS_PHY_AXI_CBCR_ADDR, enable);
  Clock_ToggleClock(HWIO_GCC_UFS_PHY_AHB_CBCR_ADDR, enable);
  Clock_ToggleClock(HWIO_GCC_UFS_PHY_AXI_CBCR_ADDR, enable);
  Clock_ToggleClock(HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_ADDR, enable);
  Clock_ToggleClock(HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_ADDR, enable);
  Clock_ToggleClock(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_ADDR, enable);

  HWIO_OUTF(GCC_UFS_PHY_TX_SYMBOL_0_CBCR, CLK_ENABLE, enable);
  HWIO_OUTF(GCC_UFS_PHY_RX_SYMBOL_0_CBCR, CLK_ENABLE, enable);
  HWIO_OUTF(GCC_UFS_PHY_RX_SYMBOL_1_CBCR, CLK_ENABLE, enable);	


  if ( ePerfLevel == CLOCK_BOOT_PERF_NONE )
  {
    Clock_PowerDomainDisable( HWIO_GCC_UFS_PHY_GDSCR_ADDR );
  }

  /* Configure UFS clock sources */
  Clock_SetDomainBootFMax(&ClockDomain_GCC_GCCUFSPHYAXI);
  Clock_SetDomainBootFMax(&ClockDomain_GCC_GCCUFSPHYICECORE);
  Clock_SetDomainBootFMax(&ClockDomain_GCC_GCCUFSPHYUNIPROCORE);

  return TRUE;
}


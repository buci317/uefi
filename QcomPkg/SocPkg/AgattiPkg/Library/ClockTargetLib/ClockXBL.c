/**
==============================================================================
  @file ClockXBL.c

  Clock functions for the XBL Loader Clock Driver.

  Copyright (c) 2017,2018 QUALCOMM Technologies, Inc.  All Rights Reserved.  
  QUALCOMM Proprietary and Confidential.

==============================================================================


==============================================================================

                            EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/ClockTargetLib/ClockXBL.c#8 $

  when      who     what, where, why
  --------  ------  ------------------------------------------------------
  10/15/18  avk   Initial Agatti revision, branched from Kona.

==============================================================================
*/


/*==========================================================================

                               INCLUDE FILES

===========================================================================*/
#include "HALclkHWIO.h"
#include "ClockBoot.h"
#include "ClockDriver.h"
#include "ClockBSP.h"
#include "ClockBSPExtern.h"
#include "railway.h"
#include "busywait.h"
#include "ChipInfo.h"
#include "ddr_common.h"

/*=========================================================================
                       MACRO DEFINITIONS
==========================================================================*/
#define CLK_HW_CTL_MASK 0x2
/*=========================================================================
      Data
==========================================================================*/

/* DCD control variables. */
boolean Boot_Clock_DCD = TRUE;

/* List of registers to initialize for DCD setup. */
struct Clock_DCD_rinit
{
  uint64 address;
  uint32 value;
} Clock_DCD_Maxdiv[] =
{

  /* DCD enable registers */
  { HWIO_GCC_SYS_NOC_GC_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_SYS_NOC_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_SYS_NOC_EAST_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_SYS_NOC_MONAQ_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_SYS_NOC_MONAQ_SF_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_SYS_NOC_LPASS_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_SYS_NOC_WEST_DCD_CDIV_DCDR_ADDR , 0x1},
   { HWIO_GCC_CONFIG_NOC_CENTER_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_CONFIG_NOC_WEST_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_CONFIG_NOC_MONAQ_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_CONFIG_NOC_NORTH_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_CONFIG_NOC_EAST_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_MMU_TCU_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_MM_SNOC_RT_QX_DCD_CDIV_DCDR_ADDR , 0x1},
   { HWIO_GCC_MM_SNOC_NRT_QX_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_GPU_BIMC_AXI_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_CPUSS_GNOC_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_IPA_2X_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_MSS_Q6_BIMC_AXI_DCD_CDIV_DCDR_ADDR , 0x1},
  { HWIO_GCC_VIDEO_VENUS_DIV_DCDR_ADDR , 0x1},

};

/* Enable Hardware Control of MEMNOC related clocks Refer HPG */
boolean Boot_Clock_MEMNOC_DCG = TRUE;

uint64 Boot_Clock_MEMNOC_CBCRs[] = 
{
    //HWIO_ADDR(GCC_BIMC_TCU_CBCR), 
     HWIO_ADDR(GCC_MM_SNOC_TBU_RT_CBCR),
    // HWIO_ADDR(GCC_MM_SNOC_RT_QX_CBCR),       //observing DSI driver packet timeout
     HWIO_ADDR(GCC_MM_SNOC_TBU_NRT_CBCR),
    // HWIO_ADDR(GCC_MM_SNOC_NRT_QX_CBCR),      //crashing at 4 seconds not in previous target list
    // HWIO_ADDR(GCC_BIMC_MMNOC_SF_QX_CBCR),    //not enabled in previous targets as well
    // HWIO_ADDR(GCC_BIMC_MMNOC_HF_QX_CBCR),    //not enabled in previous targets as well
    HWIO_ADDR(GCC_BIMC_MSS_Q6_AXI_CBCR),
    HWIO_ADDR(GCC_BIMC_GPU_AXI_CBCR),
    HWIO_ADDR(GCC_BIMC_SYSNOC_AXI_CBCR),
    HWIO_ADDR(GCC_MMU_TCU_CBCR),
    // HWIO_ADDR(GCC_BIMC_SYSNOC_M_AXI_CBCR),  //not enabled in previous targets as well
    HWIO_ADDR(GCC_CPUSS_GNOC_CBCR), 
    HWIO_ADDR(GCC_DCC_AHB_CBCR), 
    HWIO_ADDR(GCC_CPUSS_THROTTLE_CORE_CBCR),
    //HWIO_ADDR(GCC_SDCC1_ICE_CORE_CBCR), //observing SDCC crash 
    // HWIO_ADDR(GCC_GPU_MEMNOC_GFX_CBCR),  //not enabled in previous targets as well
    //HWIO_ADDR(GCC_LPASS_AGGRE_TBU_CBCR), //observing watchdog bite from adsp
    HWIO_ADDR(GCC_DISP_HF_AXI_CBCR),
    HWIO_ADDR(GCC_DISP_THROTTLE_CORE_CBCR),
    HWIO_ADDR(GCC_VIDEO_THROTTLE_CORE_CBCR),
    HWIO_ADDR(GCC_CAM_THROTTLE_RT_CBCR ),
    HWIO_ADDR(GCC_CAM_THROTTLE_NRT_CBCR), 
    HWIO_ADDR(GCC_VDDCX_VS_CBCR), 
    HWIO_ADDR(GCC_VDDMX_VS_CBCR), 
    HWIO_ADDR(GCC_VDDA_VS_CBCR), 
    HWIO_ADDR(GCC_VS_CTRL_CBCR), 	
    HWIO_ADDR(GCC_APC_VS_CBCR),
    HWIO_ADDR(GCC_WCSS_VS_CBCR), 
    HWIO_ADDR(GCC_GPU_THROTTLE_CORE_CBCR),
    HWIO_ADDR(GCC_VIDEO_VCODEC0_SYS_CBCR), 
    HWIO_ADDR(GCC_MSS_NAV_AXI_CBCR),
    // HWIO_ADDR(GCC_MSS_AXIS2_CBCR),  //not enabled in previous targets as well
    //HWIO_ADDR(GCC_MSS_AT_CBCR), /* WA for HW CR 'QCTDD06986085'  */
    HWIO_ADDR(GCC_MSS_Q6_BIMC_AXI_CBCR),
    HWIO_ADDR(GCC_MSS_Q6_BIMC_AXI_PIPE_CBCR),
    //HWIO_ADDR(GCC_MSS_DBG_AT_CBCR),  /*WA for HW CR 'QCTDD07173386'*/
    HWIO_ADDR(GCC_MSS_SNOC_AXI_CBCR),
    HWIO_ADDR(GCC_LPASS_Q6_AXI_CBCR),
    HWIO_ADDR(GCC_LPASS_SWAY_CBCR),
    HWIO_ADDR(GCC_LPASS_CORE_AXI_PIPE_CBCR),
    HWIO_ADDR(GCC_TIC_CFG_AHB_CBCR), 
    HWIO_ADDR(GCC_RPM_TIMER_CBCR),
    HWIO_ADDR(GCC_APSS_QDSS_APB_CBCR),
    HWIO_ADDR(GCC_DDR_DIM_CFG_CBCR),
    HWIO_ADDR(GCC_CPUSS_AHB_CBCR), 
    HWIO_ADDR(GCC_RPM_PROC_HCLK_CBCR),
    HWIO_ADDR(GCC_RPM_BUS_AHB_CBCR),
    HWIO_ADDR(GCC_QDSS_DAP_CBCR),
    HWIO_ADDR(GCC_WCSS_APB_CBCR), 
    HWIO_ADDR(GCC_APB_CBCR),
};

/* ODSC control variables. */
boolean Boot_Clock_ODSC =TRUE;

uint64 Clock_ODSC_Cfg[] = 
{
  HWIO_ADDR(GCC_VIDEO_AHB_CBCR),
  HWIO_ADDR(GCC_CAMERA_AHB_CBCR),
  HWIO_ADDR(GCC_DISP_AHB_CBCR),
  HWIO_ADDR(GCC_QMIP_VIDEO_VCODEC_AHB_CBCR),
  HWIO_ADDR(GCC_QMIP_CAMERA_NRT_AHB_CBCR),
  HWIO_ADDR(GCC_QMIP_DISP_AHB_CBCR),
  HWIO_ADDR(GCC_QMIP_CAMERA_RT_AHB_CBCR),
  HWIO_ADDR(GCC_AHB2PHY_USB_CBCR),
  HWIO_ADDR(GCC_QUPV3_WRAP_0_S_AHB_CBCR),
  HWIO_ADDR(GCC_PDM_AHB_CBCR ),
  HWIO_ADDR(GCC_QMIP_GPU_CFG_AHB_CBCR),
  HWIO_ADDR(GCC_TCSR_AHB_CBCR),
  HWIO_ADDR(GCC_SEC_CTRL_AHB_CBCR),
  HWIO_ADDR(GCC_CE1_AHB_CBCR),
  HWIO_ADDR(GCC_MCCC_CFG_AHB_CBCR),
  HWIO_ADDR(GCC_PKA_AHB_CBCR),
  HWIO_ADDR(GCC_QMIP_CPUSS_CFG_AHB_CBCR),
  HWIO_ADDR(GCC_RBCPR_CX_AHB_CBCR),
  HWIO_ADDR(GCC_RBCPR_MX_AHB_CBCR),
  HWIO_ADDR(GCC_VS_CTRL_AHB_CBCR),
  HWIO_ADDR(GCC_QDSS_CFG_AHB_CBCR),
  //HWIO_ADDR(GCC_IPA_AHB_CBCR),
  //HWIO_ADDR(GCC_BIMC_CFG_AHB_CBCR),
  //HWIO_ADDR(GCC_MSS_CFG_AHB_CBCR),
  //HWIO_ADDR(GCC_SYS_NOC_SF_TCU_CBCR), //Disabled in other targets
  //HWIO_ADDR(GCC_BOOT_ROM_AHB_CBCR),   //Disabled in other targets
  //HWIO_ADDR(GCC_GPU_CFG_AHB_CBCR),   //Disabled in other targets

  
};
/* Variables used while switching the rail corners */

/* aClientRailwayCorner is a two dimensional aaray with 2 clients (BOOT, DDR) as ROWs and 3 Rails (Cx, Mx, APC) as Coloumns 
 *  Used to store the current vote of the clients
 */
railway_corner aClientRailwayCorner[CLOCK_RAIL_CLIENT_NUM][CLOCK_RAIL_NUM] = {
                             /* CLOCK_RAIL_CX,  CLOCK_RAIL_MX,  CLOCK_RAIL_APC */
/* CLOCK_RAIL_CLIENT_BOOT */ { RAILWAY_NOMINAL, RAILWAY_NOMINAL, RAILWAY_NOMINAL },

                             /* CLOCK_RAIL_CX,  CLOCK_RAIL_MX,  CLOCK_RAIL_APC */
/* CLOCK_RAIL_CLIENT_DDR */  { RAILWAY_NOMINAL, RAILWAY_NOMINAL, RAILWAY_NOMINAL }
};

/* aCurrRailwayCorner is used for holding the Current Railway Corner vote.
 * This is the aggregated final vote from different clients' requests for a given Rail
 */
railway_corner aCurrRailwayCorner[CLOCK_RAIL_NUM] = {
  /* CLOCK_RAIL_CX  */ RAILWAY_NOMINAL,
  /* CLOCK_RAIL_MX  */ RAILWAY_NOMINAL,
  /* CLOCK_RAIL_APC */ RAILWAY_NOMINAL
};

boolean bClockRailwayInit = FALSE;

/*=========================================================================
      Function Prototypes
==========================================================================*/

boolean Clock_InitCrypto(ClockBootPerfLevelType eSysPerfLevel);
boolean Clock_InitPLLStatic(void);
extern void Clock_ReplaceUSBBootClockEnable(void);
extern void Clock_ReplaceUFSBootClockEnable(void);
extern boolean Clock_CopyBIMCPlanToRPM( void );
extern uint32 Clock_GetAPSSCL0SpeedKHz(void);
static void Clock_EnableDynClkDivide (void);
static void Clock_EnableODSC(void);
extern void Clock_InitDFSMode(void);
extern boolean Clock_ConfigMAPSS( void );
extern void Clock_XBLConfigInit();
/*===========================================================================
                      FUNCTION DECLARATIONS
===========================================================================*/


/* ============================================================================
**  Function : Clock_MaxRailVote
** ============================================================================
*/
/**
  Return the Max corner vote for a given rail.

  @param eRail [in]         Rail to search for corner vote from all the clients.
  @return - Max Corner Vote

  @dependencies
  None.
*/

railway_corner Clock_MaxRailVote(ClockRailwayType eRail)
{
  ClockRailClient eClient = 0;
  railway_corner rail_max_corner = RAILWAY_NO_REQUEST;

  while( eClient < CLOCK_RAIL_CLIENT_NUM)
  {
    if ( rail_max_corner < aClientRailwayCorner[eClient][eRail] )
    {
      rail_max_corner = aClientRailwayCorner[eClient][eRail];
    }
      eClient++;
  }
  return rail_max_corner;
}

/* ============================================================================
**  Function : Clock_SwitchRail
** ============================================================================
*/
/**
  Switch the given Rail to given corner.

  @param eRail [in]         Rail to be switched.
  @param corner_vote [in]   Railway corner to switch to.
  @param eClient [in]       Requesting Client.
  @return - FALSE on fail, TRUE on success

  @dependencies
  None.
*/

boolean Clock_SwitchRail(ClockRailwayType eRail, railway_corner corner_vote, ClockRailClient eClient)
{
  Clock_RailwayType *pClockRailway = Clock_RailwayConfig();
  railway_corner MaxCornerVote;
  if(eRail >= CLOCK_RAIL_NUM || eClient >= CLOCK_RAIL_CLIENT_NUM)
  {
    return FALSE;
  }

  if( (RAIL_NOT_SUPPORTED_BY_RAILWAY == pClockRailway->nCxRailId) ||
      (RAIL_NOT_SUPPORTED_BY_RAILWAY == pClockRailway->nEBIRailId) )
  {
    return FALSE;
  }
  if(bClockRailwayInit == FALSE) return TRUE;

  aClientRailwayCorner[eClient][eRail] = corner_vote;
  MaxCornerVote = Clock_MaxRailVote(eRail);
  if( aCurrRailwayCorner[eRail] != MaxCornerVote)
  {
    /* Make sure Rails are running at minimum NOM level */
    if( MaxCornerVote < RAILWAY_NOMINAL) MaxCornerVote = RAILWAY_NOMINAL;

    if(eRail == CLOCK_RAIL_CX) railway_corner_vote(pClockRailway->CxVoter, MaxCornerVote);
    if(eRail == CLOCK_RAIL_MX) railway_corner_vote(pClockRailway->EBIVoter, MaxCornerVote);
    if(eRail == CLOCK_RAIL_CX || eRail == CLOCK_RAIL_MX) railway_transition_rails();
    
    /* For APC rail custom API implemented and it is supported for TURBO level only */
    if(eRail == CLOCK_RAIL_APC)
    {
       if(MaxCornerVote == RAILWAY_TURBO)
       {
        //cpr_set_apc0_turbo_olv();
        aCurrRailwayCorner[eRail] = MaxCornerVote;
       }
       return TRUE;
    }
    aCurrRailwayCorner[eRail] = MaxCornerVote;
  }

  return TRUE;
}

static void Clock_EnableBootClocks(void)
{
  ClockBSPType *pBSP = &ClockBSP;
  uintnt nAddr;
  uint32 nMask;
  uint32 i;

  for (i = 0; i < pBSP->nNumPDEnables; i++)
  {
    nAddr = pBSP->aPDEnable[i];
    outpdw(nAddr, inpdw(nAddr) & ~0x1);
  }

  for (i = 0; i < pBSP->nNumBranchEnables; i++)
  {
    nAddr = pBSP->aBranchEnable[i];
    outpdw(nAddr, inpdw(nAddr) | 0x1);
  }

  for (i = 0; i < pBSP->nNumBranchVotes; i++)
  {
    nAddr = pBSP->aBranchVote[i].nAddr;
    nMask = pBSP->aBranchVote[i].nMask;
    outpdw(nAddr, inpdw(nAddr) | nMask);
  }

}

void Clock_GDSCRsToHWCtrl(void)
{
  /*HWIO_OUTF(GCC_MM_NRT_GDSCR, HW_CONTROL, 1);
  HWIO_OUTF(GCC_MM_RT_GDSCR, HW_CONTROL, 1);
  HWIO_OUTF(GCC_TURING_GDSCR, HW_CONTROL, 1);
  HWIO_OUTF(GCC_IPA_GDSCR, HW_CONTROL, 1);*/
}

/* ============================================================================
**  Function : Clock_DebugInit
** ============================================================================
*/
/*!

    This function is called very early in boot.  It is used for work-arounds that
    need to be done before JTAG attaches at the XBL "hold focus button" spin loop.

    @return
    TRUE -- Clean up was successful.
    FALSE -- Clean up failed.

   @dependencies
    You cannot use busywait in this function.

*/

boolean Clock_DebugInit(void)
{
  ClockBSPType *pBSP = &ClockBSP;
  /* Mapping the clock Driver Voltage corner ENUMs to Railway Driver Voltage Corner ENUMs */
  pBSP->aClockMapCorner[CLOCK_BOOT_PERF_NONE]    = RAILWAY_NO_REQUEST;
  pBSP->aClockMapCorner[CLOCK_BOOT_PERF_MIN]     = RAILWAY_SVS_LOW;
  pBSP->aClockMapCorner[CLOCK_BOOT_PERF_NOMINAL] = RAILWAY_NOMINAL;
  pBSP->aClockMapCorner[CLOCK_BOOT_PERF_MAX]     = RAILWAY_TURBO;
  pBSP->aClockMapCorner[CLOCK_BOOT_PERF_DEFAULT] = RAILWAY_NOMINAL;

  Clock_EnableBootClocks();
  Clock_GDSCRsToHWCtrl();

  /* Removing the Apps vote for IMEM and MSG-RAM clocks.
   * As these are controlled (ON/OFF) by RPM in VDDmin and placed RPM vote in Clock_EnableBootClocks API
   */
  HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, IMEM_AXI_CLK_ENA, 0);
  HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, MSG_RAM_AHB_CLK_ENA, 0);

  /* GIC500 has a limitation CR:2004875
   * In Vddmin entry need to disable the all GIC interrupts
   * and gcc_cpuss_ahb_clk which is used for GIC500 internal memory,
   * So controlling the clock in rpm removing from apps
   */
  HWIO_OUTF(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, CPUSS_AHB_CLK_ENA, 1);
  HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, CPUSS_AHB_CLK_ENA, 0);
  HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, CE1_CLK_ENA, 0);
  HWIO_OUTF(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, CE1_CLK_ENA, 1);


  /* Enable access to clock controllers */
  Clock_ToggleClock(HWIO_GCC_DISP_AHB_CBCR_ADDR, CLK_TOGGLE_ENABLE);
 /* Clock_ToggleClock(HWIO_GCC_VIDEO_AHB_CBCR_ADDR, CLK_TOGGLE_ENABLE); */ //Enabled in previous target because of DCD.
  Clock_ToggleClock(HWIO_GCC_GPU_CFG_AHB_CBCR_ADDR, CLK_TOGGLE_ENABLE);//Though its a DCG based enable it otherwise seeing a hang in the HLOS

  if( ! Clock_InitPLLStatic()) return FALSE;

  /* Add any extra changes related to PLL after Clock_InitPLLStatic API */

  HWIO_OUTF(GCC_GPLL0_USER_CTL, POST_DIV_RATIO, 1); /* PBL configures the GPLL0, but it doesn't require POST_DIV */
  HWIO_OUTF(GCC_GPLL6_USER_CTL, PLLOUT_LV_AUX, 1);  /* Modem 2X_XO (gcc_mss_2x_xo_clk_src) clock is derived from GPLL6_AUX output */
  HWIO_OUTF(GCC_RCG_GATING, FEATURE_DISABLE, 0);

  /* Enabling the Clocks for DCVS */
  HWIO_OUTF(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, CPUSS_THROTTLE_CORE_CLK_ENA, 1);
  HWIO_OUTF(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, QMIP_CPUSS_CFG_AHB_CLK_ENA, 1);
  HWIO_OUTF(GCC_CPUSS_THROTTLE_XO_CBCR, CLK_ENABLE, 1);

  /* QCTDD05794892 & QCTDD05794752
   * gcc_rpm_proc_hclk and gcc_rpm_bus_ahb_clk should be under hardware control only
   * Enabling these two clocks in the software causes RPM core to hang in the sleep (WFI)
   * While RPM is out of VDDmin Its DATA/CODE ram getting corrupted to fix this WAKEUP time of gcc_rpm_bus_ahb_clk should be programmed to 4 Cycles.
   */

  HWIO_OUTF(GCC_RPM_PROC_HCLK_CBCR, CLK_ENABLE, 0);
  HWIO_OUTF(GCC_RPM_BUS_AHB_CBCR, CLK_ENABLE, 0);
  HWIO_OUTF(GCC_RPM_BUS_AHB_CBCR, WAKEUP, 4);

  Clock_InitDFSRegisters();

  /* To improve boot time, speed up the CPU and buses */
  if( ! Clock_SetSysPerfLevel(CLOCK_BOOT_PERF_DEFAULT)) return FALSE;
  if( ! Clock_SetCPUPerfLevel(CLOCK_BOOT_PERF_DEFAULT)) return FALSE;

  if( ! Clock_InitCrypto(CLOCK_BOOT_PERF_DEFAULT) ) return FALSE;

  return TRUE;
}


/* ============================================================================
**  Function : Clock_Init
** ============================================================================
*/
/*!

    This function turns on the required clocks and configures
    Fabric and Krait speeds depending on the System Fabric and
    CPU boot performance level.

    @param eSysPerfLevel   -  [in] Fabric and DDR performance level to initialize.
    @param eCPUPerfLevel   -  [in] Scropion CPU performance level to initialize.

    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

   @dependencies
    None.

*/

boolean Clock_Init( ClockBootPerfLevelType eSysPerfLevel,
                    ClockBootPerfLevelType eCPUPerfLevel)
{

  if( ! Clock_SetCPUPerfLevel(eCPUPerfLevel)) return FALSE;
  if( ! Clock_SetSysPerfLevel(eSysPerfLevel)) return FALSE;

  Clock_ReplaceUSBBootClockEnable();
  Clock_ReplaceUFSBootClockEnable();

 /* if(HWIO_INF(GCC_UFS_PHY_ICE_CORE_CBCR, CLK_OFF) == 1)
  {
    Clock_UFSInit( CLOCK_BOOT_PERF_DEFAULT );
  }
*/
  return TRUE;
}


/* ========================================================================
**  Function : Clock_PreDDRInitEx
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
boolean Clock_PreDDRInitEx( uint32 ddr_type )
{
  Clock_InitBIMCPlan();
  Clock_SetBIMCSpeed(200000);

  HWIO_OUTF(GCC_BIMC_GDSCR, RETAIN_FF_ENABLE, 1);

  /* Select ddrss_ch0_mc_clk so it is selectable 
  * It maps the ddr clock to mccc_ddrss_gcc_ch_clk for measuring purpose
  * mccc_ddrss_gcc_ch_clk will give the clock freq for gcc and ddrcc mode as well
  */
  HWIO_OUT(MCCC_MCCC_CH0_SPARE0, 0x2); 

  return TRUE;
}


/* ========================================================================
**  Function : Clock_PreDDRInit
** ======================================================================*/
/*
    Description: Clock_PreDDRInitEx() was added in 8974 to provide a separate API
    for emergency download (EDL) without including Mxdroop work around. Adding wrapper
    function to avoid compilation erros in 8x26 and 8x10.

    @param None
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_PreDDRInit( uint32 ddr_type )
{
  Clock_RailwayType *pClockRailway;

  /* Setup railways */
  pClockRailway = Clock_RailwayConfig();
  pClockRailway->nCxRailId = RAIL_NOT_SUPPORTED_BY_RAILWAY;
  pClockRailway->nEBIRailId = RAIL_NOT_SUPPORTED_BY_RAILWAY;

  /* Only vote for railways for normal boot (Not deviceprogrammer) */
  if ( PcdGet32 (PcdBuildType) == 0 )
  {
    /* Initialize CX & VDDA_EBI Rails */
    pClockRailway->nCxRailId = rail_id(pClockRailway->CxRail);
    pClockRailway->nEBIRailId = rail_id(pClockRailway->EBIRail);

    if( (RAIL_NOT_SUPPORTED_BY_RAILWAY == pClockRailway->nCxRailId) ||
        (RAIL_NOT_SUPPORTED_BY_RAILWAY == pClockRailway->nEBIRailId) )
    {
      return FALSE;
    }

    pClockRailway->CxVoter = railway_create_voter(pClockRailway->nCxRailId,RAILWAY_CLOCK_DRIVER_VOTER_ID);
    pClockRailway->EBIVoter = railway_create_voter(pClockRailway->nEBIRailId,RAILWAY_CLOCK_DRIVER_VOTER_ID);

    railway_corner_vote(pClockRailway->CxVoter, RAILWAY_NOMINAL);
    railway_corner_vote(pClockRailway->EBIVoter, RAILWAY_NOMINAL);
    railway_transition_rails( );
    bClockRailwayInit = TRUE;
  }
  return Clock_PreDDRInitEx( ddr_type );
}


/* ========================================================================
**  Function : Clock_I2CInit
** ======================================================================*/
/*
    Description: Configure all clocks needed for EEPROM to be used Pre DDR.

    @param None
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
boolean Clock_I2CInit( void )
{
  /* No need to enable I2C for access EEPROM */
  return TRUE;
}


/* ============================================================================
**  Function : Clock_InitForDownloadMode
** ============================================================================
*/
/*!
    Configure clocks for download.  Enable every RAM we want to dump.

    @param None.
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/
void Clock_InitForDownloadMode(void)
{
  uint32 mask;

  /* Enable the necessary voteable APCS clocks */
  mask =
    HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, IMEM_AXI_CLK_ENA) | 
    HWIO_FMSK(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, BOOT_ROM_AHB_CLK_ENA);
  HWIO_OUTM(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, mask, mask);
}


/* ============================================================================
**  Function : Clock_ExitBoot
** ============================================================================
*/
/*!

    This function turns off clocks that were used during boot, but are not
    needed after boot.  This should be called at the end of boot.

    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

   @dependencies
    None.

*/
boolean Clock_ExitBoot(void)
{
  /* Enable HW clock dividers based on activity. Put here to init MMSS related DCD */
  if (Boot_Clock_DCD == TRUE)
  {
    Clock_EnableDynClkDivide();
  }

  if (Boot_Clock_MEMNOC_DCG == TRUE)
  {
    int i;
    HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, GPU_THROTTLE_CORE_CLK_ENA, 0);
    HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, CPUSS_THROTTLE_CORE_CLK_ENA, 0);
/*
    HWIO_OUTF(GCC_APCS_CLOCK_BRANCH_ENA_VOTE, CPUSS_GNOC_CLK_ENA, 0);
    HWIO_OUTF(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, CPUSS_THROTTLE_CORE_CLK_ENA, 0);
    HWIO_OUTF(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, BIMC_CPUSS_AXI_CLK_ENA, 0);
*/
    for (i = 0; i < CLK_NUM_ELEM(Boot_Clock_MEMNOC_CBCRs); i++ )
    {
      /* With the software enables removed, only the hardware controlled enables
       * will remain to allow the clocks to turn off */
      outpdw(Boot_Clock_MEMNOC_CBCRs[i],
             inpdw(Boot_Clock_MEMNOC_CBCRs[i]) & ~0x1UL); // clear bit 0 (CLK_ENABLE)
    }
  }
    // Enable ODSC
  if (Boot_Clock_ODSC == TRUE)
  {
    Clock_EnableODSC();
  }

  return TRUE;
}

/* ============================================================================
**  Function : Clock_SetSysPerfLevel
** ============================================================================
*/
/**
  Configure NOCs and RPM to a perf level.

  @param eSysPerfLevel [in]  -  NOCs and RPM performance level to configure.

  @return
  TRUE -- NOCs were configured to perf level successful.
  FALSE -- Configuration failed.

  @dependencies
  None.

  @sa
  Clock_Init.
*/

boolean Clock_SetSysPerfLevel
(
  ClockBootPerfLevelType eSysPerfLevel
)
{
  static ClockBootPerfLevelType eCurrLevel = CLOCK_BOOT_PERF_NONE;
  ClockBSPType *pBSP = &ClockBSP;
  /* Don't switch performance level if it has been set previously */
  if ( eCurrLevel == eSysPerfLevel )
  {
    return TRUE;
  }

  if(eSysPerfLevel >= CLOCK_BOOT_PERF_NUM) return FALSE;
  
  /* This function is called from Clock_DebugInit, but by that time railway driver will not be ready..
   * bClockRailwayInit will be set to TRUE in the Clock_PreDDRInit function till that time No  rail-switching supported
   */
  if(eSysPerfLevel == CLOCK_BOOT_PERF_MAX && bClockRailwayInit == FALSE) eSysPerfLevel = CLOCK_BOOT_PERF_NOMINAL;

  /* 1. Switchh the Cx to the requested PerfLevel*/
  if( Clock_SwitchRail(CLOCK_RAIL_CX, pBSP->aClockMapCorner[eSysPerfLevel], CLOCK_RAIL_CLIENT_BOOT) ==FALSE) return FALSE;

  Clock_DFSSwitch(CLOCK_DFS_CNOC_VCD_IDX, eSysPerfLevel);
  Clock_DFSSwitch(CLOCK_DFS_SNOC_VCD_IDX, eSysPerfLevel);
  Clock_DFSSwitch(CLOCK_DFS_SHUB_VCD_IDX, eSysPerfLevel);
  //Clock_DFSSwitch(CLOCK_DFS_IPA_VCD_IDX, eSysPerfLevel);
  eCurrLevel = eSysPerfLevel;
  
  Clock_SetDomainBootFMax(&ClockDomain_GCC_GCCRPM);
  Clock_SetDomainBootFMax(&ClockDomain_GCC_GCCCPUSSAHB);
  
  
  return TRUE;
}


/* ============================================================================
**  Function : Clock_InitCrypto
** ============================================================================
*/
/*!

Configure Crypto clocks.

    @param None.
    @return
    TRUE -- Initialization was successful.
    FALSE -- Initialization failed.

    @dependencies
    None.

    @sa None
*/

boolean Clock_InitCrypto
(
  ClockBootPerfLevelType eSysPerfLevel
)
{
  uint32 mask;
  static ClockBootPerfLevelType eCurrLevel = CLOCK_BOOT_PERF_NONE;

  /* Don't switch performance level if it has been set previously */
  if ( eCurrLevel == eSysPerfLevel )
  {
    return TRUE;
  }
  eCurrLevel = eSysPerfLevel;

  if(eSysPerfLevel >= CLOCK_BOOT_PERF_NUM) return FALSE;

  /* Configure crypto engine */
  Clock_DFSSwitch(CLOCK_DFS_CE_VCD_IDX, eSysPerfLevel);

  mask =
    HWIO_FMSK(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, CE1_CLK_ENA) |
    HWIO_FMSK(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, CE1_AXI_CLK_ENA) |
    HWIO_FMSK(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, CE1_AHB_CLK_ENA );
  HWIO_OUTM(GCC_RPM_CLOCK_BRANCH_ENA_VOTE, mask, mask);

  return TRUE;

} /* END Clock_InitCrypto */


/* ============================================================================
**  Function : Clock_GetClockFrequency
** ============================================================================
*/
/*!
    Get the requested clock frequency in hertz.

    @param
      eBootLogClock [in]  - targeted clock
      pnFrequencyHz [out] - frequency of clock in hertz

    @return
      True iff the requested clock frequency is placed in pnFrequencyHz.

    @dependencies
    None.

    @sa None
*/

boolean Clock_GetClockFrequency(ClockBootLogQueryType eBootLogClock,
                                uint32 *pnFrequencyHz)
{
  boolean ret = TRUE;

  switch(eBootLogClock)
  {
  case CLK_BOOT_LOG_APPS_CLUSTER_0:
    *pnFrequencyHz = (Clock_GetAPSSCL0SpeedKHz() * 1000);
    break;

  case CLK_BOOT_LOG_DDR:
    *pnFrequencyHz = (Clock_DDRSpeed() * 1000);
    break;

  default:
    ret = FALSE;
    break;
  }

  return ret;
}


/* ============================================================================
**  Function : Clock_InitRPM()
** ============================================================================
*/
/**
  Perform any initialization needed just before RPM starts.  SMEM is available
  at this time.

  @param
  @return
  TRUE -- Initialization succeeded.
  FALSE -- Initialization failed.

  @dependencies
  None.

  @sa
  Clock_Init.
  boot_smem_init
*/

boolean Clock_InitRPM( void )
{
   /* if it is a debug image then it will Limit the Clocks Frequencies using Clock_XBLConfigInit API */
  Clock_XBLConfigInit();
  return Clock_ConfigMAPSS();
}

/* ============================================================================
**  Function : Clock_InitPLLStatic()
** ============================================================================
*/
/**
  Perform initial static configurations and workarounds
  defined in frequency plan documentation,

  @param
  @return
  TRUE -- Initialization succeeded.
  FALSE -- Initialization failed.

  @dependencies
  None.

*/
boolean Clock_InitPLLStatic( void )
{
  uint32 i;

  /* Configure all PLLs  */
  for (i = 0; i < ClockBSP.nNumSources; i++)
  {
    if (!Clock_ConfigurePLL(ClockBSP.aSources[i]))
    {
      return FALSE;
    }
  }

  /* SSC settings for Agatti GPLL7 */
  HWIO_OUT(GCC_GPLL7_SSC_NUM_STEPS, 0xF);
  HWIO_OUT(GCC_GPLL7_SSC_UPDATE_RATE, 0xF);
  HWIO_OUT(GCC_GPLL7_SSC_DELTA_ALPHA, 0x8E2);

  /* Enabling SSC mode for GPLL7 */
  HWIO_OUTF(GCC_GPLL7_USER_CTL, SSC_MODE_CONTROL, 1);

  return TRUE;
}


static void Clock_EnableDynClkDivide (void)
{
  int i;

  /* Initialize the registers for DCD */
  for (i = 0; i < CLK_NUM_ELEM(Clock_DCD_Maxdiv); i++ )
  {
    outpdw(Clock_DCD_Maxdiv[i].address, Clock_DCD_Maxdiv[i].value);
  }
}

/* ============================================================================
**  Function : Clock_EnableODSC
** ============================================================================
*/

/*
  Enable on-demand slave clocking
*/

static void Clock_EnableODSC(void)
{
  for (int i = 0; i < CLK_NUM_ELEM(Clock_ODSC_Cfg); i++)
  {
    outpdw(Clock_ODSC_Cfg[i], inpdw(Clock_ODSC_Cfg[i]) | CLK_HW_CTL_MASK);
  }
}

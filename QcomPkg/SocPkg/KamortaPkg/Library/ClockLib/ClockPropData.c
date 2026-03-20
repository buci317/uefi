/*
==============================================================================

FILE:         ClockPropData.c

DESCRIPTION:
  This file contains the clock driver Properties data.

==============================================================================

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Library/ClockLib/ClockPropData.c#3 $

==============================================================================
  Copyright (c) 2016-2018 QUALCOMM Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR
==============================================================================

*/


/*=========================================================================
      Include Files
==========================================================================*/

#include "Drivers/ClockDxe/ClockBSP.h"
#include "Drivers/ClockDxe/ClockDriver.h"
#include "ClockApps.h"
#include "../HALclkLib/HALclkHWIO.h"
#include "HALhwio.h"


/*=========================================================================
      Externs
==========================================================================*/


/*=========================================================================
      Data Declarations
==========================================================================*/

/*
 * Clock Log Default Configuration.
 *
 */
ClockLogType ClockLogDefaultConfig[] =
{
  {
     .nLogSize        =  4096,
     .nGlobalLogFlags =  0x90ff
  }
};

/*
 * Initial rail voltage BSP data.
 */
ClockRailConfigType ClockRailConfig[] =
{
  { "/vcs/vdd_cx",   RAIL_VOLTAGE_LEVEL_NOM },
  { "/vcs/vdd_mx",   RAIL_VOLTAGE_LEVEL_NOM },
  { NULL }
};

/*
 * BIST dependencies
 */
ClockNameListType ClockBistDependencies[] =
{
  { "gcc_disp_xo_clk"                  },
  { "gcc_disp_ahb_clk"                 },
  { "disp_cc_xo_clk"                   },
  { "gcc_video_xo_clk"                 },
  { "gcc_video_ahb_clk"                },
  { "gcc_camera_xo_clk"                },
  { "gcc_camera_ahb_clk"               },
  { "gcc_gpu_cfg_ahb_clk"              },
  { NULL }
};

/*
 * List of clocks anticipated to fail the BIST.
 */
ClockNameListType ClockBistExceptions[] =
{
  { "disp_cc_mdss_byte0_intf_clk"         },  // Internally divided by 2
  { "disp_cc_mdss_spdm_mdp_clk"           },  // Internally divided by 3
  { "disp_cc_mdss_spdm_rot_clk"           },  // Internally divided by 3
  { "disp_cc_mdss_spdm_pclk0_clk"         },  // Internally divided by 4
  // External Clocks
  { "gcc_usb3_prim_phy_pipe_clk"          },
  { "gcc_ufs_phy_rx_symbol_0_clk"         },
  { "gcc_ufs_phy_tx_symbol_0_clk"         },
  // IsClockOn: status mismatch
  { "gcc_hlos1_vote_turing_mmu_tbu1_clk"  },
  { "disp_cc_mdss_mdp_lut_clk"            },  // Dependant on disp_cc_mdss_mdp_clk
  { "gcc_gpu_gpll0_clk_src"               },  // Votable
  { "gcc_gpu_gpll0_div_clk_src"           },  // Votable
  { "gcc_disp_gpll0_div_clk_src"          },  // Votable
  // GPU Clocks
  { "gpu_cc_cx_gfx3d_clk"                 },
  { "gpu_cc_gx_gfx3d_clk"                 },
  { "gpu_cc_cx_gfx3d_slv_clk"             },
  { "gpu_cc_spdm_gx_gfx3d_div_clk"        },
  { NULL }
};

/*
 * List of clocks excluded from the BIST.
 */
ClockNameListType ClockExcludeFromBist[] =
{
  // CPU Clocks
  { "apcs_gold_sysleaf_clk"               }, 
  { "apcs_silver_sysleaf_clk"             },
  // Reset's
  { "gcc_pcie_phy_cfg_ahb_bcr",           },
  { "gcc_pcie_phy_com_bcr",               },
  { "gcc_qusb2phy_prim_bcr",              },
  { "gcc_qusb2phy_sec_bcr",               },
  { "gcc_usb2_phy_sec_bcr",               },
  { "gcc_usb3_dp_phy_prim_bcr",           },
  { "gcc_usb3_dp_phy_prim_sp0_bcr",       },
  { "gcc_usb3_dp_phy_prim_sp1_bcr",       },
  { "gcc_usb3_phy_prim_sp0_bcr",          },
  { "gcc_usb3_phy_prim_sp1_bcr",          },
  { "gcc_usb3_uniphy_mp0_bcr",            },
  { "gcc_usb3_uniphy_mp1_bcr",            },
  { "gcc_usb3phy_phy_prim_sp0_bcr",       },
  { "gcc_usb3phy_phy_prim_sp1_bcr",       },
  { "gcc_usb3phy_phy_sec_bcr",            },
  { "gcc_usb3uniphy_phy_mp0_bcr",         },
  { "gcc_usb3uniphy_phy_mp1_bcr",         },
  { "gcc_qupv3_wrapper_1_bcr"             },
  { "gpucc_gpu_cc_gmu_bcr"                },
  // Test Clocks
  { "disp_cc_pll_test_clk",               },
  { "gpu_cc_pll_test_clk",                },
  // XO Network enable with No permission to APCS
  { "gcc_rxtap3_clkref_en"                },
  { "gcc_rxtap4_clkref_en"                },
  { "gcc_rx2_qlink_clkref_en"             },
  { "gcc_cxo2_tx1_clkref_en1"             },
  { "gcc_cxo2_tx0_clkref_en1"             },
  { NULL }
};

/*
 * List of power domain names NOT to be enabled prior to running the BIST.
 */
ClockNameListType ClockBistExcludedPowerDomainNames[] =
{
  {  "gcc_hlos1_vote_all_smmu_mmu_gds",           },
  {  "gcc_hlos1_vote_gpu_smmu_gds",               },
  {  "gcc_hlos1_vote_mm_snoc_mmu_tbu_nrt_gds",    },
  {  "gcc_hlos1_vote_mm_snoc_mmu_tbu_rt_gds",     },
  {  "gcc_hlos1_vote_mmu_tcu_gds",                },
  {  "gcc_hlos1_vote_turing_mmu_tbu0_gds",        },
  {  "gcc_hlos1_vote_turing_mmu_tbu1_gds",        },
  { NULL }
};

DALResult  Clock_GetPropertyHandle
(
  const char* str,
  void** handle
)
{
  if(strcmp("ClockLogDefaults",str) == 0)
  {
    *handle = ClockLogDefaultConfig;
  }
  else if (strcmp("ClockRailConfig",str) == 0)
  {
    *handle = ClockRailConfig;
  }
  else if (strcmp("BISTDependencies",str) == 0)
  {
    *handle = ClockBistDependencies;
  }
  else if (strcmp("BISTExceptions",str) == 0)
  {
    *handle = ClockBistExceptions;
  }
  else if (strcmp("ExcludeFromBist",str) == 0)
  {
  *handle = ClockExcludeFromBist;
  }
  else if (strcmp("ExcludedPowerDomains",str) == 0)
  {
    *handle = ClockBistExcludedPowerDomainNames;
  }
  else
  {
    *handle = NULL;
     return DAL_ERROR;
  }
  return DAL_SUCCESS;
}


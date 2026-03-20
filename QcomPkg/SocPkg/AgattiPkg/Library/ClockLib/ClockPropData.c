/*
==============================================================================

FILE:         ClockPropData.c

DESCRIPTION:
  This file contains the clock driver Properties data.

==============================================================================

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/ClockLib/ClockPropData.c#4 $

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
  // Internall Devider of 3
  { "disp_cc_mdss_spdm_mdp_clk"        },
  { "disp_cc_mdss_spdm_pclk0_clk"      },
  
  // Internall Devider of 2
  { "disp_cc_mdss_byte0_intf_clk"      },
  
  // Run's in sync with disp_cc_mdss_mdp_clk
  { "disp_cc_mdss_mdp_lut_clk"         },
  
  //b_cbcr_clk_en: false
  {"gcc_ahb2phy_csi_clk"               },

  // Drived from exernal source
  { "gcc_usb3_prim_phy_pipe_clk"       },
  
  // Test Clocks
  { "disp_cc_pll_test_clk",            },
  { "gpu_cc_pll_test_clk"              },
  
  // GPU Clocks
  {"gpu_cc_cx_gfx3d_clk"               },
  {"gpu_cc_cx_gfx3d_slv_clk"           },
  {"gpu_cc_gx_gfx3d_clk"               },
  {"gpu_cc_spdm_gx_gfx3d_div_clk"      },
  
  // DFS Controlled
  {"gcc_gpu_snoc_dvm_gfx_clk"          },
  { NULL }
};

/*
 * List of clocks excluded from the BIST.
 */
ClockNameListType ClockExcludeFromBist[] =
{
  { "apcs_silver_sysleaf_clk"          },

  { "gcc_usb2_phy_sec_bcr"             },
  { "gcc_usb3_dp_phy_prim_bcr"         },
  { "gcc_usb3_dp_phy_prim_sp0_bcr"     },
  { "gcc_usb3_dp_phy_prim_sp1_bcr"     },
  { "gcc_usb3_phy_prim_sp0_bcr"        },
  { "gcc_usb3_phy_prim_sp1_bcr"        },
  { "gcc_usb3_uniphy_mp0_bcr"          },
  { "gcc_usb3_uniphy_mp1_bcr"          },
  { "gcc_usb3phy_phy_prim_sp0_bcr"     },
  { "gcc_usb3phy_phy_prim_sp1_bcr"     },
  { "gcc_usb3phy_phy_sec_bcr"          },
  { "gcc_usb3uniphy_phy_mp0_bcr"       },
  { "gcc_usb3uniphy_phy_mp1_bcr"       },
  { "gpucc_gpu_cc_gmu_bcr"             },

  { "gcc_hlos1_vote_all_smmu_mmu_clk"  },
  { "gcc_hlos1_vote_gpu_smmu_clk"      },
  { "gcc_hlos1_vote_mm_snoc_mmu_tbu_nrt_clk" },
  { "gcc_hlos1_vote_mm_snoc_mmu_tbu_rt_clk" },
  { "gcc_hlos1_vote_mmu_tcu_clk"         },
  { "gcc_hlos1_vote_turing_mmu_tbu0_clk" },
  { "gcc_hlos1_vote_turing_mmu_tbu1_clk" },

  // Votable BCR's
  { "gcc_disp_gpll0_div_clk_src" },
  { "gcc_gpu_gpll0_clk_src" },
  { "gcc_gpu_gpll0_div_clk_src" },

  
  // XO Network enable with No permission to APCS
  { "gcc_rxtap3_clkref_en"             },
  { "gcc_rxtap4_clkref_en"             },
  { "gcc_rx2_qlink_clkref_en"          },
  { "gcc_cxo2_tx1_clkref_en1"          },
  { "gcc_cxo2_tx0_clkref_en1"          },

  // AC problem
  { "gcc_hwkm_km_core_clk"             },
  { "gcc_hwkm_km_kt_clk"               },
  { "gcc_pka_core_clk"                 },
  { "gcc_qpic_clk"                     },
  { "gcc_qpic_io_macro_clk"            },
  { "gcc_qpic_system_clk"              },
  { "gcc_qpic_ahb_clk"                 },
  { "gcc_pka_ahb_clk"                  },
  { "gcc_hwkm_ahb_clk"                 },

  { NULL }
};

/*
 * List of power domain names NOT to be enabled prior to running the BIST.
 */
ClockNameListType ClockBistExcludedPowerDomainNames[] =
{
  { "gcc_hlos1_vote_all_smmu_mmu_gds"        },
  { "gcc_hlos1_vote_gpu_smmu_gds"            },
  { "gcc_hlos1_vote_mm_snoc_mmu_tbu_nrt_gds" },
  { "gcc_hlos1_vote_mm_snoc_mmu_tbu_rt_gds"  },
  { "gcc_hlos1_vote_mmu_tcu_gds"             },
  { "gcc_hlos1_vote_turing_mmu_tbu0_gds"     },
  { "gcc_hlos1_vote_turing_mmu_tbu1_gds"     },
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

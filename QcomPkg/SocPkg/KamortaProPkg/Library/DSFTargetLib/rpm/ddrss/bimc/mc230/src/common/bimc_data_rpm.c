/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/bimc/mc230/src/common/bimc_data_rpm.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "bimc_rpm.h"

extern uint8 RL_WL_freq_range_table_size;
extern uint8 bimc_freq_switch_params_table_size;

//================================================================================================================================//
// Updates DPE_TIMER_3 and DPE_DRAM_TIMING_13 for DDRCC frequency. 
// This is a LVDS Clock Gating feature and does not change GCC mode value
//================================================================================================================================//
#if PHY_LVDS_GATING_DELAY
uint32 dpe_timer_3[]= {
   0x00010460 ,  /*  GCC mode    */
   0x00010460    /*  DDRCC mode, stage1: 0x000104C0, stage 2: 0x00010460   */ 
};

uint32 dpe_timing_13[]= {
   0x405E6000 ,  /*  GCC mode    */
   0x405E6000    /*  DDRCC mode, stage1: 0x405EC000, stage 2: 0x405E6000  */ 
};
#endif


//================================================================================================//
// Based on frequency band, get an index for selecting in RL/WL/ODTLon and Freq_Switch_Params tables
//================================================================================================//
uint8 BIMC_RL_WL_Freq_Index (DDR_STRUCT *ddr, uint32 clk_freq_khz)
{
   uint8 clk_idx;

    for (clk_idx = 0; (clk_idx < RL_WL_freq_range_table_size /*NUM_ECDT_DRAM_LATENCY_STRUCTS*/); clk_idx++)
    {
        if (clk_freq_khz <= ddr->extended_cdt_runtime.dram_latency[clk_idx].rl_wl_freq_in_kHz)
            break;
    }
     
   return clk_idx;
}
uint8 BIMC_Freq_Switch_Params_Index (DDR_STRUCT *ddr, uint32 clk_freq_khz)
{

#if defined(DSF_LPDDR3)
   uint8 clk_idx;

    for (clk_idx = 0; (clk_idx < bimc_freq_switch_params_table_size /*NUM_ECDT_DRAM_LATENCY_STRUCTS*/); clk_idx++)
    {
        if (clk_freq_khz <= ddr->extended_cdt_runtime.bimc_freq_switch[clk_idx].freq_switch_range_in_kHz)
            break;
    }
     
   return clk_idx;
#else //LPDDR4
   return BIMC_RL_WL_Freq_Index(ddr, clk_freq_khz);
#endif //defined(LPDDR3)

}





/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/bimc/mc230/src/lpddr3/bimc_freq_switch_lpddr3_rpm.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "bimc_rpm.h"
#include "ddrss_rpm.h"
#include "target_config_rpm.h"
#include "bimc_seq_hwioreg.h"

#if defined(DSF_LPDDR3)

//================================================================================================//
// BIMC PRE CLOCK SWITCH SEQUENCE for No-ZQCAL option-R1
//================================================================================================//
boolean BIMC_Pre_Clock_Switch_lpddr3 (DDR_STRUCT *ddr, DDR_CHANNEL channel)
{
   uint32 reg_offset_dpe     = 0;
  // uint32 reg_offset_global0 = 0;
   uint32 period             = 0;
   uint8  rl                 = 0;
   uint8  wl                 = 0;
   uint8  mr2_wr_val         = 0;
   uint8  ch                 = 0;
   uint8  new_RL_WL_idx      = 0;
   uint8  new_params_idx     = 0;
   uint8  MR3_wrdata         = 0;
   uint32 new_clk_khz        = 0;
   //uint32 curr_clk_khz       = 0; 
   uint8  new_clk_idx        = 0;

   //uint32* dpe_config_8_mapped; 

   //Map to the current active processor address map for accessibility
   //dpe_config_8_mapped = (ddr_external_shared_addr((uint32 *)&dpe_config_8));
   
   new_clk_khz = ddr->misc.new_clk_in_kHz;
   //curr_clk_khz = ddr->misc.current_clk_in_kHz;

   // get the clk index in clock plan
   for (new_clk_idx = 0; new_clk_idx < ddr->misc.ddr_num_clock_levels; new_clk_idx++)
   {
      if (new_clk_khz <= ddr->misc.clock_plan[new_clk_idx].clk_freq_in_khz)
         break;
   }
   
   new_params_idx  = BIMC_Freq_Switch_Params_Index (ddr, new_clk_khz);
   
   //MR3_wrdata = ddr->extended_cdt_runtime.bimc_freq_switch[new_params_idx].MR3;
   if (new_params_idx < NUM_ECDT_FREQ_SWITCH_STRUCTS ) {   MR3_wrdata = ddr->extended_cdt_runtime.bimc_freq_switch[new_params_idx].MR3;  }	// updated this to fix KW issues
   new_RL_WL_idx  = BIMC_RL_WL_Freq_Index (ddr, new_clk_khz);
   if (new_RL_WL_idx < NUM_ECDT_DRAM_LATENCY_STRUCTS  )		// updated this to fix KW issues
   {
	rl         = ddr->extended_cdt_runtime.dram_latency[new_RL_WL_idx].RL;
	wl         = ddr->extended_cdt_runtime.dram_latency[new_RL_WL_idx].WL;
	mr2_wr_val = ddr->extended_cdt_runtime.dram_latency[new_RL_WL_idx].MR2;
   }
     period = CONVERT_CYC_TO_PS/new_clk_khz; //unit in ps
 //  period = ddrss_lib_uidiv(1000000000, new_clk_khz); 

   //reg_offset_global0 = REG_OFFSET_GLOBAL0;

   for (ch = 0; ch < NUM_CH; ch++) 
   {
      reg_offset_dpe = REG_OFFSET_DPE(ch);
      if ((channel >> ch) & 0x1)
      {
         HWIO_OUTXFI (REG_OFFSET_GLOBAL0, BIMC_MISC_GLOBAL_CSR_DDR_CHn_CLK_PERIOD, ch, PERIOD, period);
         HWIO_OUTXF2 (reg_offset_dpe, DPE_DRAM_TIMING_16, WR_LATENCY, RD_LATENCY, wl, rl);
         HWIO_OUTXF2 (reg_offset_dpe, DPE_MRW_AFTER_FREQ_SWITCH_0, W_ADDR, W_DATA, JEDEC_MR_2, mr2_wr_val);
         //Update DRAM ROUT as per the new frequency in MR3
         HWIO_OUTXF2 (reg_offset_dpe, DPE_MRW_AFTER_FREQ_SWITCH_1, W_ADDR, W_DATA, JEDEC_MR_3, MR3_wrdata);
         HWIO_OUTX   (reg_offset_dpe, DPE_MRW_FREQ_SWITCH, 0x00000003);  
         
         //update DPE CONFIG_8 based on new_freq_index
         //HWIO_OUTX (reg_offset_dpe, DPE_CONFIG_8, dpe_config_8_mapped[new_clk_idx]);
		 // Kamorta BU - not using the dpe_config8 table as all frequencies have the same value. So hardcoding it
		 HWIO_OUTX (reg_offset_dpe, DPE_CONFIG_8, 0x05070507);
	  }
   }

   return TRUE;
}

//================================================================================================//
// BIMC POST CLOCK SWITCH SEQUENCE
//================================================================================================//
boolean BIMC_Post_Clock_Switch_lpddr3 (DDR_STRUCT *ddr, DDR_CHANNEL channel)
{
   uint8 ch = 0;

   for (ch = 0; ch < NUM_CH; ch++) 
   {
      if ((channel >> ch) & 0x1)
      {
         //Poll on the status bit to track MRW_AFTER_FREQ_SWITCH completion
		 while (HWIO_INXF (REG_OFFSET_DPE(ch), DPE_MEMC_STATUS_0, FREQSW_IN_PROGRESS));
      }
   }
   
   return TRUE;
}

#endif

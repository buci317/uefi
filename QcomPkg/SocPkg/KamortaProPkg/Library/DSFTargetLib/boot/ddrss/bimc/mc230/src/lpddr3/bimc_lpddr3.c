/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/bimc/mc230/src/lpddr3/bimc_lpddr3.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "bimc.h"
#include "bimc_rpm.h"
#include "ddrss.h"

#if defined(DSF_LPDDR3)
//================================================================================================//
// Geometry Tables
// Number of rows and columns for each device density
//================================================================================================//
uint8   lpddr_geometry_table_lpddr3[][2][2] = {
  /*      X32     |       X16     */
  /* nrows, ncols |  nrows, ncols */
#if DSF_EMULATION_WORKAROUND_MRR_8953 
    {{14,    10},    {14,    10}},   // Rsvd
#else	
    {{0,	  0},    {0,     0}},
#endif	
    {{0,      0},    {0,     0}},   // Rsvd
	{{0,      0},    {0,     0}},   // Rsvd
	{{0,      0},    {0,     0}},   // Rsvd
	{{13,     9},    {13,    10}},  //  1 Gb, Not in spec 
    {{14,     9},    {14,    10}},  //  2 Gb, Not in Spec 
    {{14,    10},    {14,    11}},  //  4 Gb
    {{15,    10},    {15,    11}},  //  8 Gb
    {{15,    11},    {15,    12}},  // 16 Gb
	{{15,    12},    {15,    12}},  // 32 Gb, TBD in spec
    {{0,      0},    {0,     0}},   // Rsvd
    {{0,      0},    {0,     0}},   // Rsvd
    {{0,      0},    {0,     0}},   // Rsvd
    {{15,    11},    {15,    12}},   // 12 Gb
	{{15,    10},    {15,    11}}   // 6 Gb

};

uint16   lpddr_size_table_lpddr3[][2] = {
  /* size_mb, addr_offset_bit*/
#if DSF_EMULATION_WORKAROUND_MRR_8953 
	{0x200,       29},   // Rsvd
#else	
	{0,            0},   // Rsvd
#endif
	{0,            0},   // Rsvd
	{0,            0},   // Rsvd
	{0,            0},   // Rsvd
	{0x80,        27},  //  1 Gb 
    {0x100,       28},  //  2 Gb 
    {0x200,       29},  //  4 Gb 
    {0x400,       30},  //  8 Gb 
    {0x800,       31},  // 16 Gb 
	{0x1000,      31},  // 32 Gb //check
    {0,            0},   // Rsvd
    {0,            0},   // Rsvd
    {0,            0},   // Rsvd
    {0x600,       31},   // 12 Gb 
	{0x300,       30},   // 6 Gb 
};

uint16   lpddr_timing_table_lpddr3[][2] = {
  /* trfc, txsr in 100ps*/
#if DSF_EMULATION_WORKAROUND_MRR_8953 
	{2100, 2200},  // Rsvd
#else	
	{0,       0},  // Rsvd
#endif
	{0,       0},  // Rsvd
	{0,       0},  // Rsvd
	{0,       0},  // Rsvd
    {1300, 1400},  //  1 Gb 
    {1300, 1400},  //  2 Gb 
    {1300, 1400},  //  4 Gb 
    {2100, 2200},  //  8 Gb 
    {2100, 2200},  // 16 Gb, trfc TBD 
    {2100, 2200},  // 32 Gb, trfc TBD 
	{0,       0},  // Rsvd
	{0,       0},  // Rsvd
	{0,       0},  // Rsvd
    {2100, 2200},  // 12 Gb, trfc TBD 
    {2100, 2200}   // 6 Gb 
};

uint32 interface_width_lpddr3[]                        = {32,16};


//================================================================================================//
// BIMC One-Time Settings
//================================================================================================//
void BIMC_Config_lpddr3(DDR_STRUCT *ddr)
{
   bimc_set_config_lpddr3(ddr, BIMC_BASE, bimc_global0_config_base_lpddr3);
   bimc_set_config_lpddr3(ddr, BIMC_BASE, bimc_scmo_config_base_lpddr3);
   bimc_set_config_lpddr3(ddr, BIMC_BASE, bimc_dpe_config_base_lpddr3);
   bimc_set_config_lpddr3(ddr, BIMC_BASE, bimc_shke_config_base_lpddr3);
   bimc_set_config_lpddr3(ddr, BIMC_BASE, bimc_dtts_config_base_lpddr3);
}

//================================================================================================//
// Programs the AC Parameters for LPDDR4, during BIMC Pre Init
//================================================================================================//
void BIMC_Program_Lpddr3_AC_Parameters(DDR_STRUCT *ddr, DDR_CHANNEL channel)
{
   uint32 reg_offset_dpe  = 0;
   uint8  new_RL_WL_idx   = 0;
   uint32 clk_freq_khz;
   
   reg_offset_dpe  = REG_OFFSET_DPE(channel);

   clk_freq_khz = ddr->misc.current_clk_in_kHz;
   
   new_RL_WL_idx  = BIMC_RL_WL_Freq_Index (ddr, clk_freq_khz);
 
   HWIO_OUTXF  (reg_offset_dpe, DPE_DRAM_TIMING_1, TWR, ddr->cdt_params.lpddr.tWR);

   HWIO_OUTXF  (reg_offset_dpe, DPE_DRAM_TIMING_2, TWTR, ddr->cdt_params.lpddr.tWTR);
   HWIO_OUTXF2 (reg_offset_dpe, DPE_DRAM_TIMING_11, TXPNR_ACT_PWR_DN, TXPR_ACT_PWR_DN,
                                                    ddr->cdt_params.lpddr.tXP,ddr->cdt_params.lpddr.tXP);
   HWIO_OUTXF2 (reg_offset_dpe, DPE_DRAM_TIMING_12, TXPNR_PCHG_PWR_DN, TXPR_PCHG_PWR_DN,
                                                    ddr->cdt_params.lpddr.tXP, ddr->cdt_params.lpddr.tXP);
   HWIO_OUTXF2 (reg_offset_dpe, DPE_DRAM_TIMING_16, RD_LATENCY, WR_LATENCY, ddr->extended_cdt_runtime.dram_latency[new_RL_WL_idx].RL, 
                                                                             ddr->extended_cdt_runtime.dram_latency[new_RL_WL_idx].WL); 
   
   HWIO_OUTXF (reg_offset_dpe, DPE_DRAM_TIMING_7,  TZQCS, ddr->cdt_params.lpddr.tZQCS);
   HWIO_OUTXF (reg_offset_dpe, DPE_DRAM_TIMING_17, TZQCL, ddr->cdt_params.lpddr.tZQCL);
}

//================================================================================================//
// LPDDR3 Device Initialization
// Does device initialization steps of enabling CK and CKE sequentially
//================================================================================================//
void BIMC_Memory_Device_Init_Lpddr3 (DDR_STRUCT *ddr, DDR_CHANNEL channel ,DDR_CHIPSELECT chip_select)
{
   uint8 ch      = 0;
   uint8 ch_1hot = 0;
   uint32 reg_offset_shke = 0;

   for (ch = 0; ch < NUM_CH; ch++)  
   {
      ch_1hot = CH_1HOT(ch);
      reg_offset_shke = REG_OFFSET_SHKE(ch);

      if ((channel >> ch) & 0x1)
      {
         // Ensure CKE OFF for 100ns(2 tck) before reset_n de-asserts
         // CKE is off, set CKE off again to trigger timer, so it's just a fake timer.
         BIMC_Wait_Timer_Setup ((DDR_CHANNEL)ch_1hot, WAIT_XO_CLOCK, 0x02);

         HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, CKE_OFF, chip_select, 1);
         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, CKE_OFF));

         // Turn CK on and wait 5tck
         BIMC_Wait_Timer_Setup ((DDR_CHANNEL)ch_1hot, WAIT_XO_CLOCK, 0x05);

         HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, CK_ON, chip_select, 1);
         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, CK_ON));

         // Turn CKE on and keep 200 us
         // Convert tINIT3 to XO clock cycle(0.052us)
         BIMC_Wait_Timer_Setup ((DDR_CHANNEL)ch_1hot, WAIT_XO_CLOCK, 0xF06);

         HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, CKE_ON, chip_select, 1);
         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, CKE_ON));

         // Reset manual_1 timer
         BIMC_Wait_Timer_Setup ((DDR_CHANNEL)ch_1hot, WAIT_XO_CLOCK, 0xFC);

         // Reset MRW, reset value is 0 at boot freq(10~55MHz), 0xFC at high freq
         BIMC_Extended_MR_Write ((DDR_CHANNEL)ch_1hot, chip_select, 0x3F/*Addr=MR63*/, 0xFC/*opcode*/);

         // Wait tINIT4 1us after MRW reset
         // Convert tINIT4 to XO clock cycle(0.052us)
         BIMC_Wait_Timer_Setup ((DDR_CHANNEL)ch_1hot, WAIT_XO_CLOCK, 0x14);

         HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, CKE_ON, chip_select, 1);
         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, CKE_ON));

         // Reset manual_1 timer
         BIMC_Wait_Timer_Setup ((DDR_CHANNEL)ch_1hot, WAIT_XO_CLOCK, 0x00);

      }
   }
}
#endif

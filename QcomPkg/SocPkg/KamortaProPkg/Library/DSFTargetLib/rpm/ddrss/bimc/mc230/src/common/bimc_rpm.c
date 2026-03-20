/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/bimc/mc230/src/common/bimc_rpm.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "bimc_rpm.h"
#include "ddr_ss_seq_hwioreg.h"
#include "ddrss_rpm.h"

//================================================================================================//
// BIMC_Enter_Self_Refresh
// disable HW self refresh and enter SW self refresh
//================================================================================================//
void BIMC_Enter_Self_Refresh (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   uint8 ch = 0;
   uint32 reg_offset_shke = 0;

   for (ch = 0; ch < NUM_CH; ch++)
   {
      reg_offset_shke = REG_OFFSET_SHKE(ch);

      if ((channel >> ch) & 0x1)
      {
         // Disable rank and disable HW self refresh
         if (chip_select & DDR_CS0)  {
            BIMC_HW_Self_Refresh_Ctrl (ddr, ch, 0, 0);
         }
         if (chip_select & DDR_CS1)  {
            BIMC_HW_Self_Refresh_Ctrl (ddr, ch, 1, 0);
         }

         // Enter SW self refresh
         HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, ENTER_SELF_REFRESH_IDLE, chip_select, 1);
         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, ENTER_SELF_REFRESH_IDLE));

         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_STATUS, SW_SELF_RFSH) == 0);
      }
   }
}


//================================================================================================//
// BIMC_Exit_Self_Refresh
// exit SW self refresh and enable HW self refresh
//================================================================================================//
void BIMC_Exit_Self_Refresh (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   uint8 ch = 0;
   uint32 reg_offset_shke = 0;

   for (ch = 0; ch < NUM_CH; ch++)
   {
      reg_offset_shke = REG_OFFSET_SHKE(ch);

      if ((channel >> ch) & 0x1)
      {
         HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, EXIT_SELF_REFRESH, chip_select, 1);
         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, EXIT_SELF_REFRESH));

         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_STATUS, SW_SELF_RFSH));
         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_STATUS, WDOG_SELF_RFSH));
         
         //force a manual ZQCAL after Power Collapse
         BIMC_ZQ_Calibration (ddr, CH_1HOT(ch), (DDR_CHIPSELECT)ddr->detected_ddr_device[ch].populated_chipselect);

         //force a refresh rate update
         if (chip_select & DDR_CS0) 
         {
             BIMC_MR_Read (CH_1HOT(ch), DDR_CS0, JEDEC_MR_4);
             // Enable HW self refresh
             BIMC_HW_Self_Refresh_Ctrl (ddr, ch, 0, 1);
         }
         if (chip_select & DDR_CS1) 
         {
             BIMC_MR_Read (CH_1HOT(ch), DDR_CS1, JEDEC_MR_4);
             // Enable HW self refresh
             BIMC_HW_Self_Refresh_Ctrl (ddr, ch, 1, 1);
         }

      }
   }
}

//================================================================================================//
//ZQ Cal function that can either choose lpddr3 or lpddr4
//================================================================================================//
void BIMC_ZQ_Calibration (DDR_STRUCT  *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   uint8 ch      = 0;
   uint8 ch_1hot = 0;

   for (ch = 0; ch < NUM_CH; ch++)
   {
      ch_1hot = CH_1HOT(ch);

      if ((channel >> ch) & 0x1)
      {
         if (chip_select & DDR_CS0) {
             BIMC_ZQ_Calibration_Lpddr (ddr, (DDR_CHANNEL)ch_1hot, DDR_CS0);
         }
         if (chip_select & DDR_CS1) {
             BIMC_ZQ_Calibration_Lpddr (ddr, (DDR_CHANNEL)ch_1hot, DDR_CS1);
         }
      }
   }
}



//================================================================================================//
// Enter SW self refresh and ensure RANK0/1 is in self refresh state
//================================================================================================//
void BIMC_Enter_Power_Collapse (DDR_STRUCT *ddr, DDR_CHANNEL channel)

{
  //printf("DSF_DV: HAL_DDR_Init start\n");  
   uint32 reg_offset_dpe = 0;
   uint8  ch = 0;

   for (ch = 0; ch < NUM_CH; ch++)
   {
      reg_offset_dpe = REG_OFFSET_DPE(ch);

      if ((channel >> ch) & 0x1)
      {
//printf("DSF_DV: HAL_DDR_Init start\n");  

         BIMC_Enter_Self_Refresh (ddr, CH_1HOT(ch), (DDR_CHIPSELECT)ddr->detected_ddr_device[ch].populated_chipselect);
//printf("DSF_DV: HAL_DDR_Init start\n"); 
         // Check if it's in self refresh state.
         if (ddr->detected_ddr_device[ch].populated_chipselect & DDR_CS0) {
           //printf("DSF_DV: DDR_CS0 loop start\n");
            while (HWIO_INXF (reg_offset_dpe, DPE_DRAM_STATUS_0, RANK_0_SR) == 0);
           //printf("DSF_DV: DDR_CS0 loop end\n");
         }

         if (ddr->detected_ddr_device[ch].populated_chipselect & DDR_CS1) {
           //printf("DSF_DV: DDR_CS1 loop start\n");
            while (HWIO_INXF (reg_offset_dpe, DPE_DRAM_STATUS_0, RANK_1_SR) == 0);
            //printf("DSF_DV: DDR_CS1 loop end\n");
         }

      }
   }
}

//================================================================================================//
// Power collapse exit sequence for retention mode requires exiting SW self refresh
// Timing parameters and self refresh status in BIMC are already retained by retention registers
//================================================================================================//
void BIMC_Exit_Power_Collapse (DDR_STRUCT *ddr, DDR_CHANNEL channel)
{

   uint8  ch = 0;

   for (ch = 0; ch < NUM_CH; ch++)
   {
      if ((channel >> ch) & 0x1)
      {
         BIMC_Exit_Self_Refresh (ddr, CH_1HOT(ch), (DDR_CHIPSELECT)ddr->detected_ddr_device[ch].populated_chipselect);
      }
   }
}

//================================================================================================//
// Manual ZQ calibration for LPDDR4
// This function supports ZQ Cal per rank and both ranks. While using for both ranks, ZQCAL_START
// is issued for one rank followed by next rank. ZQCAL_LATCH for both ranks are issued together.
//================================================================================================//
void BIMC_ZQ_Calibration_Lpddr (DDR_STRUCT  *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   uint8  ch = 0;
   uint8  cs = 0;
   uint8  ch_1hot = 0;
   uint32 reg_offset_shke = 0;

   for (ch = 0; ch < NUM_CH; ch++)
   {
      ch_1hot = CH_1HOT(ch);
      reg_offset_shke = REG_OFFSET_SHKE(ch);

      if ((channel >> ch) & 0x1)
      {
         // tZQCAL has 100ps resolution, first multiply by 100 to convert resolution to 1ps,
         // then convert to XO_PERIOD. Rounding up using div_ceil function which rounds up
         // any decimal value to the next integer.
         BIMC_Wait_Timer_Setup ((DDR_CHANNEL)ch_1hot, WAIT_XO_CLOCK,
                                  (div_ceil((ddr->cdt_params.lpddr.tZQCAL * 100), XO_PERIOD_IN_PS)));

         for (cs = 0; cs < 2; cs++)
         {
            if ((chip_select >> cs) & 0x1)
            {
#if defined(DSF_LPDDR3)
            HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, ZQCAL_LONG, CS_1HOT(cs), 1);
            while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, ZQCAL_LONG));
#else  // LPDDR4
            HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, ZQCAL_START, CS_1HOT(cs), 1);
            while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, ZQCAL_START));
#endif // defined(LPDDR3)
            }
         }

         // ZQCAL_LATCH doesnot need wait timer. tZQLAT timing is already taken care while
         // executing ZQCAL_LATCH. Hence set the wait timer to 0.
         BIMC_Wait_Timer_Setup ((DDR_CHANNEL)ch_1hot, WAIT_XO_CLOCK, 0);

// only for LPDDR4
#if defined(DSF_LPDDR3)
         // no need to do anything
#else   //LPDDR4
         HWIO_OUTXF2 (reg_offset_shke, SHKE_DRAM_MANUAL_0, RANK_SEL, ZQCAL_LATCH, chip_select, 1);
         while (HWIO_INXF (reg_offset_shke, SHKE_DRAM_MANUAL_0, ZQCAL_LATCH));
#endif //defined(LPDDR3)
      }
   }
}


//================================================================================================//
// Enter Deep Power Down
//================================================================================================//
boolean BIMC_Enter_Deep_Power_Down (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
    return FALSE;
}

//================================================================================================//
// Exit Deep Power Down
//================================================================================================//
boolean BIMC_Exit_Deep_Power_Down (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
    return FALSE;
}

//================================================================================================//
// Power collapse pre-exit sequence 
//================================================================================================//
void BIMC_Pre_Exit_Power_Collapse (DDR_STRUCT *ddr, DDR_CHANNEL channel)
{
  // Device reset register in DDRSS gets reset during power collapse. Hence set this register
   // to drive reset deasserted to the device before unfreezing the IOs.
   HWIO_OUTX (DDR_PHY_SS_BASE + SEQ_DDR_SS_DDR_REG_DDR_SS_REGS_OFFSET, DDR_SS_REGS_RESET_CMD, 1);
}



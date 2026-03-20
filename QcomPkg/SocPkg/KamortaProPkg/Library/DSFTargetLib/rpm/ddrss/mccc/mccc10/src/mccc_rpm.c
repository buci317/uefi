 /****************************************************************************

 QUALCOMM Proprietary Design Data

 Copyright (c) 2016, Qualcomm Technologies Incorporated. All rights reserved.

 ****************************************************************************/

/*==============================================================================

                                EDIT HISTORY



$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/mccc/mccc10/src/mccc_rpm.c#1 $

$DateTime: 2024/04/15 11:49:10 $

$Author: skavati $

================================================================================*/



#include "mccc_rpm.h"

#include "ddrss_rpm.h"



 

 



// Power Collapse Entry

boolean MCCC_Enter_Power_Collapse(DDR_STRUCT *ddr, DDR_CHANNEL channel)

{

   uint8  ch              = 0;

   

   // Disable MCCC clocks

   for (ch = 0; ch < NUM_CH; ch++)

   {

      if (channel>>ch & 0x1)

      {

         // Disable mccc_clk

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_MC_CLK_CBCR, CLK_ENABLE, 0);

         

         // Disable mc_clk

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_CLK_CBCR, CLK_ENABLE, 0);

      }

   }

   

   return TRUE;

}





// Power Collapse Exit

boolean MCCC_Exit_Power_Collapse(DDR_STRUCT *ddr, DDR_CHANNEL channel)

{



   uint8  ch              = 0;



   // Channel CSR config

   for (ch = 0; ch < NUM_CH; ch++)

   {

      if (channel>>ch & 0x1)

      {

         // Enable mc_clk

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_CLK_CBCR, CLK_ENABLE, 1);

         

         // Enable mccc_clk

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_MC_CLK_CBCR, CLK_ENABLE, 1);



         // Mask External Freq Switch Req & Acks

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE1, FREQ_SWITCH_STATE_REQ_MASK, 1);

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE1, FREQ_SWITCH_STATE_ACK0_MASK, 1);

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE1, FREQ_SWITCH_STATE_ACK1_MASK, 1);



         // SW Override Update

         HWIO_OUTX (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE_UPDATE, 1);



         // Clear SW Override Update

         HWIO_OUTX (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE_UPDATE, 0);

      }

   }



   // Common CSR config

   // Enable Task Mask Cfg0. Mask all tasks but SSP. Force SSP update.

   HWIO_OUTXF (REG_OFFSET_MCCC, MCCC_REGS_TASK_MASK_CFG0, ENABLE, 1);



   // Remove all Cross-Channel states except final state 15

   HWIO_OUTX (REG_OFFSET_MCCC, MCCC_REGS_FREQ_SWITCH_STATE_EXIT_COND, MCCC_INT_FREQ_SWITCH_STATE_EXIT_COND_CFG);





   // Frequency Switch Start

   // Program Update bit to 1 to start internal frequency switch

   HWIO_OUTX (REG_OFFSET_MCCC, MCCC_REGS_FREQ_SWITCH_UPDATE, 1);



   //Poll Update bit. 0 when freq switch complete

   while (HWIO_INX (REG_OFFSET_MCCC, MCCC_REGS_FREQ_SWITCH_UPDATE));

   // Frequency Switch End





   // Channel CSR config

   for (ch = 0; ch < NUM_CH; ch++)

   {

      if (channel>>ch & 0x1)

      {

         // Unmask External Freq Switch Req & Acks

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE1, FREQ_SWITCH_STATE_REQ_MASK, 0);

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE1, FREQ_SWITCH_STATE_ACK0_MASK, 0);

         HWIO_OUTXF (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE1, FREQ_SWITCH_STATE_ACK1_MASK, 0);



         // SW Override Update

         HWIO_OUTX (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE_UPDATE, 1);



         // Clear SW Override Update

         HWIO_OUTX (REG_OFFSET_MCCC_CH(ch), MCCC_CH_REGS_SW_OVERRIDE_UPDATE, 0);

      }

   }



   // Common CSR config

   // Disable Task Mask Cfg0.

   HWIO_OUTXF (REG_OFFSET_MCCC, MCCC_REGS_TASK_MASK_CFG0, ENABLE, 0);



   // Reconfigure Cross-Channel states

   HWIO_OUTX (REG_OFFSET_MCCC, MCCC_REGS_FREQ_SWITCH_STATE_EXIT_COND, MCCC_INIT_FREQ_SWITCH_STATE_EXIT_COND_CFG);

   

  return TRUE;

}

 





boolean MCCC_Pre_Clock_Switch(DDR_STRUCT *ddr, DDR_CHANNEL channel)

{

   uint32 new_period_ps   = 0;

   uint32 new_clk_khz;

   

   new_clk_khz = ddr->misc.new_clk_in_kHz;



   new_period_ps = CONVERT_CYC_TO_PS / new_clk_khz; //unit in ps



   //printf("DSF_DV: new_period_ps = %d\n",new_period_ps);

   // Program the new period

   HWIO_OUTX (REG_OFFSET_MCCC, MCCC_REGS_CLK_PERIOD, new_period_ps);



  return TRUE;

}





boolean MCCC_Clock_Switch(DDR_STRUCT *ddr, DDR_CHANNEL channel)

{



   // Program Update bit to 1 to start frequency switch

   HWIO_OUTX (REG_OFFSET_MCCC, MCCC_REGS_FREQ_SWITCH_UPDATE, 1);



   //Poll Update bit. 0 when freq switch complete

   //printf("DSF_DV: Polling for MCCC_REGS_FREQ_SWITCH_UPDATE start\n");

   while (HWIO_INX (REG_OFFSET_MCCC, MCCC_REGS_FREQ_SWITCH_UPDATE));

   //printf("DSF_DV: Polling for MCCC_REGS_FREQ_SWITCH_UPDATE end\n");



  return TRUE;

}





boolean MCCC_Post_Clock_Switch(DDR_STRUCT *ddr, DDR_CHANNEL channel)

{

  // Empty for now; use for any needed optimizations

  return TRUE;

}







// May need pre and post voltage switch to remove stages of supper buffer. This to be experimented with post SOD. Code to be ready for P4 (2/20)

boolean MCCC_Pre_Voltage_Switch(DDR_STRUCT *ddr, DDR_CHANNEL channel)

{

  // Empty for now; use for any needed optimizations

  return TRUE;

}





boolean MCCC_Post_Voltage_Switch(DDR_STRUCT *ddr, DDR_CHANNEL channel)

{

  // Empty for now; use for any needed optimizations

  return TRUE;

}






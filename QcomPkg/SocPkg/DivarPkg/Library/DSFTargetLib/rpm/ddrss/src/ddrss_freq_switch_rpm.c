/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/rpm/ddrss/src/ddrss_freq_switch_rpm.c#2 $
$DateTime: 2021/07/06 07:58:40 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/07/14   ejose        Initial version
================================================================================*/

#include "ddrss_rpm.h"


//================================================================================================//
// DDR Pre-Clock Frequency Switch
//================================================================================================//
boolean HAL_DDR_Pre_Clock_Switch (DDR_STRUCT *ddr, DDR_CHANNEL channel, uint32 curr_clk_khz,
                                  uint32 new_clk_khz)
{
   //printf("DSF_DV: HAL_DDR_Pre_Clock_Switch start\n");

   uint8 new_clk_idx = 0;
   uint8 ch = 0;
   uint8 ddrcc_target_pll = 0;
   
   ddr->misc.new_clk_in_kHz = new_clk_khz;
   //printf("DSF_DV: curr_clk_khz = %d new_clk_khz = %d\n",curr_clk_khz,new_clk_khz); 

   // get the clk index in clock plan
   for (new_clk_idx = 0; new_clk_idx < ddr->misc.ddr_num_clock_levels; new_clk_idx++)
   {
      if (new_clk_khz <= ddr->misc.clock_plan[new_clk_idx].clk_freq_in_khz)
         break;
   }
   
   //printf("DSF_DV: new_clk_idx = %d\n",new_clk_idx);    
   // Set up the MCCC to do the clock switch
   //printf("DSF_DV: MCCC_Pre_Clock_Switch start\n"); 
   MCCC_Pre_Clock_Switch(ddr, channel);
#if defined(DSF_LPDDR3)
   BIMC_Pre_Clock_Switch_lpddr3 (ddr, channel);
#else //LPDDR4
   BIMC_Pre_Clock_Switch_lpddr4 (ddr, channel);
#endif //LPDDR3   
   // Turn on cfg clock before accessing DDRCC CSRs
   //printf("DSF_DV: ddr_external_set_ddrss_cfg_clk  TRUE start\n"); 
   ddr_external_set_ddrss_cfg_clk (TRUE);
   //printf("DSF_DV: ddr_external_set_ddrss_cfg_clk TRUE end\n"); 

    // added for Strait, DDRCC PHY and UFS issue where DDRCC PHY refgen clk was not getting vote from HW and have to prog in this reg
    if (ddr->misc.clock_plan[new_clk_idx].clk_mode == 1) 
    {
    HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG,  PLL_REFGEN_SW_OVRD_VAL, 1);
    }
 

   // Check if the clock mode is DDRCC to configure DDRCC PLLs
   if (ddr->misc.clock_plan[new_clk_idx].clk_mode == 1)
   {

     //ryelure for (ch = 0; ch < NUM_CH; ch++)
      for (ch = 0; ch < 1; ch++)
      {
         if ((channel >> ch) & 0x1)
         {
           
            // Check for legacy mode in the previous transaction
            if (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_MCCC_TOP_CFG, MCCC_LEGACY_CLK_MODE) == 0x1)
            { 
               ddrcc_target_pll = 0;
            }
            else
            {                               
               ddrcc_target_pll =  ! (HWIO_INXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET,
                                   DDR_CC_DDRCC_PLLCTRL_STATUS, ACTIVE_PLL));
            }

            // Execute target-specific sequence to program the PLLs in the DDRCC.
            // Target-specific code, as DDRCC PLL programming characteristics and CSRs
            // are different across targets. Targets 8992 and 8994 are the same, 8996 is different.
            // Sequence is in target_config.c

         }
      }
   }
 
   for (ch = 0; ch < NUM_CH; ch++)
   {
      if ((channel >> ch) & 0x1)
      { 
   	//printf("DSF_DV: DDR_CC_Pre_Clock_Switch start ch = %d\n",ch); 
        DDR_CC_Pre_Clock_Switch(ddr, ch, new_clk_idx, ddrcc_target_pll);
   	//printf("DSF_DV: DDR_CC_Pre_Clock_Switch end ch = %d\n",ch); 
      }
   }

   //printf("DSF_DV: HAL_DDR_Pre_Clock_Switch end\n"); 
   return TRUE;
}

//================================================================================================//
// DDR Clock Frequency Switch
//================================================================================================//
boolean HAL_DDR_Clock_Switch(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint32 curr_clk_khz,
                                 uint32 new_clk_khz)
{
   boolean return_value;
   //printf("DSF_DV: HAL_DDR_Clock_Switch start\n"); 
   
   // Call the MCCC to do the actual clock switch
   //printf("DSF_DV: curr_clk_khz = %d new_clk_khz = %d\n", curr_clk_khz,new_clk_khz); 
   //printf("DSF_DV: MCCC_Clock_Switch start\n"); 
   return_value = MCCC_Clock_Switch(ddr, channel);
   //printf("DSF_DV: MCCC_Clock_Switch end\n"); 
   
   //printf("DSF_DV: HAL_DDR_Clock_Switch end\n"); 
   return return_value;
}

//================================================================================================//
// DDR Post-Clock Frequency Switch
//================================================================================================//
boolean HAL_DDR_Post_Clock_Switch (DDR_STRUCT *ddr, DDR_CHANNEL channel, uint32 curr_clk_khz,
                                   uint32 new_clk_khz)
{
   uint8 new_clk_idx = 0;
   uint8 ch = 0;

   //printf("DSF_DV: HAL_DDR_Post_Clock_Switch start\n");
   //printf("DSF_DV: curr_clk_khz = %d new_clk_khz = %d\n",curr_clk_khz,new_clk_khz); 
   // get the clk index in clock plan
   for (new_clk_idx = 0; new_clk_idx < ddr->misc.ddr_num_clock_levels; new_clk_idx++)
   {
      if (new_clk_khz <= ddr->misc.clock_plan[new_clk_idx].clk_freq_in_khz)
         break;
   }
   
   for (ch = 0; ch < NUM_CH; ch++)
   {
      if ((channel >> ch) & 0x1)
      { 
   	//printf("DSF_DV: DDR_Post_Clock_Switch start ch = %d\n", ch); 
        DDR_CC_Post_Clock_Switch(ddr, ch, new_clk_idx);
   	//printf("DSF_DV: DDR_Post_Clock_Switch end ch = %d\n", ch); 
      }
   }
   
   //printf("DSF_DV: ddr_external_set_ddrss_cfg_clk FALSE start\n"); 
   ddr_external_set_ddrss_cfg_clk (FALSE);

#if defined(DSF_LPDDR3)   
   BIMC_Post_Clock_Switch_lpddr3 (ddr,channel);
#else //LPDDR4
   BIMC_Post_Clock_Switch_lpddr4 (ddr,channel);
#endif

   MCCC_Post_Clock_Switch(ddr, channel);
   //printf("DSF_DV: MCCC_Post_Clock_Switch end\n"); 
   
   // Save the new clock frequency as the current clock frequency
   ddr->misc.current_clk_in_kHz = ddr->misc.new_clk_in_kHz;
   //printf("DSF_DV: HAL_DDR_Post_Clock_Switch end\n"); 

   return TRUE;
}

//================================================================================================//
// DDR Pre-Voltage Switch
//================================================================================================//
boolean HAL_DDR_Pre_Voltage_Switch(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint32 curr_volt_level,
                                   uint32 new_volt_level)
{
   boolean return_value;
   
   // Call the MCCC to do pre-voltage-switch adjustments
   return_value = MCCC_Pre_Voltage_Switch(ddr, channel);
   
   return return_value;
}

//================================================================================================//
// DDR Pre-Voltage Switch
//================================================================================================//
boolean HAL_DDR_Post_Voltage_Switch(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint32 curr_volt_level,
                                    uint32 new_volt_level)
{
   boolean return_value;
   
   // Call the MCCC to do post-voltage-switch adjustments
   return_value = MCCC_Post_Voltage_Switch(ddr, channel);
   
   return return_value;
}




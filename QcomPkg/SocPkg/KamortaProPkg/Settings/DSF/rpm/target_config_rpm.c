/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/sacharyy.boot.xf.4.1.boot_kamorta_tip_test_1/QcomPkg/SocPkg/KamortaPkg/Settings/DSF/rpm/target_config_rpm.c#2 $
$DateTime: 2024/04/24 04:24:25 $
$Author: sacharyy $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/11/14   arindamm     Initial creation for 8994 V1-only code.
================================================================================*/

#include "ddrss_rpm.h"
#include "target_config_rpm.h"


uint8 dll_analog_freq_range[]= {
   15 ,  /*  <300MHz  */
   6,  /*  <400MHz  */   
   4 ,  /*  <500MHz  */
   2 ,  /*  <700MHz  */
   1    /*  < 1.89GHz  */
};

uint32 dll_analog_freq_range_table[]    = {598000,798000,1398000,1980000,2200000}; //mannar changed at 31 jully as per phy/soc team ;
uint8  dll_analog_freq_range_table_size = sizeof(dll_analog_freq_range_table)/sizeof(uint8);



/* =============================================================================
**  Function : DDR_CC_Pre_Clock_Switch
** =============================================================================
*/
/**
*   @brief
*   DDRCC PLL programming in the pre-clock-switch routine. Platform-specific code,
*   as DDRCC PLL programming characteristics and CSRs are different across targets.
*   Targets 8992 and 8994 are the same, 8996 is different.
*
*   @param[in]  ddr              Pointer to ddr conifiguration struct
*   @param[in]  new_clk_index    Index into the clock plan structure corresponding to the requested frequency.
*   @param[in]  ddrcc_target_pll Parameter that selects which PLL to program.
*
*   @retval  None.
*
*   @dependencies
*   None
*
*   @sideeffects
*   None
*
*   @sa
*   None
*/

//================================================================================================//
// Based on Freq_Switch_Params band, get an index for selecting in Freq_Switch_Params table
//================================================================================================//
uint8 DDRCC_dll_analog_freq_range_table_Index (DDR_STRUCT *ddr, uint32 clk_freq_khz)
{
   uint8 clk_idx = 0;

   for (clk_idx = 0; (clk_idx < dll_analog_freq_range_table_size); clk_idx++)
   {
      if (clk_freq_khz <= dll_analog_freq_range_table[clk_idx])
         break;
   }

   return clk_idx;
}

void DDR_CC_Pre_Clock_Switch(DDR_STRUCT *ddr, uint8 ch, uint8 new_clk_idx, uint8 ddrcc_target_pll)
{
        uint8  dll_params_idx;
        uint32 new_clk_khz;
        uint32 period;
        uint32 period_7_0;
        uint32 period_31_8;

        new_clk_khz = ddr->misc.clock_plan[new_clk_idx].clk_freq_in_khz;
        //printf("DSF_DV: DDR_CC_Pre_Clock_Switch new_clk_idx = %d new_clk_khz = %d\n", new_clk_idx, new_clk_khz);
        dll_params_idx  = DDRCC_dll_analog_freq_range_table_Index (ddr, new_clk_khz);
        period = (CONVERT_CYC_TO_PS / new_clk_khz);
        period_7_0  = period & 0xFF;
        period_31_8 = period>>8;
        //printf("DSF_DV: DDR_CC_Pre_Clock_Switch period_7_0 = %d, period_31_8 = %d\n",period_7_0,period_31_8);
        
        //set legacy/non-legacy mode
        HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_MCCC_TOP_CFG, MCCC_LEGACY_CLK_MODE, 
                                !ddr->misc.clock_plan[new_clk_idx].clk_mode);
                                
        //set the clock ratio
        HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_PLLCTRL_GCC_CTRL, MC_QFI_FREQ_RATIO, 
                                ddr->misc.clock_plan[new_clk_idx].clk_ratio);                        
        
        //set period
        HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG,  DDRCC_QFI_FPM_PERIOD, period_7_0);
        HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_FPM_PERIOD,DDRCC_QFI_FPM_PERIOD, period_31_8);
        
        
    if (ddr->misc.clock_plan[new_clk_idx].clk_mode == 1) 
    {
      // Enable DDRCC PLL refernece generator
      HWIO_OUTXF2 (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL0_BIAS_ENABLE, PLL1_BIAS_ENABLE, 1, 1);
        
		if (ddrcc_target_pll)
		{
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_SYSCLK_EN_RESET,0x1);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_SYSCLK_EN_RESET,0x0);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_DEC_START,
					  ddr->misc.clock_plan[new_clk_idx].pll_dec_start);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_DIV_FRAC_START3,
					   ddr->misc.clock_plan[new_clk_idx].pll_div_frac_start3);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_PLLLOCK_CMP1,
					   ddr->misc.clock_plan[new_clk_idx].pll_plllock_cmp1);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_PLLLOCK_CMP2,
					   ddr->misc.clock_plan[new_clk_idx].pll_plllock_cmp2);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_VCO_COUNT1,
					   ddr->misc.clock_plan[new_clk_idx].pll_vco_count1);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_VCO_COUNT2,
					   ddr->misc.clock_plan[new_clk_idx].pll_vco_count2);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_PLL_LPF2_POSTDIV,
					   ddr->misc.clock_plan[new_clk_idx].pll_pll_lpf2_postdiv);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_KVCO_CODE,
					   ddr->misc.clock_plan[new_clk_idx].pll_kvco_code);				   			   
          HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_PHYDLL1_ANALOG_CFG0, FREQRANGE,
                      dll_analog_freq_range[dll_params_idx]);
		} 
		else 
		{
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_SYSCLK_EN_RESET,0x1);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_SYSCLK_EN_RESET,0x0);	
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_DEC_START,
					  ddr->misc.clock_plan[new_clk_idx].pll_dec_start);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_DIV_FRAC_START3,
					   ddr->misc.clock_plan[new_clk_idx].pll_div_frac_start3);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_PLLLOCK_CMP1,
					   ddr->misc.clock_plan[new_clk_idx].pll_plllock_cmp1);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_PLLLOCK_CMP2,
					   ddr->misc.clock_plan[new_clk_idx].pll_plllock_cmp2);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_VCO_COUNT1,
					   ddr->misc.clock_plan[new_clk_idx].pll_vco_count1);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_VCO_COUNT2,
					   ddr->misc.clock_plan[new_clk_idx].pll_vco_count2);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_PLL_LPF2_POSTDIV,
					   ddr->misc.clock_plan[new_clk_idx].pll_pll_lpf2_postdiv);
			HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_KVCO_CODE,
					   ddr->misc.clock_plan[new_clk_idx].pll_kvco_code);
			HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_PHYDLL0_ANALOG_CFG0, FREQRANGE,
					   dll_analog_freq_range[dll_params_idx]);				   
		}
          

    }
}

void DDR_CC_Post_Clock_Switch(DDR_STRUCT *ddr, uint8 ch, uint8 new_clk_idx)
{
    if (ddr->misc.clock_plan[new_clk_idx].clk_mode == 0) 
    {
        // Disable DDRCC reference generator
        HWIO_OUTXF2 (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL0_BIAS_ENABLE, PLL1_BIAS_ENABLE, 0, 0);
    }
}


/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Settings/DSF/rpm/target_config_rpm.c#3 $
$DateTime: 2021/07/06 07:58:40 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/11/14   arindamm     Initial creation for 8994 V1-only code.
================================================================================*/

#include "ddrss_rpm.h"
#include "target_config_rpm.h"
//#include "ddrss.h" //ryelure se_mode

uint8 dll_analog_freq_range[]= {
   15 ,  /*  <300MHz  */
   6,  /*  <400MHz  */   
   4 ,  /*  <500MHz  */
   2 ,  /*  <700MHz  */
   1    /*  < 1.89GHz  */
};

//uint32 dll_analog_freq_range_table[]    = {598000,798000,988000,1399000,1890000,}; //Nicobar Change //{300000, 400000, 500000, 700000, 1890000};
//uint32 dll_analog_freq_range_table[]    = {300000, 400000, 500000, 700000, 2200000}; //Mananr  Nicobar Change //{300000, 400000, 500000, 700000, 1890000};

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
        uint32 curr_clk_khz;//18 aug lpddr4y 
        uint32 period;
        uint32 period_7_0;
        uint32 period_31_8;
        uint32 reg_offset_ddr_phy_ch = REG_OFFSET_DDR_PHY_CH(ch) +  DDR_CC_OFFSET; 

        new_clk_khz = ddr->misc.clock_plan[new_clk_idx].clk_freq_in_khz;
        curr_clk_khz = ddr->misc.current_clk_in_kHz; //lpddr4y 18 aug
   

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
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_SYSCLK_EN_RESET,0x1);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_SYSCLK_EN_RESET,0x0);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_DEC_START,
//				  ddr->misc.clock_plan[new_clk_idx].pll_dec_start);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_DIV_FRAC_START3,
//				   ddr->misc.clock_plan[new_clk_idx].pll_div_frac_start3);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_PLLLOCK_CMP1,
//				   ddr->misc.clock_plan[new_clk_idx].pll_plllock_cmp1);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_PLLLOCK_CMP2,
//				   ddr->misc.clock_plan[new_clk_idx].pll_plllock_cmp2);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_VCO_COUNT1,
//				   ddr->misc.clock_plan[new_clk_idx].pll_vco_count1);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_VCO_COUNT2,
//				   ddr->misc.clock_plan[new_clk_idx].pll_vco_count2);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_PLL_LPF2_POSTDIV,
//				   ddr->misc.clock_plan[new_clk_idx].pll_pll_lpf2_postdiv);
//		HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL1_KVCO_CODE,
//				   ddr->misc.clock_plan[new_clk_idx].pll_kvco_code);				   			   
//      HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_PHYDLL1_ANALOG_CFG0, FREQRANGE,
             //         dll_analog_freq_range[dll_params_idx]);
          HWIO_OUTXF (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_PHYDLL1_ANALOG_CFG0, FREQRANGE,
                      dll_analog_freq_range[dll_params_idx]);
          HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_CLOCK_INVERTERS_1,
                    ddr->misc.clock_plan[new_clk_idx].clock_inverters);
          //HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_CLOCK_INVERTERS,
          //          ddr->misc.clock_plan[new_clk_idx].clock_inverters);
          //HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_PLL_PROP_GAIN_RATE_1,
          //          ddr->misc.clock_plan[new_clk_idx].pll_prop_gain_rate_1);
          HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_PLL_OUTDIV_RATE,
                     ddr->misc.clock_plan[new_clk_idx].pll_outdiv_rate);
          HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_PLL_LOCKDET_RATE_1,
                     ddr->misc.clock_plan[new_clk_idx].pll_lockdet_rate_1);
          HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_DECIMAL_DIV_START,
                     ddr->misc.clock_plan[new_clk_idx].decimal_div_start);
          HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_FRAC_DIV_START_LOW,
                     ddr->misc.clock_plan[new_clk_idx].frac_div_start_low);
          HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_FRAC_DIV_START_MID,
                     ddr->misc.clock_plan[new_clk_idx].frac_div_start_mid);
          HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL1_FRAC_DIV_START_HIGH,
                     ddr->misc.clock_plan[new_clk_idx].frac_div_start_high);

		} 
		else 
		{
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_SYSCLK_EN_RESET,0x1);
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_SYSCLK_EN_RESET,0x0);	
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_DEC_START,
	//			  ddr->misc.clock_plan[new_clk_idx].pll_dec_start);
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_DIV_FRAC_START3,
	//			   ddr->misc.clock_plan[new_clk_idx].pll_div_frac_start3);
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_PLLLOCK_CMP1,
	//			   ddr->misc.clock_plan[new_clk_idx].pll_plllock_cmp1);
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_PLLLOCK_CMP2,
	//			   ddr->misc.clock_plan[new_clk_idx].pll_plllock_cmp2);
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_VCO_COUNT1,
	//			   ddr->misc.clock_plan[new_clk_idx].pll_vco_count1);
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_VCO_COUNT2,
	//			   ddr->misc.clock_plan[new_clk_idx].pll_vco_count2);
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_PLL_LPF2_POSTDIV,
	//			   ddr->misc.clock_plan[new_clk_idx].pll_pll_lpf2_postdiv);
	//	HWIO_OUTX (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_SDPLL0_KVCO_CODE,
	//			   ddr->misc.clock_plan[new_clk_idx].pll_kvco_code);
	//	HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_PHYDLL0_ANALOG_CFG0, FREQRANGE,
	//			   dll_analog_freq_range[dll_params_idx]);				   
        HWIO_OUTXF (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_PHYDLL0_ANALOG_CFG0, FREQRANGE,
                   dll_analog_freq_range[dll_params_idx]);
        HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_CLOCK_INVERTERS_1,
                    ddr->misc.clock_plan[new_clk_idx].clock_inverters);
        //HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_CLOCK_INVERTERS,
        //          ddr->misc.clock_plan[new_clk_idx].clock_inverters);
        //HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_PLL_PROP_GAIN_RATE_1,
        //          ddr->misc.clock_plan[new_clk_idx].pll_prop_gain_rate_1);
        HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_PLL_OUTDIV_RATE,
                   ddr->misc.clock_plan[new_clk_idx].pll_outdiv_rate);
        HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_PLL_LOCKDET_RATE_1,
                   ddr->misc.clock_plan[new_clk_idx].pll_lockdet_rate_1);
        HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_DECIMAL_DIV_START,
                   ddr->misc.clock_plan[new_clk_idx].decimal_div_start);
        HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_FRAC_DIV_START_LOW,
                   ddr->misc.clock_plan[new_clk_idx].frac_div_start_low);
        HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_FRAC_DIV_START_MID,
                   ddr->misc.clock_plan[new_clk_idx].frac_div_start_mid);
        HWIO_OUTX (reg_offset_ddr_phy_ch, DDR_CC_DDRCC_QLINKPLL0_FRAC_DIV_START_HIGH,
                   ddr->misc.clock_plan[new_clk_idx].frac_div_start_high);

		}
        DDRPHY_PLL_FREQ_Config(ch, new_clk_khz, ddrcc_target_pll);  

    }

 #if DSF_LPDDR4Y_SUPPORTED  
//if(ddr->extended_cdt_runtime.lpddr4y_support & LPDDR4Y_SINGLE_ENDED_WRITE_DQS)  //dinesh
if(ddr->extended_cdt_runtime.lpddr4y_support & LPDDR4Y_SINGLE_ENDED_CLOCK)
{
    HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
             AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, ALL_CAs);

    if (curr_clk_khz < 230000)
    {
    HWIO_OUTX (BROADCAST_BASE,DDR_PHY_DDRPHY_CDCEXT_RDT2_LP4Y_0_CTL_CFG,  0x00000919 );
    HWIO_OUTX (BROADCAST_BASE,DDR_PHY_DDRPHY_CDCEXT_RDT2_LP4Y_1_CTL_CFG,  0x00000919 );
    HWIO_OUTX (BROADCAST_BASE,DDR_PHY_DDRPHY_CDCEXT_RDT2_LP4Y_2_CTL_CFG,  0x00000919 );
    }
   
    HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
             AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, PHY_BC_DISABLE);
    
}
 #endif
}

void DDRPHY_PLL_FREQ_Config (uint8 ch, uint32 clk_freq_khz, uint8 pll_sel)
{
    uint32 ddrcc_base_addr        =0;
    ddrcc_base_addr      =REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET ;

    uint32 VCO_CONFIG_1          = 0;
    //uint32 ANALOG_CONTROLS_FIVE_1= 1;
    //uint32 FAST_PWRUP            = 0;
    //uint32 FREQ_DETECT_THRESH    = 0;
    //uint32 FREQ_DET_REFCLK_HIGH  = 0;
    //uint32 FREQ_DET_REFCLK_LOW   = 0;
    uint32 FREQ_DET_PLLCLK_HIGH  = 0;
    uint32 FREQ_DET_PLLCLK_LOW   = 0;
    uint32 pll_freq_in_khz;
    //uint32 request;
    uint32 outdiv;

        // printf("DSF_DV: DDRPHY_PLL_FREQ_Config clk_freq_khz = %d",clk_freq_khz);
   
         
		    if(clk_freq_khz < 250000)
            {
                  outdiv = 4;
            }
            else if(clk_freq_khz < 550000)
            {
                  outdiv = 2;
            }
            else
            {
                  outdiv = 1;
            }
		 
			 /*Calculating the VCO frequency based on requested frequency*/
            pll_freq_in_khz = clk_freq_khz * outdiv;

       if (pll_freq_in_khz > 1520000)
	   {
               VCO_CONFIG_1 = 0;
       }
       else
       {
               VCO_CONFIG_1 = 8;
       }
if ((clk_freq_khz >= 200000) && (clk_freq_khz <= 220000) ) {
         FREQ_DET_PLLCLK_HIGH = 0x00000005;
         FREQ_DET_PLLCLK_LOW = 0x00000034;
} else if ((clk_freq_khz >= 300000) && (clk_freq_khz <=330000) ) {
         FREQ_DET_PLLCLK_HIGH = 0x00000003;
         FREQ_DET_PLLCLK_LOW = 0x000000E7;
} else if ((clk_freq_khz >= 450000) && (clk_freq_khz <= 453000) ) {
         FREQ_DET_PLLCLK_HIGH = 0x00000005;
         FREQ_DET_PLLCLK_LOW = 0x000000DF;
} else if ((clk_freq_khz >= 546000) && (clk_freq_khz <= 550000)) {
         FREQ_DET_PLLCLK_HIGH = 0x00000007;
         FREQ_DET_PLLCLK_LOW = 0x0000001F;
} else if ((clk_freq_khz >= 680000) && (clk_freq_khz <= 683000)) {  
         FREQ_DET_PLLCLK_HIGH = 0x00000004;
         FREQ_DET_PLLCLK_LOW = 0x0000006F;
} else if ((clk_freq_khz >= 767000) && (clk_freq_khz <= 770000)) {
         FREQ_DET_PLLCLK_HIGH = 0x00000004;
         FREQ_DET_PLLCLK_LOW = 0x000000FF;
} else if ((clk_freq_khz >= 1016000) && (clk_freq_khz <= 1020000)) {
         FREQ_DET_PLLCLK_HIGH = 0x00000006;
         FREQ_DET_PLLCLK_LOW = 0x0000009F;
} else if ((clk_freq_khz >= 1350000) && (clk_freq_khz <= 1355000)) {
         FREQ_DET_PLLCLK_HIGH = 0x00000008;
         FREQ_DET_PLLCLK_LOW = 0x000000CF;
} else if ((clk_freq_khz >= 1554000) && (clk_freq_khz <= 1559000)) {
         FREQ_DET_PLLCLK_HIGH = 0x0000000A;
         FREQ_DET_PLLCLK_LOW = 0x0000001F;
} else if ((clk_freq_khz >= 1800000) && (clk_freq_khz <= 1810000)) {
         FREQ_DET_PLLCLK_HIGH = 0x0000000B;
         FREQ_DET_PLLCLK_LOW = 0x000000BF;
} else if ((clk_freq_khz >= 2091000) && (clk_freq_khz <= 2094000)) {
         FREQ_DET_PLLCLK_HIGH = 0x0000000D;
         FREQ_DET_PLLCLK_LOW = 0x0000009F;
}

if(pll_sel==0) {
        
        HWIO_OUTX (ddrcc_base_addr, DDR_CC_DDRCC_QLINKPLL0_VCO_CONFIG_1, VCO_CONFIG_1);
        HWIO_OUTX (ddrcc_base_addr, DDR_CC_DDRCC_QLINKPLL0_FREQ_DET_PLLCLK_HIGH, FREQ_DET_PLLCLK_HIGH);
        HWIO_OUTX (ddrcc_base_addr, DDR_CC_DDRCC_QLINKPLL0_FREQ_DET_PLLCLK_LOW, FREQ_DET_PLLCLK_LOW);
    } 
    else {
        
        HWIO_OUTX (ddrcc_base_addr, DDR_CC_DDRCC_QLINKPLL1_VCO_CONFIG_1, VCO_CONFIG_1);
        HWIO_OUTX (ddrcc_base_addr, DDR_CC_DDRCC_QLINKPLL1_FREQ_DET_PLLCLK_HIGH, FREQ_DET_PLLCLK_HIGH);
        HWIO_OUTX (ddrcc_base_addr, DDR_CC_DDRCC_QLINKPLL1_FREQ_DET_PLLCLK_LOW, FREQ_DET_PLLCLK_LOW);
    }


}

void DDR_CC_Post_Clock_Switch(DDR_STRUCT *ddr, uint8 ch, uint8 new_clk_idx)
{
    if (ddr->misc.clock_plan[new_clk_idx].clk_mode == 0) 
    {
        // Disable DDRCC reference generator
        HWIO_OUTXF2 (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL0_BIAS_ENABLE, PLL1_BIAS_ENABLE, 0, 0);
       // added for Strait, DDRCC PHY and UFS issue where DDRCC PHY refgen clk was not getting vote from HW and have to prog in this reg
        HWIO_OUTXF (REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG,  PLL_REFGEN_SW_OVRD_VAL, 0);
    }
}


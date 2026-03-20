/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/rpm/ddrss/src/ddrss_rpm.c#3 $
$DateTime: 2021/07/06 07:58:40 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "ddrss_rpm.h"
#include "target_config_rpm.h"


/* Define a neat way to trigger a compile time error based on passed
 * expression evaluating being true or false */
#define COMPILE_TIME_ASSERTION(exp) ((void)sizeof(char[1 - 2*!!((exp)-1)]))




//================================================================================================//
// DDR Software Self Refresh Enter
//================================================================================================//
boolean HAL_DDR_Enter_Self_Refresh (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   BIMC_Enter_Self_Refresh (ddr, channel, chip_select);

   return TRUE;
}

//================================================================================================//
// DDR Software Self Refresh Exit
//================================================================================================//
boolean HAL_DDR_Exit_Self_Refresh (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   BIMC_Exit_Self_Refresh (ddr, channel, chip_select);

   return TRUE;
}

//================================================================================================//
// Enter Power Collapse
//================================================================================================//
boolean HAL_DDR_Enter_Power_Collapse(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_POWER_CLPS_MODE collapse_mode, 
                                     uint32 clk_freq_khz)
{
  //printf("DSF_DV: HAL_DDR enter power collapse start\n");  
    // uint32 platform_id           = 8998;
    
    if(collapse_mode == DDR_POWER_CLPS_MODE_BIMC_ONLY)
    {
        // Put DRAM into self-refresh
#if DSF_PASR_EN 
#if !defined(DSF_LPDDR3)
        BIMC_PASR(ddr, channel, (DDR_CHIPSELECT)ddr->misc.pasr_chip_select, 1);  //pasr entry
#endif
#endif

        BIMC_Enter_Power_Collapse (ddr, channel);
        
        // Turn on cfg clock before accessing DDRSS CSRs
        ddr_external_set_ddrss_cfg_clk (TRUE);
        
        // Enable clamps.
        ddr_mpm_config_ebi1_freeze_io(1); 

        // Turn on continuous GCC clock per channel 
        HWIO_OUTXF2 (REG_OFFSET_DPE(0), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x1, 0x1);
        HWIO_OUTXF (REG_OFFSET_DPE(0), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        // Turn on continuous GCC clock per channel 
        //HWIO_OUTXF2 (REG_OFFSET_DPE(1), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x1, 0x1);
        //HWIO_OUTXF (REG_OFFSET_DPE(1), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        
        // Modify band0 performance settings to utilize LPCDC
        DDR_PHY_hal_hpcdc_enable (0);

        // Perform FPM based SW frequency switch to load changes to PRFS registers
        //DDRSS_ddr_phy_sw_freq_switch_PC(ddr);
        
        // Turn off continuous GCC clock per channel 
        HWIO_OUTXF2 (REG_OFFSET_DPE(0), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x0, 0x0);
        HWIO_OUTXF (REG_OFFSET_DPE(0), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        // Turn off continuous GCC clock per channel 
        //HWIO_OUTXF2 (REG_OFFSET_DPE(1), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x0, 0x0);
        //HWIO_OUTXF (REG_OFFSET_DPE(1), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);
        


        // Turn off cfg clock after accessing DDRSS CSRs
        ddr_external_set_ddrss_cfg_clk (FALSE);
			
        // Collapse MCCC when you collapse the BIMC
        MCCC_Enter_Power_Collapse(ddr, channel);
    }
    
    if(collapse_mode == DDR_POWER_CLPS_MODE_PHY_ONLY)
    { 
        // Turn on cfg clock before accessing DDRSS CSRs
        ddr_external_set_ddrss_cfg_clk (TRUE);

        // Call the DDR PHY Pre collapse routine
        DDR_PHY_rtn_pcc_pre_collapse (ddr);      

        // Turn off cfg clock after accessing DDRSS CSRs
        ddr_external_set_ddrss_cfg_clk (FALSE);
    }
    //printf("DSF_DV: HAL_DDR_enter_power_collapse  end \n");
    
    return TRUE;
}

//================================================================================================//
// Exit Power Collapse
//================================================================================================//
volatile int g_while = 1;   
boolean HAL_DDR_Exit_Power_Collapse(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_POWER_CLPS_MODE collapse_mode, 
                                    uint32 clk_freq_khz)
{    
    uint32 chan;
   // uint32 platform_id           = 8998;
   
    // Start forcing QFI clock to stay on
    HWIO_OUTX (REG_OFFSET_DPE(0), DPE_CONFIG_6, 0x77);
    HWIO_OUTX (REG_OFFSET_DPE(0), DPE_CONFIG_4, 0x01);
    //HWIO_OUTX (REG_OFFSET_DPE(1), DPE_CONFIG_6, 0x77);
    //HWIO_OUTX (REG_OFFSET_DPE(1), DPE_CONFIG_4, 0x01);
        
    // Restore MCCC before restoring anything else.  It's OK if you do this twice.
    MCCC_Exit_Power_Collapse(ddr, channel);
    
    // Stop forcing QFI clock to stay on
    HWIO_OUTX (REG_OFFSET_DPE(0), DPE_CONFIG_6, 0x00);
    HWIO_OUTX (REG_OFFSET_DPE(0), DPE_CONFIG_4, 0x01);
    //HWIO_OUTX (REG_OFFSET_DPE(1), DPE_CONFIG_6, 0x00);
   // HWIO_OUTX (REG_OFFSET_DPE(1), DPE_CONFIG_4, 0x01);
		
    if(collapse_mode == DDR_POWER_CLPS_MODE_BIMC_ONLY)
    {
        // Turn on cfg clock before accessing DDRSS CSRs
        ddr_external_set_ddrss_cfg_clk (TRUE);

        // Turn on continuous GCC clock per channel 
        HWIO_OUTXF2 (REG_OFFSET_DPE(0), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x1, 0x1);
        HWIO_OUTXF (REG_OFFSET_DPE(0), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        //enable HPCDC master clock
        DDR_PHY_hal_hpcdc_enable (1);     
        
        DDRSS_device_reset_cmd();   // LPDDR4 :Device reset register in DDRSS gets reset during power collapse.
        
        // Disable clamps.
        ddr_mpm_config_ebi1_freeze_io(0);
        


        // Turn on continuous GCC clock per channel 
        //HWIO_OUTXF2 (REG_OFFSET_DPE(1), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x1, 0x1);
        //HWIO_OUTXF (REG_OFFSET_DPE(1), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        
        // Perform FPM based SW frequency switch to load changes to PRFS registers
        //DDRSS_ddr_phy_sw_freq_switch_PC(ddr);

        // Turn off continuous GCC clock per channel 
        HWIO_OUTXF2 (REG_OFFSET_DPE(0), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x0, 0x0);
        HWIO_OUTXF (REG_OFFSET_DPE(0), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        // Turn off continuous GCC clock per channel 
        //HWIO_OUTXF2 (REG_OFFSET_DPE(1), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x0, 0x0);
        //HWIO_OUTXF (REG_OFFSET_DPE(1), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);
        
        // Manual I/O calibration
        DDR_PHY_hal_rtn_pcc_iocal(ddr);
        
        // Turn off cfg clock after accessing DDRSS CSRs
        ddr_external_set_ddrss_cfg_clk (FALSE);
        
#if DSF_PERIODIC_TRAINING_EN
        // Restore the DTTS PXI control settings that do not get retained during power collapse.
		if(ddr->extended_cdt_runtime.periodic_training_enable)
		{
        for (chan = 0; chan < NUM_CH; chan++)
        {
            // Idle pattern when DTTS has the bus.
            HWIO_OUTXI(REG_OFFSET_DTTS(chan), DTTS_CFG_PXI_CA_CMD_TABLEn, 16, 
                               HWIO_INXI(REG_OFFSET_DTTS_SRAM(chan), DTTS_SRAM_DTTS_DSRAM_WORDn, 8));
            HWIO_OUTXI(REG_OFFSET_DTTS(chan), DTTS_CFG_PXI_CA_CMD_TABLEn, 17, 
                               HWIO_INXI(REG_OFFSET_DTTS_SRAM(chan), DTTS_SRAM_DTTS_DSRAM_WORDn, 9));
            HWIO_OUTXI(REG_OFFSET_DTTS(chan), DTTS_CFG_PXI_CA_CMD_TABLEn, 18, 
                               HWIO_INXI(REG_OFFSET_DTTS_SRAM(chan), DTTS_SRAM_DTTS_DSRAM_WORDn, 10));
            HWIO_OUTXI(REG_OFFSET_DTTS(chan), DTTS_CFG_PXI_CA_CMD_TABLEn, 19, 
                               HWIO_INXI(REG_OFFSET_DTTS_SRAM(chan), DTTS_SRAM_DTTS_DSRAM_WORDn, 11));
                               
            HWIO_OUTXI(REG_OFFSET_DTTS(chan), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 0, 
                               HWIO_INXI(REG_OFFSET_DTTS_SRAM(chan), DTTS_SRAM_DTTS_DSRAM_WORDn, 12));
            HWIO_OUTXI(REG_OFFSET_DTTS(chan), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 1, 
                               HWIO_INXI(REG_OFFSET_DTTS_SRAM(chan), DTTS_SRAM_DTTS_DSRAM_WORDn, 13));
                               
            HWIO_OUTXI(REG_OFFSET_DTTS(chan), DTTS_CFG_PXI_PHY_CTRL_CTL_PATTERN_TABLE2_n, 31, 
                               HWIO_INXI(REG_OFFSET_DTTS_SRAM(chan), DTTS_SRAM_DTTS_DSRAM_WORDn, 14));
                               
            // Flag to ensure DTTS Imem and Dmem is loaded correctly.
            HWIO_OUTXI(REG_OFFSET_DTTS(chan), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 15, 
                               HWIO_INXI(REG_OFFSET_DTTS_SRAM(chan), DTTS_SRAM_DTTS_DSRAM_WORDn, 15));
        
        }
		}
#endif
        
        BIMC_Exit_Power_Collapse (ddr, channel);
		
#if DSF_PASR_EN
#if !defined(DSF_LPDDR3)
	    BIMC_PASR(ddr, channel, (DDR_CHIPSELECT)ddr->misc.pasr_chip_select, 0);  // pasr exit
#endif
#endif

//}
//apanwar added for power collapse issue

	ddr_external_set_ddrss_cfg_clk (TRUE);

    if(g_while)
    {
     for (chan = 0; chan < NUM_CH; chan+=2)
        {
//reconfiguration of DDRCC PLL (apanwar)

            // Toggle the SW reset to the DDRCC PLLs before reinitializing the PLL settings.
            HWIO_OUTXF(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL_SW_RESET, 0);
            HWIO_OUTXF(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL_SW_RESET, 1);
            HWIO_OUTXF(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL_SW_RESET, 0);
 

HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, 0x21202510);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_FPM_PERIOD, 0x03000013);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PLLCTRL_GCC_CTRL, 0x00001088);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PLLCTRL_CLK_SWITCH_CTRL, 0x499E69A4);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PLLCTRL_CTRL, 0x7C001183);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_DLLCTRL_CTRL, 0x00090900);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TXPHYCTRL_CTRL, 0x45843DE4);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TX0_USER_CTRL, 0x00000000);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TX1_USER_CTRL, 0x00000000);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PCC_PC_CFG, 0x00060021);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PCC_HS_CFG0, 0x00003F03);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PHYDLL0_COARSE_CFG1, 0x00000100);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PHYDLL0_ANALOG_CFG1, 0x00000201);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PHYDLL1_COARSE_CFG1, 0x00000100);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_PHYDLL1_ANALOG_CFG1, 0x00000201);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_SYSTEM_MUXES, 0x000000C0);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_CALIBRATION_SETTINGS, 0x00000040);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_PFILT, 0x0000002F);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_SYSTEM_MUXES, 0x000000C0);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_CALIBRATION_SETTINGS, 0x00000040);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_CMODE, 0x00000000);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_CMODE, 0x00000000);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_IFILT, 0x0000003f);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_IFILT, 0x0000003f);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_DEC_FRAC_MUXES, 0x0000000f);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_DEC_FRAC_MUXES, 0x0000000f);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_PFILT, 0x0000002F);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_PFILT, 0x0000002F);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_PLL_LOCK_DELAY, 0x00000006);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_PLL_LOCK_DELAY, 0x00000006);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_PLL_PROP_GAIN_RATE_1, 0x0000000A);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_PLL_PROP_GAIN_RATE_1, 0x0000000A);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_ANALOG_CONTROLS_FIVE_1, 0x00000001);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_ANALOG_CONTROLS_FIVE_1, 0x00000001);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_FAST_PWRUP, 0x00000000);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_FAST_PWRUP, 0x00000000);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_FREQ_DETECT_THRESH, 0x00000020);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_FREQ_DETECT_THRESH, 0x00000020);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_FREQ_DET_REFCLK_HIGH, 0x00000000);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_FREQ_DET_REFCLK_HIGH, 0x00000000);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_FREQ_DET_REFCLK_LOW, 0x000000FF);
HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_FREQ_DET_REFCLK_LOW, 0x000000FF);
 
           }
    }
	ddr_external_set_ddrss_cfg_clk (FALSE);

    }
    if(collapse_mode == DDR_POWER_CLPS_MODE_PHY_ONLY)
    {
        // Turn on continuous GCC clock per channel 
        HWIO_OUTXF2 (REG_OFFSET_DPE(0), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x1, 0x1);
        HWIO_OUTXF (REG_OFFSET_DPE(0), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        // Turn on continuous GCC clock per channel 
       // HWIO_OUTXF2 (REG_OFFSET_DPE(1), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x1, 0x1);
        //HWIO_OUTXF (REG_OFFSET_DPE(1), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        // Turn on cfg clock before accessing DDRSS CSRs
        ddr_external_set_ddrss_cfg_clk (TRUE);

        DDR_PHY_rtn_pcc_post_collapse (ddr);  
	
        // Restore the DDRCC one-time settings in the VDDA_PLL_HV (LDO1A) analog voltage domain that get clobbered if we reduce LDO1A to 0.
        for (chan = 0; chan < NUM_CH; chan++)
        {
            // Toggle the SW reset to the DDRCC PLLs before reinitializing the PLL settings.
            HWIO_OUTXF(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL_SW_RESET, 0);
            HWIO_OUTXF(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL_SW_RESET, 1);
            HWIO_OUTXF(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_TOP_CTRL_CFG, PLL_SW_RESET, 0);
      
            // Reinitialize the Qlink PLL settings that got wiped out.  
            // These settings are for Qlink PLL registers that are initialized to non-reset values.  The register names and values
            //    are taken directly from the one-time register initialization code (in ddr_phy_config.c) used during DDR init.
 
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_DEC_FRAC_MUXES, 0x0000000F);
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_PLL_LOCK_DELAY, 0x00000006);
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_DEC_FRAC_MUXES, 0x0000000F);
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_PLL_LOCK_DELAY, 0x00000006);  
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_CMODE, 0x00000010);
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_CMODE, 0x00000010);
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_PFILT, 0x0000003F);
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_PFILT, 0x0000003F);
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL0_IFILT, 0x0000003F);
         //ryelure  HWIO_OUTX(REG_OFFSET_DDR_PHY_CH(chan) + DDR_CC_OFFSET, DDR_CC_DDRCC_QLINKPLL1_IFILT, 0x0000003F);  
        }
        
        // Turn off cfg clock after accessing DDRSS CSRs
        ddr_external_set_ddrss_cfg_clk (FALSE);

        // Turn off continuous GCC clock per channel 
        HWIO_OUTXF2 (REG_OFFSET_DPE(0), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x0, 0x0);
        HWIO_OUTXF (REG_OFFSET_DPE(0), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

        // Turn off continuous GCC clock per channel 
       // HWIO_OUTXF2 (REG_OFFSET_DPE(1), DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0x0, 0x0);
       // HWIO_OUTXF (REG_OFFSET_DPE(1), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

    }
 
   return TRUE;
}





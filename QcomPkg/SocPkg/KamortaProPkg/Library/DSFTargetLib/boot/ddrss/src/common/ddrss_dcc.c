/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2016, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/sacharyy.boot.xf.4.1.boot_kamorta_tip_test_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/src/common/ddrss_dcc.c#2 $
$DateTime: 2024/04/24 04:24:25 $
$Author: sacharyy $
================================================================================*/

#include "ddrss.h"

#if defined(DSF_LPDDR3)
#include "target_config_lpddr3.h"
#else
#include "target_config_lpddr4.h"
#endif

void Training_DDRSS_DCC(DDR_STRUCT *ddr, 
                        DDR_CHANNEL channel, 
                        DDR_CHIPSELECT chip_select, 
                        uint32 freq, 
                        uint8 prfs_index, 
                        training_params_t *training_params_ptr,
                        uint8             *local_vars
                        )
{
    
    uint32  dq     = NUM_DQ_PCH;
    uint32  ca     = NUM_CA_PCH;
 
    uint8  pll = 0;	
    uint8  training_sel      = 0;
    uint8 freq_eq_max_training;
    extern uint8 DCC_Training_Switchboard[8][1];
    freq_eq_max_training    = DCC_Training_Switchboard[prfs_index][_DCC_Mon];

    if (freq_eq_max_training)
    { 


        ddr_printf(DDR_NORMAL, "START: Write DCC training PRFS %d and Frequency %d \n", prfs_index, freq);  
        for (pll = 0; pll < NUM_PLL; pll++)
        {
          // DCC Training for WRLVL CDC, WR90 CDC and IO DCC at max freq
          
          if (pll == 0)
          {
            training_sel = DCC_TRAINING_WRLVL | DCC_TRAINING_WR90 | DCC_TRAINING_IO;
          }
          else
          {
            training_sel = DCC_TRAINING_WRLVL;
          }

          // Switch to highest freq on both PLLs and repeat the DCC training
          ddr_external_set_clk_speed (freq);
		  
          DDRSS_dcc_boot (ddr,
                          channel,
                          (PHY_BUS) dq,
                          (PHY_BUS) ca,
                          training_sel,
                          prfs_index,
                          freq
                          );
          
        }     
        ddr_printf(DDR_NORMAL, "END: Write DCC training  \n");  
    }  
 }

void DDRSS_dcc_boot (DDR_STRUCT *ddr, DDR_CHANNEL channel, PHY_BUS dq, PHY_BUS ca, uint8 training_sel, uint8 prfs_index, uint32 clk_freq_khz)
{
    uint32 ch               = 0;
    uint32 reg_offset_dpe   = 0;
    
    uint32 inst_offset      = 0;
    uint32 inst_offset_freq = 0;
    
    uint8  pll              = 0;
    uint32 reg_offset_ddrcc = 0;
    
    uint8  index            = 0;
    uint8  training_sel_mod = 0;
    
#if DSF_DCC_TRAINING_DQ_DCC_EN
    uint8  byte_lane        = 0;
    uint32 dq0_ddr_phy_base = 0;
    uint16 wrlvl_stat_dq[NUM_CH][NUM_DQ_PCH]    = {{0}}; 
    uint16   t90_stat_dq[NUM_CH][NUM_DQ_PCH]    = {{0}};
    uint16 iodqs_stat_dq[NUM_CH][NUM_DQ_PCH]    = {{0}};
#endif
    
#if DSF_DCC_TRAINING_CA_DCC_EN
    uint8  ca_lane          = 0;
    uint32 ca0_ddr_phy_base = 0;
	uint32 dcc_ddrphy_top_4_cfg = 0;
    uint16 wrlvl_stat_ca[NUM_CH][NUM_CA_PCH]    = {{0}}; 
    uint16   t90_stat_ca[NUM_CH][NUM_CA_PCH]    = {{0}};
    uint16 iodqs_stat_ca[NUM_CH][NUM_CA_PCH]    = {{0}};
#endif
    
    // Pointer for training data structure
    training_data *training_data_ptr;
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
    
    // Loop through selected channel(s)
    for (ch = 0; ch < NUM_CH; ch++) 
    {
#if (DSF_DCC_TRAINING_DQ_DCC_LOG || DSF_DCC_TRAINING_CA_DCC_LOG)
        ddr_printf(DDR_NORMAL,"\n");
#endif
      if ((channel >> ch) & 0x1)
      {
        // Base pointer to BIMC
        reg_offset_dpe = REG_OFFSET_DPE(ch);
        
        // Turn on continuous GCC clock per channel 
        HWIO_OUTXF2 (reg_offset_dpe, DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 1, 1);
        HWIO_OUTXF  (reg_offset_dpe, DPE_CONFIG_4, LOAD_ALL_CONFIG, 1);
        
        // Base pointer to DDR_CC
        reg_offset_ddrcc = REG_OFFSET_DDR_PHY_CH(ch) + DDR_CC_OFFSET;
        
        // Determine the current active pll
        pll = HWIO_INXF (reg_offset_ddrcc, DDR_CC_DDRCC_PLLCTRL_STATUS, ACTIVE_PLL) & 0x1;\
        
#if DSF_DCC_TRAINING_DQ_DCC_LOG
        ddr_printf(DDR_NORMAL,"    Active DCC PLL %x\n",pll);
#endif
        
#if DSF_DCC_TRAINING_DQ_DCC_EN
        // Base pointer to DDR_PHY
        dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
        
        training_sel_mod = training_sel;
        
#if DSF_WR_DQ_DCC_TRAINING_EN
        training_sel_mod &= ~DCC_TRAINING_WR90;
#endif

#if DSF_WR_DQS_DCC_TRAINING_EN
        training_sel_mod &= ~DCC_TRAINING_IO;
#endif
        
        // Loop through all PHY DQs (byte_lanes)
        for (byte_lane = 0; byte_lane < dq; byte_lane++)
        {
            // Set individual PHY DQ base address
            inst_offset = dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET);
            
            // Turn on continuous DDRCC clock (per byte lane)
            HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG,  DISABLE_PHY_BYPASS,
                                                                      TRAFFIC_CGC_EN, 1, 1);
            HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_BIST_TOP_CGC_CFG, BIST_TOP_CGC_EN, 1);
            HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG,    CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL,
                                                                      IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL, 1, 1);
           HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, 	  CM_DCC_ADJ_FPM_CNTL,
                                                                      PAD_DCC_ADJ_FPM_CNTL, 0,0);
		   HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, 	  CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN,
																	  IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN, 1,1);
            
            // WRLVL DCC training
            if (training_sel_mod & DCC_TRAINING_WRLVL)
            {
                // Start WRLVL DCC Training and poll for completion
                wrlvl_stat_dq[ch][byte_lane] = DDR_PHY_rtn_training_dcc_wrlvl(ddr, inst_offset, pll); 
                        
#if DSF_DCC_TRAINING_DQ_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u Byte %u WRLVL DQS DCC Adjustment: %x\n",ch,byte_lane,wrlvl_stat_dq[ch][byte_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
            }
            
            // WR90 DCC training
            if (training_sel_mod & DCC_TRAINING_WR90)
            {
                // Start WR90 DCC Training and poll for completion
                t90_stat_dq[ch][byte_lane] = DDR_PHY_rtn_training_dcc_t90(ddr, inst_offset);
                
#if DSF_DCC_TRAINING_DQ_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u Byte %u WR90 DQS DCC Adjustment: %x\n",ch,byte_lane,t90_stat_dq[ch][byte_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
            }
            
            // IO DCC training
            if (training_sel_mod & DCC_TRAINING_IO)
            {
                // Enable PAD SW override
                HWIO_OUTXF (inst_offset,DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQS, 1);
                
                // Disable PAD OE
                HWIO_OUTXF (inst_offset,DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 0);
                
                //select BIST in datapath
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, WR_DP_SRC_SEL ,  0x1);
                
                // Enable DQS PAD OE
                HWIO_OUTXF (inst_offset,DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 1);
                
                // Toggle DQS with BIST
                HWIO_OUTX  (inst_offset, DDR_PHY_DDRPHY_BIST_PTRN_CNT_LO_CFG, 0xFFFFFFFF);
                HWIO_OUTXF4(inst_offset, DDR_PHY_DDRPHY_BIST_PTRN_CNT_HI_CFG, BIST_CGC_BYPASS,
                                                                              BIST_PTRN_CNT_HI,
                                                                              BIST_MOD,
                                                                              BIST_STRT, 1, 0xFFFF, 0, 1);
                
                // Run IO DCC and read DQS DCC status
                iodqs_stat_dq[ch][byte_lane] = DDR_PHY_rtn_training_dcc_io_dqs(ddr, inst_offset);
                
                // Select ITE Datapath
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, WR_DP_SRC_SEL , 0);
                
                // Disable PAD SW override 
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQS, 0);
                
                // Disable DQS PAD OE 
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 0);
                
                // Disable DQS toggle with BIST
                HWIO_OUTX  (inst_offset, DDR_PHY_DDRPHY_BIST_PTRN_CNT_LO_CFG, 0x0);
                HWIO_OUTXF4(inst_offset, DDR_PHY_DDRPHY_BIST_PTRN_CNT_HI_CFG, BIST_CGC_BYPASS,
                                                                              BIST_PTRN_CNT_HI,
                                                                              BIST_MOD,
                                                                              BIST_STRT, 0, 0, 0, 0);
                
#if DSF_DCC_TRAINING_DQ_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u Byte %u IO    DQS DCC Adjustment: %x\n",ch,byte_lane,iodqs_stat_dq[ch][byte_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_PADDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
            }
        } // for byte_lane
        
        for(byte_lane = 0; byte_lane < dq; byte_lane++)
        {
            // Set individual PHY DQ base address
            inst_offset = dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET);
            
	    if (prfs_index < LOWEST_DCC_COPY_PRFS)
	    {
		index = prfs_index;
		// Add the frequency band offset to the base address
                inst_offset_freq = inst_offset + (4 * index);
                
                // WRLVL DCC training
                if (training_sel_mod & DCC_TRAINING_WRLVL)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.wrlvl_stat_dq[index][ch][pll][byte_lane] = wrlvl_stat_dq[ch][byte_lane];
                }
                
                // WR90 DCC training
                if (training_sel_mod & DCC_TRAINING_WR90)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.t90_stat_dq[index][ch][byte_lane] = t90_stat_dq[ch][byte_lane];
                }
                
                // IO DCC training
                if (training_sel_mod & DCC_TRAINING_IO)
                {
                    // Copy training result to lower PRFS band and both ranks
                    training_data_ptr->results.dcc.iodqs_stat_dq[index][ch][0][byte_lane] = iodqs_stat_dq[ch][byte_lane];
                    training_data_ptr->results.dcc.iodqs_stat_dq[index][ch][1][byte_lane] = iodqs_stat_dq[ch][byte_lane];
                }
                
                // Write the EXT DCC registers
                HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_CMDCC_0_CTL_CFG,
                            (((training_data_ptr->results.dcc.wrlvl_stat_dq[index][ch][1][byte_lane]) << 20) |
                             ((training_data_ptr->results.dcc.wrlvl_stat_dq[index][ch][0][byte_lane]) << 10) |
                              (training_data_ptr->results.dcc.t90_stat_dq  [index][ch]   [byte_lane])));
                
                HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG,
                             ((training_data_ptr->results.dcc.iodqs_stat_dq[index][ch][1][byte_lane] << 20) |
                              (training_data_ptr->results.dcc.iodqs_stat_dq[index][ch][0][byte_lane] << 10)));

	    }

	else 
	{
            // Write the EXT DCC registers including and below the trained frequency
            for (index = prfs_index; index >= LOWEST_DCC_COPY_PRFS; index--)
            {
                // Add the frequency band offset to the base address
                inst_offset_freq = inst_offset + (4 * index);
                
                // WRLVL DCC training
                if (training_sel_mod & DCC_TRAINING_WRLVL)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.wrlvl_stat_dq[index][ch][pll][byte_lane] = wrlvl_stat_dq[ch][byte_lane];
                }
                
                // WR90 DCC training
                if (training_sel_mod & DCC_TRAINING_WR90)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.t90_stat_dq[index][ch][byte_lane] = t90_stat_dq[ch][byte_lane];
                }
                
                // IO DCC training
                if (training_sel_mod & DCC_TRAINING_IO)
                {
                    // Copy training result to lower PRFS band and both ranks
                    training_data_ptr->results.dcc.iodqs_stat_dq[index][ch][0][byte_lane] = iodqs_stat_dq[ch][byte_lane];
                    training_data_ptr->results.dcc.iodqs_stat_dq[index][ch][1][byte_lane] = iodqs_stat_dq[ch][byte_lane];
                }
                
                // Write the EXT DCC registers
                HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_CMDCC_0_CTL_CFG,
                            (((training_data_ptr->results.dcc.wrlvl_stat_dq[index][ch][1][byte_lane]) << 20) |
                             ((training_data_ptr->results.dcc.wrlvl_stat_dq[index][ch][0][byte_lane]) << 10) |
                              (training_data_ptr->results.dcc.t90_stat_dq  [index][ch]   [byte_lane])));
                
                HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG,
                             ((training_data_ptr->results.dcc.iodqs_stat_dq[index][ch][1][byte_lane] << 20) |
                              (training_data_ptr->results.dcc.iodqs_stat_dq[index][ch][0][byte_lane] << 10)));
            } // index
       }     
            // Turn off continuous DDRCC clock
            HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG,  DISABLE_PHY_BYPASS,
                                                                      TRAFFIC_CGC_EN, 0, 0);
            HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_BIST_TOP_CGC_CFG, BIST_TOP_CGC_EN, 0);
            HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG,    CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL,
                                                                      IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL, 0, 0);
            HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG,    CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN,
                                                                      IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN, 0, 0);																	  
            HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, CM_DCC_ADJ_FPM_CNTL, 
                                                                       PAD_DCC_ADJ_FPM_CNTL, 
                                                                       0x1, 0x1);
        } // byte_lane
#endif // DSF_DCC_TRAINING_DQ_DCC_EN
        
        //------------------------------------------------------------------------------------------------------
        // CA (CLK) training
        //------------------------------------------------------------------------------------------------------
#if DSF_DCC_TRAINING_CA_DCC_EN
        // DDR PHY CA base address
        ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
        
        training_sel_mod = training_sel;
        
#if DSF_CLK_DCC_RD_DQDQS
        training_sel_mod &= ~DCC_TRAINING_IO;
#endif
        
        // Train each CA clock (CA-DQS)
        for (ca_lane = 0; ca_lane < ca; ca_lane++)
        {
            // Set individual PHY CA base address
            inst_offset = ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET);
            
            // Turn on continuous DDRCC clock (per byte lane)
            HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG,  DISABLE_PHY_BYPASS,
                                                                      TRAFFIC_CGC_EN, 1, 1);
            HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_BIST_TOP_CGC_CFG, BIST_TOP_CGC_EN, 1);
			
			//Save configured DDR_PHY_DDRPHY_DCC_TOP_4_CFG value
			dcc_ddrphy_top_4_cfg = HWIO_INX (inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG);
			HWIO_OUTXF4(inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG,    CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL,
                                                                      IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL,
                                                                      CM_DCC_ADJ_FPM_CNTL,
                                                                      PAD_DCC_ADJ_FPM_CNTL, 1, 1, 0, 0);
			HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, 	  CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN,
																	  IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN, 1,1);
            
            // WRLVL DCC Training
            if (training_sel_mod & DCC_TRAINING_WRLVL)
            {
                // Call WRLVL training routine
                wrlvl_stat_ca[ch][ca_lane] = DDR_PHY_rtn_training_dcc_wrlvl(ddr, inst_offset,pll);
                
#if DSF_DCC_TRAINING_CA_DCC_LOG                
                ddr_printf(DDR_NORMAL,"    Channel %u CA %u WRLVL CK DCC Adjustment: %x\n",ch,ca_lane,wrlvl_stat_ca[ch][ca_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
            }
            
            // WR90 DCC Training
            if (training_sel_mod & DCC_TRAINING_WR90)
            {
                // Call WR90 training routine
                t90_stat_ca[ch][ca_lane] = DDR_PHY_rtn_training_dcc_t90(ddr, inst_offset);
                
#if DSF_DCC_TRAINING_CA_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u CA %u WR90  CK  DCC Adjustment: %x\n",ch, ca_lane,t90_stat_ca[ch][ca_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
            }
            
            // IO DCC Training
            if (training_sel_mod & DCC_TRAINING_IO)
            {
                // Enable PAD SW override
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_CA_PAD_OE_OVR_MODE_DQS, 1);
                
                // Enable DQS PAD OE 
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_CA_PAD_OE_OVR_DQS, 1);
                
                // Run IO DCC and read DQS DCC status
                iodqs_stat_ca[ch][ca_lane] = DDR_PHY_rtn_training_dcc_io_dqs(ddr, inst_offset);
                
                // Disable PAD SW override 
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_CA_PAD_OE_OVR_MODE_DQS, 0);
                
                // Disable DQS PAD OE 
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_CA_PAD_OE_OVR_DQS, 0);
                
#if DSF_DCC_TRAINING_CA_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u CA %u IO    CK  DCC Adjustment: %x\n",ch,ca_lane,iodqs_stat_ca[ch][ca_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_PADDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
            }
        } // ca_lane
        //modified to avoid error in klocwork
        //for(ca_lane = 0; ca_lane < ca; ca_lane++)
		for(ca_lane = 0; ca_lane < NUM_CA_PCH; ca_lane++)
        {
            // Set individual PHY DQ base address
            inst_offset = ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET);
            
            // Write the EXT DCC registers including and below the trained frequency
            
	    if (prfs_index < LOWEST_DCC_COPY_PRFS)
	    {
		index = prfs_index;
		// Add the frequency band offset to the base address
                inst_offset_freq = inst_offset + (4 * index);
                
                // WRLVL DCC training
                if (training_sel_mod & DCC_TRAINING_WRLVL)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.wrlvl_stat_ca[index][ch][pll][ca_lane] = wrlvl_stat_ca[ch][ca_lane];
                }
                
                // WR90 DCC training
                if (training_sel_mod & DCC_TRAINING_WR90)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.t90_stat_ca[index][ch][ca_lane] = t90_stat_ca[ch][ca_lane];
                }
                
                // IO DCC training
                if (training_sel_mod & DCC_TRAINING_IO)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.iodqs_stat_ca[index][ch][ca_lane] = iodqs_stat_ca[ch][ca_lane];
                }
                
                // Write the EXT DCC registers
                HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_CMDCC_0_CTL_CFG,
                            (((training_data_ptr->results.dcc.wrlvl_stat_ca[index][ch][1][ca_lane]) << 20) |
                             ((training_data_ptr->results.dcc.wrlvl_stat_ca[index][ch][0][ca_lane]) << 10) |
                              (training_data_ptr->results.dcc.t90_stat_ca  [index][ch]   [ca_lane])));
                
                //HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG,
                  //            (training_data_ptr->results.dcc.iodqs_stat_ca[index][ch]   [ca_lane] << 10));

		HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG,
                             ((training_data_ptr->results.dcc.iodqs_stat_ca[index][ch][ca_lane] << 20) |
                              (training_data_ptr->results.dcc.iodqs_stat_ca[index][ch][ca_lane] << 10)));

	    }

	else 
	{
	    for (index = prfs_index; index >= LOWEST_DCC_COPY_PRFS; index--)
            {
                // Add the frequency band offset to the base address
                inst_offset_freq = inst_offset + (4 * index);
                
                // WRLVL DCC training
                if (training_sel_mod & DCC_TRAINING_WRLVL)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.wrlvl_stat_ca[index][ch][pll][ca_lane] = wrlvl_stat_ca[ch][ca_lane];
                }
                
                // WR90 DCC training
                if (training_sel_mod & DCC_TRAINING_WR90)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.t90_stat_ca[index][ch][ca_lane] = t90_stat_ca[ch][ca_lane];
                }
                
                // IO DCC training
                if (training_sel_mod & DCC_TRAINING_IO)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.iodqs_stat_ca[index][ch][ca_lane] = iodqs_stat_ca[ch][ca_lane];
                }
                
                // Write the EXT DCC registers
                HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_CMDCC_0_CTL_CFG,
                            (((training_data_ptr->results.dcc.wrlvl_stat_ca[index][ch][1][ca_lane]) << 20) |
                             ((training_data_ptr->results.dcc.wrlvl_stat_ca[index][ch][0][ca_lane]) << 10) |
                              (training_data_ptr->results.dcc.t90_stat_ca  [index][ch]   [ca_lane])));
                
                //HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG,
                  //            (training_data_ptr->results.dcc.iodqs_stat_ca[index][ch]   [ca_lane] << 10));

		HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG,
                             ((training_data_ptr->results.dcc.iodqs_stat_ca[index][ch][ca_lane] << 20) |
                              (training_data_ptr->results.dcc.iodqs_stat_ca[index][ch][ca_lane] << 10)));

            } // index
	}            
            // Turn off continuous DDRCC clock
            HWIO_OUTXF2(inst_offset, DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG,  DISABLE_PHY_BYPASS,
                                                                      TRAFFIC_CGC_EN, 0, 0);
            HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_BIST_TOP_CGC_CFG, BIST_TOP_CGC_EN, 0);
			
			//reStore previouly configured DDR_PHY_DDRPHY_DCC_TOP_4_CFG value
			HWIO_OUTX  (inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG,    dcc_ddrphy_top_4_cfg);
            HWIO_OUTXF2(inst_offset,DDR_PHY_DDRPHY_DCC_TOP_4_CFG, CM_DCC_ADJ_FPM_CNTL, 
                                                                       PAD_DCC_ADJ_FPM_CNTL, 
                                                                       0x1, 0x1);
            HWIO_OUTXF2 (inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL, 
                                                                         CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN,
                                                                          0x0,0x0);               
            HWIO_OUTXF2 (inst_offset, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL,
                                                                         IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN,
                                                                          0x0,0x0);																	   
        } // ca_lane
#endif // DSF_DCC_TRAINING_CA_DCC_EN
      } // if ch
      
      // Turn off continuous GCC clock  
      HWIO_OUTXF2 (reg_offset_dpe, DPE_CONFIG_6, IOSTAGE_WR_DEBUG_MODE, IOSTAGE_CA_DEBUG_MODE, 0, 0);
      HWIO_OUTXF  (reg_offset_dpe, DPE_CONFIG_4, LOAD_ALL_CONFIG, 1);
    } // for ch
    
} // DDRSS_dcc_boot


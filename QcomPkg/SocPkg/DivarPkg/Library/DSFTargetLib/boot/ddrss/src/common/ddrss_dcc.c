/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2016, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/ddrss/src/common/ddrss_dcc.c#3 $
$DateTime: 2021/07/06 07:58:40 $
$Author: pwbldsvc $
================================================================================*/

#include "ddrss.h"
#include <string.h>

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


        ddr_printf(DDR_NORMAL, "\n START: Write DCC training PRFS %d and Frequency %d \n", prfs_index, freq);  
        for (pll = 0; pll < NUM_PLL; pll++)
        {
          // DCC Training for WRLVL CDC, WR90 CDC and IO DCC at max freq
          
          if (pll == 0)
          {
            training_sel = DCC_TRAINING_WRLVL | DCC_TRAINING_WR90 | DCC_TRAINING_IO | DCC_TRAINING_WR90_TMIN;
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
                          training_params_ptr,
                          prfs_index,
                          freq
                          );
          
        }     
        ddr_printf(DDR_NORMAL, "\n END: Write DCC training \n ");  
    }  
 }

void DDRSS_dcc_boot (DDR_STRUCT *ddr, DDR_CHANNEL channel, PHY_BUS dq, PHY_BUS ca, uint8 training_sel, training_params_t *training_params_ptr, uint8 prfs_index, uint32 clk_freq_khz)
{
    uint32 ch               = 0;
    uint32 reg_offset_dpe   = 0;
    
    uint32 inst_offset      = 0;
    uint32 inst_offset_freq = 0;
    
    uint8  pll              = 0;
    uint32 reg_offset_ddrcc = 0;
    
    uint8  index            = 0;
    uint8  training_sel_mod = 0;
    
    int32 t90_dcc_adjust   = 0;
    int32 io_dcc_adjust    = 0;
    int32 wrlvl_dcc_adjust = 0;  
    int32 tmin_dcc_adjust = 0;	
#if DSF_DCC_TRAINING_DQ_DCC_EN
    uint8  byte_lane        = 0;
    uint32 dq0_ddr_phy_base = 0;
    uint16 wrlvl_stat_dq[NUM_CH][NUM_DQ_PCH]    = {{0}}; 
    uint16   t90_stat_dq[NUM_CH][NUM_DQ_PCH]    = {{0}};
    uint16   tmin_stat_dq[NUM_CH][NUM_DQ_PCH]    = {{0}};	
    uint16 iodqs_stat_dq[NUM_CH][NUM_DQ_PCH]    = {{0}};
#endif
    
#if DSF_DCC_TRAINING_CA_DCC_EN
    uint8  ca_lane          = 0;
    uint32 ca0_ddr_phy_base = 0;
	uint32 dcc_ddrphy_top_4_cfg = 0;
    uint16 wrlvl_stat_ca[NUM_CH][NUM_CA_PCH]    = {{0}}; 
    uint16   t90_stat_ca[NUM_CH][NUM_CA_PCH]    = {{0}};
    uint16 tmin_stat_ca[NUM_CH][NUM_CA_PCH]          = {{0}};	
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
        reg_offset_ddrcc = REG_OFFSET_DDR_PHY_CH(0) + DDR_CC_OFFSET;
        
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
                wrlvl_dcc_adjust = DDRSS_wr_csr2dcc(wrlvl_stat_dq[ch][byte_lane]);
                        
#if DSF_DCC_TRAINING_DQ_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u Byte %u WRLVL DQS DCC Adjustment: %x \n",ch,byte_lane,wrlvl_stat_dq[ch][byte_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
                if((SED_ENABLE) || (ddr->misc.sed_en))
				{
                    if (/*((prfs_index == MAX_TRAINING_FREQ_INDEX) || (prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1))) && */pll == 0){
                        g_sed_struct_val.training = g_str_dcc_pll0;
					}
                    else{
                        g_sed_struct_val.training = g_str_dcc_pll1;
                    }
                    g_sed_flag =1;
                    g_sed_struct_val.param_name = "WRLVL_DQS_DCC";
                    g_sed_struct_val.param_steps = wrlvl_dcc_adjust;
                    g_sed_struct_val.param_value = wrlvl_dcc_adjust * FINE_STEP_IN_PS;
                    g_sed_struct_val.param_units = g_str_unit_ps;
                    g_sed_struct_val.vref_type = g_str_default;
                    g_sed_struct_val.vref_steps = DC;
                    g_sed_struct_val.vref_value = DC;
                    g_sed_struct_val.freq = clk_freq_khz;
                    g_sed_struct_val.ch = ch;
                    g_sed_struct_val.cs = DC;
                    g_sed_struct_val.byte_lane = byte_lane;
                    if(wrlvl_dcc_adjust < 0){
                        wrlvl_dcc_adjust = wrlvl_dcc_adjust*-1;
                    }
                    if((wrlvl_dcc_adjust >= training_params_ptr->ddr_abort.max_dqs_cm_dcc) && (prfs_index == MAX_TRAINING_FREQ_INDEX)){
                     //   g_abort_flag = 1;
					//	training_params_ptr->small_eye_abort = 1;                        
                     }
                    if ((((g_abort_flag)&&(training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable)) || 
                        (g_sed_flag))/* && 
                    ((prfs_index==MAX_TRAINING_FREQ_INDEX)||(prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1)) )*/){    
                        DDRSS_SED_prints_struct();
						g_abort_flag = 0;
                     } 
                    memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
                }
            }
//#if 0       //to be enabled for write TMIN DCC
           //WRTMIN DCC training 
            if (training_sel_mod &DCC_TRAINING_WR90_TMIN)
            {
                tmin_stat_dq[ch][byte_lane]  = DDR_PHY_rtn_training_dcc_tmin(ddr, inst_offset);
                tmin_dcc_adjust = DDRSS_wr_csr2dcc(tmin_stat_dq[ch][byte_lane]);
                #if DSF_DCC_TRAINING_DQ_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u Byte %u WR90 TMIN DQS DCC Adjustment: %x\n",ch,byte_lane,tmin_stat_dq[ch][byte_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
                #endif
                if((SED_ENABLE) || (ddr->misc.sed_en))
				{
                    if (/*((prfs_index == MAX_TRAINING_FREQ_INDEX) || (prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1))) && */ pll == 0){
                        g_sed_struct_val.training = g_str_dcc_pll0;
                    }
                    else{
                        g_sed_struct_val.training = g_str_dcc_pll1;
                    }
                    g_sed_struct_val.param_name = "WR90_TMIN_DQS_DCC";
                    g_sed_struct_val.param_steps = tmin_dcc_adjust;
                    g_sed_struct_val.param_value = tmin_dcc_adjust * FINE_STEP_IN_PS;
                    g_sed_struct_val.param_units = g_str_unit_ps;
                    g_sed_struct_val.vref_type = g_str_default;
                    g_sed_struct_val.vref_steps = DC;
                    g_sed_struct_val.vref_value = DC;
                    g_sed_struct_val.freq = clk_freq_khz;
                    g_sed_struct_val.ch = ch;
                    g_sed_struct_val.cs = DC;
                    g_sed_struct_val.byte_lane = byte_lane;
                    if(tmin_dcc_adjust < 0){
                        tmin_dcc_adjust = tmin_dcc_adjust*-1;
                    }
                    if((tmin_dcc_adjust >= training_params_ptr->ddr_abort.max_dqs_cm_dcc) && (prfs_index == MAX_TRAINING_FREQ_INDEX)){
                        g_abort_flag = 1;
                        training_params_ptr->small_eye_abort = 1;                        
                     }
                    if ((((g_abort_flag)&&(training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable)) || 
                        (g_sed_flag)) /*&& 
                    ((prfs_index==MAX_TRAINING_FREQ_INDEX)||(prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1)))*/){    
                         DDRSS_SED_prints_struct();
                         g_abort_flag = 0;
                     } 
                     //reset SED print struct
                    memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
                }
    //*** SLT Print Ends
            }		
//			#endif	
			
            // WR90 DCC training
            if (training_sel_mod & DCC_TRAINING_WR90)
            {
                // Start WR90 DCC Training and poll for completion
                t90_stat_dq[ch][byte_lane] = DDR_PHY_rtn_training_dcc_t90(ddr, inst_offset);
                t90_dcc_adjust = DDRSS_wr_csr2dcc(t90_stat_dq[ch][byte_lane]);
#if DSF_DCC_TRAINING_DQ_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u Byte %u WR90 DQS DCC Adjustment: %x\n",ch,byte_lane,t90_stat_dq[ch][byte_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
                if((SED_ENABLE) || (ddr->misc.sed_en))
				{
                    if (/*((prfs_index == MAX_TRAINING_FREQ_INDEX) || (prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1))) && */ pll == 0){
                        g_sed_struct_val.training = g_str_dcc_pll0;
                    }
                    else{
                        g_sed_struct_val.training = g_str_dcc_pll1;
                    }
                    g_sed_struct_val.param_name = "WR90_DQS_DCC";
                    g_sed_struct_val.param_steps = t90_dcc_adjust;
                    g_sed_struct_val.param_value = t90_dcc_adjust * FINE_STEP_IN_PS;
                    g_sed_struct_val.param_units = g_str_unit_ps;
                    g_sed_struct_val.vref_type = g_str_default;
                    g_sed_struct_val.vref_steps = DC;
                    g_sed_struct_val.vref_value = DC;
                    g_sed_struct_val.freq = clk_freq_khz;
                    g_sed_struct_val.ch = ch;
                    g_sed_struct_val.cs = DC;
                    g_sed_struct_val.byte_lane = byte_lane;
                    if(t90_dcc_adjust < 0){
                        t90_dcc_adjust = t90_dcc_adjust*-1;
                    }
                    if((t90_dcc_adjust >= training_params_ptr->ddr_abort.max_dqs_cm_dcc) && (prfs_index == MAX_TRAINING_FREQ_INDEX)){
                        g_abort_flag = 1;
                        training_params_ptr->small_eye_abort = 1;                        						
                     }
                    if ((((g_abort_flag)&&(training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable)) || 
                        (g_sed_flag)) /*&& 
                    ((prfs_index==MAX_TRAINING_FREQ_INDEX)||(prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1)))*/){    
                        DDRSS_SED_prints_struct();
						g_abort_flag = 0;
                    } 
                    memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
                }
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
                io_dcc_adjust = DDRSS_wr_csr2dcc(iodqs_stat_dq[ch][byte_lane]);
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
                if((SED_ENABLE) || (ddr->misc.sed_en))
				{
                    if (/*((prfs_index == MAX_TRAINING_FREQ_INDEX) || (prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1))) && */pll == 0){
                        g_sed_struct_val.training = g_str_dcc_pll0;
                    }
                    else{
                        g_sed_struct_val.training = g_str_dcc_pll1;
                    }                
                    g_sed_struct_val.param_name = "IO_DQS_DCC";
                    g_sed_struct_val.param_steps = io_dcc_adjust;
                    g_sed_struct_val.param_value = io_dcc_adjust * FINE_STEP_IN_PS;
                    g_sed_struct_val.param_units = g_str_unit_ps;
                    g_sed_struct_val.vref_type = g_str_default;
                    g_sed_struct_val.vref_steps = DC;
                    g_sed_struct_val.vref_value = DC;
                    g_sed_struct_val.freq = clk_freq_khz;
                    g_sed_struct_val.ch = ch;
                    g_sed_struct_val.cs = DC;
                    g_sed_struct_val.byte_lane = byte_lane;
                    if(io_dcc_adjust < 0){
                        io_dcc_adjust = io_dcc_adjust*-1;
                    }
                    if((io_dcc_adjust >= training_params_ptr->ddr_abort.max_dqs_cm_dcc) && (prfs_index == MAX_TRAINING_FREQ_INDEX)){
                        g_abort_flag = 1;
                        training_params_ptr->small_eye_abort = 1;                        						
                     }
                    if ((((g_abort_flag)&&(training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable)) || 
                        (g_sed_flag))/* && 
                        ((prfs_index==MAX_TRAINING_FREQ_INDEX) ||(prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1)))*/){    
                        DDRSS_SED_prints_struct();
						g_abort_flag = 0;
                     } 
                    memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
                }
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

                // TMIN DCC training
                if (training_sel_mod & DCC_TRAINING_WR90_TMIN)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.tmin_stat_dq[index][ch][byte_lane] = tmin_stat_dq[ch][byte_lane];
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
                // Tmin 
                HWIO_OUTX  (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG, 
								(HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG) & 0xC00FFFFF) | 
								(training_data_ptr->results.dcc.tmin_stat_dq[index][ch][byte_lane] << 20));  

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

                // TMIN DCC training
                if (training_sel_mod & DCC_TRAINING_WR90_TMIN)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.tmin_stat_dq[index][ch][byte_lane] = tmin_stat_dq[ch][byte_lane];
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
                // Tmin 
                HWIO_OUTX  (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG, 
								(HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG) & 0xC00FFFFF) | 
								(training_data_ptr->results.dcc.tmin_stat_dq[index][ch][byte_lane] << 20));         
                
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
                wrlvl_dcc_adjust = DDRSS_wr_csr2dcc(wrlvl_stat_ca[ch][ca_lane]);
#if DSF_DCC_TRAINING_CA_DCC_LOG                
                ddr_printf(DDR_NORMAL,"    Channel %u CA %u WRLVL CK DCC Adjustment: %x\n",ch,ca_lane,wrlvl_stat_ca[ch][ca_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
                if((SED_ENABLE) || (ddr->misc.sed_en))
				{
                    if (/*((prfs_index == MAX_TRAINING_FREQ_INDEX) || (prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1))) && */pll == 0){
                        g_sed_struct_val.training = g_str_dcc_pll0;
                    }
                    else{
                        g_sed_struct_val.training = g_str_dcc_pll1;
                    }
                    g_sed_flag =1;
                    g_sed_struct_val.param_name = "WRLVL_CK_DCC";
                    g_sed_struct_val.param_steps = wrlvl_dcc_adjust;
                    g_sed_struct_val.param_value = wrlvl_dcc_adjust * FINE_STEP_IN_PS;
                    g_sed_struct_val.param_units = g_str_unit_ps;
                    g_sed_struct_val.vref_type = g_str_default;
                    g_sed_struct_val.vref_steps = DC;
                    g_sed_struct_val.vref_value = DC;
                    g_sed_struct_val.freq = clk_freq_khz;
                    g_sed_struct_val.ch = ch;
                    g_sed_struct_val.cs = DC;
                    g_sed_struct_val.byte_lane = ca_lane;
                    if(wrlvl_dcc_adjust < 0){
                        wrlvl_dcc_adjust = wrlvl_dcc_adjust*-1;
                    }
                    if((wrlvl_dcc_adjust >= training_params_ptr->ddr_abort.max_dqs_cm_dcc) && (prfs_index == MAX_TRAINING_FREQ_INDEX)){
                    //    g_abort_flag = 1;
                    //    training_params_ptr->small_eye_abort = 1;                        												
                     }
                    if ((((g_abort_flag)&&(training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable)) || 
                        (g_sed_flag))/* && 
                    ((prfs_index==MAX_TRAINING_FREQ_INDEX)||(prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1)) )*/){    
                        DDRSS_SED_prints_struct();
						g_abort_flag = 0;
                        
                     } 
                    memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
                }
            }
//#if 0
            //WRTMIN CK DCC training 
            if (training_sel_mod &DCC_TRAINING_WR90_TMIN)
            {
                tmin_stat_ca[ch][ca_lane]  = DDR_PHY_rtn_training_dcc_tmin(ddr, inst_offset);
                tmin_dcc_adjust = DDRSS_wr_csr2dcc(tmin_stat_ca[ch][ca_lane]);
                #if DSF_DCC_TRAINING_CA_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u CA %u WR90 TMIN  CK  DCC Adjustment: %x \n",ch, ca_lane,tmin_stat_ca[ch][ca_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
                if((SED_ENABLE) || (ddr->misc.sed_en))
				{
                    if (/*((prfs_index == MAX_TRAINING_FREQ_INDEX) || (prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1))) && */ pll == 0){
                        g_sed_struct_val.training = g_str_dcc_pll0;
                    }
                    else{
                        g_sed_struct_val.training = g_str_dcc_pll1;
                    }
                    g_sed_struct_val.param_name = "T90_TMIN_CK_DCC";
                    g_sed_struct_val.param_steps = tmin_dcc_adjust;
                    g_sed_struct_val.param_value = tmin_dcc_adjust * FINE_STEP_IN_PS;
                    g_sed_struct_val.param_units = g_str_unit_ps;
                    g_sed_struct_val.vref_type = g_str_default;
                    g_sed_struct_val.vref_steps = DC;
                    g_sed_struct_val.vref_value = DC;
                    g_sed_struct_val.freq = clk_freq_khz;
                    g_sed_struct_val.ch = ch;
                    g_sed_struct_val.cs = DC;
                    g_sed_struct_val.byte_lane = ca_lane;
                    if(tmin_dcc_adjust < 0){
                        tmin_dcc_adjust = tmin_dcc_adjust*-1;
                    }
                    if((tmin_dcc_adjust >= training_params_ptr->ddr_abort.max_dqs_cm_dcc) && (prfs_index == MAX_TRAINING_FREQ_INDEX)){
                        g_abort_flag = 1;
                        training_params_ptr->small_eye_abort = 1;                        
                     }
                    if ((((g_abort_flag)&&(training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable)) || 
                        (g_sed_flag)) /*&& 
                    ((prfs_index==MAX_TRAINING_FREQ_INDEX)||(prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1)))*/){    
                        DDRSS_SED_prints_struct();
                        g_abort_flag = 0;
                     } 
                     //reset SED print struct
                    memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
                }
    //*** SLT Print Ends
            }
// #endif           
            // WR90 DCC Training
            if (training_sel_mod & DCC_TRAINING_WR90)
            {
                // Call WR90 training routine
                t90_stat_ca[ch][ca_lane] = DDR_PHY_rtn_training_dcc_t90(ddr, inst_offset);
                t90_dcc_adjust = DDRSS_wr_csr2dcc(t90_stat_ca[ch][ca_lane]);
#if DSF_DCC_TRAINING_CA_DCC_LOG
                ddr_printf(DDR_NORMAL,"  Channel %u CA %u WR90  CK  DCC Adjustment: %x\n",ch, ca_lane,t90_stat_ca[ch][ca_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_CMDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
                if((SED_ENABLE) || (ddr->misc.sed_en))
				{
                    if (/*((prfs_index == MAX_TRAINING_FREQ_INDEX) || (prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1))) && */ pll == 0){
                        g_sed_struct_val.training = g_str_dcc_pll0;
                    }
                    else{
                        g_sed_struct_val.training = g_str_dcc_pll1;
                    }
                    g_sed_struct_val.param_name = "T90_CK_DCC";
                    g_sed_struct_val.param_steps = t90_dcc_adjust;
                    g_sed_struct_val.param_value = t90_dcc_adjust * FINE_STEP_IN_PS;
                    g_sed_struct_val.param_units = g_str_unit_ps;
                    g_sed_struct_val.vref_type = g_str_default;
                    g_sed_struct_val.vref_steps = DC;
                    g_sed_struct_val.vref_value = DC;
                    g_sed_struct_val.freq = clk_freq_khz;
                    g_sed_struct_val.ch = ch;
                    g_sed_struct_val.cs = DC;
                    g_sed_struct_val.byte_lane = ca_lane;
                    if(t90_dcc_adjust < 0){
                        t90_dcc_adjust = t90_dcc_adjust*-1;
                    }
                    if((t90_dcc_adjust >= training_params_ptr->ddr_abort.max_dqs_cm_dcc) && (prfs_index == MAX_TRAINING_FREQ_INDEX)){
                        g_abort_flag = 1;
                        training_params_ptr->small_eye_abort = 1;                        																		
                     }
                    if ((((g_abort_flag)&&(training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable)) || 
                        (g_sed_flag)) /*&& 
                    ((prfs_index==MAX_TRAINING_FREQ_INDEX)||(prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1)))*/){    
                        DDRSS_SED_prints_struct();
						g_abort_flag = 0;
                    } 
                    memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
                }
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
                io_dcc_adjust = DDRSS_wr_csr2dcc(iodqs_stat_ca[ch][ca_lane]) ;
                // Disable PAD SW override 
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_CA_PAD_OE_OVR_MODE_DQS, 0);
                
                // Disable DQS PAD OE 
                HWIO_OUTXF (inst_offset, DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_CA_PAD_OE_OVR_DQS, 0);
                
#if DSF_DCC_TRAINING_CA_DCC_LOG
                ddr_printf(DDR_NORMAL,"    Channel %u CA %u IO    CK  DCC Adjustment: %x\n",ch,ca_lane,iodqs_stat_ca[ch][ca_lane]);
              //ddr_printf(DDR_NORMAL,"       DDRPHY_DCCEXT_PADDCC_%d_CTL_CFG = 0x%x\n", freq_band,tmp);
#endif
                if((SED_ENABLE) || (ddr->misc.sed_en))
				{
                    if (/*((prfs_index == MAX_TRAINING_FREQ_INDEX) || (prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1))) && */pll == 0){
                        g_sed_struct_val.training = g_str_dcc_pll0;
                    }
                    else{
                        g_sed_struct_val.training = g_str_dcc_pll1;
                    }                
                    g_sed_struct_val.param_name = "IO_CK_DCC";
                    g_sed_struct_val.param_steps = io_dcc_adjust;
                    g_sed_struct_val.param_value = io_dcc_adjust * FINE_STEP_IN_PS;
                    g_sed_struct_val.param_units = g_str_unit_ps;
                    g_sed_struct_val.vref_type = g_str_default;
                    g_sed_struct_val.vref_steps = DC;
                    g_sed_struct_val.vref_value = DC;
                    g_sed_struct_val.freq = clk_freq_khz;
                    g_sed_struct_val.ch = ch;
                    g_sed_struct_val.cs = DC;
                    g_sed_struct_val.byte_lane = ca_lane;
                    if(io_dcc_adjust < 0){
                        io_dcc_adjust = io_dcc_adjust*-1;
                    }
                    if((io_dcc_adjust >= training_params_ptr->ddr_abort.max_dqs_cm_dcc) && (prfs_index == MAX_TRAINING_FREQ_INDEX)){
                        g_abort_flag = 1;
                        training_params_ptr->small_eye_abort = 1;                        																								
                     }
                    if ((((g_abort_flag)&&(training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable)) || 
                        (g_sed_flag))/* && 
                        ((prfs_index==MAX_TRAINING_FREQ_INDEX) ||(prfs_index == (LOWEST_DCC_COPY_PRFS_DRRCC-1)))*/){    
                        DDRSS_SED_prints_struct();
						g_abort_flag = 0;
     				} 
                    memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
                }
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
				
                // TMIN CK 
                if (training_sel_mod & DCC_TRAINING_WR90_TMIN)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.tmin_stat_ca[index][ch][ca_lane] = tmin_stat_ca[ch][ca_lane];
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

               // Tmin 
                HWIO_OUTX  (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG, 
								(HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG) & 0xC00FFFFF) | 
								(training_data_ptr->results.dcc.tmin_stat_ca[index][ch][ca_lane] << 20)) ;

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

                // TMIN CK 
                if (training_sel_mod & DCC_TRAINING_WR90_TMIN)
                {
                    // Copy training result to lower PRFS band
                    training_data_ptr->results.dcc.tmin_stat_ca[index][ch][ca_lane] = tmin_stat_ca[ch][ca_lane];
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
                
              // Tmin 
                HWIO_OUTX  (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG, 
								(HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG) & 0xC00FFFFF) | 
								(training_data_ptr->results.dcc.tmin_stat_ca[index][ch][ca_lane] << 20)) ;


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


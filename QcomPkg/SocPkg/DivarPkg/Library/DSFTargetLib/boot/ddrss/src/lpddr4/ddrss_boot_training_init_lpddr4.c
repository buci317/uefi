/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/08/14   jeasley      Change wrlvl to zero based channel and chip select.
                        Moved DRAM routines from wrlvl.
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/
#include "ddrss.h"
#include "target_config.h"
#include "target_config_lpddr4.h"



//================================================================================================//
// DDRSS Boot Training
//================================================================================================//

boolean DDRSS_boot_training_lpddr4 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
  
	uint32 i;
	uint8  train_stop_idx =0;
  	uint8  train_start_idx =0;
	//uint32 prfs_index = 0;
	uint32 clk_freq_khz = 200000;
    uint8  training_freq_index;

	uint32  training_prfs_table[MAX_TRAINING_FREQ_NUM]={(NUM_PRFS_BANDS-1),(NUM_PRFS_BANDS-2),(NUM_PRFS_BANDS-3),(NUM_PRFS_BANDS-4),(NUM_PRFS_BANDS-5),(NUM_PRFS_BANDS-6),(NUM_PRFS_BANDS-7),(NUM_PRFS_BANDS-8)};

	uint32	training_freq_idx[MAX_TRAINING_FREQ_NUM]={0,1,2,3,4,5,6,7};

	uint32 training_freq_in_khz[MAX_TRAINING_FREQ_NUM] = {2092800, 1804800, 1555200, 1353600, 1017600, 768000, 547200, 200000};
	uint8  byte_lane = 0;
	//uint8  byte_lane_dq = 0;
    uint8  ca_lane   = 0;
    uint8  ch        = 0;
    //uint8  cs        = 0;

	uint32  dq     = NUM_DQ_PCH;
    uint32  ca     = NUM_CA_PCH;

    uint32 dq0_ddr_phy_base  = 0;
    uint32 ca0_ddr_phy_base  = 0;

    uint32 reg_offset_dpe    = 0;
    uint32 reg_offset_ddr_phy = 0;
 
    DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)(chip_select & ddr->detected_ddr_device[0].populated_chipselect);


#if DSF_RCW_TRAINING_EN
	uint8 RCW_DONE = 0;
#endif

#if DSF_WRLVL_TRAINING_EN
	uint8 WRLVL_DONE = 0;
#endif

#if (DSF_RD_DQDQS_TRAINING_EN)
 //   ddr_training_args tArgs;
#endif 

    uint32 cmcdcwr_traffic_byp_cfg_dq[NUM_CH][NUM_DQ_PCH];
    uint32 cmcdcwr_traffic_byp_cfg_ca[NUM_CH][NUM_CA_PCH];
    uint32 cmio_pad_mode_cfg_dq[NUM_CH][NUM_DQ_PCH];
    uint32 cmio_pad_mode_cfg_ca[NUM_CH][NUM_CA_PCH];
	uint32 cmcdcwrlvl_mode_cfg_dq[NUM_CH][NUM_DQ_PCH];
	uint32 cmcdcwrlvl_mode_cfg_ca[NUM_CH][NUM_CA_PCH];
    uint8 low_speed_clk_idx = 0;

   // uint8  ddr_freq_indx = 0;
   // uint32 PRFS_BAND_THRESHOLD[NUM_PRFS_BANDS]  = {F_RANGE_0, F_RANGE_1, F_RANGE_2, F_RANGE_3, F_RANGE_4, F_RANGE_5, F_RANGE_6, F_RANGE_7};
   // uint32 training_freq_table[MAX_TRAINING_FREQ_NUM] = {0};
    uint8  prfs_index = TRAINING_START_PRFS; 
   // uint8  training_table_index = 0; 
   // uint8  min_training_prfs_index = 0xFF; 
    static training_params_t training_params;
    training_params_t *training_params_ptr;
    
#if DSF_PXI_TRAINING_EN
	uint64 pxi_addr = 0;
	uint32* pxi_ptr = 0;
	uint32 pxi_data = 0;
#endif

#if DSF_INCLUDE_SED
   // uint8 run = 0;
   // uint8 params_idx = 0;
   // uint8 soc_dq_pull_up = 0;
  //  uint32 default_pwrs_1_lo_cfg = 0;
  //  uint32 overwritten_pwrs_1_lo_cfg = 0;
#endif

#if defined(DSF_LPDDR3)

#else
  //  uint8 dram_odt = 0;
  //  uint8 default_mr11 = 0;
  //  uint8 ovewritten_mr11 = 0;
#endif
    
#if DSF_WR_DQDQS_TRAINING_TDQS2DQ_CAL_EN
	uint8 TDQS2DQ_CAL_DONE = 0;
#endif

#if (DSF_PERIODIC_TRAINING_EN)
  //  uint32 dit_count[NUM_CH][NUM_CS][NUM_DIE_PCH] = {{{0}}};
    uint8  training_ddr_freq_indx = DSF_PERIODIC_TRAINING_MAX_PRFS;
#endif
    // Set aside an area to be used by training algorithm for computation local_vars area.
    // This area is declared as a static local array so as to get it into the ZI data section
    // of the executable. Training algorithms will receive a pointer to this area, and can
    // use it as a storage for what would otherwise have been local variables, consuming
    // huge amounts of stack space.
    static   uint8   *local_vars;
    boolean bResult;
    uint32 local_var_size = LOCAL_VARS_AREA_SIZE;
 
#if DSF_PERIODIC_TRAINING_EN    
  //  uint8   dit_ave                                =  0;
  //  uint8   die                                    =  0;
	// Training data structure pointer
    training_data *training_data_ptr;   
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);   
#endif
 
 
    bResult = ddr_external_get_buffer((void **)&local_vars, &local_var_size);
    
    if (bResult != TRUE)
    {
         return bResult;
    }
    // Training params structure pointer
    training_params_ptr = &training_params;
    
//================================================================================================//
// Pre training setup
//================================================================================================//
    // check populated chip select
    chip_select = qualified_cs ; 


    // Set all training parameters to recommended values
    DDRSS_set_training_params(training_params_ptr);
    
    // Save the traffic_cfg registers to restore after training
    // Save the pad_mode_cfg registers to restore after training
    for (ch = 0; ch < NUM_CH; ch++)
    {
      if ((channel >> ch) & 0x1)
      {   
        dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
		    ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;        
        
        for (byte_lane=0;byte_lane<dq;byte_lane++)
        {
          cmcdcwr_traffic_byp_cfg_dq[ch][byte_lane] = HWIO_INX(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMCDCWR_TRAFFIC_BYP_CFG);
		  cmcdcwrlvl_mode_cfg_dq[ch][byte_lane]     = HWIO_INX(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMCDCWRLVL_MODE_CFG);
          cmio_pad_mode_cfg_dq[ch][byte_lane]       = HWIO_INX(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG);
        }
        for (ca_lane=0;ca_lane<ca;ca_lane++)
        {
          cmcdcwr_traffic_byp_cfg_ca[ch][ca_lane] = HWIO_INX(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMCDCWR_TRAFFIC_BYP_CFG);
		  cmcdcwrlvl_mode_cfg_ca[ch][ca_lane]     = HWIO_INX(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMCDCWRLVL_MODE_CFG);
          cmio_pad_mode_cfg_ca[ch][ca_lane]       = HWIO_INX(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG);
        }
      }
    }
    
    // Enable broadcast mode for all DQ and CA PHYs 
    HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
              AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, ALL_CAsDQs);
    // Set TRAFFIC_CFG registers to bypass clock gating for training 
    HWIO_OUTX (BROADCAST_BASE, DDR_PHY_DDRPHY_CMCDCWR_TRAFFIC_BYP_CFG,0x0067FFFF);
 	HWIO_OUTX (BROADCAST_BASE, DDR_PHY_DDRPHY_CMCDCWRLVL_MODE_CFG,0x00300);//wrlvl mode cfg : CGC overide mode
#if DSF_PXI_TRAINING_EN

#else
    DDRSS_Get_Training_Address(ddr);
    
    // Repopulate write_in_pattern with x8 training data
    DDRSS_Create_Training_Data(ddr->misc.bus_width_pch);
#endif
    



    // Disable all periodic functions: auto refresh, hw self refresh, periodic ZQCAL, periodic SRR
    BIMC_All_Periodic_Ctrl (ddr, channel, DDR_CS_BOTH, FEATURE_DISABLE/*0 for disable*/);

    for (ch = 0; ch < NUM_CH; ch++)
    {
        reg_offset_dpe = REG_OFFSET_DPE(ch);
        if ((channel >> ch) & 0x1)
        {
            // Disable Power Down
            HWIO_OUTXF2 (reg_offset_dpe, DPE_PWR_CTRL_0, PWR_DN_EN, CLK_STOP_PWR_DN_EN, 0x0, 0x0);
            
            HWIO_OUTXF  (reg_offset_dpe, DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);
        }
    }
     
    //Determine highest band0 frequency as low speed frequency
    for (low_speed_clk_idx = 0; low_speed_clk_idx < ddr->misc.ddr_num_clock_levels; low_speed_clk_idx++)
    { 
      //if ( F_RANGE_0 < ddr->misc.clock_plan[low_speed_clk_idx].clk_freq_in_khz)
        if ( LOWEST_PRFS_FREQ < ddr->misc.clock_plan[low_speed_clk_idx].clk_freq_in_khz)          
        {
            low_speed_clk_idx--;
            break;
        }
    }
   
   for(ch = 0; ch < NUM_CH; ch++)
     {
		 reg_offset_ddr_phy = REG_OFFSET_DDR_PHY_CH(ch);
		 if(MASTER_IOCAL(ch))
		 {
			// Disable Auto IOCAL beofre training
			HWIO_OUTXF(reg_offset_ddr_phy + CA0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_IOCTLR_CTRL_CFG, IO_CAL_AUTO, 0);
		 }
	 }

for (training_freq_index = 0; training_freq_index < MAX_TRAINING_FREQ_NUM; training_freq_index++)
	{
	  if (training_freq_in_khz[training_freq_index] == DSF_MAX_SUPPORTED_DDR_TRAINING_FREQ)
	  {
	   train_start_idx =  training_freq_idx[training_freq_index];	 
	  }
	  if (training_freq_in_khz[training_freq_index] == DSF_MIN_SUPPORTED_DDR_TRAINING_FREQ)
	  {
	   train_stop_idx =  training_freq_idx[training_freq_index];	  
	  } 	 
	}

prfs_index = training_prfs_table[train_start_idx];

#if DSF_PERIODIC_TRAINING_EN    
if(ddr->extended_cdt_runtime.periodic_training_enable)
{
    training_data_ptr->results.dit.dit_fine_step_limit  = DIT_FINE_STEP_LIMIT;
    training_data_ptr->results.dit.dit_interval_per_sec = DIT_INTERVAL_PER_SEC;


    if(ddr->misc.platform_id == (DDR_SOC_DIVAR_V1))
	{
		training_data_ptr->results.dit.dit_acq_ndx  = (training_ddr_freq_indx -2) ;  //for now, acquiring index is ONE less than tracking index
		training_data_ptr->results.dit.dit_trac_ndx = (training_ddr_freq_indx-1);
	}
	else
	{
		training_data_ptr->results.dit.dit_acq_ndx  = (training_ddr_freq_indx-1) ;  //for now, acquiring index is ONE less than tracking index
		training_data_ptr->results.dit.dit_trac_ndx = training_ddr_freq_indx;
		
	}
}
#endif



//================================================================================================//
// RCW Training
//================================================================================================//

#if DSF_RCW_TRAINING_EN

if((DSF_MAX_SUPPORTED_DDR_TRAINING_FREQ >= RCW_THRESHOLD_FREQ) && (!RCW_DONE))
{   
  Training_DDRSS_RCW(ddr, 
            channel, 
            chip_select, 
            training_params_ptr
            ); 
  RCW_DONE = 1;
}

#endif  // DSF_RCW_TRAINING_EN



for(i = train_start_idx ; i <= train_stop_idx ; i++)
{
	  clk_freq_khz = training_freq_in_khz[i];
	  
	  /* current prfs index */
	  prfs_index = training_prfs_table[i];



//Perform a switch to max freq to operate on PLL0
ddr_external_set_clk_speed(clk_freq_khz);

#if DSF_WRITE_DCC_TRAINING_EN
//================================================================================================//
// DCC Training
//================================================================================================//

Training_DDRSS_DCC(ddr, 
                   channel, 
                   chip_select, 
                   clk_freq_khz, 
                   prfs_index, 
                   training_params_ptr,
                   local_vars
                   );

		
#endif// DSF_WRITE_DCC_TRAINING_EN


   
#if DSF_CA_VREF_TRAINING_EN
//================================================================================================//
// CA-VREF Training
//================================================================================================//

Training_DDRSS_CA_VREF(ddr, 
                       channel, 
                       chip_select,
                       clk_freq_khz,
                       prfs_index,
                       training_params_ptr,
                       local_vars
					   );

#endif  // DSF_CA_VREF_TRAINING_EN


//================================================================================================//
// WR DQDQS Training for band0/1.
//================================================================================================//

#if DSF_WR_DQDQS_TRAINING_TDQS2DQ_CAL_EN 

// Need to do only once at the beginning before any WR is done.
if(!TDQS2DQ_CAL_DONE)
{ 
	Training_DDRSS_WR_TDQS2DQ(ddr, 
							   channel, 
							   chip_select, 
							   training_params_ptr
							   );
	TDQS2DQ_CAL_DONE = 1;  
}

#endif  // End of DSF_WR_DQDQS_TRAINING_TDQS2DQ_CAL_EN 

//================================================================================================//
// Write Leveling Training
//================================================================================================//

#if DSF_WRLVL_TRAINING_EN

if((DSF_MAX_SUPPORTED_DDR_TRAINING_FREQ >= WRLVL_THRESHOLD_FREQ) && (!WRLVL_DONE))
{	
	Training_DDRSS_WRLVL(ddr, 
                     channel, 
                     chip_select, 
                     clk_freq_khz,
                     prfs_index, 
                     training_params_ptr,
                     local_vars);
	WRLVL_DONE = 1;
}
                  
#endif  // DSF_WRLVL_TRAINING_EN


//================================================================================================//
// Read Training (Perbit, Coarse-fine 1D & CDC vs VREF)
//================================================================================================//
          
#if DSF_RD_DQDQS_TRAINING_EN

/*tArgs.currentChannel = ch;
tArgs.currentChipSelect = cs;
tArgs.trainingType = DDR_TRAINING_READ;
tArgs.currentFreqIndex = training_ddr_freq_indx+TRAINING_START_PRFS;
tArgs.FreqInKhz = training_freq_table[training_ddr_freq_indx];*/

Training_DDRSS_RD_DQDQS_LPDDR4(ddr, 
	      					   channel, 
                               chip_select, 
                               clk_freq_khz, 
                               prfs_index, 
                               training_params_ptr,
                               local_vars
                               ); 

//ddr_external_send_data_to_ddi(local_vars, LOCAL_VARS_AREA_SIZE, &tArgs, (void*)training_params_ptr);
        
// Store local vars in flash and zero-initialize for use by the next training function.
ddr_external_page_to_storage(local_vars, LOCAL_VARS_AREA_SIZE);

#endif  // DSF_RD_DQDQS_TRAINING_EN

/* populating current prfs index value again to avoid setup_kw errors*/
prfs_index = training_prfs_table[i]; 
	  
//================================================================================================//
// DIT Training
//================================================================================================//

#if DSF_PERIODIC_TRAINING_EN //TODO check with Sanath
if(ddr->extended_cdt_runtime.periodic_training_enable)
{
if( prfs_index >= (MIN_DTTS_TRACKING_PRFS+1))
{
	Training_DDRSS_DIT(ddr, 
				   channel, 
				   chip_select, 
				   clk_freq_khz, 
				   prfs_index, 
				   training_params_ptr,
				   local_vars,
				   0
				  );
}
}
           
#endif  // End of DSF_PERIODIC_TRAINING_EN     

//================================================================================================//
// Write DQ-DQS Training (Perbit, Coarse-fine 1D & CDC vs VREF)
//================================================================================================//

#if DSF_WR_DQDQS_TRAINING_EN

Training_DDRSS_WR_DQDQS_LPDDR4 (ddr, 
								channel, 
								chip_select, 
								clk_freq_khz, 
								prfs_index, 
								training_params_ptr,
								local_vars
								);

#endif  // DSF_WR_DQDQS_TRAINING_EN




//================================================================================================//
// DIT Training
//================================================================================================//

#if DSF_PERIODIC_TRAINING_EN //TODO check with Sanath
if(ddr->extended_cdt_runtime.periodic_training_enable)
{
if( prfs_index >= (MIN_DTTS_TRACKING_PRFS+1))
{
Training_DDRSS_DIT(ddr, 
                   channel, 
                   chip_select, 
                   clk_freq_khz, 
                   prfs_index, 
                   training_params_ptr,
                   local_vars,
                   1
                  );
}
}
#endif      

// Disable Auto refresh at the beginning of training of each frequency
        BIMC_Auto_Refresh_Ctrl (channel, chip_select, FEATURE_DISABLE/*0 for disable*/);        

        // Put back the passed in chip_select saved at the beginning    
       chip_select = qualified_cs;   
        ddr_printf(DDR_NORMAL, " END:   DDR training at freq: %u\n",clk_freq_khz );

 
} // end of freq loop.
    

//================================================================================================//
// Post training cleanup
//================================================================================================//
#if DSF_PXI_TRAINING_EN
    // Workaround for corrupt data during first read after training with PXI generated traffic
    
    // Channel 0
    pxi_addr = ((ddr->ddr_size_info.ddr0_cs0_remapped_addr) + TRAINING_BASE_ADDRESS_OFFSET);
    pxi_ptr = 0;
    pxi_ptr += (pxi_addr / sizeof(uint32)); // Workaround for compiler error (integer to pointer conversion)
    pxi_data = *pxi_ptr; // Workaround for actual issue
    *pxi_ptr = pxi_data; // Workaround for compiler error (not using pxi_data)
    
    // Channel 1
    pxi_addr = ((ddr->ddr_size_info.ddr1_cs0_remapped_addr + TRAINING_BASE_ADDRESS_OFFSET +
                ((ddr->detected_ddr_device[0].interleave_en & DDR_CS0_INTERLEAVE) ?
                TRAINING_INTERLEAVE_ADDRESS_OFFSET : 0)));
    pxi_ptr = 0;
    pxi_ptr += (pxi_addr / sizeof(uint32)); // Workaround for compiler error (integer to pointer conversion)
    pxi_data = *pxi_ptr; // Workaround for actual issue
    *pxi_ptr = pxi_data; // Workaround for compiler error (not using pxi_data)
#endif
    
	for(ch = 0; ch < NUM_CH; ch++)
    {
		reg_offset_ddr_phy = REG_OFFSET_DDR_PHY_CH(ch);
		if(MASTER_IOCAL(ch))
		{
			// Enable Auto IOCAL After training
			HWIO_OUTXF(reg_offset_ddr_phy + CA0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_IOCTLR_CTRL_CFG, IO_CAL_AUTO, 1);
			DDR_PHY_hal_cfg_sw_iocal(reg_offset_ddr_phy + CA0_DDR_PHY_OFFSET);
		}
	}	

    if (training_params_ptr->small_eye_abort == 1)
    {
       ddr_abort(); 
    }
	
    for (ch = 0; ch < NUM_CH; ch++)
    {
        reg_offset_dpe = REG_OFFSET_DPE(ch);
        dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
        ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;        
        
        if ((channel >> ch) & 0x1)
        {
            // Enable all periodic functions: auto refresh, hw self refresh, periodic ZQCAL, periodic SRR
            BIMC_All_Periodic_Ctrl (ddr, CH_1HOT(ch), (DDR_CHIPSELECT)ddr->detected_ddr_device[ch].populated_chipselect, FEATURE_ENABLE/*1 for enable*/);

            // Enable Power Down
            HWIO_OUTXF2 (reg_offset_dpe, DPE_PWR_CTRL_0, PWR_DN_EN, CLK_STOP_PWR_DN_EN, 0x1, 0x1);
            
            HWIO_OUTXF  (reg_offset_dpe, DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1);

            //Disable DM RX to save power       
            //for(byte_lane = 0; byte_lane < NUM_DQ_PCH; byte_lane++)
            //{
            //    HWIO_OUTX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, 0x220);
            //    HWIO_OUTX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, 0x200);
            //    HWIO_OUTX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, 0x0);
            //} 

            // Restore the traffic_cfg registers after training
			// Restore the wrlvl_mode_cfg registers after training
            // Restore the pad_mode_cfg registers after training
            for (byte_lane=0;byte_lane<dq;byte_lane++)
            {
               HWIO_OUTX(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMCDCWR_TRAFFIC_BYP_CFG,cmcdcwr_traffic_byp_cfg_dq[ch][byte_lane]);
			   HWIO_OUTX(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMCDCWRLVL_MODE_CFG,cmcdcwrlvl_mode_cfg_dq[ch][byte_lane]);// WRLVL CGC CTL = 1  enable WRLVL cgc to follow traffic signal 
               HWIO_OUTX(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG,cmio_pad_mode_cfg_dq[ch][byte_lane]);
            }
            for (ca_lane=0;ca_lane<ca;ca_lane++)
            {
              HWIO_OUTX(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMCDCWR_TRAFFIC_BYP_CFG,cmcdcwr_traffic_byp_cfg_ca[ch][ca_lane]);
			  HWIO_OUTX(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMCDCWRLVL_MODE_CFG,cmcdcwrlvl_mode_cfg_ca[ch][ca_lane]);// WRLVL CGC CTL = 1  enable WRLVL cgc to follow traffic signal 
              HWIO_OUTX(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG,cmio_pad_mode_cfg_ca[ch][ca_lane]);
            }
        }
    }
    
    return TRUE;
    
}  // END of DDRSS_boot_training.



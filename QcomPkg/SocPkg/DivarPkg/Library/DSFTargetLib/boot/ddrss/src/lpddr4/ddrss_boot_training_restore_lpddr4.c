/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr4/ddrss_boot_training_restore_lpddr4.c#4 $
$DateTime: 2021/12/23 08:17:04 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/08/14   jeasley      Change wrlvl to zero based channel and chip select.
                        Moved DRAM routines from wrlvl.
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/
#include "ddrss.h"
#include "target_config.h"

// Needed for the perbit Restore sequence.
extern uint8 dq_dbi_bit;
extern uint8 dq_spare_bit;
extern uint8 connected_bit_mapping_CA [PINS_PER_PHY_CONNECTED_CA];


// --------------------------------------------------
// Training results restore
// --------------------------------------------------
void DDRSS_training_restore_lpddr4 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
//#if 0
    uint8  ch                = 0;
    uint8 MR31_value               = 0;	
	uint8 wr_io_width = 0;
    #if (DSF_DCC_TRAINING_CA_DCC_EN || DSF_CLK_DCC_RD_DQDQS || DSF_CA_VREF_TRAINING_EN)
    uint32 ca0_ddr_phy_base  = 0;
	#endif
    uint8  training_ddr_freq_indx = 0;
    uint32 PRFS_BAND_THRESHOLD[NUM_PRFS_BANDS]  = {F_RANGE_0, F_RANGE_1, F_RANGE_2, F_RANGE_3,F_RANGE_4,F_RANGE_5, F_RANGE_6, F_RANGE_7};
    uint8  prfs_index = TRAINING_START_PRFS; 
    uint8  training_table_index = 0; 
    uint8  min_training_prfs_index = 0xff; 
    
//#if DSF_DCC_TRAINING_CA_DCC_EN
//#endif

#if (DSF_DCC_TRAINING_DQ_DCC_EN || DSF_DCC_TRAINING_CA_DCC_EN || DSF_WR_DQ_DCC_TRAINING_EN || DSF_WR_DQS_DCC_TRAINING_EN)
    uint8  prfs_band         = 0;
    uint32 inst_offset_freq  = 0;
	uint32 inst_offset_freq_ca  = 0;
    uint32 cm_ext_register   = 0;
    uint32 io_ext_register   = 0;
	uint32 tmin_ext_register = 0;
	uint32 tmin_ext_ca_register = 0;
#endif

#if (DSF_CA_VREF_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    // uint8  freq            = 0;
     uint8  cs              = 0;
#endif

#if (DSF_RD_DQDQS_DCC || DSF_DCC_TRAINING_DQ_DCC_EN || DSF_DCC_TRAINING_CA_DCC_EN || DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    uint8  byte_lane   = 0;
    uint32  dq        = NUM_DQ_PCH;
#endif

#if DSF_RD_DQDQS_TRAINING_EN
    uint8  bit               = 0;
	  uint8                       remapped_bit = 0 ;
	  extern  uint8  bit_remapping_bimc2phy_DQ[NUM_CH][NUM_DQ_PCH][BYTE_SIZE];
   // uint32 clk_freq_khz      = 0;
   // uint32 training_freq_table[MAX_TRAINING_FREQ_NUM] =  {0};
#endif 

#if (DSF_CA_VREF_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    uint8  fsp_op            = 0;
    uint8  fsp_wr            = 0;
    uint8  fsp_num           = 0;
    uint8  mp_hp             = 0;
    uint8 MR13_value         = 0;
    uint8 MR_value_die1      = 0;
    //uint8 MR_value_die2      = 0;
#endif
/* #if DSF_WR_VREF_BYTE_MODE_EN
  uint8 MR31_value               = 0;
  Device_Io_Width_sel wr_io_width = DEVICE_WIDTH_IS_x16;
#endif */
  
#if (DSF_RD_DQDQS_DCC || DSF_DCC_TRAINING_DQ_DCC_EN || DSF_DCC_TRAINING_CA_DCC_EN || DSF_CA_VREF_TRAINING_EN || DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    uint32 dq0_ddr_phy_base  = 0;
#endif

#if (DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    uint32    reg_offset_dpe = 0; 
    dbi_struct dbi_struct_info;
#endif

#if (DSF_DCC_TRAINING_CA_DCC_EN || DSF_CA_VREF_TRAINING_EN || DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN)
    uint8  ca_lane  = 0;
    uint32  ca      = NUM_CA_PCH;
#endif
training_data *training_data_ptr;

#if (DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    //allow input to override detected CS
    DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)(chip_select & ddr->detected_ddr_device[0].populated_chipselect);
#endif
#if DSF_WR_VREF_BYTE_MODE_EN
	wr_io_width = (cs == 0 )? 
				ddr->ddr_size_info.ddr0_cs0_io_width :
				ddr->ddr_size_info.ddr0_cs1_io_width;
#endif

    // Training data structure pointer
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
    
#if (DSF_DCC_TRAINING_CA_DCC_EN || DSF_CA_VREF_TRAINING_EN || DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN)
    //Detect 8997 or 8998 (NazgulQ or Nazgul)
    if (ddr->misc.platform_id == (DDR_SOC_MSM8997_V1 >> 16)) 
    {
      ca = NUM_CA_PCH;  
    }  
#endif
  
#if (DSF_RD_DQDQS_DCC || DSF_DCC_TRAINING_DQ_DCC_EN || DSF_DCC_TRAINING_CA_DCC_EN || DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
   //Detect 8997 or 8998 (NazgulQ or Nazgul)
    if (ddr->misc.platform_id == (DDR_SOC_MSM8997_V1 >> 16)) 
    {
      dq = NUM_DQ_PCH;
    }
#endif

    //search through frequency table to automatically identify training frequency
    for (training_ddr_freq_indx = 0; training_ddr_freq_indx < ddr->misc.ddr_num_clock_levels; training_ddr_freq_indx++)
    { 
        if ((ddr->misc.clock_plan[training_ddr_freq_indx].clk_freq_in_khz) > PRFS_BAND_THRESHOLD[prfs_index])
        {
            if ((ddr->misc.clock_plan[training_ddr_freq_indx-1].clk_freq_in_khz) > PRFS_BAND_THRESHOLD[prfs_index - 1]) //make sure we have a frequency in this band
            {
#if DSF_RD_DQDQS_TRAINING_EN			
               // training_freq_table[training_table_index] = ddr->misc.clock_plan[training_ddr_freq_indx -1].clk_freq_in_khz;
#endif
                
                if (min_training_prfs_index > prfs_index)
                {
                    min_training_prfs_index = prfs_index;
                }
                training_table_index++;
                prfs_index++;
            }
            else
            {
                prfs_index++;  //don't advance training table index
            }
        }
        if (training_ddr_freq_indx == ddr->misc.ddr_num_clock_levels-1) 
        {
#if DSF_RD_DQDQS_TRAINING_EN
            //training_freq_table[training_table_index] = ddr->misc.clock_plan[training_ddr_freq_indx].clk_freq_in_khz;		
#endif
        }
    }
     //--------------------------------------------------------------------------------------
    // Restore DCC values
    //--------------------------------------------------------------------------------------
    for (ch = 0; ch < NUM_CH; ch++) 
    {
        if ((channel >> ch) & 0x1)
        {
#if DSF_RD_DQDQS_DCC  
          dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
          
          // Restore DQ PHY DCC
          for (byte_lane = 0; byte_lane < dq; byte_lane++) 
          {  
            prfs_band = MAX_TRAINING_FREQ_INDEX; 
				switch(prfs_band){
				case 0:	  
						HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_RD_0_CTL_CFG, RD_DQS_DCC_ADJ, training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane]);
                        HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_CT2RD_0_CTL_CFG,RD_DQS_DCC_ADJ_R1,training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane]);
						break;
				case 1:	  
						HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_RD_1_CTL_CFG, RD_DQS_DCC_ADJ, training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane]);
                        HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_CT2RD_1_CTL_CFG,RD_DQS_DCC_ADJ_R1,training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane]);
						break;
				case 2:	  
						HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_RD_2_CTL_CFG, RD_DQS_DCC_ADJ, training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane]);
                        HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_CT2RD_2_CTL_CFG,RD_DQS_DCC_ADJ_R1,training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane]);
						break;
				case 3:	  
						HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_RD_3_CTL_CFG, RD_DQS_DCC_ADJ, training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane]);
                        HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_CT2RD_3_CTL_CFG,RD_DQS_DCC_ADJ_R1,training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane]);
						break;
				case 4:	  
						HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_RD_4_CTL_CFG, RD_DQS_DCC_ADJ, training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane]);
                        HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_CT2RD_4_CTL_CFG,RD_DQS_DCC_ADJ_R1,training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane]);
						break;
				case 5:	  
						HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_RD_5_CTL_CFG, RD_DQS_DCC_ADJ, training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane]);
                        HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_CT2RD_5_CTL_CFG,RD_DQS_DCC_ADJ_R1,training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane]);
						break;
				case 6:	  
						HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_RD_6_CTL_CFG, RD_DQS_DCC_ADJ, training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane]);
                        HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_CT2RD_6_CTL_CFG,RD_DQS_DCC_ADJ_R1,training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane]);
						break;
				case 7:	  
						HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_RD_7_CTL_CFG, RD_DQS_DCC_ADJ, training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane]);
                        HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),DDR_PHY_DDRPHY_CDCEXT_CT2RD_7_CTL_CFG,RD_DQS_DCC_ADJ_R1,training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane]);
						break;						
				}//switch
          }

#endif

#if (DSF_DCC_TRAINING_DQ_DCC_EN || DSF_WR_DQ_DCC_TRAINING_EN || DSF_WR_DQS_DCC_TRAINING_EN) 
            // DDR PHY DQ base address
            dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
            ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
            // Restore DQ PHY DCC
            for (prfs_band = 0; prfs_band < NUM_PRFS_BANDS; prfs_band++)
            {
                // Load the DCC EXT register with the DCC training results
                for (byte_lane = 0; byte_lane < dq; byte_lane++)
                {
                  inst_offset_freq = (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)) + (4 * prfs_band);
				  
                  cm_ext_register = (((training_data_ptr->results.dcc.wrlvl_stat_dq[prfs_band][ch][1][byte_lane]) << 20) |
                                     ((training_data_ptr->results.dcc.wrlvl_stat_dq[prfs_band][ch][0][byte_lane]) << 10) |
                                      (training_data_ptr->results.dcc.t90_stat_dq  [prfs_band][ch]   [byte_lane]));
                  
                  io_ext_register = ((training_data_ptr->results.dcc.iodqs_stat_dq[prfs_band][ch][1][byte_lane] << 20) |
                                     (training_data_ptr->results.dcc.iodqs_stat_dq[prfs_band][ch][0][byte_lane] << 10));
				  tmin_ext_register= (training_data_ptr->results.dcc.tmin_stat_dq[prfs_band][ch][byte_lane] << 20);
				  
                  
                  HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_CMDCC_0_CTL_CFG,  cm_ext_register);
                  HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG, io_ext_register);
				  HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG, (HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG) & 0xC00FFFFF) | tmin_ext_register);
				  
                }
				// Load the DCC EXT register with the DCC training results
                for (ca_lane = 0; ca_lane < ca; ca_lane++)
                {
				  inst_offset_freq_ca =(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET) + (4 * prfs_band));
				  tmin_ext_ca_register= (training_data_ptr->results.dcc.tmin_stat_ca[prfs_band][ch][ca_lane] << 20);
				  HWIO_OUTX (inst_offset_freq_ca, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG,(HWIO_INX (inst_offset_freq_ca, DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG) & 0xC00FFFFF) | tmin_ext_ca_register) ;
				}
            }//prfs_band
#endif

#if (DSF_DCC_TRAINING_CA_DCC_EN || DSF_CLK_DCC_RD_DQDQS)
            // DDR PHY CA base address
            ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
            
            // Restore CA PHY DCC
            for (ca_lane = 0; ca_lane < ca; ca_lane++)
            {
                // Load the DCC EXT register with the DCC training results
                for (prfs_band = 0; prfs_band < NUM_PRFS_BANDS; prfs_band++)
                {
                  inst_offset_freq = (ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET)) + (4 * prfs_band);
                  cm_ext_register = (((training_data_ptr->results.dcc.wrlvl_stat_ca[prfs_band][ch][1][ca_lane]) << 20) |
                                     ((training_data_ptr->results.dcc.wrlvl_stat_ca[prfs_band][ch][0][ca_lane]) << 10) |
                                      (training_data_ptr->results.dcc.t90_stat_ca  [prfs_band][ch]   [ca_lane]));
                  
                  io_ext_register = (((training_data_ptr->results.dcc.iodqs_stat_ca [prfs_band][ch][ca_lane]) << 10) |
                                     ((training_data_ptr->results.dcc.iodqs_stat_ca [prfs_band][ch][ca_lane]) << 20));
                  
                  HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_CMDCC_0_CTL_CFG,  cm_ext_register);
                  HWIO_OUTX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG, io_ext_register);
                }
            }//ca_lane
#endif
        } //if
    }//ch
    
    //--------------------------------------------------------------------------------------
    // Restore CA VREF values
    //--------------------------------------------------------------------------------------
#if DSF_CA_VREF_TRAINING_EN

    // CA training is only at 1862MHz/Band 6
    if (prfs_index == (training_table_index + 3))
    {    
        freq = (training_table_index + 3);
        for (ch = 0; ch < NUM_CH; ch++) 
        {
            // Set ddr phy base address for CA PHYs
            ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
          //dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;

            for (cs = 0; cs < NUM_CS; cs++) 
            {
                if ((chip_select >> cs) & 0x1)
                {           
                    
                     // Set FSP-WR=1 to write MR11, 12 and 14 values
                    BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(0), JEDEC_MR_13, 0x40);

                    // Write the VREF to the DRAM MR_12.
                    DDRSS_MR_Write_on_die(ddr, ch, cs, JEDEC_MR_12, 
                    training_data_ptr->results.ca_vref.range_vref[freq][ch][cs][0], 
                    0);
                    
                    if (dq == 4)
                    {
                      DDRSS_MR_Write_on_die(ddr, ch, cs, JEDEC_MR_12, 
                      training_data_ptr->results.ca_vref.range_vref[freq][ch][cs][1],
                      1); 
                    }
                    
                     for (ca_lane = 0; ca_lane < ca; ca_lane++) 
                    {
                        // Set SDR mode
                        HWIO_OUTXF (ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_TOP_CTRL_4_CFG, SW_ODDR_SDR_MODE_EN,  0);
                     // HWIO_OUTXF (ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_TOP_CTRL_4_CFG, SW_ODDR_SDR_MODE_EN,0x1);
                     // HWIO_OUTXF (ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_TOP_CTRL_4_CFG, SW_ODDR_SDR_MODE   ,0x0);
                    } //ca_lane
                }
            } //cs 
        }//ch
    }//freq
#endif
  
    //--------------------------------------------------------------------------------------
    // Restore WRLVL values
    //--------------------------------------------------------------------------------------
#if  DSF_WRLVL_TRAINING_EN
    for (ch = 0; ch < NUM_CH; ch++)
    {
      if ((channel >> ch) & 0x1)
      {
        // DDR PHY base address
        ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
        dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
        
        for (cs = 0; cs < NUM_CS; cs++) 
        {
          if ((qualified_cs >> cs) & 0x1)
          {
            for (prfs_band = 0; prfs_band < NUM_PRFS_BANDS; prfs_band++)
            {
              for (byte_lane = 0; byte_lane < dq; byte_lane++)
              {
                // Restore WRLVL Retimer values
                DDR_PHY_hal_cfg_wrlvlext_ctl_update(dq0_ddr_phy_base  + (byte_lane * DDR_PHY_OFFSET),
                                                    prfs_band,
                                                    cs,
                                                    training_data_ptr->results.wrlvl.dq_dqs_retmr[prfs_band][ch][cs][byte_lane]
                                                    );
                
                // Restore WRLVL DQS CDC values
                DDR_PHY_hal_cfg_cdcext_wrlvl_update(dq0_ddr_phy_base  + (byte_lane * DDR_PHY_OFFSET),
                                                    prfs_band, 
                                                    cs,
                                                    training_data_ptr->results.wrlvl.dq_fine_dqs_delay[prfs_band][ch][cs][byte_lane],
                                                    training_data_ptr->results.wrlvl.dq_coarse_dqs_delay  [prfs_band][ch][cs][byte_lane]);
              }//byte_lane
              
              for (ca_lane = 0; ca_lane < ca; ca_lane++)
              {
                // Restore CA Retimer values
                DDR_PHY_hal_cfg_wrlvlext_ctl_update(ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET),
                                                    prfs_band,
                                                    cs,
                                                    training_data_ptr->results.wrlvl.ca_dqs_retmr[prfs_band][ch][cs][ca_lane]);
                
                // Restore CA Coarse CDC values
                DDR_PHY_hal_cfg_cdcext_wrlvl_update(ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET),
                                                    prfs_band,
                                                    cs,
                                                    0,
                                                    training_data_ptr->results.wrlvl.ca_coarse_dqs_delay[prfs_band][ch][cs][ca_lane]);
              }// ca_lane
            } // prfs_band
          }// if
        }  //cs
      }// if
    }// ch
#endif

    //--------------------------------------------------------------------------------------
    // Restore RCW values
    //--------------------------------------------------------------------------------------
    
    // RCW training values is updated directly in ddr_result_struct
    
    //--------------------------------------------------------------------------------------
    // Restore RD_DQDQS values
    //--------------------------------------------------------------------------------------
#if DSF_RD_DQDQS_TRAINING_EN
    // Set DBI flag to indicate Enable DBI or not
    reg_offset_dpe = REG_OFFSET_DPE(0); // Channel 0 only. DBI setting should be the same for Channel 1.
    dbi_struct_info.dbi_flag = HWIO_INXF (reg_offset_dpe, DPE_CONFIG_9, DBI_RD);
    // Set the number of bits and mapping table for perbit training
    dbi_struct_info.dq_pin_num_max = (dbi_struct_info.dbi_flag == 1) ? 
                                       PINS_PER_PHY_CONNECTED_WITH_DBI : PINS_PER_PHY_CONNECTED_NO_DBI;
    dbi_struct_info.connected_bit_mapping_A = (dbi_struct_info.dbi_flag == 1) ? 
                                               connected_bit_mapping_with_DBI_A : connected_bit_mapping_no_DBI_A;
    
    for (ch = 0; ch < NUM_CH; ch++) 
    {
        // Set DDR PHY base address
        dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
                
        if ((channel >> ch) & 0x1)
        {
        for (cs = 0; cs < NUM_CS; cs++) 
        {
          if ((qualified_cs >> cs) & 0x1)
          {
            for (byte_lane = 0; byte_lane < dq; byte_lane++) 
            {

                for (bit = 0; bit < PINS_PER_PHY; bit++) 
                {
                    DDR_PHY_hal_cfg_local_vref (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),
                                               cs,
                                               bit,
                                               training_data_ptr->results.rd_dqdqs.perbit_vref[ch][cs][byte_lane][bit]);  
                                               
                    DDR_PHY_hal_cfg_pbit_dq_delay((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                                                bit,
                                                0,    /* 0 for RX.*/ 
                                                cs, 
                                                training_data_ptr->results.rd_dqdqs.perbit_delay[ch][cs][byte_lane][bit]);
                }
    
                DDR_PHY_hal_cfg_local_vref (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),   //restore dqs io_qualifier local Vref
                           cs,
                           10,
                           DQS_VREF
                           );    
            }//for
          }//qualified_cs
        }//cs
      }//if
    }//ch

    // Restore rd_dqdqs CDC values
    //for (freq = min_training_prfs_index - NUM_SCALE_BANDS; freq <= prfs_index; freq++)  //need to restore band1's scaling value.  
    //{
     for (prfs_band = 0; prfs_band < NUM_PRFS_BANDS; prfs_band++)
      {
        // 800 MHz -> 2
        if (prfs_band <= 2) {		
           // clk_freq_khz = training_freq_table[0];  //777600;
            mp_hp = 0;
        }
        else {
           // clk_freq_khz = training_freq_table[training_table_index];  //Top Speed ;
            mp_hp = 1;
        }

        for (ch = 0; ch < NUM_CH; ch++) 
        {
          ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
          dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
                        
            if ((channel >> ch) & 0x1)
            {
            for (cs = 0; cs < NUM_CS; cs++) 
            {
              if ((qualified_cs >> cs) & 0x1)
              {
                    for (ca_lane = 0; ca_lane < ca; ca_lane++)
                    {
                    // Restore the VREF_TRIM and RFU based on the 800 MHz termination threshold
			if(mp_hp)
			{
                    DDR_PHY_hal_cfg_global_vref_hprx((ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET)),
                                                 training_data_ptr->results.rd_dqdqs.coarse_vref[mp_hp][ch][cs][ca_lane]
                                                     );
	
			}
			else
			{
                    DDR_PHY_hal_cfg_global_vref_lprx2((ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET)),
                                                     training_data_ptr->results.rd_dqdqs.coarse_vref[mp_hp][ch][0][ca_lane]
                                                     );
			}	
                                        }
                    for (byte_lane = 0; byte_lane < dq; byte_lane++) 
                    {
                        // Restore coarse and fine CDC values
                        DDR_PHY_hal_cfg_cdcext_slave_rd (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                     cs, 
                                                     training_data_ptr->results.rd_dqdqs.coarse_cdc [prfs_band][ch][cs][byte_lane], 
                                                     training_data_ptr->results.rd_dqdqs.fine_cdc [prfs_band][ch][cs][byte_lane],
                                                     //1/*coarse*/, 
                                                     prfs_band
                                                    );   
                        // Restore fine CDC values
                        /*DDR_PHY_hal_cfg_cdcext_slave_rd (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                     cs, 
                                                     training_data_ptr->results.rd_dqdqs.fine_cdc [prfs_band][ch][cs][byte_lane], 
                                                     0,//fine 
                                                     prfs_band
                                                    );*/
													
						for(bit=0; bit<PINS_PER_PHY; bit++){
						remapped_bit  =        bit_remapping_bimc2phy_DQ[ch][byte_lane][bit];
						DDR_PHY_hal_cfg_local_vref( dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), cs, remapped_bit, training_data_ptr->results.rd_dqdqs.perbit_vref[ch][cs][byte_lane][remapped_bit]);
						}
                    }//byte_lane
              }//if
            }//cs
            }//if
        }//ch
    }//freq
#endif

    //--------------------------------------------------------------------------------------
    // Restore WR_DQDQS values
    //--------------------------------------------------------------------------------------
#if DSF_WR_DQDQS_TRAINING_EN
    // Set DBI flag to indicate Enable DBI or not
    reg_offset_dpe = REG_OFFSET_DPE(0); // Channel 0 only. DBI setting should be the same for Channel 1.
    dbi_struct_info.dbi_flag = HWIO_INXF (reg_offset_dpe, DPE_CONFIG_9, DBI_WR);
    // Set the number of bits and mapping table for perbit training
    dbi_struct_info.dq_pin_num_max = (dbi_struct_info.dbi_flag == 1) ? 
                                       PINS_PER_PHY_CONNECTED_WITH_DBI : PINS_PER_PHY_CONNECTED_NO_DBI;   
    dbi_struct_info.connected_bit_mapping_A = (dbi_struct_info.dbi_flag == 1) ? 
                                               connected_bit_mapping_with_DBI_A : connected_bit_mapping_no_DBI_A;
    
    
    //for (freq = 0 /*1*/; freq <= prfs_index; freq++) 
    //{
      for (prfs_band = 0; prfs_band < NUM_PRFS_BANDS; prfs_band++)
      {
        for (ch = 0; ch < NUM_CH; ch++) 
        {
            if ((channel >> ch) & 0x1)
            {
            // Set the PHY base address
            dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
            ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
            for (cs = 0; cs < NUM_CS; cs++) 
            {
				#if DSF_WR_VREF_BYTE_MODE_EN
				wr_io_width = (cs == 0 )? 
				ddr->ddr_size_info.ddr0_cs0_io_width :
				ddr->ddr_size_info.ddr0_cs1_io_width;
				#endif
                if ((qualified_cs >> cs) & 0x1)
                {
                    //fsp_op = (freq > FSP_THRESHOLD_PRFS_BAND) ? 1 : 0 ;
                    fsp_wr = (prfs_band > FSP_THRESHOLD_PRFS_BAND) ? 1 : 0 ;                 
                    fsp_num = (prfs_band > FSP_THRESHOLD_PRFS_BAND) ? 1: 0 ;
            
                    // Write DRAM MR13 and MR14 with the FSP only for max FSP0 freq(768MHz) and FSP1 freq(1804MHz)
                    if ((prfs_band == FSP_THRESHOLD_PRFS_BAND ) || (prfs_band == prfs_index)) 
                    {
                        MR13_value = ((fsp_op << 7) | (fsp_wr << 6) | (0 << 5) | (1 << 3) | (0 << 2) | (0 << 0));
                        BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_13, MR13_value);
#if DSF_WR_VREF_BYTE_MODE_EN 

    			if (wr_io_width == 0)
   		 	{
                        //MR_value_die1 = ((fsp_range << 6) | (training_data_ptr->results.wr_dqdqs.fine_best_eye_vref_value[freq][ch][cs][0] << 0));
                        MR_value_die1 = ((training_data_ptr->results.wr_dram.wr_dram_vref[ch][0][cs][0][fsp_num] << 0));
                       // DDRSS_MR_Write_on_die(ddr, ch, cs, JEDEC_MR_14, MR_value_die1,0);
						BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_14, MR_value_die1);
                       //MR_value_die2 = ((fsp_range << 6) | (training_data_ptr->results.wr_dqdqs.fine_best_eye_vref_value[freq][ch][cs][1] << 0));
					   
					   //Commenting the below two lines, Change for Mannar
                    //   MR_value_die2 = ((training_data_ptr->results.wr_dram.wr_dram_vref[ch][1][cs][0][fsp_num] << 0));
                    //   DDRSS_MR_Write_on_die(ddr, ch, cs, JEDEC_MR_14, MR_value_die2,1);
    			}

    			else //x8
    			{
    			// Program Vref per DQ byte for rank 1 using the byte mode.
						// MR 31 is used to program Vref/ DQ for rank1
			for(byte_lane = 0; byte_lane < dq; byte_lane++) //Changed dq/2 to dq, change for Mannar
			{
			  //Enable byte mode for individual bytes
			  MR31_value = 1 << (7 - byte_lane) | 0 << (6 + byte_lane); // Enable the byte to receive MR14 values and disable the other Byte
			  BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_31, MR31_value); // write to DDR_CS1 = 2
			  //Program the Vref value
			  MR_value_die1 =((training_data_ptr->results.wr_dram.wr_dram_vref[ch][0][cs][byte_lane][fsp_num] << 0));				
			 // DDRSS_MR_Write_on_die(ddr, ch, cs, JEDEC_MR_14, MR_value_die1, 0);
			  BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_14, MR_value_die1);
		//	  MR_value_die2 =((training_data_ptr->results.wr_dram.wr_dram_vref[ch][1][cs][byte_lane][fsp_num] << 0));				
		//	  DDRSS_MR_Write_on_die(ddr, ch, cs, JEDEC_MR_14, MR_value_die2, 1);
			  // Disable the Byte mode
			  MR31_value = 0x0;
			  BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_31, MR31_value); // write to DDR_CS1 = 2
			  }

    			}
#else


                        //MR_value_die1 = ((fsp_range << 6) | (training_data_ptr->results.wr_dqdqs.fine_best_eye_vref_value[freq][ch][cs][0] << 0));
                        MR_value_die1 = ((training_data_ptr->results.wr_dram.wr_dram_vref[ch][0][cs][0][fsp_num] << 0));
                        DDRSS_MR_Write_on_die(ddr, ch, cs, JEDEC_MR_14, MR_value_die1,0);

                       //MR_value_die2 = ((fsp_range << 6) | (training_data_ptr->results.wr_dqdqs.fine_best_eye_vref_value[freq][ch][cs][1] << 0));
                       MR_value_die2 = ((training_data_ptr->results.wr_dram.wr_dram_vref[ch][1][cs][0][fsp_num] << 0));
                       DDRSS_MR_Write_on_die(ddr, ch, cs, JEDEC_MR_14, MR_value_die2,1);

                       //reset MR13 back to what it was 
                       MR13_value = ((fsp_op << 7) | (fsp_wr << 6) | (0 << 5) | (0 << 3) | (0 << 2) | (0 << 0));
                       BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_13, MR13_value);
#endif

                    }
    
                    for (byte_lane = 0; byte_lane < dq; byte_lane++) 
                    {
                        // Per-bit CDC
                        for (bit = 0; bit < PINS_PER_PHY; bit++) 
                        {
                            DDR_PHY_hal_cfg_pbit_dq_delay((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                                                        bit,
                                                        1,   /* 1 for TX.*/
                                                        cs, 
                                                        training_data_ptr->results.wr_dqdqs.perbit_delay[ch][cs][byte_lane][bit]); 
                        }
                        
                        // Restore the Coarse and fine CDC
                        DDR_PHY_hal_cfg_cdcext_slave_wr (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                        cs, 
                                                        training_data_ptr->results.wr_dqdqs.coarse_cdc[prfs_band][ch][cs][byte_lane], 
                                                        training_data_ptr->results.wr_dqdqs.fine_cdc[prfs_band][ch][cs][byte_lane],
                                                        //1/*coarse*/,
                                                        prfs_band
                                                    );
                        
                        
                        // Restore the Fine CDC
                        /*DDR_PHY_hal_cfg_cdcext_slave_wr (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                        cs, 
                                                        training_data_ptr->results.wr_dqdqs.fine_cdc[prfs_band][ch][cs][byte_lane], 
                                                        0,//fine 
                                                        prfs_band
                                                    );*/
                        
                        // Restore Retimer, HC and FC values
                        DDR_PHY_hal_cfg_wrlvlext_half (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                        prfs_band, 
                                                        cs, 
                                                        training_data_ptr->results.wr_dqdqs.dq_half_cycle[prfs_band][ch][cs][byte_lane] 
                                                        );
                        DDR_PHY_hal_cfg_wrlvlext_full (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                        prfs_band, 
                                                        cs, 
                                                        training_data_ptr->results.wr_dqdqs.dq_full_cycle[prfs_band][ch][cs][byte_lane] 
                                                        );
			DDR_PHY_hal_cfg_wrext_ctl_update (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                        prfs_band, 
                                                        cs, 
                                                        training_data_ptr->results.wr_dqdqs.dq_retmr[prfs_band][ch][cs][byte_lane] 
                                                        );
    
                    } //byte_lane
                }
            }//cs
            }
        }//ch
    
    }//freq
    
    fsp_wr = fsp_op;
    for (ch = 0; ch < NUM_CH; ch++) 
    {
        if ((channel >> ch) & 0x1)
        {
            for (cs = 0; cs < NUM_CS; cs++) 
            {    
                if ((qualified_cs >> cs) & 0x1)
                {
                    MR13_value = ((fsp_op << 7) | (fsp_wr << 6) | (0 << 5) | (0 << 3) | (0 << 2) | (0 << 0));
                    BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_13, MR13_value);
                }
            } //cs
        }
    } //ch
#endif  
#if 0  //mvarapra: Needs discussion with PHY team, commenting for now on rumi, check BIMC one time setting if this register value is 0. Once time setting value should be pre
//after training also.
	if(ddr->misc.platform_id == (DDR_SOC_DIVAR_V1))
	{
		for (ch = 0; ch < NUM_CH; ch++)   //for Mannar only, PHY_RDDATA_EN_ASSERT_ADD_CYC_HF should be 0 same as RCW training in restore
		{
			HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_CTRL_1,PHY_RDDATA_EN_ASSERT_ADD_CYC_HF, 0x0);
			HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_RANK1_CTRL,PHY_RDDATA_EN_ASSERT_ADD_CYC_HF, 0x0);
		}
	}
#endif
	
	
} // DDRSS_restore


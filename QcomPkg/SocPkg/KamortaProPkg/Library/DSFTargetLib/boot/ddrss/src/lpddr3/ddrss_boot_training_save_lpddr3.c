/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr3/ddrss_boot_training_save_lpddr3.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/08/14   jeasley      Change wrlvl to zero based channel and chip select.
                        Moved DRAM routines from wrlvl.
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/
#include "ddrss.h"
#include "target_config_lpddr3.h"
#include "ddr_phy.h"

// Needed for the perbit Restore sequence.
extern uint8 dq_dbi_bit;
extern uint8 dq_spare_bit;
extern uint8 connected_bit_mapping_CA [PINS_PER_PHY_CONNECTED_CA];


// --------------------------------------------------
// Training results restore
// --------------------------------------------------
void DDRSS_training_save_lpddr3 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
    uint8  ch                = 0;
    uint32 ca0_ddr_phy_base  = 0;
   // uint8  training_ddr_freq_indx = 0;
   // uint32 PRFS_BAND_THRESHOLD[NUM_PRFS_BANDS]  = {F_RANGE_0, F_RANGE_1, F_RANGE_2, F_RANGE_3,F_RANGE_4,F_RANGE_5, F_RANGE_6, F_RANGE_7};
   // uint8  prfs_index = TRAINING_START_PRFS; 
   // uint8  training_table_index = 0; 
   // uint8  min_training_prfs_index = 0xff; 
    

#if (DSF_DCC_TRAINING_DQ_DCC_EN || DSF_DCC_TRAINING_CA_DCC_EN || DSF_WR_DQ_DCC_TRAINING_EN || DSF_WR_DQS_DCC_TRAINING_EN)
    uint8  prfs_band         = 0;
    uint32 inst_offset_freq  = 0;
    uint32 cm_ext_register   = 0;
    uint32 io_ext_register   = 0;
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
    uint32 local_vref        = 0;
   // uint32 clk_freq_khz      = 0;
   // uint32 training_freq_table[MAX_TRAINING_FREQ_NUM] =  {0};
#endif 

#if (DSF_CA_VREF_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    //uint8  fsp_op            = 0;
    //uint8  fsp_wr            = 0;
    //uint8  fsp_range         = 0;
    uint8  mp_hp             = 0;
    //uint8 MR13_value         = 0;
   // uint8 MR_value_die1      = 0;
   // uint8 MR_value_die2      = 0;
#endif
#if DSF_WR_VREF_BYTE_MODE_EN
  uint8 MR31_value               = 0;
  Device_Io_Width_sel wr_io_width = DEVICE_WIDTH_IS_x16;
#endif
  
#if DSF_WR_VREF_BYTE_MODE_EN
	wr_io_width = (cs == 0 )? 
				(Device_Io_Width_sel)ddr->ddr_size_info.ddr_cs0_io_width[ch] :
				(Device_Io_Width_sel)ddr->ddr_size_info.ddr_cs1_io_width[ch];
#endif
#if (DSF_RD_DQDQS_DCC || DSF_DCC_TRAINING_DQ_DCC_EN || DSF_DCC_TRAINING_CA_DCC_EN || DSF_CA_VREF_TRAINING_EN || DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    uint32 dq0_ddr_phy_base  = 0;
#endif

#if (DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    //uint32    reg_offset_dpe = 0; 
    //dbi_struct dbi_struct_info;
    //uint32 cdc_delay         = 0;
    uint32 cdc               = 0;
#endif

#if (DSF_DCC_TRAINING_CA_DCC_EN || DSF_CA_VREF_TRAINING_EN || DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN)
    uint8  ca_lane  = 0;
    uint32  ca      = NUM_CA_PCH;
	#if  DSF_WRLVL_TRAINING_EN
    uint32 delay    = 0;
	#endif
#endif

#if (DSF_WRLVL_TRAINING_EN || DSF_RD_DQDQS_TRAINING_EN || DSF_WR_DQDQS_TRAINING_EN)
    //allow input to override detected CS
    DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)(chip_select & ddr->detected_ddr_device[0].populated_chipselect);
#endif

    // Training data structure pointer
    training_data *training_data_ptr;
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
            
            training_data_ptr->results.rd_dqdqs.rd_dcc[ch][0][byte_lane] = HWIO_INXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRD_TOP_CFG, DCC_CTL);
					  
      			training_data_ptr->results.rd_dqdqs.rd_dcc[ch][1][byte_lane] =  HWIO_INXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRD_TOP_1_CFG, DCC_CTL_R1);
          }

#endif

#if (DSF_DCC_TRAINING_DQ_DCC_EN || DSF_WR_DQ_DCC_TRAINING_EN || DSF_WR_DQS_DCC_TRAINING_EN) 
            // DDR PHY DQ base address
            dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
            
            // Restore DQ PHY DCC
            for (byte_lane = 0; byte_lane < dq; byte_lane++)
            {
                // Load the DCC EXT register with the DCC training results
                for (prfs_band = 0; prfs_band < NUM_PRFS_BANDS; prfs_band++)
                {
                  inst_offset_freq = (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)) + (4 * prfs_band);
                  
                  cm_ext_register = HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_CMDCC_0_CTL_CFG);
                  io_ext_register = HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG);
				  
				  
				  
			         	  training_data_ptr->results.dcc.t90_stat_dq  [prfs_band][ch][byte_lane] = cm_ext_register & 0x3FF;
				          training_data_ptr->results.dcc.wrlvl_stat_dq[prfs_band][ch][0][byte_lane] = ((cm_ext_register & 0xFFC00) >> 10); 
				          training_data_ptr->results.dcc.wrlvl_stat_dq[prfs_band][ch][1][byte_lane] = ((cm_ext_register & 0x3FF00000) >> 20);
				  
				          training_data_ptr->results.dcc.iodqs_stat_dq[prfs_band][ch][1][byte_lane] = ((io_ext_register & 0x3FF00000) >> 20);
				          training_data_ptr->results.dcc.iodqs_stat_dq[prfs_band][ch][0][byte_lane] = ((io_ext_register & 0xFFC00) >> 10);
                }
            }//byte_lane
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
                  				  
				          cm_ext_register = HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_CMDCC_0_CTL_CFG);
                  io_ext_register = HWIO_INX (inst_offset_freq, DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG);
				  
				  				  
				          training_data_ptr->results.dcc.t90_stat_ca  [prfs_band][ch][ca_lane] = cm_ext_register & 0x3FF;
				          training_data_ptr->results.dcc.wrlvl_stat_ca[prfs_band][ch][0][ca_lane] = ((cm_ext_register & 0xFFC00) >> 10); 
				          training_data_ptr->results.dcc.wrlvl_stat_ca[prfs_band][ch][1][ca_lane] = ((cm_ext_register & 0x3FF00000) >> 20);
				  
				          training_data_ptr->results.dcc.iodqs_stat_ca[prfs_band][ch][ca_lane] = ((io_ext_register & 0xFFC00) >> 10);
				  
				  
                }
            }//ca_lane
#endif
        } //if
    }//ch
    
    //--------------------------------------------------------------------------------------
    // Restore CA VREF values
    //--------------------------------------------------------------------------------------
#if DSF_CA_VREF_TRAINING_EN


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
                // Save WRLVL Retimer values
				        // Save WRLVL DQS CDC values
				
			     	    delay = HWIO_INX (dq0_ddr_phy_base  + (byte_lane * DDR_PHY_OFFSET)+(4*prfs_band), DDR_PHY_DDRPHY_CDCEXT_WRLVL_0_CTL_CFG);
				    
                if (cs == 0)		
				          {					
				           training_data_ptr->results.wrlvl.dq_dqs_retmr[prfs_band][ch][0][byte_lane] = HWIO_INXF((dq0_ddr_phy_base  + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4)), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQS_RETMR_R0);
				           training_data_ptr->results.wrlvl.dq_fine_dqs_delay[prfs_band][ch][0][byte_lane] = (delay & 0x3E0) >> 5;
				          training_data_ptr->results.wrlvl.dq_coarse_dqs_delay[prfs_band][ch][0][byte_lane] = (delay & 0x1F);
				          }			    
				        else
				          {
                    training_data_ptr->results.wrlvl.dq_dqs_retmr[prfs_band][ch][1][byte_lane] = HWIO_INXF((dq0_ddr_phy_base  + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4)), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQS_RETMR_R1);
                    training_data_ptr->results.wrlvl.dq_fine_dqs_delay[prfs_band][ch][1][byte_lane] = 	(delay & 0xF8000) >> 15;		
                    training_data_ptr->results.wrlvl.dq_coarse_dqs_delay  [prfs_band][ch][1][byte_lane] = (delay & 0x7C00) >> 10;				
				          }
				
              }//byte_lane
              
              for (ca_lane = 0; ca_lane < ca; ca_lane++)
              {
     			      // Save WRLVL Retimer values
				        // Save WRLVL DQS CDC values
				
				        delay = HWIO_INX (ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET)+(4*prfs_band), DDR_PHY_DDRPHY_CDCEXT_WRLVL_0_CTL_CFG);
				        
                if (cs == 0)	
				        {					
				          training_data_ptr->results.wrlvl.ca_dqs_retmr[prfs_band][ch][0][ca_lane] = HWIO_INXF((ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET)+(prfs_band*4)), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_RETMR_R0);
				          training_data_ptr->results.wrlvl.ca_coarse_dqs_delay[prfs_band][ch][0][ca_lane] = (delay & 0x1F);
				        }			    
				        else
				        {
                  training_data_ptr->results.wrlvl.ca_dqs_retmr[prfs_band][ch][1][ca_lane] = HWIO_INXF((ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET)+(prfs_band*4)), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_RETMR_R1);		
                  training_data_ptr->results.wrlvl.ca_coarse_dqs_delay  [prfs_band][ch][1][ca_lane] = (delay & 0x7C00) >> 10;	
				        }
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
    //reg_offset_dpe = REG_OFFSET_DPE(0); // Channel 0 only. DBI setting should be the same for Channel 1.
    //dbi_struct_info.dbi_flag = HWIO_INXF (reg_offset_dpe, DPE_CONFIG_9, DBI_RD);
    //// Set the number of bits and mapping table for perbit training
    //dbi_struct_info.dq_pin_num_max = (dbi_struct_info.dbi_flag == 1) ? 
    //                                   PINS_PER_PHY_CONNECTED_WITH_DBI : PINS_PER_PHY_CONNECTED_NO_DBI;
    //dbi_struct_info.connected_bit_mapping_A = (dbi_struct_info.dbi_flag == 1) ? 
    //                                           connected_bit_mapping_with_DBI_A : connected_bit_mapping_no_DBI_A;
    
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
                                              
                      switch (cs) 
					                   {
                              case 0 : switch (bit) {
                                          case  0: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE0_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case  1: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE1_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case  2: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE2_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case  3: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE3_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case  4: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE4_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case  5: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE5_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case  6: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE6_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case  7: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE8_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case  9: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE9_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R0); break;
                                          case 10: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE10_DQS_LOCAL_VREF_CFG, VREF_TRIM_R0); break;
                                      }//slice
                                      break;// rank0
                              case 1 : switch (bit) {
                                          case  0: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE0_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  1: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE1_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  2: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE2_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  3: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE3_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  4: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE4_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  5: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE5_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  6: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE6_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  7: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE7_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  8: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE8_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case  9: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE9_DQ_LOCAL_VREF_CFG,   VREF_TRIM_R1); break;
                                          case 10: local_vref = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_CMSLICE10_DQS_LOCAL_VREF_CFG, VREF_TRIM_R1); break;
                                      }//slice
                                      break;// rank1
                          }//cs
					
					       training_data_ptr->results.rd_dqdqs.perbit_vref[ch][cs][byte_lane][bit] = local_vref;
					  
					       if(bit < 2) 
					         {
              			    training_data_ptr->results.rd_dqdqs.perbit_delay[ch][cs][byte_lane][bit] = ((HWIO_INXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET))+(bit*8), DDR_PHY_DDRPHY_CMSLICE0_PBIT_CTL_DQ_0_RXTX_CFG, RX0_CTL)) & (0x1F << (cs * 0x5))) >> (cs * 0x5);              		        
							
                   }
                 else 
					         { 
				   
				                 training_data_ptr->results.rd_dqdqs.perbit_delay[ch][cs][byte_lane][bit] = ((HWIO_INXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET))+((bit*8)+4), DDR_PHY_DDRPHY_CMSLICE0_PBIT_CTL_DQ_0_RXTX_CFG, RX0_CTL)) & (0x1F << (cs * 0x5))) >> (cs * 0x5);              		        
              		        
                   } 							
												
					    }
    
            }//for
          }//qualified_cs
        }//cs
      }//if
    }//ch

    // Restore rd_dqdqs CDC values
 
	for (prfs_band = 0; prfs_band < NUM_PRFS_BANDS; prfs_band++)
      {
        // 800 MHz -> 2
        if (prfs_band <= 3) 
       		{
           // clk_freq_khz = training_freq_table[0];  //777600;
            mp_hp = 0;
          }
        else 
		      {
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

							  	           if (cs == 0)
	                            {
	                            	training_data_ptr->results.rd_dqdqs.coarse_vref[mp_hp][ch][cs][ca_lane] = HWIO_INXF ((ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_1_CFG, GLOBAL_HP_VREF_TRIM_A);
	                            }
	                            else
	                            {
	                            	training_data_ptr->results.rd_dqdqs.coarse_vref[mp_hp][ch][cs][ca_lane] = HWIO_INXF ((ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_1_CFG, GLOBAL_HP_VREF_TRIM_C);
	                            }
	
			                 }
			                else
			                 {
   					               training_data_ptr->results.rd_dqdqs.coarse_vref[mp_hp][ch][0][ca_lane] = HWIO_INXF ((ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_VREF_CFG, VREF_PAD_RFU_R0);
			                 }	
                    }
					
					
                    for (byte_lane = 0; byte_lane < dq; byte_lane++) 
                    {
                        // Restore coarse CDC values
                        // Restore fine CDC values
						            cdc = HWIO_INX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_CDCEXT_RD_0_CTL_CFG);
						
					            	if (cs == 0)
						              {
						                training_data_ptr->results.rd_dqdqs.coarse_cdc [prfs_band][ch][cs][byte_lane] = (cdc & 0x1F);
							              training_data_ptr->results.rd_dqdqs.fine_cdc [prfs_band][ch][cs][byte_lane] = (cdc & 0x3E0) >> 5; 
						
					              	}
						            else
						              {
							              training_data_ptr->results.rd_dqdqs.coarse_cdc [prfs_band][ch][cs][byte_lane] = (cdc & 0x7C00) >> 10;
							              training_data_ptr->results.rd_dqdqs.fine_cdc [prfs_band][ch][cs][byte_lane] = (cdc & 0xF8000) >> 15;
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
    //reg_offset_dpe = REG_OFFSET_DPE(0); // Channel 0 only. DBI setting should be the same for Channel 1.
    //dbi_struct_info.dbi_flag = HWIO_INXF (reg_offset_dpe, DPE_CONFIG_9, DBI_WR);
    //// Set the number of bits and mapping table for perbit training
    //dbi_struct_info.dq_pin_num_max = (dbi_struct_info.dbi_flag == 1) ? 
    //                                   PINS_PER_PHY_CONNECTED_WITH_DBI : PINS_PER_PHY_CONNECTED_NO_DBI;   
    //dbi_struct_info.connected_bit_mapping_A = (dbi_struct_info.dbi_flag == 1) ? 
    //                                           connected_bit_mapping_with_DBI_A : connected_bit_mapping_no_DBI_A;
    //
    
    //for (freq = 0 /*1*/; freq <= prfs_index; freq++) 
    //{

        for (ch = 0; ch < NUM_CH; ch++) 
        {
            if ((channel >> ch) & 0x1)
            {
            // Set the PHY base address
            dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
            ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
            for (cs = 0; cs < NUM_CS; cs++) 
            {
                if ((qualified_cs >> cs) & 0x1)
                {
     
                    for (byte_lane = 0; byte_lane < dq; byte_lane++) 
                    {
                        // Per-bit CDC
                        for (bit = 0; bit < PINS_PER_PHY; bit++) 
                        {
                            
					                if(bit < 2) 
					                  {
              			         training_data_ptr->results.wr_dqdqs.perbit_delay[ch][cs][byte_lane][bit] = ((HWIO_INXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET))+(bit*8), DDR_PHY_DDRPHY_CMSLICE0_PBIT_CTL_DQ_0_RXTX_CFG, TX0_CTL)) & (0x1F << (cs * 0x5))) >> (cs * 0x5);              		        
							
                            }
                          else 
					                  { 
				   
				                    training_data_ptr->results.wr_dqdqs.perbit_delay[ch][cs][byte_lane][bit] = ((HWIO_INXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET))+((bit*8)+4), DDR_PHY_DDRPHY_CMSLICE0_PBIT_CTL_DQ_0_RXTX_CFG, TX0_CTL)) & (0x1F << (cs * 0x5))) >> (cs * 0x5);              		        
              		        
                            }
                        }
                    } //byte_lane
                }
            }//cs
            }
        }//ch
		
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
                       if ((qualified_cs >> cs) & 0x1)
                       {
            
                           for (byte_lane = 0; byte_lane < dq; byte_lane++) 
                           { 
														   
	                            // Restore coarse CDC values
                              // Restore fine CDC values
								              // Restore Retimer, HC and FC values
						                  cdc = HWIO_INX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG);
						        
						                  if (cs == 0)
						                    {
						                      training_data_ptr->results.wr_dqdqs.coarse_cdc[prfs_band][ch][cs][byte_lane] = (cdc & 0x1F);
						        	            training_data_ptr->results.wr_dqdqs.fine_cdc[prfs_band][ch][cs][byte_lane] = (cdc & 0x3E0) >> 5; 
									                training_data_ptr->results.wr_dqdqs.dq_half_cycle[prfs_band][ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_HALF_CYCLE_R0);
									                training_data_ptr->results.wr_dqdqs.dq_retmr[prfs_band][ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_RETMR_R0);
						        
						                    }
						                  else
						                    {
						        	            training_data_ptr->results.wr_dqdqs.coarse_cdc[prfs_band][ch][cs][byte_lane] = (cdc & 0x7C00) >> 10;
						        	            training_data_ptr->results.wr_dqdqs.fine_cdc[prfs_band][ch][cs][byte_lane] = (cdc & 0xF8000) >> 15;
									                training_data_ptr->results.wr_dqdqs.dq_half_cycle[prfs_band][ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_HALF_CYCLE_R1);
									                training_data_ptr->results.wr_dqdqs.dq_retmr[prfs_band][ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_RETMR_R1);
						                    }
                                              
                          } //byte_lane
                      }
               }//cs
               }
          }//ch
    
	  }

#endif  

#if (DSF_CA_VREF_TRAINING_EN)
	//reg_offset_dpe = REG_OFFSET_DPE(0); // Channel 0 only. DBI setting should be the same for Channel 1.
    //dbi_struct_info.dbi_flag = HWIO_INXF (reg_offset_dpe, DPE_CONFIG_9, DBI_WR);
    //// Set the number of bits and mapping table for perbit training
    //dbi_struct_info.dq_pin_num_max = (dbi_struct_info.dbi_flag == 1) ? 
    //                                   PINS_PER_PHY_CONNECTED_WITH_DBI : PINS_PER_PHY_CONNECTED_NO_DBI;   
    //dbi_struct_info.connected_bit_mapping_A = (dbi_struct_info.dbi_flag == 1) ? 
                                               //connected_bit_mapping_with_DBI_A : connected_bit_mapping_no_DBI_A;
    
    
    //for (freq = 0 /*1*/; freq <= prfs_index; freq++) 
    //{

        for (ch = 0; ch < NUM_CH; ch++) 
        {
            if ((channel >> ch) & 0x1)
            {
            // Set the PHY base address
            dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
            ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
            for (cs = 0; cs < NUM_CS; cs++) 
            {
                if ((qualified_cs >> cs) & 0x1)
                {
     
                    for (byte_lane = 0; byte_lane < ca; byte_lane++) 
                    {
                        // Per-bit CDC
                        for (bit = 0; bit < PINS_PER_PHY; bit++) 
                        {
                            
					                if(bit < 2) 
					                  {
              			         training_data_ptr->results.ca.perbit_delay[ch][cs][byte_lane][bit] = ((HWIO_INXF((ca0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET))+(bit*8), DDR_PHY_DDRPHY_CMSLICE0_PBIT_CTL_DQ_0_RXTX_CFG, TX0_CTL)) & (0x1F << (cs * 0x5))) >> (cs * 0x5);              		        
							
                            }
                          else 
					                  { 
				   
				                    training_data_ptr->results.ca.perbit_delay[ch][cs][byte_lane][bit] = ((HWIO_INXF((ca0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET))+((bit*8)+4), DDR_PHY_DDRPHY_CMSLICE0_PBIT_CTL_DQ_0_RXTX_CFG, TX0_CTL)) & (0x1F << (cs * 0x5))) >> (cs * 0x5);              		        
              		        
                            }
                        }
                    } //byte_lane
                }
            }//cs
            }
        }//ch
		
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
                       if ((qualified_cs >> cs) & 0x1)
                       {
            
                           for (byte_lane = 0; byte_lane < ca; byte_lane++) 
                           { 
														   
	                            // Restore coarse CDC values
                              // Restore fine CDC values
								              // Restore Retimer, HC and FC values
						                  cdc = HWIO_INX (ca0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_CDCEXT_WR_0_CTL_CFG);
						        
						                  if (cs == 0)
						                    {
						                      training_data_ptr->results.ca.coarse_cdc[prfs_band][ch][cs][byte_lane] = (cdc & 0x1F);
						        	            training_data_ptr->results.ca.fine_cdc[prfs_band][ch][cs][byte_lane] = (cdc & 0x3E0) >> 5; 
									                training_data_ptr->results.ca.dqs_half_cycle[prfs_band][ch][cs][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_HALF_CYCLE_R0);
									                training_data_ptr->results.ca.dqs_retmr[prfs_band][ch][cs][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_RETMR_R0);
						        
						                    }
						                  else
						                    {
						        	            training_data_ptr->results.ca.coarse_cdc[prfs_band][ch][cs][byte_lane] = (cdc & 0x7C00) >> 10;
						        	            training_data_ptr->results.ca.fine_cdc[prfs_band][ch][cs][byte_lane] = (cdc & 0xF8000) >> 15;
									                training_data_ptr->results.ca.dqs_half_cycle[prfs_band][ch][cs][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_HALF_CYCLE_R1);
									                training_data_ptr->results.ca.dqs_retmr[prfs_band][ch][cs][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)+(prfs_band*4), DDR_PHY_DDRPHY_WRLVLEXT_CTL_0_CFG, DQ_RETMR_R1);
						                    }
                                              
                          } //byte_lane
                      }
               }//cs
               }
          }//ch
    
	  }

#endif  

} // DDRSS_restore


/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr4/ddrss_wr_tdqs2dq_lpddr4.c#3 $
$DateTime: 2021/07/06 07:58:40 $
$Author: pwbldsvc $
================================================================================================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------

================================================================================*/

#include "ddrss.h"
#include <string.h>

void Training_DDRSS_WR_TDQS2DQ(DDR_STRUCT *ddr, 
                               DDR_CHANNEL channel, 
                               DDR_CHIPSELECT chip_select,  
                               training_params_t *training_params_ptr
							  )

{
  uint8  ch                                      = 0;
  uint8  cs                                      = 0;
  uint8  byte_lane                               = 0;
  uint32 dq0_ddr_phy_base                        = 0;
  uint32 low_freq_clk_khz                        = 200000;
  uint32 temp_rd_cdc_value[NUM_DQ_PCH]           = {0};
  uint32 dq                                      = NUM_DQ_PCH;
  uint32 dit_count[NUM_CH][NUM_CS][NUM_DIE_PCH] = {{{0}}};


 // Switch to low speed training frequency
 ddr_external_set_clk_speed (low_freq_clk_khz);
  
	for (ch = 0; ch < NUM_CH; ch++)
            {
                dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
                
                if((channel >> ch) & 0x1)
                {
                    for(cs = 0; cs < NUM_CS; cs++)
                    {
                        if((chip_select >> cs) & 0x1)
                        {
                            // Ensure more setup margin.
                            for(byte_lane = 0; byte_lane < dq; byte_lane++)
                            {
                                // Store the original cdc value.
                                temp_rd_cdc_value[byte_lane] = HWIO_INX((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG);
                                
                                DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                                                            LOW_SPEED_RD_COARSE_CDC_VALUE, 
                                                            0x1,  /*coarse_cdc */ 
                                                            0x1,  /*hp_mode */
                                                            cs);   
                            }
                            
                            if(cs == 0)
                            {                            
                                ddr_printf(DDR_NORMAL, "START: DIT runtime calculation on Ch: %u Rank: %u\n", ch, cs);
                                DDRSS_DIT_Runtime(ddr, ch, cs, training_params_ptr,  dit_count, low_freq_clk_khz);
                                ddr_printf(DDR_NORMAL, "END: DIT runtime calculation  Ch: %u Rank: %u\n", ch, cs);
                            
                                ddr_printf(DDR_NORMAL, "START: WR training for band0/1 on Ch: %u Rank: %u\n", ch, cs);
                                DDRSS_wr_dqdqs_lpddr4_tdqs2dq_cal (ddr, 
                                                                ch, 
                                                                cs, 
                                                                (PHY_BUS) dq,
                                                                training_params_ptr, 
                                                                low_freq_clk_khz);
                                ddr_printf(DDR_NORMAL, "END: WR training for band0/1 on Ch: %u Rank: %u\n", ch, cs);
                            }
                            
                            // Restore the original CDC value.
                            for(byte_lane = 0; byte_lane < dq; byte_lane++)
                            {
                                HWIO_OUTX((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG, temp_rd_cdc_value[byte_lane]);
                            }
                        }
                    } // cs
                }
            } // ch
}

// -------------------------------------------------------------------------
// Low-Speed WR Training for band0/1.
// -------------------------------------------------------------------------
boolean DDRSS_wr_dqdqs_lpddr4_tdqs2dq_cal (DDR_STRUCT *ddr, 
                                           uint8 ch, 
                                           uint8 cs, 
                                           PHY_BUS dq,
                                           training_params_t *training_params_ptr, 
                                           uint32 clk_freq_khz)
{
    uint16                       period = 0;
    uint8                     byte_lane = 0;
    uint32             dq0_ddr_phy_base = 0;
    uint32                  tdqs2dq_min = 0;
    uint8                      freq_inx = 0;
    uint8              coarse_cdc_value = 0;
    uint8                fine_cdc_value = 0;	
    uint8                 dq_half_cycle = 0;
	uint8                 retimer_value = 0;
    uint16            dit_runtime_count = 0; 
    
    uint16                    tdqs2dq[NUM_DIE_PCH] = {0}; 
    uint32  dit_count[NUM_CH][NUM_CS][NUM_DIE_PCH] = {{{0}}};
	uint8 io_width 						= 0;
    
    // Training data structure pointer
    training_data *training_data_ptr;
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
	
	if(cs)
	{
		io_width = ddr->ddr_size_info.ddr0_cs1_io_width;
	}
	else
	{
		io_width = ddr->ddr_size_info.ddr0_cs0_io_width;
	}
    
    // Base pointer to DDR_PHY
    dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch)+ DQ0_DDR_PHY_OFFSET;
    
    // Calculate T/4
    period = CONVERT_CYC_TO_PS / clk_freq_khz;

    dit_runtime_count = training_data_ptr->results.dit.dit_runtime_count;

    DDRSS_DIT_Read (ddr, ch, cs, training_params_ptr, 0, dit_count, clk_freq_khz);

    if(io_width)
	{
		tdqs2dq[0] = ((period * dit_runtime_count) / (2 * dit_count[ch][cs][0]));
		tdqs2dq[1] = ((period * dit_runtime_count) / (2 * dit_count[ch][cs][1]));
		#if BIMC_ADDR_WIDTH_x32
		tdqs2dq[2] = ((period * dit_runtime_count) / (2 * dit_count[ch][cs][2]));
		tdqs2dq[3] = ((period * dit_runtime_count) / (2 * dit_count[ch][cs][3]));
		#endif
		tdqs2dq_min = ((tdqs2dq[0]<tdqs2dq[1])?tdqs2dq[0]:tdqs2dq[1]); //< tdqs2dq[1] ? tdqs2dq[0] : tdqs2dq[1];  
		tdqs2dq_min = ((tdqs2dq_min<((tdqs2dq[2]<tdqs2dq[3])?tdqs2dq[2]:tdqs2dq[3]))?tdqs2dq_min:
					  ((tdqs2dq[2]<tdqs2dq[3])?tdqs2dq[2]:tdqs2dq[3])); // mvarapra: Divar specific change for x32 width
	}
	else
	{
		tdqs2dq[0] = ((period * dit_runtime_count) / (2 * dit_count[ch][cs][0]));
		#if BIMC_ADDR_WIDTH_x32
		tdqs2dq[1] = ((period * dit_runtime_count) / (2 * dit_count[ch][cs][1]));
		tdqs2dq_min = ((tdqs2dq[0]<tdqs2dq[1])?tdqs2dq[0]:tdqs2dq[1]);
		#else
		tdqs2dq_min = tdqs2dq[0];
		#endif
		
	}
    
    // Choose the min value of the two dies.
    if(tdqs2dq_min > LOW_SPEED_HALF_CYC_CONV_THRESHOLD)
    {
        dq_half_cycle = 1;
        coarse_cdc_value = 0;
        fine_cdc_value = 0;		
		retimer_value = LOW_SPEED_HALF_CYC_RETIMER_VALUE;	
        #if DSF_WR_DQDQS_TRAINING_TDQS2DQ_CAL_LOG
        ddr_printf(DDR_NORMAL, "  WR TDQS2DQ Channel %d Rank %d = HALF Cycle\n",ch,cs);
		ddr_printf(DDR_NORMAL, "  WR TDQS2DQ Channel %d Rank %d TDQS2DQ = %d\n",ch,cs,tdqs2dq_min);
        #endif
    }
    else 
    {
        dq_half_cycle = 0;
        coarse_cdc_value = LOW_SPEED_NO_HALF_CYC_COARSE_CDC_VALUE;
        fine_cdc_value = LOW_SPEED_NO_HALF_CYC_FINE_CDC_VALUE;
		retimer_value = LOW_SPEED_NO_HALF_CYC_RETIMER_VALUE;
        #if DSF_WR_DQDQS_TRAINING_TDQS2DQ_CAL_LOG
        ddr_printf(DDR_NORMAL, "  WR TDQS2DQ Channel %d Rank %d Coarse = %d Fine = %d\n",ch,cs,coarse_cdc_value, fine_cdc_value);
		ddr_printf(DDR_NORMAL, "  WR TDQS2DQ Channel %d Rank %d TDQS2DQ = %d\n",ch,cs,tdqs2dq_min);
        #endif        
    }
        
    for (byte_lane = 0; byte_lane < dq; byte_lane++) 
    {        
        for(freq_inx = 0; freq_inx <= 0; freq_inx++) // For band0 only
        {
            // Save results
            training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][cs][byte_lane] = fine_cdc_value;
            training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][cs][byte_lane] = coarse_cdc_value;
            training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][cs][byte_lane] = dq_half_cycle;
            training_data_ptr->results.wr_dqdqs.dq_retmr[freq_inx][ch][cs][byte_lane] = retimer_value;
            
            if(ddr->detected_ddr_device[0].populated_chipselect == DDR_CS_BOTH)
            {
                // Copy rank0 value to rank1.   
                training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][1][byte_lane] = fine_cdc_value;
                training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][1][byte_lane] = coarse_cdc_value;
                training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][1][byte_lane] = dq_half_cycle;
                training_data_ptr->results.wr_dqdqs.dq_retmr[freq_inx][ch][1][byte_lane] = retimer_value;
            }
    
            // Update Registers.
            DDR_PHY_hal_cfg_cdcext_slave_wr ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),
                                                cs,
						training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][cs][byte_lane],
                                                training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][cs][byte_lane],
                                                freq_inx);
                                                
            DDR_PHY_hal_cfg_wrlvlext_half ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),
                                                freq_inx,
                                                cs,
                                                training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][cs][byte_lane]
                                                );  // dq_full_cycle = 0.
                                                
            if(ddr->detected_ddr_device[0].populated_chipselect == DDR_CS_BOTH)
            {
                // WR the rank1 values into the CSRs.
                DDR_PHY_hal_cfg_cdcext_slave_wr ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),
                                                    1,
                                                    training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][1][byte_lane],
                                                    training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][1][byte_lane],
                                                    freq_inx);
                                                
                DDR_PHY_hal_cfg_wrlvlext_half ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),
                                                    freq_inx,
                                                    1,
                                                    training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][1][byte_lane]
                                                    );  
            }
        } //freq_inx.
    } //byte_lane.
    
    return TRUE;
    
}





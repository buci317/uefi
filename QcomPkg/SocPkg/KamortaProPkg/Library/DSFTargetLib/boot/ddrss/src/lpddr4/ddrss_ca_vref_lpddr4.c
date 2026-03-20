/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr4/ddrss_ca_vref_lpddr4.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/16   amoussav     replaced DDRSS_ca_vref_lpddr4 with DDRSS_Vrefonly_lpddr4 and remved extra function 
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "ddrss.h"
#include <string.h>

#if DSF_CA_VREF_TRAINING_EN
//================================================================================================//
// DDR PHY CA VREF training
//================================================================================================//
void Training_DDRSS_CA_VREF(DDR_STRUCT *ddr, 
                            DDR_CHANNEL channel, 
                            DDR_CHIPSELECT chip_select,
                            uint32 freq,
                            uint8 prfs_index,
                            training_params_t *training_params_ptr,
                            uint8             *local_vars
							)
{
	uint8  ch					  = 0;
	uint8  cs					  = 0;
	PHY_BUS  dq     = NUM_DQ_PCH;
    PHY_BUS  ca     = NUM_CA_PCH;

	uint8  MR13_value        = 0;
    uint8  fsp_op            = 0;
	uint8  fsp_wr            = 0;

	training_data *training_data_ptr;   
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data); 

	boolean ca_vref_fail_flag = FALSE;
    uint32 reg_offset_ddr_phy = 0; 

	ddr_training_args tArgs;

	
	ddr_printf(DDR_NORMAL, "START: CA Vref training.  \n");
        // Switch to boot freq to do CA Vref training 
        //  ddr_external_set_clk_speed (ddr->misc.clock_plan[low_speed_clk_idx].clk_freq_in_khz);
        
        fsp_op = (freq > ODT_FSP_EN_FREQ_THRESHOLD) ? 1 : 0 ;
        fsp_wr = (freq > ODT_FSP_EN_FREQ_THRESHOLD) ? 1 : 0 ;
		
        // Command Bus Training - CBT (CA, CS and Vref)
        for (ch = 0; ch < NUM_CH; ch++)
        {
            reg_offset_ddr_phy = REG_OFFSET_DDR_PHY_CH (ch);
            if((channel >> ch) & 0x1)
            {
        
                // Only train Rank0
                cs = 0;                       
        
                ddr_printf(DDR_NORMAL, "    START: CA Vref training on Ch: %u Rank: %u\n", ch, cs);
     
                tArgs.currentChannel    = ch;
                tArgs.currentChipSelect = cs;
                tArgs.trainingType      = DDR_TRAINING_CACK;
                tArgs.currentFreqIndex  = training_ddr_freq_indx+TRAINING_START_PRFS;
                tArgs.FreqInKhz         = freq;
        
        
                // PHY CA0 training entry
                DDR_PHY_hal_cfg_ca_vref_dq_out_entry (reg_offset_ddr_phy + DQ0_DDR_PHY_OFFSET);
                DDR_PHY_hal_cfg_ca_vref_dq_in_entry  (reg_offset_ddr_phy + DQ1_DDR_PHY_OFFSET);
                // PHY CA1 training entry
                DDR_PHY_hal_cfg_ca_vref_dq_out_entry (reg_offset_ddr_phy + DQ3_DDR_PHY_OFFSET);
                DDR_PHY_hal_cfg_ca_vref_dq_in_entry  (reg_offset_ddr_phy + DQ2_DDR_PHY_OFFSET);
        
                //BIMC CA training Entry
                BIMC_CA_Training_Entry (ddr, ch, CS_1HOT(cs), fsp_op/*FSP_OP*/);
        
         
                ca_vref_fail_flag = DDRSS_Vrefonly_lpddr4 (ddr,
                                                ch,
                                                cs,
                                                ca,
                                                prfs_index,
                                                training_params_ptr,
                                                (ddrss_ca_vref_local_vars *)local_vars,
                                                freq
                                                );
        
        
                BIMC_CA_Training_Exit_CKE_ON (ddr, ch, CS_1HOT(cs));
                BIMC_CA_Training_Exit_MR     (ddr, ch, CS_1HOT(cs), fsp_op/*FSP_OP*/);
                
                DDR_PHY_hal_cfg_ca_vref_dq_exit (reg_offset_ddr_phy + DQ0_DDR_PHY_OFFSET);
                DDR_PHY_hal_cfg_ca_vref_dq_exit (reg_offset_ddr_phy + DQ1_DDR_PHY_OFFSET);
                DDR_PHY_hal_cfg_ca_vref_dq_exit (reg_offset_ddr_phy + DQ2_DDR_PHY_OFFSET);
                DDR_PHY_hal_cfg_ca_vref_dq_exit (reg_offset_ddr_phy + DQ3_DDR_PHY_OFFSET);
        
                //copy rank01 to rank 1   
                training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][1][0] = training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][0][0];
                training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][1][1] = training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][0][1];

                DDRSS_MR_Write_on_die (ddr, ch, 0, JEDEC_MR_12, 
                training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][0][0],0);

                DDRSS_MR_Write_on_die (ddr, ch, 1, JEDEC_MR_12, 
                training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][1][0],0);

                if (dq == DQ_8998)
                {
                  DDRSS_MR_Write_on_die (ddr, ch, 0, JEDEC_MR_12, 
                  training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][0][1],1);

                  DDRSS_MR_Write_on_die (ddr, ch, 1, JEDEC_MR_12, 
                  training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][1][1],1);
                }
                
                ddr_external_send_data_to_ddi(local_vars, LOCAL_VARS_AREA_SIZE, &tArgs, (void*)training_params_ptr);
        
                // Store local vars in flash and zero-initialize for use by the next training function.
                ddr_external_page_to_storage(local_vars, LOCAL_VARS_AREA_SIZE);
                // PHY CA1 training exit
        
 #if DSF_CA_VREF_TRAINING_LOG        
                ddr_printf(DDR_NORMAL,"ca_vref.range_vref ch=%x,00 = %x \n",ch, training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][0][0]);
                ddr_printf(DDR_NORMAL,"ca_vref.range_vref ch=%x,01 = %x \n",ch, training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][0][1]);
                ddr_printf(DDR_NORMAL,"ca_vref.range_vref ch=%x,10 = %x \n",ch, training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][1][0]);
                ddr_printf(DDR_NORMAL,"ca_vref.range_vref ch=%x,11 = %x \n",ch, training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][1][1]);
#endif  // DSF_CA_VREF_TRAINING_LOG
                ddr_printf(DDR_NORMAL, "    END  : CA Vref training on Ch: %u Rank: %u\n", ch, cs);
       
            } // if (ch)
        } // for (ch)

        // Restore the clock to the training frequency
        //ddr_external_set_clk_speed (training_freq_table[training_ddr_freq_indx]);

        ddr_printf(DDR_NORMAL, "END: CA training.  \n");     

        if (!ca_vref_fail_flag)  
        {
             ddr_printf(DDR_NORMAL, "FAIL: CA training.  \n");     
        }   
}


boolean DDRSS_Vrefonly_lpddr4  (DDR_STRUCT    *ddr,
                       uint8         ch,  
                       uint8         cs, 
                       PHY_BUS       ca,
                       uint8         prfs_index,
                       training_params_t *training_params_ptr,
                       ddrss_ca_vref_local_vars *local_vars,
                       uint32 clk_freq_khz
                      )
{
    uint8               loop_cnt = 0;
    uint8                phy_inx = 0;
    uint8          pattern_index = 0;
    uint8             vref_value = 0;
    uint8              vref_data = 0;
    uint8             cs_pattern = 0;
    uint16        expect_pattern = 0;   
    uint32        reg_offset_dpe = 0;
    uint32   reg_offset_ddr_dq_1 = 0;
    uint32   reg_offset_ddr_dq_2 = 0;
    uint8               min_vref = 0;
    uint8               max_vref = 0;
    uint8               mid_vref = 0;
    uint16 feedback_data[NUM_CA_PCH] = {0};
    training_data *training_data_ptr;
 
 training_data_ptr     = (training_data *)(&ddr->flash_params.training_data);
    reg_offset_dpe        = REG_OFFSET_DPE(ch);
    reg_offset_ddr_dq_1   = REG_OFFSET_DDR_PHY_CH (ch) + DQ1_DDR_PHY_OFFSET;
    reg_offset_ddr_dq_2   = REG_OFFSET_DDR_PHY_CH (ch) + DQ2_DDR_PHY_OFFSET;
    
    for (vref_value  = training_params_ptr->ca_vref.coarse_vref_start_value; //30
		 vref_value < training_params_ptr->ca_vref.coarse_vref_max_value; //80
		 vref_value ++) 
    {
        // Add MR12_vref_range_bit as the bit 6
        if (vref_value < CA_VREF_RANGE_THRESHOLD)
        {
            vref_data =  vref_value;    // Range 0
        }
        else //for range 1
        {
            vref_data = ( 1 << 6) | (vref_value - CA_VREF_RANGE_THRESHOLD) ;  
        }
        // Send Vref for both CA0 and CA1
        BIMC_Send_Vref_Data (ddr, ch, cs, vref_data/*vref_data_ch_a*/, vref_data/*vref_data_ch_b*/);  
        // failures counters reset to 0
        local_vars->vref_fail_count_table[0][vref_value]=0; 
        local_vars->vref_fail_count_table[1][vref_value]=0; 
        // Different CA patterns are sent out to enchance training result
        for (pattern_index = 0; pattern_index < CA_PATTERN_NUM; pattern_index++) 
        { 
            //HWIO_OUTX (reg_offset_dpe, DPE_CA_TRAIN_PRE_CS  , ca_training_pattern_lpddr4[pattern_index][0]);
            //HWIO_OUTX (reg_offset_dpe, DPE_CA_TRAIN_CS      , ca_training_pattern_lpddr4[pattern_index][1]);
            //HWIO_OUTX (reg_offset_dpe, DPE_CA_TRAIN_POST_CS , ca_training_pattern_lpddr4[pattern_index][2]);
             BIMC_write_CA_Pattern (reg_offset_dpe,  ca_training_pattern_lpddr4[pattern_index]);
            cs_pattern     = ca_training_pattern_lpddr4[pattern_index][1];
            expect_pattern = DDRSS_dq_remapping(cs_pattern & 0x3F);     // Only lower 6-bit is valid;
            // For each pattern, each point of histogram will be tested for 16 times,
            for (loop_cnt = training_params_ptr->ca_vref.max_loopcnt; loop_cnt > 0; loop_cnt --) 
            {
                // The MC sends the VREF setting through DQ PHY0 to DRAM on DQ[6:0]
                BIMC_Send_CA_Pattern (ch, cs);
                feedback_data[0] = DDR_PHY_hal_sta_ca_vref (reg_offset_ddr_dq_1); 
                feedback_data[1] = DDR_PHY_hal_sta_ca_vref (reg_offset_ddr_dq_2); 
                //  ddr_printf(DDR_NORMAL, "vref=%2d patn=%2d, lp=%2d,exp= %2x,fdbk0 =%2x  fdbk1=%2x\n",
                //  vref_value,pattern_index, loop_cnt,expect_pattern, 
                //  feedback_data[0] , feedback_data[1] );
          
          
                if (feedback_data[0] != expect_pattern)  { local_vars->vref_fail_count_table[0][vref_value]++; }
                if (feedback_data[1] != expect_pattern)  { local_vars->vref_fail_count_table[1][vref_value]++; }
                // If one of the 2 CAs passes, ca_pattern is required to invert
                if (feedback_data[0] == expect_pattern || feedback_data[1] == expect_pattern) \
                {
                    cs_pattern = ~cs_pattern;   //Invert CS_Pattern if passes  
                    expect_pattern = DDRSS_dq_remapping (cs_pattern & 0x3F);   
                    HWIO_OUTX (reg_offset_dpe, DPE_CA_TRAIN_CS, cs_pattern);
                }
            }
        }
    }//End of Vref loop

    // Process the histogram of both CA0 and CA1 and save to data structure
    for (phy_inx = 0; phy_inx < ca; phy_inx ++)     
    {
        DDRSS_passing_region_scan( &min_vref, &max_vref,  local_vars->vref_fail_count_table[phy_inx],
								   training_params_ptr->ca_vref.coarse_vref_start_value, training_params_ptr->ca_vref.coarse_vref_max_value);
        mid_vref = ( min_vref + max_vref ) / 2; 
        if (min_vref==max_vref)
        {
            return(FALSE);
        }
        if (mid_vref<=CA_VREF_RANGE_THRESHOLD)
        {
            training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][cs][phy_inx] =  mid_vref;
        }
        else 
        {
            training_data_ptr->results.ca_vref.range_vref[prfs_index][ch][cs][phy_inx] = (1 << 6) |(mid_vref-CA_VREF_RANGE_THRESHOLD);
        }
    }
    return(TRUE);
}
void DDRSS_passing_region_scan( uint8 *start, uint8 *stop, uint8 fail_count_histogram[], uint32 histogram_start, uint32 histogram_max)
{
    uint8 lenght_cur = 0;
    uint8 start_cur = histogram_start;
    uint8 stop_cur = 0;
    uint8 lenght_stop = 0;
    uint8 sweep;

    *stop  = 0;
    *start = 0;
    for(sweep = histogram_start + 1; sweep < histogram_max - 1; sweep++)
    {
        if((fail_count_histogram[sweep - 1] != 0) && (fail_count_histogram[sweep] == 0))
        {
            start_cur  = sweep;
            stop_cur   = sweep;
            lenght_cur = 0;
        }
        if((fail_count_histogram[sweep] == 0) && (fail_count_histogram[sweep + 1] != 0))
        {
            stop_cur   = sweep;
            lenght_cur = stop_cur - start_cur + 1;
        }
        if((sweep == histogram_max - 2) && (fail_count_histogram[sweep] == 0) && (fail_count_histogram[sweep + 1] == 0))
        {
            stop_cur   = sweep + 1;
            lenght_cur = stop_cur - start_cur + 1;
            }
        if(lenght_cur > lenght_stop)
        {
            lenght_stop = lenght_cur;
            *start      = start_cur ;
            *stop       = stop_cur  ;
        }
    }
}
#endif

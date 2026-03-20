/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2016, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr4/ddrss_dit_lpddr4.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================*/

#include "ddrss.h"

void Training_DDRSS_DIT(DDR_STRUCT *ddr, 
                        DDR_CHANNEL channel, 
                        DDR_CHIPSELECT chip_select, 
                        uint32 freq, 
                        uint8 prfs_index, 
                        training_params_t *training_params_ptr,
                        uint8             *local_vars,
                        uint8 pre_post
                        )
{
	uint8 ch = 0;
    uint8 cs;
	uint8   dit_ave = 0;
    uint8   die = 0;
    uint32 dit_count[NUM_CH][NUM_CS][NUM_DIE_PCH] = {{{0}}};
    uint8 io_width = 0;
	
	training_data *training_data_ptr;   
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);

	if(pre_post)
		{
            // Write the DIT capture frequency in to the data structure
            training_data_ptr->results.dit.dit_training_freq =  freq;
            
            for (ch = 0; ch < NUM_CH; ch++)
            {
                if((channel >> ch) & 0x1)
                {
                    for(cs = 0; cs < NUM_CS; cs++)
                    {
                        if((chip_select >> cs) & 0x1)
                        {                                                                    
                            ddr_printf(DDR_NORMAL, "START: DIT post_wr_dqdqs training on Ch: %u Rank: %u\n", ch, cs);
                            DDRSS_DIT_Read (ddr, 
                                            ch, 
                                            cs, 
                                            training_params_ptr, 
                                            dit_ave, 
                                            dit_count,
                                            freq
                                            );
                
                            // Store the DIT count in the data structure
							if(cs)
							{
								io_width = ddr->ddr_size_info.ddr0_cs1_io_width;
							}
							else
							{
								io_width = ddr->ddr_size_info.ddr0_cs0_io_width;
							}
							if(!(io_width))
							{
								for (die=0;die< (NUM_DIE_PCH/2);die++) 
								{
									training_data_ptr->results.dit.dit_count[ch][cs][die] = dit_count[ch][cs][die];
								}
							}
							else
							{
								for (die=0;die< NUM_DIE_PCH;die++) 
								{
									training_data_ptr->results.dit.dit_count[ch][cs][die] = dit_count[ch][cs][die];
								}
								
							}
                
                            ddr_printf(DDR_NORMAL, "END: DIT post_wr_dqdqs training on Ch: %u Rank: %u\n", ch, cs);
                        }
                    }
                }
            }
		}	
	else
	{
		for (ch = 0; ch < NUM_CH; ch++)
            {
                if((channel >> ch) & 0x1)
                {
                    for(cs = 0; cs < NUM_CS; cs++)
                    {
                        if((chip_select >> cs) & 0x1)
                        {
                            ddr_printf(DDR_NORMAL, "START: DIT pre_wr_dqdqs training on Ch: %u Rank: %u\n", ch, cs);

							DDRSS_DIT_Read (ddr, 
                                            ch, 
                                            cs, 
                                            training_params_ptr, 
                                            dit_ave, 
                                            dit_count,
                                            freq
                                            );
							
                            ddr_printf(DDR_NORMAL, "END: DIT pre_wr_dqdqs training on Ch: %u Rank: %u\n", ch, cs);
                        }
                    }
                }
            }
            dit_ave = 1;
		}
//#endif  // End of DSF_PERIODIC_TRAINING_EN    

            
} // DDRSS_dit

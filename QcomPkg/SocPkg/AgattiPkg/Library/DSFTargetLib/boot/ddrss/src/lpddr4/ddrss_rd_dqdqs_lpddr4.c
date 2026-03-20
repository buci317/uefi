/*******************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2017-2018, Qualcomm Technologies Incorporated.
 All rights reserved.
 ******************************************************************************/
/*==============================================================================
$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr4/ddrss_rd_dqdqs_lpddr4.c#5 $
$DateTime: 2020/08/27 00:18:06 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
09/8/2016  amoussav     Histogram based Read training with support of DCC training algorthm intend to replace previous algorithm 
================================================================================*/
#include "ddrss.h"
#include "bimc.h"
#include <string.h>

// -------------------------------------------------------------------------
// DDR PHY RD DQ-DQS Training 
// -------------------------------------------------------------------------
extern uint8 RD_Training_Switchboard[8][5];

void Training_DDRSS_RD_DQDQS_LPDDR4(DDR_STRUCT *ddr, 
                                    DDR_CHANNEL channel, 
                                    DDR_CHIPSELECT chip_select, 
                                    uint32 clk_freq_khz, 
                                    uint8 prfs_index, 
                                    training_params_t *training_params_ptr,
                                    uint8             *local_vars
                                    ) 
{
    uint8  ch         = 0;
    uint8  cs         = 0;
    PHY_BUS  dq       = DQ;
    PHY_BUS  ca       = CA;
	
	training_data *training_data_ptr;
	training_data_ptr = (training_data *)(&ddr->flash_params.training_data);	

	
	//extern uint8 Training_pivot_plots_Switchboard[8][2];
	
   // uint8 freq_eq_max_training = RD_Training_Switchboard[prfs_index][_C_PB];
	
    // Switch to boot freq to do a low speed memory write to be used for read back during training
    ddr_external_set_clk_speed (200000);
	
	//MC_All_Periodic_Ctrl (ddr, chip_select, 0/* 1 for enable, 0 for disable */); 
	
	// Disable all periodic functions: auto refresh, hw self refresh, periodic ZQCAL, periodic SRR
    BIMC_All_Periodic_Ctrl (ddr, channel, DDR_CS_BOTH, FEATURE_DISABLE/*0 for disable*/);


#if DSF_PXI_TRAINING_EN

#else
    //Enable MC_Auto_refresh
    //MC_Periodic_Auto_Refresh_Ctrl(ddr, chip_select, 1);
    BIMC_Auto_Refresh_Ctrl (channel, chip_select, 1/*1 for enable*/); //DONE
#endif
    for(ch = 0; ch < NUM_CH; ch++)
    {
        // Skip channels which are not enabled
        if(((channel >> ch) & 0x1) == 0x0) continue; 
        for (cs = 0; cs < NUM_CS; cs++)
        {
          if ((chip_select >> cs) & 0x1)
          {
            DDRSS_mem_write (ddr, ch, cs);
          }
        }

    }
        
    // Switch to the training frequency
    ddr_external_set_clk_speed (clk_freq_khz);
    
	// Manual ZQ-CAl 
//	BIMC_ZQ_Calibration(ddr, channel, chip_select); //TODO Check later for 768MHz
	
    for(ch = 0; ch < NUM_CH; ch++)
    {
        // Skip channels which are not enabled
        if(((channel >> ch) & 0x1) == 0x0) continue; 
				
		 if(RD_Training_Switchboard[prfs_index][_V_FSP1]==1)//((freq_eq_max_training) && (clk_freq_khz >= 900000))
        {
      ddr_printf(DDR_NORMAL,"\n\n\n>================    READ TRAINING START    ================<\n" );          
			ddr_printf(DDR_NORMAL,"\n\n\n>================   Inside 1st 2DVCF: Read Training    ================<\n" );
			DDRSS_rd_VREF_CDC_training( ddr, 
										ch, 
										cs,
										chip_select,
										ca,
										dq,
										training_params_ptr,
										(ddrss_rdwr_dqdqs_local_vars *)local_vars,
										clk_freq_khz
									   );                                                  
        }// hprx
	}
	
	for(ch = 0; ch < NUM_CH; ch++)
    {
        // Skip channels which are not enabled
        if(((channel >> ch) & 0x1) == 0x0) continue;
		
        if(RD_Training_Switchboard[prfs_index][_C_PB]==1)//highest frequency
        {
	for (cs = 0; cs < NUM_CS; cs++)
        {
          //=================================================================
          //=================================================================
          //=================================================================
		  
          if( ( (                                     cs==1  ) &&
                (                  chip_select >> cs) & 0x1  ) && 
          	    (prfs_index < MIN_R2R_TRAINING_PRFS) )
          {
              ddr_printf(DDR_NORMAL,"copy READ  CDC from rank 0 to rank 1 in prfs %d \n", prfs_index );
               DDRSS_cpy_cdcext_slave_rd_r0tor1(prfs_index, ch , training_data_ptr);
          } 
          else 
          //=================================================================
          //=================================================================
          //=================================================================
		  
		  if ((chip_select >> cs) & 0x1)
          {
     //  ddr_printf(DDR_NORMAL,"\n\n\n>================    READ TRAINING START    ================<\n" );
       ddr_printf(DDR_NORMAL,"Frequency, %d, Channel, %d, \n\n",clk_freq_khz, ch );
            //ddr_printf(DDR_NORMAL, "START: Read training on Ch: %u Rank: %u\n", ch, cs);

         
            //if(RD_Training_Switchboard[prfs_index][_C_PB]==1)//highest frequency
            //{
                #if DSF_RD_DQDQS_TRAINING_LOG_BEFORE
                ddr_printf(DDR_NORMAL, "\nBEFORE_DDRSS_rd_dqdqs_1D_pbcf, rank, %d\n",  cs);
                DDRSS_rd_dqdqs_log (ddr,
                                    ch, 
                                    cs, 
                                    ca,
                                    dq,
                                    training_params_ptr,
                                    (ddrss_rdwr_dqdqs_local_vars *)local_vars,
                                    clk_freq_khz,
                                    prfs_index);
                #endif
                ddr_printf(DDR_NORMAL, "\nDDRSS_rd_dqdqs_1D_pbcf, rank, %d\n",  cs);
                DDRSS_rd_dqdqs_1D_pbcf (ddr, 
                                ch, 
                                cs, 
                                ca,
                                dq,
                                training_params_ptr,
                                (ddrss_rdwr_dqdqs_local_vars *)local_vars,
                                clk_freq_khz,
                                prfs_index);
                
                                        
                #if DSF_RD_DQDQS_TRAINING_LOG_AFTER
                ddr_printf(DDR_NORMAL, "\nAFTER_DDRSS_rd_dqdqs_1D_pbcf, rank, %d\n",  cs);
                DDRSS_rd_dqdqs_log (ddr, 
                                    ch, 
                                    cs,
                                    ca,
                                    dq,
                                    training_params_ptr,
                                    (ddrss_rdwr_dqdqs_local_vars *)local_vars,
                                    clk_freq_khz,
                                    prfs_index);
                #endif   
            //}//if(training_params_ptr->RD_Training_Switchboard[prfs_index][_C_PB]==1)
            //ddr_printf(DDR_NORMAL, "END  : Read training on Ch: %u Rank: %u\n\n", ch, cs);
            //ddr_external_send_data_to_ddi(local_vars, LOCAL_VARS_AREA_SIZE, &tArgs, (void*)training_params_ptr);
        
            // Store local vars in flash and zero-initialize for use by the next training function.
            // ddr_external_page_to_storage(local_vars, LOCAL_VARS_AREA_SIZE);
          }//if cs
		  else
		  {
		                ddr_printf(DDR_NORMAL, "\n dual_rank if for read, ch %d rank, %d\n",ch,  cs);
	  
		  }
        }//cs
	}

        if(RD_Training_Switchboard[prfs_index][_V_FSP1]==1)//((freq_eq_max_training) && (clk_freq_khz >= 900000))
        {
			ddr_printf(DDR_NORMAL,"\n>================   Inside 2nd 2DVCF: Read Training    ================<\n" );
			DDRSS_rd_VREF_CDC_training( ddr, 
										ch, 
										cs,
										chip_select,
										ca,
										dq,
										training_params_ptr,
										(ddrss_rdwr_dqdqs_local_vars *)local_vars,
										clk_freq_khz
									   );                                                  
        }// hprx
  
            if(RD_Training_Switchboard[prfs_index][_C_CF]==1)//high frequency not the highest
	    {
		for (cs = 0; cs < NUM_CS; cs++)
        {

          //=================================================================
          //=================================================================
          //=================================================================
          if( ( (                                     cs==1  ) &&
                (                  chip_select >> cs) & 0x1  ) && 
          	    (prfs_index < MIN_R2R_TRAINING_PRFS) )
	
          {
              ddr_printf(DDR_NORMAL,"copy READ  CDC from rank 0 to rank 1 in PRFS %d \n", prfs_index );
               DDRSS_cpy_cdcext_slave_rd_r0tor1(prfs_index, ch, training_data_ptr);
          }
          else 
          //=================================================================
          //=================================================================
          //=================================================================


			  if ((chip_select >> cs) & 0x1)
          {
            //if(RD_Training_Switchboard[prfs_index][_C_CF]==1)//high frequency not the highest
            //{
                #if DSF_RD_DQDQS_TRAINING_LOG_BEFORE
                ddr_printf(DDR_NORMAL, "\nBEFORE_DDRSS_rd_dqdqs_1D_cf, rank, %d\n",  cs);
                DDRSS_rd_dqdqs_log (ddr,
                                    ch, 
                                    cs, 
                                    ca,
                                    dq,
                                    training_params_ptr,
                                    (ddrss_rdwr_dqdqs_local_vars *)local_vars,
                                    clk_freq_khz,
                                    prfs_index);
                #endif
                ddr_printf(DDR_NORMAL, "\nDDRSS_rd_dqdqs_1D_cf, rank, %d\n",  cs);
			
                DDRSS_rd_dqdqs_1D_cf (ddr, 
                                ch, 
                                cs, 
                                ca,
                                dq,
                                training_params_ptr,
                                (ddrss_rdwr_dqdqs_local_vars *)local_vars,
                                clk_freq_khz,
                                prfs_index
                                );
                
                                        
                #if DSF_RD_DQDQS_TRAINING_LOG_AFTER
               ddr_printf(DDR_NORMAL, "\nAFTER_DDRSS_rd_dqdqs_1D_cf, rank, %d\n",  cs);
               DDRSS_rd_dqdqs_log (ddr, 
                                    ch, 
                                    cs, 
                                    ca,
                                    dq,
                                    training_params_ptr,
                                    (ddrss_rdwr_dqdqs_local_vars *)local_vars,
                                    clk_freq_khz,
                                    prfs_index);
                #endif   
            //}//if(training_params_ptr->RD_Training_Switchboard[prfs_index][_C_PB]==1)
          }//if cs
        }//cs
	 }
  
        if(RD_Training_Switchboard[prfs_index][_V_FSP0]==1)
        {
          ddr_printf(DDR_NORMAL, "DDRSS_rd_Vref_1D_mprx, both rank, \n");
          DDRSS_rd_Vref_1D_mprx( ddr, 
                              ch, 
                              chip_select, 
                              ca,
                              dq,
                              training_params_ptr,
                              (ddrss_rdwr_dqdqs_local_vars *)local_vars
                              );
        }//mprx	  
 
      //ddr_printf(DDR_NORMAL,"\nFrequency, %d, Channel, %d, \n",clk_freq_khz, ch );
      ddr_printf(DDR_NORMAL,">================    READ TRAINING END      ================<\n" );

    }//ch  
        
    /*  if(Training_pivot_plots_Switchboard[prfs_index][_RD_P]==1)
      {
        uint64 tmp = 0;
        DDRSS_rd_dqdqs_coarse_fine_plot_pivot (ddr, 
                                               training_params_ptr, 
                                               clk_freq_khz,
                                               &tmp);
      }  // DSF_RD_DQDQS_COARSE_FINE_PLOT  
    */
    //Disable MC_Auto_refresh
    //MC_Periodic_Auto_Refresh_Ctrl(ddr, chip_select, 0);
	BIMC_Auto_Refresh_Ctrl (channel, chip_select, 0/*0 for disable*/);
  return;  
}

// ============================================================================================================================
// ======================================      R E A D  DQDQS  T R A I N I N G                =================================
// ============================================================================================================================
boolean DDRSS_rd_dqdqs_1D_pbcf(DDR_STRUCT             *ddr, 
                       uint8                        ch, 
                       uint8                        cs, 
                       PHY_BUS                      ca,
                       PHY_BUS                      dq,
                       training_params_t            *training_params_ptr,
                       ddrss_rdwr_dqdqs_local_vars  *local_vars,
                       uint32                       clk_freq_khz,
                       uint8                        prfs_index
                       )
{
    // ============================================================================================================================
    // ======================================      D E F I N I T I O N S                          =================================
    // ============================================================================================================================
    int                             cdc_edge = 0 ;
    int                           dq_dcc_adj = 0 ;
    int                           dq_dcc_abs = 0 ;
    int                           dqsdcc_adj = 0 ;
    uint32     perbit[NUM_DQ_PCH][BYTE_SIZE] = {{0}} ;
    uint32                         rd_offset = 0 ;
    uint32                 ca0_ddr_phy_base = 0;    
    uint32                         mv_offset = 0 ;
    uint32                             slack = 0 ;
    extern  uint8  bit_remapping_phy2bimc_DQ[NUM_CH][NUM_DQ_PCH][PINS_PER_PHY];
    extern  uint8  bit_remapping_bimc2phy_DQ[NUM_CH][NUM_DQ_PCH][BYTE_SIZE];
    int                                 rf_x = 0 ;
    uint8                           loop_cnt = 0 ;
    uint8                                bit = 0 ;
    uint16                              knob = 0 ;
    uint16                        sweep_size = 0 ;
    uint8                              phy_x = 0 ;
	uint8                               ca_x = 0 ;
    uint8                       remapped_bit = 0 ;
    uint32     dq0_ddr_phy_base = 0;
    uint32        pr_max_midp[3][NUM_DQ_PCH] = {{0},{0},{0}};
    uint32        pr_max_eyew[3][NUM_DQ_PCH] = {{0},{0},{0}};
    uint32        pr_max_strt[3][NUM_DQ_PCH] = {{0},{0},{0}};
    uint32        pr_min_strt[3][NUM_DQ_PCH] = {{199,199,199,199},{199,199,199,199},{199,199,199,199}};
    uint32        pr_min_min_strt = 199;
    uint32        pr_min_stop[3][NUM_DQ_PCH] = {{199,199,199,199},{199,199,199,199},{199,199,199,199}};
    uint32        pr_min_midp[3][NUM_DQ_PCH] = {{199,199,199,199},{199,199,199,199},{199,199,199,199}};
      uint64            fail_pat = 0;
    uint32        midp[NUM_DQ_PCH]={0};
    uint16        dcc_csr = 0;

#if DSF_RD_DQDQS_TRAINING_LOG
   uint32   pr_bus_eyew[NUM_DQ_PCH]  = {0,0};
   uint32   pr_bus_skwr[NUM_DQ_PCH]  = {0,0};
               
   uint32        pr_min_eyew[3][NUM_DQ_PCH] = {{199,199,199,199},{199,199,199,199},{199,199,199,199}};
   uint32        pr_max_stop[3][NUM_DQ_PCH] = {{0,0},{0,0},{0,0}};
   uint32   pr_x                     =  0   ;
   /*char     pr_string[4][25]  ={
                                   " passing region start",
                                   " passing region stop",
                                   " passing region midp",
                                   " passing region eyew"
                                    }; */
#endif 
    //uint32    read_back_pattern[DQ_TRAINING_PATTERN_SIZE] = {0};
    uint64  allbit         = ALL_DQ_PASS_PAT ;
    training_data *training_data_ptr;   
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data); 
    
    // ============================================================================================================================
    // ======================================      I N I T I A L I Z A T I O N                    =================================
    // ============================================================================================================================
    
    // Set DDR Base address registers
        // Set DQ0 base for addressing

    dq0_ddr_phy_base  =  REG_OFFSET_DDR_PHY_CH(ch)+ DQ0_DDR_PHY_OFFSET;
    ca0_ddr_phy_base     =  REG_OFFSET_DDR_PHY_CH(ch)+ CA0_DDR_PHY_OFFSET;

      for (ca_x = 0; ca_x < (uint8)ca; ca_x++)
      {                  
        if (clk_freq_khz <= HIGHEST_MPVREF_PRFS_FREQ)
        {
        DDR_PHY_hal_cfg_global_vref_mprx((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),training_params_ptr->rd_dqdqs.coarse_vref_start_mprx);
	    }
	    else
        // Initialize the global VREF
        {                  
	    // DDR_PHY_hal_cfg_global_hprx_vref_A_C((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),training_params_ptr->rd_dqdqs.coarse_vref_start_hprx);
	    }

      }        

      for (phy_x = 0; phy_x < dq; phy_x++)
      {

        for (bit = 0; bit < BYTE_SIZE; bit++)
        {                  
          remapped_bit  = bit_remapping_bimc2phy_DQ[ch][phy_x][bit];
          DDR_PHY_hal_cfg_pbit_dq_delay ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                         remapped_bit,
                                         0, // 1 for TX
                                         cs, //cs 
                                         READ_PERBIT_INIT);
                                           
          DDR_PHY_hal_cfg_local_vref((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
                                     cs, 
                                     remapped_bit,  
                                     LOCAL_VREF_MID_VALUE );
                                           
        }//bit  
  
        // Set the local VREF for DQS
        DDR_PHY_hal_cfg_local_vref((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), cs, 0xA,  LOCAL_VREF_MID_VALUE ); 
     
      }//phy_x
      rd_offset=READ_PERBIT_INIT; //COARSE AND FINE OFFSET

    
    //clearing the histogram initializing to Zero
    memset(local_vars->failcount_histogram, 0,3 * NUM_DQ_PCH * PINS_PER_PHY * HISTOGRAM_SIZE);
    memset(local_vars->pass_reg           , 0,3 * NUM_DQ_PCH * PINS_PER_PHY * 4);
    
    // ======================================      cdc ref                   =================================
    DDRSS_cdcref_init(local_vars->cdc_ref);
    // ============================================================================================================================

    // ============================================================================================================================
    // ======================================     DQ RD     C D C           S W E E P I N G       =================================
    // ======================================     TO   C A P T U R E      H I S T O G R A M       =================================
    // ============================================================================================================================
    sweep_size= DDRSS_get_sweep_size_rd(clk_freq_khz);
    //sweep_size = 58;//Need to be fixed for RCW enable frequencies

    for (knob = 0;  knob < sweep_size;  knob++)
    {
        //  =================================Set knob start
        for (phy_x = 0; phy_x < dq ; phy_x++)
        {
            //HWIO_OUTX ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG ,local_vars->cdc_ref[knob][CDC_L]);
            //ddr_printf (DDR_NORMAL, "Address %6X, Coarse %6X,\n",dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),local_vars->cdc_ref[knob][COARSE_L]);
            //ddr_printf (DDR_NORMAL, "Address %6X, Fine   %6X,\n",dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),local_vars->cdc_ref[knob][FINE_L]);
            DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
	   											cs, 
	   											local_vars->cdc_ref[knob ][COARSE_L],
	   											local_vars->cdc_ref[knob ][FINE_L] ) ;
		/*
			DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
                                            local_vars->cdc_ref[knob][COARSE_L], 
                                            0x1, // 0 for fine_delay 1 for coarse 
                                            HP_MODE, 
                                            cs);   
        
            DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                            local_vars->cdc_ref[knob][FINE_L], 
                                            0x0, // 0 for fine_delay 1 for coarse 
                                            HP_MODE, 
                                            cs);  
        */                                    
        }//phy_x
        //  =================================Set knob end
        for (loop_cnt = training_params_ptr->rd_dqdqs.max_loopcnt; loop_cnt > 0; loop_cnt --)
        {
            fail_pat    = DDRSS_mem_read_Get_Fail_pat(ch,cs);
            allbit      = DDRSS_fail2hist( fail_pat , local_vars->failcount_histogram, knob);
            
             if(allbit == ALL_DQ_FAIL_PAT) break;
        }//loop count
    }  //End of knob loop
// ============================================================================================================================
// ======================================      calculation                   =================================
// ============================================================================================================================
    for (phy_x = 0; phy_x < dq; phy_x++)
    {
        for (bit = 0; bit < BYTE_SIZE; bit++)
        {
            for (rf_x = 0; rf_x < 3; rf_x++)
            {
                //remapped_bit  =  bit_remapping_bimc2phy_DQ  [ch][phy_x][bit];
                DDRSS_passing_region_scan(&(local_vars->pass_reg[rf_x][phy_x][bit][STRT]),
                                          &(local_vars->pass_reg[rf_x][phy_x][bit][STOP]),
                                           local_vars->failcount_histogram [rf_x][phy_x][bit],
                                           0,sweep_size);
                local_vars->pass_reg[rf_x][phy_x][bit][MIDP]  = ((local_vars->pass_reg[rf_x][phy_x][bit][STOP]  + local_vars->pass_reg[rf_x][phy_x][bit][STRT] ) >>1 ); // midpoint equal to average
                local_vars->pass_reg[rf_x][phy_x][bit][EYEW]  = (local_vars->pass_reg[rf_x][phy_x][bit][STOP]   - local_vars->pass_reg[rf_x][phy_x][bit][STRT] )  ; // eywidth  equal to stop - start
                if ( pr_max_midp[rf_x][phy_x] < local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ) { pr_max_midp[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ; }
                if ( pr_max_eyew[rf_x][phy_x] < local_vars->pass_reg[rf_x][phy_x][bit][EYEW] ) { pr_max_eyew[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][EYEW] ; }
                if ( pr_min_stop[rf_x][phy_x] > local_vars->pass_reg[rf_x][phy_x][bit][STOP] ) { pr_min_stop[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][STOP] ; }
                if ( pr_max_strt[rf_x][phy_x] < local_vars->pass_reg[rf_x][phy_x][bit][STRT] ) { pr_max_strt[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][STRT] ; }
                if ( pr_min_midp[rf_x][phy_x] > local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ) { pr_min_midp[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ; }
                if ( pr_min_strt[rf_x][phy_x] > local_vars->pass_reg[rf_x][phy_x][bit][STRT] ) { pr_min_strt[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][STRT] ; }
#if DSF_RD_DQDQS_TRAINING_LOG                
                if ( pr_min_eyew[rf_x][phy_x] > local_vars->pass_reg[rf_x][phy_x][bit][EYEW] ) { pr_min_eyew[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][EYEW] ; }
                if ( pr_max_stop[rf_x][phy_x] < local_vars->pass_reg[rf_x][phy_x][bit][STOP] ) { pr_max_stop[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][STOP] ; }
#endif
                //if (( local_vars->pass_reg[rf_x][phy_x][bit][EYEW] == 0 ) || (local_vars->pass_reg[rf_x][phy_x][bit][STRT] > local_vars->pass_reg[rf_x][phy_x][bit][STOP]))
                if (( local_vars->pass_reg[rf_x][phy_x][bit][EYEW] < sweep_size/10 ) || (local_vars->pass_reg[rf_x][phy_x][bit][STRT] > local_vars->pass_reg[rf_x][phy_x][bit][STOP]))
				{
                     ddr_printf(DDR_ERROR, "\nDDR ABORT: RD 1D PBCF ZERO EYE WIDTH, Frequency = %d, Channel = %d, Rank = %d, Byte = %d, Bit = %d\n", clk_freq_khz, ch, cs, phy_x, bit );
                     ddr_abort();
                }
            }//rf_x
        }//bit
        // ============================================================================================================================
        // ==========================================             S P E C   C h e c k            ======================================
        // ============================================================================================================================
#if DSF_RD_DQDQS_TRAINING_LOG     
		pr_bus_eyew[phy_x]  =local_vars->cdc_ref[pr_min_stop[2][phy_x]][DELAY_L ]  - local_vars->cdc_ref[pr_max_strt[2][phy_x]][DELAY_L ];
        pr_bus_skwr[phy_x]  =local_vars->cdc_ref[pr_max_midp[2][phy_x]][DELAY_L ]  - local_vars->cdc_ref[pr_min_midp[2][phy_x]][DELAY_L ];
#endif		
        //ddr_printf (DDR_NORMAL, "\n pr_max_eyew[2][dq%d]=, %4d,"  ,phy_x,local_vars->cdc_ref[pr_max_eyew[2][phy_x]][DELAY_L]);
        //ddr_printf (DDR_NORMAL, "\n pr_bus_skwr[dq%d]   =, %4d,\n",phy_x,pr_bus_skwr[phy_x]);
		
        // ============================================================================================================================
        // ========================================== D U T Y   C Y C L E   D I S T O R T I O N  ======================================
        // ============================================================================================================================
        if(RD_Training_Switchboard[prfs_index][_DCC]==1)
        {
            dq_dcc_adj                                               =  (pr_max_eyew[0/*even*/][phy_x]-pr_max_eyew[1/*ODD*/][phy_x]);
            dqsdcc_adj                                               =   pr_max_midp[0/*even*/][phy_x]-pr_max_midp[1/*ODD*/][phy_x];
            cdc_edge   = DDRSS_wich_phase((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),cs,dqsdcc_adj);
            dcc_csr = DDRSS_rd_dcc2csr   (dqsdcc_adj);
            DDR_PHY_hal_dqsdcc_read_CSR ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),cs,dcc_csr);
	    training_data_ptr->results.rd_dqdqs.rd_dcc[ch][cs][phy_x] = dcc_csr;
           //cdc_edge   =  DDR_PHY_hal_dqsdcc_read ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),cs,dqsdcc_adj);
		   
		   dq_dcc_abs=(dq_dcc_adj<0) ? -dq_dcc_adj :dq_dcc_adj;

        #if DSF_SMALL_EYE_DETECTION_LOG
        if (prfs_index == HIGHEST_TRAINED_PRFS_FREQ)
        {
            ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 5: RD DQ DCC = %d, Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", dq_dcc_adj, clk_freq_khz, ch, cs, phy_x );
        }
        #endif
        if((dq_dcc_abs >=   training_params_ptr->rd_dqdqs.max_dq_dcc) && (prfs_index==MAX_TRAINING_FREQ_INDEX) && (training_params_ptr->rd_dqdqs.max_dq_dcc_enable==1))
          {
             ddr_printf(DDR_ERROR, "\n SCREEN 5: RD DQ DCC SCREEN  Abort (dq_dcc_adj = %d), Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", dq_dcc_adj, clk_freq_khz, ch, cs, phy_x );
             training_params_ptr->small_eye_abort = 1;
          }
		   
		}   
             pr_min_min_strt= (pr_min_strt[1][phy_x] <pr_min_strt[0][phy_x]) ? pr_min_strt[1][phy_x] : pr_min_strt[0][phy_x];
            slack = rd_offset -  (pr_max_midp[cdc_edge][phy_x]- pr_min_midp[cdc_edge][phy_x]);
          /*   if( (   ( pr_min_min_strt-1 )    < slack ) && //panks
			    (   ( pr_min_min_strt-3 )    >  0    )
			  )
            {
               mv_offset =pr_min_min_strt-3 ;
           }
            else
            {
               mv_offset = slack;
            } */
			 mv_offset = (pr_min_min_strt < slack)? pr_min_min_strt : slack;
		  	 mv_offset = (mv_offset <= 3) ? mv_offset : (mv_offset - 3); //extra margin for left edge.
			 midp[phy_x] = pr_min_midp[cdc_edge][phy_x]  -mv_offset;
		//	ddr_printf (DDR_NORMAL, "\n Mid point value: (midp = %d), (mv_offset = %d) \n",midp[phy_x],mv_offset);

        // ============================================================================================================================
        // Write the trained coarse and fine center to the active CDC register			
       DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
	   											cs, 
	   											local_vars->cdc_ref[midp[phy_x] ][COARSE_L],
	   											local_vars->cdc_ref[midp[phy_x] ][FINE_L] ) ;

    /*    DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
                                    local_vars->cdc_ref[midp[phy_x] ][COARSE_L],
                                    0x1,  // 0 for fine_delay 1 for coarse 
                                    HP_MODE, 
                                    cs);   
                                    
         DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
                                    local_vars->cdc_ref[midp[phy_x] ][FINE_L],
                                    0x0,  // 0 for fine_delay 1 for coarse 
                                    HP_MODE, 
                                    cs);     
     */                               
        // ============================================================================================================================
        // Write the trained coarse and fine to the EXT registers
        DDR_PHY_hal_cfg_cdcext_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)) ,
                                        cs,//cs
                                        local_vars->cdc_ref[midp[phy_x] ][COARSE_L],
                                        local_vars->cdc_ref[midp[phy_x] ][FINE_L  ],
                                        prfs_index
                                        );

        // ============================================================================================================================
        // setting perbit cdc only for maximum frequency

        for (bit = 0; bit < BYTE_SIZE; bit++)
        {
            perbit[phy_x][bit]        = rd_offset   - mv_offset -   (local_vars->pass_reg[cdc_edge][phy_x][bit][MIDP]  -pr_min_midp[cdc_edge][phy_x]  )  ;
            if (perbit[phy_x][bit] > 0xf){ perbit[phy_x][bit]=0xf;}
            remapped_bit  =        bit_remapping_bimc2phy_DQ[ch][phy_x][bit];
            //ddr_printf (DDR_NORMAL,"RD Byte %d PHY bit %d Per bit %d\n",phy_x,remapped_bit,perbit[bit]);
            DDR_PHY_hal_cfg_pbit_dq_delay((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                            remapped_bit,
                                            0, // 1 for Tx
                                            cs,//cs
                                            perbit[phy_x][bit]);

	    training_data_ptr->results.rd_dqdqs.perbit_delay[ch][cs][phy_x][remapped_bit] = perbit[phy_x][bit];
        }
            //ddr_printf (DDR_NORMAL,"\n");
    }//phy_x
    
#if DSF_RD_DQDQS_TRAINING_LOG              
// ============================================================================================================================
// ======================================              L O G  P R I N T                       =================================
// ============================================================================================================================
#if DSF_RD_DQDQS_TRAINING_LOG_HIST
      ddr_printf(DDR_NORMAL,"\nFrequency, %d, Channel, %d, \n",clk_freq_khz, ch );
    for (knob=0; knob < sweep_size-1; knob++)
    {
        for (phy_x = 0; phy_x < dq; phy_x++)
        {
            ddr_printf (DDR_NORMAL, "DQ%d,",phy_x);
            for (rf_x = 2; rf_x >= 0; rf_x--)
            {
                for (bit = 0; bit < BYTE_SIZE; bit++)
                {
                    if(knob==local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ){ddr_printf (DDR_NORMAL, " X,");}
                    else{ddr_printf (DDR_NORMAL, "%2d,",local_vars->failcount_histogram[rf_x][phy_x][bit][knob]);}
                }
                     if (         knob == pr_min_strt[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<min_S,");}
                else if (         knob == pr_max_strt[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<max_S,");}
                else if (         knob == pr_min_midp[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<min_M,");}
                else if (         knob == pr_max_midp[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<max_M,");}
                else if (         knob == pr_min_stop[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<min_E,");}
                else if (         knob == pr_max_stop[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<max_E,");}
                else if ( local_vars->cdc_ref[knob  ][FINE_L] == 0 ) {ddr_printf ( DDR_NORMAL, "      0,");}
                else                                                 {ddr_printf ( DDR_NORMAL, "       ,");}
            }
            ddr_printf(DDR_NORMAL,"%3d,%2d,%2d,%4d,%3X,",knob,
                                     local_vars->cdc_ref[knob][COARSE_L],
                                     local_vars->cdc_ref[knob][FINE_L  ],
                                     local_vars->cdc_ref[knob][DELAY_L ],
                                     local_vars->cdc_ref[knob][CDC_L   ]);
        }//phy_x
        ddr_printf(DDR_NORMAL, "\n");
    }//knob
 #endif   

    for (phy_x = 0; phy_x < dq; phy_x++)
    {
        ddr_printf (DDR_NORMAL,"\n DQ_%d,midp, %d,coarse, %d, fine, %d,\n"
                        ,phy_x,midp[phy_x]
                        ,local_vars->cdc_ref[midp[phy_x] ][COARSE_L]
                        ,local_vars->cdc_ref[midp[phy_x] ][FINE_L]);
            // ============================================================================================================================
    
            for (bit = 0; bit < BYTE_SIZE; bit++)
            {
                ddr_printf (DDR_NORMAL, "%3d,",bit);
            }
            ddr_printf (DDR_NORMAL, " bit,\n");
            ddr_printf (DDR_NORMAL, " SLT Print, RD_PHY_BIT ,%d ,%d ,%d ,",ch,cs,phy_x);
            for (bit = 0; bit < BYTE_SIZE; bit++)
            {
                remapped_bit  =  bit_remapping_bimc2phy_DQ[ch][phy_x][bit] ;
                ddr_printf (DDR_NORMAL, "%3d,",remapped_bit);
            }
            //ddr_printf (DDR_NORMAL, " PHY_bit,\n");
            // ============================================================================================================================
            for (pr_x = 0; pr_x < 4; pr_x++)
            {
				 if(pr_x==0)
				{
					ddr_printf (DDR_NORMAL, "\n SLT Print, RD_PASS_START ,%d ,%d ,%d ,",ch,cs,phy_x);
					
				}
				else
				{
					if(pr_x==1)
					{
						ddr_printf (DDR_NORMAL, "\n SLT Print, RD_PASS_STOP ,%d ,%d ,%d ,",ch,cs,phy_x);
					}
					else
					{
						if(pr_x==2)
						{
							ddr_printf (DDR_NORMAL, "\n SLT Print, RD_PASS_MIDP ,%d ,%d ,%d ,",ch,cs,phy_x);
							
						}
						else
						{
							
							ddr_printf (DDR_NORMAL, "\n SLT Print, RD_PASS_EYEW ,%d ,%d ,%d ,",ch,cs,phy_x);
						}
						
					}
			
				} 
			    for (bit = 0; bit < BYTE_SIZE; bit++)
                {
                    ddr_printf (DDR_NORMAL, "%3d,",local_vars->pass_reg[2][phy_x][bit][pr_x]);
                }

                    //ddr_printf (DDR_NORMAL, "%s\n",pr_string[pr_x]);
            }
            // ============================================================================================================================
            ddr_printf (DDR_NORMAL, "\n SLT Print, RD_PBIT_DELAY ,%d ,%d ,%d ,",ch,cs,phy_x);
            for (bit = 0; bit < BYTE_SIZE; bit++)
            {
                ddr_printf (DDR_NORMAL, "%3d,",perbit[phy_x][bit]);
            }
            // ============================================================================================================================
           // ddr_printf (DDR_NORMAL, "%s\n"," perbit Delay,");
        ddr_printf (DDR_NORMAL, "\n pr_bus_eyew[%d](ps)=, %d ,\n",phy_x, pr_bus_eyew[phy_x]);
        ddr_printf (DDR_NORMAL, "pr_bus_skwr[%d](ps)=, %d ,\n",phy_x, pr_bus_skwr[phy_x]);
    }//phy_x
#endif 
    return(1);
}// END OF FUNCTION
// ============================================================================================================================
// ======================================      R E A D  DQDQS  T R A I N I N G                =================================
// ============================================================================================================================
boolean DDRSS_rd_dqdqs_1D_cf(DDR_STRUCT             *ddr,
                       uint8                        ch,
                       uint8                        cs,
                       PHY_BUS                      ca,
                       PHY_BUS                      dq,
                       training_params_t            *training_params_ptr,
                       ddrss_rdwr_dqdqs_local_vars  *local_vars,
                       uint32                       clk_freq_khz,
                       uint8                        prfs_index
                       )
{
    // ============================================================================================================================
    // ======================================      D E F I N I T I O N S                          =================================
    // ============================================================================================================================


    extern  uint8  bit_remapping_phy2bimc_DQ[NUM_CH][NUM_DQ_PCH][PINS_PER_PHY];
    extern  uint8  bit_remapping_bimc2phy_DQ[NUM_CH][NUM_DQ_PCH][BYTE_SIZE];
    uint8                           loop_cnt = 0 ;
    uint16                              knob = 0 ;
    uint16                        sweep_size = 0 ;
    uint8                              phy_x = 0 ;
    uint32     dq0_ddr_phy_base = 0;
     uint8     fail_histogram[3][NUM_DQ_PCH][HISTOGRAM_SIZE]={{{0}}};
  FAILCELL                          fail_cell;
    uint8     pr[NUM_DQ_PCH][NUM_PR_PARAMS];
    uint8 scaled_prfs_indx                   = 0;
    uint8 scale                              = 0;
    uint32 scaled_cdc_delay_in_ps            = 0;    
    uint32 target_freq             = 0;
    uint32 target_period           = 0;
    uint32 period                  = 0;

    // ============================================================================================================================
    // ======================================      I N I T I A L I Z A T I O N                    =================================
    // ============================================================================================================================
    training_data *training_data_ptr;   
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);

    // Set DDR Base address registers
    dq0_ddr_phy_base  =  REG_OFFSET_DDR_PHY_CH(ch)+ DQ0_DDR_PHY_OFFSET;


    //clearing the histogram initializing to Zero
    memset(fail_histogram, 0,3 * NUM_DQ_PCH *HISTOGRAM_SIZE);
    DDRSS_cdcref_init(local_vars->cdc_ref);//cdc ruler init

    // ============================================================================================================================

    // ============================================================================================================================
    // ======================================     DQ RD     C D C           S W E E P I N G       =================================
    // ======================================     TO   C A P T U R E      H I S T O G R A M       =================================
    // ============================================================================================================================
    sweep_size= DDRSS_get_sweep_size_rd(clk_freq_khz);
    //sweep_size=52;
    for (knob = 0;  knob < sweep_size;  knob++)
    {
        //  =================================Set knob start
        for (phy_x = 0; phy_x < dq ; phy_x++)
        {
            DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
	   											cs, 
	   											local_vars->cdc_ref[knob ][COARSE_L],
	   											local_vars->cdc_ref[knob ][FINE_L] ) ;
			/*
            DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                            local_vars->cdc_ref[knob][COARSE_L],
                                            0x1, // 0 for fine_delay 1 for coarse
                                            HP_MODE,
                                            cs);

            DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                            local_vars->cdc_ref[knob][FINE_L],
                                            0x0, // 0 for fine_delay 1 for coarse
                                            HP_MODE,
                                            cs);
         */
        }//phy_x
        fail_cell.w=0;
        for (loop_cnt = training_params_ptr->wr_dqdqs.max_loopcnt; loop_cnt > 0; loop_cnt --)
        {
                   fail_cell.w |=  DDRSS_mem_read_Get_Fail_pat(ch,cs);
        }//loop count
		for (phy_x = 0; phy_x < dq; phy_x++)
        {
            fail_histogram [0][phy_x][knob]=fail_cell.b[0][phy_x] ;
            fail_histogram [1][phy_x][knob]=fail_cell.b[1][phy_x] ;
            fail_histogram [2][phy_x][knob]=fail_cell.b[0][phy_x] | fail_cell.b[1][phy_x];
        }//phy_x
    }//knob
    // ============================================================================================================================
    // ======================================      calculation                   =================================
    // ============================================================================================================================
    for (phy_x = 0; phy_x < dq; phy_x++)
    {
        DDRSS_passing_region_scan(  &pr[phy_x][STRT],
                                    &pr[phy_x][STOP],
                                    fail_histogram[2][phy_x],
                                    0,sweep_size);
        pr[phy_x][MIDP]   =     (pr[phy_x][STOP]  + pr[phy_x][STRT])>>1 ;
        pr[phy_x][EYEW]   =      pr[phy_x][STOP]  - pr[phy_x][STRT];
        // ============================================================================================================================
        // ==========================================             S P E C   C h e c k            ======================================
        // ============================================================================================================================
        
        if((pr[phy_x][EYEW] == 0) || (pr[phy_x][STRT] > pr[phy_x][STOP]))
          {
             ddr_printf(DDR_ERROR, "\nDDR ABORT: RD 1D CF ZERO EYE WIDTH, Frequency = %d, Channel = %d, Rank = %d, Byte = %d, Bit = %d\n", clk_freq_khz, ch, cs, phy_x );
             ddr_abort();
          }
        if(SED_ENABLE){ 
            #if DSF_SMALL_EYE_DETECTION_LOG
            ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 1: RD MINIMUM EYE WIDTH = %d (ps) = %d (f steps), Vref check point = %d (step) = - (mV), Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", pr[phy_x][EYEW] * FINE_STEP_IN_PS, pr[phy_x][EYEW], DDRSS_get_active_rd_vref(ch, phy_x, clk_freq_khz, cs), clk_freq_khz, ch, cs, phy_x);	
            #endif
            if((pr[phy_x][EYEW] < training_params_ptr->rd_dqdqs.min_eye_width) && (training_params_ptr->rd_dqdqs.min_eye_width_enable==1))
              {
                 ddr_printf(DDR_ERROR, "\n SCREEN 1: RD MINIMUM EYE WIDTH Abort (EYEW = %d), Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", pr[phy_x][EYEW], clk_freq_khz, ch, cs, phy_x );
                 training_params_ptr->small_eye_abort = 1;
              }
//*** SLT Print starts
                g_sed_struct_val.training = g_str_read;
                g_sed_struct_val.param_name = "RD_EYE_WIDTH";
                g_sed_struct_val.param_steps = pr[phy_x][EYEW];
                g_sed_struct_val.param_value = (pr[phy_x][EYEW] ) * FINE_STEP_IN_PS;
                g_sed_struct_val.param_units = g_str_unit_ps;
                g_sed_struct_val.vref_type = "VREF_TRAIN";
                g_sed_struct_val.vref_steps = DDRSS_get_active_rd_vref(ch, phy_x, clk_freq_khz, cs);
                g_sed_struct_val.vref_value = (g_sed_struct_val.vref_steps * training_params_ptr->rd_dqdqs.vref_step * 2.9)+60;
                g_sed_struct_val.freq = clk_freq_khz;
                g_sed_struct_val.ch = ch;
                g_sed_struct_val.cs = cs;
                g_sed_struct_val.byte_lane = phy_x;
                //abort rd eye width
                if (pr[phy_x][EYEW] < training_params_ptr->ddr_abort.min_rd_eye_width){
                    g_abort_flag = 1;
                    training_params_ptr->small_eye_abort = 1;
                }
                if (((g_abort_flag)&& (training_params_ptr->ddr_abort.min_rd_eye_width_enable)) || (g_sed_flag)){    
                    DDRSS_SED_prints_struct();
                }
//*** SLT Print ends
        }

        // ============================================================================================================================
        // Write the trained coarse and fine center to the active CDC register
		DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
											cs, 
											local_vars->cdc_ref[pr[phy_x][MIDP] ][COARSE_L],
											local_vars->cdc_ref[pr[phy_x][MIDP] ][FINE_L] ) ;

		/*
        DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                    local_vars->cdc_ref[   pr[phy_x][MIDP]   ][COARSE_L],
                                    0x1,  // 0 for fine_delay 1 for coarse
                                    HP_MODE,
                                    cs);
        DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                    local_vars->cdc_ref[   pr[phy_x][MIDP]   ][FINE_L],
                                    0x0,  // 0 for fine_delay 1 for coarse
                                    HP_MODE,
                                    cs);
        */
        // Write the trained coarse and fine to the EXT registers
        DDR_PHY_hal_cfg_cdcext_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)) ,
                                        cs,//cs
                                        local_vars->cdc_ref[   pr[phy_x][MIDP]   ][COARSE_L],
                                        local_vars->cdc_ref[   pr[phy_x][MIDP]   ][FINE_L  ],
                                        prfs_index
                                        );

           
       training_data_ptr->results.rd_dqdqs.coarse_cdc[prfs_index][ch][cs][phy_x] =  local_vars->cdc_ref[   pr[phy_x][MIDP]   ][COARSE_L] ;
       training_data_ptr->results.rd_dqdqs.fine_cdc[prfs_index][ch][cs][phy_x]   =  local_vars->cdc_ref[   pr[phy_x][MIDP]   ][FINE_L  ] ;
     }//phy_x
	 
	 
#if DSF_RD_DQDQS_TRAINING_LOG
// ============================================================================================================================
// ======================================              L O G  P R I N T                       =================================
// ============================================================================================================================
    for (phy_x = 0; phy_x < dq; phy_x++)
    {
        ddr_printf(DDR_NORMAL, "  \n  strt= %d, stop= %d , eyew= %d (%d ps) ,\n",
                pr[phy_x][STRT],
                pr[phy_x][STOP],
                pr[phy_x][EYEW]
				,local_vars->cdc_ref[   pr[phy_x][EYEW]   ][DELAY_L]);
        ddr_printf (DDR_NORMAL  , "  \n  DQ%d,midp, %d, coarse, %d, fine, %d, Delay(ps), %d,  \n"
                                , phy_x
                                , pr[phy_x][MIDP]
                                , local_vars->cdc_ref[ pr[phy_x][MIDP] ][COARSE_L]
                                , local_vars->cdc_ref[ pr[phy_x][MIDP] ][  FINE_L]
                                , local_vars->cdc_ref[ pr[phy_x][MIDP] ][ DELAY_L]);
        // ============================================================================================================================
        ddr_printf (DDR_NORMAL, "    pr_bus_eyew[%d](ps)=, %d ,\n",phy_x, pr[phy_x][EYEW]);
    }//phy_x
#endif

    // ============================================================================================================================
    // ======================================              scaling                     =================================
    // ============================================================================================================================

    if(clk_freq_khz < LOWEST_TRAINED_PRFS_FREQ) 
    //if(SCALED_FREQ_EN)    //TODO : remove once scaling is fixed
    {
      for (scale = 1; scale <= NUM_SCALE_BANDS; scale++)
      {
        // Calculate the scaled PRFS index
        scaled_prfs_indx = prfs_index - scale ;
        target_freq      = SCALE_FREQ(scaled_prfs_indx); //scaled_prfs_indx   
        target_period = (CONVERT_CYC_TO_PS / target_freq);
        period =(CONVERT_CYC_TO_PS / clk_freq_khz);
        
        for (phy_x = 0; phy_x < dq; phy_x++)
        {   
           //Formula for scaling
		 //scaled_cdc_delay_in_ps = (clk_freq_khz * local_vars->cdc_ref[ pr[phy_x][MIDP] ][ DELAY_L])/target_freq; //SCALE_FREQ(scale); 
                 scaled_cdc_delay_in_ps = ((target_period/4)+ ((local_vars->cdc_ref[ pr[phy_x][MIDP] ][ DELAY_L]) - (period/4)));
 
         
#if DSF_RD_DQDQS_TRAINING_LOG
          ddr_printf(DDR_NORMAL,"Source delay %d ps  Target delay %d ps\n",
                                 local_vars->cdc_ref[ pr[phy_x][MIDP] ][ DELAY_L],scaled_cdc_delay_in_ps); 
#endif
                                 
          DDRSS_RD_midpoint_to_CDC (ddr,
                                    scaled_cdc_delay_in_ps,
                                    target_freq,
                                    ch,
                                    cs,
                                    phy_x,
                                    scaled_prfs_indx
                                   );
        } //phy_x
      }
    }    	 
	 
    return(1);
}// END OF FUNCTION


#if DSF_RD_DQDCC_EN

void DDRSS_set_ca_wr_dcc_to_compensate_rd_dq_dcc
                                  (DDR_STRUCT                   *ddr, 
                                   uint8                        ch, 
                                   DDR_CHIPSELECT               chip_select,
                                   PHY_BUS                      ca,
                                   PHY_BUS                      dq,
                                   training_params_t            *training_params_ptr,
                                   uint32                       clk_freq_khz,
                                   uint8                        prfs_indx,
                                   ddrss_rdwr_dqdqs_local_vars  *local_vars
                                  )
{
    int                               ca_dcc = 0;
    uint32                   io_ext_register = 0;
    uint8                              phy_x = 0 ;
    uint8                                 cs = 0 ;
    uint8                               ca_x = 0 ;
    uint8                          prfs_band = 0 ;
    uint32     ca0_ddr_phy_base = 0;
    int                  max_dcc[NUM_CA_PCH] = {0};
    int                  min_dcc[NUM_CA_PCH] = {199,199};
// ============================================================================================================================
// ======================================      I N I T I A L I Z A T I O N                    =================================
// ============================================================================================================================
    ca0_ddr_phy_base  =  REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;

// ============================================================================================================================
// ======================================              P R O C E S S I N G                    =================================
// ============================================================================================================================

    for(cs=0;cs<NUM_CS;cs++)
    {
        if ((chip_select >> cs) & 0x1)
        {
            for (phy_x = 0; phy_x < dq; phy_x++)
            {
                ca_x=phy_x>>1;//ca_x=0 for DQ=0,1 and ca_x=1 for DQ=2,3)
                // TODO: Read DCC from registers
                // ================================================================================================================
                //if (max_dcc[ca_x]   <   training_data_ptr->results.temp.rd_dq_dcc[ch][cs][phy_x])
                //{
                //    max_dcc[ca_x]   =   training_data_ptr->results.temp.rd_dq_dcc[ch][cs][phy_x];
                //}
                //if (min_dcc[ca_x]   >   training_data_ptr->results.temp.rd_dq_dcc[ch][cs][phy_x])
                //{
                //    min_dcc[ca_x]   =   training_data_ptr->results.temp.rd_dq_dcc[ch][cs][phy_x];
                //}
                // ================================================================================================================

            }
        }
    }
// ============================================================================================================================
// ======================================              S E T   A N D   S T O R E              =================================
// ============================================================================================================================
    
    for (ca_x = 0; ca_x < ca; ca_x++)
    {                  
        ca_dcc=(max_dcc[ca_x] + min_dcc[ca_x])>>1;
        if( ca_dcc >  2){ca_dcc =  2;}
        if( ca_dcc < -2){ca_dcc = -2;}
        if( ca_dcc < 0 )
        {
            ca_dcc= -ca_dcc;
            ca_dcc=  ca_dcc <<4;
        }
           
        for (prfs_band = prfs_indx; prfs_band < NUM_PRFS_BANDS; prfs_band++)
        {
          // TODO: Read DCC from register
          //io_ext_register  = ((training_data_ptr->results.dcc.iodqs_stat_ca [prfs_indx][ch][ca_x]) << 10);
          HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)) + (4 * prfs_band), DDR_PHY_DDRPHY_DCCEXT_PADDCC_0_CTL_CFG, io_ext_register);
        }            
           
        //SET_THE_DCC((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), training_data_ptr->results.wr_dqdqs.wr_io_dcc[ch][ca_x]);)
    }    
    
}
#endif//#if DSF_RD_TALOS_HPVREF_TRAINING_EN

//prior to this function CDC will be centered during pbit training
boolean DDRSS_rd_VREF_CDC_training(	DDR_STRUCT              *ddr, 
									uint8                        ch, 
									uint8                        cs,
									DDR_CHIPSELECT               chip_select,
									PHY_BUS                      ca,
									PHY_BUS                      dq,
									training_params_t            *training_params_ptr,
									ddrss_rdwr_dqdqs_local_vars  *local_vars,
									uint32                       clk_freq_khz
								   )
{	
   // uint8 trnd_vref_pr[NUM_DQ_PCH][2] = {{0}};
   // uint8 pass_hist[MAXVREF][NUM_DQ_PCH][2] = {{{0}}};

    
    //pr[byte][2] = byte's start, stop @ trained global vref.
    // generate the CDC_knob here.
    /*
	1) Call Vref_off training (TB implemented in the end)
    2) Call DDRSS_RD_2D_sweep -> performs 2D sweep of VREF(global steps) and CDC(fine steps) , Vref trim offset to 
                                either midvalue or as trained in step 1. This is per Byte training/ rank
    3) Call DDRSS_pbit_vref_sweep-> This api finds the best Vref trim setting and cdc setting for every bit.
	*/
    /*
	1)Call Vref_offset_training:
        a) Initialize all channels:
            (i) Hi Z to DRAM and MSM TX
            (ii) Set Global Vref to midvalue on all the channels CA PHY
        b) Set up and Shmoo:
        
            (i)
            for CS (0..1)
            {
                for Byte(0 ..1)
                {
                    for (bit 0 .. 7)
                    {
                        prepare the scan_mask; -> 1 for the bit in question and 0 for all the bits.
                        all_found = 0;
                        for ch (0 ..1)
                        {
                            CSR_enable_training[ch][byte][bit] = EN;
                        }
                        Shmoo Vref_trim_off values
                        for (vref trim = 0.. 7)
                        {
                            broad cast the Trim Values
                            set preamble mode for contiguous DQS toggle in all the Channels
                            for ch (0 .. 1)
                            {
                                scan the bit in question for a 0 to 1 transition:
                                    read the data from each channel;
                                    check if read_bit  = 1;
                                    
                                if(((read_bit == 1) && (FOUND_ONE_FLAG[ch][cs][byte][bit] == 0) ||
                                   ((read_bit == 0 ) && (vref_trim == 7)))
                                {
                                    FOUND_ONE_FLAG[ch][cs][byte][bit] = 1;
                                    all_found++;
                                    vref_trim_trained[ch][cs][byte][bit] = vref_trim;
                                }
                                
                            }
                            if(all_found == NUM_CH)
                            {
                                break;
                                EG: BYTE = 0, BIT = 3 , CH 0_vref trim = 3, Ch_1_vref_trim = 4. Vref trim loop will stop @ 4
                            }
                        }
                    }
                }//End of Byte
             }//End of CS
	*/		 
//--------------------------------------------End of  Vref_offset_training:--------------------------------------------------------  
        
        //For(ch 0 ..1)
		
            //for (cs 0 .. 1)
			for (cs = 0; cs < NUM_CS; cs++)	
            {
                if ((chip_select >> cs) & 0x1)
				{
					//2) Call DDRSS_RD_2D_sweep :
					DDRSS_RD_2D_sweep
					(
						ddr, 
						ch, 
						cs, 
						ca,
						dq,
						training_params_ptr,
						local_vars,
						clk_freq_khz,
						1	 // sweep_step
					);
                    
 //88888*************************************** DO FINE TRAINING HERE BEFORE SWITCHING TO NEXT CS *****************
					//    generated CDC knob scale;
						
					//    for(global_vref 0..63)
					//    {
					//       set Vref in CA_PHY;
					//       for (byte 0 ..1)
					//        {
					//            for (cdc_knob 0 .. max_cdc)
					//            {
					//                set cdc: CDC_CSR [ch][cs][byte] = cdc_knob;
					//                read data: read the whole word and check for pass/fail per byte;
					//                fill hist: pass_fail_hist[ch][cs][byte] = pass (0) or fail (non_zero);
					//            }
					//        }
					//        find start and stop for global_vref_idx.
							
					//    }
						//After the above step , we will have start and stop for all the vrefs of both the bytes will have start and 
						//stop.
					//    CAlculate the best Vref for both the bytes and independent CDC for each byte. Refer to WR training
	//-------------------------  End of Call DDRSS_RD_2D_sweep

					//3) Call DDRSS_pbit_vref_sweep -> TBD                   
				}	
            }
        
        return 1;
             
}

//#endif

//===================================NEW FUNCTION FOR TALOS===========================================
//===================================NEW FUNCTION FOR TALOS===========================================

boolean DDRSS_RD_2D_sweep(DDR_STRUCT 					*ddr, 
				  		  uint8							ch, 
				  		  uint8             			cs,
				  		  //DDR_CHIPSELECT             	chip_select, 
						  PHY_BUS                    	ca,
						  PHY_BUS                    	dq,
						  training_params_t          	*training_params_ptr,
						  ddrss_rdwr_dqdqs_local_vars  	*local_vars,
						  uint32                       	clk_freq_khz,
						  uint8                         sweep_step)
{
	uint8         bit;
	extern  uint8   bit_remapping_phy2bimc_DQ[NUM_CH][NUM_DQ_PCH][PINS_PER_PHY];
	extern  uint8   bit_remapping_bimc2phy_DQ[NUM_CH][NUM_DQ_PCH][BYTE_SIZE];

    uint8 			mid_v[NUM_CA_PCH] = {0,0};
	uint8           remapped_bit = 0;
	uint8 			fail_histogram[NUM_DQ_PCH][HISTOGRAM_SIZE];
	uint8   		loop_cnt = 0 ;
	uint16  		knob = 0 ;
	uint8   		vref_x = 0 ;
	uint8   		vref_data[NUM_CA_PCH] = {0,0} ;
	uint16  		histg_size = 0 ;
	uint16  		sweep_size = 0 ;
	//uint16  		sweep_step = 0 ;
	uint16  		v_step = 0 ;
	uint16  		s_vref_x = 0 ;
	uint8   		phy_x = 0 ;
    uint8           ca_x  = 0;
	uint32  		dq0_ddr_phy_base = 0;
    uint32          ca0_ddr_phy_base = 0;
	// uint32  		mid_cdc[NUM_DQ_PCH] = {0};
	FAILCELL  		fail_cell;
	uint8 			v_pr[MAXVREF][NUM_DQ_PCH][NUM_PR_PARAMS] = {{{0}}};
    //uint8           cmn_pr[NUM_DQ_PCH][NUM_PR_PARAMS] = {{0}};
	uint8 			max_v_eyew[NUM_DQ_PCH] = {0};
	uint8 			v_th[NUM_DQ_PCH] = {0};
	uint8 			v_hist[NUM_CA_PCH][3][MAXVREF] = {{{0}}};
	uint8  			min_eye_width_mask_top_Vref;
	uint8  			min_eye_width_mask_bottom_Vref;		
	uint8 			vmin[NUM_CA_PCH][3] = {{0}};
	uint8 			vmax[NUM_CA_PCH][3] = {{0}};
	//uint8 			mid_v[NUM_DQ_PCH] = {0};	
	//uint32          allbit = ALL_DQ_PASS_PAT ;     //From READ Training Code	
	uint8           decouple_bit[NUM_DQ_PCH] = {0};   
    uint8           ioqual_vref = 0x10;
    uint8           mid_cdc[NUM_DQ_PCH] = {0};

	#if DSF_SMALL_EYE_DETECTION_LOG
	uint8  			mid_v_p60    = 0;
	uint8  			mid_v_n60    = 0;
	uint32 			mid_v_p60_mv = 0;
	uint32 			mid_v_n60_mv = 0;
	uint32 			min_eye_width_mask_top_Vref_mv;
	uint32 			min_eye_width_mask_bottom_Vref_mv;
	#endif		
	
	// uint32			target_freq = 0; 
	// uint8 			scaled_prfs_indx = 0;
	// uint8 			scale = 0;
	// uint32			scaled_cdc_delay_in_ps = 0;   
	
	// uint8 			rank_id_shft = 4;  // This selects the rank1 for setting bit12 in CMSLICE0_DQ_LOCAL_VREF_CFG
	// uint32 			local_vref_val = 0;
	uint8			temp_VREF_R0[NUM_CA_PCH] = {0,0};
    uint32    		csr_temp[NUM_CA_PCH][5]={{0}};
    uint32    		csr_mpvref_temp[NUM_CA_PCH][5]={{0}};
    uint8           trained_vref_diff;
    training_data *training_data_ptr;   
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);	
    uint8 set_up = 0; 
    uint8 hold = 0;
    static uint8 sed_flag_local = 0; // Used to print SLT/SED logs on second 2D sweep. 
    // ============================================================================================================================
    // ======================================      I N I T I A L I Z A T I O N                    =================================
    // ============================================================================================================================
    // Set DDR Base address registers
    ca0_ddr_phy_base  =  REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
    dq0_ddr_phy_base  =  REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
    // =========================================HP Vref training init==============================================================    
    //======================Decouple qualifier and set qualifier to MPVREF========================================.
	
    for (ca_x = 0; ca_x < ca; ca_x++)
    {                  
    //csr_temp[0]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_0_CFG);  // TODO
    csr_temp[ca_x][1]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG);
    csr_temp[ca_x][2]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG);
    csr_temp[ca_x][3]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG);
    csr_temp[ca_x][4]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG);
	 
	 csr_mpvref_temp[ca_x][1] = (csr_temp[ca_x][1] | (1 << 21));
	 csr_mpvref_temp[ca_x][2] = (csr_temp[ca_x][2] | (1 << 21));
	 csr_mpvref_temp[ca_x][3] = (csr_temp[ca_x][3] | (1 << 21));
	 csr_mpvref_temp[ca_x][4] = (csr_temp[ca_x][4] | (1 << 21));
	  
	 // Enable MP Vref for IO qualifier
     //HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_0_CFG, 0x7D8003);   // TODO
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][1]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][2]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][3]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][4]);
    } 
    ddr_external_set_clk_speed (clk_freq_khz);

	for (phy_x = 0; phy_x < dq; phy_x++)
    {
        // Set decouple bit (RMW).This sets the IOqualifier to MPVREF. This is required durining training.
        decouple_bit[phy_x] = HWIO_INX ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_DQS_1_CFG);
        decouple_bit[phy_x] = (decouple_bit[phy_x] | (1 << 1)); // bit_rfu_6 is asserted which selects MPVREF for IOqualifier
        HWIO_OUTX ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_DQS_1_CFG, decouple_bit[phy_x]);
    }
    // Set MPVREF value to IOqualifier to mprx vref reg.  This value is to be set in CA PHY
    for (ca_x = 0; ca_x < ca; ca_x++)
    {
        DDR_PHY_hal_cfg_global_vref_mprx((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),ioqual_vref);
    } 
    // ============================================================================================================================    
    if (cs == 1)
	{
	    for (ca_x = 0; ca_x < ca; ca_x++)
        {
		    temp_VREF_R0[ca_x] = HWIO_INXF ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_1_CFG, GLOBAL_HP_VREF_TRIM_A);
        }
	}
    //Set LOCAL_VREF_TRIM_OFFSET for all the bits in both DQ PHYs of a given channel
	for (phy_x = 0; phy_x < dq; phy_x++)
    {
        for (bit = 0; bit < BYTE_SIZE; bit++)
        {
            remapped_bit  = bit_remapping_bimc2phy_DQ[ch][phy_x][bit];
			//local_vref_val = cs << rank_id_shft | LOCAL_VREF_MID_VALUE;
            DDR_PHY_hal_cfg_local_vref  ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),    
                                          cs,
                                          remapped_bit,
 /******* TBD ************/			  LOCAL_VREF_MID_VALUE //vref_sweep_lut[LOCAL_X][vref] // This would be either the mid value or the trained vref trim from step -1    
										  // local_vref_val
                                        );
        }//bit
    }//phy_x
    sweep_size= DDRSS_get_sweep_size_rd(clk_freq_khz);
    //sweep_size = 52; //Need to be fixed for RCW enable frequencies
	/*sweep_step = 1;
	if (sed_enable == 0)
	{
		sweep_step=2;
	}
	*/
	histg_size = sweep_size/sweep_step;
	v_step=training_params_ptr->rd_dqdqs.vref_step;						
    // ---------------------------------------------------------------------------------
    // clearing the histogram initializing to Zero
    memset(fail_histogram, 0,NUM_DQ_PCH *HISTOGRAM_SIZE);

	//for(global_vref 0..63)
	for(
		vref_x  = training_params_ptr->rd_dqdqs.vref_start_value; 		
        vref_x  < training_params_ptr->rd_dqdqs.vref_max_value;
        vref_x += training_params_ptr->rd_dqdqs.vref_step
		)
   {
		//vref_data=vknob2vrange(vref_x);
		
		//set Vref in CA_PHY
		for (ca_x = 0; ca_x < ca; ca_x++) 
        {
            // Sweep Coarse VREF for both the ranks simultaneously as per designer input
            DDR_PHY_hal_cfg_global_hprx_vref_A_C((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),vref_x);
        }
		

		for (knob = 0;  knob < sweep_size;  knob+=sweep_step) 
        {
		    for (phy_x = 0; phy_x < dq ; phy_x++)
            {
                //Programme coarse and fine values corresponding to a knob
				DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
	   											cs, 
	   											local_vars->cdc_ref[knob ][COARSE_L],
	   											local_vars->cdc_ref[knob ][FINE_L] ) ;
												
												
                // DDR_PHY_hal_cfg_cdc_slave_wr((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                                // local_vars->cdc_ref[knob][COARSE_L],
                                                // 0x1, // 0 for fine_delay 1 for coarse
                                                // HP_MODE,
                                                // cs);
                // DDR_PHY_hal_cfg_cdc_slave_wr((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                                // local_vars->cdc_ref[knob][FINE_L],
                                                // 0x0, // 0 for fine_delay 1 for coarse
                                                // HP_MODE,
                                                // cs);
            }
                                                
            fail_cell.w=0;
            for (loop_cnt = training_params_ptr->rd_dqdqs.max_loopcnt; loop_cnt > 0; loop_cnt --)
            {
                fail_cell.w |=  DDRSS_mem_read_Get_Fail_pat(ch,cs);
            }//loop count
		    for (phy_x = 0; phy_x < dq; phy_x++)
            {
                fail_histogram[phy_x][knob/sweep_step]=fail_cell.b[0][phy_x] | fail_cell.b[1][phy_x];
            }//phy_x                                              
       }//End of knob loop; for a given Vref all CDC are swept
            //  =================================Set knob end		
            //ddr_printf (DDR_NORMAL,"%d ,",fail_histogram[phy_x][knob/sweep_step]);                          
		 //ddr_printf (DDR_NORMAL,"\n");
       s_vref_x=vref_x/v_step;
       for (phy_x = 0; phy_x < dq ; phy_x++)
       {
            DDRSS_passing_region_scan(	&v_pr[s_vref_x][phy_x][STRT],
										&v_pr[s_vref_x][phy_x][STOP],
										fail_histogram[phy_x],
										0,
										histg_size
									  );
            v_pr[s_vref_x][phy_x][STRT] = v_pr[s_vref_x][phy_x][STRT]* sweep_step;
            v_pr[s_vref_x][phy_x][STOP] = v_pr[s_vref_x][phy_x][STOP]* sweep_step;
            v_pr[s_vref_x][phy_x][EYEW] =  v_pr[s_vref_x][phy_x][STOP]-v_pr[s_vref_x][phy_x][STRT];
            v_pr[s_vref_x][phy_x][MIDP] = (v_pr[s_vref_x][phy_x][STOP]+v_pr[s_vref_x][phy_x][STRT])>>1;

            if (max_v_eyew[phy_x] < v_pr[s_vref_x][phy_x][EYEW] )
            {
                max_v_eyew[phy_x]=   v_pr[s_vref_x][phy_x][EYEW] ;
                v_th[phy_x]      =   (max_v_eyew[phy_x]*8)/10;  //increased threshold from 80% to 90%
                if (v_th[phy_x] < training_params_ptr->rd_dqdqs.min_eye_width)//This will guarantee all RD EYEs meet the MIN EYE requirements
                {
                    v_th[phy_x] = training_params_ptr->rd_dqdqs.min_eye_width;
                }
            }
		//ddr_printf (DDR_NORMAL, "v_th[%d]= %d,max_v_eyew[%d], %d,\n",phy_x,v_th[phy_x],phy_x,max_v_eyew[phy_x]);
       }//phy_x
        
   
   }

  // cmn_pr[0][STOP] = 0xFF;
  // cmn_pr[1][STOP] = 0xFF;            
for (ca_x = 0; ca_x < ca; ca_x++) 
{
   for(vref_x  = training_params_ptr->rd_dqdqs.vref_start_value;
            vref_x  <= training_params_ptr->rd_dqdqs.vref_max_value;
            vref_x += training_params_ptr->rd_dqdqs.vref_step)
   {
        s_vref_x=vref_x/v_step;
        if ((v_th[ca_x*2 + 0/*phy_x*/]<=v_pr[s_vref_x][ca_x*2 + 0/*phy_x*/][EYEW] )&& 
			    (v_th[ca_x*2 + 1/*phy_x*/]<=v_pr[s_vref_x][ca_x*2 + 1/*phy_x*/][EYEW] ))
        {
            v_hist[ca_x][0][s_vref_x]=0;
           /* for(phy_x = 0; phy_x < dq; phy_x++)
            {
            //plot a common rectagular area in the passing range such that the start = last start and stop = first stop in the passing range
                if(cmn_pr[phy_x][STRT] < v_pr[s_vref_x][phy_x][STRT] )// TBD : Write proper comment here
                {
                    cmn_pr[phy_x][STRT] = v_pr[s_vref_x][phy_x][STRT];
                }
                if(cmn_pr[phy_x][STOP] > v_pr[s_vref_x][phy_x][STOP] )
                {
                    cmn_pr[phy_x][STOP] = v_pr[s_vref_x][phy_x][STOP];
                }
            } */
                           
        }
        else
        {
            v_hist[ca_x][0][s_vref_x]=1;
        }
        //ddr_printf (DDR_NORMAL, "vref_x, %d,v_hist, %d,\n",vref_x,v_hist[s_vref_x]);
        if ((v_pr[s_vref_x][ca_x*2 + 0/*phy_x*/][EYEW] >= training_params_ptr->rd_dqdqs.min_eye_width /*MIN_EYE_WIDTH*/ )&& 
			    (v_pr[s_vref_x][ca_x*2 + 1/*phy_x*/][EYEW] >= training_params_ptr->rd_dqdqs.min_eye_width /*MIN_EYE_WIDTH*/ ))
        {
            v_hist[ca_x][1][s_vref_x]=0;
        }
        else
        {
            v_hist[ca_x][1][s_vref_x]=1;
        }
			
        if ((v_pr[s_vref_x][ca_x*2 + 0/*phy_x*/][EYEW] >= FINE_STEPS_PER_COARSE  )&& 
			    (v_pr[s_vref_x][ca_x*2 + 1/*phy_x*/][EYEW] >= FINE_STEPS_PER_COARSE  ))
        {
            v_hist[ca_x][2][s_vref_x]=0;
        }
        else
        {
            v_hist[ca_x][2][s_vref_x]=1;
        }
			
   }//vref_x
    
   DDRSS_passing_region_scan(   &vmin[ca_x][0],
                                     &vmax[ca_x][0],
                                    v_hist[ca_x][0],
                                    training_params_ptr->rd_dqdqs.vref_start_value,
                                   (training_params_ptr->rd_dqdqs.vref_max_value)/v_step);
   DDRSS_passing_region_scan(   &vmin[ca_x][1],
                                     &vmax[ca_x][1],
                                    v_hist[ca_x][1],
                                    training_params_ptr->rd_dqdqs.vref_start_value,
                                   (training_params_ptr->rd_dqdqs.vref_max_value)/v_step);
   DDRSS_passing_region_scan(   &vmin[ca_x][2],
                                     &vmax[ca_x][2],
                                    v_hist[ca_x][2],
                                    training_params_ptr->rd_dqdqs.vref_start_value,
                                   (training_params_ptr->rd_dqdqs.vref_max_value)/v_step);
   if((vmin[ca_x][0]== 0) && (vmax[ca_x][0] == 0))
   {
   		// ddr_printf(DDR_ERROR, "\nDDR ABORT: RD 2D VCF ZERO EYE HEIGHT, Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", clk_freq_khz, ch, cs, phy_x );	
	   	// ddr_abort();
   }
								   
   mid_v[ca_x]       = ((vmin[ca_x][0]+vmax[ca_x][0])>>1);//div2
   vref_data[ca_x]	= mid_v[ca_x] * v_step;// to get the actual vref value based on v_step
   
   /*for(phy_x = 0; phy_x < dq; phy_x++)
   {
        if (((cmn_pr[phy_x][STRT] == 0x0) && (cmn_pr[phy_x][STOP] == 0xFF)) || 
                    (cmn_pr[phy_x][STRT] > cmn_pr[phy_x][STOP]))
        {
			// ddr_printf(DDR_ERROR, "\nDDR ABORT: NO EYE OPENING FOR THE TRAINED VREF, Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", clk_freq_khz, ch, cs, phy_x );
			// ddr_abort();
        }
        else
        {
            cmn_pr[phy_x][EYEW] = cmn_pr[phy_x][STOP] - cmn_pr[phy_x][STRT];
            cmn_pr[phy_x][MIDP] = (cmn_pr[phy_x][STOP] + cmn_pr[phy_x][STRT]) >> 1;
        }
   } */
		
   if(cs == 0)
   {
       // DDR_PHY_hal_cfg_global_hprx_vref_A_or_C ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),vref_data, 0);
	   // Writing the RANK0 trained VREF to RANK1 as well to avoid the leakage as per design
       DDR_PHY_hal_cfg_global_hprx_vref_A_C((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),vref_data[ca_x]);
       training_data_ptr->results.rd_dqdqs.coarse_vref[1][ch][0][ca_x] = vref_data[ca_x];
   }
   else 
   {
        trained_vref_diff = (temp_VREF_R0[ca_x] > vref_data[ca_x]) ? (temp_VREF_R0[ca_x] - vref_data[ca_x]) :(vref_data[ca_x] - temp_VREF_R0[ca_x]);
        if (trained_vref_diff >= 10)
        {
			// ddr_printf(DDR_ERROR, "\nDDR ABORT: DELTA BETWEEN RANK0 & RANK1 TRAINED VREFs IS OUT OF SPEC, Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", clk_freq_khz, ch, cs, phy_x );
			// ddr_abort();
        }
        DDR_PHY_hal_cfg_global_hprx_vref_A_or_C((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),temp_VREF_R0[ca_x], 0);
	training_data_ptr->results.rd_dqdqs.coarse_vref[1][ch][0][ca_x] = temp_VREF_R0[ca_x];
		DDR_PHY_hal_cfg_global_hprx_vref_A_or_C((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),vref_data[ca_x], 1);
		training_data_ptr->results.rd_dqdqs.coarse_vref[1][ch][1][ca_x] = vref_data[ca_x];
   }
}
  // ================================================================================================================
  //============================== Program the trained CDC to respective bytes======================================
  for (phy_x = 0; phy_x < dq; phy_x++)
  {
    mid_cdc[phy_x] = v_pr[mid_v[phy_x>>1]][phy_x][MIDP];
    
	//Programme coarse and fine values corresponding to a knob
    DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
	   											cs, 
	   											local_vars->cdc_ref[mid_cdc[phy_x]][COARSE_L],
	   											local_vars->cdc_ref[mid_cdc[phy_x]][FINE_L]);
  
	//exit vref training trainig mode
	//Restore decouple bit.
	decouple_bit[phy_x] = (decouple_bit[phy_x] & 0xFFFFFFFD);
	HWIO_OUTX((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_DQS_1_CFG, decouple_bit[phy_x]);
	//Restore mprx vref to mprx vref reg.             
        for (ca_x = 0; ca_x < ca; ca_x++)
        {                  
	DDR_PHY_hal_cfg_global_vref_mprx((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), 0x1F);
	}
	// Restore the IO Qualifier local VREF
	DDR_PHY_hal_cfg_local_vref((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
													cs,
													10,                                            
													LOCAL_VREF_MID_VALUE
													);
	}
	
  // ====================================================================================================================
  //  Restore  MP Vref to one time setting
    for (ca_x = 0; ca_x < ca; ca_x++)
    {                  
   //HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_0_CFG, csr_temp[0]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG, csr_temp[ca_x][1]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG, csr_temp[ca_x][2]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG, csr_temp[ca_x][3]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG, csr_temp[ca_x][4]);
    }
   // if( (vmax[0] == 0) || (mid_v >= MAXVREF))
   // {
          // ddr_printf(DDR_ERROR, "\nDDR ABORT: WR 2D VCF ZERO EYE HEIGHT, Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", clk_freq_khz, ch, cs, phy_x );
          // ddr_abort();
   // }  
   if(SED_ENABLE)
	{
       sed_flag_local++;
		if((sed_flag_local == 2) || (sed_flag_local == 4))
		{   
          for (ca_x = 0; ca_x < ca; ca_x++)
           {                  
            #if DSF_SMALL_EYE_DETECTION_LOG 
            
            ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 1: RD MINIMUM EYE WIDTH = %d (ps)= %d (f steps), Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n"
            , v_pr[mid_v[ca_x]][ca_x*2 + 0/*phy_x*/][EYEW] * FINE_STEP_IN_PS, v_pr[mid_v[ca_x]][ca_x*2 + 0/*phy_x*/][EYEW]
            , clk_freq_khz, ch, cs,ca_x*2 + 0/*phy_x*/  );

            ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 1: RD MINIMUM EYE WIDTH = %d (ps)= %d (f steps), Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n"
            , v_pr[mid_v[ca_x]][ca_x*2 + 1/*phy_x*/][EYEW] * FINE_STEP_IN_PS, v_pr[mid_v[ca_x]][ca_x*2 + 1/*phy_x*/][EYEW]
            , clk_freq_khz, ch, cs, ca_x*2 + 1/*phy_x*/ );
            
            min_eye_width_mask_top_Vref =((mid_v[ca_x] + (training_params_ptr->rd_dqdqs.min_eye_width_mask_top)/v_step) < 63/v_step ) ?  (mid_v[ca_x] + (training_params_ptr->rd_dqdqs.min_eye_width_mask_top)/v_step) : 63/v_step;
            min_eye_width_mask_top_Vref_mv = (min_eye_width_mask_top_Vref*v_step*2.9) + 60;   //60 = 10% of VDDQ
            
            ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 4: RD min_eye_width_mask_top, Vref check point = %d (step) = %d (mV), Frequency = %d, Channel = %d, Rank = %d, Byte= %d, EYE width = %d (ps) = %d (f steps), Byte= %d, EYE width = %d (ps) = %d (f steps)"
            ,min_eye_width_mask_top_Vref*v_step, min_eye_width_mask_top_Vref_mv 
            , clk_freq_khz, ch, cs, ca_x*2 + 0/*phy_x*/
            ,v_pr[min_eye_width_mask_top_Vref][ca_x*2 + 0/*phy_x*/][EYEW]* FINE_STEP_IN_PS, v_pr[min_eye_width_mask_top_Vref][ca_x*2 + 0/*phy_x*/][EYEW], ca_x*2 + 1/*phy_x*/
            ,v_pr[min_eye_width_mask_top_Vref][ca_x*2 + 1/*phy_x*/][EYEW]* FINE_STEP_IN_PS, v_pr[min_eye_width_mask_top_Vref][ca_x*2 + 1/*phy_x*/][EYEW]
            );
            
        #endif
//*** SLT Print starts
           
            // DQ0 and DQ2
            g_sed_struct_val.training = g_str_read;
            g_sed_struct_val.param_name = "RD_EYE_WIDTH_2DVCF";
            g_sed_struct_val.param_steps =v_pr[mid_v[ca_x]][ca_x*2 + 0][EYEW];
            g_sed_struct_val.param_value = (v_pr[mid_v[ca_x]][ca_x*2 + 0][EYEW] ) * FINE_STEP_IN_PS;
            g_sed_struct_val.param_units = g_str_unit_ps;
            g_sed_struct_val.vref_type = "VREF_TRAIN";
            g_sed_struct_val.vref_steps = mid_v[ca_x*2 + 0]*v_step;
            g_sed_struct_val.vref_value = (mid_v[ca_x*2 + 0]*v_step*2.9)+60;
            g_sed_struct_val.freq = clk_freq_khz;
            g_sed_struct_val.ch = ch;
            g_sed_struct_val.cs = cs;
            g_sed_struct_val.byte_lane = ca_x*2 + 0;
            //abort rd eye width
            if (v_pr[mid_v[ca_x]][ca_x*2 + 0][EYEW] < training_params_ptr->ddr_abort.min_rd_eye_width){
                g_abort_flag = 1;
                training_params_ptr->small_eye_abort = 1;
            }
            if (((g_abort_flag)&& (training_params_ptr->ddr_abort.min_rd_eye_width_enable)) || (g_sed_flag)){    
                DDRSS_SED_prints_struct();
            }
            
            set_up = v_pr[mid_v[ca_x]][ca_x*2 + 0][MIDP]- v_pr[mid_v[ca_x]][ca_x*2 + 0][STRT];
            hold = v_pr[mid_v[ca_x]][ca_x*2 + 0][STOP]- v_pr[mid_v[ca_x]][ca_x*2 + 0][MIDP];
            g_sed_struct_val.param_name = "RD_EYE_WIDTH_SETUP_2DVCF";
            g_sed_struct_val.param_steps = set_up;
            g_sed_struct_val.param_value = (set_up * FINE_STEP_IN_PS);
            //abort rd setup
            if ((set_up) <= training_params_ptr->ddr_abort.min_rd_setup){
                g_abort_flag = 1;
                training_params_ptr->small_eye_abort = 1;
            }
            if (((g_abort_flag)&& (training_params_ptr->ddr_abort.min_rd_setup_enable)) || (g_sed_flag)){    
                DDRSS_SED_prints_struct();
            }  
         
            g_sed_struct_val.param_name = "RD_EYE_WIDTH_HOLD_2DVCF";
            g_sed_struct_val.param_steps = hold;
            g_sed_struct_val.param_value = (hold * FINE_STEP_IN_PS);
            //abort rd hold
            if ((hold) <= training_params_ptr->ddr_abort.min_rd_hold){
                g_abort_flag = 1;
                training_params_ptr->small_eye_abort = 1;
            }
            if (((g_abort_flag)&& (training_params_ptr->ddr_abort.min_rd_hold_enable)) || (g_sed_flag)){    
                DDRSS_SED_prints_struct();
            }
           
            // DQ1 and DQ3
            g_sed_struct_val.training = g_str_read;
            g_sed_struct_val.param_name = "RD_EYE_WIDTH_2DVCF";
            g_sed_struct_val.param_steps =v_pr[mid_v[ca_x]][ca_x*2 + 1][EYEW];
            g_sed_struct_val.param_value = (v_pr[mid_v[ca_x]][ca_x*2 + 1][EYEW] ) * FINE_STEP_IN_PS;
            g_sed_struct_val.param_units = g_str_unit_ps;
            g_sed_struct_val.vref_type = "VREF_TRAIN";
            g_sed_struct_val.vref_steps = mid_v[ca_x*2 + 1]*v_step;
            g_sed_struct_val.vref_value = (mid_v[ca_x*2 + 1]*v_step*2.9)+60;
            g_sed_struct_val.freq = clk_freq_khz;
            g_sed_struct_val.ch = ch;
            g_sed_struct_val.cs = cs;
            g_sed_struct_val.byte_lane = ca_x*2 + 1;
            //abort rd eye width
            if (v_pr[mid_v[ca_x]][ca_x*2 + 1][EYEW] < training_params_ptr->ddr_abort.min_rd_eye_width){
                g_abort_flag = 1;
                training_params_ptr->small_eye_abort = 1;
            }
            if (((g_abort_flag)&& (training_params_ptr->ddr_abort.min_rd_eye_width_enable)) || (g_sed_flag)){    
                DDRSS_SED_prints_struct();
            }
            
            // Setup/Hold
            set_up = v_pr[mid_v[ca_x]][ca_x*2 + 1][MIDP]- v_pr[mid_v[ca_x]][ca_x*2 + 1][STRT];
            hold = v_pr[mid_v[ca_x]][ca_x*2 + 1][STOP]- v_pr[mid_v[ca_x]][ca_x*2 + 1][MIDP];
            g_sed_struct_val.param_name = "RD_EYE_WIDTH_SETUP_2DVCF";
            g_sed_struct_val.param_steps = set_up;
            g_sed_struct_val.param_value = (set_up * FINE_STEP_IN_PS);
            //abort rd setup
            if ((set_up) <= training_params_ptr->ddr_abort.min_rd_setup){
                g_abort_flag = 1;
                training_params_ptr->small_eye_abort = 1;
            }
            if (((g_abort_flag)&& (training_params_ptr->ddr_abort.min_rd_setup_enable)) || (g_sed_flag)){    
                DDRSS_SED_prints_struct();
            }
            g_sed_struct_val.param_name = "RD_EYE_WIDTH_HOLD_2DVCF";
            g_sed_struct_val.param_steps = hold;
            g_sed_struct_val.param_value = (hold * FINE_STEP_IN_PS);
            //abort rd hold
            if ((hold) <= training_params_ptr->ddr_abort.min_rd_hold){
                g_abort_flag = 1;
                training_params_ptr->small_eye_abort = 1;
            }
            if (((g_abort_flag)&& (training_params_ptr->ddr_abort.min_rd_hold_enable)) || (g_sed_flag)){    
                DDRSS_SED_prints_struct();
            }
           
//*** SLT Prints ends        
        if( ((vmax[ca_x][1] < mid_v[ca_x]) || (((vmax[ca_x][1] - mid_v[ca_x])*v_step) <   training_params_ptr->rd_dqdqs.min_eye_width_mask_top/*MIN_EYE_WIDTH*/))&& (training_params_ptr->rd_dqdqs.min_eye_width_mask_top_enable==1) )
          {
            min_eye_width_mask_top_Vref =((mid_v[ca_x] + (training_params_ptr->rd_dqdqs.min_eye_width_mask_top)/v_step) < 63/v_step ) ?  (mid_v[ca_x] + (training_params_ptr->rd_dqdqs.min_eye_width_mask_top)/v_step) : 63/v_step;
            
            ddr_printf(DDR_ERROR, "\n SCREEN 4: RD min_eye_width_mask_top Abort  (eye_height_mask_top = %d), Frequency = %d, Channel = %d, Rank = %d, Byte = %d & %d\n"
            , (v_pr[min_eye_width_mask_top_Vref][ca_x*2 + 0/*phy_x*/][EYEW] < v_pr[min_eye_width_mask_top_Vref][ca_x*2 + 1/*phy_x*/][EYEW])? v_pr[min_eye_width_mask_top_Vref][ca_x*2 + 0/*phy_x*/][EYEW] : v_pr[min_eye_width_mask_top_Vref][ca_x*2 + 1/*phy_x*/][EYEW]
            , clk_freq_khz, ch, cs, ca_x*2 + 0/*phy_x*/, ca_x*2 + 1/*phy_x*/ );
            
            training_params_ptr->small_eye_abort = 1;
          }
			
        #if DSF_SMALL_EYE_DETECTION_LOG

            min_eye_width_mask_bottom_Vref = ((mid_v[ca_x] - (training_params_ptr->rd_dqdqs.min_eye_width_mask_bottom)/v_step) < 0 ) ?  0 : mid_v[ca_x] - (training_params_ptr->rd_dqdqs.min_eye_width_mask_bottom)/v_step;
            min_eye_width_mask_bottom_Vref_mv = min_eye_width_mask_bottom_Vref*v_step*2.9 + 60; 
            
            ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 4: RD min_eye_width_mask_bottom, Vref check point = %d (step) = %d (mV), Frequency = %d, Channel = %d, Rank = %d, Byte= %d, EYE width = %d (ps) = %d (f steps), Byte= %d, EYE width = %d (ps) = %d (f steps)"
            ,min_eye_width_mask_bottom_Vref*v_step, min_eye_width_mask_bottom_Vref_mv
            , clk_freq_khz, ch, cs, ca_x*2 + 0/*phy_x*/
            ,v_pr[min_eye_width_mask_bottom_Vref][ca_x*2 + 0/*phy_x*/][EYEW]* FINE_STEP_IN_PS, v_pr[min_eye_width_mask_bottom_Vref][ca_x*2 + 0/*phy_x*/][EYEW], ca_x*2 + 1/*phy_x*/
            ,v_pr[min_eye_width_mask_bottom_Vref][ca_x*2 + 1/*phy_x*/][EYEW]* FINE_STEP_IN_PS, v_pr[min_eye_width_mask_bottom_Vref][ca_x*2 + 1/*phy_x*/][EYEW]
            );
            
        #endif
        
        if( ((mid_v[ca_x] < vmin[ca_x][1]) || (((mid_v[ca_x] - vmin[ca_x][1])*v_step) <  training_params_ptr->rd_dqdqs.min_eye_width_mask_bottom)) && (training_params_ptr->rd_dqdqs.min_eye_width_mask_bottom_enable==1))
          {
            min_eye_width_mask_bottom_Vref= ((mid_v[ca_x] - (training_params_ptr->rd_dqdqs.min_eye_width_mask_bottom)/v_step) < 0 ) ?  0 : mid_v[ca_x] - (training_params_ptr->rd_dqdqs.min_eye_width_mask_bottom)/v_step;
            ddr_printf(DDR_ERROR, "\n SCREEN 4: RD min_eye_width_mask_bottom Abort  (eye_height_mask_bottom = %d), Frequency = %d, Channel = %d, Rank = %d, Byte = %d & %d\n"
            , ( v_pr[min_eye_width_mask_bottom_Vref][ca_x*2 + 0/*phy_x*/][EYEW] < v_pr[min_eye_width_mask_bottom_Vref][ca_x*2 + 1/*phy_x*/][EYEW]? v_pr[min_eye_width_mask_bottom_Vref][ca_x*2 + 0/*phy_x*/][EYEW] : v_pr[min_eye_width_mask_bottom_Vref][ca_x*2 + 1/*phy_x*/][EYEW] ) 
            , clk_freq_khz, ch, cs, ca_x*2 + 0/*phy_x*/, ca_x*2 + 1/*phy_x*/ );      
            
            training_params_ptr->small_eye_abort = 1;
          }

        #if DSF_SMALL_EYE_DETECTION_LOG
            ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 2: RD MINIMUM EYE HEIGHT = %d , Frequency = %d, Channel = %d, Rank = %d, Byte = %d & %d\n", (vmax[ca_x][2]<vmin[ca_x][2]) ? 0 : (vmax[ca_x][2] - vmin[ca_x][2]) * v_step, clk_freq_khz, ch, cs, ca_x*2 + 0/*phy_x*/, ca_x*2 + 1/*phy_x*/);
        #endif
        
        if( ((vmax[ca_x][2] < vmin[ca_x][2]) || (((vmax[ca_x][2]-vmin[ca_x][2])*v_step ) < training_params_ptr->rd_dqdqs.min_eye_height)) && (training_params_ptr->rd_dqdqs.min_eye_height_enable==1))
          {
             ddr_printf(DDR_ERROR, "\n SCREEN 2: RD MINIMUM EYE HEIGHT Abort  (eye_height = %d), Frequency = %d, Channel = %d, Rank = %d, Byte = %d & %d\n", (vmax[ca_x][2]<vmin[ca_x][2]) ? 0 : (vmax[ca_x][2] - vmin[ca_x][2]) * v_step, clk_freq_khz, ch, cs, ca_x*2 + 0/*phy_x*/, ca_x*2 + 1/*phy_x*/);
             training_params_ptr->small_eye_abort = 1;
          }
//*** SLT Print starts
            // For DQ0 and DQ2
            g_sed_struct_val.training = g_str_read;
            g_sed_struct_val.param_name = "RD_EYE_HEIGHT_HPVREF";
            g_sed_struct_val.param_steps = (vmax[ca_x][2]<vmin[ca_x][2]) ? 0 : (vmax[ca_x][2] - vmin[ca_x][2]) ;
            g_sed_struct_val.param_value = ((vmax[ca_x][2]<vmin[ca_x][2]) ? 0 : (vmax[ca_x][2] - vmin[ca_x][2])) * 4;
            g_sed_struct_val.param_units = g_str_unit_mV;
            g_sed_struct_val.vref_type = "HEIGHT";
            g_sed_struct_val.vref_steps = DC;
            g_sed_struct_val.vref_value = DC;
            g_sed_struct_val.freq = clk_freq_khz;
            g_sed_struct_val.ch = ch;
            g_sed_struct_val.cs = cs;
            g_sed_struct_val.byte_lane = (ca_x*2+0);
            //abort eye height (HP) 
            if(((vmax[ca_x][2]<vmin[ca_x][2]) ? 0 : (vmax[ca_x][2] - vmin[ca_x][2])) < training_params_ptr->ddr_abort.min_rd_eye_height_HP)
            {
                g_abort_flag = 1;
                training_params_ptr->small_eye_abort = 1;
            }
            if (((g_abort_flag)&&(training_params_ptr->ddr_abort.min_rd_eye_height_HP_enable))||(g_sed_flag))
            {
                DDRSS_SED_prints_struct();
            }
            
            // For DQ1 and DQ3
            g_sed_struct_val.training = g_str_read;
            g_sed_struct_val.param_name = "RD_EYE_HEIGHT_HPVREF";
            g_sed_struct_val.param_steps = (vmax[ca_x][2]<vmin[ca_x][2]) ? 0 : (vmax[ca_x][2] - vmin[ca_x][2]) ;
            g_sed_struct_val.param_value = ((vmax[ca_x][2]<vmin[ca_x][2]) ? 0 : (vmax[ca_x][2] - vmin[ca_x][2])) * 4;
            g_sed_struct_val.param_units = g_str_unit_mV;
            g_sed_struct_val.vref_type = "HEIGHT";
            g_sed_struct_val.vref_steps = DC;
            g_sed_struct_val.vref_value = DC;
            g_sed_struct_val.freq = clk_freq_khz;
            g_sed_struct_val.ch = ch;
            g_sed_struct_val.cs = cs;
            g_sed_struct_val.byte_lane = (ca_x*2+1);
            //abort eye height (HP) 
            if(((vmax[ca_x][2]<vmin[ca_x][2]) ? 0 : (vmax[ca_x][2] - vmin[ca_x][2])) < training_params_ptr->ddr_abort.min_rd_eye_height_HP)
            {
                g_abort_flag = 1;
                training_params_ptr->small_eye_abort = 1;
            }
            if (((g_abort_flag)&&(training_params_ptr->ddr_abort.min_rd_eye_height_HP_enable))||(g_sed_flag))
            {
                DDRSS_SED_prints_struct();
            }
//*** SLT prints ends
        } // End of ca_x for loop
        }
	}	// SED enable loop									   
    for (phy_x = 0; phy_x < dq ; phy_x++)
    {
            mid_cdc[phy_x] = v_pr[mid_v[phy_x>>1]][phy_x][MIDP];
        
#if DSF_RD_DQDQS_TRAINING_LOG
        ddr_printf (DDR_NORMAL, "DQ, %d,   \n",phy_x);
        //ddr_printf (DDR_NORMAL, "vmin, %d,vmax, %d  mid_v(Dec): %d, vref_data(Hex): %x   \n",vmin,vmax,mid_v,vref_data );
        ddr_printf (DDR_NORMAL, "vmin, %d,vmax, %d  mid_v(Dec): %d, vref_data(Hex): %x   \n",vmin[phy_x>>1][0]*v_step,vmax[phy_x>>1][0]*v_step,mid_v[phy_x>>1]*v_step,vref_data[phy_x>>1] );
		ddr_printf (DDR_NORMAL, "mid_cdc, %d, coarse, %d, fine, %d, delay, %d, \n"
                ,mid_cdc[phy_x]
                ,local_vars->cdc_ref[mid_cdc[phy_x] ][COARSE_L]
                ,local_vars->cdc_ref[mid_cdc[phy_x] ][FINE_L]
                ,local_vars->cdc_ref[mid_cdc[phy_x] ][DELAY_L]
                );
#endif
#if DSF_SMALL_EYE_DETECTION_LOG
	  if(SED_ENABLE)
	  { 	
		// Checking eye widths at +60mV and -60mV from trained VREF
		mid_v_p60 = mid_v[phy_x>>1] + (60/(v_step*2.9));    
		mid_v_n60 = (mid_v[phy_x>>1] < (60/(v_step*2.9))) ? 0 : mid_v[phy_x>>1] - (60/(v_step*2.9));    
		mid_v_p60_mv = (mid_v_p60 * v_step * 2.9) + 60;		//60 = 10% of VDDQ
		mid_v_n60_mv = (mid_v_n60 * v_step * 2.9) + 60;
			
		ddr_printf (DDR_NORMAL, "\nSmall Eye SCREEN x: RD SIPI Aperture width +60mv Vref check point = %d (step) = %d (mv), Frequency = %d, Channel = %d, Rank = %d, Byte = %d, EYE width %d (ps) = %d (f steps)\n",
				mid_v_p60 * v_step, mid_v_p60_mv, clk_freq_khz, ch, cs, phy_x, v_pr[mid_v_p60][phy_x][EYEW] * FINE_STEP_IN_PS, v_pr[mid_v_p60][phy_x][EYEW]);
		
		ddr_printf (DDR_NORMAL, "\nSmall Eye SCREEN x: RD SIPI Aperture width -60mv Vref check point = %d (step) = %d (mv), Frequency = %d, Channel = %d, Rank = %d, Byte = %d, EYE width %d (ps) = %d (f steps)\n",
				mid_v_n60 * v_step, mid_v_n60_mv, clk_freq_khz, ch, cs, phy_x, v_pr[mid_v_n60][phy_x][EYEW] * FINE_STEP_IN_PS, v_pr[mid_v_n60][phy_x][EYEW]);
	  }
#endif
   
    
	
	//    for(global_vref 0..63)
    //    {
    //       set Vref in CA_PHY;
    //       for (byte 0 ..1)
    //        {
    //            for (cdc_knob 0 .. max_cdc)
    //            {
    //                set cdc: CDC_CSR [ch][cs][byte] = cdc_knob;
    //                read data: read the whole word and check for pass/fail per byte;
    //                fill hist: pass_fail_hist[ch][cs][byte] = pass (0) or fail (non_zero);
    //            }
    //        }
    //        find start and stop for global_vref_idx.
            
    //    }
        //After the above step , we will have start and stop for all the vrefs of both the bytes will have start and 
        //stop.
    //    CAlculate the best Vref for both the bytes and independent CDC for each byte. Refer to WR training				  
	}
	return 1;
}


#if DSF_RD_MPVREF_TRAINING_EN
// ===============================================================================================================================
// ======================================      V R E V   M P R X    T R A I N I N G           ====================================
// ===============================================================================================================================
boolean DDRSS_rd_Vref_1D_mprx(DDR_STRUCT              *ddr,
                            uint8                        ch,
                            DDR_CHIPSELECT               chip_select,
                            PHY_BUS                      ca,
                            PHY_BUS                      dq,
                            training_params_t            *training_params_ptr,
                            ddrss_rdwr_dqdqs_local_vars  *local_vars
                           )
{
// ============================================================================================================================
// ======================================      D E F I N I T I O N S                          =================================
// ============================================================================================================================
  extern  uint8  bit_remapping_phy2bimc_DQ[NUM_CH][NUM_DQ_PCH][PINS_PER_PHY];
  extern  uint8  bit_remapping_bimc2phy_DQ[NUM_CH][NUM_DQ_PCH][BYTE_SIZE];
    uint8                                 cs = 0 ;
    uint8                           loop_cnt = 0 ;
    uint16                              vref = 0 ;
    uint8                     min_eye_height = 0xff;
    uint32     ca0_ddr_phy_base = 0;
    uint8                               ca_x = 0 ;
    uint8                     vref_max_value = 0;
    uint8                   vref_start_value = 0;
  FAILCELL                          fail_cell;
    uint8     pr[NUM_CA_PCH][NUM_PR_PARAMS];
    training_data *training_data_ptr;   
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
    // ============================================================================================================================
    // ======================================      I N I T I A L I Z A T I O N                    =================================
    // ============================================================================================================================
    // Set DDR Base address registers
    ca0_ddr_phy_base  =  REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
    //MP Vref training init
    vref_start_value = training_params_ptr->rd_dqdqs.coarse_vref_min_mprx;    //0;
    vref_max_value   = training_params_ptr->rd_dqdqs.coarse_vref_max_mprx;      //48;
        
    // ============================================================================================================================

    memset(local_vars->failcount_histogram, 0,3 * NUM_DQ_PCH * PINS_PER_PHY * HISTOGRAM_SIZE);//clearing the histoghram initializing to Zero
    // ====================================================================================================================
    // ======================================     DQ RD    VREF             S W E E P I N G       =========================
    // ======================================     TO   C A P T U R E      H I S T O G R A M       =========================
    // ====================================================================================================================
    for (vref  = vref_start_value;vref <  vref_max_value ; vref++)
    {
        for (ca_x = 0; ca_x < ca; ca_x++)
        {
            DDR_PHY_hal_cfg_global_vref_mprx((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),vref);
        }
        fail_cell.w=0;
        for(cs=0;cs<NUM_CS;cs++)
        {
            if ((chip_select >> cs) & 0x1)
            {
                for (loop_cnt = training_params_ptr->rd_dqdqs.max_loopcnt; loop_cnt > 0; loop_cnt --)
                {
                    fail_cell.w |=  DDRSS_mem_read_Get_Fail_pat(ch,cs);
                }//loop count
                    for (ca_x = 0; ca_x < ca; ca_x++)
                {
                    local_vars-> failcount_histogram [0][ca_x][cs][vref]=fail_cell.b[0][2*ca_x] ;
                    local_vars-> failcount_histogram [1][ca_x][cs][vref]=fail_cell.b[1][2*ca_x] ;
                    local_vars-> failcount_histogram [2][ca_x][cs][vref]=fail_cell.b[0][2*ca_x] | fail_cell.b[1][2*ca_x];
                }//ca_x
                //ddr_printf (DDR_NORMAL,"%d ,",local_vars-> failcount_histogram [2][0][0][knob]);
                //ddr_printf (DDR_NORMAL,"%d ,",local_vars-> failcount_histogram [2][ca_x][0][knob]);
            }//if
        }//cs
    }  //End of Vref loop
    //ddr_printf (DDR_NORMAL,"\n");
    // ============================================================================================================================
    for (ca_x = 0; ca_x < ca; ca_x++)
    {
        DDRSS_passing_region_scan(  &pr[ca_x][STRT],
                                    &pr[ca_x][STOP],
                                    local_vars-> failcount_histogram[2][ca_x][0],
                                    vref_start_value, vref_max_value);
        pr[ca_x][MIDP]   =     (pr[ca_x][STOP]  + pr[ca_x][STRT])>>1 ;
        pr[ca_x][EYEW]   =     (pr[ca_x][STOP]  - pr[ca_x][STRT]) ;
        if(( pr[ca_x][EYEW] == 0 ) || (pr[ca_x][STRT] > pr[ca_x][STOP]))
        {
             ddr_printf(DDR_ERROR, "\nDDR ABORT: RD 1D MPRX ZERO EYE HEIGHT, Frequency = %d, Channel = %d, Rank = %d, Byte = 0&1\n", ddr->misc.current_clk_in_kHz, ch, cs );
             ddr_abort();
        }
        if ( pr[ca_x][EYEW] < min_eye_height ) { min_eye_height = pr[ca_x][EYEW] ; }
        DDR_PHY_hal_cfg_global_vref_mprx((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),pr[ca_x][MIDP]);

	training_data_ptr->results.rd_dqdqs.coarse_vref[0][ch][0][ca_x] =  pr[ca_x][MIDP];
	training_data_ptr->results.rd_dqdqs.coarse_vref[0][ch][1][ca_x] =  pr[ca_x][MIDP];
        #if DSF_RD_MPVREF_TRAINING_LOG
        // ====================================================================================================================
        // ======================================              L O G  P R I N T                       =========================
        // ====================================================================================================================
        ddr_printf (DDR_NORMAL, "CA_%d, Start, %d, Stop, %d, MPVref, %d, EyeW, %d, \n"
                    ,ca_x
                    ,pr[ca_x][STRT]
                    ,pr[ca_x][STOP]
                    ,pr[ca_x][MIDP]
                    ,pr[ca_x][EYEW]
                    );
        // ================================================================================================================
        #endif
    }//ca_x
    
    #if DSF_SMALL_EYE_DETECTION_LOG
            ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 2: RD MINIMUM EYE HEIGHT = %d , Frequency = %d, Channel = %d, Rank = %d, Byte = 0&1\n", min_eye_height, ddr->misc.current_clk_in_kHz, ch, cs);
        #endif
        
        if((min_eye_height < training_params_ptr->rd_dqdqs.min_eye_height) && (training_params_ptr->rd_dqdqs.min_eye_height_enable==1))
          {
            ddr_printf(DDR_ERROR, "\n SCREEN 2: RD MINIMUM EYE HEIGHT Abort  (eye_height = %d), Frequency = %d, Channel = %d, Rank = %d, Byte = 0&1\n", min_eye_height, ddr->misc.current_clk_in_kHz, ch, cs);
            training_params_ptr->small_eye_abort = 1;
          }
 return(1);
}// END OF FUNCTION


// ===============================================================================================================================
// ======================================      V R E V   M P R X    T R A I N I N G           ====================================
// ===============================================================================================================================
#endif

#if DSF_RD_DQDQS_TRAINING_LOG_BEFORE | DSF_RD_DQDQS_TRAINING_LOG_AFTER
// ===============================================================================================================================
// ======================================      V R E V   M P R X    T R A I N I N G    LOG    ====================================
// ===============================================================================================================================

boolean DDRSS_rd_dqdqs_log (DDR_STRUCT             *ddr, 
                            uint8                        ch, 
                            uint8                        cs, 
                            PHY_BUS                      ca,
                            PHY_BUS                      dq,
                            training_params_t            *training_params_ptr,
                            ddrss_rdwr_dqdqs_local_vars  *local_vars,
                            uint32                       clk_freq_khz,
                            uint8                        prfs_index)
{
// ============================================================================================================================
// ======================================      D E F I N I T I O N S                          =================================
// ============================================================================================================================
    int               dq_dcc_adj[NUM_DQ_PCH] = {0,0};
    int               dqsdcc_adj[NUM_DQ_PCH] = {0,0};
  extern  uint8  bit_remapping_phy2bimc_DQ[NUM_CH][NUM_DQ_PCH][PINS_PER_PHY];
  extern  uint8  bit_remapping_bimc2phy_DQ[NUM_CH][NUM_DQ_PCH][BYTE_SIZE];
    int                                 rf_x = 0 ;
    uint8                           loop_cnt = 0 ;
    uint8                                bit = 0 ;
    uint16                              knob = 0 ;
    uint16                        sweep_size = 0 ;
    uint8                              phy_x = 0 ;
    uint8                       remapped_bit = 0 ;
    uint32     dq0_ddr_phy_base = 0;
    uint32        pr_min_midp[3][NUM_DQ_PCH] = {{199,199,199,199},{199,199,199,199},{199,199,199,199}};
    uint32        pr_max_midp[3][NUM_DQ_PCH] = {{0,0},{0,0},{0,0}};
    uint32        pr_max_eyew[3][NUM_DQ_PCH] = {{0,0},{0,0},{0,0}};
    uint32     safe_cdc_value[NUM_DQ_PCH] = {0,0} ;
    uint32        safe_coarse[NUM_DQ_PCH] = {0,0} ;
    uint32          safe_fine[NUM_DQ_PCH] = {0,0} ;
    uint32        pr_min_stop[3][NUM_DQ_PCH] = {{199,199,199,199},{199,199,199,199},{199,199,199,199}};
    uint32        pr_min_strt[3][NUM_DQ_PCH] = {{199,199,199,199},{199,199,199,199},{199,199,199,199}};
    uint32        pr_min_eyew[3][NUM_DQ_PCH] = {{199,199,199,199},{199,199,199,199},{199,199,199,199}};
    uint32        pr_max_strt[3][NUM_DQ_PCH] = {{0,0},{0,0},{0,0}};
    uint32        pr_max_stop[3][NUM_DQ_PCH] = {{0,0},{0,0},{0,0}};
   uint32   safe_delay [NUM_DQ_PCH]  = {0,0};
   uint32   pr_bus_eyew[3][NUM_DQ_PCH]  = {{0,0},{0,0},{0,0}};
   uint32   pr_bus_skwr[3][NUM_DQ_PCH]  = {{0,0},{0,0},{0,0}};
   uint32   pr_x                     =  0   ;
   uint64 fail_pat=0;
   /*char     pr_string[4][25]  ={
                                   " passing region start",
                                   " passing region stop",
                                   " passing region midp",
                                   " passing region eyew"
                                    };*/
                                     


  uint64  allbit         = ALL_DQ_PASS_PAT ;
//  uint32  cdc_ref[HISTOGRAM_SIZE][4]={0};
// ============================================================================================================================
// ======================================      I N I T I A L I Z A T I O N                    =================================
// ============================================================================================================================
    // Set DDR Base address registers
    dq0_ddr_phy_base       =  REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;



  for (phy_x = 0; phy_x < dq; phy_x++)
  {
     // Get the safe CDC value from the Shadow (ext) register
      safe_cdc_value[phy_x] = HWIO_INX ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)) , DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG ) ;
      if(cs==1)
      {
          safe_cdc_value[phy_x]= safe_cdc_value[phy_x]>>10;
      }
        // Parse the DQ CDC for the safe mode
      safe_coarse [phy_x]=  safe_cdc_value[phy_x]     & 0x1F;
      safe_fine   [phy_x]= (safe_cdc_value[phy_x]>>5) & 0x1F;
      safe_coarse [phy_x]= safe_coarse[phy_x];
      safe_fine   [phy_x]= safe_fine  [phy_x];
  }
//clearing the histoghram initializing to Zero
  memset(local_vars->failcount_histogram, 0,3 * NUM_DQ_PCH * PINS_PER_PHY * HISTOGRAM_SIZE);
// ======================================      cdc ref                   =================================
    DDRSS_cdcref_init(local_vars->cdc_ref);
// ============================================================================================================================
// ============================================================================================================================
// ======================================     C A       C D C           S W E E P I N G       =================================
// ======================================     TO   C A P T U R E      H I S T O G R A M       =================================
// ============================================================================================================================
    sweep_size= DDRSS_get_sweep_size_rd(clk_freq_khz);
      

   for (knob = 0;  knob < sweep_size;  knob++)
    {
        //  =================================Set knob start
        for (phy_x = 0; phy_x < dq ; phy_x++)
        {
            //HWIO_OUTX ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG ,local_vars->cdc_ref[knob][CDC_L]);
            //ddr_printf (DDR_NORMAL, "%6X,%6X,\n",dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),local_vars->cdc_ref[knob][CDC_L]);
            DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
											cs, 
											local_vars->cdc_ref[knob ][COARSE_L],
											local_vars->cdc_ref[knob ][FINE_L] ) ;
			/*
            DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
                                         local_vars->cdc_ref[knob][COARSE_L], 
                                         0x1, // 0 for fine_delay 1 for coarse 
                                         HP_MODE, 
                                         cs);   
        
            DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                         local_vars->cdc_ref[knob][FINE_L], 
                                         0x0, // 0 for fine_delay 1 for coarse 
                                         HP_MODE, 
                                         cs);  
           */                              
        }//phy_x
        //  =================================Set knob end
        for (loop_cnt = training_params_ptr->rd_dqdqs.max_loopcnt; loop_cnt > 0; loop_cnt --)
        {
            fail_pat=DDRSS_mem_read_Get_Fail_pat(ch,cs);
            allbit= DDRSS_fail2hist( fail_pat , local_vars->failcount_histogram, knob);
            if(allbit == ALL_DQ_FAIL_PAT) break;
        }//loop count
    }  //End of knob loop
// ============================================================================================================================
// ======================================      calculation                   =================================
// ============================================================================================================================
    for (phy_x = 0; phy_x < dq; phy_x++)
    {
        for (bit = 0; bit < BYTE_SIZE; bit++)
        {
            for (rf_x = 0; rf_x < 3; rf_x++)
            {
                //remapped_bit  =  bit_remapping_bimc2phy_DQ  [ch][phy_x][bit];
                DDRSS_passing_region_scan( &local_vars->pass_reg[rf_x][phy_x][bit][STRT],
                                           &local_vars->pass_reg[rf_x][phy_x][bit][STOP],
                                           local_vars->failcount_histogram [rf_x][phy_x][bit],
                                                        0,sweep_size);
                local_vars->pass_reg[rf_x][phy_x][bit][MIDP]  =(local_vars->pass_reg[rf_x][phy_x][bit][STOP]   +
                                                                local_vars->pass_reg[rf_x][phy_x][bit][STRT]) >>1 ; // midpoin equal to average
                local_vars->pass_reg[rf_x][phy_x][bit][EYEW]  =(local_vars->pass_reg[rf_x][phy_x][bit][STOP]   -
                                                                local_vars->pass_reg[rf_x][phy_x][bit][STRT] )  ; // eywidth  equal to stop - start
                if ( pr_max_midp[rf_x][phy_x] < local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ) { pr_max_midp[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ; }
                if ( pr_max_eyew[rf_x][phy_x] < local_vars->pass_reg[rf_x][phy_x][bit][EYEW] ) { pr_max_eyew[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][EYEW] ; }
                if ( pr_min_strt[rf_x][phy_x] > local_vars->pass_reg[rf_x][phy_x][bit][STRT] ) { pr_min_strt[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][STRT] ; }
                if ( pr_min_stop[rf_x][phy_x] > local_vars->pass_reg[rf_x][phy_x][bit][STOP] ) { pr_min_stop[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][STOP] ; }
                if ( pr_min_midp[rf_x][phy_x] > local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ) { pr_min_midp[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ; }
                if ( pr_min_eyew[rf_x][phy_x] > local_vars->pass_reg[rf_x][phy_x][bit][EYEW] ) { pr_min_eyew[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][EYEW] ; }
                if ( pr_max_strt[rf_x][phy_x] < local_vars->pass_reg[rf_x][phy_x][bit][STRT] ) { pr_max_strt[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][STRT] ; }
                if ( pr_max_stop[rf_x][phy_x] < local_vars->pass_reg[rf_x][phy_x][bit][STOP] ) { pr_max_stop[rf_x][phy_x]  = local_vars->pass_reg[rf_x][phy_x][bit][STOP] ; }
            }
        }
        // ============================================================================================================================
        // ========================================== D U T Y   C Y C L E   D I S T O R T I O N  ======================================
        // ============================================================================================================================
        dq_dcc_adj[phy_x]=  (pr_max_eyew[0/*even*/][phy_x]-pr_max_eyew[1/*ODD*/][phy_x]);
        dqsdcc_adj[phy_x]=   pr_max_midp[0/*even*/][phy_x]-pr_max_midp[1/*ODD*/][phy_x];
    }
         
// ============================================================================================================================
// ==========================================Setting back coarse and fine values =====================================================
// ============================================================================================================================
    for (phy_x = 0; phy_x < dq; phy_x++)
    {
        //DDR_PHY_hal_cfg_cdc_slave_rd_cdc((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),safe_cdc_value[phy_x]  );
		DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
											cs, 
											safe_coarse[phy_x],
											safe_fine[phy_x] ) ;
		/*
        DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
                                      safe_coarse[phy_x], 
                                      0x1, // 0 for fine_delay 1 for coarse 
                                      HP_MODE, 
                                      cs);   
    
        DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
                                       safe_fine[phy_x] , 
                                      0x0, // 0 for fine_delay 1 for coarse 
                                      HP_MODE, 
                                      cs);   // 0 for fine_delay_mode. 
       */                               
        safe_delay [phy_x]  = safe_coarse[phy_x]* COARSE_STEP_IN_PS + safe_fine[phy_x] * FINE_STEP_IN_PS;
    }
// ============================================================================================================================
// ======================================              L O G  P R I N T                       =================================
// ============================================================================================================================
    for (knob=0; knob < sweep_size-1; knob++)
    {
        for (phy_x = 0; phy_x < dq; phy_x++)
        {
            ddr_printf (DDR_NORMAL, "DQ%d,",phy_x);
            for (rf_x = 2; rf_x >= 0; rf_x--)
            {
                for (bit = 0; bit < BYTE_SIZE; bit++)
                {
                if(knob==local_vars->pass_reg[rf_x][phy_x][bit][MIDP] ){ddr_printf (DDR_NORMAL, " X,");}
                else{ddr_printf (DDR_NORMAL, "%2d,",local_vars->failcount_histogram[rf_x][phy_x][bit][knob]);}
                }
                if ((safe_delay[phy_x] >= local_vars->cdc_ref[knob  ][DELAY_L ]) &&
                    (safe_delay[phy_x] <  local_vars->cdc_ref[knob+1][DELAY_L])) {ddr_printf ( DDR_NORMAL, "<<<<<<<,");}
                else if             (         knob == pr_min_strt[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<min_S,");}
                else if             (         knob == pr_max_strt[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<max_S,");}
                else if             (         knob == pr_min_midp[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<min_M,");}
                else if             (         knob == pr_max_midp[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<max_M,");}
                else if             (         knob == pr_min_stop[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<min_E,");}
                else if             (         knob == pr_max_stop[rf_x][phy_x] ) {ddr_printf ( DDR_NORMAL, "<<max_E,");}
                else if             (local_vars->cdc_ref[knob  ][FINE_L] == 0 )  {ddr_printf ( DDR_NORMAL, "      0,");}
                else                                                             {ddr_printf ( DDR_NORMAL, "       ,");}
            }
            ddr_printf(DDR_NORMAL,"%3d,%2d,%2d,%4d,%3X,",knob,
                                     local_vars->cdc_ref[knob][COARSE_L],
                                     local_vars->cdc_ref[knob][FINE_L  ],
                                     local_vars->cdc_ref[knob][DELAY_L ],
                                     local_vars->cdc_ref[knob][CDC_L   ]);
        }//phy_x
        ddr_printf(DDR_NORMAL, "\n");
    }//knob
    

    ddr_printf(DDR_NORMAL, "\n");
    for (phy_x = 0; phy_x < dq; phy_x++)
    {
        pr_bus_eyew[0][phy_x]  =local_vars->cdc_ref[pr_min_stop[0][phy_x]][DELAY_L ]  - local_vars->cdc_ref[pr_max_strt[0][phy_x]][DELAY_L ];
        pr_bus_skwr[0][phy_x]  =local_vars->cdc_ref[pr_max_midp[0][phy_x]][DELAY_L ]  - local_vars->cdc_ref[pr_min_midp[0][phy_x]][DELAY_L ];
        pr_bus_eyew[1][phy_x]  =local_vars->cdc_ref[pr_min_stop[1][phy_x]][DELAY_L ]  - local_vars->cdc_ref[pr_max_strt[1][phy_x]][DELAY_L ];
        pr_bus_skwr[1][phy_x]  =local_vars->cdc_ref[pr_max_midp[1][phy_x]][DELAY_L ]  - local_vars->cdc_ref[pr_min_midp[1][phy_x]][DELAY_L ];
        pr_bus_eyew[2][phy_x]  =local_vars->cdc_ref[pr_min_stop[2][phy_x]][DELAY_L ]  - local_vars->cdc_ref[pr_max_strt[2][phy_x]][DELAY_L ];
        pr_bus_skwr[2][phy_x]  =local_vars->cdc_ref[pr_max_midp[2][phy_x]][DELAY_L ]  - local_vars->cdc_ref[pr_min_midp[2][phy_x]][DELAY_L ];

        ddr_printf (DDR_NORMAL, "DQ_%d,\n",phy_x);
        // ============================================================================================================================
        for (bit = 0; bit < BYTE_SIZE; bit++)
        {
            remapped_bit  =  bit_remapping_bimc2phy_DQ[ch][phy_x][bit] ;
            ddr_printf (DDR_NORMAL, "%4d,",bit);
        }
        ddr_printf (DDR_NORMAL, " bit,\n");
        for (bit = 0; bit < BYTE_SIZE; bit++)
        {
            remapped_bit  =  bit_remapping_bimc2phy_DQ[ch][phy_x][bit] ;
            ddr_printf (DDR_NORMAL, "%4d,",remapped_bit);
        }
        ddr_printf (DDR_NORMAL, " PHY_bit,\n");
        // ============================================================================================================================





        for (pr_x = 0; pr_x < 4; pr_x++)
        {
            for (bit = 0; bit < BYTE_SIZE; bit++)
            {
                ddr_printf (DDR_NORMAL, "%4d,",local_vars->pass_reg[2][phy_x][bit][pr_x]);
            }
                ddr_printf (DDR_NORMAL, "%s\n",pr_string[pr_x]);
        }


        ddr_printf (DDR_NORMAL, "   rd_dq_dcc[%d][%d]=, %d ,\n"  ,cs ,phy_x,     dq_dcc_adj[phy_x]);
        ddr_printf (DDR_NORMAL, "   rd_dqsdcc[%d][%d]=, %d ,\n"  ,cs ,phy_x,     dqsdcc_adj[phy_x]);
        ddr_printf (DDR_NORMAL, "   pr_bus_eyew[phase0][%d](ps)=, %d ,\n",phy_x, pr_bus_eyew[0][phy_x]);
        ddr_printf (DDR_NORMAL, "   pr_bus_skwr[phase0][%d](ps)=, %d ,\n",phy_x, pr_bus_skwr[0][phy_x]);
        ddr_printf (DDR_NORMAL, "   pr_bus_eyew[phase1][%d](ps)=, %d ,\n",phy_x, pr_bus_eyew[1][phy_x]);
        ddr_printf (DDR_NORMAL, "   pr_bus_skwr[phase1][%d](ps)=, %d ,\n",phy_x, pr_bus_skwr[1][phy_x]);
        ddr_printf (DDR_NORMAL, "pr_bus_eyew[bothphase][%d](ps)=, %d ,\n",phy_x, pr_bus_eyew[2][phy_x]);
        ddr_printf (DDR_NORMAL, "pr_bus_skwr[bothphase][%d](ps)=, %d ,\n",phy_x, pr_bus_skwr[2][phy_x]);
    }//phy_x
    return(1);
}// END OF FUNCTION

#endif



uint8 DDRSS_wich_phase (uint32 _inst_, uint8 rank, int dcc_adj)
{
    int cdc_edge = 0;
    //dcc_adj= even_anchor-odd_anchor;
    cdc_edge=1;// use the ODD histogram for perbit training
    if (dcc_adj< 0)
    {         
        dcc_adj= -dcc_adj;
        cdc_edge=0;// use the EVEN histogram for perbit training
    }
    if (9 < dcc_adj)
    {
        cdc_edge = 2;  // use the BOTH histogram for perbit training
    }
    return cdc_edge;
}      


uint16 DDRSS_rd_dcc2csr ( int dcc_adj)
{
    int dcc_edge = 0;
    //dcc_adj= even_anchor-odd_anchor;
    dcc_edge=0;
    if (dcc_adj< 0)
    {         
        dcc_adj= -dcc_adj;
        dcc_edge=1;
    }
    if (9 < dcc_adj)
    {
        dcc_adj  = 9;
    }
    return (dcc_adj<<(dcc_edge * 4));
}      

 // }
//}


 void DDRSS_cpy_cdcext_slave_rd_r0tor1(uint8 prfs_x, uint8 ch, training_data *training_data_ptr)
{
	uint8 coarse_delay;
	uint8 fine_delay;
    uint8 phy_x=0;
    uint32     dq0_ddr_phy_base = 0;
	
    dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
    for (phy_x = 0; phy_x < NUM_DQ_PCH; phy_x++)
    {
	  DDR_PHY_hal_get_cdcext_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),0,  &coarse_delay, &fine_delay, prfs_x ) ; //TODO
	  DDR_PHY_hal_cfg_cdcext_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),1,  coarse_delay, fine_delay, prfs_x ) ; //TODO
          
	  training_data_ptr->results.rd_dqdqs.coarse_cdc[prfs_x][ch][1][phy_x] = coarse_delay;
	  training_data_ptr->results.rd_dqdqs.fine_cdc[prfs_x][ch][1][phy_x] = fine_delay;
    }
}

int DDRSS_get_rd_vref_phy_offset(uint8 ch, uint8 dq, uint32* const out_reg_offset)
{
	uint32 reg_offset_ddr_rd_vref[NUM_DQ_PCH];

	if ( (ch >= NUM_CH) || (dq >= NUM_DQ_PCH) )
	{
		return -1;
	}
	
	//same Vref for both DQs , used from CA PHY
	reg_offset_ddr_rd_vref[0] =  REG_OFFSET_DDR_PHY_CH(ch)+ CA0_DDR_PHY_OFFSET;
	reg_offset_ddr_rd_vref[1] =  REG_OFFSET_DDR_PHY_CH(ch)+ CA0_DDR_PHY_OFFSET;
	reg_offset_ddr_rd_vref[2] =  REG_OFFSET_DDR_PHY_CH(ch)+ CA1_DDR_PHY_OFFSET;
	reg_offset_ddr_rd_vref[3] =  REG_OFFSET_DDR_PHY_CH(ch)+ CA1_DDR_PHY_OFFSET;
        *out_reg_offset = reg_offset_ddr_rd_vref[dq];

	return 0;
}

int DDRSS_get_rd_cdc_phy_offset(uint8 ch,uint8 cs, uint8 dq, uint32* const out_reg_offset)
{
	uint32 reg_offset_ddr_rd_cdc[NUM_DQ_PCH] = {0};
	//NUM_CS is static, not all may be populated
	if ( (ch >= NUM_CH) || (cs >= NUM_CS) || (dq >= NUM_DQ_PCH) )
	{
		return -1;
	}

	reg_offset_ddr_rd_cdc[0] = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
	reg_offset_ddr_rd_cdc[1] = REG_OFFSET_DDR_PHY_CH(ch) + DQ1_DDR_PHY_OFFSET;
        *out_reg_offset = reg_offset_ddr_rd_cdc[dq];
	
	return 0;
}

//Uncomment for Nicobar
int DDRSS_get_active_rd_vref(uint8 ch, uint8 dq, uint32 freq_khz, uint8 cs)
{
    uint8 vref;
	uint32 reg_offset_ddr_rd_vref;
	// bounds check inside DDRSS_get_rd_vref_phy_offset
	if (DDRSS_get_rd_vref_phy_offset(ch, dq, &reg_offset_ddr_rd_vref) < 0)
	{
		return -1;
	}
	
	if (freq_khz <= HIGHEST_MPVREF_PRFS_FREQ)
	{		
        	vref = DDR_PHY_hal_get_global_vref_mprx(reg_offset_ddr_rd_vref,cs);
	}
	else
	{
        	vref = DDR_PHY_hal_get_global_vref_hprx(reg_offset_ddr_rd_vref,cs);
	}

	return vref;
}
/*
int DDRSS_get_rd_vref(uint8 ch, uint8 cs, uint8 dq, uint32 freq_khz)
{
    uint8 prfs_x = 0;
    uint8 mp_hp;
    uint8 vref;
    uint32 reg_offset_ddr_rd_vref;
    uint32 ca0_ddr_phy_base = 0;

      ca0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
    // bounds check inside DDRSS_get_rd_vref_phy_offset
    if (DDRSS_get_rd_vref_phy_offset(ch, dq, &reg_offset_ddr_rd_vref) < 0)
    {
        return -1;
    }

    prfs_x = DDRSS_Get_Freq_Index(NULL, freq_khz);    
    mp_hp = (freq_khz <= HIGHEST_MPVREF_PRFS_FREQ) ? MPVREF : HPVREF;
    //vref = DDR_PHY_hal_get_rd_vref_PRFS(reg_offset_ddr_rd_vref, prfs_x, mp_hp);
    if (mp_hp == MPVREF) 
    {
        vref = HWIO_INXF (ca0_ddr_phy_base, 
                          DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_CFG, 
                          GLOBAL_MP_VREF_TRIM);
    }
    else {
        if (cs == 0) {
			vref =  HWIO_INXF (ca0_ddr_phy_base, 
                               DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_1_CFG, 
                               GLOBAL_HP_VREF_TRIM_A);
			}
			else {
			vref =  HWIO_INXF (ca0_ddr_phy_base, 
                               DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_1_CFG, 
                              GLOBAL_HP_VREF_TRIM_C);
            }
    }

    return vref;
}

int DDRSS_set_rd_vref(uint8 ch, uint8 cs, uint8 dq, uint32 freq_khz, uint8 vref)
{
    uint8   prfs_x = 0;
    int ret = 0;
    uint32 reg_offset_ddr_rd_vref;

    // bounds check inside DDRSS_get_rd_vref_phy_offset
    if (DDRSS_get_rd_vref_phy_offset(ch, dq, &reg_offset_ddr_rd_vref) < 0)
    {
        return -1;
    }

    //prfs_x = DDRSS_Get_Freq_Index(NULL, freq_khz);
    for(prfs_x=0;prfs_x<8;prfs_x++) // due to HW limitation set the same RD Vref to all PRFS
    {
        if (freq_khz <= HIGHEST_MPVREF_PRFS_FREQ)
        {
            ret = DDR_PHY_hal_cfg_global_vref_mprx_PRFS(reg_offset_ddr_rd_vref,prfs_x, vref);
			
			if (ret < 0) 
			{
				ddr_printf(DDR_NORMAL, "failed to set Vref \r\n");
				return ret;
			}
        }
        else 
        {
			DDR_PHY_hal_cfg_global_hprx_vref_A_or_C(reg_offset_ddr_rd_vref, vref, cs);
			break;  
        }
    }

	return 0;
}
*/

int DDRSS_get_cdcext_slave_rd(uint8 ch, uint8 cs, uint8 dq, uint32 freq_khz, uint8* const coarse_delay, uint8* const fine_delay)
{
	uint8   prfs_x = 0;
	uint32 reg_offset_rd_cdc = 0;

	// bounds check inside DDRSS_get_rd_cdc_phy_offset
	if (DDRSS_get_rd_cdc_phy_offset(ch, cs, dq, &reg_offset_rd_cdc) < 0)
	{
		return -1;
	}

	prfs_x = DDRSS_Get_Freq_Index(NULL, freq_khz);
	DDR_PHY_hal_get_cdcext_slave_rd( reg_offset_rd_cdc, cs, coarse_delay, fine_delay, prfs_x );
	return 0;
}


int DDRSS_set_cdcext_slave_rd(uint8 ch, uint8 cs, uint8 dq, uint32 freq_khz, uint8 coarse_delay, uint8 fine_delay)
{
	uint8   prfs_x = 0;
	uint32 reg_offset_rd_cdc = 0;
	// bounds check inside DDRSS_get_rd_cdc_phy_offset
	if (DDRSS_get_rd_cdc_phy_offset(ch, cs, dq, &reg_offset_rd_cdc) < 0)
	{
		return -1;
	}
	prfs_x = DDRSS_Get_Freq_Index(NULL, freq_khz);
	DDR_PHY_hal_cfg_cdcext_slave_rd( reg_offset_rd_cdc, cs, coarse_delay, fine_delay, prfs_x );

	return 0;
}

/*int DDRSS_get_active_cdc_slave_rd(uint8 ch, uint8 cs, uint8 dq, uint8* const coarse_delay, uint8* const fine_delay) 
{
	uint32 coarse,fine;
	uint32 reg_offset_rd_cdc = 0;

	// bounds check inside DDRSS_get_rd_cdc_phy_offset
	if (DDRSS_get_rd_cdc_phy_offset(ch, cs, dq, &reg_offset_rd_cdc) < 0)
	{
		return -1;
	}

	DDR_PHY_hal_get_cdc_slave_rd_b( reg_offset_rd_cdc, cs, &coarse, &fine);
	// DDR_PHY_hal_get_cdc_slave_rd_b defined corse and fine as uint32* (pointers)
	*coarse_delay = coarse;
	*fine_delay = fine;

	return 0;
}*/	  
		  
// ============================================================================================================================
// ======================================      R E A D  DQDQS  T R A I N I N G   SCRN             =================================
// ============================================================================================================================
/*uint16 DDRSS_rd_dqdqs_get_min_eyewith(DDR_STRUCT             *ddr,
                       uint8                        ch,
                       uint8                        cs,
                       PHY_BUS                      ca,
                       PHY_BUS                      dq,
                       training_params_t            *training_params_ptr,
                       ddrss_rdwr_dqdqs_local_vars  *local_vars,
                       uint32                       clk_freq_khz,
                       uint8                        prfs_index
                       )
{
    // ============================================================================================================================
    // ======================================      D E F I N I T I O N S                          =================================
    // ============================================================================================================================


    extern  uint8  bit_remapping_phy2bimc_DQ[NUM_CH][NUM_DQ_PCH][PINS_PER_PHY];
    extern  uint8  bit_remapping_bimc2phy_DQ[NUM_CH][NUM_DQ_PCH][BYTE_SIZE];
    uint8                           loop_cnt = 0 ;
    uint16                              knob = 0 ;
    uint16                        sweep_size = 0 ;
    uint8                              phy_x = 0 ;
    uint32     dq0_ddr_phy_base = 0;
     uint8     fail_histogram[3][NUM_DQ_PCH][HISTOGRAM_SIZE]={{{0}}};
  FAILCELL                          fail_cell;
    uint8     pr[NUM_DQ_PCH][NUM_PR_PARAMS];
	
    uint32     safe_cdc_value[NUM_DQ_PCH] = {0,0} ;
    uint32        safe_coarse[NUM_DQ_PCH] = {0,0} ;
    uint32          safe_fine[NUM_DQ_PCH] = {0,0} ;
    // ============================================================================================================================
    // ======================================      I N I T I A L I Z A T I O N                    =================================
    // ============================================================================================================================

    // Set DDR Base address registers
    dq0_ddr_phy_base  =  REG_OFFSET_DDR_PHY_CH(ch)+ DQ0_DDR_PHY_OFFSET;


    //clearing the histogram initializing to Zero
    memset(fail_histogram, 0,3 * NUM_DQ_PCH *HISTOGRAM_SIZE);
    DDRSS_cdcref_init(local_vars->cdc_ref);//cdc ruler init
  for (phy_x = 0; phy_x < dq; phy_x++)
  {
     // Get the safe CDC value from the Shadow (ext) register
      safe_cdc_value[phy_x] = HWIO_INX ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)) , DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG ) ;
      if(cs==1)
      {
          safe_cdc_value[phy_x]= safe_cdc_value[phy_x]>>10;
      }
        // Parse the DQ CDC for the safe mode
      safe_coarse [phy_x]=  safe_cdc_value[phy_x]     & 0x1F;
      safe_fine   [phy_x]= (safe_cdc_value[phy_x]>>5) & 0x1F;
      safe_coarse [phy_x]= safe_coarse[phy_x];
      safe_fine   [phy_x]= safe_fine  [phy_x];
  }
    // ============================================================================================================================

    // ============================================================================================================================
    // ======================================     DQ RD     C D C           S W E E P I N G       =================================
    // ======================================     TO   C A P T U R E      H I S T O G R A M       =================================
    // ============================================================================================================================
    sweep_size= DDRSS_get_sweep_size_rd(clk_freq_khz);
    for (knob = 0;  knob < sweep_size;  knob++)
    {
        //  =================================Set knob start
        for (phy_x = 0; phy_x < dq ; phy_x++)
        {
            DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
	   											cs, 
	   											local_vars->cdc_ref[knob ][COARSE_L],
	   											local_vars->cdc_ref[knob ][FINE_L] ) ;
		
           // DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
             //                               local_vars->cdc_ref[knob][COARSE_L],
               //                             0x1, // 0 for fine_delay 1 for coarse
                 //                           HP_MODE,
                   //                         cs);

//            DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
  //                                          local_vars->cdc_ref[knob][FINE_L],
    //                                        0x0, // 0 for fine_delay 1 for coarse
      //                                      HP_MODE,
        //                                    cs);
                                             
        }//phy_x
        fail_cell.w=0;
        for (loop_cnt = training_params_ptr->wr_dqdqs.max_loopcnt; loop_cnt > 0; loop_cnt --)
        {
                   fail_cell.w |=  DDRSS_mem_read_Get_Fail_pat(ch,cs);
        }//loop count
		for (phy_x = 0; phy_x < dq; phy_x++)
        {
            fail_histogram [0][phy_x][knob]=fail_cell.b[0][phy_x] ;
            fail_histogram [1][phy_x][knob]=fail_cell.b[1][phy_x] ;
            fail_histogram [2][phy_x][knob]=fail_cell.b[0][phy_x] | fail_cell.b[1][phy_x];
        }//phy_x
    }//knob
    // ============================================================================================================================
    // ======================================      calculation                   =================================
    // ============================================================================================================================
    for (phy_x = 0; phy_x < dq; phy_x++)
    {
        DDRSS_passing_region_scan(  &pr[phy_x][STRT],
                                    &pr[phy_x][STOP],
                                    fail_histogram[2][phy_x],
                                    0,sweep_size);
        pr[phy_x][MIDP]   =     (pr[phy_x][STOP]  + pr[phy_x][STRT])>>1 ;
        pr[phy_x][EYEW]   =      pr[phy_x][STOP]  - pr[phy_x][STRT];

		
		#if DSF_SMALL_EYE_DETECTION_LOG
        if (prfs_index == HIGHEST_TRAINED_PRFS_FREQ)
        {
            ddr_printf (DDR_NORMAL, ", Byte = %d, EYE width = %d (ps) = %d (f steps)", phy_x, pr[phy_x][EYEW] * FINE_STEP_IN_PS, pr[phy_x][EYEW]);
		}
        #endif
		
        // ============================================================================================================================
        // ==========================================Setting back coarse and fine values =====================================================
        // ============================================================================================================================

        //DDR_PHY_hal_cfg_cdc_slave_rd_cdc((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),safe_cdc_value[phy_x]  );
		DDR_PHY_hal_cfg_cdc_slave_rd_b((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
	   											cs, 
	   											safe_coarse[phy_x],
	   											safe_fine[phy_x] ) ;
		
       // DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), 
         //                             safe_coarse[phy_x], 
           //                           0x1, // 0 for fine_delay 1 for coarse 
             //                         HP_MODE, 
               //                       cs);   
    
//        DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)),
  //                                     safe_fine[phy_x] , 
    //                                  0x0, // 0 for fine_delay 1 for coarse 
      //                                HP_MODE, 
        //                              cs);   // 0 for fine_delay_mode.  
                                              
		
        // ============================================================================================================================

     }//phy_x
	 
 if(pr[0][EYEW] <pr[1][EYEW])\
 {
    return(pr[0][EYEW]);
 }
 else
 {
    return(pr[1][EYEW]);
 }
}*/
// END OF FUNCTION

/*******************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2017-2018, Qualcomm Technologies Incorporated.
 All rights reserved.
 ******************************************************************************/
/*==============================================================================
$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr3/ddrss_rd_dqdqs_lpddr3.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
09/8/2016  amoussav     Histogram based Read training with support of DCC training algorthm intend to replace previous algorithm 
================================================================================*/
#include "ddrss.h"
#include "bimc.h"
#include <string.h>
#include "target_config_lpddr3.h"  

#if defined(DSF_LPDDR3)

// -------------------------------------------------------------------------
// DDR PHY RD DQ-DQS Training 
// -------------------------------------------------------------------------
extern uint8 RD_Training_Switchboard[8][5];

void Training_DDRSS_RD_DQDQS_LPDDR3(DDR_STRUCT *ddr, 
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
       ddr_printf(DDR_NORMAL,"\n\n\n>================    READ TRAINING START    ================<\n" );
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
		  
		  
        //}//cs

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
                                    };*/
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
	    
		//No HPRX in LP3
		// Initialize the global VREF
		/*else
        {                  
	     DDR_PHY_hal_cfg_global_hprx_vref_A_C((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),training_params_ptr->rd_dqdqs.coarse_vref_start_hprx);
	    }
		*/
      }        

//No LOCAL VREF in LP3 since no HPRX
      /*for (phy_x = 0; phy_x < dq; phy_x++)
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
                                           
        }*/
		//bit  
  
        // Set the local VREF for DQS
        //DDR_PHY_hal_cfg_local_vref((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), cs, 0xA,  LOCAL_VREF_MID_VALUE ); 
     
      //}
	  //phy_x
//No LOCAL VREF in LP3 since no HPRX
	 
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
                     //ddr_abort();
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
            for (bit = 0; bit < BYTE_SIZE; bit++)
            {
                remapped_bit  =  bit_remapping_bimc2phy_DQ[ch][phy_x][bit] ;
                ddr_printf (DDR_NORMAL, "%3d,",remapped_bit);
            }
            ddr_printf (DDR_NORMAL, " PHY_bit,\n");
            // ============================================================================================================================
            for (pr_x = 0; pr_x < 4; pr_x++)
            {
                for (bit = 0; bit < BYTE_SIZE; bit++)
                {
                    ddr_printf (DDR_NORMAL, "%3d,",local_vars->pass_reg[2][phy_x][bit][pr_x]);
                }
                    ddr_printf (DDR_NORMAL, "%s\n",pr_string[pr_x]);
            }
            // ============================================================================================================================
            for (bit = 0; bit < BYTE_SIZE; bit++)
            {
                ddr_printf (DDR_NORMAL, "%3d,",perbit[phy_x][bit]);
            }
            // ============================================================================================================================
            ddr_printf (DDR_NORMAL, "%s\n"," perbit Delay,");
        ddr_printf (DDR_NORMAL, "pr_bus_eyew[%d](ps)=, %d ,\n",phy_x, pr_bus_eyew[phy_x]);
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
             //ddr_abort();
          }
          
        #if DSF_SMALL_EYE_DETECTION_LOG
        ddr_printf(DDR_NORMAL, "\nSmall Eye SCREEN 1: RD MINIMUM EYE WIDTH = %d (ps) = %d (f steps), Vref check point = %d (step) = - (mV), Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", pr[phy_x][EYEW] * FINE_STEP_IN_PS, pr[phy_x][EYEW], DDRSS_get_active_rd_vref(ch, phy_x, clk_freq_khz), clk_freq_khz, ch, cs, phy_x);	
        #endif
        if((pr[phy_x][EYEW] < training_params_ptr->rd_dqdqs.min_eye_width) && (training_params_ptr->rd_dqdqs.min_eye_width_enable==1))
          {
             ddr_printf(DDR_ERROR, "\n SCREEN 1: RD MINIMUM EYE WIDTH Abort (EYEW = %d), Frequency = %d, Channel = %d, Rank = %d, Byte = %d\n", pr[phy_x][EYEW], clk_freq_khz, ch, cs, phy_x );
             training_params_ptr->small_eye_abort = 1;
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
        ddr_printf(DDR_NORMAL, "    strt= %d, stop= %d , eyew= %d (%d ps) ,\n",
                pr[phy_x][STRT],
                pr[phy_x][STOP],
                pr[phy_x][EYEW]
				,local_vars->cdc_ref[   pr[phy_x][EYEW]   ][DELAY_L]);
        ddr_printf (DDR_NORMAL  , "    DQ%d,midp, %d, coarse, %d, fine, %d, Delay(ps), %d,  \n"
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
/*int DDRSS_get_active_rd_vref(uint8 ch, uint8 dq, uint32 freq_khz)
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
        	vref = DDR_PHY_hal_get_global_vref_mprx(reg_offset_ddr_rd_vref);
	}
	else
	{
        	vref = DDR_PHY_hal_get_global_vref_hprx(reg_offset_ddr_rd_vref);
	}

	return vref;
}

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

#endif


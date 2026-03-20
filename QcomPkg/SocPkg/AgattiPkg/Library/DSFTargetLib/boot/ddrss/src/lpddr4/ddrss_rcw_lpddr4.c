/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr4/ddrss_rcw_lpddr4.c#4 $
$DateTime: 2020/07/30 07:47:09 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "ddrss.h"
#include <string.h>

#if !defined(DSF_LPDDR3)


void Training_DDRSS_RCW(DDR_STRUCT *ddr, 
                        DDR_CHANNEL channel, 
                        DDR_CHIPSELECT chip_select, 
                        training_params_t *training_params_ptr
                        ) 

{
	uint8 ch				= 0;
	uint8 cs				= 0;
	uint32 dq               = NUM_DQ_PCH;

	for (ch = 0; ch < NUM_CH; ch++)
    {
        if ((channel >> ch) & 0x1)
        {
            for(cs = 0; cs < NUM_CS; cs++)
            {
                if((chip_select >> cs) & 0x1)
                {  
                    ddr_printf(DDR_NORMAL, "\n START: RCW training on Ch: %u Rank: %u\n", ch, cs);
                    DDRSS_rcw (ddr, ch, cs, (PHY_BUS) dq, training_params_ptr);
                    ddr_printf(DDR_NORMAL, "\n END: RCW training on Ch: %u Rank: %u\n", ch, cs);
                }
            }
        }
    }
}

void DDRSS_rcw (DDR_STRUCT *ddr,
                uint8 ch,
                uint8 cs,
                PHY_BUS dq,
                training_params_t *training_params_ptr
                ) 
{

   uint8   all_found        = 0;
   uint8   num_half_cycle   = 0;
   uint8   loop_cnt         = 0;
   uint8   max_coarse_delay = 0;
   uint8   max_fine_delay   = 0;
   
   uint8      rcw_training_enable[NUM_DQ_PCH] = {1,1,1,1};
   uint8       byte_done[NUM_DQ_PCH] = {0,0,0,0};
   uint8   byte_not_done[NUM_DQ_PCH] = {1,1,1,1};
   uint8  byte_lane                  = 0;
   uint32 dq0_ddr_phy_base           = 0;
   uint8  bit                        = 0;

   uint32 dpe_config_11              = 0;  
   //uint32 pre_rcw_training_prfs      = 0;
   //uint32 hprx_en_mprx_dis_prfs      = 0;
   uint32  pad_cntl_3_reg[NUM_DQ_PCH]   = {0};
   uint32  pad_cntl_4_reg[NUM_DQ_PCH]   = {0};   
   loop_cnt          = training_params_ptr->rcw.max_loopcnt;
   max_coarse_delay  = training_params_ptr->rcw.max_coarse_cdc;
   max_fine_delay    = training_params_ptr->rcw.max_fine_cdc;
       
    // Read current PWRS setting
    //pre_rcw_training_prfs = HWIO_INX ((REG_OFFSET_DDR_PHY_CH(0) + DQ0_DDR_PHY_OFFSET), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG);
    
    // Disable MPRX & enable HPRX
    //hprx_en_mprx_dis_prfs = pre_rcw_training_prfs;
    //hprx_en_mprx_dis_prfs &= ~((1 << 7) | (1 << 8) | (1 << 10)); // Clear bits 7, 8, and 10
    //hprx_en_mprx_dis_prfs |= ((1 << 9) | (1 << 11) | (1 << 12)); // Set bits 9, 11, and 12
    
    dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;   
    
    for(byte_lane = 0; byte_lane < dq; byte_lane++)
    {
      // Turn off IO qualifier
      HWIO_OUTXF  ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_RCWPREAMBEXT_TOP_4_CFG, LPDDR4_MODE, 0);
      
      // Disable MPRX & enable HPRX
      //HWIO_OUTX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG, hprx_en_mprx_dis_prfs);

      //HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),     
      //      DDR_PHY_DDRPHY_PAD_CNTL_0_CFG,         
      //      PULL_N_DQS,                 
      //      0x3); 
      //HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),     
      //      DDR_PHY_DDRPHY_PAD_CNTL_0_CFG,         
      //      PULL_DQS,                 
      //      0x1); 
      
        // Set Passivation based on one time settings to temp. params
        pad_cntl_3_reg[byte_lane] = HWIO_INX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_CNTL_3_CFG);
        pad_cntl_4_reg[byte_lane] = HWIO_INX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_CNTL_4_CFG);
        //Disable passivation overide PAD_CNTL3/4_CFG bit25 = 0
        HWIO_OUTXF  ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_CNTL_3_CFG, LEFT_PAD_CNTL_BIT_25_RFU, 0);
        HWIO_OUTXF  ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_CNTL_4_CFG, RIGHT_PAD_CNTL_BIT_25_RFU, 0);

      for(bit = 0; bit < PINS_PER_PHY; bit++)
      {
            DDR_PHY_hal_cfg_local_vref((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                                          cs, 
                                          bit,
                                          LOCAL_VREF_MID_VALUE);
      } 
		  
//          //enable single ended DQS HPRX receiver
//		  HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),
//		      DDR_PHY_DDRPHY_PAD_DQS_1_CFG,
//		      DQS_PAD_RFU,
//		      0x1); 
    }

     
   //store original value, will restore back when exiting RCW  
 dpe_config_11 = HWIO_INX (REG_OFFSET_DPE(ch), DPE_CONFIG_11); 
   
   //set PHY_HIGH_FREQ_OFFSET=0 and reduce RCW enabling threshold before starting the RCW training 
 HWIO_OUTXF(REG_OFFSET_DPE(ch), DPE_CONFIG_11,PHY_HIGH_FREQ_OFFSET, 0x0); //0x3
// HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_CTRL_1,PHY_RDDATA_EN_ASSERT_SUB_CYC_HF, 0x2);
// HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_RANK1_CTRL,PHY_RDDATA_EN_ASSERT_SUB_CYC_HF, 0x2);
if((ddr->detected_ddr_device[0].manufacture_name==0xFF) && (ddr->detected_ddr_device[0].populated_chipselect==0x00000001))
{
 HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_CTRL_1,PHY_RDDATA_EN_ASSERT_ADD_CYC_HF, 0x2);
 HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_RANK1_CTRL,PHY_RDDATA_EN_ASSERT_ADD_CYC_HF, 0x2);
}

else 
{ 
 HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_CTRL_1,PHY_RDDATA_EN_ASSERT_ADD_CYC_HF, 0x1);
 HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_RANK1_CTRL,PHY_RDDATA_EN_ASSERT_ADD_CYC_HF, 0x1);

}
 //HWIO_OUTXF(REG_OFFSET_DPE(ch), DPE_DRAM_TIMING_14,IE_WINDOW_START_SUB_CYCLES, 0x1);//0x1
  // Kick off timing parameter calculation and wait until done
// HWIO_OUTXF(REG_OFFSET_DPE(ch), DPE_CONFIG_4, RECALC_PS_PARAMS, 0x1);
// while(HWIO_INXF (REG_OFFSET_DPE(ch), DPE_MEMC_STATUS_1, CYC_CALC_VALID) != 1);
 // Load all the calculated settings into DPE actual registers
 HWIO_OUTXF(REG_OFFSET_DPE(ch), DPE_CONFIG_4, LOAD_ALL_CONFIG, 0x1); 
 //HWIO_OUTX  (REG_OFFSET_DPE(ch), DPE_CONFIG_4, 0x1); 
 
    // Frequency switch to load settings
    ddr_external_set_clk_speed (RCW_TRAINING_FREQ);
    	
	//Enter Read Preamble Training mode.
   BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_13, 0xC2); 
   
    //Enable PHY for RCW training ,and set register
    for (num_half_cycle =  0; num_half_cycle <= 8; num_half_cycle = num_half_cycle+2)  
    {
        //ddr_printf ("HALF CYCLE LOOP : num_half_cycle = %d, all_found =  %d\n",num_half_cycle, all_found);
        if (all_found == 0) 
        {
            //CC num_half_cycle = 1;
            if (num_half_cycle == 1)
            set_rcw_enable (rcw_training_enable, num_half_cycle, ch, dq);
            else
            set_rcw_enable (byte_not_done, num_half_cycle, ch, dq);
            
            //Initialize fine delay to zero
            //ddr_printf ("Initialize FINE DELAY TO ZERO : num_half_cycle = %d\n",num_half_cycle);
            set_rcw_cdc_delay(0, RCW_FINE_DELAY, HP_MODE, ch, CS_INX(DDR_CS0), byte_not_done, dq);
            
            //STEP THROUGH ALL COARSE CDC DELAYS
            cdc_delay_search (ddr, loop_cnt, max_coarse_delay, max_fine_delay, RCW_COARSE_DELAY,  &all_found, ch, cs, byte_done, byte_not_done, num_half_cycle, dq);
            
            //When reach max coarse delay and NOT Found, fine delay sesarch to
            //extend CDC delay
            if (! all_found) {
#if DSF_RCW_TRAINING_LOG
             //ddr_printf (DDR_NORMAL,"EXTENDED FINE DELAY SEARCH : num_half_cycle = %d\n",num_half_cycle);
#endif
               cdc_delay_search (ddr, loop_cnt, max_coarse_delay, max_fine_delay, RCW_FINE_DELAY, &all_found, ch, cs,  byte_done, byte_not_done,num_half_cycle, dq) ;
            }
        }
    }
if(! all_found)
{
#if DSF_RCW_TRAINING_LOG
   //ddr_printf (DDR_NORMAL,"Channel %d and rank %d is a fail\n", ch, cs); 
#endif
}
   DDRSS_bimc_rcw_start_delay_write_flash_params(ddr, ch, cs, dq, training_params_ptr);
   
   //restore back PHY_HIGH_FREQ_OFFSET before exiting RCW
 HWIO_OUTX (REG_OFFSET_DPE(ch), DPE_CONFIG_11, dpe_config_11);

   HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_CTRL_1,PHY_RDDATA_EN_ASSERT_ADD_CYC_HF, 0x0);
   HWIO_OUTXF(REG_OFFSET_DPE(ch),DPE_RCW_RANK1_CTRL,PHY_RDDATA_EN_ASSERT_ADD_CYC_HF, 0x0);

 HWIO_OUTX  (REG_OFFSET_DPE(ch), DPE_CONFIG_4, 1); 

      for(byte_lane = 0; byte_lane < dq; byte_lane++)      
        {

          /*HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),     
                DDR_PHY_DDRPHY_PAD_CNTL_0_CFG,         
                PULL_N_DQS,                 
                0x0); 
          HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),     
                DDR_PHY_DDRPHY_PAD_CNTL_0_CFG,         
                PULL_DQS,                 
                0x0);*/
         //disable single ended DQS HPRX  
          HWIO_OUTXF((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),     
                DDR_PHY_DDRPHY_PAD_DQS_1_CFG,         
                DQS_PAD_RFU,                 
                0x0);
        }

   rcw_training_enable[0] = 1;
   rcw_training_enable[1] = 1;
   rcw_training_enable[2] = 1;
   rcw_training_enable[3] = 1;
   set_rcw_enable (rcw_training_enable, 0/*num_half_cycle*/, ch, dq); //clear half/full cycle to zero

   rcw_training_enable[0] = 0;
   rcw_training_enable[1] = 0;
   rcw_training_enable[2] = 0;
   rcw_training_enable[3] = 0;
   set_rcw_enable (rcw_training_enable, 0/*num_half_cycle*/, ch, dq); //disable RCW training

   set_rcw_cdc_delay(0, RCW_FINE_DELAY, HP_MODE, ch, CS_INX(DDR_CS0), byte_not_done, dq);    //clear fine delay to zero
   set_rcw_cdc_delay(0, RCW_COARSE_DELAY, HP_MODE, ch, CS_INX(DDR_CS0), byte_not_done, dq);  //clear coarse delay to zero
   
   // Restore the IO Qualifier and PRFS modifications
   for(byte_lane = 0; byte_lane < dq; byte_lane++)
   {
       //HWIO_OUTX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG, pre_rcw_training_prfs);	
       HWIO_OUTXF  ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_RCWPREAMBEXT_TOP_4_CFG, LPDDR4_MODE, 1);
               // Set Passivation based on one time settings 
        HWIO_OUTX  ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_CNTL_3_CFG, pad_cntl_3_reg[byte_lane]);
        HWIO_OUTX  ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_PAD_CNTL_4_CFG, pad_cntl_4_reg[byte_lane]); 

   } 

   BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_13, 0xC0); 
   // Perform a dummy MR read to workaround read hang due to RCW training
   ddr_external_set_clk_speed (200000);
   BIMC_MR_Read (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_5);

   // Set the current training frequency 
   ddr_external_set_clk_speed (RCW_TRAINING_FREQ);
}

//-------------------------------------------------------------------
// RCW CDC COARSE AND FINE DELAY SEARCH
//-------------------------------------------------------------------
// loop_cnt         : number fo time to run read test
// coarse_fine_sel  : select to run coarse delay sweep or fine delay sweep
// all_found        : all_byte_done = 1, search finished, 0: not finish
// ch               : pass from top, 1 or 0

void cdc_delay_search (DDR_STRUCT *ddr, uint8 loop_cnt, uint8 max_coarse_delay, uint8 max_fine_delay, uint8 coarse_fine_sel,  uint8 *all_found, uint8 ch, uint8 cs, uint8 *byte_done, uint8 *byte_not_done, uint8 num_half_cycle, PHY_BUS dq) {

   uint8    max_delay;
   uint8    byte_zero_cnt[NUM_DQ_PCH]   = {0,0,0,0};
   uint8     byte_one_cnt[NUM_DQ_PCH]   = {0,0,0,0};
   uint8    byte_indx, lp, indx;
   uint8    delay ;
  uint32 reg_offset_shke = 0;

  // Base pointer to SHKE
  reg_offset_shke = REG_OFFSET_SHKE(ch);
   if (coarse_fine_sel == 1)
       max_delay = max_coarse_delay;
   else
       max_delay = max_fine_delay;

   for (delay = 0; delay < max_delay; delay++)  {

   //---------------------------------------------------------------------
   //  Set CDC coarse delay
   //---------------------------------------------------------------------
#if DSF_RCW_TRAINING_LOG
   //ddr_printf ("CDC_DELAY_SEARCH:  FORLOOP delay =   %d, max_delay = %d\n ", delay, max_delay);
#endif
   set_rcw_cdc_delay(delay, coarse_fine_sel, HP_MODE, ch,  CS_INX(DDR_CS0), byte_not_done, dq);

   //clear counters
   for (indx = 0; indx < dq ; indx++) {
     byte_one_cnt[indx] = 0;
     byte_zero_cnt[indx] = 0;
   }

   for (lp = 0; lp < loop_cnt; lp++)  {
     //BIMC FUNCTION CALL TO SEND MRR READ to DRAM
     //BIMC_MR_Read (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_5);
       // Set the BIMC SHKE RD DQ TRAINING
  if(cs)
  {
  	HWIO_OUTXF3 (reg_offset_shke, SHKE_MPC_CNTL,COMMAND_OPCODE, ISSUE_TO_RANK, MPC_START, 3, 2, 1);
  }
  else
  {
  	HWIO_OUTXF3 (reg_offset_shke, SHKE_MPC_CNTL,COMMAND_OPCODE, ISSUE_TO_RANK, MPC_START, 3, 1, 1);
  }	

  // Poll for start asserted
  while(HWIO_INXF (reg_offset_shke, SHKE_MPC_CNTL,MPC_START) == 1)
  {
  }


     //Read RCW_MON status
     read_rcw_status (byte_one_cnt, byte_zero_cnt, dq, ch);
   }

     //Check read result
     for (byte_indx = 0; byte_indx < dq; byte_indx++) {
#if DSF_RCW_TRAINING_LOG
      //ddr_printf (DDR_NORMAL,"CDC_DELAY_SEARCH: :check result byte_one_cnt =  %d, byte_zero_cnt = %d \n ",byte_one_cnt[byte_indx], byte_zero_cnt[byte_indx]  );
#endif
        if (byte_one_cnt[byte_indx] > byte_zero_cnt[byte_indx]) {
           byte_done[byte_indx] = 1;
           byte_not_done[byte_indx] = 0;
        }
     }

     //---------------------------------------------------------------------
     //Disable training for the bytes that already done
     //---------------------------------------------------------------------
     set_rcw_enable (byte_not_done, num_half_cycle, ch, dq);

     if ((byte_done[0] == 1 ) &&
         (byte_done[1] == 1 ) &&
         (byte_done[2] == 1 ) &&
         (byte_done[3] == 1 ))
         {
            *all_found = 1;
            break;
         }


   }  //max coarse/fine delay for loop
}


//-------------------------------------------------------------------
// ENABLE RCW
//-------------------------------------------------------------------
// enable        : 1: enable rcw training, 0: disable
// num_cycle     : 1: half cycle, 2: full cycle , 3: one and half cycle

void set_rcw_enable (uint8 enable[4],  uint8 num_cycle,  uint8 ch, PHY_BUS dq)
{
   uint8 byte_lane = 0;
   uint32 dq0_ddr_phy_base;   // DDR PHY DQ0 base address

   dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;

   for (byte_lane = 0; byte_lane < dq; byte_lane++) {

      DDR_PHY_hal_cfg_cdc_rcw(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)  ,
                           enable[byte_lane], num_cycle);
   }
}

//-------------------------------------------------------------------
// SET RCW CDC delay
//-------------------------------------------------------------------
void set_rcw_cdc_delay ( uint8 rcw_delay,  uint8 coarse_fine, uint8 mode, uint8 ch, uint8 cs , uint8 enable[NUM_DQ_PCH], PHY_BUS dq)
{
   uint8 byte_lane = 0;
   uint32 dq0_ddr_phy_base;   // DDR PHY DQ0 base address

   dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
#if DSF_RCW_TRAINING_LOG
 //ddr_printf (DDR_NORMAL,"SET_RCW_DELAY: delay = %d, coarse_fine = %d\n",rcw_delay, coarse_fine);
#endif
   for (byte_lane = 0; byte_lane < dq; byte_lane++) {

      if (enable[byte_lane])
      DDR_PHY_hal_cfg_cdc_slave_rcw(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)  ,
                           rcw_delay, coarse_fine, HP_MODE, cs);
   }
}

//-------------------------------------------------------------------
// READ RCW STATUS
//-------------------------------------------------------------------
void  read_rcw_status (uint8 *byte_one_cnt, uint8 *byte_zero_cnt, PHY_BUS dq, uint8 ch)
{

   uint8 byte_indx = 0;
   uint8 pass[NUM_DQ_PCH] = {0,0,0,0};
   uint32 dq0_ddr_phy_base;   // DDR PHY DQ0 base address

   dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;

 for (byte_indx =0; byte_indx < dq; byte_indx++) {

      DDR_PHY_rd_mon_status(dq0_ddr_phy_base + (byte_indx * DDR_PHY_OFFSET)  ,
                         &pass[byte_indx]);
      byte_one_cnt[byte_indx] +=  pass[byte_indx];
      byte_zero_cnt[byte_indx] +=  (pass[byte_indx] == 1) ? 0 : 1;

   }
}

void DDRSS_bimc_rcw_start_delay_write_flash_params (DDR_STRUCT *ddr,
                                                    uint8 ch,
                                                    uint8 cs,
                                                    PHY_BUS dq,
                                                    training_params_t *training_params_ptr
                                                    )
{
//---------------------------------------------------------------------
// Write the FLASH_PARAMETERS data structure  by reading the registers
//---------------------------------------------------------------------
    uint8  byte_lane;                 // loop counter
    uint8  final_coarse_delay; // Final CDC coarse value value
    uint8  final_fine_delay;   // Final CDC fine delay value
    uint8  final_num_cycle;    // Final CDC fine delay value
    uint32 dq0_ddr_phy_base;   // DDR PHY DQ0 base address
    uint8  rcw_cal_idx;        // index to the rest of frequency points with ODT on
    uint32 tDQSCK_in_ps;
    uint32 tDQSCK_in_ps_adjust;
    uint32 rcw_training_period;
    uint32 rcw_cal_period;
    uint32 bimc_tDQSCK_in_100ps;
    double cycle_ratio; 
    //uint32 scale_freq;
    uint8  rcw_start_clk_idx;        


    
    training_data *training_data_ptr;
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
    
    rcw_training_period = (CONVERT_CYC_TO_PS / RCW_TRAINING_FREQ); //unit in ps
     
    // Set DDR PHY DQ0 Base
    dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
    
	
    // Get first rcw clk index in the clock plan
    for (rcw_start_clk_idx = 0; rcw_start_clk_idx < ddr->misc.ddr_num_clock_levels; rcw_start_clk_idx++)
    { 
    	//if ( F_RANGE_3 < ddr->misc.clock_plan[rcw_start_clk_idx].clk_freq_in_khz)              
	if (RCW_THRESHOLD_FREQ < ddr->misc.clock_plan[rcw_start_clk_idx].clk_freq_in_khz)
        break;            
    }


    for (byte_lane = 0; byte_lane < dq; byte_lane++) 
    {
        // Read the DQ PHY RCW registers
        final_coarse_delay = DDR_PHY_hal_sta_rcw_coarse(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),CS_INX(DDR_CS0));
        final_fine_delay   = DDR_PHY_hal_sta_rcw_fine(dq0_ddr_phy_base   + (byte_lane * DDR_PHY_OFFSET),CS_INX(DDR_CS0));
        final_num_cycle    = DDR_PHY_hal_sta_rcw_num_cycle(dq0_ddr_phy_base   + (byte_lane * DDR_PHY_OFFSET));
        //calculate tDQSCK value based on RCW training result
        //tDQSCK_in_ps = (((final_num_cycle-2)    * (rcw_training_period / 2)) + // We reduce RCW result by 1 cycle (-2 half cycles) to get tDQSCK
        tDQSCK_in_ps = (((final_num_cycle) * (rcw_training_period / 2)) +
                      // Since we perform RCW training with single ended DQS HPRX receiver which has less delay than MPRX,
                      // we need to add some delay for use with MPRX frequencies
                      ((final_coarse_delay) * (training_params_ptr->rcw.coarse_cdc_step)) +
                      (final_fine_delay   * (training_params_ptr->rcw.fine_cdc_step)));

        
	for (rcw_cal_idx = rcw_start_clk_idx; rcw_cal_idx < ddr->misc.ddr_num_clock_levels; rcw_cal_idx++) 
        //assuming RCW training index + 1 is the starting point of ODT on. 
        {
           tDQSCK_in_ps_adjust = tDQSCK_in_ps;
           
           //if(ddr->misc.clock_plan[rcw_cal_idx].clk_freq_in_khz > HIGHEST_MPRX_PRFS_FREQ)
           //{
             //  tDQSCK_in_ps_adjust -= (RCW_HPRX_MPRX_COARSE_CDC_DLY_DIFF * training_params_ptr->rcw.coarse_cdc_step); // For HPRX frequencies remove the delay that is added for MPRX frequencies
           //}
           
           //rcw_cal_period = CONVERT_CYC_TO_PS / ddr->misc.clock_plan[rcw_cal_idx+3].clk_freq_in_khz;
	   
	   //scale_freq = (RCW_SCALE_PRFS(rcw_cal_idx));
           //rcw_cal_period = CONVERT_CYC_TO_PS / scale_freq;
	   
	   rcw_cal_period = CONVERT_CYC_TO_PS / ddr->misc.clock_plan[rcw_cal_idx].clk_freq_in_khz;

           
            //tDQSCK_in_ps_adjust = (tDQSCK_in_ps_adjust / 100) *100; //convert to 100ps before ratio calculation.
            
           cycle_ratio = ((double) tDQSCK_in_ps_adjust) / rcw_cal_period;
        
         // BIMC rounds down tDQSCK to lower cycle value. If tDQSCK in ps is more than half period, then
         // add half period and 100ps to get a round up.
           if ((cycle_ratio - (tDQSCK_in_ps_adjust / rcw_cal_period)) > 0.5) 
              bimc_tDQSCK_in_100ps = ((tDQSCK_in_ps_adjust + (rcw_cal_period / 2) + 100) / 100);
           else 
              bimc_tDQSCK_in_100ps = (tDQSCK_in_ps_adjust / 100);
           
           //  Store register values into flash training data structure
            {
              training_data_ptr->results.rcw.bimc_tDQSCK[rcw_cal_idx][ch][cs][byte_lane] = bimc_tDQSCK_in_100ps;
            }
         //  training_data_ptr->results.rcw.bimc_tDQSCK[rcw_cal_idx][ch][cs][byte_lane] = 0x16;
#if DSF_RCW_TRAINING_LOG
         ddr_printf(DDR_NORMAL,"\n  PRFS = %d, CH = %d, cs = %d, BYTE = %d,RCW value in ps = %d, RCW value = %d\n", (rcw_cal_idx-3), ch, cs,byte_lane, (bimc_tDQSCK_in_100ps * 100), bimc_tDQSCK_in_100ps);
#endif

                  // ============================================================================================================================
                  // ==========================================             S P E C   C h e c k            ======================================
                  // ============================================================================================================================
                    //for(rank = 0; rank< NUM_CS; rank++)
                    // {

            if(SED_ENABLE){        
                        g_sed_struct_val.training = "RCW";
                        g_sed_struct_val.param_name = "TDQSCK";
                        g_sed_struct_val.param_steps = final_num_cycle;
                        g_sed_struct_val.param_value = ((bimc_tDQSCK_in_100ps)*100);
                        g_sed_struct_val.param_units = g_str_unit_ps;
                        g_sed_struct_val.vref_type = g_str_default;
                        g_sed_struct_val.vref_steps = DC;
                        g_sed_struct_val.vref_value = DC;
                        g_sed_struct_val.freq = ddr->misc.clock_plan[rcw_cal_idx].clk_freq_in_khz;
                        g_sed_struct_val.ch = ch;
                        g_sed_struct_val.cs = cs;
                        g_sed_struct_val.byte_lane = byte_lane;
						if (((((bimc_tDQSCK_in_100ps)*100) <= training_params_ptr->ddr_abort.min_tDQSCK) ||
                            (((bimc_tDQSCK_in_100ps)*100) >= training_params_ptr->ddr_abort.max_tDQSCK)))
                          {
                              g_abort_flag = 1;
                              training_params_ptr->small_eye_abort = 1;
                            }
						 if(((g_abort_flag)&&(training_params_ptr->ddr_abort.rcw_range_enable)) || (g_sed_flag))
						 {
                         DDRSS_SED_prints_struct();
                         }
                        //reset SED print struct
                        memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));
            }
        
        }
    }
}

#endif


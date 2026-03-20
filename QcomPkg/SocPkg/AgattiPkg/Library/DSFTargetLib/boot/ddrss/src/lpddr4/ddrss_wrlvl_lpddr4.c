/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr4/ddrss_wrlvl_lpddr4.c#5 $
$DateTime: 2021/02/08 01:47:41 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
07/09/14   jeasley      Added IO control.  Removed CA fine training.  
05/27/14   jeasley      Convert coarse and fine step variables to COARSE_STEP_IN_PS
                        and FINE_STEP_IN_PS
05/22/14   jeasley      Optimized calc routine
05/21/14   jeasley      Updated the convert routine to use half-cycle only
05/08/14   jeasley      Changed channel and cs to zero based.  Removed DRAM register access.
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

/***************************************************************************************************
   Description: The DDRSS Write Leveling Routine performs the LPDDR4 write leveling function.
   Write Leveling is used to determine the skew at the DRAM device between the CK and DQS strobe.
   The hardware does not support training for cs (rank) 1.  The rank 0 results are populated to 
   rank 1 after rank 0 is trained.   
 
***************************************************************************************************/
#include "ddrss.h"
#include "ddr_phy_seq_hwioreg_sdi.h"
#include <string.h>

void Training_DDRSS_WRLVL(DDR_STRUCT *ddr, 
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
	uint32  dq     = NUM_DQ_PCH;
    uint32  ca     = NUM_CA_PCH;
	uint8 freq_eq_max_training    = 0;
	extern uint8 WRLVL_Training_Switchboard[8][1];	
	
	
	prfs_index = WRLVL_PRFS_INDEX;
	freq = WRLVL_TRAINING_FREQ;

	
	freq_eq_max_training		  = WRLVL_Training_Switchboard[prfs_index][_WRLVL_CF];
	
	// Switch to WRLVL training frequency
	ddr_external_set_clk_speed (WRLVL_TRAINING_FREQ);
	  
		if (freq_eq_max_training)
		{

			ddr_printf(DDR_NORMAL, "\nSTART: WRLVL training.  \n");
		
			for (ch = 0; ch < NUM_CH; ch++)
				{
				  if ((channel >> ch) & 0x1)
				  { 		  
					  for (cs = 0; cs < NUM_CS; cs++)
					  {
						  if ((chip_select >> cs) & 0x1)
						  {
							  DDRSS_wrlvl (ddr, 
										   ch, 
										   cs, 
										   (PHY_BUS) dq,
										   (PHY_BUS) ca,
										   freq, 
										   prfs_index, 
										   training_params_ptr);
						  }
					  }  //End of cs loop
				  }
				} //End of ch loop
			
			ddr_printf(DDR_NORMAL, "\nEND: WRLVL training.  \n");

		}

}

void DDRSS_wrlvl( DDR_STRUCT *ddr, 
                  uint8 ch, 
                  uint8 cs, 
                  PHY_BUS dq,
                  PHY_BUS ca,
                  uint32 clk_freq_khz, 
                  uint32 prfs_index,
                  training_params_t *training_params_ptr)
{  
	uint32  MR2_wrlvl_opcode    = 0;
    uint8   RL_WL_idx  = 0;

	//ddr_printf(DDR_NORMAL, "START: WRLVL training.  \n");
        
    RL_WL_idx  = BIMC_RL_WL_Freq_Index (ddr, clk_freq_khz);

  // Enable write leveling in the DRAM using MR2 write
	MR2_wrlvl_opcode = ((1 << 7) | ddr->extended_cdt_runtime.dram_latency[RL_WL_idx].MR2);


  //-------------------------------------------------------------------------------------
  // Check for CLK->DQS negative skew and update CA PHY WRLVL CDCs
  //-------------------------------------------------------------------------------------
  BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_2, MR2_wrlvl_opcode);
 
  DDRSS_wrlvl_ca(ddr,ch,cs,ca,dq,clk_freq_khz,training_params_ptr, prfs_index);

  BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_2, (ddr->extended_cdt_runtime.dram_latency[RL_WL_idx].MR2));


  //-------------------------------------------------------------------------------------
  // Loop and repeat the Write Leveling procedure until all DQ PHYs are done or error
  //-------------------------------------------------------------------------------------
  BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_2, MR2_wrlvl_opcode);

  DDRSS_wrlvl_dqs(ddr,ch,cs,dq,clk_freq_khz,training_params_ptr,prfs_index);
  
  BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_2, (ddr->extended_cdt_runtime.dram_latency[RL_WL_idx].MR2));

	
	//ddr_printf(DDR_NORMAL, "END: WRLVL training.  \n");
} // DDR_PHY_wrlvl


void DDRSS_wrlvl_ca(DDR_STRUCT *ddr,uint8 ch, uint8 cs, PHY_BUS ca, PHY_BUS dq, uint32 clk_freq_khz, training_params_t *training_params_ptr, uint32 wrlvl_clk_freq_idx )
{
  //-------------------------------------------------------------------------------------
  // Check for DQS->CLK skew. If the CLK is early, add delay to the CA PHY WRLVL CDC
  // There are two DQ PHYs for each CA PHY.  Both DQ PHYs for each CA PHY must start with
  // a zero (fail) Write Level value.  
  //-------------------------------------------------------------------------------------

  uint8  wrlvl_ca_done                 = 0;  // CA wrlvl routine status
  uint8  bisc_status                   = 0;  // Device WRLVL result
  uint8  feedback_percent              = 0;  // Local feedback percent
  uint8  ca_lane                       = 0;  // CA Loop counter
  uint8  loopcnt                       = 0;  // CA Loop counter
  uint8  byte_lane                     = 0;  // DQ Loop counter
  uint8  done                          = 0;  // Loop done counter
  uint8  wrlvl_max_coarse_cdc          = 0;  // Coarse CDC Saturation Value
  uint8  wrlvl_max_loopcnt             = 0;  // Coarse CDC Saturation Value
//  uint8  wrlvl_feedback_percent        = 0;  // Coarse CDC Saturation Value

  uint8     byte_one_cnt[NUM_DQ_PCH]   = {0};
  uint8    byte_zero_cnt[NUM_DQ_PCH]   = {0};
  uint8     byte_ca_done[NUM_DQ_PCH]   = {0};   // CA status of the dq bytes
  uint8         ca_delay[NUM_CA_PCH]   = {0};   // CA Write level coarse delay
  uint8         ca_retmr[NUM_CA_PCH]   = {0};   // CA retmr value
  
  uint32 dq0_ddr_phy_base              = 0;     // DDR PHY DQ0 Base Address
  uint32 ca0_ddr_phy_base              = 0;     // DDR PHY CA0 Base Address
  
  uint8  cs0_delay                     = 0;     // Temporary storage of CS0 coarse delay
  uint32 index                         = 0;     // PRFS loop index
  uint8  prfs_retmr                    = 0;     // PRFS loop retimer value
  
  // Training data structure pointer
  training_data *training_data_ptr;
  training_data_ptr = (training_data *)(&ddr->flash_params.training_data);

  // Set DQ0 PHY BASE for the channel and cs
  dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
  ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
  
  // Set CDC Saturation Limits from the training params data structure
  wrlvl_max_coarse_cdc   = training_params_ptr->wrlvl.max_coarse_cdc;
  wrlvl_max_loopcnt      = training_params_ptr->wrlvl.max_loopcnt;
 
 // Enable software override to DQS/DQ pad OEs.
  for (byte_lane = 0; byte_lane < dq; byte_lane++) 
  {
    // Turn on continuous DDRCC clock (per byte lane to drive the DQS pulses)
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, DISABLE_PHY, 0);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, DISABLE_PHY_BYPASS, 1);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, TRAFFIC_CGC_EN, 1);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_TOP_CGC_CFG, BIST_TOP_CGC_EN, 1);     
    
    // Enable PAD SW override 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQS, 1);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQ, 0x3FF);

    // Disable PAD OE 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 0);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQ,  0);

    //select BIST in datapath
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, WR_DP_SRC_SEL ,  0x1);

    // Enable DQS PAD OE 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 1);

    // Enable DQ PAD IE
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, SW_PAD_ENABLE_IE_DQ, 0x3FF);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, SW_PAD_MODE_IE_DQ, 0x3FF);

    // Set SW Enable for DQS pulses
    HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_CTRL_0_CFG, 0x5);
    
    // Select CDC delay element for rank 1
    if (cs ==1)
    {
      HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCWRLVL_TOP_CFG, DLY_SEL, 0x1);
    }
  }

  // Initialize CA WRLVL CDC to zero delay
  for (ca_lane=0;ca_lane<ca;ca_lane++) {

    DDR_PHY_hal_cfg_cdc_slave_wrlvl(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),
                               0, 
                               1, // coarse
                               1, // hp_mode
                               cs);//cs

    DDR_PHY_hal_cfg_cdc_slave_wrlvl(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),
                               0, 
                               0, // fine
                               1, // hp_mode
                               cs);//cs

    DDR_PHY_hal_cfg_wrlvl_retmr(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),
                                cs, // cs
                                0);// retmr
  }

  // Loop until all DQs are done or error
  while (wrlvl_ca_done < dq) 
  {
    // Read the bisc_status (Write Level result) from each DQ PHY pair
    for (byte_lane=0;byte_lane<dq;byte_lane++) {

      // Map the CA -> DQ.
      // Map the DQ to the CA CDC delays for 8996
      if ((byte_lane == 0) || (byte_lane == 1)) {
        ca_lane = 0;
      }
      else {
        ca_lane = 1;
      }

      if (ca_delay[ca_lane] >= wrlvl_max_coarse_cdc) {
        byte_ca_done[byte_lane] = 1;
      }
      else {
        if (byte_ca_done[byte_lane] == 0) {

          byte_one_cnt[byte_lane]  = 0;
          byte_zero_cnt[byte_lane] = 0;

          for (loopcnt = wrlvl_max_loopcnt;loopcnt > 0;loopcnt-- ) {

            // Send two DQS pulses to all DQ PHYs
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_TRIGGER_CFG, 0x0);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_TRIGGER_CFG, 0x1);     
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_TRIGGER_CFG, 0x0);     

            bisc_status =  DDR_PHY_hal_sta_wrlvl_training(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET));
  
            // Collapse the status to a single bit
            bisc_status = ((bisc_status >> 7) & 0x00000001); //updated since bit0 is DBI

            //  Check the bisc status and increment the one or zero count
            if (bisc_status == 1) {
               byte_one_cnt[byte_lane]++;
            } else {
               byte_zero_cnt[byte_lane]++;
            }
          }

          // Calculate the threshold in percent for Write Level pass (histogram)
          if ((byte_one_cnt[byte_lane] + byte_zero_cnt[byte_lane]) != 0) {
            feedback_percent =  ((byte_one_cnt[byte_lane] * 100) / (byte_one_cnt[byte_lane] + byte_zero_cnt[byte_lane]));
          }
          else {
            feedback_percent = 0;
          }

          // Check bisc status.  If equal to one (pass), increment the CA WRLVL delay (CA CLK and Data)
          if (feedback_percent != 0) {
            ca_delay[ca_lane]++;
  
            DDR_PHY_hal_cfg_cdc_slave_wrlvl(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),
                                           ca_delay[ca_lane], 
                                           1, // coarse
                                           1, // hp_mode
                                           0 );

            
            ca_retmr[ca_lane] = DDRSS_CDC_Retimer_Value(0, 0, ca_delay[ca_lane], 0, clk_freq_khz);
            
            DDR_PHY_hal_cfg_wrlvl_retmr(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),
                                        0,
                                        ca_retmr[ca_lane]);
          }
          else {
           byte_ca_done[byte_lane] = 1;
          }

        } // if byte_ca_done
      } // else byte_ca_done
    } // for byte_lane

    // Aggregate all of the byte status to determine the ca done state
    wrlvl_ca_done = 0;
    for (done = 0; done < dq; done++) {
      wrlvl_ca_done = wrlvl_ca_done + byte_ca_done[done];
    }
      
  } // while wrlvl_ca_done

  // De activate WRLVL test modes 
  for (byte_lane = 0; byte_lane < dq; byte_lane++) 
  {
    // Disable PAD OE 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 0);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQ, 0);

    //De-select BIST in datapath
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, WR_DP_SRC_SEL, 0x0);

    // Disable DQS PAD OE 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 0);

    // Disable DQ PAD IE
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, SW_PAD_ENABLE_IE_DQ, 0);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, SW_PAD_MODE_IE_DQ, 0);  

    // Disble WRLVL pulse control
    HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_CTRL_0_CFG, 0x0);

    // Disable PAD SW override 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQS, 0);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQ, 0);

    // Turn off continuous DDRCC clock (per byte lane)
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, DISABLE_PHY, 0);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, DISABLE_PHY_BYPASS, 0);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, TRAFFIC_CGC_EN, 0);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_TOP_CGC_CFG, BIST_TOP_CGC_EN, 0);     
    
    // De-select rank 1 delay element
    if (cs ==1)
    {
        HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCWRLVL_TOP_CFG, DLY_SEL, 0x0);
    } 
  }

  for (ca_lane=0;ca_lane<ca;ca_lane++) 
  {
    if (cs == 1)
    {
      // Pick the largest CA delay across both ranks
      cs0_delay = training_data_ptr->results.wrlvl.ca_coarse_dqs_delay[wrlvl_clk_freq_idx][ch][0][ca_lane];
      
      // Check if CS1 coarse delay is less than CS0 coarse delay
      if (ca_delay[ca_lane] < cs0_delay)
      {
        // Use CS0 values
        ca_delay[ca_lane] = cs0_delay;
        ca_retmr[ca_lane] = training_data_ptr->results.wrlvl.ca_dqs_retmr[wrlvl_clk_freq_idx][ch][0][ca_lane];
      }
    }
    
    DDR_PHY_hal_cfg_cdc_slave_wrlvl(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),
                               ca_delay[ca_lane], 
                               1, // coarse
                               1, // hp_mode
                               0);//cs

    DDR_PHY_hal_cfg_wrlvl_retmr(ca0_ddr_phy_base + (ca_lane * DDR_PHY_OFFSET),
                                0, // cs
                                ca_retmr[ca_lane]);// retmr
    
#if DSF_WRLVL_TRAINING_LOG    
    ddr_printf(DDR_NORMAL,"    \n WRLVL ch %d rank %d CA %d coarse = %d",ch, cs, ca_lane, ca_delay[ca_lane]);
#endif
    if((ca_delay[ca_lane] >= wrlvl_max_coarse_cdc) || (ca_delay[ca_lane] >= (wrlvl_max_coarse_cdc-1)))
        {
            ddr_printf (DDR_NORMAL, "\nDDR ABORT: WRLVL CA CDC SATURATED\n ");
            ddr_abort();
        }
    
    // Write the EXT registers including and above the trained frequency
    for (index = wrlvl_clk_freq_idx; index <= HIGHEST_WRLVL_COPY_PRFS; index++)
    {
      // Obtain retimer setting for highest frequency from clock plan in PRFS band
      prfs_retmr = DDRSS_CDC_Retimer_Value(0, 0, ca_delay[ca_lane], 0, DDRSS_Get_Highest_Freq_In_PRFS_Band(ddr, index));
      
      // Save training result
      training_data_ptr->results.wrlvl.ca_dqs_retmr[index][ch][0][ca_lane]        = prfs_retmr;
      training_data_ptr->results.wrlvl.ca_coarse_dqs_delay[index][ch][0][ca_lane] = ca_delay[ca_lane];
      
      // Write the EXT DCC register 
      DDR_PHY_hal_cfg_cdcext_wrlvl_update(ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET),
                                          index, 
                                          0, //cs
                                          0, //fine
                                          ca_delay[ca_lane]); //coarse
                                        
      DDR_PHY_hal_cfg_wrlvlext_ctl_update(ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET), 
                                          index, 
                                          0, 
                                          prfs_retmr);
    }
  }
  
#if DSF_WRLVL_TRAINING_LOG      
  ddr_printf(DDR_NORMAL,"\n");
#endif

}// DDRSS_wrlvl_ca


void DDRSS_wrlvl_dqs(DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint32 clk_freq_khz, training_params_t *training_params_ptr, uint32 wrlvl_clk_freq_idx)
{
  //-----------------------------------------------------------------------------
  //  For the selected frequency, measure dqs->clk delay (wrlvl_max_loopcnt) 
  //  times for each wrlvl delay value. if the one count
  //  is greater than the zero count, the wrlvl training is finished.
  //  If not, the coarse CDC register is incremented. When the coarse CDC passes, 
  //  it is decremented and the loop repeats and increments the fine CDC delay.
  //  This loop is kept continued until either the one count is bigger than the
  //  zero count or when the wrlvl delay value reaches its maximum limit (MAX_CDC).
  //--------------------------------------------------------------------------------------

  // Local Variables
  uint8  byte_lane                           = 0;     // byte_lane loop counter
  uint8  ca_lane                       = 0;  // CA Loop counter
  uint8  done                         = 0;     // done loop counter
  uint8  loopcnt                      = 0;     // number of byte_lane measurements
  uint8  feedback_percent             = 50;    // Percent of feedback ones in sample
  uint8  wrlvl_dqs_done               = 0;     // Status of the wrlvl routine
  uint8  bisc_status                  = 0;     // Status of the wrlvl result

  uint16     byte_one_cnt[NUM_DQ_PCH] = {0};   // Count of 1 in dq0 measurement
  uint16    byte_zero_cnt[NUM_DQ_PCH] = {0};   // Count of 0 in dq0 measurement
  uint8  fine_dqs_started[NUM_DQ_PCH] = {0};   // Status of the dq bytes
  uint8     byte_dqs_done[NUM_DQ_PCH] = {0};   // Status of the dq bytes
  uint8    fine_dqs_delay[NUM_DQ_PCH] = {0};   // Write Level fine delay
  uint8  coarse_dqs_delay[NUM_DQ_PCH] = {0};   // Write level coarse delay
  uint8   coarse_dqs_done[NUM_DQ_PCH] = {0};   // Write level coarse delay status
  uint8         dqs_retmr[NUM_DQ_PCH] = {0};   // Local dqs re-timer variable
  
  uint8  wrlvl_max_loopcnt            = 0;     // Maximum measurement loop count
  uint8  wrlvl_max_coarse_cdc         = 0;     // Coarse CDC saturation limit
  uint8  wrlvl_max_fine_cdc           = 0;     // Fine CDC saturation limit
  uint8  wrlvl_feedback_percent       = 0;     // Feedback histogram pass percent
  uint32 dq0_ddr_phy_base             = 0;     // DDR PHY DQ0 base address
  uint32 ca0_ddr_phy_base			  = 0;
  uint8  wrlvl_coarse_cdc_step        = 0;     // Coarse CDC step
  uint8  wrlvl_fine_cdc_step          = 0;     // Fine CDC step
  uint32 index                        = 0;     // PRFS loop index
  uint8  prfs_retmr                   = 0;     // PRFS loop retimer value
  
  // Training data structure pointer
  training_data *training_data_ptr;
  training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
  
  // Set DQ0 PHY BASE for the channel and cs
  dq0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
  ca0_ddr_phy_base  = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;

  wrlvl_max_loopcnt      = training_params_ptr->wrlvl.max_loopcnt;
  wrlvl_max_coarse_cdc   = training_params_ptr->wrlvl.max_coarse_cdc;
  wrlvl_max_fine_cdc     = training_params_ptr->wrlvl.max_fine_cdc;
  wrlvl_feedback_percent = training_params_ptr->wrlvl.feedback_percent;
  wrlvl_coarse_cdc_step  = training_params_ptr->wrlvl.coarse_cdc_step;
  wrlvl_fine_cdc_step    = training_params_ptr->wrlvl.fine_cdc_step;
  
    uint8  coarse_delay_ca[NUM_CA_PCH] = {0};
    uint8  coarse_ca_dly_fine_steps[NUM_CA_PCH] = {0};
    uint8  coarse_dqs_dly_fine_steps[NUM_DQ_PCH] = {0};
    int  wrlvl_ck_dqs_delta          = 0;
    int  wrlvl_ck_dqs_delta_ps       = 0;
    //uint8 ca_delay[NUM_CA_PCH]          = {0};   // CA Write level coarse delay
	//uint16 combo_dq_nodbi_dqs                    = 0;
	uint8  ca                           = 0;  // CA Loop counter
 // Enable software override to DQS/DQ pad OEs.
  for (byte_lane = 0; byte_lane < dq; byte_lane++) 
  {
    // Turn on continuous DDRCC clock (per byte lane)
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, DISABLE_PHY, 0);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, DISABLE_PHY_BYPASS, 1);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, TRAFFIC_CGC_EN, 1);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_TOP_CGC_CFG, BIST_TOP_CGC_EN, 1);     
       
      
    // Enable PAD SW override 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQS, 1);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQ, 0x3FF);

    // Disable PAD OE 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 0);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQ, 0);

    //select BIST in datapath
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, WR_DP_SRC_SEL, 0x1);

    // Enable DQS PAD OE 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 1);

    // Enable DQ PAD IE
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, SW_PAD_ENABLE_IE_DQ, 0x3FF);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, SW_PAD_MODE_IE_DQ, 0x3FF);

    // Set SW Enable for DQS pulses
    HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_CTRL_0_CFG, 0x5);
    
    if (cs ==1)
    {
        HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCWRLVL_TOP_CFG, DLY_SEL, 0x1);
    } 
  }

  // Loop through each DQ until Done or Error
  while (wrlvl_dqs_done < dq) 
  {
         
    // Setup all of the DQ PHYs
    for (byte_lane = 0; byte_lane < dq; byte_lane++) {

      // Update WRLVL CDC
      if (byte_dqs_done[byte_lane] == 0) 
      {
        if (fine_dqs_started[byte_lane]) {
          DDR_PHY_hal_cfg_cdc_slave_wrlvl(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),
                                          fine_dqs_delay[byte_lane], 
                                          0, // fine 
                                          1, // hp_mode
                                          cs );
        }
        else {
          DDR_PHY_hal_cfg_cdc_slave_wrlvl(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),
                                        coarse_dqs_delay[byte_lane], 
                                        1, // coarse 
                                        1, // hp_mode
                                        cs );
        }

        dqs_retmr[byte_lane] = DDRSS_CDC_Retimer_Value(0, 0, coarse_dqs_delay[byte_lane], fine_dqs_delay[byte_lane], clk_freq_khz);

        DDR_PHY_hal_cfg_wrlvl_retmr(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),
                                    cs,
                                    dqs_retmr[byte_lane]);
      }

      //  Repeat the WRLVL test for max_loopcount to make a 1 dimensional histogram
      for (loopcnt = wrlvl_max_loopcnt;loopcnt > 0;loopcnt-- ) 
      {
        // Update the status of bytes that are not done
        if (byte_dqs_done[byte_lane] == 0) {

          // Send a Write Level DQS pulse to all PHYs
          HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_TRIGGER_CFG, 0x0);
          HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_TRIGGER_CFG, 0x1);          
          HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_TRIGGER_CFG, 0x0);          

          bisc_status = DDR_PHY_hal_sta_wrlvl_training(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET));
        
          // Collapse the status to a single bit
            bisc_status = ((bisc_status >> 7) & 0x00000001); //updated since bit0 is DBI

          //  Check the bisc status and increment the one or zero count
          if (bisc_status == 1) {
             byte_one_cnt[byte_lane]++;
          } else {
             byte_zero_cnt[byte_lane]++;
          }

        } // if (!byte_dqs_done
      } // for (loopcnt
    } //  End of loop for a given wrlvl delay value

    
    //=========================================================================
    // Process the Write Level Loop Result
    //=========================================================================
    for (byte_lane = 0; byte_lane < dq; byte_lane++) 
    {
      //-------------------------------------------------------------------------
      // Write Level Result Process Flow Control
      //-------------------------------------------------------------------------

      // Process the DQ if it is not done
      if (byte_dqs_done[byte_lane] == 0) 
      {
      // Calculate the threshold in percent for Write Level pass (histogram)
        if ((byte_one_cnt[byte_lane] + byte_zero_cnt[byte_lane]) != 0) {
          feedback_percent =  ((byte_one_cnt[byte_lane] * 100) / (byte_one_cnt[byte_lane] + byte_zero_cnt[byte_lane]));
        }
        else {
          feedback_percent = 0;
        }
  
        // Generate an Error and terminate if CDC overflows
        if ((coarse_dqs_delay[byte_lane] >= (wrlvl_max_coarse_cdc - 1)) && (fine_dqs_delay[byte_lane] >= wrlvl_max_fine_cdc)) {
          byte_dqs_done[byte_lane]   = 1;
        }
        // Coarse completed and the fine one count is greater than the zero count: wrlvl is complete
        else if ((coarse_dqs_done[byte_lane] == 1) && (fine_dqs_started[byte_lane] == 1) && 
                 (feedback_percent >= wrlvl_feedback_percent)) {
          byte_dqs_done[byte_lane] = 1;
        }
        // Course is complete and fine has not started : subtract one from coarse and start fine
        else if ((fine_dqs_started[byte_lane] == 0) && 
                 ((feedback_percent >= wrlvl_feedback_percent) || (coarse_dqs_delay[byte_lane] == wrlvl_max_coarse_cdc))) {
          coarse_dqs_done[byte_lane] = 1;
          fine_dqs_started[byte_lane] = 1;
          if (coarse_dqs_delay[byte_lane] != 0) {
            coarse_dqs_delay[byte_lane] -= wrlvl_coarse_cdc_step;

            // Update decremented coarse CDC
            DDR_PHY_hal_cfg_cdc_slave_wrlvl(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),
                                          coarse_dqs_delay[byte_lane], 
                                          1, // coarse 
                                          1, // hp_mode
                                          cs );
          }
        }
        // Coarse is complete and the one count is NOT greater than the zero count : increment fine
        else if ((coarse_dqs_done[byte_lane] == 1) && 
                 (feedback_percent < wrlvl_feedback_percent)) {
          fine_dqs_delay[byte_lane] += wrlvl_fine_cdc_step;
        }
        else {
        // Increment coarse delay 
          coarse_dqs_delay[byte_lane] += wrlvl_coarse_cdc_step;
        } 


      }// if !byte_dqs_done

      // Reset byte counters for the next iteration
      byte_one_cnt[byte_lane]  = 0;
      byte_zero_cnt[byte_lane] = 0;

    } // for (byte_lane

    // Aggregate all of the byte status to determine the done state
    wrlvl_dqs_done = 0;
    for (done = 0; done < dq; done++) {
      wrlvl_dqs_done = wrlvl_dqs_done + byte_dqs_done[done];
    }

  } // while (wrlvl_dqs_done<)

  for (byte_lane = 0; byte_lane < dq; byte_lane++) {
    // Write the trained WRLVL values 
    DDR_PHY_hal_cfg_cdc_slave_wrlvl(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),
                                    fine_dqs_delay[byte_lane], 
                                    0, // fine 
                                    1, // hp_mode
                                    cs );

    DDR_PHY_hal_cfg_cdc_slave_wrlvl(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),
                                    coarse_dqs_delay[byte_lane], 
                                    1, // coarse 
                                    1, // hp_mode
                                    cs );
                                    
    DDR_PHY_hal_cfg_wrlvl_retmr(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),
                                    cs,
                                    dqs_retmr[byte_lane]);
    
    // Write the EXT registers including and above the trained frequency
    for (index = wrlvl_clk_freq_idx; index <= HIGHEST_WRLVL_COPY_PRFS; index++)
    {
      // Obtain retimer setting for highest frequency from clock plan in PRFS band
      prfs_retmr = DDRSS_CDC_Retimer_Value(0, 0, coarse_dqs_delay[byte_lane], fine_dqs_delay[byte_lane], DDRSS_Get_Highest_Freq_In_PRFS_Band(ddr, index));
      
      // Save training result
      training_data_ptr->results.wrlvl.dq_dqs_retmr[index][ch][cs][byte_lane]        = prfs_retmr;
      training_data_ptr->results.wrlvl.dq_coarse_dqs_delay[index][ch][cs][byte_lane] = coarse_dqs_delay[byte_lane];
      training_data_ptr->results.wrlvl.dq_fine_dqs_delay[index][ch][cs][byte_lane]   = fine_dqs_delay[byte_lane];
      
      // Write the EXT DCC register
      DDR_PHY_hal_cfg_cdcext_wrlvl_update(dq0_ddr_phy_base  + (byte_lane * DDR_PHY_OFFSET),
                                          index,
                                          cs,
                                          fine_dqs_delay[byte_lane],
                                          coarse_dqs_delay[byte_lane]);
                                          
      DDR_PHY_hal_cfg_wrlvlext_ctl_update(dq0_ddr_phy_base  + (byte_lane * DDR_PHY_OFFSET),
                                          index,
                                          cs,
                                          prfs_retmr);
    }
	
	// ============================================================================================================================
// ==========================================             S P E C   C h e c k            ======================================
// ============================================================================================================================
    if(SED_ENABLE){
     
          ((0 == byte_lane) || (1 == byte_lane)) ? (ca_lane = 0) : (ca_lane = 1);
          
          if(cs ==0)
          {
              coarse_delay_ca[ca] = HWIO_INXF (ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCWRLVL_CTL_CFG, HP_COARSE_DELAY_RANK_0);
          }
          else
          {
              coarse_delay_ca[ca] = HWIO_INXF (ca0_ddr_phy_base  + (ca_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCWRLVL_CTL_CFG, HP_COARSE_DELAY_RANK_1);
          }            
          coarse_ca_dly_fine_steps[ca] = coarse_delay_ca[ca]* FINE_STEPS_PER_COARSE;
          coarse_dqs_dly_fine_steps[byte_lane] = coarse_dqs_delay[byte_lane]* FINE_STEPS_PER_COARSE;

          wrlvl_ck_dqs_delta = (coarse_ca_dly_fine_steps[ca]) - (coarse_dqs_dly_fine_steps[byte_lane]  + fine_dqs_delay[byte_lane]);
          wrlvl_ck_dqs_delta_ps = ((coarse_delay_ca[ca] * COARSE_STEP_IN_PS) -((coarse_dqs_delay[byte_lane] * COARSE_STEP_IN_PS)+(fine_dqs_delay[byte_lane] * FINE_STEP_IN_PS)));

          g_sed_struct_val.training = "WRLVL";
          g_sed_struct_val.param_name = "WRLVL_CK_DQS_DELTA";
          g_sed_struct_val.param_steps = wrlvl_ck_dqs_delta;
          g_sed_struct_val.param_value = wrlvl_ck_dqs_delta_ps;
          g_sed_struct_val.param_units = g_str_unit_ps;
          g_sed_struct_val.vref_type = g_str_default;
          g_sed_struct_val.vref_steps = DC;
          g_sed_struct_val.vref_value = DC;
          g_sed_struct_val.freq = clk_freq_khz;
          g_sed_struct_val.ch = ch;
          g_sed_struct_val.cs = cs;
          g_sed_struct_val.byte_lane = byte_lane;
          if((coarse_dqs_delay[byte_lane] >=  wrlvl_max_coarse_cdc) || (coarse_dqs_delay[byte_lane] >= (wrlvl_max_coarse_cdc-1)))
          {  
              g_abort_flag = 1;
              training_params_ptr->small_eye_abort = 1;                        
          }
          if ((((g_abort_flag)&& (training_params_ptr->ddr_abort.wrlvl_delta_enable)) || 
          (g_sed_flag)))// &&
          //(prfs_index == MAX_TRAINING_FREQ_INDEX))
          {
              DDRSS_SED_prints_struct();
          }
          //reset SED print struct
          memset(&g_sed_struct_val,0,sizeof(sed_print_struct_t));

      }
	// ============================================================================================================================
	// ==========================================         S P E C   C h e c k  E n d      =========================================
	// ============================================================================================================================
	

    // Disable PAD OE 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQS, 0);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_OE_CFG, SW_PAD_ENABLE_OE_DQ, 0);

    //De-select BIST in datapath
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, WR_DP_SRC_SEL, 0x0);

    // Disable DQ PAD IE
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, SW_PAD_ENABLE_IE_DQ, 0);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_IE_CFG, SW_PAD_MODE_IE_DQ, 0);

    // Disble WRLVL pulse control
    HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_WRLVL_CTRL_0_CFG, 0x0);

    // Disable PAD SW override 
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQS, 0);
    HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMIO_PAD_MODE_CFG, SW_PAD_MODE_DQ, 0);

    // Turn off continuous DDRCC clock (per byte lane)
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, DISABLE_PHY, 0); 
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, DISABLE_PHY_BYPASS, 0);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMHUB_TOP_0_CFG, TRAFFIC_CGC_EN, 0);
    HWIO_OUTXF(dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_BIST_TOP_CGC_CFG, BIST_TOP_CGC_EN, 0); 
    
#if DSF_WRLVL_TRAINING_LOG    
    ddr_printf(DDR_NORMAL,"   \n WRLVL ch %d rank %d DQ %d coarse = %d  fine = %d  Total = %d",
								ch,
								cs,
								byte_lane,
								coarse_dqs_delay[byte_lane],fine_dqs_delay[byte_lane],
								(coarse_dqs_delay[byte_lane] * COARSE_STEP_IN_PS) + (fine_dqs_delay[byte_lane] * FINE_STEP_IN_PS));
    ddr_printf(DDR_NORMAL,"\n");
#endif    
    
    if (cs ==1)
    {
        HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCWRLVL_TOP_CFG, DLY_SEL, 0x0);
    } 
  } // for (byte_lane)
} // DDRSS_wrlvl_dqs

// EOF

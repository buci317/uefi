//===========================================================================
//  Copyright (c) 2016 QUALCOMM Technologies Incorporated.  All Rights Reserved.  
//  QUALCOMM Proprietary and Confidential. 
//===========================================================================
////////////////////////////////////////////////////////////////////////////////////////////////

#include "ddr_phy.h"
#include "ddrss.h"

#define WRLVL_DCC 0
#define T90_DCC   1
#define TMIN_DCC  1
#define CM_DCC    0
#define IO_DCC    1

uint32 DDR_PHY_rtn_training_dcc_wrlvl(DDR_STRUCT *ddr, uint32 _inst_, uint8 pll)
{
        uint32 wrlvl_stat = 0;

        /// Start WRLVL DCC training
        
        // Open the DCC WRLVL Latch to set the start adjustment to zero
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_3_CFG, CM_DCC_CTLR_WRLVL_CDC_LATCH_EN, 1); 
        
        // Set the DCC direction
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_1_CFG, CM_DIRECTION, 1); 

        // Select the WRLVL DCC adjust (0) to connect to the DCC monitor  
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CMCDCWR_TOP_CFG, DCC_MON_SRC_SEL, 0); 

        // Set CM Mode=1 to select the FSM 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_MODE, 1 ); 

        // Start the DCC FSM 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_CNTRL_START, 1);

        // Poll the DCC Done Status 
        while (!HWIO_INXF (_inst_,DDR_PHY_DDRPHY_DCC_STATUS_0_STA , CM_DCC_DONE));

        // Read the WRLVL adjustment value
        wrlvl_stat = HWIO_INXF (_inst_, DDR_PHY_DDRPHY_DCC_STATUS_4_STA, CM_DCC_DQS_ADJ_STATUS);
        // Stop DCC FSM and return the FSM to the reset state
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_CNTRL_START, 0);
      // Set CM Mode=0 to select the CSR 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_MODE, 0 ); // default = 1        
        // Write the DCC WRLVL adjustment value into the DCC WRLVL CSR 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_MAN_ADJ, wrlvl_stat);
        
        // Close the DCC WRLVL Latch enable to hold the DCC trained value
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_3_CFG, CM_DCC_CTLR_WRLVL_CDC_LATCH_EN, 0);
        




        return (wrlvl_stat);
}

uint32 DDR_PHY_rtn_training_dcc_t90(DDR_STRUCT *ddr, uint32 _inst_)
{
        uint32 t90_stat;
        
        // Open the latch enable to close the DCC training loop
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_3_CFG, CM_DCC_CTLR_WR_CDC_LATCH_EN, 1); // default = 0

        // Set the DCC direction
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_1_CFG, CM_DIRECTION, 1); // default = 0

        // Select the T90 DCC to connect to the monitor  
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CMCDCWR_TOP_CFG, DCC_MON_SRC_SEL, 1); // default = 0

        // Set CM Mode=1 to make FSM output available to T90
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_MODE, 1 ); // default = 1

        // Set SW_OVRD=0 to use FSM output for T90 adjustments
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_3_CFG, CM_ADJ_DQ_SW_OVRD, 0 );

        // Start the DCC FSM 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_CNTRL_START, 1);

        // Poll the DCC Done Status 
        while (!HWIO_INXF (_inst_,DDR_PHY_DDRPHY_DCC_STATUS_0_STA , CM_DCC_DONE));

        // Read the T90 adjustment value
        t90_stat = HWIO_INXF (_inst_, DDR_PHY_DDRPHY_DCC_STATUS_0_STA, CM_DCC_DQ_ADJ_STATUS);
        
        // Stop DCC FSM and return the FSM to the reset state
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_CNTRL_START, 0);

        // Set CM Mode=0
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_MODE, 0 ); // default = 1
        
        // Write the DCC T90 adjustment value into the DCC T90 CSR
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_3_CFG, CM_ADJ_DQ_SW_OVRD_VAL, t90_stat);

        // Set CM_ADJ_DWQ_SW_OVRD=1 to select the CSR 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_3_CFG, CM_ADJ_DQ_SW_OVRD, 1);  
             
        // Close the latch enable
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_3_CFG, CM_DCC_CTLR_WR_CDC_LATCH_EN, 0); 
		
		// Return the MON_SRC_SEL to 0 to match the save/restore state  
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CMCDCWR_TOP_CFG, DCC_MON_SRC_SEL, 0); 

        return (t90_stat);
}

uint32 DDR_PHY_rtn_training_dcc_tmin(DDR_STRUCT *ddr, uint32 _inst_)
{
        uint32 tmin_stat;

			
		// 1. Open the latch to write to TMIN DCC Adjustor
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_8_CFG, WR90TMIN_DCC_LAT_EN, 1); 


		// Set the DCC direction
		HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_1_CFG, CM_DIRECTION, 1); // default = 0


		// 2. Set CM Mode=1 to select the FSM
   	   HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_MODE, 1 ); // default = 1


        // 3. Make S/W override 0
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_8_CFG, CM_WR90TMIN_DCA_SW_OVRD, 0);

        // 4. Drive TMIN clock to DCC monitor  
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CMCDCWR_TOP_CFG, DCC_MON_SRC_SEL, 0);

        // 5. Disable FPM mode 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, CM_DCC_ADJ_FPM_CNTL, 0 );    
      
        //6.  Start the DCC controller 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_CNTRL_START, 1);

        // Poll the Status register
        while (!HWIO_INXF (_inst_,DDR_PHY_DDRPHY_DCC_STATUS_0_STA , CM_DCC_DONE));
		
        // Read the Tmin adjustment value
        tmin_stat = HWIO_INXF (_inst_, DDR_PHY_DDRPHY_DCC_STATUS_10_STA, CM_WR90_TMINDCC_ADJ_STATUS);		


		// Stop DCC controller 
		HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_CNTRL_START, 0x0);


	     // 10. Set CM Mode=0
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_MODE, 0 ); // default = 1

		// 12. Write TMIN DCC adjustment into DDRPHY_CMCDCWR_CTL_CFG[WRCDC_TMIN_DCC]  active register		
		HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_8_CFG, CM_WR90TMIN_DCA_SW_OVRD_VAL, tmin_stat);

		
		// 13. Enable software override mode
		HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_8_CFG, CM_WR90TMIN_DCA_SW_OVRD, 0x1);
	

		// 14. Close latch
     	HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_8_CFG, WR90TMIN_DCC_LAT_EN, 0);

		
		return (tmin_stat);
}
uint32 DDR_PHY_rtn_training_dcc_io_dqs(DDR_STRUCT *ddr, uint32 _inst_)
{
        uint32 io_dqs_stat = 0;
        
        // Open the latch enable to close the DCC training loop
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, PAD_DCC_DQS_LAT_EN, 1); 
    //    HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, PAD_DCC_DQ_LAT_EN,  1); 

        // Set the DCC direction
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_1_CFG, IO_DIRECTION, 1); // default = 0

        // Set IO Mode=1 to select the FSM for training DQS
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, IO_MODE, 1 );

        // Start the DCC FSM 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, IO_CNTRL_START, 1); // default = 0

        /// poll staus of IO/Pad DCC training
        while (!HWIO_INXF (_inst_,DDR_PHY_DDRPHY_DCC_STATUS_0_STA , IO_DCC_DONE ));

        // Read the IO DQS adjustment
        io_dqs_stat = HWIO_INXF (_inst_, DDR_PHY_DDRPHY_DCC_STATUS_4_STA, IO_DCC_DQS_ADJ_STATUS);
		
        // Stop the DCC FSM 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, IO_CNTRL_START, 0);

        // Set IO Mode=0 to select the FPM when it is enabled
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, IO_MODE, 0 );  		
        
        // Write the DCC IO adjustment value into the DCC IO CSR 
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_1_CFG, IO_MAN_ADJ , io_dqs_stat);
        
        // Close the latch enable to close the DCC training loop
        HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, PAD_DCC_DQS_LAT_EN, 0); 

        return (io_dqs_stat);
}

//Histogram Based RD DQS DCD Calibration(Olympic)
void  DDR_PHY_hal_dqsdcc_read_CSR (uint32 _inst_, uint8 rank,  uint16 rd_dqs_adj, uint8 prfs_index)
{
  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL, 1);
  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN, 1);

  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL, 1);
  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN, 1);


    //rank sel   
  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_7_CFG, RDDQS_RANK_SEL_BYP, 1);
  if(rank == 0) HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_7_CFG, RDDQS_RANK_SEL, 0);
  else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_7_CFG, RDDQS_RANK_SEL, 1);
 
   //Program DCC values in Active registers
  if(rank == 0) HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG, RD_DQS_DCC_ADJ, rd_dqs_adj); //rank0
  else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CMCDCCT2RD_CTL_CFG, RD_DQS_DCC_ADJ_R1, rd_dqs_adj); //rank1

  //Disable FPM control 
  HWIO_OUTXF(_inst_,DDR_PHY_DDRPHY_DCC_TOP_7_CFG,RDDQS_DCC_ADJ_FPM_CNTL,0x1);

   // Open Latch
  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_7_CFG, RDDQS_DCC_LAT_EN, 1);

  //Copy to shadow registers below the current prfs  
  switch(prfs_index)
  {
	case 7:
	    if(rank == 0) HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_RD_7_CTL_CFG, RD_DQS_DCC_ADJ, rd_dqs_adj);
		else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_CT2RD_7_CTL_CFG, RD_DQS_DCC_ADJ_R1, rd_dqs_adj);
	  break;	
	case 6:   
		if(rank == 0) HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_RD_6_CTL_CFG, RD_DQS_DCC_ADJ, rd_dqs_adj);
		else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_CT2RD_6_CTL_CFG, RD_DQS_DCC_ADJ_R1, rd_dqs_adj);
		break;	
	case 5:     
     	if(rank == 0) HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_RD_5_CTL_CFG, RD_DQS_DCC_ADJ, rd_dqs_adj);	
		else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_CT2RD_5_CTL_CFG, RD_DQS_DCC_ADJ_R1, rd_dqs_adj);
		break;		
	case 4: 	
        if(rank == 0) HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_RD_4_CTL_CFG, RD_DQS_DCC_ADJ, rd_dqs_adj);
		else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_CT2RD_4_CTL_CFG, RD_DQS_DCC_ADJ_R1, rd_dqs_adj);
		break;		
    case 3:
        if(rank == 0) HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_RD_3_CTL_CFG, RD_DQS_DCC_ADJ, rd_dqs_adj);	  
		else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_CT2RD_3_CTL_CFG, RD_DQS_DCC_ADJ_R1, rd_dqs_adj);
     	break;	
    case 2:
	    if(rank == 0)HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_RD_2_CTL_CFG, RD_DQS_DCC_ADJ, rd_dqs_adj); 	  
		else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_CT2RD_2_CTL_CFG, RD_DQS_DCC_ADJ_R1, rd_dqs_adj);
		break;
	case 1:
	    if(rank == 0)HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_RD_1_CTL_CFG, RD_DQS_DCC_ADJ, rd_dqs_adj); 	  
		else HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_CDCEXT_CT2RD_1_CTL_CFG, RD_DQS_DCC_ADJ_R1, rd_dqs_adj);
		break;
  }

  // Disable  Latch
  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_7_CFG, RDDQS_DCC_LAT_EN, 0); 

  //Disable FPM control 
  //HWIO_OUTXF(_inst_,DDR_PHY_DDRPHY_DCC_TOP_7_CFG,RDDQS_DCC_ADJ_FPM_CNTL,0x0);


  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_7_CFG, RDDQS_RANK_SEL, 0);
    HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_7_CFG, RDDQS_RANK_SEL_BYP, 0);

  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL, 0); 
  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, IO_SW_OVRRD_UPDT_INT_CLK_CGC_EN, 0);

  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN_SEL, 0);
  HWIO_OUTXF (_inst_, DDR_PHY_DDRPHY_DCC_TOP_4_CFG, CM_SW_OVRRD_UPDT_INT_CLK_CGC_EN, 0);

}  


//uint32 DDR_PHY_trn_training_HW_read_dqsdcc(DDR_STRUCT *ddr, uint32 _inst_, uint8 ch, uint8 rank,  uint32 clk_freq_khz, uint8 prfs_index)
//{
//}
/*
-------------------------------------------------------------------------------
This API Programs the RD DQS DCC Adjuster CSR with delay value, 
starts the adjuster and polls for the DCC completion
----------------------------------------------------------------------------------
*/
void DDR_PHY_hal_cfg_rd_dqs_dcc_adj(uint32 _inst_,uint8 ch, uint8 cs, uint8 delay_indx)
{
    

      // Write the delay in the CSR
    HWIO_OUTXF(_inst_, DDR_PHY_DDRPHY_CMCDCRD_TOP_CFG, DCC_CTL,delay_indx); 

    BIMC_MR_Read (CH_1HOT(ch),CS_1HOT(cs),JEDEC_MR_18);
            // Issue the DCC adjuster start command 
    HWIO_OUTXF(_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_CNTRL_START, 0x1); 
           //Poll for status on DCC completion
    while ( 1)
    {
        BIMC_MR_Read (CH_1HOT(ch),CS_1HOT(cs),JEDEC_MR_18);
        if(HWIO_INXF(_inst_, DDR_PHY_DDRPHY_DCC_STATUS_0_STA, CM_DCC_DONE))
        {
            break;
        }
    }
           //Stop DCC adjuster
    HWIO_OUTXF(_inst_, DDR_PHY_DDRPHY_DCC_TOP_0_CFG, CM_CNTRL_START, 0x0);

}

/*void  DDR_PHY_hal_dqsdcc_read_CSR (uint32 _inst_, uint8 rank, uint16 dcc_adj)
{
    if(rank==0)    
    {
        HWIO_OUTXF(_inst_, DDR_PHY_DDRPHY_CMCDCRD_TOP_CFG  ,DCC_CTL  ,dcc_adj);
    }
    else
    {
        HWIO_OUTXF(_inst_, DDR_PHY_DDRPHY_CMCDCRD_TOP_1_CFG,DCC_CTL_R1,dcc_adj);
    }
}
*/


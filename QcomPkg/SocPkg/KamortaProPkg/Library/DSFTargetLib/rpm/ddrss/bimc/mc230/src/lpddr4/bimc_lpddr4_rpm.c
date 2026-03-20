/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/bimc/mc230/src/lpddr4/bimc_lpddr4_rpm.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/


#include "bimc_rpm.h"
#include "ddrss_rpm.h"

#if !defined(DSF_LPDDR3)

/*global variables for pasr entry exit count*/
uint32 pasr_entry_count = 0; 
uint32 pasr_exit_count = 0;

boolean BIMC_Are_Ranks_in_SelfRefresh(DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   //uint8  rank_ctrl      = 0;
   uint8  ch             = 0;
   uint32 reg_offset_dpe = 0;
   uint8  result         = 0;

   for (ch = 0; ch < NUM_CH; ch++)
   {
      reg_offset_dpe = REG_OFFSET_DPE(ch);

      if ((channel >> ch) & 0x1)
      {
        // Auto refresh and HW activity based self refresh
        if (chip_select & DDR_CS0) {
           result |= HWIO_INXF(reg_offset_dpe, DPE_DRAM_STATUS_0, RANK_0_SR);
    
        }
        if (chip_select & DDR_CS1) {
           result |= HWIO_INXF(reg_offset_dpe, DPE_DRAM_STATUS_0, RANK_1_SR);
        }

      }
   }	

   return ((result == 1) ? TRUE : FALSE);
   
/*   if (result == 1)
	   return TRUE;
   else
	   return FALSE;
   */
}


boolean BIMC_PASR (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select, uint8 pasr_entry)
{
	//uint8 chip_sel = 0;
	//uint32 bank_mask     = 0;
	uint32 segment_mask  = 0;
	//uint8 ch             = 0;
	uint8 cs             = 0;

	//chip_sel = (1 << (DDR_CHIPSELECT)chip_select);
	
	// Disable all periodic functions: auto refresh, hw self refresh, periodic ZQCAL, periodic SRR
	BIMC_All_Periodic_Ctrl (ddr, channel, chip_select, 0/*0 for disable*/);

	// check if any of the ranks are in self refresh
	// if any of the ranks are in self refresh, pasr cannot be performed.
	while (BIMC_Are_Ranks_in_SelfRefresh (channel, chip_select) == TRUE)
		{
		}


  	for (cs = 0; cs < NUM_CS; cs++)
  	{
      	  if ((chip_select >> cs) & 0x1)
      	  {
		
				if (pasr_entry)
				{
			      //bank_mask = ddr->misc.pasr_bank_msk;
			      segment_mask = ddr->misc.pasr_segment_msk[cs];
			      pasr_entry_count +=0x1;
			   		
			   	 if (((cs == 0) && ((ddr->ddr_size_info.ddr0_cs0_mb == 0xC00) || (ddr->ddr_size_info.ddr0_cs0_mb == 0x600) || (ddr->ddr_size_info.ddr0_cs0_mb == 0x300)))
			   	 	|| ((cs == 1) && ((ddr->ddr_size_info.ddr0_cs1_mb == 0xC00) || (ddr->ddr_size_info.ddr0_cs1_mb == 0x600) || (ddr->ddr_size_info.ddr0_cs1_mb == 0x300))))
				        {			
			          segment_mask = segment_mask & 0x3F; // for 6GB / 12GB /24 GB, bits 6 and 7 has to be 0
			        }
				
			      BIMC_MR_Write (channel, CS_1HOT(cs), JEDEC_MR_17, segment_mask ); // segment refresh	

			     // if (bank_mask != 0)
			     //   {
			     //      BIMC_MR_Write (channel, CS_1HOT(cs), JEDEC_MR_16, bank_mask ); // bank refresh 	  
			    //    }
				}
				else 
				{

				  //ddr->misc.pasr_bank_msk = bank_mask; // write it back to the structure		
				  pasr_exit_count += 0x1;
				  BIMC_MR_Write (channel, CS_1HOT(cs), JEDEC_MR_17, 0 ); // all segment refresh 


                  // clear the segment mask bit while exiting PASR
				  //ddr->misc.pasr_segment_msk[cs] = 0;

				 // if (bank_mask != 0)
			     //   {
			     //      BIMC_MR_Write (channel, CS_1HOT(cs), JEDEC_MR_16, 0 ); // bank refresh 	  
			     //   }
				}

		   }
    }

	// enable all periodic functions: auto refresh, hw self refresh, periodic ZQCAL, periodic SRR
	if(! pasr_entry)
	{
	   BIMC_All_Periodic_Ctrl (ddr, channel, chip_select, 1/*1 for enable*/);
	}
	
	return TRUE;
	
}

#endif

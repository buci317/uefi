/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/ddrss/src/common/ddrss.c#3 $
$DateTime: 2021/12/23 08:17:04 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "ddrss.h"
#include "dtts_load_ram.h"
#include "target_config.h"


/* Define a neat way to trigger a compile time error based on passed
 * expression evaluating being true or false */
#define COMPILE_TIME_ASSERTION(exp) ((void)sizeof(char[1 - 2*!!((exp)-1)]))


//================================================================================================//
// DDR Initialization
//================================================================================================//
boolean HAL_DDR_Init (DDR_STRUCT *ddr,
                      DDR_CHANNEL channel, 
                      DDR_CHIPSELECT chip_select,
                      uint32 clk_freq_khz)
{
   DDR_CHANNEL ch_1hot = DDR_CH_NONE;
   uint8 ch = 0;
   uint8 in_self_refresh =0;
   uint32 msa_lock_value = 0;
   uint32 protns_lock_value = 0;   
   uint32 lock_value = 0;

   EXTENDED_CDT_STRUCT *ecdt = NULL;
	//printf("DSF_DV: HAL_DDR_Init start\n");       
  /* Trigger compile time check to ensure DDR_STRUCT size does not exceed
   * SW allocation of same structure.*/
 //ryelureCOMPILE_TIME_ASSERTION(sizeof(DDR_STRUCT) < 8000 );
 //ryelureCOMPILE_TIME_ASSERTION(sizeof(ddr->cdt_params) < 512 /*Total cdt and eCDT = 1024*/ /*min cdt: 489*/);
 //ryelureCOMPILE_TIME_ASSERTION(sizeof(ddr->extended_cdt_runtime) < 512 /*Total cdt and eCDT = 1024*/ /*min eCDT: 385*/);
 //ryelureCOMPILE_TIME_ASSERTION(sizeof(ddr->flash_params.training_data) < 5001 );
 //ryelure
 //ryelure/* Trigger compile time check to ensure local_vars size does not exceed 64KB. */
 //ryelureCOMPILE_TIME_ASSERTION(sizeof(ddrss_rdwr_dqdqs_local_vars) < 65536);
 //ryelureCOMPILE_TIME_ASSERTION(sizeof(ddrss_ca_vref_local_vars) < 65536);
  
   // Fill in the current version numbers for the DDR System Firmware, the BIMC Core and the PHY core.
   ddr->version            = TARGET_DDR_SYSTEM_FIRMWARE_VERSION;
   ddr->rpm_version        = TARGET_DDR_SYSTEM_FIRMWARE_RPM_VERSION;
   ddr->ctlr.version.arch  = TARGET_BIMC_ARCH_VERSION;
   ddr->ctlr.version.major = TARGET_BIMC_CORE_MAJOR_VERSION;
   ddr->ctlr.version.minor = TARGET_BIMC_CORE_MAJOR_VERSION;
   ddr->phy.version.major  = TARGET_PHY_CORE_MAJOR_VERSION;
   ddr->phy.version.minor  = TARGET_PHY_CORE_MAJOR_VERSION;
   ddr->misc.bus_width_pch = DDR_BUS_WIDTH_X32;   
   // Store our initial DDR frequency
   ddr->misc.current_clk_in_kHz = clk_freq_khz;
   ddr->misc.new_clk_in_kHz = clk_freq_khz;
   
#if DSF_ECDT_EN
   ecdt = (EXTENDED_CDT_STRUCT *)((size_t)(ddr->ecdt_input));
#endif
     

#if defined(DSF_LPDDR3)	 
   HWIO_OUTXF(REG_OFFSET_DPE(0),DPE_CONFIG_0, DEVICE_TYPE, 2);
#else
   HWIO_OUTXF(REG_OFFSET_DPE(0),DPE_CONFIG_0, DEVICE_TYPE, 4);
#endif

   // Execute Pre-Init function for workarounds, if any.
    
   DDRSS_Pre_Init(ddr, ecdt);
 
   // Workaround for MCCC initialization bug in V1
   // Disable BIMC clocks from MCCC
   BIMC_Init_Pre_MCCC_Init_GHS(ddr, channel);
   // Do pre-init workaround for V1 MCCC
   MCCC_Init_GHS(ddr, channel);
   // Re-enable BIMC clocks from MCCC
   BIMC_Init_Post_MCCC_Init_GHS(ddr, channel);
   MCCC_Clk_CBCR_Enable(ddr, channel);

   // MCCC_Init(ddr, channel);


#if defined(DSF_LPDDR3)	
   // BIMC one-time settings
   BIMC_Config_lpddr3(ddr);
   DDR_PHY_CC_Config_lpddr3(ddr);
#else //LPDDR4
   // BIMC one-time settings
   BIMC_Config_lpddr4(ddr);
   DDR_PHY_CC_Config_lpddr4(ddr);
#endif

  //if (ddr->misc.target_silicon == 0)
  // {
     DDRSS_Post_Config(ddr);
   //}		 

   
   BIMC_Pre_Init_Setup (ddr, channel, chip_select);
   // Don't configure MCCC or Phy & clock controller on emulation --- they are not included in the HW build
   MCCC_Init(ddr, channel);
   DDR_PHY_CC_init (ddr, channel);  //workaround 19.2MHz SW switching hang issue.
   DDR_PHY_Init_GHS (ddr, channel);

   // Now that clocks are stable we can clean up after the MCCC
   
   MCCC_Init_Cleanup(ddr, channel);

   
   //detects if we are in self-refresh
   in_self_refresh = ((HWIO_INXF(REG_OFFSET_SHKE(0), SHKE_DRAM_STATUS, SW_SELF_RFSH)) |
                      (HWIO_INXF(REG_OFFSET_SHKE(0), SHKE_DRAM_STATUS, WDOG_SELF_RFSH)));   

   // If it is a warm reset we just need to do a warm-bootup . 
   // 'WDOG_SELF_RFSH' when set indicates that the memory controller is currently in self refresh due to a watchdog reset event
   // and requires a manual 'EXIT_SELF_REFRESH' trigger to exit from the forced self refresh state.
	//printf("DSF_DV: in_self_refresh=%d\n",in_self_refresh);       
   if ( in_self_refresh == 1) 
   {
      // Disable clamps.
      ddr_mpm_config_ebi1_freeze_io(0);
      // fix done for proper self_refresh exit
      HWIO_OUTXF (REG_OFFSET_SHKE(0), SHKE_CONFIG, RANK0_EN, 1);
      HWIO_OUTXF (REG_OFFSET_SHKE(0), SHKE_CONFIG, RANK0_INITCOMPLETE, 1);
      if (ddr->detected_ddr_device[ch].populated_chipselect & DDR_CS1)
      {
        HWIO_OUTXF (REG_OFFSET_SHKE(0), SHKE_CONFIG, RANK1_EN, 1);
        HWIO_OUTXF (REG_OFFSET_SHKE(0), SHKE_CONFIG, RANK1_INITCOMPLETE, 1);
      }
      else
      {
        HWIO_OUTXF (REG_OFFSET_SHKE(0), SHKE_CONFIG, RANK1_EN, 0);
        HWIO_OUTXF (REG_OFFSET_SHKE(0), SHKE_CONFIG, RANK1_INITCOMPLETE, 0);
        HWIO_OUTXFI (REG_OFFSET_SCMO(0), SCMO_CFG_ADDR_MAP_CSn, 1, RANK_EN, 0);
      }
	  // WA: For DDR hang issue
      /*while (0 != delay--);
      delay = 0x1000;
      HWIO_OUTX (DDR_PHY_SS_BASE + SEQ_DDR_SS_DDR_REG_DDR_SS_REGS_OFFSET, DDR_SS_REGS_RESET_CMD, 0);
      while (0 != delay--);
      delay = 0x1000;
      HWIO_OUTX (DDR_PHY_SS_BASE + SEQ_DDR_SS_DDR_REG_DDR_SS_REGS_OFFSET, DDR_SS_REGS_RESET_CMD, 1);
      while (0 != delay--);*/      
      
	  BIMC_Exit_Self_Refresh (ddr, channel, (DDR_CHIPSELECT)ddr->detected_ddr_device[ch].populated_chipselect);  
      BIMC_Memory_Device_Init (ddr, ecdt, channel, (DDR_CHIPSELECT)ddr->detected_ddr_device[ch].populated_chipselect, in_self_refresh);   		   
   } 
   else 
   {   // If BIMC is not SW_SELF_REFRSH, we need to do a cold boot style init
       //assert and deassert RESET_n pin to reset DRAM device in case lock-up happens inside DRAM after Wdog reset   
  
#if defined(DSF_LPDDR3)
// no reset cmd
#else //reset for LPDDR4
       HWIO_OUTX (DDR_PHY_SS_BASE + SEQ_DDR_SS_DDR_REG_DDR_SS_REGS_OFFSET, DDR_SS_REGS_RESET_CMD, 1);
#endif
  
       BIMC_Memory_Device_Init (ddr, ecdt, channel, chip_select, in_self_refresh);  
  

       //Topology detection only during cold boot: 
       for (ch = 0; ch < NUM_CH ; ch++)
       {
           ch_1hot = CH_1HOT(ch);
           
           if ((channel >> ch) & 0x1)
           {
		//printf("DSF_DV: BIMC_DDR_Topology_Detection start \n");       
               ddr->detected_ddr_device[ch].populated_chipselect = BIMC_DDR_Topology_Detection (ddr, ch_1hot, chip_select);
		//printf("DSF_DV: BIMC_DDR_Topology_Detection end \n");       
           }
       }
   }

#if defined(DSF_LPDDR3)

#if 0
   if (ddr->misc.target_silicon == 1)
   {
     /* Populate Custom specific Freq-Plan MR3 table and if overwrite with ecdt */
     DDRSS_Custom_ReInit(ddr, channel, ecdt);

     /* Re-configure any Vendor Specific DDR PHY and CC Settings */
     DDR_PHY_CC_ReConfig(ddr, channel, chip_select);
     DDR_PHY_CC_init (ddr, channel);  //workaround 19.2MHz SW switching hang issue.
   }
#endif   
#endif // defined(LPDDR3)

   for (ch = 0; ch < NUM_CH; ch++)
   {
      ch_1hot = CH_1HOT(ch);

      if ((channel >> ch) & 0x1)
      {
		//printf("DSF_DV: BIMC_Post_Init_Setup start \n");       
         BIMC_Post_Init_Setup (ddr, ch_1hot, (DDR_CHIPSELECT)ddr->detected_ddr_device[ch].populated_chipselect);
		//printf("DSF_DV: BIMC_Post_Init_Setup end \n");       
      }
   }

   // CSR locking   
   for (ch = 0; ch < NUM_CH; ch++)
   {
      ch_1hot = CH_1HOT(ch);

      if ((channel >> ch) & 0x1)
      {
//#if defined(DSF_LPDDR3)
         //#endif
         //use the locking feature only for silicon. 
         //Easier to debug on RUMI without the locks
         if (ddr->misc.target_silicon == 1)
         {
               lock_value = (ch ==0) ? 0x00010000 : 0x00020000;
               msa_lock_value = (HWIO_INXF (REG_OFFSET_GLOBAL1, BRIC_GLOBAL1_BRIC_MSA_LOCKS, LOCK )) | lock_value;
               protns_lock_value = (HWIO_INXF (REG_OFFSET_GLOBAL1, BRIC_GLOBAL1_BRIC_PROTNS_LOCKS, LOCK )) | lock_value ; 		 
               HWIO_OUTXF (REG_OFFSET_GLOBAL1, BRIC_GLOBAL1_BRIC_MSA_LOCKS, LOCK, msa_lock_value);
               HWIO_OUTXF (REG_OFFSET_GLOBAL1, BRIC_GLOBAL1_BRIC_PROTNS_LOCKS, LOCK, protns_lock_value); 
         }
      }
   }
  DDRSS_Post_Init(ddr , channel , (DDR_CHIPSELECT)ddr->detected_ddr_device[0].populated_chipselect);
 
		//printf("DSF_DV: HAL_DDR_init end \n");       
   
   // Finally configure the BRIC according to the settings in the official spreadsheet.
   DDRSS_Bric_Config(ddr);
   
  
	
   return TRUE;
}


//================================================================================================//
// DDR Device Mode Register Read
//================================================================================================//
uint32 HAL_DDR_Read_Mode_Register (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select,
                                   uint32 MR_addr)
{
   return BIMC_MR_Read (channel, chip_select, MR_addr);
}

//================================================================================================//
// DDR Device Mode Register Write
//================================================================================================//
boolean HAL_DDR_Write_Mode_Register (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select,
                                     uint32 MR_addr, uint32 MR_data)
{
   BIMC_MR_Write (channel, chip_select, MR_addr, MR_data);

   return TRUE;
}

//================================================================================================//
// ZQ Calibration
//================================================================================================//
boolean HAL_DDR_ZQ_Calibration (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   BIMC_ZQ_Calibration (ddr, channel, chip_select);

   return TRUE;
}


//============================================================================
// HAL_DDR_Enter_Deep_Power_Down
//============================================================================
boolean HAL_DDR_Enter_Deep_Power_Down(DDR_STRUCT *ddr, DDR_CHANNEL channel,
  DDR_CHIPSELECT chip_select)
{
    return(BIMC_Enter_Deep_Power_Down(ddr, channel, chip_select));
}

//============================================================================
// HAL_DDR_Exit_Deep_Power_Down
//============================================================================
boolean HAL_DDR_Exit_Deep_Power_Down(DDR_STRUCT *ddr, DDR_CHANNEL channel,
  DDR_CHIPSELECT chip_select, uint32 clkspeed)
{
    return(BIMC_Exit_Deep_Power_Down(ddr, channel, chip_select));
}

//============================================================================
// HAL_DDR_IOCTL
//============================================================================
boolean HAL_DDR_IOCTL (DDR_STRUCT *ddr, IOCTL_CMD ioctl_cmd, IOCTL_ARG *ioctl_arg)
{
    boolean return_value;

    switch (ioctl_cmd)
    {
        case IOCTL_CMD_GET_CORE_REGISTERS_FOR_CRASH_DEBUG:
            ioctl_arg->result_code = IOCTL_RESULT_COMMAND_NOT_IMPLEMENTED;
            return_value = FALSE;
            break;

        /* For the IOCTL_CMD_GET_HIGHEST_BANK_BITcommand, ioctl_arg->results
           is where this API will write the highest DRAM bank bit. */
        case IOCTL_CMD_GET_HIGHEST_BANK_BIT:
            // Calculate highest DRAM bank bit in the 32-bit system address here.
            // Starting with LSB traveling towards MSB in the system address, we have
            //
            // Byte Address: 1b for x16 device, 2b for x32 device.
            // Remove SA[10] for interleave, assign next set of LSBs for column address bits, which is 10 for LPDDR4 parts supported.
            // Next set of LSBs is bank address, 3 bits.
            // Next set of LSBs is row address.
            //
            // This code assumes total symmetry of geometry across all dies, across all channels.
            // Given that assumption, this API simply resolves to:
            //
            // If interleave is enabled,  SA[15:13] are DRAM BA[2:0] i.e. highest bank address bit is 15. (Channel interleave bit is SA[10]).
            // If interleave is disabled, SA[14:12] are DRAM BA[2:0] i.e. highest bank address bit is 14. (Channel interleave bit is SA[30]).

             ioctl_arg->results = (3 + (ddr->detected_ddr_device[0].interleave_en & 1) + ddr->detected_ddr_device[0].num_cols_cs0 + (ddr->misc.bus_width_pch/16)) - 1;

            // No need to update ioctl_arg->result_code, since we are returning return_value as TRUE, caller software
            // should ignore result_code.
            // ioctl_arg->result_code = IOCTL_RESULT_COMMAND_NOT_IMPLEMENTED;
            return_value = TRUE;
            break;

        case IOCTL_CMD_TEMP_CTRL_MIN_FREQ:
            ioctl_arg->results = BIMC_Temp_Ctrl_Min_Freq (ddr, DDR_CH_BOTH);

            return_value = TRUE;
            break;

        /* Bad command, return appropriate result code. */
        default:
            ioctl_arg->result_code = IOCTL_RESULT_ILLEGAL_COMMAND;
            return_value = FALSE;
    }

    return return_value;
}

//================================================================================================//
// DDR DDR Boot Training Init.
//================================================================================================//
boolean HAL_DDR_Boot_Training_Init(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{

#if defined(DSF_LPDDR3)
   // add LPDDR3 training call here
    DDRSS_boot_training_lpddr3 (ddr, channel, chip_select);
#else //LPDDR4
    // Executes training and returns TRUE if called with DDR_TRAINING_MODE_INIT
    DDRSS_boot_training_lpddr4 (ddr, channel, chip_select);
#endif

    ddr->flash_params.version = TARGET_DDR_SYSTEM_FIRMWARE_VERSION;
    
    // Post Boot Training setup.
    DDRSS_Post_Boot_Training(ddr, channel, chip_select);
	
#if defined(DSF_LPDDR3)
     // add LPDDR3 training restore code here
	 DDRSS_training_save_lpddr3 (ddr, channel, chip_select);
#else //lpddr4	
	DDRSS_training_save_lpddr4 (ddr, channel, chip_select);
#endif
    return TRUE; 
}

//================================================================================================//
// DDR DDR Boot Training Restore.
//================================================================================================//
boolean HAL_DDR_Boot_Training_Restore(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   
    // Restore only if DSF version number matches, which indicates training has already been done 
    // for this version of the DSF at least once before.
    if (ddr->flash_params.version == TARGET_DDR_SYSTEM_FIRMWARE_VERSION)
    {
#if defined(DSF_LPDDR3)
     // add LPDDR3 training restore code here
	 DDRSS_training_restore_lpddr3 (ddr, channel, chip_select);
#else //lpddr4
		DDRSS_training_restore_lpddr4 (ddr, channel, chip_select);
#endif		
    }
    // If the version number does not match, return FALSE, so that caller of DSF can 
    // call HAL_DDR_Boot_Training() with INIT in order to re-train.
    else
    {
        ddr_printf(DDR_NORMAL, "\nDSF version changed, triggering re-training..\n");
        ddr_printf(DDR_NORMAL, " Previous DSF version : %u\n", ddr->flash_params.version);
        ddr_printf(DDR_NORMAL, " Current  DSF version : %u\n\n", TARGET_DDR_SYSTEM_FIRMWARE_VERSION);
        return FALSE;
    }
    
    // Post Boot Training setup.
    DDRSS_Post_Boot_Training(ddr, channel, chip_select);
   
    return TRUE; 
}

//================================================================================================//
// DDR Post Boot Training Setup.
//================================================================================================//
boolean DDRSS_Post_Boot_Training(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
    DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)(chip_select & ddr->detected_ddr_device[0].populated_chipselect);
#if DSF_ECDT_EN
    EXTENDED_CDT_STRUCT *ecdt;
    
    ecdt = (EXTENDED_CDT_STRUCT *)((size_t)(ddr->ecdt_input));

    // PHY eCDT.
    if(ecdt != NULL)
    {
        DDR_PHY_CC_eCDT_Override(ddr, ecdt, channel); 
    }
#endif
    // Refresh rate control through TUF bit override
    BIMC_Refresh_Rate_Ctrl (channel, qualified_cs);
    // Enables DownTime requests
    BIMC_Downtime_Request_Ctrl ( channel, 1);
    
    // Add Power Collapse Save mode after training is done.
    if(ddr->misc.chip_version >= 0x0200)
    {
        ddr_printf(DDR_NORMAL, "DDR PHY Power Collapse SAVE\n\n");
    }
    
#if !defined(DSF_LPDDR3)
#if DSF_PERIODIC_TRAINING_EN
if(ddr->extended_cdt_runtime.periodic_training_enable)
{
    HAL_DDR_Periodic_Training(ddr, channel, chip_select, DDR_TRAINING_MODE_INIT);
}
#endif // #if DSF_PERIODIC_TRAINING_EN
#endif    
   return TRUE;
}




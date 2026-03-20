/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/ddrss/src/common/ddrss_common.c#7 $
$DateTime: 2021/09/21 19:04:29 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/11/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "ddrss.h"
#include "target_config.h"
#include "ddr_phy_seq_hwioreg_sdi.h"
#include "bimc.h"
#include <string.h>

extern uint32 write_in_pattern[] __attribute__((aligned(8)));
extern uint8 dq_dbi_bit;
extern uint8 dq_spare_bit;
#ifdef DSF_LPDDR3_TMRS
extern uint32 num_of_tests;
extern uint32 dram_tmrs_array[4][7];
#endif
extern uint8 connected_bit_mapping_CA [PINS_PER_PHY_CONNECTED_CA];
extern uint32 retimer_map_DDRCC[NUM_DDRCC_RETIMER_FREQ][NUM_RETIMER];
extern uint32 retimer_map_GCC[NUM_GCC_RETIMER_FREQ][NUM_RETIMER];

#define TRAINING_RANK_INTERLEAVE_ADDRESS_OFFSET  0x00008000

uint32 PRFS_index_table[] = {F_RANGE_0, F_RANGE_1, F_RANGE_2, F_RANGE_3, F_RANGE_4, F_RANGE_5, F_RANGE_6, F_RANGE_7};
#if defined(DSF_LPDDR3)
#ifdef DSF_LPDDR3_TMRS
void DRAM_TestMode(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select)
{
   uint8 i;
  // uint32 reg_offset_shke,reg_offset_dpe;
   uint32 size          = 0;
#if 0
   uint32 counter       = 0;
   uint32 counter_start = 0;
#endif

   /* Test Array Number -> ddr->misc.misc_cfg[2] */ 
   if ( ddr->misc.misc_cfg[2] <= num_of_tests) {
    //reg_offset_shke = ddr->base_addr.bimc_base_addr + REG_OFFSET_SHKE(CH_INX(channel));
    //reg_offset_dpe = ddr->base_addr.bimc_base_addr + REG_OFFSET_DPE(CH_INX(channel));
	
    size = sizeof(dram_tmrs_array[ddr->misc.misc_cfg[2]]) / sizeof(uint32);
	
    HWIO_OUTXF2 (REG_OFFSET_DPE(0), DPE_PWR_CTRL_0, PWR_DN_EN, CLK_STOP_PWR_DN_EN, 0x0, 0x0);          //disable power down
    BIMC_All_Periodic_Ctrl (ddr, channel, chip_select, 0);                                          //disables hw selfrefresh, auto refresh, periodic ZQCAL, periodic SRR
    for (i = 0; i < size; i++) {
        HWIO_OUTX(REG_OFFSET_SHKE(0), SHKE_MREG_ADDR_WDATA_CNTL, dram_tmrs_array[ddr->misc.misc_cfg[2]][i]);
        
		//Counter = HWIO_IN(APCS_QTMR0_F0V1_QTMR_V1_CNTPCT_LO);
		//while (HWIO_IN(APCS_QTMR0_F0V1_QTMR_V1_CNTPCT_LO) < (100+ Counter));
		
#if 0 // commenting this for now to silence klocwork errors
		counter_start = in_dword(0x0B121000);
		counter = in_dword(0x0B121000);
		
		// wait for 100 counts 
		while ((counter - counter_start) < 100)
		{
			counter = in_dword(0x0B121000);
		}
		//while (in_dword(0x0B121000) < (uint32)(100 + counter));
#endif 		
		HWIO_OUTXF2 (REG_OFFSET_SHKE(0), SHKE_DRAM_MANUAL_0, RANK_SEL, MODE_REGISTER_WRITE, chip_select, 1);
        while (HWIO_INXF (REG_OFFSET_SHKE(0), SHKE_DRAM_MANUAL_0, MODE_REGISTER_WRITE));
    }
    BIMC_All_Periodic_Ctrl (ddr, channel, chip_select, 1);
    HWIO_OUTXF2 (REG_OFFSET_DPE(0), DPE_PWR_CTRL_0, PWR_DN_EN, CLK_STOP_PWR_DN_EN, 0x1, 0x1); 
   }
}
#endif
#endif // defined(LPDDR3)
#if DSF_PXI_TRAINING_EN

#else

// For SLT prints
char g_str_default[] = "DEFAULT"; // define in ddrss_training.c; declare extern in ddrss.h
char g_str_dcc_pll0[] = "WR_DCC_PLL0";
char g_str_dcc_pll1[] = "WR_DCC_PLL1";
char *tmp_string_p;
//uint16 *tmp_string_array_p;//[] ={0};
char g_str_write[] = "WRITE";
char g_str_read[] = "READ";
char g_str_error[] = "ERROR";
char g_str_unit_ps[] = "ps";
char g_str_unit_mV[] = "mV";
char g_str_print_s[] = "%s";
char g_str_print_d[] = "%d";
//================================================================================================//
// Get the flat 32-bit system address to which training patterns will be written to and read from.
// Adjust address for execution from RPM if needed.
// ===============================================================================================//
void DDRSS_Get_Training_Address(DDR_STRUCT *ddr)
{   
    // Adjust if needed for RPM view of system DRAM address map.
    training_address[0][0] = (ddr->ddr_size_info.ddr0_cs0_remapped_addr) + TRAINING_BASE_ADDRESS_OFFSET;

    training_address[0][1] = (ddr->ddr_size_info.ddr0_cs1_remapped_addr) + TRAINING_BASE_ADDRESS_OFFSET;

    training_address[1][0] = (ddr->ddr_size_info.ddr1_cs0_remapped_addr + TRAINING_BASE_ADDRESS_OFFSET +
                             ((ddr->detected_ddr_device[0].interleave_en & DDR_CS0_INTERLEAVE) ? TRAINING_INTERLEAVE_ADDRESS_OFFSET : 0));

    training_address[1][1] = (ddr->ddr_size_info.ddr1_cs1_remapped_addr + TRAINING_BASE_ADDRESS_OFFSET +
                             ((ddr->detected_ddr_device[0].interleave_en & DDR_CS1_INTERLEAVE) ? TRAINING_INTERLEAVE_ADDRESS_OFFSET : 0));
}
#endif

//================================================================================================//
// Get an index based on Frequency provided.
//================================================================================================//
uint8 DDRSS_Get_Freq_Index (DDR_STRUCT *ddr, uint32 clk_freq_khz)
{
   uint8 prfs_index;

   for (prfs_index = 0; (prfs_index < sizeof(PRFS_index_table)/sizeof(uint32)); prfs_index++)
   {
      if (clk_freq_khz < PRFS_index_table[prfs_index])
         break;
   }

   return prfs_index;
}

//================================================================================================//
// Get highest frequency from the clock plan in the PRFS band
//================================================================================================//
uint32 DDRSS_Get_Highest_Freq_In_PRFS_Band (DDR_STRUCT *ddr, uint32 prfs_index)
{
   uint8 i = 0;                     // clock plan index
   uint32 pfrs_band_max_freq = 0;   // maximum frequency for the PRFS band
   uint32 clock_plan_freq = 0;      // clock plan frequency
   
   pfrs_band_max_freq = PRFS_index_table[prfs_index];
   
   for (i = MAX_NUM_CLOCK_PLAN; i > 0;)
   {
       i--;
       
       clock_plan_freq = ddr->misc.clock_plan[i].clk_freq_in_khz;
       
       if ((clock_plan_freq != 0) && (clock_plan_freq <= pfrs_band_max_freq))
       {
           break;
       }
   }

   return clock_plan_freq;
}

//================================================================================================//
// Memory read from DRAM.
// This function will read data of a given size to a given address supplied by the caller.
//================================================================================================//
void ddr_mem_copy(uint32 * source, uint32 * destination, uint32 size, uint32 burst)
{
    uint32 i;
	uint32 reg_offset_scmo = REG_OFFSET_SCMO(0);
	
	busywait(1);
  
	while (HWIO_INX (reg_offset_scmo,SCMO_CFG_RCH_STATUS)!= 0x00011111)
  {
    //POLL for status
  }
	/*reg_offset_scmo = REG_OFFSET_SCMO(1);
	
	 busywait(1);
  
	while (HWIO_INX (reg_offset_scmo,SCMO_CFG_RCH_STATUS)!= 0x00011111)
  {
    //POLL for status
  }*/ //mvarapra:Commenting for Divar, need to double check once.
    if(burst)
    {
        /* perform a burst write */
        #ifndef CDVI_SVTB
        __blocksCopy(source, destination, size);
        #endif
    }
    else
    {
        for(i = 0; i < size; i++)
        {
            destination[i] = source[i];
        }
    }
}

void DDRSS_cdcref_init(uint32 cdc_ref[HISTOGRAM_SIZE][4])
{
    int coarse_x    =   0;
    int fine_x      =   0;
    int knob        =   0;
    
    for (coarse_x=0; coarse_x< COARSE_CDC_MAX_VALUE; coarse_x++)
    {
        for (fine_x=0; fine_x< FINE_STEPS_PER_COARSE; fine_x++)
        { 
            knob                    = coarse_x * FINE_STEPS_PER_COARSE  + fine_x ;
            cdc_ref[knob][COARSE_L] = coarse_x  ;
            cdc_ref[knob][FINE_L  ] = fine_x    ;
            cdc_ref[knob][DELAY_L ] = coarse_x * COARSE_STEP_IN_PS      + fine_x * FINE_STEP_IN_PS;  ;
            cdc_ref[knob][CDC_L   ] = (fine_x   <<5)                    | coarse_x  ;
        }
    }
}

void DDRSS_cdcref_init_wr(DDR_STRUCT *ddr, uint32 cdc_ref[HISTOGRAM_SIZE][4])
{
    int coarse_x    =   0;
    int fine_x      =   0;
    int knob        =   0;
    
    // Training data structure pointer
    //training_data *training_data_ptr;
    //training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
    //training_data_ptr = (training_data *)(&ddr->training_results.training_data);
    
    for (coarse_x=0; coarse_x< COARSE_CDC_MAX_VALUE; coarse_x++)
    {
        for (fine_x=0; fine_x< FINE_STEPS_PER_COARSE; fine_x++)
        { 
            knob                    = coarse_x * FINE_STEPS_PER_COARSE  + fine_x ;
            cdc_ref[knob][COARSE_L] = coarse_x  ;
			cdc_ref[knob][FINE_L  ] = fine_x  + TRAIN_WR_CDC_FINE_STEPS_OFFSET; // 4
            cdc_ref[knob][DELAY_L ] =  cdc_ref[knob][COARSE_L] * COARSE_STEP_IN_PS      + cdc_ref[knob][FINE_L  ] * FINE_STEP_IN_PS;  ;
            cdc_ref[knob][CDC_L   ] = (cdc_ref[knob][COARSE_L]   <<5)                   | cdc_ref[knob][FINE_L  ]  ;
        }
    }
}

uint8 DDRSS_get_sweep_size_wr(uint32 clk_freq_khz)
{
    uint8 sweep_size =0;
    sweep_size= (1000000000/  (FINE_STEP_IN_PS*clk_freq_khz))+20 ;
    if (HISTOGRAM_SIZE<sweep_size)
    {
        sweep_size=HISTOGRAM_SIZE;
    }
    return(sweep_size);
}
    
uint8 DDRSS_get_sweep_size_rd(uint32 clk_freq_khz)
{
    uint8 sweep_size =0;
    sweep_size= (1000000000/  (FINE_STEP_IN_PS*clk_freq_khz)) ;
    if (120<sweep_size)
    {
        sweep_size=120;
    }
    return(sweep_size);
}
  
uint8 DDRSS_get_sweep_size(uint32 clk_freq_khz)
{
    uint32 sweep_size =0;
    sweep_size= (1000000000/  (FINE_STEP_IN_PS*clk_freq_khz*2))+600/ FINE_STEP_IN_PS;  // This will change the search range from T+20 to T + Max Tdqs2dq to ensure we can see the full eye
    if (HISTOGRAM_SIZE<sweep_size)
    {
        sweep_size=HISTOGRAM_SIZE;
    }
    return(sweep_size);
}

//================================================================================================//
// Memory read with results per bit
// This function will do a memory read and report pass/fail per BIT against the expected pattern
//================================================================================================//
uint64 DDRSS_mem_read_Get_Fail_pat ( uint8 ch, uint8 cs)
{
#if DSF_PXI_TRAINING_EN
    uint32  REG_OFFSET_MC_PXI_SECURE       =  REG_OFFSET_MC_PXI_SECURE_CH(ch);
    uint8   reg_num         = 0;
#else
    uint32	read_back_pattern[DQ_TRAINING_PATTERN_SIZE] __attribute__((aligned(8))) =  {0};
#endif
    int		word_x			= 0;
    uint64	fail_in_word 	= 0;
    
    //=====================================================================================================
#if DSF_PXI_TRAINING_EN
    uint32 ch_offset = 0; 

#if PXI_RD_BROADCAST_EN
    ch_offset = REG_OFFSET_MC_BROADCAST;
#else
    ch_offset = CH_1HOT(ch);
#endif

    MC_PXI_Execute_Tables(ch_offset, cs, 1); //Execute PXI_RD

    for (word_x=0;word_x <NUM_DQ_PCH;word_x++)
    {
        reg_num = word_x + 2;
        fail_in_word |= HWIO_INXI (REG_OFFSET_MC_PXI_SECURE ,DTTS_RAM_PXI_RD_n_ELOG_TABLE_RD_ONLY, reg_num);
    }//for
#else
    ddr_mem_copy ((uint32 *)(size_t)training_address[ch][cs], read_back_pattern, DQ_TRAINING_PATTERN_SIZE, 1);
    //for (word_x=0;word_x <DQ_TRAINING_PATTERN_SIZE;word_x++)
    //{
    //    fail_in_word |= write_in_pattern[word_x] ^ read_back_pattern[word_x];
    //}//for

    for (word_x=1;word_x <DQ_TRAINING_PATTERN_SIZE;word_x+=2)
    {
        fail_in_word |= (uint64)(write_in_pattern[word_x] ^ read_back_pattern[word_x]);
    }//for
        fail_in_word = fail_in_word << 32 ;
    for (word_x=0;word_x <DQ_TRAINING_PATTERN_SIZE;word_x+=2)
    {
        fail_in_word |= (uint64)(write_in_pattern[word_x] ^ read_back_pattern[word_x]);
    }//for
#endif
	return (fail_in_word);
} 

 uint64 DDRSS_fail2hist( uint64 fail_pat ,  uint8 fail_count_histogram_perbit[3][NUM_DQ_PCH][PINS_PER_PHY][HISTOGRAM_SIZE],uint16 knob)
{
  uint8    rf_x;
  uint8    dq_x;
  uint8    bit_x;
  uint64   fail_in_word[2]={ALL_DQ_PASS_PAT,ALL_DQ_PASS_PAT};
  uint64   failed_always =ALL_DQ_FAIL_PAT;
  uint64   failed_once   =ALL_DQ_PASS_PAT;
    fail_in_word[1] =   fail_pat >> 32;
    fail_in_word[0] =   fail_pat &  0x00000000FFFFFFFF;
    for (rf_x=0;rf_x<2;rf_x++)
    {
        for(dq_x=0;dq_x<NUM_DQ_PCH;dq_x++)
        {
            for(bit_x=0;bit_x<BYTE_SIZE;bit_x++)
            {
                if(  fail_in_word[rf_x]  & 0x1)
                {
                    fail_count_histogram_perbit[rf_x][dq_x][bit_x][knob]++;
                    fail_count_histogram_perbit[   2][dq_x][bit_x][knob]++;
                }
                fail_in_word[rf_x]=fail_in_word[rf_x]>>1;
            }
        }
    }
  //return
  if      (failed_once   == ALL_DQ_PASS_PAT) return ALL_DQ_PASS_PAT;
  else if (failed_always == ALL_DQ_FAIL_PAT) return ALL_DQ_FAIL_PAT;
       else                                  return 0x5555555555555555;
}


void DDRSS_passing_region_scan( uint8 *start, uint8 *stop, uint8 fail_count_histogram[HISTOGRAM_SIZE], uint32 histogram_start, uint32 histogram_max)
{
    uint8 lenght_cur = 0;
    uint8 start_cur = histogram_start;
    uint8 stop_cur = 0;
    uint8 lenght_stop = 0;
    uint8 sweep;

    *stop  = 0;
    *start = 0xFF;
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

boolean DDRSS_RD_midpoint_to_CDC (DDR_STRUCT *ddr,
                                  uint32 middle,
                                  uint32 clk_freq_in_khz,
                                  uint8  ch,
                                  uint8  cs,
                                  uint8  phy_inx,
                                  uint8 freq_inx
                                 )
{
  uint32 coarse_cdc;
  uint32 fine_delay;
  uint32 fine_cdc;
  uint32 ddr_phy_chn_base;
  training_data *training_data_ptr;
  training_data_ptr = (training_data *)(&ddr->flash_params.training_data);

  ddr_phy_chn_base = REG_OFFSET_DDR_PHY_CH(ch);

  // Start from freq band 3 (800MHz) up to band7 (1866MHz).
    // When coarse delay exceed max value of CDC CSR, transfer the exceeding part to fine delay
    if (middle > ((COARSE_CDC_MAX_VALUE + 1) * COARSE_STEP_IN_PS))
    {
       coarse_cdc = COARSE_CDC_MAX_VALUE;
       fine_delay = (middle - (COARSE_CDC_MAX_VALUE + 1) * COARSE_STEP_IN_PS);
    }
    else
    {
       coarse_cdc = (middle / COARSE_STEP_IN_PS);
       fine_delay = (middle % COARSE_STEP_IN_PS);
    }
    
    fine_cdc = fine_delay / FINE_STEP_IN_PS;
    
    // When even fine delay exceeds max value of CDC CSR, return FALSE
    if (fine_cdc > FINE_CDC_MAX_VALUE) 
    {
        return FALSE;
    }
    else
    {
      DDR_PHY_hal_cfg_cdcext_slave_rd (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET 
+ (phy_inx * DDR_PHY_OFFSET),
                                       0,
                                       coarse_cdc,
                                       fine_cdc,
                                       freq_inx
                                      ); 
      DDR_PHY_hal_cfg_cdcext_slave_rd (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET 
+ (phy_inx * DDR_PHY_OFFSET),
                                       1,
                                       coarse_cdc,
                                       fine_cdc,
                                       freq_inx
                                      );

   	  training_data_ptr->results.rd_dqdqs.coarse_cdc[freq_inx][ch][0][phy_inx] = coarse_cdc;
	  training_data_ptr->results.rd_dqdqs.fine_cdc[freq_inx][ch][0][phy_inx] = fine_cdc;
   	  
	  training_data_ptr->results.rd_dqdqs.coarse_cdc[freq_inx][ch][1][phy_inx] = coarse_cdc;
	  training_data_ptr->results.rd_dqdqs.fine_cdc[freq_inx][ch][1][phy_inx] = fine_cdc;

#if DSF_RD_DQDQS_TRAINING_LOG
      ddr_printf(DDR_NORMAL,"SCALE ch = %d byte = %d source freq = %d scaled prfs = %d Coarse = %d Fine = %d\n",ch,phy_inx,clk_freq_in_khz,freq_inx,coarse_cdc,fine_cdc);  
#endif                                       
    }
  return TRUE;
}

void DDRSS_WR_midpoint_to_CDC (DDR_STRUCT *ddr,
                               uint8 ch,
                               uint8 cs,
                               uint32 cdc_midpoint_ps,
                               uint8 half_cycle,
                               uint8 phy_inx,
                               uint32 target_freq,
                               uint8 freq_inx
                              )
{
  uint32 coarse_cdc;
  uint32 fine_delay;
  uint32 fine_cdc;
  uint32 ddr_phy_chn_base;
  uint32 period;
  uint32 T2;
  training_data *training_data_ptr;
  uint8 retmr_value = 0;
  training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
  
  ddr_phy_chn_base = REG_OFFSET_DDR_PHY_CH(ch);
   
  period = CONVERT_CYC_TO_PS/target_freq;
  T2     = period/2;
  
  if (cdc_midpoint_ps > T2)
  {
    half_cycle++;
    cdc_midpoint_ps -= T2;
  }
  
  // When coarse delay exceed max value of CDC CSR, transfer the exceeding part to fine delay
  if (cdc_midpoint_ps > ((COARSE_CDC_MAX_VALUE + 1) * COARSE_STEP_IN_PS))
  {
     coarse_cdc = COARSE_CDC_MAX_VALUE;
     fine_delay = (cdc_midpoint_ps - (COARSE_CDC_MAX_VALUE + 1) * 
COARSE_STEP_IN_PS);
  }
  else
  {
     coarse_cdc = (cdc_midpoint_ps / COARSE_STEP_IN_PS);
     fine_delay = (cdc_midpoint_ps % COARSE_STEP_IN_PS);
  }
  
  fine_cdc = fine_delay / FINE_STEP_IN_PS;

  DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + (
phy_inx * DDR_PHY_OFFSET),
                                   0, //cs
                                   coarse_cdc,
                                   fine_cdc,
                                   freq_inx
                                  );
                           
  DDR_PHY_hal_cfg_wrlvlext_half (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + (
phy_inx * DDR_PHY_OFFSET),
                                    freq_inx,
                                    0,//cs
                                    half_cycle
                                   ); 
  DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + (
phy_inx * DDR_PHY_OFFSET),
                                   1,//cs
                                   coarse_cdc,
                                   fine_cdc,
                                   freq_inx
                                  );
                           
  DDR_PHY_hal_cfg_wrlvlext_half (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + (
phy_inx * DDR_PHY_OFFSET),
                                    freq_inx,
                                    1,//cs
                                    half_cycle
                                   );

	retmr_value = 	DDRSS_CDC_Retimer_Value (
                                   coarse_cdc,
                                   fine_cdc,
                                   0, //wrlvl_delay,
                                   0, //wrlvl_delay,
                                   target_freq);
				         
//	retmr_value = DDR_PHY_hal_sta_wrlvl_dq_retmr(ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + (phy_inx * DDR_PHY_OFFSET), 0);
                                
       DDR_PHY_hal_cfg_wrext_ctl_update (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + (phy_inx * DDR_PHY_OFFSET),
                                         freq_inx,
                                         0,
                                         retmr_value
                                        );
       DDR_PHY_hal_cfg_wrext_ctl_update (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + (phy_inx * DDR_PHY_OFFSET),
                                         freq_inx,
                                         1,
                                         retmr_value
                                        );

	    training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][0][phy_inx] = fine_cdc;
            training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][0][phy_inx] = coarse_cdc;
            training_data_ptr->results.wr_dqdqs.dq_retmr[freq_inx][ch][0][phy_inx] = retmr_value;
	    
	    training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][1][phy_inx] = fine_cdc;
            training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][1][phy_inx] = coarse_cdc;
            training_data_ptr->results.wr_dqdqs.dq_retmr[freq_inx][ch][1][phy_inx] = retmr_value;

	    training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][0][phy_inx] = half_cycle;
	    training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][1][phy_inx] = half_cycle;


#if DSF_WR_DQDQS_TRAINING_LOG_IN
      ddr_printf(DDR_NORMAL,"SCALE ch = %d byte = %d  scaled prfs = %d Coarse 
= %d Fine = %d Half = %d\n",
                 ch,phy_inx,freq_inx,coarse_cdc,fine_cdc,half_cycle);  
#endif                                      
}


//================================================================================================//
// CDC retimer
//================================================================================================//
uint8 DDRSS_CDC_Retimer (DDR_STRUCT *ddr,
                        uint8 cs,
                        uint8 coarse_dqs_delay,
                        uint8 fine_dqs_delay,
                        uint8 coarse_wrlvl_delay,
                        uint8 fine_wrlvl_delay,
                        uint32 cadq_ddr_phy_base,
                        uint32 clk_freq_khz
                       )
{
  uint8          dq_retmr = 0;
  uint32 period = 0;
  uint32  coarse_delay_ps = 0;
  uint32    fine_delay_ps = 0;
  uint32   total_delay_ps = 0;
  uint32 new_retimer_total_delay = 0;
  uint32 retimer2_upper_boundary = 0;  
  period = (CONVERT_CYC_TO_PS / clk_freq_khz);  
  retimer2_upper_boundary = (5*period)/4;
  //uint32 full;
  dq_retmr = DDRSS_CDC_Retimer_Value(
                        coarse_dqs_delay,
                        fine_dqs_delay,
                        coarse_wrlvl_delay,
                        fine_wrlvl_delay,
                        clk_freq_khz);
  // Update the re-timer register
  DDR_PHY_hal_cfg_ca_vref_dq_retmr(cadq_ddr_phy_base, cs, dq_retmr);
  
  coarse_delay_ps = (coarse_dqs_delay + coarse_wrlvl_delay) * COARSE_STEP_IN_PS;
 // ddr_printf(DDR_NORMAL,"\n retimer = %d, halfcycle_delay = %d", dq_retmr, half);  
 
	  
/*	 DDR_PHY_hal_cfg_wrlvl_full(cadq_ddr_phy_base, 
                                           prfs_index, 
                                           cs, //cs
                                           0x2); */
    										   
  fine_delay_ps   = (fine_dqs_delay   +   fine_wrlvl_delay) * FINE_STEP_IN_PS;
  total_delay_ps  = coarse_delay_ps + fine_delay_ps;
  
                                          
  if (clk_freq_khz == 2092800 && (total_delay_ps > retimer2_upper_boundary))
{
  // Update the re-timer register
//  DDR_PHY_hal_cfg_ca_vref_dq_retmr(cadq_ddr_phy_base, cs, dq_retmr);
	 DDR_PHY_hal_cfg_wrlvl_full(cadq_ddr_phy_base,
                                         cs,
                                           0x2);
    new_retimer_total_delay =  total_delay_ps - period;
	dq_retmr = DDRSS_CDC_Retimer_Value_new (new_retimer_total_delay,
 // ddr_printf(DDR_NORMAL,"\n retimer = %d, halfcycle_delay = %d", dq_retmr, half);  
//     DDR_PHY_hal_cfg_ca_vref_dq_retmr(cadq_ddr_phy_base, cs, dq_retmr);
                        clk_freq_khz
                                        );
	  
/*	 DDR_PHY_hal_cfg_wrlvl_full(cadq_ddr_phy_base, 
                                           prfs_index, 
                                           cs, //cs
                                           0x2); */
/*     DDR_PHY_hal_cfg_wrlvl_half(cadq_ddr_phy_base, 
                                           cs, //cs
                                           0x1); */
    										   
	//DDR_PHY_hal_cfg_cdc_slave_wr( cadq_ddr_phy_base, wr90_fine, 0, HP_MODE, cs );
	//DDR_PHY_hal_cfg_cdc_slave_wr( cadq_ddr_phy_base, wr90_coarse, 1, HP_MODE, cs );
	DDR_PHY_hal_cfg_ca_vref_dq_retmr(cadq_ddr_phy_base, cs, dq_retmr);

  
  }
  else if (clk_freq_khz == 2092800) {
	DDR_PHY_hal_cfg_wrlvl_full(cadq_ddr_phy_base, 
                                         cs,
                                           0x1);
                                          
  }
  return dq_retmr ;
}
uint8 DDRSS_CDC_Retimer_ext (DDR_STRUCT *ddr,
                        uint8 cs,
                        uint8 coarse_dqs_delay,
                        uint8 fine_dqs_delay,
                        uint8 coarse_wrlvl_delay,
                        uint8 fine_wrlvl_delay,
                        uint32 cadq_ddr_phy_base,
                        uint32 clk_freq_khz,
						uint8 prfs_indx
                       )
{
  uint8          dq_retmr = 0;
  uint32 period = 0;
  uint32  coarse_delay_ps = 0;
  uint32    fine_delay_ps = 0;
  uint32   total_delay_ps = 0;
  uint32 new_retimer_total_delay = 0;  
  period = (CONVERT_CYC_TO_PS / clk_freq_khz);  
  uint32 retimer2_upper_boundary = (5*period)/4;
  dq_retmr = DDRSS_CDC_Retimer_Value(
                        coarse_dqs_delay,
                        fine_dqs_delay,
                        coarse_wrlvl_delay,
                        fine_wrlvl_delay,
                        clk_freq_khz);
  DDR_PHY_hal_cfg_wrext_ctl_update (cadq_ddr_phy_base,
                                         prfs_indx,
                                         cs,
                                         dq_retmr
                                        );

  coarse_delay_ps = (coarse_dqs_delay + coarse_wrlvl_delay) * COARSE_STEP_IN_PS;
  fine_delay_ps   = (fine_dqs_delay   +   fine_wrlvl_delay) * FINE_STEP_IN_PS;
  total_delay_ps  = coarse_delay_ps + fine_delay_ps;
  if (clk_freq_khz == 2092800 && (total_delay_ps > retimer2_upper_boundary))
  {
     DDR_PHY_hal_cfg_wrlvlext_full(cadq_ddr_phy_base,
                                         prfs_indx,
                                         cs,
                                         2
                                        );   
    new_retimer_total_delay =  total_delay_ps - period;
	dq_retmr = DDRSS_CDC_Retimer_Value_new (new_retimer_total_delay,
                        clk_freq_khz
                       );
    DDR_PHY_hal_cfg_wrext_ctl_update (cadq_ddr_phy_base,
                                         prfs_indx,
                                         cs,
                                         dq_retmr
                                        );
  }
  else if (clk_freq_khz == 2092800) {
     DDR_PHY_hal_cfg_wrlvlext_full(cadq_ddr_phy_base,
                                         prfs_indx,
                                         cs,
                                         1
                                        );   
 } 
  return dq_retmr ;
}
uint8 DDRSS_CDC_Retimer_Value (uint8 coarse_dqs_delay,
                        uint8 fine_dqs_delay,
                        uint8 coarse_wrlvl_delay,
                        uint8 fine_wrlvl_delay,
                        uint32 clk_freq_khz
                       )
{
  uint8          dq_retmr = 0;
  uint32   retmr_freq_inx = 0;
  uint32  coarse_delay_ps = 0;
  uint32    fine_delay_ps = 0;
  uint32   total_delay_ps = 0;
  
  coarse_delay_ps = (coarse_dqs_delay + coarse_wrlvl_delay) * COARSE_STEP_IN_PS;
  fine_delay_ps   = (fine_dqs_delay   +   fine_wrlvl_delay) * FINE_STEP_IN_PS;
  total_delay_ps  = coarse_delay_ps + fine_delay_ps;
  
  if(clk_freq_khz <= HIGHEST_GCC_PLL_FREQ)
  {
      // Use GCC retimer map
      for(retmr_freq_inx = 0; retmr_freq_inx < (NUM_GCC_RETIMER_FREQ - 1); retmr_freq_inx++)
      {
          if(clk_freq_khz <= retimer_map_GCC[retmr_freq_inx][0])
          {
              break;
          }
      }
      
      for(dq_retmr = 0; dq_retmr < (NUM_RETIMER - 1); dq_retmr++)
      {
          if(total_delay_ps <= retimer_map_GCC[retmr_freq_inx][dq_retmr + 1])
          {
              break;
          }
      }
  }
  else
  {
      // Use DDRCC retimer map
      for(retmr_freq_inx = 0; retmr_freq_inx < (NUM_DDRCC_RETIMER_FREQ - 1); retmr_freq_inx++)
      {
          if(clk_freq_khz <= retimer_map_DDRCC[retmr_freq_inx][0])
          {
              break;
          }
      }
      
      for(dq_retmr = 0; dq_retmr < (NUM_RETIMER - 1); dq_retmr++)
      {
          if(total_delay_ps <= retimer_map_DDRCC[retmr_freq_inx][dq_retmr + 1])
          {
              break;
          }
      }
  }

  return dq_retmr;
}

uint8 DDRSS_CDC_Retimer_Value_new (uint32 total_delay_ps,
                        uint32 clk_freq_khz
                       )
{
  uint8          dq_retmr = 0;
  uint32   retmr_freq_inx = 0;
  if(clk_freq_khz <= HIGHEST_GCC_PLL_FREQ)
  {
      for(retmr_freq_inx = 0; retmr_freq_inx < (NUM_GCC_RETIMER_FREQ - 1); retmr_freq_inx++)
      {
          if(clk_freq_khz <= retimer_map_GCC[retmr_freq_inx][0])
          {
              break;
          }
      }
      for(dq_retmr = 0; dq_retmr < (NUM_RETIMER - 1); dq_retmr++)
      {
          if(total_delay_ps <= retimer_map_GCC[retmr_freq_inx][dq_retmr + 1])
          {
              break;
          }
      }
  }
  else
  {
      for(retmr_freq_inx = 0; retmr_freq_inx < (NUM_DDRCC_RETIMER_FREQ - 1); retmr_freq_inx++)
      {
          if(clk_freq_khz <= retimer_map_DDRCC[retmr_freq_inx][0])
          {
              break;
          }
      }
      for(dq_retmr = 0; dq_retmr < (NUM_RETIMER - 1); dq_retmr++)
      {
          if(total_delay_ps <= retimer_map_DDRCC[retmr_freq_inx][dq_retmr + 1])
          {
              break;
          }
      }
  }
  return dq_retmr;
}
#define VREF_WR_LP4_MR14_RANGE_BIT_N 6
#define VREF_WR_LP4_MR14_VALUE_MASK 0x3F
#define VREF_WR_LP4_MAX_VALUE 50

uint8 vknob2vrange(uint8 vknob)
{
	uint8 vref_range;

	if (vknob > VREF_RANGE_THRESHOLD + VREF_WR_LP4_MAX_VALUE)
	{
		vknob = VREF_RANGE_THRESHOLD + VREF_WR_LP4_MAX_VALUE;
	}
	
	if (vknob < VREF_RANGE_THRESHOLD) 
	{// Range 0
		vref_range =  vknob;
	}
	else //for range 1
	{
		vref_range = ( 1 << VREF_WR_LP4_MR14_RANGE_BIT_N) | (vknob - VREF_RANGE_THRESHOLD) ;
	}
	return(vref_range);
}

uint8 vrange2vknob(uint8 lp4_mr_vref)
{
	return ( (((lp4_mr_vref &(1<<VREF_WR_LP4_MR14_RANGE_BIT_N)) >> 
VREF_WR_LP4_MR14_RANGE_BIT_N) * VREF_RANGE_THRESHOLD) + (lp4_mr_vref & 
VREF_WR_LP4_MR14_VALUE_MASK) );
}

uint32 DDRSS_convert_vref_steps_to_mv(uint8 steps, uint8 dir_rd_wr, uint32 freq_khz)
{
	uint32 vref_mv = 0;
	
	if (dir_rd_wr == DIR_RD)
	{
		if (freq_khz <= HIGHEST_MPVREF_PRFS_FREQ)
		{
			vref_mv = VREF_RD_MP_OFFSET_IN_MV + steps * VREF_RD_MP_STEP_IN_MV;
		}
		else
		{
			vref_mv = VREF_RD_HP_OFFSET_IN_MV + steps * VREF_RD_HP_STEP_IN_MV;
		}
	}
	else if (dir_rd_wr == DIR_WR)
	{
        vref_mv =  WR_RANGE0_OFFSET_MV + steps * VREF_WR_LP4x_STEP_IN_MV;
	}
	
	return vref_mv;
}


//================================================================================================//
// Frequency Scaling
//================================================================================================//

// Divide and remainder calculation functions for WRLVL CDC conversion
uint32 calc (uint32 step, uint32 i_delay, uint8 set_rem_out)
{
   uint32 div_rem = 0;

   // Divide or Mod depending on set_rem_out decode
   if ((step <= i_delay) && (step != 0)) {
      // Mod delay by step
      if (set_rem_out == 1) {
         div_rem   = (i_delay % step);
      }
      else {
         // Divide delay by step
         div_rem   = (i_delay / step);
         if (set_rem_out == 2) {
             div_rem = div_rem  * step;
         }
      }
   }
   // Bypass the result if illegal
   else {
       if (set_rem_out == 1) {
           div_rem = i_delay;
       }
   }

   // Return the result
   return div_rem;
}

// Optimize Coarse and Fine CDC, Half, and Retimer values based on trained results
void DDRSS_cdc_convert (DDR_STRUCT *ddr, wrlvl_params_struct *wrlvl_params_ptr, uint32 wrlvl_delay, 
                        uint32 period, uint8  training_type, /*1:wr_dqdqs training*/
                        uint8 half_cycle, uint8 full_cycle)
{

    //  Calculation Constants
    uint8  opt_unit_cdcc   = COARSE_STEP_IN_PS; // CDC coarse unit delay (ps)
    uint8  opt_unit_cdcf   = FINE_STEP_IN_PS;   // CDC fine unit delay (ps)
    uint8  opt_step_cdcc   = 25;                // Number of CDC coarse delay steps

    // Calculation variables
    uint16 dqs_wrlvl_delay;
    uint16 dqs_wrlvl_full_setting;
    uint16 dqs_wrlvl_half_rem_delay;
    uint16 dqs_wrlvl_half_setting;
    uint16 dqs_wrlvl_cdcc_setting;
    uint16 dqs_wrlvl_cdcc_rem_delay;
    uint16 dqs_wrlvl_cdcf_setting;
    uint16 dqs_wrlvl_cdc_delay;
    uint16 dqs_retimer_sel;
    uint16 t2;
    uint16 t34;
    uint16 t4;

    //--------------------------------------------------------------------
    //DQS WRLVL CDC Calculations
    //--------------------------------------------------------------------

     // Calculate t/4 and 3t/4
    t2  = period / 2;
    t4  = period / 4;
    t34 = 3 * t4;

    // Trained WRLVL skew relative to CK
    dqs_wrlvl_delay = wrlvl_delay;

    // Do not calculate full setting due to CDC range requirement
    dqs_wrlvl_full_setting = 0;

    // Use the full_cycle value found from WR DQDQS training.
    if (training_type == TRAINING_TYPE_WR_DQDQS)
    {
        dqs_wrlvl_full_setting = full_cycle;
    }
    
    
    // Use the half delay only if the total delay exceeds the coarse CDC limit and period is less than 2.5ns
    if ((dqs_wrlvl_delay > (opt_step_cdcc * opt_unit_cdcc)) && (period < 2500)) {
      dqs_wrlvl_half_setting   = calc(t2,dqs_wrlvl_delay,0x0);
      dqs_wrlvl_half_rem_delay = calc(t2,dqs_wrlvl_delay,0x1);
    }
      else {
        dqs_wrlvl_half_setting   = 0;
        if (dqs_wrlvl_delay > COARSE_STEP_IN_PS * opt_step_cdcc)
        {
         dqs_wrlvl_delay = COARSE_STEP_IN_PS * opt_step_cdcc;
          
        }
        dqs_wrlvl_half_rem_delay = dqs_wrlvl_delay;
    }

    // Correct half setting if greater than one
    if (dqs_wrlvl_half_setting > 1) {
       dqs_wrlvl_half_rem_delay += (dqs_wrlvl_half_setting - 1) * t2;
       dqs_wrlvl_half_setting = 1;
    }

    // Use the half_cycle value found from WR DQDQS training.
    if (training_type == TRAINING_TYPE_WR_DQDQS)
    {
        dqs_wrlvl_half_setting = half_cycle;
    }
    
    // Calculate WRLVL CDC Coarse Settings
    dqs_wrlvl_cdcc_setting   = calc(opt_unit_cdcc,dqs_wrlvl_half_rem_delay,0x0);
    dqs_wrlvl_cdcc_rem_delay = calc(opt_unit_cdcc,dqs_wrlvl_half_rem_delay,0x1);

    // Check WRLVL CDC coarse setting against the maximum
    if (dqs_wrlvl_cdcc_setting > opt_step_cdcc) {
       dqs_wrlvl_cdcc_setting = opt_step_cdcc;
       dqs_wrlvl_cdcc_rem_delay = dqs_wrlvl_half_rem_delay - (opt_step_cdcc * opt_unit_cdcc);
    }

    // Calculate WRLVL Fine setting
    dqs_wrlvl_cdcf_setting   = calc(opt_unit_cdcf,dqs_wrlvl_cdcc_rem_delay,0x0);

    // Round up fine delay if the a half delay is used and the coarse CDC remainder
    //is greater than the fine CDC unit
    if ((dqs_wrlvl_half_setting == 1) && (dqs_wrlvl_cdcc_rem_delay > 0)) {
       dqs_wrlvl_cdcf_setting++;
    }

    // Adjust the fine value to have at least 4 for DTTS periodic training
    if ((dqs_wrlvl_cdcc_setting > 0) && (dqs_wrlvl_cdcf_setting < ((NUM_DIT_COUNT/2)-1))) 
    {
      dqs_wrlvl_cdcc_setting--;
      dqs_wrlvl_cdcf_setting += FINE_STEPS_PER_COARSE;
    }

    // Calculate the WRLVL CDC delay
    dqs_wrlvl_cdc_delay = (dqs_wrlvl_cdcc_setting * opt_unit_cdcc) +
                          (dqs_wrlvl_cdcf_setting * opt_unit_cdcf);

    // Determine Optimal Retimer Settings
    if (dqs_wrlvl_cdc_delay <= t4) {
       dqs_retimer_sel = 0;
    }
    else if ((dqs_wrlvl_cdc_delay >  t4) && (dqs_wrlvl_cdc_delay <= t34)) {
       dqs_retimer_sel = 1;
    }
    else /* if (dqs_wrlvl_cdc_delay >  t34) */ {	
       dqs_retimer_sel = 2;
    }

    // Push the converted values into the wrlvl_delay struct
    wrlvl_params_ptr->dqs_retmr        = dqs_retimer_sel;
    wrlvl_params_ptr->coarse_dqs_delay = dqs_wrlvl_cdcc_setting;
    wrlvl_params_ptr->fine_dqs_delay   = dqs_wrlvl_cdcf_setting;
    wrlvl_params_ptr->dqs_full_cycle   = dqs_wrlvl_full_setting;
    wrlvl_params_ptr->dqs_half_cycle   = dqs_wrlvl_half_setting;
    
} // DDR_PHY_cdc_convert


void DDRSS_get_rd_trained_vref_coarse_fine (DDR_STRUCT *ddr,
											uint8 trained_vref[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_coarse_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_fine_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
                                            uint32 clk_freq_khz
                                            )
{
  uint8  ch                   = 0;
  uint8  cs                   = 0;
  uint8  byte_lane            = 0;
  uint32 dq0_ddr_phy_base     = 0;
  uint32 ca0_ddr_phy_base     = 0;
  uint8  mp_hp                = 0;

  PHY_BUS ca = CA;

  uint8           ca_x  = 0;
  
  DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)ddr->detected_ddr_device[0].populated_chipselect;

    // Switch to the training frequency
    ddr_external_set_clk_speed (clk_freq_khz);
  
    // Determine starting VREF and minimum and maximum limits based on MPVREF or HPVREF
    mp_hp = (clk_freq_khz <= HIGHEST_MPVREF_PRFS_FREQ) ? MPVREF : HPVREF; 

    for (ch=0;ch<NUM_CH;ch++)
    {
	ca0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
	dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
      
      for (cs=0;cs<NUM_CS;cs++)
      {
        if ((qualified_cs>> cs) & 0x1)
        {          
            for(byte_lane = 0; byte_lane < NUM_DQ_PCH; byte_lane++) 
            {      
              if (cs == 0)
              {
                trained_coarse_cdc[ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                   DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,
                                                                   HP_COARSE_DELAY_RANK_0); 
                trained_fine_cdc[ch][cs][byte_lane]   = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                   DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,
                                                                   HP_FINE_DELAY_RANK_0);                                                                 
              }
              else
              {
                trained_coarse_cdc[ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                   DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,
                                                                   HP_COARSE_DELAY_RANK_1);
                trained_fine_cdc[ch][cs][byte_lane]   = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                   DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,
                                                                   HP_FINE_DELAY_RANK_1);     
			  }												   
              if (mp_hp == HPVREF)  
              {   
		  				for (ca_x = 0; ca_x < ca; ca_x++) // c_aras
				{

                // Store the global VREF to restore after plotting
				trained_vref[ch][0][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
                                                            DDR_PHY_DDRPHY_PAD_VREF_CFG, VREF_TRIM);
				trained_vref[ch][1][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
                                                            DDR_PHY_DDRPHY_PAD_VREF_CFG, VREF_TRIM);
                
                   
              }
			  }
				else 
              {
				                  for (ca_x = 0; ca_x < ca; ca_x++) // c_aras
				{
                // Store the global VREF to restore after plotting
                // Store the global VREF to restore after plotting
					trained_vref[ch][0][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
																DDR_PHY_DDRPHY_PAD_VREF_CFG,
																VREF_PAD_RFU_R0);
					trained_vref[ch][1][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
                                                           /* DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_CFG, 
                                                            GLOBAL_MP_VREF_TRIM*/
															DDR_PHY_DDRPHY_PAD_VREF_CFG,
															VREF_PAD_RFU_R0); // For Strait , R1 bit field is not valid 
              }
			  }
          } //byte lane 
	}
      } //cs loop
    } // CH loop 

}	
//================================================================================================//
//  Function: HAL_DDRSS_rd_dqdqs_trained_vref_coarse_fine_print_pivot().
//  Brief description: 
//================================================================================================//
void HAL_DDRSS_rd_dqdqs_trained_vref_coarse_fine_print_pivot (DDR_STRUCT *ddr,
											uint8 trained_vref[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_coarse_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_fine_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
                                            uint32 clk_freq_khz
                                            )
{
	//uint16  line                = 0;
	
    DDRSS_get_rd_trained_vref_coarse_fine (ddr,
											trained_vref,
											trained_coarse_cdc,
											trained_fine_cdc,
                                            clk_freq_khz
                                            );	
											
/*     DDRSS_print_rd_trained_vref_coarse_fine_pivot (&line,
											trained_vref,
											trained_coarse_cdc,
											trained_fine_cdc,
                                            clk_freq_khz
                                            );											
 */
}



//================================================================================================//
//  Function: rd_dqdqs_coarse_fine_plot().
//  Brief description: 
//================================================================================================//
void DDRSS_rd_dqdqs_coarse_fine_plot_pivot (DDR_STRUCT *ddr,
                                            training_params_t *training_params_ptr,
                                            uint32 clk_freq_khz,
                                            uint64* output_iter
                                            )
{
//#if 0 
  uint8  ch                   = 0;
  uint8  cs                   = 0;
  uint8  byte_lane            = 0;
  uint16  line                = 0;
  uint32 dq0_ddr_phy_base     = 0;
  uint32 ca0_ddr_phy_base     = 0;
  uint8  vref                 = 0;
  uint8  coarse_cdc           = 0;
  uint8  coarse_cdc_max_value = 0;
  uint8  fine_cdc             = 0;
  uint8  mp_hp                = 0;
  uint8  full_cycle_steps     = 0;
  uint8  vref_max_value       = 0;
  uint8  vref_start_value     = 0;
  uint32 period               = 0;
 // uint8  pll                  = 0;
 
  uint8 decouple_bit[NUM_DQ_PCH]                       = {0};    
  uint8 ioqual_vref                                    = 0x10;
  uint8 trained_vref[NUM_CH][NUM_CS][NUM_DQ_PCH]       = {{{0}}};
  uint8 trained_coarse_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH] = {{{0}}};
  uint8 trained_fine_cdc  [NUM_CH][NUM_CS][NUM_DQ_PCH] = {{{0}}};
  uint64 fail_pat    [NUM_CH][NUM_CS]                  =  {{0}};
  PHY_BUS dq = DQ;
  PHY_BUS ca = CA;
  uint8   		phy_x = 0 ;
  uint8           ca_x  = 0;
  uint32    		csr_temp[NUM_CA_PCH][5]={{0}};
  uint32    		csr_mpvref_temp[NUM_CA_PCH][5]={{0}};
 
  ddi_plot_record cur_record;
  ddi_train_record train_record;
  uint16 ddi_param_count = 0;
  DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)ddr->detected_ddr_device[0].populated_chipselect;
  //uint64 starting_offset = *output_iter;
  *output_iter += sizeof(uint16);

	ca0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
	dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
  // populate the training addresses for read/write testing
  DDRSS_Get_Training_Address(ddr);
  
 
    // Switch to the training frequency
    ddr_external_set_clk_speed (clk_freq_khz);
  
    // Calculate the period for DCD 
    period = (CONVERT_CYC_TO_PS / clk_freq_khz);

    // Determine starting VREF and minimum and maximum limits based on MPVREF or HPVREF
    mp_hp = (clk_freq_khz <= HIGHEST_MPVREF_PRFS_FREQ) ? MPVREF : HPVREF; 

    // Calculate the VREF max value (if not max frequency, use the previously trained VREF)
    vref_max_value = (mp_hp == HPVREF) ? training_params_ptr->rd_dqdqs.coarse_vref_max_hprx : training_params_ptr->rd_dqdqs.coarse_vref_max_mprx;

    // Calculate coarse CDC max value based on period
    full_cycle_steps = ((CONVERT_CYC_TO_PS / clk_freq_khz) / COARSE_STEP_IN_PS);
    coarse_cdc_max_value = (full_cycle_steps > COARSE_CDC_MAX_VALUE) ? COARSE_CDC_MAX_VALUE - 1 : full_cycle_steps - 1;
           
    // Calculate the VREF start values (if not max frequency, use the previously trained VREF)
    vref_start_value = (mp_hp == HPVREF) ? training_params_ptr->rd_dqdqs.coarse_vref_min_hprx : training_params_ptr->rd_dqdqs.coarse_vref_min_mprx;

    // Print CSV file header
    ddr_printf(DDR_NORMAL,"SuperIteration Loop Repeat,Frequency,PLL,MP Vref,RD90 Coarse,RD90 Fine,Read/Write,CH0 CS0 P0,CH0 CS0 P1,CH0 CS1 P0,CH0 CS1 P1\n");
    
	for (ch=0;ch<NUM_CH;ch++)
    {
		ca0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
	    dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
        for (ca_x = 0; ca_x < ca; ca_x++)
        {
			csr_temp[ca_x][0]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG);  // TODO
			csr_temp[ca_x][1]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG);
			csr_temp[ca_x][2]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG);
			csr_temp[ca_x][3]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG);
			csr_temp[ca_x][4]= HWIO_INX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG);
			 csr_mpvref_temp[ca_x][0] = (csr_temp[ca_x][0] | (1 << 21));
			 csr_mpvref_temp[ca_x][1] = (csr_temp[ca_x][1] | (1 << 21));
			 csr_mpvref_temp[ca_x][2] = (csr_temp[ca_x][2] | (1 << 21));
			 csr_mpvref_temp[ca_x][3] = (csr_temp[ca_x][3] | (1 << 21));
			 csr_mpvref_temp[ca_x][4] = (csr_temp[ca_x][4] | (1 << 21));
			 HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][0]);   // TODO
			 HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][1]);
			 HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][2]);
			 HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][3]);
			 HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG, csr_mpvref_temp[ca_x][4]);
		} 
	}	
		ddr_external_set_clk_speed (clk_freq_khz);
	
	if (mp_hp == HPVREF){
		for (ch=0;ch<NUM_CH;ch++)
		{
			ca0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
			dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
			
			for (phy_x = 0; phy_x < dq; phy_x++)
			{
				decouple_bit[phy_x] = HWIO_INX ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRDT2_LP4Y_CTL_CFG);
				decouple_bit[phy_x] = (decouple_bit[phy_x] | (1 << 1)); // bit_rfu_6 is asserted which selects MPVREF for IOqualifier
				HWIO_OUTX ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRDT2_LP4Y_CTL_CFG, decouple_bit[phy_x]);
				HWIO_OUTXF ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRDT2_I0_TOP_CFG, LOAD, 1); 		
				seq_wait(200, US);
				HWIO_OUTXF ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRDT2_I0_TOP_CFG, LOAD, 0);
			}
			for (ca_x = 0; ca_x < ca; ca_x++)
			{
				DDR_PHY_hal_cfg_global_vref_lprx2((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),ioqual_vref);
			}
		}
	}
	for (ch=0;ch<NUM_CH;ch++)
    {
	ca0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
	dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;	
      
      for (cs=0;cs<NUM_CS;cs++)
      {
        if ((qualified_cs>> cs) & 0x1)
        {          
            for(byte_lane = 0; byte_lane < NUM_DQ_PCH; byte_lane++) 
            {      
              if (cs == 0)
              {
                trained_coarse_cdc[ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                   DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,
                                                                   HP_COARSE_DELAY_RANK_0); 
                trained_fine_cdc[ch][cs][byte_lane]   = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                   DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,
                                                                   HP_FINE_DELAY_RANK_0);                                                                 
              }
              else
              {
                trained_coarse_cdc[ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                   DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,
                                                                   HP_COARSE_DELAY_RANK_1);
                trained_fine_cdc[ch][cs][byte_lane]   = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                   DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,
                                                                   HP_FINE_DELAY_RANK_1);                                                                 
              }    
              if (mp_hp == HPVREF)  
              {    
				for (ca_x = 0; ca_x < ca; ca_x++) // c_aras
				{
					
                // Store the global VREF to restore after plotting
				trained_vref[ch][0][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
                                                            DDR_PHY_DDRPHY_PAD_VREF_CFG, VREF_TRIM);
				trained_vref[ch][1][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
                                                            DDR_PHY_DDRPHY_PAD_VREF_CFG, VREF_TRIM);  // In Strait , both rank uses same bitfield 
                
                // Set decouple bit (RMW).This sets the IOqualifier to MPVREF. This is required durining training. bit[0] = 0 => MPRX
      /*          decouple_bit[byte_lane] = HWIO_INX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                                                     DDR_PHY_DDRPHY_PAD_DQS_1_CFG);
                decouple_bit[byte_lane] = (decouple_bit[byte_lane] | (1 << 1));
                HWIO_OUTX ((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                          DDR_PHY_DDRPHY_PAD_DQS_1_CFG, 
                          decouple_bit[byte_lane]);
                    
                // Set MPVREF value to IOqualifier to mprx vref reg.  This value is to be set in CA PHY 
                DDR_PHY_hal_cfg_global_vref_mprx(ca0_ddr_phy_base,ioqual_vref);         */  
              }
			  }
              else 
              {
                for (ca_x = 0; ca_x < ca; ca_x++) // c_aras
				{
                // Store the global VREF to restore after plotting
					trained_vref[ch][0][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
																DDR_PHY_DDRPHY_PAD_VREF_CFG,
																VREF_PAD_RFU_R0);
					trained_vref[ch][1][byte_lane] = HWIO_INXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
                                                           /* DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_CFG, 
                                                            GLOBAL_MP_VREF_TRIM*/
															DDR_PHY_DDRPHY_PAD_VREF_CFG,
															VREF_PAD_RFU_R0); // In Strait , both rank uses same bitfield 
                }

	          }
            }
            }
        } // CS loop
    } // CH loop

    // print trained data to to ddi
    for (ch=0;ch<NUM_CH;ch++)
    {
        for (cs=0;cs<NUM_CS;cs++)
        {
			for (byte_lane = 0;byte_lane < NUM_DQ_PCH;byte_lane++)
            {
				train_record.vref = trained_vref[ch][0][byte_lane];
				train_record.coarse = trained_coarse_cdc[ch][cs][byte_lane];
				train_record.fine = trained_fine_cdc[ch][cs][byte_lane];
				//truncate fine CDC to fit plotted range
				if (train_record.fine >= FINE_STEPS_PER_COARSE)
				{
					train_record.fine = FINE_STEPS_PER_COARSE -1;
				}				
			//	save_ddi_data2ddr_partition((uint8*)&train_record, sizeof(ddi_train_record), *output_iter);
				*output_iter += sizeof(ddi_train_record);
				ddi_param_count++;
			}
		}
	}

    ddr_printf(DDR_ERROR,"ddi_param_count wr %d",ddi_param_count);
   // save_ddi_data2ddr_partition((uint8*)&ddi_param_count, sizeof(uint16), starting_offset);
    //starting_offset = *output_iter;
    *output_iter += sizeof(uint16);
    
    // Main VREF/CDC sweep loop     
    for (vref  = vref_start_value;vref < vref_max_value; vref++)  
    {         
      // Set the VREF loop value for all channels
      for (ch=0;ch<NUM_CH;ch++)
      {
        // Set DQ0 base for addressing
        ca0_ddr_phy_base    = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
        for (ca_x = 0; ca_x < ca; ca_x++) // c_aras
		{
			for (cs=0;cs<NUM_CS;cs++)
			{	
        if (mp_hp == HPVREF)  
        { 
				  DDR_PHY_hal_cfg_global_vref_hprx((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),vref);           
        }
        else
        {
				  DDR_PHY_hal_cfg_global_vref_lprx2((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)),vref);                       
        }
      } 
		}
      } 
    
      // Set the Coarse CDC loop value for all channels
      for (coarse_cdc = 0; coarse_cdc <= coarse_cdc_max_value; coarse_cdc++)
      {
        for (ch=0;ch<NUM_CH;ch++)
        {
            for (cs=0;cs<NUM_CS;cs++)
            {
                if ((qualified_cs>> cs) & 0x1)
                {   
                    // Set DQ0 base for addressing
                    dq0_ddr_phy_base    = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
                    
                    for (byte_lane=0;byte_lane<NUM_DQ_PCH;byte_lane++)
                    {
                      DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                                                    coarse_cdc, 
                                                    1, 
                                                    1, 
                                                    cs);
                    }
                }
            }
        }
        

        // Set the Fine CDC loop value for all channels        
        for (fine_cdc = 0;fine_cdc <FINE_STEPS_PER_COARSE; fine_cdc++)
        {
          for (ch=0;ch<NUM_CH;ch++)
          {
            for (cs=0;cs<NUM_CS;cs++)
            {
                if ((qualified_cs>> cs) & 0x1)
                {  
                    // Set DQ0 base for addressing
                    dq0_ddr_phy_base    = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;

                    for (byte_lane=0;byte_lane<NUM_DQ_PCH;byte_lane++)
                    {
                        DDR_PHY_hal_cfg_cdc_slave_rd((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                                                      fine_cdc, 
                                                      0, 
                                                      1, 
                                                      cs);   
                    }
                }
            }
          }
             
          // Execute Read Burst transactions on all channels and ranks
          for (ch=0;ch<NUM_CH;ch++)
          {
            for (cs=0;cs<NUM_CS;cs++)
            {
                if ((qualified_cs>> cs) & 0x1)
                { 
                    fail_pat[ch][cs]	= DDRSS_mem_read_Get_Fail_pat(ch,cs);
                }
            } // cs
          } // ch   
          
          // Print the pass fail results for all channels and ranks
          for (ch=0;ch<NUM_CH;ch++)
          {
            if (ch == 0)
            {                
                ddr_printf(DDR_NORMAL,"%d,%d,%d,%d,%d,%d,READ",
                           line,
                           clk_freq_khz,
                           pll,
                           vref,
                           coarse_cdc,
                           fine_cdc
                           );
            }
            for (cs=0;cs<NUM_CS;cs++)
            {  
              ddr_printf(DDR_NORMAL,",%08x,%08x", fail_pat[ch][cs] & 0xFFFFFFFF, fail_pat[ch][cs]>>32);
			  cur_record.chcs[ch][cs] = fail_pat[ch][cs];
            }
          }
          cur_record.vref = vref;
          cur_record.coarse = coarse_cdc;
          cur_record.fine = fine_cdc;
      //    save_ddi_data2ddr_partition((uint8*)&cur_record, sizeof(ddi_plot_record), *output_iter);
          *output_iter += sizeof(ddi_plot_record);
          line++;
          ddr_printf(DDR_NORMAL,"\n");           
	      } // fine_cdc     
      } // coarse_cdc 
    } // VREF
    //save_ddi_data2ddr_partition((uint8*)&line, sizeof(uint16), starting_offset);
    
    // Print the trained center
    for (ch=0;ch<NUM_CH;ch++)
    {
      for (cs=0;cs<NUM_CS;cs++)
      {
        for (byte_lane=0;byte_lane<NUM_DQ_PCH;byte_lane++)
        {
            ddr_printf(DDR_NORMAL,"%d,%d,%d,%d,%d,%d,READ",
                     line,
                     clk_freq_khz,
                     pll,
                     trained_vref      [ch][cs][byte_lane],
                     trained_coarse_cdc[ch][cs][byte_lane],
                     trained_fine_cdc  [ch][cs][byte_lane]
                    );

            switch (ch)
            {
              case 0 :
                if (cs == 0) {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",000000ff,000000ff,00000000,00000000\n");
					}
					else if (byte_lane == 1) {
						ddr_printf(DDR_NORMAL,",0000ff00,0000ff00,00000000,00000000\n");
					}
					else if (byte_lane == 2) {
						ddr_printf(DDR_NORMAL,",00ff0000,00ff0000,00000000,00000000\n");
					}
					else {
					    ddr_printf(DDR_NORMAL,",ff000000,ff000000,00000000,00000000\n");
                    }
                } else {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",00000000,00000000,000000ff,000000ff\n");
					}
					else if (byte_lane == 1) {
						ddr_printf(DDR_NORMAL,",00000000,00000000,0000ff00,0000ff00\n");
					}
					else if (byte_lane == 2) {
						ddr_printf(DDR_NORMAL,",00000000,00000000,00ff0000,00ff0000\n");
					}
					else {
					    ddr_printf(DDR_NORMAL,",00000000,00000000,ff000000,ff000000\n");
                    }
                }
                break;
              case 1 : 
                if (cs == 0) {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,00ff,00ff,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,ff00,ff00,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000\n");
                    }
                } else {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,00ff,00ff,0000,0000,0000,0000,0000,0000,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,ff00,ff00,0000,0000,0000,0000,0000,0000,0000,0000\n");
                    }
                }
                break;
              case 2 : 
                if (cs == 0) {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,00ff,00ff,0000,0000,0000,0000,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,ff00,ff00,0000,0000,0000,0000,0000,0000\n");
                    }
                } else {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,00ff,00ff,0000,0000,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,ff00,ff00,0000,0000,0000,0000\n");
                    }
                }
              break;
              case 3 : 
                if (cs == 0) {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,00ff,00ff,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,ff00,ff00,0000,0000\n");
                    }
                } else {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,00ff,00ff\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,ff00,ff00\n");
                    }
                }
                break;            
            }
            line++;
        }
      }
    }
    
    // Restore the Global VREF and IO qualifier local VREF
    for (ch=0;ch<NUM_CH;ch++)
    {
      dq0_ddr_phy_base    = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
      ca0_ddr_phy_base    = REG_OFFSET_DDR_PHY_CH(ch) + CA0_DDR_PHY_OFFSET;
     
      for(byte_lane = 0; byte_lane < NUM_DQ_PCH; byte_lane++) 
      {     
        if(mp_hp == HPVREF)
        {
          for(ca_x=0;ca_x < ca;ca_x++)
			{
            // Restore decouple bit.
            decouple_bit[byte_lane] = (decouple_bit[byte_lane] & 0xFFFFFFFD);
            HWIO_OUTX((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)), 
                      DDR_PHY_DDRPHY_CMCDCRDT2_LP4Y_CTL_CFG, 
                      decouple_bit[byte_lane]);
		     HWIO_OUTXF ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRDT2_I0_TOP_CFG, LOAD, 0x1); 		
		     seq_wait(200, US);
		     HWIO_OUTXF ((dq0_ddr_phy_base + (phy_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_CMCDCRDT2_I0_TOP_CFG, LOAD, 0x0);						
					  
	  				
	  				// restore mprx vref to mprx vref reg.  
            HWIO_OUTXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
                       /* DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_CFG, 
                                                            GLOBAL_MP_VREF_TRIM*/
															DDR_PHY_DDRPHY_PAD_VREF_CFG,
                                            VREF_PAD_RFU_R0,
                                            0x1F);                

	  					
            // Restore the stored global VREF
            HWIO_OUTXF (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET), 
                        DDR_PHY_DDRPHY_PAD_VREF_CFG, VREF_TRIM,
                        trained_vref[ch][0][byte_lane]
                        );
          
            // Restore the IO Qualifier local VREF
            DDR_PHY_hal_cfg_local_vref((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),
                                        0,
                                        10,       // Slice                                  
                                        LOCAL_VREF_MID_VALUE  // VREF
                                        );
        }
		}
        else
        {
          // Store the global VREF to restore after plotting
         for(ca_x=0;ca_x < ca;ca_x++)
			{
          HWIO_OUTXF2 (ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET) , 
                      /* DDR_PHY_DDRPHY_PAD_GLOBAL_VREF_TRIM_CFG, 
                                                            GLOBAL_MP_VREF_TRIM*/
					DDR_PHY_DDRPHY_PAD_VREF_CFG,VREF_PAD_RFU_R0,VREF_PAD_RFU_R1,
                      trained_vref[ch][0][byte_lane],trained_vref[ch][1][byte_lane]);
 		}
      }
	 for (cs=0;cs<NUM_CS;cs++)
    {
	if (cs == 0)
	{
        HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,HP_COARSE_DELAY_RANK_0, trained_coarse_cdc[ch][cs][byte_lane]);
		HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,HP_FINE_DELAY_RANK_0, trained_fine_cdc[ch][cs][byte_lane]);
	}
	else
	{
		HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,HP_COARSE_DELAY_RANK_1, trained_coarse_cdc[ch][cs][byte_lane]);
		HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), DDR_PHY_DDRPHY_CMCDCRD_CTL_CFG,HP_FINE_DELAY_RANK_1, trained_fine_cdc[ch][cs][byte_lane]);
	}
    }
	  //  Restore  MP Vref to one time setting
    for (ca_x = 0; ca_x < ca; ca_x++)
    {                  
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_3_PWRS_1_HI_CFG, csr_temp[ca_x][0]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_4_PWRS_1_HI_CFG, csr_temp[ca_x][1]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_5_PWRS_1_HI_CFG, csr_temp[ca_x][2]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_6_PWRS_1_HI_CFG, csr_temp[ca_x][3]);
     HWIO_OUTX ((ca0_ddr_phy_base + (ca_x * DDR_PHY_OFFSET)), DDR_PHY_DDRPHY_FPM_PRFS_7_PWRS_1_HI_CFG, csr_temp[ca_x][4]);
    }

  }  
  //ddr_printf (DDR_NORMAL,"\nEnd RD Plot for %d MHz\n\n",clk_freq_khz);       
}
//#endif
}

//================================================================================================//
//  Function: DDRSS_get_wr_trained_vref_coarse_fine().
//  Brief description: 
//================================================================================================//
void DDRSS_get_wr_trained_vref_coarse_fine (DDR_STRUCT *ddr, 
											uint8 trained_vref[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_coarse_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_fine_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
                                            uint32 clk_freq_khz
                                            )
{
  uint8  ch                   = 0;
  uint8  cs                   = 0;
  uint8  byte_lane            = 0;
  uint32 dq0_ddr_phy_base     = 0;
  uint16 fsp_op               = 0;
  uint8  ca_x                 = 0;
  
  DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)ddr->detected_ddr_device[0].populated_chipselect;
    training_data *training_data_ptr;
  training_data_ptr = (training_data *)(&ddr->flash_params.training_data);  
    // Switch to the training frequency
    ddr_external_set_clk_speed (clk_freq_khz);

    // Read the trained CDC and VREF  
    for (ch=0;ch<NUM_CH;ch++)
    {
        dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(0) + DQ0_DDR_PHY_OFFSET;
              
        for (cs=0;cs<NUM_CS;cs++)
        {  
            if ((qualified_cs>> cs) & 0x1)
            {
                for (byte_lane = 0;byte_lane < NUM_DQ_PCH;byte_lane++)
                {
                    if (cs == 0)
                    {
                        trained_coarse_cdc[ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                         DDR_PHY_DDRPHY_CMCDCWR_CTL_CFG,
                                                                         HP_COARSE_DELAY_RANK_0); 
                        trained_fine_cdc[ch][cs][byte_lane]   = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                         DDR_PHY_DDRPHY_CMCDCWR_CTL_CFG,
                                                                         HP_FINE_DELAY_RANK_0);                                                                 
                    }
                    else
                    {
                        trained_coarse_cdc[ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                         DDR_PHY_DDRPHY_CMCDCWR_CTL_CFG,
                                                                         HP_COARSE_DELAY_RANK_1);
                        trained_fine_cdc[ch][cs][byte_lane]   = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                         DDR_PHY_DDRPHY_CMCDCWR_CTL_CFG,
                                                                         HP_FINE_DELAY_RANK_1);                                                                 
                    }          
                    
					//Both DDRSS_get_wr_vref and DDRSS_get_active_wr_vref return vrange2vknob.  You will have to use vknob2vrange to convert it back to the format which was originally in use in DDRSS_wr_dqdqs_coarse_fine_plot_pivot.
					fsp_op = (clk_freq_khz > ODT_FSP_EN_FREQ_THRESHOLD) ? 1 : 0 ;
                    trained_vref[ch][cs][byte_lane]  = training_data_ptr->results.wr_dram.wr_dram_vref[ch][ca_x][cs][byte_lane][fsp_op];
                }
            }
        }
    }
  
}

//================================================================================================//
//  Function: HAL_DDRSS_wr_dqdqs_trained_vref_coarse_fine_print_pivot().
//  Brief description: 
//================================================================================================//
void HAL_DDRSS_wr_dqdqs_trained_vref_coarse_fine_print_pivot (DDR_STRUCT *ddr,
											uint8 trained_vref[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_coarse_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_fine_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
                                            uint32 clk_freq_khz
                                            )
{
	//uint16  line                = 0;
	
    DDRSS_get_wr_trained_vref_coarse_fine (ddr,
											trained_vref,
											trained_coarse_cdc,
											trained_fine_cdc,
                                            clk_freq_khz
                                            );	
											
  /*   DDRSS_print_wr_trained_vref_coarse_fine_pivot (&line,
											trained_vref,
											trained_coarse_cdc,
											trained_fine_cdc,
                                            clk_freq_khz
                                            );		 */									

}


//================================================================================================//
//  Function: wr_dqdqs_coarse_fine_plot().
//  Brief description: 
//================================================================================================//
void DDRSS_wr_dqdqs_coarse_fine_plot_pivot (DDR_STRUCT *ddr, 
                                            training_params_t *training_params_ptr,
                                            uint32 clk_freq_khz,
											uint8 prfs_index,
                                            uint64* output_iter
                                            )
{
//#if 0 
  uint8  ch                   = 0;
  uint8  cs                   = 0;
  uint8  byte_lane            = 0;
  uint32 dq0_ddr_phy_base     = 0;
  uint32 period               = 0;  
  uint8  vref                 = 0;
  uint16  line                = 0;
  uint16  fsp_op              = 0;
 // uint8  pll                  = 0;
  uint8  coarse_cdc           = 0;
  uint8  coarse_cdc_max_value = 0;
  uint8  fine_cdc             = 0;
  uint8  full_cycle_steps     = 0;
  uint8  vref_max_value       = 0;
  uint8  vref_start_value     = 0;
  uint8 vref_step_value       = 0;
  uint8 trained_coarse_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH] = {{{0}}};
  uint8 trained_fine_cdc  [NUM_CH][NUM_CS][NUM_DQ_PCH] = {{{0}}};
  uint8 trained_vref      [NUM_CH][NUM_CS][NUM_DQ_PCH] = {{{0}}};
  uint64 fail_pat         [NUM_CH][NUM_CS]             =  {{0}};
  uint8 ddi_param_count = 0;
  uint8           coarse_wrlvl_delay[NUM_DQ_PCH] = {0};
  uint8           fine_wrlvl_delay[NUM_DQ_PCH] = {0};
//  uint8 retmr_value = 0;
  uint8 ca_x = 0;
  uint8 MR14_value            = 0;
  uint8 MR31_value               = 0;
  uint8 wr_io_width = 0;  
  uint8 retmr_value = 0;  
  //uint8 full_cyc,half_cyc=0;
  //uint8 PERIODIC_TRAINING_CLK_prfs_0 = 0;
  //uint8 PERIODIC_TRAINING_CLK_prfs_1 = 0;
  //uint8 PERIODIC_TRAINING_CLK_prfs_2 = 0;
  //uint8 PERIODIC_TRAINING_CLK_prfs_3 = 0;
  //uint8 PERIODIC_TRAINING_CLK_prfs_4 = 0;
  //uint8 PERIODIC_TRAINING_CLK_prfs_5 = 0;
  //uint8 PERIODIC_TRAINING_CLK_prfs_6 = 0;
  //uint8 PERIODIC_TRAINING_CLK_prfs_7 = 0;
  
  //uint8 QFI2EXT_PRFS_0_CNTL_1 = 0;
  //uint8 QFI2EXT_PRFS_1_CNTL_1 = 0;
  //uint8 QFI2EXT_PRFS_2_CNTL_1 = 0;
  //uint8 QFI2EXT_PRFS_3_CNTL_1 = 0;
  //uint8 QFI2EXT_PRFS_4_CNTL_1 = 0;
  //uint8 QFI2EXT_PRFS_5_CNTL_1 = 0;
  //uint8 QFI2EXT_PRFS_6_CNTL_1 = 0;
  //uint8 QFI2EXT_PRFS_7_CNTL_1 = 0;
  
  ddi_plot_record cur_record;
  ddi_train_record train_record;
  //uint64 starting_offset = *output_iter;
  //DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)ddr->shrm_ddr_ptr->detected_ddr_device[0].populated_chipselect;
  DDR_CHIPSELECT qualified_cs = (DDR_CHIPSELECT)ddr->detected_ddr_device[0].populated_chipselect;
  training_data *training_data_ptr;
  training_data_ptr = (training_data *)(&ddr->flash_params.training_data);  
  *output_iter += sizeof(uint16);


  // populate the training addresses for read/write testing
  DDRSS_Get_Training_Address(ddr);

 
  // Calculate the period for DCD 
  period = (CONVERT_CYC_TO_PS / clk_freq_khz);  
  
 
  // Calculate coarse CDC max value based on period
  full_cycle_steps = (CONVERT_CYC_TO_PS / clk_freq_khz) / COARSE_STEP_IN_PS;
  //coarse_cdc_max_value = ((full_cycle_steps + 1) > COARSE_CDC_MAX_VALUE) ? COARSE_CDC_MAX_VALUE : (full_cycle_steps + 1);
  coarse_cdc_max_value = ((full_cycle_steps + full_cycle_steps/2) > COARSE_CDC_MAX_VALUE) ? COARSE_CDC_MAX_VALUE : (full_cycle_steps + full_cycle_steps/2);
  
  // Vref range
  vref_start_value  = training_params_ptr->wr_dqdqs.vref_start_value;
  vref_max_value    = training_params_ptr->wr_dqdqs.vref_max_value;
  vref_step_value   = training_params_ptr->wr_dqdqs.vref_step;
  // Print CSV file header
  ddr_printf(DDR_NORMAL,"SuperIteration Loop Repeat,Frequency,PLL,Vref,WR Coarse,WR Fine,Read/Write,CH0 CS0 P0,CH0 CS0 P1,CH0 CS1 P0,CH0 CS1 P1\n");

    dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(0) + DQ0_DDR_PHY_OFFSET;
    
    /*PERIODIC_TRAINING_CLK_prfs_0 = HWIO_INXF (dq0_ddr_phy_base , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_0_CFG, PERIODIC_TRAINING_CLK_ON);
    PERIODIC_TRAINING_CLK_prfs_1 = HWIO_INXF (dq0_ddr_phy_base , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_1_CFG, PERIODIC_TRAINING_CLK_ON);
    PERIODIC_TRAINING_CLK_prfs_2 = HWIO_INXF (dq0_ddr_phy_base , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_2_CFG, PERIODIC_TRAINING_CLK_ON);
    PERIODIC_TRAINING_CLK_prfs_3 = HWIO_INXF (dq0_ddr_phy_base , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_3_CFG, PERIODIC_TRAINING_CLK_ON);
    PERIODIC_TRAINING_CLK_prfs_4 = HWIO_INXF (dq0_ddr_phy_base , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_4_CFG, PERIODIC_TRAINING_CLK_ON);
    PERIODIC_TRAINING_CLK_prfs_5 = HWIO_INXF (dq0_ddr_phy_base , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_5_CFG, PERIODIC_TRAINING_CLK_ON);
    PERIODIC_TRAINING_CLK_prfs_6 = HWIO_INXF (dq0_ddr_phy_base , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_6_CFG, PERIODIC_TRAINING_CLK_ON);
    PERIODIC_TRAINING_CLK_prfs_7 = HWIO_INXF (dq0_ddr_phy_base , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_7_CFG, PERIODIC_TRAINING_CLK_ON);
        
    QFI2EXT_PRFS_0_CNTL_1 = HWIO_INX (dq0_ddr_phy_base , DDR_PHY_DDRPHY_QFI2EXT_PRFS_0_CNTL_1_CFG);
    QFI2EXT_PRFS_1_CNTL_1 = HWIO_INX (dq0_ddr_phy_base , DDR_PHY_DDRPHY_QFI2EXT_PRFS_1_CNTL_1_CFG);
    QFI2EXT_PRFS_2_CNTL_1 = HWIO_INX (dq0_ddr_phy_base , DDR_PHY_DDRPHY_QFI2EXT_PRFS_2_CNTL_1_CFG);
    QFI2EXT_PRFS_3_CNTL_1 = HWIO_INX (dq0_ddr_phy_base , DDR_PHY_DDRPHY_QFI2EXT_PRFS_3_CNTL_1_CFG);
    QFI2EXT_PRFS_4_CNTL_1 = HWIO_INX (dq0_ddr_phy_base , DDR_PHY_DDRPHY_QFI2EXT_PRFS_4_CNTL_1_CFG);
    QFI2EXT_PRFS_5_CNTL_1 = HWIO_INX (dq0_ddr_phy_base , DDR_PHY_DDRPHY_QFI2EXT_PRFS_5_CNTL_1_CFG);
    QFI2EXT_PRFS_6_CNTL_1 = HWIO_INX (dq0_ddr_phy_base , DDR_PHY_DDRPHY_QFI2EXT_PRFS_6_CNTL_1_CFG);
    QFI2EXT_PRFS_7_CNTL_1 = HWIO_INX (dq0_ddr_phy_base , DDR_PHY_DDRPHY_QFI2EXT_PRFS_7_CNTL_1_CFG);
          
    // Read the trained CDC and VREF  
    for (ch=0;ch<NUM_CH;ch++)
    {
        dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
        for (byte_lane = 0;byte_lane < NUM_DQ_PCH;byte_lane++)
        {
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_0_CFG, PERIODIC_TRAINING_CLK_ON, 0x1);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_1_CFG, PERIODIC_TRAINING_CLK_ON, 0x1);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_2_CFG, PERIODIC_TRAINING_CLK_ON, 0x1);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_3_CFG, PERIODIC_TRAINING_CLK_ON, 0x1);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_4_CFG, PERIODIC_TRAINING_CLK_ON, 0x1);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_5_CFG, PERIODIC_TRAINING_CLK_ON, 0x1);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_6_CFG, PERIODIC_TRAINING_CLK_ON, 0x1);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_7_CFG, PERIODIC_TRAINING_CLK_ON, 0x1);

            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) ,DDR_PHY_DDRPHY_QFI2EXT_PRFS_0_CNTL_1_CFG,0x41);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) ,DDR_PHY_DDRPHY_QFI2EXT_PRFS_1_CNTL_1_CFG,0x41);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) ,DDR_PHY_DDRPHY_QFI2EXT_PRFS_2_CNTL_1_CFG,0x41);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) ,DDR_PHY_DDRPHY_QFI2EXT_PRFS_3_CNTL_1_CFG,0x41);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) ,DDR_PHY_DDRPHY_QFI2EXT_PRFS_4_CNTL_1_CFG,0x41);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) ,DDR_PHY_DDRPHY_QFI2EXT_PRFS_5_CNTL_1_CFG,0x41);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) ,DDR_PHY_DDRPHY_QFI2EXT_PRFS_6_CNTL_1_CFG,0x41);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) ,DDR_PHY_DDRPHY_QFI2EXT_PRFS_7_CNTL_1_CFG,0x41);                
        }

    }  */   
      
    // Switch to the training frequency
    ddr_external_set_clk_speed (clk_freq_khz);

    // Read the trained CDC and VREF  
    for (ch=0;ch<NUM_CH;ch++)
    {
        dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
              
        for (cs=0;cs<NUM_CS;cs++)
        {  
            if ((qualified_cs>> cs) & 0x1)
            {
                for (byte_lane = 0;byte_lane < NUM_DQ_PCH;byte_lane++)
                {
                    if (cs == 0)
                    {
                        trained_coarse_cdc[ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                         DDR_PHY_DDRPHY_CMCDCWR_CTL_CFG,
                                                                         HP_COARSE_DELAY_RANK_0); 
                        trained_fine_cdc[ch][cs][byte_lane]   = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                         DDR_PHY_DDRPHY_CMCDCWR_CTL_CFG,
                                                                         HP_FINE_DELAY_RANK_0);                                                                 
                    }
                    else
                    {
                        trained_coarse_cdc[ch][cs][byte_lane] = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                         DDR_PHY_DDRPHY_CMCDCWR_CTL_CFG,
                                                                         HP_COARSE_DELAY_RANK_1);
                        trained_fine_cdc[ch][cs][byte_lane]   = HWIO_INXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
                                                                         DDR_PHY_DDRPHY_CMCDCWR_CTL_CFG,
                                                                         HP_FINE_DELAY_RANK_1);                                                                 
                    }          
                    fsp_op = (clk_freq_khz > ODT_FSP_EN_FREQ_THRESHOLD) ? 1 : 0 ;
                    trained_vref[ch][cs][byte_lane]  = training_data_ptr->results.wr_dram.wr_dram_vref[ch][ca_x][cs][byte_lane][fsp_op];
                }
            }
        } 

        for (byte_lane=0;byte_lane<NUM_DQ_PCH;byte_lane++)
        {    
           // HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_TOP_CTRL_1_CFG,PERIODIC_TRAINING_CLK_ON,0x1);
           // HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_IOCTLR_CTRL_CFG,IO_CAL_AUTO,   0x0);
           // HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_UPDATE_INTF_CFG,UPDATE_R0_MSK, 0x1);             
           // HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_UPDATE_INTF_CFG,UPDATE_R1_MSK, 0x1);             
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_UPDATE_INTF_CFG,MSTR_PHY,      0x0); 
           // HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_UPDATE_INTF_CFG,PERIODIC_TRAINING_ACK_SEL,0x1); 
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET),DDR_PHY_DDRPHY_UPDATE_INTF_CFG,STATUS_CGC_ENABLE, 0x1); 
        }
    }

	// print trained data to to ddi
    for (ch=0;ch<NUM_CH;ch++)
    {
        for (cs=0;cs<NUM_CS;cs++)
        {
			for (byte_lane = 0;byte_lane < NUM_DQ_PCH;byte_lane++)
            {
				train_record.vref = ((trained_vref[ch][cs][byte_lane] & 0x40)>>6)*0x1E + (trained_vref[ch][cs][byte_lane] & 0x3F);
				train_record.coarse = trained_coarse_cdc[ch][cs][byte_lane];
				train_record.fine = trained_fine_cdc[ch][cs][byte_lane];
				//truncate fine CDC to fit plotted range
				if (train_record.fine < TRAIN_WR_CDC_FINE_STEPS_OFFSET)
				{
					train_record.fine = TRAIN_WR_CDC_FINE_STEPS_OFFSET;
				}
				else if (train_record.fine >= FINE_STEPS_PER_COARSE + TRAIN_WR_CDC_FINE_STEPS_OFFSET)
				{
					train_record.fine = FINE_STEPS_PER_COARSE + TRAIN_WR_CDC_FINE_STEPS_OFFSET -1;
				}				
				//truncate vref to the step size
				train_record.vref = train_record.vref - (train_record.vref % vref_step_value);
				//save_ddi_data2ddr_partition((uint8*)&train_record, sizeof(ddi_train_record), *output_iter);
				*output_iter += sizeof(ddi_train_record);
				ddi_param_count++;
			}
		}
	}
    
	ddr_printf(DDR_ERROR,"ddi_param_count %d",ddi_param_count);
    //save_ddi_data2ddr_partition((uint8*)&ddi_param_count, sizeof(uint16), starting_offset);
    //starting_offset = *output_iter;
    *output_iter += sizeof(uint16);
	#if 0
	for (byte_lane = 0; byte_lane < NUM_DQ_PCH; byte_lane++) 
	{
		   // Initialize the WRLVL delays
		   coarse_wrlvl_delay[byte_lane] = training_data_ptr->results.wrlvl.dq_coarse_dqs_delay[prfs_index][ch][cs][byte_lane];
		   fine_wrlvl_delay  [byte_lane] = training_data_ptr->results.wrlvl.dq_fine_dqs_delay[prfs_index][ch][cs][byte_lane];
	}
	#endif
      
    // Main VREF/CDC sweep loop     
    for (vref = vref_start_value; vref <= vref_max_value; vref=vref+vref_step_value)  
    {    
        for (ch=0;ch<NUM_CH;ch++)
        {
          // Set DQ0 base for addressing
          dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;

            for (cs=0;cs<NUM_CS;cs++)
            {   
	        wr_io_width = (cs == 0 )? ddr->ddr_size_info.ddr0_cs0_io_width :ddr->ddr_size_info.ddr0_cs1_io_width;				
                if ((qualified_cs>> cs) & 0x1)
                {                      
			     if (wr_io_width == 0)
                  {
		           for (byte_lane =0;byte_lane<NUM_DQ_PCH;byte_lane++)
                    {
                    MR14_value=vknob2vrange(vref);
                    BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_14, MR14_value);
					}
				  }
				else
				{
				for (byte_lane =0;byte_lane<NUM_DQ_PCH;byte_lane++)
                    {
				 MR14_value=vknob2vrange(vref);		
                MR31_value = 1 << (7 - (byte_lane & 0x1)) | 0 << (6 + (byte_lane & 0x1)); // Enable the byte to receive MR14 values and disable the other Byte
                BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_31, MR31_value);
			    BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_14, MR14_value);
                MR31_value = 0x0;
                BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_31, MR31_value);
					}
     				}	
                }
            }
        }      
                  
        for (coarse_cdc = 0; coarse_cdc <= coarse_cdc_max_value; coarse_cdc++)
        {
          for (ch=0;ch<NUM_CH;ch++)
          {
            // Set DQ0 base for addressing
            dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
            
            for (cs=0;cs<NUM_CS;cs++)
            {
                if ((qualified_cs>> cs) & 0x1)
                {
                    for (byte_lane =0;byte_lane<NUM_DQ_PCH;byte_lane++)
                    {
                    DDR_PHY_hal_cfg_cdc_slave_wr((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),
                                                  coarse_cdc,
                                                  1, 1, cs); // 1 for coarse_delay_mode. 1 for hp_mode.
                    }
                }
            }
          }
          
          for (fine_cdc = TRAIN_WR_CDC_FINE_STEPS_OFFSET;fine_cdc <FINE_STEPS_PER_COARSE+TRAIN_WR_CDC_FINE_STEPS_OFFSET; fine_cdc++)       
          {
            for (ch=0;ch<NUM_CH;ch++)
            {
              // Set DQ0 base for addressing
              dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
              
                for (cs=0;cs<NUM_CS;cs++)
                {
                    if ((qualified_cs>> cs) & 0x1)
                    {
                        for (byte_lane =0;byte_lane<NUM_DQ_PCH;byte_lane++)
                        {
                          DDR_PHY_hal_cfg_cdc_slave_wr((dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET)),
                                                        fine_cdc,
                                                        0, 1, cs); // 0 for coarse_delay_mode. 1 for hp_mode.
						  coarse_wrlvl_delay[byte_lane] = training_data_ptr->results.wrlvl.dq_coarse_dqs_delay[prfs_index][ch][cs][byte_lane];
						  fine_wrlvl_delay  [byte_lane] = training_data_ptr->results.wrlvl.dq_fine_dqs_delay[prfs_index][ch][cs][byte_lane];
						  
						  retmr_value=DDRSS_CDC_Retimer (ddr, 
						  			         cs, 
						  			         coarse_cdc, 
						  			         fine_cdc, 
						  			         coarse_wrlvl_delay[byte_lane],
						  			         fine_wrlvl_delay[byte_lane],
						  			         dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET), 
						  			         clk_freq_khz);  // 0 for fine_delay.
						  									 
                        }
                    }
                }
            }
              
            // Execute Write/Read Burst transactions
            for (ch=0;ch<NUM_CH;ch++)
            {
                for (cs=0;cs<NUM_CS;cs++)
                {
                    if ((qualified_cs>> cs) & 0x1)
                    {
                        DDRSS_mem_write(ddr, ch, cs);
                        fail_pat[ch][cs]	= DDRSS_mem_read_Get_Fail_pat(ch,cs);
                    }
                } // cs
            } // ch 
            
            // Print the pass fail results for all channels and ranks
            for (ch=0;ch<NUM_CH;ch++)
            {
                if (ch == 0)
                {                
                    ddr_printf(DDR_NORMAL,"%d,%d,%d,%d,%d,%d,WRITE",
                             line,
                             clk_freq_khz,
                             pll,
                             vref,
                             coarse_cdc,
                             fine_cdc
                             );
                }  
                for (cs=0;cs<NUM_CS;cs++)
                {  
                    ddr_printf(DDR_NORMAL,",%08x,%08x",
                               fail_pat[ch][cs] & 0xFFFFFFFF,
                               fail_pat[ch][cs]>>32                      
                              );

                    cur_record.chcs[ch][cs] = fail_pat[ch][cs];
                }
            } 
            cur_record.vref = vref;
            cur_record.coarse = coarse_cdc;
            cur_record.fine = fine_cdc;
            //save_ddi_data2ddr_partition((uint8*)&cur_record, sizeof(ddi_plot_record), *output_iter);
            *output_iter += sizeof(ddi_plot_record);
            line++;
            ddr_printf(DDR_NORMAL,"\n");         
          } // fine_cdc
        } // coarse_cdc      
    } // VREF
//    save_ddi_data2ddr_partition((uint8*)&line, sizeof(uint16), starting_offset);

    // Print the trained center
    for (ch=0;ch<NUM_CH;ch++)
    {
        for (cs=0;cs<NUM_CS;cs++)
        {
          for (byte_lane=0;byte_lane<NUM_DQ_PCH;byte_lane++)
          {
            vref = ((trained_vref[ch][cs][byte_lane] & 0x40)>>6)*0x1E + (trained_vref[ch][cs][byte_lane] & 0x3F);
            ddr_printf(DDR_NORMAL,"%d,%d,%d,%d,%d,%d,WRITE",
                       line,
                       clk_freq_khz,
                       pll,
                       vref,
                       trained_coarse_cdc[ch][cs][byte_lane],
                       trained_fine_cdc  [ch][cs][byte_lane]
                      );

            switch (ch)
            {
              case 0 :
                if (cs == 0) {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",000000ff,000000ff,00000000,00000000\n");
					}
					else if (byte_lane == 1) {
						ddr_printf(DDR_NORMAL,",0000ff00,0000ff00,00000000,00000000\n");
					}
					else if (byte_lane == 2) {
						ddr_printf(DDR_NORMAL,",00ff0000,00ff0000,00000000,00000000\n");
					}
					else {
					    ddr_printf(DDR_NORMAL,",ff000000,ff000000,00000000,00000000\n");
                    }
                } else {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",00000000,00000000,000000ff,000000ff\n");
					}
					else if (byte_lane == 1) {
						ddr_printf(DDR_NORMAL,",00000000,00000000,0000ff00,0000ff00\n");
					}
					else if (byte_lane == 2) {
						ddr_printf(DDR_NORMAL,",00000000,00000000,00ff0000,00ff0000\n");
					}
					else {
					    ddr_printf(DDR_NORMAL,",00000000,00000000,ff000000,ff000000\n");
                    }
                }
                break;
              case 1 : 
                if (cs == 0) {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,00ff,00ff,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,ff00,ff00,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000\n");
                    }
                } else {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,00ff,00ff,0000,0000,0000,0000,0000,0000,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,ff00,ff00,0000,0000,0000,0000,0000,0000,0000,0000\n");
                    }
                }
                break;
              case 2 : 
                if (cs == 0) {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,00ff,00ff,0000,0000,0000,0000,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,ff00,ff00,0000,0000,0000,0000,0000,0000\n");
                    }
                } else {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,00ff,00ff,0000,0000,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,ff00,ff00,0000,0000,0000,0000\n");              
                    }
                }
              break;
              case 3 : 
                if (cs == 0) {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,00ff,00ff,0000,0000\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,ff00,ff00,0000,0000\n");
                    }
                } else {
                    if (byte_lane == 0) {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,00ff,00ff\n");
                    } else {
                        ddr_printf(DDR_NORMAL,",0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,ff00,ff00\n");            
                    }
                }
                break;            
            }
            line++;
          }
        }
    }

    for (ch=0;ch<NUM_CH;ch++)
    {
        // Set DQ0 base for addressing
        dq0_ddr_phy_base = REG_OFFSET_DDR_PHY_CH(ch) + DQ0_DDR_PHY_OFFSET;
        
        for (byte_lane=0;byte_lane<NUM_DQ_PCH;byte_lane++)
        {   
         /*   HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_0_CFG, PERIODIC_TRAINING_CLK_ON, PERIODIC_TRAINING_CLK_prfs_0);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_1_CFG, PERIODIC_TRAINING_CLK_ON, PERIODIC_TRAINING_CLK_prfs_1);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_2_CFG, PERIODIC_TRAINING_CLK_ON, PERIODIC_TRAINING_CLK_prfs_2);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_3_CFG, PERIODIC_TRAINING_CLK_ON, PERIODIC_TRAINING_CLK_prfs_3);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_4_CFG, PERIODIC_TRAINING_CLK_ON, PERIODIC_TRAINING_CLK_prfs_4);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_5_CFG, PERIODIC_TRAINING_CLK_ON, PERIODIC_TRAINING_CLK_prfs_5);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_6_CFG, PERIODIC_TRAINING_CLK_ON, PERIODIC_TRAINING_CLK_prfs_6);
            HWIO_OUTXF (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_TOPCTRL1EXT_PRFS_7_CFG, PERIODIC_TRAINING_CLK_ON, PERIODIC_TRAINING_CLK_prfs_7);

            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_QFI2EXT_PRFS_0_CNTL_1_CFG,QFI2EXT_PRFS_0_CNTL_1);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_QFI2EXT_PRFS_1_CNTL_1_CFG,QFI2EXT_PRFS_1_CNTL_1);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_QFI2EXT_PRFS_2_CNTL_1_CFG,QFI2EXT_PRFS_2_CNTL_1);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_QFI2EXT_PRFS_3_CNTL_1_CFG,QFI2EXT_PRFS_3_CNTL_1);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_QFI2EXT_PRFS_4_CNTL_1_CFG,QFI2EXT_PRFS_4_CNTL_1);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_QFI2EXT_PRFS_5_CNTL_1_CFG,QFI2EXT_PRFS_5_CNTL_1);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_QFI2EXT_PRFS_6_CNTL_1_CFG,QFI2EXT_PRFS_6_CNTL_1);
            HWIO_OUTX (dq0_ddr_phy_base + (byte_lane * DDR_PHY_OFFSET) , DDR_PHY_DDRPHY_QFI2EXT_PRFS_7_CNTL_1_CFG,QFI2EXT_PRFS_7_CNTL_1); */
        }
        
        for (cs=0;cs<NUM_CS;cs++)
        {
            if ((qualified_cs>> cs) & 0x1)
            {
                MR14_value= trained_vref[ch][cs][0];
                BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_14, MR14_value);
            }
        }
    }
//#endif
}

void save_ddi_data2ddr_partition
  (
    uint8* ddi_data_ptr,
    uint32 ddi_data_size,
    uint32 ddi_data_offfset
  );
  
uint8 g_abort_flag = 0; //move to DCB
uint8 g_sed_flag = 1; //move to DCB
sed_print_struct_t g_sed_struct_val;
static struct
{
    char prefix[10];
    char vref_steps[10];
    char vref_value[10];
    char ch[10];
    char cs[10];
    char byte_lane[10];
}
g_sed_print_struct_strg;
static void DDRSS_SED_prints_struct_helper(char *string, uint32 value)
{
    if(value == DC )
    {
        ddr_external_snprintf(string, 10, "%s", "NA");
    }
    else
    {
        ddr_external_snprintf(string, 10, "%u", value);
    }
}
void DDRSS_SED_prints_struct()
{
    if(!(g_sed_flag || g_abort_flag))
    {
        return;
    }
    DDRSS_SED_prints_struct_helper(g_sed_print_struct_strg.vref_steps, g_sed_struct_val.vref_steps);
    DDRSS_SED_prints_struct_helper(g_sed_print_struct_strg.vref_value, g_sed_struct_val.vref_value);
    DDRSS_SED_prints_struct_helper(g_sed_print_struct_strg.ch, g_sed_struct_val.ch);
    DDRSS_SED_prints_struct_helper(g_sed_print_struct_strg.cs, g_sed_struct_val.cs);
    DDRSS_SED_prints_struct_helper(g_sed_print_struct_strg.byte_lane, g_sed_struct_val.byte_lane);
    if(g_abort_flag)
    {
        ddr_external_snprintf(g_sed_print_struct_strg.prefix, 10, "%s", "DDR ABORT");
		g_abort_flag = 0;
    }
    else
    {
        ddr_external_snprintf(g_sed_print_struct_strg.prefix, 10, "%s", "SLT Print");
    }
    ddr_printf(DDR_NORMAL, "\n %s,   %s, %s, %d, %d, %s, %s, %s, %s, %d, %s, %s, %s ",
        g_sed_print_struct_strg.prefix,
        g_sed_struct_val.training,
        g_sed_struct_val.param_name,
        g_sed_struct_val.param_steps,
        g_sed_struct_val.param_value,
        g_sed_struct_val.param_units,
        g_sed_struct_val.vref_type,
        g_sed_print_struct_strg.vref_steps,
        g_sed_print_struct_strg.vref_value,
        g_sed_struct_val.freq,
        g_sed_print_struct_strg.ch,
        g_sed_print_struct_strg.cs,
        g_sed_print_struct_strg.byte_lane);
    g_abort_flag = 0;		
}
void ddr_external_snprintf(char* str, size_t size, const char* format, ...)
{
    int max_size = 0;
    va_list vargs;
    va_start(vargs, format);
    max_size = vsnprintf(str, size, format, vargs);
    va_end(vargs);
    if(max_size >= size)
    {
        ddr_printf(DDR_ERROR, "ERROR: Printing to a string was truncated!\n");
        ddr_abort();
    }
    return;
}

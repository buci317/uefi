/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/sacharyy.boot.xf.4.1.boot_kamorta_tip_test_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/src/lpddr4/ddrss_common_lpddr4.c#2 $
$DateTime: 2024/04/24 04:24:25 $
$Author: sacharyy $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/11/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "ddrss.h"
#include "ddr_phy.h"
#include "target_config.h"
#include <string.h>

#if DSF_PXI_TRAINING_EN
   //TABLE DEPTHS
    #define NUM_WR_WDATA 16
    #define NUM_WR_DMDBI 4
    #define NUM_RD_RDATA 16
    #define NUM_PHY_CTRL_PAYLOAD 24
#endif
#define NUM_MIN_EYE_TST_PTS 3
extern uint8 dq_dbi_bit;

// =============================================================================
// Bit-byte remapping per the bump map. 
// =============================================================================
extern uint8 byte_remapping_table[NUM_CH][NUM_DQ_PCH];
extern uint8 bit_remapping_phy2bimc_DQ_Odd [8];
extern uint8 bit_remapping_phy2bimc_DQ_Even[8];
extern uint8 bit_remapping_bimc2phy_DQ[8];
       
extern uint8 connected_bit_mapping_no_DBI_A [PINS_PER_PHY_CONNECTED_NO_DBI];
extern uint8 connected_bit_mapping_with_DBI_A [PINS_PER_PHY_CONNECTED_WITH_DBI];
extern uint8 connected_bit_mapping_CA [PINS_PER_PHY_CONNECTED_CA];
extern uint8 connected_bit_mapping_CA_PHY [PINS_PER_PHY_CONNECTED_CA];


uint32 freq_range[6] = {F_RANGE_1, F_RANGE_2, F_RANGE_3, F_RANGE_4, F_RANGE_5, F_RANGE_6}; 

uint8  fail_flag_per_byte[4] = {0};
uint8  fail_flag_per_bit[40] = {0};

uint8  ca_training_pattern_lpddr4[CA_PATTERN_NUM][3] = {
  { 0x00, 0x3F, 0x00 },
  { 0x3F, 0x00, 0x3F },
  { 0x15, 0x2a, 0x15 },
  { 0x2a, 0x15, 0x2a }};

//----------------------------------------------------------------------------------------------------
// LPDDR4
//----------------------------------------------------------------------------------------------------
#if DSF_PXI_TRAINING_EN

//PXI tables

uint32 prbs_seeds[4] = {0x12345678,
                        0x9abcdef0,
                        0x38274837,
                        0x94827463};

//WR wdata table, 16 entries, 32 bits wide                                        
uint32 wr_wdata_table[NUM_WR_WDATA] = {0x3322115A,
                                        0x77665544,
                                        0xBBAA9988,
                                        0xFFEEDDCC,
                                        0x03020100,
                                        0x07060504,
                                        0x0B0A0908,
                                        0x0F0E0D0C,
                                        0x30201000,
                                        0x70605040,
                                        0xB0A09080,
                                        0xF0E0D0C0,
                                        0x76543210,
                                        0xFEDCBA98,
                                        0x01234567,
                                        0x89ABCDEF}; 
                                            
uint32 wr_wdata_table_dbi[NUM_WR_WDATA] = {0x00000000,
                                            0x11111111,
                                            0x22222222,
                                            0x33333333,
                                            0x44444444,
                                            0x55555555,
                                            0x66666666,
                                            0x88888888,
                                            0x88888888,
                                            0x99999999,
                                            0xAAAAAAAA,
                                            0x44444444,
                                            0xCCCCCCCC,
                                            0x22222222,
                                            0x11111111,
                                            0x00000000}; 

//WR DM/DBI table, 4 entries, 16 bits wide
uint32 wr_dmdbi_table[NUM_WR_DMDBI] = {0x00000000,
                                        0x00000000,
                                        0x00000000,
                                        0x00000000};
                                        
uint32 wr_dmdbi_table_dbi[NUM_WR_DMDBI] = {0x00000000,
                                            0x0000F000,
                                            0x0000F000,
                                            0x0000FFF0};

//RD rdata table, 16 entries, 32 bits wide                                        
uint32 rd_rdata_table_dbi[NUM_RD_RDATA] = {0x00000000,
                                            0x11111111,
                                            0x22222222,
                                            0x33333333,
                                            0x44444444,
                                            0x55555555,
                                            0x66666666,
                                            0x77777777,
                                            0x88888888,
                                            0x99999999,
                                            0xAAAAAAAA,
                                            0xBBBBBBBB,
                                            0xCCCCCCCC,
                                            0xDDDDDDDD,
                                            0xEEEEEEEE,
                                            0xFFFFFFFF}; 

#else
//uint32 global_bit_mask               =  0xFFFFFFFF;
//uint64 global_beat_mask[NUM_DQ_PCH]  = {0xFFFFFFFFFFFFFFFF,
//                                        0xFFFFFFFFFFFFFFFF,
//                                        0xFFFFFFFFFFFFFFFF,
//                                        0xFFFFFFFFFFFFFFFF
//                                       };

uint64 training_address[2][2] = {{0}};

uint32 write_in_pattern[] __attribute__((aligned(8))) = {
0xDEADBEEF, 0x5A5A5A5A, 0xA5A5A5A5, 0xFEEDFACE, 0xCAFEBABE, 0xA5A5A5A5, 0x5A5A5A5A, 0x0BADF00D, 
0xDEADBEEF, 0x5A5A5A5A, 0xA5A5A5A5, 0xFEEDFACE, 0xCAFEBABE, 0xA5A5A5A5, 0x5A5A5A5A, 0x0BADF00D,
0x22222222, 0x5a5a5a5a, 0xa5a5a5a5, 0x5a5a5a5a, 0x0f0f0f0f, 0xf0f0f0f0, 0x00000000, 0xffffffff, 
0xa5a5a5a5, 0x5a5a5a5a, 0xa5a5a5a5, 0x5a5a5a5a, 0x0f0f0f0f, 0xf0f0f0f0, 0x00000000, 0xffffffff,
0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 
0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000,
0x66666666, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 
0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF, 0x00000000, 0xFFFFFFFF,
0xfcfcfcfc, 0x00000000, 0xfcfcfcfc, 0x00000000, 0xfcfcfcfc, 0x00000000, 0xfcfcfcfc, 0x00000000, 
0xfcfcfcfc, 0x00000000, 0xfcfcfcfc, 0x00000000, 0xfcfcfcfc, 0x00000000, 0xfcfcfcfc, 0x00000000,
0x55555555, 0xa5a5a5a5, 0x5a5a5a5a, 0xa5a5a5a5, 0xf0f0f0f0, 0x0f0f0f0f, 0xffffffff, 0x00000000, 
0x5a5a5a5a, 0xa5a5a5a5, 0x5a5a5a5a, 0xa5a5a5a5, 0xf0f0f0f0, 0x0f0f0f0f, 0xffffffff, 0x00000000,
0xf7f7f7f7, 0x08080808, 0xf7f7f7f7, 0x08080808, 0xf7f7f7f7, 0x08080808, 0xf7f7f7f7, 0x08080808, 
0xf7f7f7f7, 0x08080808, 0xf7f7f7f7, 0x08080808, 0xf7f7f7f7, 0x08080808, 0xf7f7f7f7, 0x08080808,
0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 
0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 
0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A,
0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A, 0x5B5B5B5B, 0x5A5A5A5A,

0x3789D91E, 0x19E69FC4, 0x484E3BE0, 0xCD6014C4, 0x77D1D4B1, 0xAB30DF90, 0xCB1F041D, 0xFA3D26AB, 
0x63E23084, 0x03DD0851, 0x18577023, 0x913FB1B5, 0xE81D6955, 0xCF7163D4, 0x2A452F75 ,0x01E6629F,
0x797B2280, 0x9ACE7CD7, 0xA06B1A1D, 0xBE79D5DB, 0xEBBFF686, 0x6EBB85FF, 0xBF31749A, 0x29F2E6C7, 
0x8C91AAFC, 0xAB1AAB75, 0xAC48D44E, 0x504C17D0, 0xB1C5B12A, 0xAC329613, 0xBA5D149B ,0x592054F1,
0x753B266D, 0x20944DEB, 0x3220F4C2, 0xDFDF25CD, 0x80D363CB, 0x63EEBF1B, 0x4C1A820C, 0x1E54639A, 
0x127F2554, 0xEB3C2935, 0xCDAAFAEF, 0xC84B4320, 0x2A0B9168, 0xA4CC98BF, 0xF3609880 ,0xD79CAE43,
0x713BB864, 0x72FA35F8, 0x6DED7DF2, 0x23A354E0, 0xCB34F01A, 0xB035D5A0, 0x86C06BD6, 0xEFAB7C43, 
0x74DFBE03, 0xC1E91236, 0x09CAD86F, 0x1C0D78EC, 0xDA6B8136, 0xA18EA81C, 0xEA4D7192 ,0x8B331A3B,
0x81810414, 0xA4555EFD, 0x31722982, 0xFC0E7445, 0x883A76E5, 0x4A9718FF, 0x9577C0A3, 0x49F2D41B, 
0x5D8D9AC4, 0xB48E6E84, 0x4451DBED, 0x0C03D7D7, 0x398540DD, 0xBDC56DB1, 0x29555DDF ,0x47B64FF0,
0x3DF87F32, 0x4697A951, 0x78FFBEF0, 0xA71F8CBD, 0xC449842F, 0x036EDD7C, 0x4E020585, 0xFB39FB64, 
0x4FF1CEC2, 0x7D3A52FB, 0xF8A2D60B, 0x1FD68B15, 0x092A6BD6, 0x2386376D, 0xCCFC9C10 ,0xB8257024,
0xC1A1FDED, 0x186DD915, 0xA0AC5EFE, 0x5363D067, 0x2507A9F2, 0xADD4BC69, 0xFC266ABB, 0x835F251B, 
0x9FA61759, 0x071198C9, 0x1000275A, 0xC7883CC7, 0xF3C7AB76, 0x20E052FD, 0xE3AA85F3 ,0x042B74AA
};

// Size of the array write_in_pattern[] in number of uint32s. This number is supplied to memory read/write functions used during DDR PHY training.
//#define DQ_TRAINING_PATTERN_SIZE (sizeof(write_in_pattern) / sizeof(uint32))

#define NUM_FIXED_PATTERNS 22

uint64 fixed_patterns[NUM_FIXED_PATTERNS] =
{
    0x0000000000000000,
    0x0000000000000000,
    0xFF00FF00FF00FF00,
    0x00FF00FF00FF00FF,
    0xF00FF00FF00FF00F,
    0x0FF00FF00FF00FF0,
    0xF0F1F0F1F0F1F0F1,
    0xF1F0F1F0F1F0F1F0,
    0xAA55AA55AA55AA55,
    0x55AA55AA55AA55AA,
    0x5AA55AA55AA55AA5,
    0xA55AA55AA55AA55A,
    0x5A5B5A5B5A5B5A5B,
    0x5B5A5B5A5B5A5B5A,
    0xFE01FE0101FE01FE,
    0xFD02FD0202FD02FD,
    0xFB04FB0404FB04FB,
    0xF708F70808F708F7,
    0xEF10EF1010EF10EF,
    0xDF20DF2020DF20DF,
    0xBF40BF4040BF40BF,
    0x7F807F80807F807F,
};

#define NUM_DESIGN_PATTERNS 2

uint64 design_patterns[NUM_DQ_PCH][NUM_DESIGN_PATTERNS] =
{
    {
        0x0102040810204080,
        0xFEFDFBF7EFDFBF7F,
    },
    {
        0x0102040810204080,
        0xFEFDFBF7EFDFBF7F,
    },
    {
        0x0102040810204080,
        0xFEFDFBF7EFDFBF7F,
    },
    {
        0x0102040810204080,
        0xFEFDFBF7EFDFBF7F,
    },
};

uint64 pseudo_random_data_seeds[NUM_DQ_PCH] =
{
    0xFEDCBA9876543210,
    0xFEDCBA9876543210,
    0xFEDCBA9876543210,
    0xFEDCBA9876543210,
};
#endif

//================================================================================================//
// MR write vref value to one die at a time.
//================================================================================================//
/*
void DDRSS_MR_Write_per_die (DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 MR_addr, uint8 MR_data_die1, uint8 MR_data_die2)
{
    // We write the die2 value to both dies first. Then, we mask out die2 and write the die1 value.
    BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), MR_addr, MR_data_die2);
    HWIO_OUTXF2 (REG_OFFSET_DPE(ch), DPE_CONFIG_13, LP4_CHB_DISABLE, LP4_CHA_DISABLE, 1, 0);
    HWIO_OUTX (REG_OFFSET_DPE(ch), DPE_CONFIG_4, 1);

    BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), MR_addr, MR_data_die1);
    HWIO_OUTXF2 (REG_OFFSET_DPE(ch), DPE_CONFIG_13, LP4_CHB_DISABLE, LP4_CHA_DISABLE, 0, 0);
    HWIO_OUTX (REG_OFFSET_DPE(ch), DPE_CONFIG_4, 1);
    
}
*/
//================================================================================================//
// MR write vref value to one die at a time.
//================================================================================================//
void DDRSS_MR_Write_on_die (DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 MR_addr, uint8 MR_data,uint8 die)
{ 
    //enabling just the “die”
    HWIO_OUTXF2 ( REG_OFFSET_DPE(ch) , DPE_CONFIG_13, LP4_CHB_DISABLE, LP4_CHA_DISABLE, (1-die), die);
    HWIO_OUTX   ( REG_OFFSET_DPE(ch) , DPE_CONFIG_4 , 1 );//load
    HWIO_OUTX   ( REG_OFFSET_DPE(ch) , DPE_CONFIG_4 , 0 );
    
    BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), MR_addr, MR_data);
    //enabling both die
    HWIO_OUTXF2 ( REG_OFFSET_DPE(ch) , DPE_CONFIG_13 , LP4_CHB_DISABLE, LP4_CHA_DISABLE, 0, 0);
    HWIO_OUTX   ( REG_OFFSET_DPE(ch) , DPE_CONFIG_4 , 1 ); //load
    HWIO_OUTX   ( REG_OFFSET_DPE(ch) , DPE_CONFIG_4 , 0 );
}

#if DSF_PXI_TRAINING_EN
//calculate rd_data_en timing 
void Calculate_RCW_PXI(DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint32 curr_clk_khz)
{
    uint8 phase = 0;
    uint8 byte = 0;
    uint8 table_entry = 0;
    uint8 phase_start_p0 = 0;
    uint8 phase_start_p1 = 0;
    uint8 table_entry_start_p0 = 0;
    uint8 table_entry_start_p1 = 0;
    
    uint8 tdqsck_bimc_delay_p0[4]  = {0};  //4 bytes per beat
    uint8 tdqsck_bimc_delay_p1[4]  = {0};  //4 bytes per beat
    uint8 pxi_table_start_data[4][3][2] = {{{0}}};  //4 bytes per beat, 3 entries per byte, phase
    uint32 pxi_table_entry[3] = {0};  //3 entries per table
    
    uint32 curr_period_ps = 0;
    uint8 rcw_freq_indx = 0;
    
    // Training data structure pointer
    training_data *training_data_ptr;
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
    
    curr_period_ps = CONVERT_CYC_TO_PS / curr_clk_khz;

    for (rcw_freq_indx = 0; rcw_freq_indx < ddr->misc.ddr_num_clock_levels; rcw_freq_indx++)
    { 
        if ((ddr->misc.clock_plan[rcw_freq_indx].clk_freq_in_khz) == curr_clk_khz)
        {
            break;
        }
    }

    for (byte = 0; byte < 4; byte ++)
    {
        tdqsck_bimc_delay_p0[byte] = (training_data_ptr->results.rcw.bimc_tDQSCK[rcw_freq_indx][ch][cs][byte]*100) / curr_period_ps;

        if (curr_clk_khz > 1800000)
        {
            if (tdqsck_bimc_delay_p0[byte] <= 2)
            {
                tdqsck_bimc_delay_p0[byte] = 0;
            }
            else
            {
                tdqsck_bimc_delay_p0[byte] -= 2;
            }
        }
        else if (curr_clk_khz > 1300000)
        {
            if (tdqsck_bimc_delay_p0[byte] <= 1)
            {
                tdqsck_bimc_delay_p0[byte] = 0;
            }
            else
            {
                tdqsck_bimc_delay_p0[byte] -= 1;
            }
        }
        else if (curr_clk_khz > 1200000)
        {
            if (tdqsck_bimc_delay_p0[byte] <= 2)
            {
                tdqsck_bimc_delay_p0[byte] = 0;
            }
            else
            {
                tdqsck_bimc_delay_p0[byte] -= 2;
            }
        }
        else if (curr_clk_khz > 1000000)
        {
            if (tdqsck_bimc_delay_p0[byte] <= 1)
            {
                tdqsck_bimc_delay_p0[byte] = 0;
            }
            else
            {
                tdqsck_bimc_delay_p0[byte] -= 1;
            }
        }

        tdqsck_bimc_delay_p1[byte] = tdqsck_bimc_delay_p0[byte] + 1;
    
        if (tdqsck_bimc_delay_p0[byte] >= 4)
        {    
            pxi_table_start_data[byte][2][0] = 1;
            pxi_table_start_data[byte][2][1] = 1;
        }
        else
        {
            phase_start_p0 = tdqsck_bimc_delay_p0[byte] & 0x00000001;
            phase_start_p1 = tdqsck_bimc_delay_p1[byte] & 0x00000001;
            table_entry_start_p0 = tdqsck_bimc_delay_p0[byte] >> 1;
            table_entry_start_p1 = tdqsck_bimc_delay_p1[byte] >> 1;
            pxi_table_start_data[byte][table_entry_start_p0][phase_start_p0] = 1;
            pxi_table_start_data[byte][table_entry_start_p1][phase_start_p1] = 1;
        }
    }
            
    for (table_entry = 0; table_entry < 3; table_entry++)
    {    
        for (byte = 0; byte < 4; byte++)
        {
            for (phase = 0; phase < 2; phase++)
            {
                pxi_table_entry[table_entry] += (pxi_table_start_data[byte][table_entry][phase] << (byte + 4*phase));
            }
        }
    
        pxi_table_entry[table_entry] = pxi_table_entry[table_entry] << 13;  //rd_data_en = bits 13:20
    }
    
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_CTL_PATTERN_TABLE1_n, 13, pxi_table_entry[0]);
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_CTL_PATTERN_TABLE1_n, 14, pxi_table_entry[1]);
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_CTL_PATTERN_TABLE1_n, 15, pxi_table_entry[2]);
          
}

//write PXI table data
void Write_PXI_Table_Data(uint32 base_address, uint32* table_data, uint8 table_depth)
{
    uint8 reg = 0;

    for (reg = 0; reg < table_depth; reg++)
    {
        out_dword(base_address + (reg*4), table_data[reg]);
    }
}

//Fill All PXI tables for PXI Operation, wr_rd = 0 for write, 1 for read, 2 for both
void Initialize_PXI_Tables(DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 wr_rd, uint8 dbi)
{
    uint32 curr_clk_khz = 0;
    curr_clk_khz = ddr->misc.current_clk_in_kHz;

    if (wr_rd == 1 || wr_rd == 2)
    {
        //Fill RD task
        if (dbi)
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_TASK_TABLEn, 0, 0x00000100);  //fixed
        }
        else
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_TASK_TABLEn, 0, 0x00000200);  //fixed byte replicate
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_TASK_TABLEn, 1, 0x00002100);  //prbs
        }
  
        //Fill RD rdata
        if (dbi)
        {
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_RD_RDATA_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), rd_rdata_table_dbi, NUM_RD_RDATA);
        }
        else
        {
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_RD_RDATA_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), wr_wdata_table, NUM_RD_RDATA);
        }
    }
    
    if (wr_rd == 0 || wr_rd == 2)
    {
        //Fill WR payload
        if (curr_clk_khz < 300000)
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 0, 0x02119000);
        }
        else if (curr_clk_khz < 1000000)
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 0, 0x0211B000);
        }
        else if (curr_clk_khz < 1100000)
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 0, 0x0211C000);
        }
        else if (curr_clk_khz < 1300000)
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 0, 0x0211D000);
        }
        else if (curr_clk_khz < 1800000)
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 0, 0x0211E000);
        }
        else
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 0, 0x0211F000);
        }

        //Fill WR task
        if (dbi)
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_TASK_TABLEn, 0, 0x00000100);  //fixed
        }
        else
        {
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_TASK_TABLEn, 0, 0x00000200);  //fixed byte replicate
            HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_TASK_TABLEn, 1, 0x00002100);  //prbs
        }

        //Fill WR wdata
        if (dbi)
        {
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_WR_WDATA_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), wr_wdata_table_dbi, NUM_WR_WDATA);
        }
        else
        {
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_WR_WDATA_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), wr_wdata_table, NUM_WR_WDATA);
        }

        //Fill WR DMDBI
        if (dbi)
        {
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_WR_DMDBI_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), wr_dmdbi_table_dbi, NUM_WR_DMDBI);
        }
        else
        {
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_WR_DMDBI_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), wr_dmdbi_table, NUM_WR_DMDBI);
        }
    }
      
    //Fill PHY CTRL payload
    if (curr_clk_khz < 300000)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 0, 0x00115000);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 10, 0x07117000);
    }
    else if (curr_clk_khz < 1000000)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 0, 0x00117000);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 10, 0x07119000);  // was 0x0711A000
    }
    else if (curr_clk_khz < 1100000)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 0, 0x00118000);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 10, 0x0711A000);
    }
    else if (curr_clk_khz < 1300000)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 0, 0x00119000);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 10, 0x0711F000);
    }
    else if (curr_clk_khz < 1800000)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 0, 0x0011A000);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 10, 0x07121000);
    }
    else
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 0, 0x0011B000);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_PAYLOAD_TABLEn, 10, 0x07124000);
    }

#if DSF_RCW_TRAINING_EN    
    //Fill RCW calculated data
    if (curr_clk_khz > 1000000)
    {
        if (wr_rd == 1 || wr_rd == 2)
        {
            Calculate_RCW_PXI(ddr, ch, cs, curr_clk_khz);
        }
    }
#endif

    //Fill PHY_CTRL_PAT_2
    if (cs)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_CTL_PATTERN_TABLE2_n, 31, 0x10000200);
    }
    else
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_PHY_CTRL_CTL_PATTERN_TABLE2_n, 31, 0x0F800200);
    }
}

#else
//================================================================================================//
// Generate x8 training data from fixed patterns and pseudo-random data seed
// uint64* x8_training_data - pointer to x8 data to create
// uint64* seed_ptr - pointer to seed for pseudo-random data generation
//================================================================================================//
void DDRSS_Generate_x8_Training_Data(uint64* x8_training_data, uint64 seed)
{
    uint8 pattern = 0, index = 0;
    
    // Load fixed patterns
    for(pattern = 0; pattern < NUM_FIXED_PATTERNS; pattern++)
    {
        x8_training_data[index] = fixed_patterns[pattern];
        index++;
    }
    
    // Fill remainder with pseudo-random data
    while(index < (DQ_TRAINING_PATTERN_SIZE / sizeof(uint64)))
    {
        x8_training_data[index] = seed;
        seed = (seed >> 1) ^ (-(seed & (uint64)0x00000001) & (uint64)0xf0f0f0f0f0f0f0f0);
        index++;
    }
}

//================================================================================================//
// Populate training data write buffer
// uint8 x8_training_data[NUM_DQ_PCH][DQ_TRAINING_PATTERN_SIZE] - x8 training data per byte
// uint8 bus_width_pch - width of DDR data bus per channel
//================================================================================================//
void DDRSS_Populate_Write_Buffer(uint8 x8_training_data[NUM_DQ_PCH][DQ_TRAINING_PATTERN_SIZE], uint8 bus_width_pch)
{
    uint8* pBuffer = (uint8*)&write_in_pattern;
    uint8 byte = 0;
    uint16 beat = 0, index = 0;

    // Load x8 training data into write buffer
    for(beat = 0; beat < DQ_TRAINING_PATTERN_SIZE; beat++)
    {
        for(byte = 0; byte < (bus_width_pch / 8); byte++)
        {
            pBuffer[index] = x8_training_data[byte][beat];
            index++;
        }
    }
}

//================================================================================================//
// Generate x8 training data and populate write buffer
// uint8 bus_width_pch - width of DDR data bus per channel
//================================================================================================//
void DDRSS_Create_Training_Data(uint8 bus_width_pch)
{
    uint8 byte = 0, pattern = 0;
    uint8 x8_training_data[NUM_DQ_PCH][DQ_TRAINING_PATTERN_SIZE] = {{0}};
    
    for(byte = 0; byte < (bus_width_pch / 8); byte++)
    {
        // Insert design patterns
        for(pattern = 0; pattern < NUM_DESIGN_PATTERNS; pattern++)
        {
            fixed_patterns[pattern] = design_patterns[byte][pattern];
        }
        
        DDRSS_Generate_x8_Training_Data((uint64*)&x8_training_data[byte], pseudo_random_data_seeds[byte]);
    }
    
    DDRSS_Populate_Write_Buffer(x8_training_data, bus_width_pch);
}
#endif

#if DSF_PXI_TRAINING_EN
//================================================================================================//
// Memory write
//================================================================================================//
void DDRSS_mem_write_PXI (DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 dbi, uint8 prbs)
{
    uint32 mr3_read_value    = 0;
    uint32 mr3_write_value   = 0;
    uint32 mr3_mask_value    = 0x7F;
    uint8  curr_params_idx = 0;

    uint32 curr_clk_khz = 0;
    curr_clk_khz = ddr->misc.current_clk_in_kHz;
    
    
    curr_params_idx = BIMC_Freq_Switch_Params_Index (ddr, curr_clk_khz);
    
    if (dbi == 0x0)
    {
        //turn off WR DBI
        mr3_read_value = ddr->extended_cdt_runtime.bimc_freq_switch[curr_params_idx].MR3;
        mr3_write_value = mr3_read_value & mr3_mask_value;
        //channel, ca one-hot
        BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_3, mr3_write_value);
    }
    
    HWIO_OUTXF (REG_OFFSET_DTTS(ch), DTTS_CFG_SW_PAYLOAD_START_ADDR, SW_CTRL_PXI_PL_START_ADDR, 0x00);
    
    if (cs)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x08001200); //CKE0 high R1
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x09002000); //Activate - addr0 R1
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x0B002101); //Write - addr0 R1
    } 
    else
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x00001200); //CKE0 high R0
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x01002000); //Activate - addr0 R0
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x03002101); //Write - addr0 R0
    }

    if (prbs)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 1, 0x0180001F);  //write PRBS generated data and repeat 31 times
    }
    else
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 1, 0x0080001F);  //write fixed table data and repeat 31 times
    }

    //Fill WR GPREG
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_GPREG_TABLEn, 0, prbs_seeds[0]);
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_GPREG_TABLEn, 1, prbs_seeds[1]);
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_GPREG_TABLEn, 2, prbs_seeds[2]);
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_GPREG_TABLEn, 3, prbs_seeds[3]);
                    
    //request control of bus
    HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_DTTS_DDR_BUS_REQ_CTL, 0x00000033);
        
    while (HWIO_INXF (REG_OFFSET_DTTS(ch), DTTS_CFG_DDR_BUS_STATUS , DDR_BUS_ACK) == 0);
    
    //start PXI: CA, WR, PHY_CTRL
    HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CTL, 0x0000000D);
                                    
    
    //wait for all tables to go idle
    while ((HWIO_INX (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_STATUS) & 0x0000000F) != 0x0000000F);
    
    //give back control of bus
    HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_DTTS_DDR_BUS_REQ_CTL, 0x00000000);
    
    if (dbi == 0x0)
    {
        //turn on WR DBI
        BIMC_MR_Write (CH_1HOT(ch), CS_1HOT(cs), JEDEC_MR_3, mr3_read_value);
    }
}

#else
//================================================================================================//
// Memory write
//================================================================================================//
void DDRSS_mem_write (DDR_STRUCT *ddr, uint8 ch, uint8 cs)
{
   ddr_mem_copy (write_in_pattern, (uint32 *)(size_t)training_address[ch][cs], DQ_TRAINING_PATTERN_SIZE, 1);
}
#endif



uint16 DDRSS_dq_remapping (uint8 ch, PHY_BUS dq, uint8 pattern)
{
    uint8  bit;
    uint16 return_data = 0;    
    uint8  bit_data = 0;
    
    for (bit = 0; bit < 8; bit ++)
    {
        bit_data = (pattern >> bit) & 0x1;
        return_data = return_data | (bit_data << bit_remapping_bimc2phy_DQ [bit]);        
    }
    
    return return_data;
}

#if DSF_PXI_TRAINING_EN
//================================================================================================//
// Memory read with results per byte for RD training with Phase.
// This function will do a memory read and report pass/fail per BYTE against the expected pattern
//================================================================================================//
uint8 *DDRSS_mem_read_per_byte_phase_PXI (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq,  uint8 phase, uint8 prbs)
{
    int     word_x          = 0;
    uint8   byte            = 0;
  //uint8   byte_remap      = 0;
    uint32  fail_in_word[3] = {0,0,0};

    uint8  (*fail_flag_per_byte_ptr) = fail_flag_per_byte;

    // Reset fail_flag_per_byte_ptr
    for (byte = 0; byte < dq; byte++)
    {
      fail_flag_per_byte_ptr[byte]  = 0;
    }
    
    HWIO_OUTXF (REG_OFFSET_DTTS(ch), DTTS_CFG_SW_PAYLOAD_START_ADDR, SW_CTRL_PXI_PL_START_ADDR, 0x0A);

    if (cs)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x08001200); //CKE0 high R1
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x09002000); //Activate - addr0 R1
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x0D002101); //read - addr0 R1
    }
    else
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x00001200); //CKE0 high R0
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x01002000); //Activate - addr0 R0
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x05002101); //read - addr0 R0
    }

    if (prbs)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 0, 0x10000000);  //clear error results
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 1, 0x0180001F);  //read PRBS generated data and repeat 31 times
    }
    else
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 0, 0x10000000);  //clear error results 
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 1, 0x0080001F);  //read fixed table data and repeat 31 times
    }

        //Fill RD GPREG
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_GPREG_TABLEn, 0, prbs_seeds[0]);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_GPREG_TABLEn, 1, prbs_seeds[1]);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_GPREG_TABLEn, 2, prbs_seeds[2]);
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_GPREG_TABLEn, 3, prbs_seeds[3]);
    
        //request control of bus
        HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_DTTS_DDR_BUS_REQ_CTL, 0x00000033);

        //wait for control to be granted
        while (HWIO_INXF (REG_OFFSET_DTTS(ch), DTTS_CFG_DDR_BUS_STATUS , DDR_BUS_ACK) == 0);

        //start PXI: CA, PHY_CTRL, RD
        HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CTL, 0x0000000B);
        
        //wait for all tables to go idle
        while ((HWIO_INX (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_STATUS) & 0x0000000F) != 0x0000000F);

        //give back control of bus
        HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_DTTS_DDR_BUS_REQ_CTL, 0x00000000);

        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////      

    if(dq==2)
    {
        for (word_x=0;word_x <4;word_x++)
        {
            fail_in_word[0] |= HWIO_INXI (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_RD_ELOG_TABLE_RD_ONLYn,word_x);
        }
        fail_in_word[1] =   fail_in_word[0];
        fail_in_word[1] =   fail_in_word[1] >> 16;
        fail_in_word[0] =   fail_in_word[1] &  0x0000FFFF;
    }
    else if (dq==4)
    {
        for (word_x=0;word_x <4;word_x+=2)//even
        {
            fail_in_word[0] |= HWIO_INXI (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_RD_ELOG_TABLE_RD_ONLYn,word_x);
        }
        for (word_x=1;word_x <4;word_x+=2)//odd
        {
            fail_in_word[1] |= HWIO_INXI (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_RD_ELOG_TABLE_RD_ONLYn,word_x);
        }

    }
    fail_in_word[2] =   fail_in_word[1] |  fail_in_word[0];
//=====================================================================================================
    for(byte=0;byte<dq;byte++)
    {
        //byte_remap = byte_remapping_table[ch][byte];
        if(fail_in_word[phase]&0xFF)
        {
            //fail_flag_per_byte_ptr[byte_remap]=1;
            fail_flag_per_byte_ptr[byte]=1;
        }
        fail_in_word[phase]=fail_in_word[phase]>>8;
    }
    return (fail_flag_per_byte_ptr);    
}

#else
//================================================================================================//
// Memory read with results per byte for RD training with Phase.
// This function will do a memory read and report pass/fail per BYTE against the expected pattern
//================================================================================================//
//=====================================================================================================
uint8 *DDRSS_mem_read_per_byte_phase     (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 phase)
{
    int     word_x          = 0;
    uint8   byte            = 0;
  //uint8   byte_remap      = 0;
    uint32  fail_in_word[3] = {0,0,0};

//=====================================================================================================
    uint32 read_back_pattern[DQ_TRAINING_PATTERN_SIZE] __attribute__((aligned(8))) =  {0};
    uint8   (*fail_flag_per_byte_ptr) = fail_flag_per_byte;
    for (byte = 0; byte <dq; byte++)
    {
        fail_flag_per_byte_ptr[byte]  = 0;
    }
//=====================================================================================================
    ddr_mem_copy ((uint32 *)(size_t)training_address[ch][cs], read_back_pattern, DQ_TRAINING_PATTERN_SIZE, 1);
//=====================================================================================================
    if(dq==DQ)
    {
        for (word_x=0;word_x <DQ_TRAINING_PATTERN_SIZE;word_x++)
        {
            fail_in_word[0] |= (uint32) (write_in_pattern[word_x] ^ read_back_pattern[word_x]);
        }
        fail_in_word[1] =   fail_in_word[0];
        fail_in_word[1] =   fail_in_word[1] >> 16;
		fail_in_word[0] =   fail_in_word[0] &  0x0000FFFF;
    }
    /*else if (dq==DQ_8998)
    {
        for (word_x=0;word_x <DQ_TRAINING_PATTERN_SIZE;word_x+=2)//even
        {
            fail_in_word[0] |= (uint32) (write_in_pattern[word_x] ^ read_back_pattern[word_x]) ;
        }
        for (word_x=1;word_x <DQ_TRAINING_PATTERN_SIZE;word_x+=2)//odd
        {
            fail_in_word[1] |= (uint32) (write_in_pattern[word_x] ^ read_back_pattern[word_x]) ;
        }

    }*/
    fail_in_word[2] =   fail_in_word[1] |  fail_in_word[0];
//=====================================================================================================
    for(byte=0;byte<dq;byte++)
    {
        //byte_remap = byte_remapping_table[ch][byte];
        if(fail_in_word[phase]&0xFF)
        {
            //fail_flag_per_byte_ptr[byte_remap]=1;
            fail_flag_per_byte_ptr[byte]=1;
        }
        fail_in_word[phase]=fail_in_word[phase]>>8;
    }
    return (fail_flag_per_byte_ptr);
} 
//=====================================================================================================


#endif


#if DSF_PXI_TRAINING_EN
//================================================================================================//
// Memory read with results per byte for RD training with Phase.
// This function will do a memory read and report pass/fail per BYTE against the expected pattern
//================================================================================================//
#define PRBS_PATTERN_CNT 8
uint8 *DDRSS_mem_read_per_byte_DBI_phase_PXI (DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 read_test_loop_cnt, uint8 phase)
{
    uint32 mask_per_byte   = 0;
    uint32 beat            = 0;
    uint32 compare_pattern = 0;
    uint8  byte            = 0;
    uint8  byte_remap      = 0;
    uint8  loop            = 0;
    uint8  (*fail_flag_per_byte_ptr) = fail_flag_per_byte;
    uint32 temp_pattern    = 0;

    uint8 pattern = 0, index = 0, byte_shft = 0, ones = 0, bit = 0, dbi_signal = 0;
    uint64 seed = 0xFEDCBA9876543210, byte_data = 0, dbi_data = 0;

    // Reset fail_flag_per_byte_ptr
    for (byte = 0; byte < NUM_DQ_PCH; byte++)
    {
      fail_flag_per_byte_ptr[byte]  = 0;
    }
   
    // Use data tables
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_WR_PAYLOAD_TABLEn, 1, 0x00800000);  //write fixed table data
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 0, 0x10000000);  //clear error results 
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 1, 0x00800000);  //read fixed table data

    for (loop = 0; loop < read_test_loop_cnt; loop++)
    {
        for (pattern = 0; pattern < PRBS_PATTERN_CNT; pattern++)
        {
            //request control of bus
            HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_DTTS_DDR_BUS_REQ_CTL, 0x00000033);

            //wait for control to be granted
            while (HWIO_INXF (REG_OFFSET_DTTS(ch), DTTS_CFG_DDR_BUS_STATUS , DDR_BUS_ACK) == 0);
            
            // update pattern
            index = 0;
            while(index < (sizeof(wr_wdata_table_dbi) / sizeof(uint64)))
            {
                dbi_data = 0;
                dbi_signal = 0;
                
                // Convert from seed to DBI signal and DBI data
                for(byte = 0; byte < 8; byte++)
                {
                    byte_shft = byte * 8;
                    byte_data = (seed >> byte_shft) & 0xFF;
                    
                    ones = 0;
                    for(bit = 0; bit < 8; bit++)
                    {
                        ones += (byte_data >> bit) & 0x1;
                    }
                    
                    if(ones > 4)
                    {
                        dbi_data |= (~byte_data & 0xFF) << byte_shft;
                        dbi_signal |= 1 << byte;
                    }
                    else
                    {
                        dbi_data |= byte_data << byte_shft;
                    }
                }
                
                ((uint64*)wr_wdata_table_dbi)[index] = dbi_data;
                ((uint64*)rd_rdata_table_dbi)[index] = seed;
                ((uint8*)wr_dmdbi_table_dbi)[(4 * (index / 2)) + (index % 2)] = dbi_signal;
                
                // Generate next LFSR64 data
                seed = (seed >> 1) ^ (-(seed & (uint64)0x00000001) & (uint64)0xf0f0f0f0f0f0f0f0);
                index++;
            }
            
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_WR_WDATA_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), wr_wdata_table_dbi, NUM_WR_WDATA);
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_WR_DMDBI_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), wr_dmdbi_table_dbi, NUM_WR_DMDBI);
            Write_PXI_Table_Data(HWIO_DTTS_CFG_PXI_RD_RDATA_TABLEn_ADDR(REG_OFFSET_DTTS(ch), 0), rd_rdata_table_dbi, NUM_RD_RDATA);

            if (cs)
            {
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x08001200); //CKE0 high R1
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x09002000); //Activate - addr0 R1
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x0B002101); //Write - addr0 R1
            } 
            else
            {
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x00001200); //CKE0 high R0
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x01002000); //Activate - addr0 R0
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x03002101); //Write - addr0 R0
            }

            // set PHY CTRL payload pointer to write data
            HWIO_OUTXF (REG_OFFSET_DTTS(ch), DTTS_CFG_SW_PAYLOAD_START_ADDR, SW_CTRL_PXI_PL_START_ADDR, 0x00);

            //start PXI: CA, WR, PHY_CTRL
            HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CTL, 0x0000000D);
            
            //wait for all tables to go idle
            while ((HWIO_INX (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_STATUS) & 0x0000000F) != 0x0000000F);
    
            if (cs)
            {
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x08001200); //CKE0 high R1
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x09002000); //Activate - addr0 R1
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x0D002101); //read - addr0 R1
            }
            else
            {
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x00001200); //CKE0 high R0
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x01002000); //Activate - addr0 R0
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x05002101); //read - addr0 R0
            }

            // set PHY CTRL payload pointer to read data
            HWIO_OUTXF (REG_OFFSET_DTTS(ch), DTTS_CFG_SW_PAYLOAD_START_ADDR, SW_CTRL_PXI_PL_START_ADDR, 0x0A);

            //start PXI: CA, PHY_CTRL, RD
            HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CTL, 0x0000000B);
        
            //wait for all tables to go idle
            while ((HWIO_INX (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_STATUS) & 0x0000000F) != 0x0000000F);
        
            //give back control of bus
            HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_DTTS_DDR_BUS_REQ_CTL, 0x00000000);
            
            // modify read payload table to not reset fail data
            if (pattern == 0)
            {
                //rd_payload_table[1] = 0x00800000;
                HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 0, 0x00000000);  // don't clear error results
            }
        }
        // restore read payload table to reset fail data
        //rd_payload_table[1] = 0x10800000;
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 0, 0x10000000);  //clear error results


        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////      

        for (beat = 0; beat < 4; beat++)
        {
            if ((phase == (beat & 0x1)) || (phase == 0x2))
            {
                // temp_pattern records the position of failed bits
                temp_pattern |= HWIO_INXI (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_RD_ELOG_TABLE_RD_ONLYn,beat);

                mask_per_byte = 0xFF;
                for (byte = 0; byte < NUM_DQ_PCH; byte++)
                {
                    // compare_pattern records the positions where the whole byte is inverted
                    compare_pattern |= (((temp_pattern & mask_per_byte) == mask_per_byte) ? mask_per_byte : 0);
                    mask_per_byte = mask_per_byte << 8;
                }
                // If failure occurs on all bits, jump out of the loop to save time 
                if (compare_pattern == 0xFFFFFFFF)
                    break;
            }
        }

        mask_per_byte = 0xFF;
        for (byte = 0; byte < NUM_DQ_PCH; byte++)
        {
            byte_remap = byte_remapping_table[ch][byte];

            // Only accumulates the specific byte compare results
            fail_flag_per_byte_ptr[byte_remap] |= (((compare_pattern & mask_per_byte) == 0) ? 0 : 1);
            // Mask shift for the next byte
            mask_per_byte = mask_per_byte << 8;
        }
    }
    
    return fail_flag_per_byte_ptr;
}

#else
//================================================================================================//
// Memory read with results per byte for RD training with Phase.
// This function will do a memory read and report pass/fail per BYTE against the expected pattern
//================================================================================================//
uint8 *DDRSS_mem_read_per_byte_DBI_phase (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 read_test_loop_cnt, uint8 phase)
{
   uint32 read_back_pattern[DQ_TRAINING_PATTERN_SIZE] __attribute__((aligned(8))) =  {0};
   
   uint32 mask_per_byte            = 0;
   uint32 compare_mask             = 0;
   uint32 beat                     = 0;
   uint32 compare_pattern          = 0;
   uint8  byte                     = 0;
   uint8  byte_remap               = 0;
   uint8  loop                     = 0;
   uint32 temp_pattern             = 0;

   uint8  (*fail_flag_per_byte_ptr) = fail_flag_per_byte;

   // Reset fail_flag_per_byte_ptr
   for (byte = 0; byte < dq; byte++)
   {
      fail_flag_per_byte_ptr[byte]  = 0;
   }

   for (loop = 0; loop < read_test_loop_cnt; loop++)
   {
      //ddr_mem_read 
      ddr_mem_copy ((uint32 *)(size_t)training_address[ch][cs], read_back_pattern, DQ_TRAINING_PATTERN_SIZE, 1);
      
      //ddr_mem_read       
      compare_pattern = 0xFFFFFFFF;

      // Compare each beat for pass/fail
      for (beat = 0; beat < DQ_TRAINING_PATTERN_SIZE; beat++)
      {
        compare_mask  = 0xFFFFFFFF;
        
        // Determine phase mask 
        if (dq == NUM_DQ_PCH)
        {
          if (phase == (beat & 0x1))
          {            
            compare_mask = 0x00000000;
          }
        }
        else if (phase != 0x3)
        {
          if (phase == 0x1)
          {            
            compare_mask = 0x0000FFFF;
          }
          else
          {
            compare_mask = 0xFFFF0000;
          }
        }

        // temp_pattern records the position of failed bits
        temp_pattern = (read_back_pattern[beat] ^ write_in_pattern[beat]) & compare_mask;// & global_bit_mask;       
        
        mask_per_byte            = 0xFF;
        // only count failures where the whole byte is inverted
        for (byte = 0; byte < dq; byte++)
        {
          // compare_pattern records the positions where the whole byte is inverted
          compare_pattern |= (((temp_pattern & mask_per_byte) == mask_per_byte) ? mask_per_byte : 0);
          mask_per_byte = mask_per_byte << 8;
        }
        
        // If failure occurs on all bytes, jump out of the loop to save time
        if ((compare_pattern != 0) && (compare_pattern == compare_mask))
        break;  
              
      }

      // Set byte mask to accumulate results
      if (dq == NUM_DQ_PCH)
      {
        mask_per_byte            = 0xFF;
      }
      else
      {  
        mask_per_byte            = 0xFF00FF;    
      }
      
      for (byte = 0; byte < dq; byte++)
      {
         byte_remap = byte_remapping_table[ch][byte];

         // Only accumulates the specific byte compare results
         fail_flag_per_byte_ptr[byte_remap] |= (((compare_pattern & mask_per_byte) == 0) ? 0 : 1);
         // Mask shift for the next byte
         mask_per_byte = mask_per_byte << 8;
      }
      
      // Sum the upper bytes with the lower bytes
      if (dq != NUM_DQ_PCH)
      {
        for (byte = 0; byte < dq; byte++)
        {
          byte_remap = byte_remapping_table[ch][byte];
          fail_flag_per_byte_ptr[byte_remap] |= fail_flag_per_byte_ptr[byte_remap+2];
        }
      }      
   }

   return fail_flag_per_byte_ptr;
}

#endif

#if DSF_PXI_TRAINING_EN
//================================================================================================//
// Memory read with results per bit
// This function will do a memory read and report pass/fail per BIT against the expected pattern
//================================================================================================//

uint32 DDRSS_mem_read_per_bit_phase_PXI    (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 compare_result_acc[NUM_DQ_PCH][PINS_PER_PHY], uint8 phase, uint8 prbs)
{
    int     word_x          = 0;
    uint8   byte            = 0;
    uint8   bit_x           = 0;
    uint8   remapped_bit_x  = 0;
    uint32  fail_in_word[3] = {0,0,0};

    HWIO_OUTXF (REG_OFFSET_DTTS(ch), DTTS_CFG_SW_PAYLOAD_START_ADDR, SW_CTRL_PXI_PL_START_ADDR, 0x0A);
    if (cs)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x08001200); //CKE0 high R1
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x09002000); //Activate - addr0 R1
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x0D002101); //read - addr0 R1
    }
    else
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 0, 0x00001200); //CKE0 high R0
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 1, 0x01002000); //Activate - addr0 R0
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CA_TASK_TABLEn, 2, 0x05002101); //read - addr0 R0
    }
    if (prbs)
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 0, 0x10000000);  //clear error results
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 1, 0x0180001F);  //read PRBS generated data and repeat 31 times
    }
    else
    {
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 0, 0x10000000);  //clear error results 
        HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_PAYLOAD_TABLEn, 1, 0x0080001F);  //read fixed table data and repeat 31 times
    }

    //Fill RD GPREG
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_GPREG_TABLEn, 0, prbs_seeds[0]);
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_GPREG_TABLEn, 1, prbs_seeds[1]);
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_GPREG_TABLEn, 2, prbs_seeds[2]);
    HWIO_OUTXI (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_RD_GPREG_TABLEn, 3, prbs_seeds[3]);
    //request control of bus
    HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_DTTS_DDR_BUS_REQ_CTL, 0x00000033);
    //wait for control to be granted
    while (HWIO_INXF (REG_OFFSET_DTTS(ch), DTTS_CFG_DDR_BUS_STATUS , DDR_BUS_ACK) == 0);
    //start PXI: CA, PHY_CTRL, RD
    HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_PXI_CTL, 0x0000000B);
    //wait for all tables to go idle
    while ((HWIO_INX (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_STATUS) & 0x0000000F) != 0x0000000F);
    //give back control of bus
    HWIO_OUTX (REG_OFFSET_DTTS(ch), DTTS_CFG_DTTS_DDR_BUS_REQ_CTL, 0x00000000);
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////      

//   if(dq==DQ_8997)
//    {
//        for (word_x=0;word_x <4;word_x++)// 4 => pattern size
//        {
//            fail_in_word[0] |= HWIO_INXI (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_RD_ELOG_TABLE_RD_ONLYn,word_x);
//        }//for
//        fail_in_word[1] =   fail_in_word[0];
//        fail_in_word[1] =   fail_in_word[1] >> 16;
//        fail_in_word[0] =   fail_in_word[1] &  0x0000FFFF;
//    }//dq==dq_8997
//    else if (dq==DQ_8998)
//    {
        for (word_x=0;word_x <4;word_x+=2)//even  // 4 => pattern size
        {
            fail_in_word[0] |= HWIO_INXI (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_RD_ELOG_TABLE_RD_ONLYn,word_x) ;
        }
        for (word_x=1;word_x <4;word_x+=2)//odd  // 4 => pattern size
        {
            fail_in_word[1] |= HWIO_INXI (REG_OFFSET_DTTS(ch),DTTS_CFG_PXI_RD_ELOG_TABLE_RD_ONLYn,word_x) ;
        }
//    }//dq==DQ_8998
    fail_in_word[2] =   fail_in_word[1] |  fail_in_word[0];
    //====================================================================================================
    for(byte=0;byte<dq;byte++)
    {
        for(bit_x=0 ; bit_x < BYTE_SIZE ; bit_x++)
        {
            remapped_bit_x = bit_remapping_bimc2phy_DQ[bit_x];
            if(  fail_in_word[phase]  & 0x1)
            {
                compare_result_acc[byte][remapped_bit_x]++;
            }//if
            fail_in_word[phase]=fail_in_word[phase]>>1;
        }//bit_x
    }//byte
    //=====================================================================================================
  return (1);
}
#else
//================================================================================================//
// Memory read with results per bit
// This function will do a memory read and report pass/fail per BIT against the expected pattern
//================================================================================================//
uint32 DDRSS_mem_read_per_bit_phase        (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 compare_result_acc[NUM_DQ_PCH][PINS_PER_PHY], uint8 phase)
{
    int    word_x            = 0;
    uint8    byte            = 0;
    uint8    bit_x           = 0;
    uint8    remapped_bit_x  = 0;
    uint32   fail_in_word[3] = {0,0,0};
    uint32 read_back_pattern[DQ_TRAINING_PATTERN_SIZE] __attribute__((aligned(8))) =  {0};
    //=====================================================================================================
    ddr_mem_copy ((uint32 *)(size_t)training_address[ch][cs], read_back_pattern, DQ_TRAINING_PATTERN_SIZE, 1);
    //=====================================================================================================
//    if(dq==dq_8997)
//    {
//        for (word_x=0;word_x <DQ_TRAINING_PATTERN_SIZE;word_x++)
//        {
//            fail_in_word[0] |= write_in_pattern[word_x] ^ read_back_pattern[word_x];
//        }//for
//        fail_in_word[1] =   fail_in_word[0];
//        fail_in_word[1] =   fail_in_word[1] >> 16;
//        fail_in_word[0] =   fail_in_word[0] &  0x0000FFFF; 
//    }//dq==dq_8997
//	else
//      
//    {
        for (word_x=0;word_x <DQ_TRAINING_PATTERN_SIZE;word_x+=2)//even
        {
            fail_in_word[0] |= write_in_pattern[word_x] ^ read_back_pattern[word_x] ;
        }
        for (word_x=1;word_x <DQ_TRAINING_PATTERN_SIZE;word_x+=2)//odd
        {
            fail_in_word[1] |= write_in_pattern[word_x] ^ read_back_pattern[word_x] ;
        }
//    }//dq==DQ_8998
    fail_in_word[2] =   fail_in_word[1] |  fail_in_word[0];
    //====================================================================================================
    for(byte=0;byte<dq;byte++)
    {
        for(bit_x=0 ; bit_x < BYTE_SIZE ; bit_x++)
        {
            remapped_bit_x = bit_remapping_bimc2phy_DQ[bit_x];
            if(  fail_in_word[phase]  & 0x1)
            {
                compare_result_acc[byte][remapped_bit_x]++;
            }//if
            fail_in_word[phase]=fail_in_word[phase]>>1;
        }//bit_x
    }//byte
    //=====================================================================================================
  return (1);
} 
//=====================================================================================================

#endif



//boolean DDRSS_midpoint_to_CDC_lpddr4 (
//                               DDR_STRUCT *ddr,
//                               uint32 middle,
//                               uint32 clk_freq_in_khz,
//                               uint8  ch,
//                               uint8  cs,
//                               training_data *training_data_ptr,
//                               uint8  training_type, /* 0: CA Vref training; 1:wr_dqdqs training; 2: rd_dqdqs*/
//                               uint8  phy_inx,
//                               uint8 freq_inx
//                              )
//{
//  uint32 coarse_cdc;
//  uint32 fine_delay;
//  uint32 fine_cdc;
//
//  uint32 ddr_phy_chn_base;
//  wrlvl_params_struct convert_cdc_info;
//
//  uint32        period = 0;  
//  
//  period = CONVERT_CYC_TO_PS / clk_freq_in_khz;
//
//  
//  // if training is rd dqdqs, write the delay value to CSRs.
//  if (training_type == TRAINING_TYPE_RD_DQDQS ) 
//  {
//     ddr_phy_chn_base = REG_OFFSET_DDR_PHY_CH(ch);
//
//     // Start from freq band 3 (800MHz) up to band7 (1866MHz).
//     //if((clk_freq_in_khz > F_RANGE_2) && (clk_freq_in_khz < F_RANGE_7))
//     if((clk_freq_in_khz > LOWEST_SCALED_PRFS_FREQ) && (clk_freq_in_khz < HIGHEST_TRAINED_PRFS_FREQ))
//     {
//        // When coarse delay exceed max value of CDC CSR, transfer the exceeding part to fine delay
//        if (middle > ((COARSE_CDC_MAX_VALUE + 1) * COARSE_STEP_IN_PS))
//        {
//           coarse_cdc = COARSE_CDC_MAX_VALUE;
//           fine_delay = (middle - (COARSE_CDC_MAX_VALUE + 1) * COARSE_STEP_IN_PS);
//        }
//        else
//        {
//           coarse_cdc = (middle / COARSE_STEP_IN_PS);
//           fine_delay = (middle % COARSE_STEP_IN_PS);
//        }
//
//        fine_cdc = fine_delay / FINE_STEP_IN_PS;
//
//        // When even fine delay exceeds max value of CDC CSR, return FALSE
//        if (fine_cdc > FINE_CDC_MAX_VALUE) 
//        {
//            return FALSE;
//        }
//        else
//        {
//            DDR_PHY_hal_cfg_cdcext_slave_rd (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                             cs,
//                                             coarse_cdc,
//                                             1/*coarse*/,
//                                             HP_MODE,
//                                             freq_inx
//                                            );
//
//            DDR_PHY_hal_cfg_cdcext_slave_rd (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                             cs,
//                                             fine_cdc,
//                                             0/*fine*/,
//                                             HP_MODE,
//                                             freq_inx
//                                            );
//
//            training_data_ptr->results.rd_dqdqs.coarse_cdc[freq_inx][ch][cs][phy_inx] = coarse_cdc;
//            training_data_ptr->results.rd_dqdqs.fine_cdc  [freq_inx][ch][cs][phy_inx] = fine_cdc;
//            
//            // Copy the rank0 value to rank1 to store in data structure.
//            //if ((clk_freq_in_khz < F_RANGE_4) && ( ddr->detected_ddr_device[0].populated_chipselect == DDR_CS_BOTH))
//            if ((clk_freq_in_khz <= LOWEST_TRAINED_PRFS_FREQ) && ( ddr->detected_ddr_device[0].populated_chipselect == DDR_CS_BOTH))
//            {
//               DDR_PHY_hal_cfg_cdcext_slave_rd (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                                1,
//                                                coarse_cdc,
//                                                1/*coarse*/,
//                                                HP_MODE,
//                                                freq_inx
//                                               );
//
//               DDR_PHY_hal_cfg_cdcext_slave_rd (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                                1,
//                                                fine_cdc,
//                                                0/*fine*/,
//                                                HP_MODE,
//                                                freq_inx
//                                               );
//
//               training_data_ptr->results.rd_dqdqs.coarse_cdc[freq_inx][ch][1][phy_inx] = coarse_cdc;
//               training_data_ptr->results.rd_dqdqs.fine_cdc  [freq_inx][ch][1][phy_inx] = fine_cdc;
//            }
//        }
//     }
//  }
//  
//  else if (training_type == TRAINING_TYPE_CA_VREF )
//  {
//    // This API does not handle the last three parameters for CA Vref training, they are used only by WR DQDQS training.
//    DDRSS_cdc_convert (ddr, &convert_cdc_info, middle, period, 0, 0, 0);  // 0: ca_vref training_type.
//    
//    DDRSS_writing_ext_CSR_lpddr4 (ddr,
//                                  ch,
//                                  cs,
//                                  &convert_cdc_info,
//                                  training_data_ptr,
//                                  training_type,
//                                  phy_inx,
//                                  freq_inx
//                                  );
//  }
//
//  return TRUE;
//}
//
//void DDRSS_writing_ext_CSR_lpddr4 (DDR_STRUCT *ddr,
//                                   uint8 ch,
//                                   uint8 cs,
//                                   wrlvl_params_struct *convert_cdc_ptr,
//                                   training_data *training_data_ptr,
//                                   uint8 training_type, /* 0: CA Vref training; 1:wr_dqdqs training; 2: rd_dqdqs training */
//                                   uint8 phy_inx,
//                                   uint8 freq_inx
//                                  )
//{
//   uint32 ddr_phy_chn_base;
//   uint8 retmr_value = 0;
//    
//   ddr_phy_chn_base = REG_OFFSET_DDR_PHY_CH(ch);
//
//   // CA Vref training. freq_inx will be 6, for the highest frequency that is trained.
//    if (training_type == TRAINING_TYPE_CA_VREF)  
//    {
//       DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + CA0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                        cs,
//                                        (*convert_cdc_ptr).coarse_dqs_delay,
//                                        1/*coarse*/,
//                                        HP_MODE,
//                                        freq_inx
//                                       );
//
//       DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + CA0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                        cs,
//                                        (*convert_cdc_ptr).fine_dqs_delay,
//                                        0/*fine*/,
//                                        HP_MODE,
//                                        freq_inx
//                                       );
//
//       DDR_PHY_hal_cfg_wrext_ctl_update (ddr_phy_chn_base + CA0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                         freq_inx,
//                                         cs,
//                                         (*convert_cdc_ptr).dqs_retmr,
//                                         (*convert_cdc_ptr).dqs_half_cycle,
//                                         (*convert_cdc_ptr).dqs_full_cycle
//                                        );
//
//       training_data_ptr->results.ca_vref.coarse_cdc     [0][ch][cs][phy_inx] = (*convert_cdc_ptr).coarse_dqs_delay;
//       training_data_ptr->results.ca_vref.fine_cdc       [0][ch][cs][phy_inx] = (*convert_cdc_ptr).fine_dqs_delay;
//       training_data_ptr->results.ca_vref.dq_retmr       [0][ch][cs][phy_inx] = (*convert_cdc_ptr).dqs_retmr;
//       training_data_ptr->results.ca_vref.dq_half_cycle  [0][ch][cs][phy_inx] = (*convert_cdc_ptr).dqs_half_cycle;
//       training_data_ptr->results.ca_vref.dq_full_cycle  [0][ch][cs][phy_inx] = (*convert_cdc_ptr).dqs_full_cycle;
//       
//       // CA training happens only for rank0 and only at the highest freq, copy the rank0 value to rank1 to store in data structure.
//       if( ddr->detected_ddr_device[0].populated_chipselect == DDR_CS_BOTH)
//       {
//          DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + CA0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                           1,
//                                           (*convert_cdc_ptr).coarse_dqs_delay,
//                                           1/*coarse*/,
//                                           HP_MODE,
//                                           freq_inx
//                                          );
//
//          DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + CA0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                           1,
//                                           (*convert_cdc_ptr).fine_dqs_delay,
//                                           0/*fine*/,
//                                           HP_MODE,
//                                           freq_inx
//                                          );
//
//          DDR_PHY_hal_cfg_wrext_ctl_update (ddr_phy_chn_base + CA0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                            freq_inx,
//                                            1,
//                                            (*convert_cdc_ptr).dqs_retmr,
//                                            (*convert_cdc_ptr).dqs_half_cycle,
//                                            (*convert_cdc_ptr).dqs_full_cycle
//                                           );
//
//          training_data_ptr->results.ca_vref.coarse_cdc     [0][ch][1][phy_inx] = (*convert_cdc_ptr).coarse_dqs_delay;
//          training_data_ptr->results.ca_vref.fine_cdc       [0][ch][1][phy_inx] = (*convert_cdc_ptr).fine_dqs_delay;
//          training_data_ptr->results.ca_vref.dq_retmr       [0][ch][1][phy_inx] = (*convert_cdc_ptr).dqs_retmr;
//          training_data_ptr->results.ca_vref.dq_half_cycle  [0][ch][1][phy_inx] = (*convert_cdc_ptr).dqs_half_cycle;
//          training_data_ptr->results.ca_vref.dq_full_cycle  [0][ch][1][phy_inx] = (*convert_cdc_ptr).dqs_full_cycle;
//       }
//    }
//
//    // wr dqdqs training
//    if (training_type == TRAINING_TYPE_WR_DQDQS)  
//    {
//       DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                        cs,
//                                        training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][cs][phy_inx],
//                                        1/*coarse*/,
//                                        HP_MODE,
//                                        freq_inx
//                                       );
//
//       DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                        cs,
//                                        training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][cs][phy_inx],
//                                        0/*fine*/,
//                                        HP_MODE,
//                                        freq_inx
//                                       );
//       // Read the retimer status. No need to calculate and WR again since its already been done.
//       retmr_value = DDR_PHY_hal_sta_wrlvl_dq_retmr(ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET, cs);
//                                
//       DDR_PHY_hal_cfg_wrext_ctl_update (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                         freq_inx,
//                                         cs,
//                                         retmr_value, 
//                                         training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][cs][phy_inx],
//                                         training_data_ptr->results.wr_dqdqs.dq_full_cycle[freq_inx][ch][cs][phy_inx]
//                                        );
//
//       // write dq dqs training should pass the max and min out
//       DDR_PHY_hal_cfg_dq_vref_dqs2dq_max (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                           cs,
//                                           freq_inx,
//                                           training_data_ptr->results.wr_dqdqs.coarse_max_eye_left_boundary_cdc_value [freq_inx][ch][cs][phy_inx],
//                                           1/*coarse*/
//                                          );
//       DDR_PHY_hal_cfg_dq_vref_dqs2dq_min (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                           cs,
//                                           freq_inx,
//                                           training_data_ptr->results.wr_dqdqs.coarse_max_eye_right_boundary_cdc_value [freq_inx][ch][cs][phy_inx],
//                                           1/*coarse*/
//                                          );
//
//       training_data_ptr->results.wr_dqdqs.coarse_cdc    [freq_inx][ch][cs][phy_inx] = training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][cs][phy_inx];
//       training_data_ptr->results.wr_dqdqs.fine_cdc      [freq_inx][ch][cs][phy_inx] = training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][cs][phy_inx];
//       training_data_ptr->results.wr_dqdqs.dq_retmr      [freq_inx][ch][cs][phy_inx] = retmr_value;
//       training_data_ptr->results.wr_dqdqs.dq_half_cycle [freq_inx][ch][cs][phy_inx] = training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][cs][phy_inx];
//       training_data_ptr->results.wr_dqdqs.dq_full_cycle [freq_inx][ch][cs][phy_inx] = training_data_ptr->results.wr_dqdqs.dq_full_cycle[freq_inx][ch][cs][phy_inx];
//
//       
//       // For 547MHz; 777MHz and 1017MHz training, copy the rank0 value to rank1 to store in data structure.
//       if ((freq_inx > 0) && (freq_inx < 5) && ( ddr->detected_ddr_device[0].populated_chipselect == DDR_CS_BOTH))
//       {
//          DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                           1,
//                                           training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][0][phy_inx],
//                                           1/*coarse*/,
//                                           HP_MODE,
//                                           freq_inx
//                                          );
//
//          DDR_PHY_hal_cfg_cdcext_slave_wr (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                           1,
//                                           training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][0][phy_inx],
//                                           0/*fine*/,
//                                           HP_MODE,
//                                           freq_inx
//                                          );
//          // Read the retimer status. No need to calculate and program again since its already been done.
//          retmr_value = DDR_PHY_hal_sta_wrlvl_dq_retmr(ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET, 0);
//          
//          DDR_PHY_hal_cfg_wrext_ctl_update (ddr_phy_chn_base + DQ0_DDR_PHY_OFFSET + phy_inx * DDR_PHY_OFFSET,
//                                            freq_inx,
//                                            1,
//                                            retmr_value,
//                                            training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][0][phy_inx],
//                                            training_data_ptr->results.wr_dqdqs.dq_full_cycle[freq_inx][ch][0][phy_inx]
//                                           );
//
//          training_data_ptr->results.wr_dqdqs.coarse_cdc    [freq_inx][ch][1][phy_inx] = training_data_ptr->results.wr_dqdqs.coarse_cdc[freq_inx][ch][0][phy_inx];
//          training_data_ptr->results.wr_dqdqs.fine_cdc      [freq_inx][ch][1][phy_inx] = training_data_ptr->results.wr_dqdqs.fine_cdc[freq_inx][ch][0][phy_inx];
//          training_data_ptr->results.wr_dqdqs.dq_retmr      [freq_inx][ch][1][phy_inx] = retmr_value;
//          training_data_ptr->results.wr_dqdqs.dq_half_cycle [freq_inx][ch][1][phy_inx] = training_data_ptr->results.wr_dqdqs.dq_half_cycle[freq_inx][ch][0][phy_inx];
//          training_data_ptr->results.wr_dqdqs.dq_full_cycle [freq_inx][ch][1][phy_inx] = training_data_ptr->results.wr_dqdqs.dq_full_cycle[freq_inx][ch][0][phy_inx];
//       }
//    }
//     
//}


void DDRSS_DIT_Read (DDR_STRUCT *ddr,
                     uint8  ch,
                     uint8  cs,
                     training_params_t *training_params_ptr,
                     uint8  dit_ave,
                     uint32 (*dit_count)[NUM_CS][NUM_DIE_PCH],
                     uint32 clk_freq_khz
                     )
{
    /*uint32 dit_die_count[2]     = {0};
    uint32 dit_die_count_acc[2] = {0};
    uint32 dit_die_count_max[2] = {0};
    uint32 dit_die_count_min[2] = {0xffffffff,0xffffffff};*/
	uint32 dit_die_count[NUM_DIE_PCH]     = {0};
    uint32 dit_die_count_acc[NUM_DIE_PCH] = {0};
    uint32 dit_die_count_max[NUM_DIE_PCH] = {0};
    uint32 dit_die_count_min[NUM_DIE_PCH] = {0xffffffff,0xffffffff,0xffffffff,0xffffffff};
    uint32 MR18_data            = 0;
    uint32 MR19_data            = 0;
    uint32 MR_19_18_data[2]     = {0};
    uint16 dit_runtime_count    = 0;
    uint8 loopcnt               = 0;
    uint8 die                   = 0;
    uint8 max_loopcnt           = 0;
	uint8 io_width 				= 0;

    // Training data structure pointer
    training_data *training_data_ptr;
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
	
	if(cs)
	{
		io_width = ddr->ddr_size_info.ddr0_cs1_io_width;
	}
	else
	{
		io_width = ddr->ddr_size_info.ddr0_cs0_io_width;
	}


    // Base pointer to SHKE

    // Calculate the clock period

    // Encode the channel and rank for the BIMC functions

    // set the time between subsequent interval time operation

    // Search for the optimal run time count for the first pass of the DIT Read function
//    {
     // If the runtime count is established, load from the data structure
     dit_runtime_count = training_data_ptr->results.dit.dit_runtime_count;
//    }

    // Read the max_loopcnt from the training params data structure
    max_loopcnt = training_params_ptr->dit.max_loopcnt;

    // Write the sample count to the results data structure for DTTS
    training_data_ptr->results.dit.dit_loop_count = max_loopcnt;
    //training_data_ptr->results.dit.dit_trac_ndx = 10; // TODO Tao Wang

    // Reset the loop count
    loopcnt = 0;

    // Read and average multiple DRAM Oscillator counts
    while (loopcnt < max_loopcnt)
    {

		// Read the DRAM DQS oscillator counter
		DDRSS_DIT_Capture(ddr,
							ch,
						cs,
						dit_runtime_count,
						MR_19_18_data);
	
		MR18_data = MR_19_18_data[0];
		MR19_data = MR_19_18_data[1];
			
		// Discard illegal count results
		//Taking into account Mixed configuration
		if(!(io_width))
		{
			if(!(
				// Die 0 both MR18 and MR19 all zeros
				(((MR18_data & 0x000000FF) == 0x00)&& ((MR19_data & 0x000000FF) == 0x00))   ||
//				((((MR18_data >> 8) & 0x000000FF) == 0x00)&& (((MR19_data>>8) & 0x000000FF) == 0x00)) || 
				(((MR18_data & 0x000000FF) == 0xFF)&& ((MR19_data & 0x000000FF) == 0x00)) //  ||
//				((((MR18_data >> 8) & 0x000000FF) == 0xFF)&& (((MR19_data>>8) & 0x000000FF) == 0x00))
				)
			)
			{
				dit_die_count[0] = ((MR19_data & 0x000000ff)<<8) |  (MR18_data & 0x000000ff);
				#if BIMC_ADDR_WIDTH_x32
				dit_die_count[1] = ((MR19_data & 0x00ff0000)>>8) | ((MR18_data & 0x00ff0000)>>16);
				#endif
				for (die=0;die<(NUM_DIE_PCH/2);die++)
				{
					// Accumulate the per die counter results
					dit_die_count_acc[die] += dit_die_count[die];
				
					// Check for the maximum
					if (dit_die_count[die] > dit_die_count_max[die])
					dit_die_count_max[die] = dit_die_count[die];
				
					// Check for the minimum
					if (dit_die_count[die] < dit_die_count_min[die])
					dit_die_count_min[die] = dit_die_count[die];
				}
			
				loopcnt++;
			}
			
		}
		else 
		{		  
			if(!(
			// Die 0 both MR18 and MR19 all zeros
			(((MR18_data & 0x000000FF) == 0x00)   && ((MR19_data & 0x000000FF) == 0x00))   ||
	
			// Die 1 both MR18 and MR19 all zeros
			#if BIMC_ADDR_WIDTH_x32
			((((MR18_data>>8) & 0x00FF) == 0x00) && (((MR19_data>>8) & 0x00FF) == 0x00)) ||
			#else
			((((MR18_data>>16) & 0x00FF) == 0x00) && (((MR19_data>>16) & 0x00FF) == 0x00)) ||
			#endif
			// BelChange from Agatti due to single channelt o dual channel
			#if BIMC_ADDR_WIDTH_x32
			// Die 2 both MR18 and MR19 all zeros
			((((MR18_data>>16) & 0x00FF) == 0x00) && (((MR19_data>>16) & 0x00FF) == 0x00)) ||
			
			// Die 3 both MR18 and MR19 all zeros
			((((MR18_data>>24) & 0x00FF) == 0x00) && (((MR19_data>>24) & 0x00FF) == 0x00)) ||
			#endif
	
			// Die 0 both MR18 and MR19 all ones
			(((MR18_data & 0xFF) == 0xFF)         && ((MR19_data & 0xFF) == 0xFF))         ||
			
			// Die 1 both MR18 and MR19 all ones
			#if BIMC_ADDR_WIDTH_x32
			((((MR18_data>>8) & 0xFF) == 0xFF)         && (((MR19_data>>8) & 0xFF) == 0xFF)) ||
			#else
			((((MR18_data>>16) & 0xFF) == 0xFF)         && (((MR19_data>>16) & 0xFF) == 0xFF))
			#endif
			#if BIMC_ADDR_WIDTH_x32	
			
			// Die 2 both MR18 and MR19 all ones
			((((MR18_data>>16) & 0xFF) == 0xFF)         && (((MR19_data>>16) & 0xFF) == 0xFF))         ||
	
			// Die 3 both MR18 and MR19 all ones
			((((MR18_data>>24) & 0x00FF) == 0xFF) && (((MR19_data>>24) & 0X00FF) == 0xFF))
			#endif
			))
			{
	
				// Isolate the die counter results
				dit_die_count[0] = ((MR19_data & 0x000000ff)<<8) |  (MR18_data & 0x000000ff);
				#if BIMC_ADDR_WIDTH_x32
				dit_die_count[1] = ((MR19_data & 0x0000ff00)) | ((MR18_data & 0x0000ff00)>>8);
				#else
				dit_die_count[1] = ((MR19_data & 0x00ff0000)>>8) | ((MR18_data & 0x00ff0000)>>16);
				#endif //BIMC_ADDR_WIDTH_x32
				#if BIMC_ADDR_WIDTH_x32
				dit_die_count[2] = ((MR19_data & 0x00ff0000)>>8) | ((MR18_data & 0x00ff0000)>>16);
				dit_die_count[3] = ((MR19_data & 0xff000000)>>16) | ((MR18_data & 0xff000000)>>24);
				#endif //BIMC_ADDR_WIDTH_x32
			
			
				// Calculate the minimum and maximum counts
				
				for (die=0;die<NUM_DIE_PCH;die++)
				{
					// Accumulate the per die counter results
					dit_die_count_acc[die] += dit_die_count[die];
			
					// Check for the maximum
					if (dit_die_count[die] > dit_die_count_max[die])
					dit_die_count_max[die] = dit_die_count[die];
			
					// Check for the minimum
					if (dit_die_count[die] < dit_die_count_min[die])
					dit_die_count_min[die] = dit_die_count[die];
				}
			
				loopcnt++;
			}
		
		}
	}

    // Process the accumulated count results
    if(!(io_width))
	{
		for (die=0;die<(NUM_DIE_PCH/2);die++)
		{
		// Remove the minimum and maximum counts
		dit_die_count[die] = dit_die_count_acc[die] - (dit_die_count_max[die] + dit_die_count_min[die]);
	
		// Average the accumulated counts (after removing the min and max)
		dit_die_count[die] = dit_die_count[die]/(max_loopcnt-2);
	
		// Average any previous values with the new results
		dit_count[ch][cs][die] = (dit_die_count[die] + dit_count[ch][cs][die])/(dit_ave + 1);
		}
	}
	else
	{
		for (die=0;die<NUM_DIE_PCH;die++)
		{
		// Remove the minimum and maximum counts
		dit_die_count[die] = dit_die_count_acc[die] - (dit_die_count_max[die] + dit_die_count_min[die]);
	
		// Average the accumulated counts (after removing the min and max)
		dit_die_count[die] = dit_die_count[die]/(max_loopcnt-2);
	
		// Average any previous values with the new results
		dit_count[ch][cs][die] = (dit_die_count[die] + dit_count[ch][cs][die])/(dit_ave + 1);
		}
	}
}

void DDRSS_DIT_Slope(DDR_STRUCT *ddr,
                     uint8  ch,
                     uint8  cs,
                     uint8  die,
                     uint32 clk_freq_khz,
                     uint16 (*dit_mid_count))
{

  uint16  dit_count                         = 0;
  uint8   range                             = 0;
  uint8   index                             = 0;
  uint8   mid                               = 0;
  uint32  dit_acquisition_time              = 0;
  uint32  dit_dram_clk_period               = 0;

  uint32  dit_training_period               = 0;
  uint32  dit_ps_per_count                  = 0;
  uint32  dit_delta_count[NUM_SLABS+1]  = {0};

  // Training data structure pointer
  training_data *training_data_ptr;
  training_data_ptr = (training_data *)(&ddr->flash_params.training_data);

  // Fetch the boot training frequency
  dit_training_period = CONVERT_CYC_TO_PS/training_data_ptr->results.dit.dit_training_freq;
  
  // Calculate the clock period
  dit_dram_clk_period =  CONVERT_CYC_TO_PS/clk_freq_khz;

  // Fetch the boot training DIT count result
  dit_count = training_data_ptr->results.dit.dit_count[ch][cs][die];

  // Scale the DIT count to the current clock frequency
  dit_count = (dit_count * dit_dram_clk_period) / dit_training_period;

  // Calculate the acquisition time
  //dit_acquisition_time = (DIT_RUNTIME_FREQ * dit_dram_clk_period);//TOFIX
  dit_acquisition_time = (training_data_ptr->results.dit.dit_runtime_count * dit_dram_clk_period);

  // Populate the center of the array with the scaled DIT count
  dit_delta_count[NUM_SLABS/2] = dit_count;

  // Calculate the time (ps) per DIT count
  dit_ps_per_count = dit_acquisition_time/dit_count;

  // Calculate the 10ps to 50ps range of the array
  for (range=1;range<=NUM_SLABS/2;range++)
  {
    // Determine the index for the delta count array
    index = range + NUM_SLABS/2;

    // Calculate the Delta count when the clock tree changes in units of 10ps (10ps * two ring oscillator half cycles)
    dit_delta_count[index] = dit_acquisition_time / (dit_ps_per_count - (range * 2 * FINE_STEP_IN_PS));
  }

  index = (NUM_SLABS/2)-1;

  // Calculate the -50ps to -10ps range of the array
  for (range=1;range<=NUM_SLABS/2;range++)
  {
    // Calculate the Delta count when the clock tree changes in units of 10ps (10ps * two ring oscillator half cycles)
    dit_delta_count[index] = dit_acquisition_time / (dit_ps_per_count + (range * 2 * FINE_STEP_IN_PS));
    index--;
  }

  // Poplulate the return array with the midpoints between the delta counts
  for (mid=0;mid<=NUM_SLABS-1;mid++)
  {
    // Calculate the midpoints
    dit_mid_count[mid] = (dit_delta_count[mid] + dit_delta_count[mid+1])/2;
  }
}

void DDRSS_DIT_Capture(DDR_STRUCT    *ddr,
					   uint8 ch,
                       uint8 cs,
                       uint16 dit_runtime_count,
                       uint32 (*MR_19_18_data))
{
  uint32 MR23_value      = 0;
  DDR_CHANNEL ch_1hot    = DDR_CH_NONE;
  DDR_CHIPSELECT cs_1hot = DDR_CS_NONE;
  uint32 reg_offset_shke = 0;

  // Base pointer to SHKE
  reg_offset_shke = REG_OFFSET_SHKE(ch);

  // Convert the channel to one-hot for BIMC functions
  ch_1hot = CH_1HOT(ch);
  cs_1hot = CS_1HOT(cs);

  // Decode the runtime count for the DRAM MR23 register
  if (dit_runtime_count < 2048)
  {
    MR23_value = dit_runtime_count / 16;
  }
  else
  {
    if (dit_runtime_count == 2048)
      MR23_value = 0x40;
    else if (dit_runtime_count == 4096)
      MR23_value = 0x80;
    else if (dit_runtime_count == 8192)
      MR23_value = 0xC0;
  }

  // Set DQS interval timer runtime setting
  BIMC_MR_Write (ch_1hot, cs_1hot, JEDEC_MR_23, MR23_value);

  // Set the BIMC SHKE control register for rank
  HWIO_OUTXF2 (reg_offset_shke, SHKE_MPC_CNTL,ISSUE_TO_RANK,MPC_START,cs_1hot,1);

  // Poll for start asserted
  while(HWIO_INXF (reg_offset_shke, SHKE_MPC_CNTL,MPC_START) == 1);

  // Wait for the DRAM Oscillator to acquire the count
  seq_wait(20,US);

  // Read the DRAM Oscillator counter
  MR_19_18_data[0] = BIMC_MR_Read (ch_1hot,cs_1hot,JEDEC_MR_18);
  MR_19_18_data[1] = BIMC_MR_Read (ch_1hot,cs_1hot,JEDEC_MR_19);

}


void DDRSS_DIT_Runtime(DDR_STRUCT *ddr,
                     uint8  ch,
                     uint8  cs,
                     training_params_t *training_params_ptr,
                     uint32 (*dit_count)[NUM_CS][NUM_DIE_PCH],
                     uint32 clk_freq_khz
                     )
{
    /*uint32 dit_die_count[2]     = {0};
    uint32 dit_die_count_acc[2] = {0};
    uint32 dit_die_count_max[2] = {0};
    uint32 dit_die_count_min[2] = {0xffffffff,0xffffffff};*/
	uint32 dit_die_count[NUM_DIE_PCH]     = {0};
    uint32 MR18_data            = 0;
    uint32 MR19_data            = 0;
    uint32 MR_19_18_data[2]     = {0};
    uint16 dit_runtime_count    = 0;
    uint8 loopcnt               = 0;
    uint8 die                   = 0;
    uint32 dit_dram_clk_period  = 0;
	uint32 dit_delta_count[NUM_DIE_PCH]     = {0};
	uint16 dit_runtime_table[4] = {1008, 2048, 4096, 8192};
	uint32 dit_acquisition_time = 0;
	uint32 dit_ps_per_count[NUM_DIE_PCH]  = {0};
	uint8 io_width              = 0;
	uint8 invalid_count_flag    = 0;
	
    // Training data structure pointer
    training_data *training_data_ptr;
    training_data_ptr = (training_data *)(&ddr->flash_params.training_data);
	
	if(cs)
	{
		io_width = ddr->ddr_size_info.ddr0_cs1_io_width;
	}
	else
	{
		io_width = ddr->ddr_size_info.ddr0_cs0_io_width;
	}
	

    // Base pointer to SHKE

    // Calculate the clock period
    dit_dram_clk_period =  CONVERT_CYC_TO_PS/clk_freq_khz;

    // Encode the channel and rank for the BIMC functions

    // set the time between subsequent interval time operation

    // Search for the optimal run time count for the first pass of the DIT Read function
//    {
      // Normalize the results if needed by increasing the acquisition count
      //while ((dit_delta_count[0] < DIT_NORMAL_DELTA) && (dit_delta_count[1] < DIT_NORMAL_DELTA) && (loopcnt < 4))
	while(
			#if BIMC_ADDR_WIDTH_x32
			(io_width ? ((dit_delta_count[0] < DIT_NORMAL_DELTA) && 
			(dit_delta_count[1] < DIT_NORMAL_DELTA)&&
			(dit_delta_count[2] < DIT_NORMAL_DELTA)&&
			(dit_delta_count[3] < DIT_NORMAL_DELTA)): 
			((dit_delta_count[0] < DIT_NORMAL_DELTA) && 
			(dit_delta_count[1] < DIT_NORMAL_DELTA)) 
			)
			#else
			(io_width ? ((dit_delta_count[0] < DIT_NORMAL_DELTA) && 
			(dit_delta_count[1] < DIT_NORMAL_DELTA)) : 
			((dit_delta_count[0] < DIT_NORMAL_DELTA) ) 
			)
			#endif
			
			&& (loopcnt < 4)
		)
    {
        // Calculate the MR23 acquisition count
        dit_runtime_count    = dit_runtime_table[loopcnt];

        DDRSS_DIT_Capture(ddr,
						  ch,
                          cs,
                          dit_runtime_count,
                          MR_19_18_data);

        MR18_data = MR_19_18_data[0];
        MR19_data = MR_19_18_data[1];
        
        dit_acquisition_time = dit_runtime_count * dit_dram_clk_period;
        // Discard illegal count results
		if(io_width)
		{
          invalid_count_flag = (
          // Die 0 both MR18 and MR19 all zeros
          (((MR18_data & 0x000000FF) == 0x00)   && ((MR19_data & 0x000000FF) == 0x00))   ||

          // Die 1 both MR18 and MR19 all zeros
          ((((MR18_data>>16) & 0x00FF) == 0x00) && (((MR19_data>>16) & 0x00FF) == 0x00)) ||
		  
		  #if BIMC_ADDR_WIDTH_x32
		  
		   // Die 1 both MR18 and MR19 all zeros
          ((((MR18_data>>8) & 0x00FF) == 0x00) && (((MR19_data>>16) & 0x00FF) == 0x00)) ||
		  
		  // Die 2 both MR18 and MR19 all zeros
          ((((MR18_data>>16) & 0x00FF) == 0x00) && (((MR19_data>>16) & 0x00FF) == 0x00)) ||
		  
		  // Die 3 both MR18 and MR19 all zeros
         ((((MR18_data>>24) & 0x00FF) == 0x00) && (((MR19_data>>24) & 0x00FF) == 0x00)) ||
		 #endif

          // Die 0 both MR18 and MR19 all ones
          (((MR18_data & 0xFF) == 0xFF)         && ((MR19_data & 0xFF) == 0xFF))         ||
		  
		  // Die 1 both MR18 and MR19 all ones
          ((((MR18_data>>16) & 0xFF) == 0xFF)         && (((MR19_data>>16) & 0xFF) == 0xFF))         //||
		
		   #if BIMC_ADDR_WIDTH_x32
		   
		   ||
		   ((((MR18_data>>8) & 0xFF) == 0xFF)         && (((MR19_data>>8) & 0xFF) == 0xFF))          ||
		  // Die 2 both MR18 and MR19 all ones
          ((((MR18_data>>16) & 0xFF) == 0xFF)         && (((MR19_data>>16) & 0xFF) == 0xFF))         ||

          // Die 3 both MR18 and MR19 all ones
          ((((MR18_data>>24) & 0x00FF) == 0xFF) && (((MR19_data>>24) & 0X00FF) == 0xFF))
		  #endif
          );
		}
		else
		{
		  invalid_count_flag =	(
          // Die 0 both MR18 and MR19 all zeros
          (((MR18_data & 0x000000FF) == 0x00)   && ((MR19_data & 0x000000FF) == 0x00))   ||
			
		  #if BIMC_ADDR_WIDTH_x32
          // Die 1 both MR18 and MR19 all zeros
		  ((((MR18_data>>16) & 0x00FF) == 0x00) && (((MR19_data>>16) & 0x00FF) == 0x00)) ||
		  #endif
		  
          // Die 0 both MR18 and MR19 all ones
          (((MR18_data & 0xFF) == 0xFF)         && ((MR19_data & 0xFF) == 0xFF))         
		  
		  #if BIMC_ADDR_WIDTH_x32
		  // Die 1 both MR18 and MR19 all ones
		  ||
          ((((MR18_data>>16) & 0x00FF) == 0xFF)         && (((MR19_data>>16) & 0x00FF) == 0xFF))
		  #endif
	      );
		}
		

	    if(!(invalid_count_flag))
		{
          // Isolate the die counter results into 16 bits
			if(io_width)
			{
				dit_die_count[0] = ((MR19_data & 0x000000ff)<<8) |  (MR18_data & 0x000000ff);
				#if BIMC_ADDR_WIDTH_x32
				dit_die_count[1] = ((MR19_data & 0x0000ff00)) | ((MR18_data & 0x0000ff00)>>8);
				dit_die_count[2] = ((MR19_data & 0x00ff0000)>>8) | ((MR18_data & 0x00ff0000)>>16);
				dit_die_count[3] = ((MR19_data & 0xff000000)>>16) | ((MR18_data & 0xff000000)>>24);
				#else
				dit_die_count[1] = ((MR19_data & 0x00ff0000)>>8) | ((MR18_data & 0x00ff0000)>>16);
				#endif
				
				
				for (die=0;die<NUM_DIE_PCH;die++)
				{
					dit_ps_per_count[die] = dit_acquisition_time / dit_die_count[die];
					dit_delta_count[die]  = dit_acquisition_time / (dit_ps_per_count[die] + 20);
					dit_delta_count[die]  = dit_die_count[die] - dit_delta_count[die];
				}
			}
			else
			{
				dit_die_count[0] = ((MR19_data & 0x000000ff)<<8) |  (MR18_data & 0x000000ff);
				#if BIMC_ADDR_WIDTH_x32
				dit_die_count[1] = ((MR19_data & 0x00ff0000)>>8) | ((MR18_data & 0x00ff0000)>>16);
				#endif
				for (die=0;die<(NUM_DIE_PCH/2);die++)
				{
					dit_ps_per_count[die] = dit_acquisition_time / dit_die_count[die];
					dit_delta_count[die]  = dit_acquisition_time / (dit_ps_per_count[die] + 20);
					dit_delta_count[die]  = dit_die_count[die] - dit_delta_count[die];
				}
			  
			}

          

          // Calculate the dit delta count
      
          

          // Update the results data structure with the revised runtime count
          if (training_data_ptr->results.dit.dit_runtime_count < dit_runtime_count)
          training_data_ptr->results.dit.dit_runtime_count = dit_runtime_count;

          loopcnt++;
        }
      }
//    }
}

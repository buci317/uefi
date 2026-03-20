/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/ddrss/header/ddrss_training.h#3 $
$DateTime: 2021/07/06 07:58:40 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/08/14   jeasley      Update DDRSS_wrlvl prototype to use zero based channel and cs.
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#ifndef __DDRSS_TRAINING_H__
#define __DDRSS_TRAINING_H__

#include "ddr_phy_technology.h"
#include "ddrss_rpm.h"

typedef enum
{
    TRAINING_TYPE_CA_VREF   = 0,
    TRAINING_TYPE_WR_DQDQS  = 1,
    TRAINING_TYPE_RD_DQDQS  = 2,
    TRAINING_TYPE_MAX       = 0x7f
} TRAINING_TYPE;

typedef enum 
{
  DQ = (uint8) 4,
  CA = (uint8) 2
} PHY_BUS;


enum ddr_Training_enable_index
{
  _RD_P     = 0,
  _WR_P     = 1,
  _DCC_Mon  = 0,
  _WRLVL_CF = 0,
  _C_CF     = 0, 
  _C_PB     = 1, 
  _DCC      = 2, 
  _V_FSP1   = 3, 
  _V_FSP0   = 4, 
};


#define MAX_BUS_WIDTH 32
#define BYTE_SIZE     8

//#define PINS_PER_PHY_CONNECTED_CA   6
#define NUM_CA_PHY_BIT             10
#define DQ_DBI_BIT     0xFF
#define DQ_UNCONNECTED 0x1F
#define CA_UNCONNECTED 0x1F

#define  STRT 0
#define  STOP 1
#define  MIDP 2
#define  EYEW 3
#define  ACPT 4
#define  NUM_PR_PARAMS 5
#define PHASES                      3
#define VREF_STEPS                80
#define HISTOGRAM_SIZE            (COARSE_CDC_MAX_VALUE * FINE_STEPS_PER_COARSE)
#define MAXCDC                    (COARSE_CDC_MAX_VALUE * FINE_STEPS_PER_COARSE)
#define MAXVREF            		  80
#define COARSE_L                   0
#define FINE_L                     1
#define DELAY_L                    2
#define CDC_L                      3

#define TRAIN_WR_CDC_FINE_STEPS_OFFSET 4

#define ALL_DQ_FAIL_PAT      0xFFFFFFFFFFFFFFFF
#define ALL_DQ_PASS_PAT      0x0000000000000000
#define DQ_TRAINING_PATTERN_SIZE 256
#define SED_ENABLE	0

#define  MASTER_IOCAL(CH)     	   ( CH==0) ? 1 : 0 //This needs to be programed PER-PROJECT
// Threshold parameters
// Must be coordinated with PHY and BIMC Config settings
#define LOWEST_SCALED_PRFS_FREQ   F_RANGE_3
#define HIGHEST_TRAINED_PRFS_FREQ F_RANGE_7

#if defined(DSF_LPDDR3)
#define SCALING_STOP_PRFS        0
#endif

#if defined(DSF_LPDDR3)
#define HIGHEST_MPVREF_PRFS_FREQ  F_RANGE_4
#else
#define HIGHEST_MPVREF_PRFS_FREQ  F_RANGE_2
#endif

#define ODT_FPRS_THRESHOLD_FREQ   F_RANGE_4
#define HIGHEST_MPRX_PRFS_FREQ    F_RANGE_5

#define HIGHEST_GCC_PLL_FREQ      F_RANGE_1
#define MIN_R2R_TRAINING_PRFS	  4		//Copy CDC register for frequency below 1017MHz

#define LOWEST_TRAINED_PRFS_FREQ  F_RANGE_3
#define RCW_THRESHOLD_FREQ        F_RANGE_2 
#define WRLVL_THRESHOLD_FREQ        F_RANGE_2 
#define HIGHEST_RANK_EN_FREQ      F_RANGE_4  //not used in traiing

#define LOWEST_SCALED_FPRS_FREQ   F_RANGE_2
#define LOWEST_PRFS_FREQ          F_RANGE_0 

#define ODT_FSP_EN_FREQ_THRESHOLD 1000000 //Match with settings in bimc_data.c
#define FSP_THRESHOLD_PRFS_BAND   2       //Match DRAM FPS settings with PHY PRFS bands

//RCW Training related flags
#define RCW_TRAINING_FREQ	  1017600
#define RCW_PRFS_INDEX		  3

//WRLVL Training related flags
#define WRLVL_TRAINING_FREQ	  1017600
#define WRLVL_PRFS_INDEX	  3
#define WRLVL_PASS1_FREQ      1017600

#define VREF_RANGE_THRESHOLD      30


// Training flow parameters
#define TRAINING_START_PRFS       3
#define LOWEST_DCC_COPY_PRFS      2
#define LOWEST_WRLVL_COPY_PRFS    2
#define HIGHEST_WRLVL_COPY_PRFS   7 //Change the way wrlvl traindev alues are copied in Mannar
#if defined(DSF_LPDDR3)
#define MAX_TRAINING_FREQ_NUM     5
#else
#define MAX_TRAINING_FREQ_NUM     8
#endif
#define MAX_TRAINING_FREQ_INDEX   7


#define NUM_SCALE_BANDS           1
#define SCALE_BAND(scale)         ((scale==0)? (2) \
                                             : (1))
                                              
#define SCALE_FREQ(freq)          ((freq==2) ? (768000) \
                                             : (547200))

#define RX_DCC                      5
#define TX_DCC                      16
#define PHASE                       2
#define CLK_DCC_OFFSET_RANGE        5     // (2 * range) + 1

#define FEATURE_DISABLE            0
#define FEATURE_ENABLE             1
#define DCC_TRAINING_WRLVL         1
#define DCC_TRAINING_WR90          2
#define DCC_TRAINING_IO            4
#define DCC_TRAINING_WR90_TMIN     8					//new design change api (DCC)				

#define FSP_OP_BOOT               0x0
#define FSP_OP_HIGH               0x1

#define MPVREF                    0
#define HPVREF                    1

#define MR23_data                 0x3F

#define READ_PERBIT_INIT            0xF
#define IO_QUAL_OFFSET_DOUBLE_STEP_SIZE 0x5
#define LOCAL_VREF_MID_VALUE            0x04
#define LOCAL_VREF_MAX_VALUE            0x0F

#define LP_MODE                   0
#define HP_MODE                   1
#define SWEEP_LEFT                0
#define SWEEP_RIGHT               1

#define DCC_TRAINING_SEL          7         // Selecting all three DCC training flows
#define MR12_VREF_RANGE_BIT       0         // MR12 OP6 -> 0: Vref Range 0; 1: MR12 Vref Range 1
#define CA_VREF_RANGE_THRESHOLD   30

#define NUM_RETIMER               3
#define NUM_DDRCC_RETIMER_FREQ    6
#define NUM_GCC_RETIMER_FREQ      3

#define NUM_FULL                  3
#define NUM_HALF                  2

//RCW related
#define   RCW_COARSE_DELAY                      1
#define   RCW_FINE_DELAY                        0
#define   RCW_HPRX_MPRX_COARSE_CDC_DLY_DIFF     3
#define   RCW_NEGATIVE_OFFSET_IN_CLK            0 // all frequencies
#define   RCW_POSITIVE_OFFSET_IN_CLK            1 // only frequencies over threshold
#define   RCW_POSITIVE_OFFSET_FREQ_THRESHOLD    F_RANGE_5

// Defines for Periodic Training
#define LOG2(i) (( (i)>=8u)? ( (i)>=32u)?5 :  ( (i)>=16u)?4 : 3 :  ( (i)>=4u)?2 :  ( (i)>=2u)?1 : 0 )
#define PT_SLAB_THRESHOLD_PS      10
#define NUM_DIT_COUNT (FINE_STEPS_PER_COARSE * 2)//16 12 // NOTE: NUM_DIT_COUN must be an even number //To check in Mannr


/***************************************************************************************************
 Training Params Struct
 ***************************************************************************************************/
typedef struct
{
   struct
   {
      uint8 max_loopcnt;
   } dcc;

   struct
   {
      uint8 max_loopcnt;
   } dit;

   struct
   {
      uint8 max_loopcnt;
      uint8 cdc_training_enable;
      uint8 coarse_vref_start_value;
      uint8 coarse_vref_max_value;
      uint8 coarse_vref_step;
      uint8 coarse_cdc_start_value;
      uint8 coarse_cdc_max_value;
      uint8 coarse_cdc_step;
      uint8 fine_training_enable;
      uint8 fine_cdc_max_value;
      uint8 fine_cdc_step;
      uint8 fine_vref_enable;
      uint8 fine_vref_step;
      uint8 fine_perbit_start_value;
   } ca_vref;

#if defined(DSF_LPDDR3)
   struct
   {
      uint8 max_loopcnt;
      uint8 coarse_cdc_start_value;
      uint8 coarse_cdc_max_value;
      uint8 coarse_cdc_step;
      uint8 fine_training_enable;
      uint8 fine_cdc_max_value;
      uint8 fine_cdc_step;
   } ca;
#endif
   struct
   {
      uint8 max_loopcnt;
      uint8 max_coarse_cdc;
      uint8 max_fine_cdc;
      uint8 coarse_cdc_step;
      uint8 fine_cdc_step;
      uint8 feedback_percent;
   } wrlvl;

   struct
   {
       uint8  max_loopcnt;
       uint8  max_coarse_cdc;
       uint8  max_fine_cdc;
       uint8  coarse_cdc_step;
       uint8  fine_cdc_step;
   } rcw;

   struct
   {
      uint8 max_loopcnt;
      uint8 coarse_vref_start_mprx;
      uint8 coarse_vref_min_mprx;
      uint8 coarse_vref_max_mprx;
      uint8 coarse_vref_start_hprx;
      uint8 coarse_vref_min_hprx;
      uint8 coarse_vref_max_hprx;
      uint8 vref_start_value;
      uint8 vref_max_value;
      uint8 vref_step;
      uint8 coarse_cdc_start_value;
      uint8 coarse_cdc_max_value;
      uint8 fine_cdc_start_value;
      uint8 fine_cdc_max_value;
      uint8 cdc_step_2D;
      uint8 min_eye_width_mask_top_enable;
      uint8 min_eye_width_mask_top;
      uint8 min_eye_width_mask_bottom_enable;
      uint8 min_eye_width_mask_bottom;
      uint8 min_eye_height_enable;
      uint8 min_eye_height;
      uint8 min_eye_width_enable;
      uint8 min_eye_width;
      uint8 max_dq_dcc_enable;
      uint8 max_dq_dcc;
   } rd_dqdqs;

   struct
   {
      uint8 max_loopcnt;
      uint8 vref_start_value;
      uint8 vref_max_value;
      uint8 vref_step;
      uint8 coarse_cdc_start_value;
      uint8 coarse_cdc_max_value;
      uint8 fine_cdc_start_value;
      uint8 fine_cdc_max_value;
      uint8 dbi_offset;
      uint8 cdc_step_2D;
      uint8 min_eye_width_mask_top_enable;
      uint8 min_eye_width_mask_top;
      uint8 min_eye_width_mask_bottom_enable;
      uint8 min_eye_width_mask_bottom;
      uint8 min_eye_height_enable;
      uint8 min_eye_height;
      uint8 min_eye_width_enable;
      uint8 min_eye_width;
      uint8 max_dqs_io_dcc_enable;
      uint8 max_dqs_io_dcc;      
   } wr_dqdqs;

   
   struct
   {	  
	  uint8 g_sed_flag;
	  uint8 rcw_range_enable;
      uint16 min_tDQSCK;
      uint16 max_tDQSCK;
	  uint8 tdqs2dq_range_enable;
      uint16 min_tdqs2dq;
      uint16 max_tdqs2dq;
	  uint8 wrlvl_delta_enable;
	  uint8 max_dqs_cm_dcc_enable;
	  uint8 max_dqs_cm_dcc;
      uint8 max_dqs_io_dcc_enable;
      uint8 max_dqs_io_dcc;
	  uint8 max_ck_cm_dcc_enable;
	  uint8 max_ck_cm_dcc;
      uint8 max_ck_io_dcc_enable;
      uint8 max_ck_io_dcc;
	  uint8 max_rd_dqs_dcc_enable;
      uint8 max_rd_dqs_dcc;
	  uint8 min_rd_eye_width_enable;
      uint8 min_rd_eye_width;
      uint8 min_rd_eye_width_mask_top_enable;
      uint8 min_rd_eye_width_mask_top;
      uint8 min_rd_eye_width_mask_bottom_enable;
      uint8 min_rd_eye_width_mask_bottom;
	  uint8 min_rd_eye_height_HP_enable;
      uint8 min_rd_eye_height_HP;
	  uint8 min_rd_eye_height_MP_enable;
      uint8 min_rd_eye_height_MP;
	  uint8 min_rd_setup_enable;
      uint8 min_rd_setup;
	  uint8 min_rd_hold_enable;
      uint8 min_rd_hold;
	  uint8 min_wr_eye_width_enable;
      uint8 min_wr_eye_width;
      uint8 min_wr_eye_width_mask_top_enable;
      uint8 min_wr_eye_width_mask_top;
      uint8 min_wr_eye_width_mask_bottom_enable;
      uint8 min_wr_eye_width_mask_bottom;
	  uint8 min_wr_eye_height_enable;
      uint8 min_wr_eye_height;
	  uint8 min_wr_setup_enable;
      uint8 min_wr_setup;
	  uint8 min_wr_hold_enable;
      uint8 min_wr_hold;
	  uint8 io_cal_enable;
   } ddr_abort;
   // Flag indicating small eye abort detected
   uint8 small_eye_abort;
} training_params_t;


typedef union  {
	uint64 w;						//32 bit whole
	uint8 b [PHASE][NUM_DQ_PCH];   //8bit for each dq and each phase
	uint16 p[PHASE];				//16bit for each phase
} FAILCELL;


void DDRSS_set_training_params (training_params_t *training_params_ptr);


/***************************************************************************************************
 CA Vref training
 ***************************************************************************************************/

extern uint16 ca_training_pattern_lpddr3[CA_PATTERN_NUM][6];
extern uint8 ca_training_pattern_lpddr4[CA_PATTERN_NUM][3];


typedef struct
{
  uint8 best_cdc_value;
  uint8 best_fine_cdc_value;
  uint8 best_vref_value;
  uint16 best_dcc_value; 
  uint8 max_eye_right_boundary_cdc_value;
  uint8 max_eye_left_boundary_cdc_value;
  uint8 bottom_max_eye_vref_value;
  uint8 min_eye_height;
  uint8 top_max_eye_vref_value;
  uint8 vref_all_fail_flag;
} best_eye_struct;

typedef struct
{
  uint8 vertical_best_cdc_value;
  uint8 vertical_best_vref_value;
  uint8 max_eye_top_boundary_vref_value;
  uint8 max_eye_bottom_boundary_vref_value;
  uint8 vertical_cdc_all_fail_flag;
} vertical_best_eye_struct;

typedef struct
{
  uint8 ca_coarse_vref;  // Coarse vref of SMALLER vref CA
  uint8 ca_vref_diff;    // Difference value of two CA vref
  uint8 ca_vref_flag;    // Flag to identify the CA with a SMALLER vref
} ca_vref_diff_struct;

#if defined(DSF_LPDDR3)
typedef struct {
       uint8          coarse_fail_count_table           [NUM_CA_PCH][COARSE_CDC];
       uint8          left_fine_fail_count_table        [NUM_CA_PCH][PINS_PER_PHY_CONNECTED_CA][FINE_CDC];
       uint8          right_fine_fail_count_table       [NUM_CA_PCH][PINS_PER_PHY_CONNECTED_CA][FINE_CDC];
       uint8          left_boundary_fine_cdc_value      [NUM_CA_PCH][PINS_PER_PHY_CONNECTED_CA];
       uint8          right_boundary_fine_cdc_value     [NUM_CA_PCH][PINS_PER_PHY_CONNECTED_CA];
	   uint8          failcount_histogram            [3][NUM_CA_PCH][PINS_PER_PHY_CONNECTED_CA][HISTOGRAM_SIZE]; //19200 : 4 * 2 * 2 * 10 * (24 * 5) = 19200 //2800B. 
	   uint8          pass_reg                          [NUM_CA_PCH][PINS_PER_PHY_CONNECTED_CA][4];                                     //19200 : 4 * 2 * 2 * 10 * (24 * 5) = 19200 //2800B. 

} ddrss_ca_vref_local_vars;
#else
typedef struct {
       uint8 coarse_fail_count_table       [NUM_CA_PCH][COARSE_VREF][COARSE_CDC];  //8998: 2 * 56 * 50 = 5600B.
       uint8 left_fine_fail_count_table    [NUM_CA_PCH][PINS_PER_PHY][FINE_VREF][FINE_CDC];  //8998: 2 * 10 * 9 * 9 = 1620B.
       uint8 right_fine_fail_count_table   [NUM_CA_PCH][PINS_PER_PHY][FINE_VREF][FINE_CDC];  //8998: 1620B.
       uint8 left_boundary_fine_cdc_value  [NUM_CA_PCH][PINS_PER_PHY][FINE_CDC];  //8998: 2 * 10 * 9 = 180B.
       uint8 right_boundary_fine_cdc_value [NUM_CA_PCH][PINS_PER_PHY][FINE_CDC];  //8998: 180B.
       uint8 vref_fail_count_table          [NUM_CA_PCH][80];  //8998: 2 * 56 * 50 = 5600B.

} ddrss_ca_vref_local_vars; //8998 total size: 9200B = 9.2KB.
#endif

/***************************************************************************************************
 Write Leveling
 ***************************************************************************************************/
// Structure for wrlvl convert routine
typedef struct {
  uint32 dqs_retmr;
  uint32 coarse_dqs_delay;
  uint32 fine_dqs_delay;
  uint32 dqs_full_cycle;
  uint32 dqs_half_cycle;
} wrlvl_params_struct;


/***************************************************************************************************
 Write and Read training
 ***************************************************************************************************/
// Structure containing what would otherwise be local variables used by the ddrss_rd_dqdqs(), ddrss_wr_dqdqs() functions and its callees.
typedef struct {
    struct 
    {
      uint8 coarse_dq_passband_info[NUM_DQ_PCH][COARSE_VREF][COARSE_CDC];        // 2 * 57 * 25    = 2850 bytes
      uint8 coarse_dq_full_half_cdc[NUM_DQ_PCH][NUM_FULL][NUM_HALF][COARSE_CDC]; // 2 * 3 * 2 * 25 =  300 bytes
    } coarse_schmoo;
    
//    uint32 fail_hist_2d [MAXVREF][MAXCDC];                                      // 4 * 80 * 24 * 6     = 46080 bytes
    uint8            dq_dcc_adj   [NUM_DQ_PCH][NUM_CS];                         // 2 * 2               =     4 bytes
    uint8            dqsdcc_adj   [NUM_DQ_PCH][NUM_CS];                         // 2 * 2               =     4 bytes
    uint8  failcount_histogram [3][NUM_DQ_PCH][PINS_PER_PHY][HISTOGRAM_SIZE];   // 3 * 2 * 10 * 24 * 6 =  8640 bytes
    uint8             pass_reg [3][NUM_DQ_PCH][PINS_PER_PHY][4];                // 3 * 2 * 10 * 4      =   240 bytes
    uint8        vref_pass_reg [3][NUM_DQ_PCH][NUM_CS][PINS_PER_PHY][4];        // 3 * 2 *  2 * 10 * 4 =   480 bytes
    uint32             cdc_ref                              [HISTOGRAM_SIZE][4];// 4 * 24 * 6 * 4      =  2304 bytes
    uint8           dq_half_cycle    [NUM_DQ_PCH];                              // 2                   =     2 bytes
    uint8           dq_full_cycle    [NUM_DQ_PCH];                              // 2                   =     2 bytes

} ddrss_rdwr_dqdqs_local_vars; // 60906 bytes with fail_hist_2d, 14826 without fail_hist_2d


typedef struct
{
  uint8 dbi_flag;  // Coarse vref of SMALLER vref CA
  uint8 dq_pin_num_max;    // Difference value of two CA vref
  uint8 *connected_bit_mapping_A;
} dbi_struct;


#endif /* __DDRSS_TRAINING_H__ */

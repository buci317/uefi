/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/ddrss/header/ddrss.h#3 $
$DateTime: 2021/07/06 07:58:40 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#ifndef __DDRSS_H__
#define __DDRSS_H__

#include "HAL_SNS_DDR.h"
#include "ddr_ss_seq_hwioreg.h"
#include "ddr_ss_seq_hwiobase.h"
#ifndef KW_EXCLUDES
#include "busywait.h"
#endif

#define DIT_NORMAL_DELTA          20

#define DIT_FINE_STEP_LIMIT       (FINE_STEPS_PER_COARSE - 1) //4
#define DIT_FINE_STEP_IN_PS       FINE_STEP_IN_PS //10
#define DIT_INTERVAL_PER_SEC      4
#define DDR_BUS_WIDTH_X32      32
#define DDR_BUS_WIDTH_X16      16

#include "ddrss_training.h"
#include "bimc.h"
#include "dtts_load_ram.h"

#include "ddr_phy.h"

#include "ddr_phy_config_lpddr4.h"

#include "mccc.h"

#include "target_config.h"
#if defined(DSF_LPDDR3)
	#include "target_config_lpddr3.h"
	#include "ddr_phy_config_lpddr3.h"
#else
	#include "target_config_lpddr4.h"
#endif


#if defined(DSF_LPDDR3)
// Define in ddrss_phy_wrapper.c
void DDR_PHY_CC_Config_lpddr3(DDR_STRUCT *ddr);
void DDR_PHY_CC_ReConfig(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
uint32 DDRSS_Post_Init(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
#else
uint32 DDRSS_Post_Init(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
// Define in ddrss_phy_wrapper.c
void DDR_PHY_CC_Config_lpddr4(DDR_STRUCT *ddr);
#endif //defined(LPDDR3)
boolean DDR_PHY_Init_GHS (DDR_STRUCT *ddr, DDR_CHANNEL channel);
void DDR_PHY_CC_init (DDR_STRUCT *ddr, DDR_CHANNEL channel);
void DDRSS_Post_Config(DDR_STRUCT *ddr);
void DDRSS_Bric_Config(DDR_STRUCT *ddr);
//unit conversion //Blow used for SLT prints in Write training
uint32 DDRSS_convert_vref_steps_to_mv(uint8 steps, uint8 dir_rd_wr, uint32 freq_khz);
// PHY eCDT.
void DDR_PHY_CC_eCDT_Override(DDR_STRUCT *ddr, EXTENDED_CDT_STRUCT *ecdt, DDR_CHANNEL channel);  
   
/***************************************************************************************************
 Common training functions
 ***************************************************************************************************/


#if defined(DSF_LPDDR3)
boolean DDRSS_boot_training_lpddr3 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
void DDRSS_training_restore_lpddr3 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
void DDRSS_training_save_lpddr3 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
//void DDRSS_training_restore_lpddr3 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
#else
boolean DDRSS_boot_training_lpddr4 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
void DDRSS_training_restore_lpddr4 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
void DDRSS_training_save_lpddr4 (DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);
#endif

boolean DDRSS_Post_Boot_Training(DDR_STRUCT *ddr, DDR_CHANNEL channel, DDR_CHIPSELECT chip_select);

uint8 DDRSS_Get_Freq_Index (DDR_STRUCT *ddr, uint32 clk_freq_khz);
uint32 DDRSS_Get_Highest_Freq_In_PRFS_Band (DDR_STRUCT *ddr, uint32 prfs_index);
void DDRSS_Get_Training_Address(DDR_STRUCT *ddr);

void DDRSS_MR_Write_on_die (DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 MR_addr, uint8 MR_data,uint8 die);

uint64  DDRSS_mem_read_Get_Fail_pat ( uint8 ch, uint8 cs);
uint64  DDRSS_fail2hist             ( uint64 fail_pat ,  uint8 fail_count_histogram_perbit[3][NUM_DQ_PCH][PINS_PER_PHY][HISTOGRAM_SIZE],uint16 knob);
uint32  DDRSS_fail2bit              ( uint32 fail_pat ,  uint8 fail_perbit[3][NUM_DQ_PCH][PINS_PER_PHY]);



boolean DDRSS_wr_dqdqs_2D_vcf_max_rec(DDR_STRUCT                   *ddr,
                                   uint8                        ch,
                                   uint8                        cs,
                                   PHY_BUS                      dq,
                                   training_params_t            *training_params_ptr,
                                   ddrss_rdwr_dqdqs_local_vars  *local_vars,
                                   uint32                       clk_freq_khz,
                                   uint8                        prfs_indx,
                                   uint8 training_ddr_freq_indx_eq_training_table_index
                                   );

int DDRSS_Histogram_Max_Area_Rectangle(training_params_t            *training_params_ptr,
                                            uint8 v_pr[PHASES][MAXVREF][NUM_DQ_PCH][NUM_PR_PARAMS],
                                            uint8 dq_x, 
                                            uint8 sweep_size, 
                                            uint8 *center);

uint32 sub_histogram_max_rect_area( uint8 *hist_sum_arr_ptr,
                                 uint8 *rectangle_left_cdc,
                                 uint8 *rectangle_right_cdc,
                                 uint8 *rectangle_bottom_vref,
                                 uint8 sweep_size );
void DDRSS_Create_Training_Data(uint8 bus_width_pch);
uint8 DDRSS_get_sweep_size(uint32 clk_freq_khz);
uint8 DDRSS_get_sweep_size_rd(uint32 clk_freq_khz);
uint8 DDRSS_get_sweep_size_wr(uint32 clk_freq_khz);



uint8 DDRSS_CDC_Retimer_Value (
                        uint8 coarse_dqs_delay,
                        uint8 fine_dqs_delay,
                        uint8 coarse_wrlvl_delay,
                        uint8 fine_wrlvl_delay,
                        uint32 clk_freq_khz
                       );
                                            
uint8 DDRSS_CDC_Retimer_Value_new (
                        uint32 total_delay_ps,
                        uint32 clk_freq_khz
                       );
uint8 DDRSS_CDC_Retimer (DDR_STRUCT *ddr,
                        uint8 cs,
                        uint8 coarse_dqs_delay,
                        uint8 fine_dqs_delay,
                        uint8 coarse_wrlvl_delay,
                        uint8 fine_wrlvl_delay,
                        uint32 cadq_ddr_phy_base,
                        uint32 clk_freq_khz
                       );
uint8 DDRSS_CDC_Retimer_ext (DDR_STRUCT *ddr,
                        uint8 cs,
                        uint8 coarse_dqs_delay,
                        uint8 fine_dqs_delay,
                        uint8 coarse_wrlvl_delay,
                        uint8 fine_wrlvl_delay,
                        uint32 cadq_ddr_phy_base,
                        uint32 clk_freq_khz,
						uint8 prfs_no
                       );

boolean DDRSS_midpoint_to_CDC_lpddr4 (DDR_STRUCT *ddr,
                               uint32 middle, 
                               uint32 clk_freq_in_khz,  
                               uint8  ch,
                               uint8  cs,
                               training_data *training_data_ptr,
                               uint8  training_type,
                               uint8  phy_inx,
                               uint8 freq_inx
                              );

void DDRSS_writing_ext_CSR_lpddr4 (DDR_STRUCT *ddr,
                                   uint8 ch, 
                                   uint8 cs, 
                                   wrlvl_params_struct *convert_cdc_ptr,  
                                   training_data *training_data_ptr,
                                   uint8 training_type,
                                   uint8 phy_inx,
                                   uint8 freq_inx
                                  );

void DDRSS_cdc_convert (DDR_STRUCT *ddr, 
                        wrlvl_params_struct *wrlvl_params_ptr, 
                        uint32 wrlvl_delay, 
                        uint32 period, 
                        uint8  training_type, 
                        uint8 half_cycle, 
                        uint8 full_cycle);

boolean DDRSS_RD_midpoint_to_CDC (DDR_STRUCT *ddr,
                                  uint32 middle,
                                  uint32 clk_freq_in_khz,
                                  uint8  ch,
                                  uint8  cs,
                                  uint8  phy_inx,
                                  uint8 freq_inx
                                 );
								 
void DDRSS_WR_midpoint_to_CDC (DDR_STRUCT *ddr,
                               uint8 ch,
                               uint8 cs,
                               uint32 cdc_midpoint_ps,
                               uint8 half_cycle,
                               uint8 phy_inx,
                               uint32 target_freq,
                               uint8 freq_inx
                              );
							  
							  
uint16 DDRSS_dq_remapping (uint8 ch, PHY_BUS dq, uint8 pattern);
void ddr_mem_copy(uint32 * source, uint32 * destination, uint32 size, uint32 burst);
void save_ddi_data2ddr_partition(uint8* ddi_data_ptr, uint32 ddi_data_size, uint32 ddi_data_offfset);
/***************************************************************************************************
 CA Vref training
 ***************************************************************************************************/
void Training_DDRSS_CA_VREF(DDR_STRUCT *ddr, 
								DDR_CHANNEL channel, 
								DDR_CHIPSELECT chip_select,
								uint32 freq,
								uint8 prfs_index,
								training_params_t *training_params_ptr,
								uint8			  *local_vars
								);



#if defined(DSF_LPDDR3)
void DDRSS_ca_vref_lpddr3 (DDR_STRUCT              *ddr,
                                   ddrss_ca_vref_local_vars *local_vars,
                                   uint8                     ch, 
                                   uint8                     cs, 
                                   training_params_t        *training_params_ptr,
                                   uint32                    clk_freq_khz,
                                   uint8                     prfs_indx
                                 );

void Scale_ca_dqdqs_lpddr3 (DDR_STRUCT *ddr, 
                                        uint8 ch,
                                        uint8 cs,
                                        uint8 training_ddr_freq_indx,
                                        uint32 trained_clk_freq_khz, 
                                        uint8  scale_start_prfs_index);

uint16 DDRSS_dq_remapping_lpddr3 (uint16 pattern, uint8 remaping_LUT[8]);

int ddrss_lib_uidiv (int numerator, int denominator);
int ddrss_lib_modulo  (int numerator, int denominator);

#else
boolean DDRSS_Vrefonly_lpddr4  (DDR_STRUCT    *ddr,
                       uint8         ch,  
                       uint8         cs, 
                       PHY_BUS       ca,
                       uint8         prfs_index,
                       training_params_t *training_params_ptr,
                       ddrss_ca_vref_local_vars *local_vars,
                       uint32 clk_freq_khz
                      );
#endif

void DDRSS_passing_region_scan( uint8 *start, uint8 *stop, uint8 fail_count_histogram[], uint32 histogram_start, uint32 histogram_max);

void BIMC_Set_CA_Training_Pattern( uint8 ch, 
                                   uint16 pre_rising_pattern, 
                                   uint16 pre_falling_pattern, 
                                   uint16 rising_pattern, 
                                   uint16 falling_pattern, 
                                   uint16 post_rising_pattern, 
                                   uint16 post_falling_pattern);

void BIMC_Send_CA_Pattern(uint8 ch, uint8 cs);

/***************************************************************************************************
 DCC Training
 ***************************************************************************************************/

void Training_DDRSS_DCC(DDR_STRUCT *ddr, 
                        DDR_CHANNEL channel, 
                        DDR_CHIPSELECT chip_select, 
                        uint32 freq, 
                        uint8 prfs_index, 
                        training_params_t *training_params_ptr,
                        uint8             *local_vars
                        );

void DDRSS_dcc_boot (DDR_STRUCT *ddr, 
                     DDR_CHANNEL channel, 
                     PHY_BUS dq, 
                     PHY_BUS ca, 
                     uint8 training_sel,
					 training_params_t *training_params_ptr,						 
                     uint8 prfs_index,
                     uint32 clk_freq_khz);

/***************************************************************************************************
 Write Leveling
 ***************************************************************************************************/                       
void DDRSS_wrlvl_seq(DDR_STRUCT *ddr, 
                          DDR_CHANNEL channel, 
                          DDR_CHIPSELECT chip_select, 
                          uint32 freq,
                          uint8 prfs_index, 
                          training_params_t *training_params_ptr,
                          uint8             *local_vars
						  );
						  
void Training_DDRSS_WRLVL(DDR_STRUCT *ddr, 
						  DDR_CHANNEL channel, 
						  DDR_CHIPSELECT chip_select, 
						  uint32 freq,
						  uint8 prfs_index, 
						  training_params_t *training_params_ptr,
						  uint8 			*local_vars
						  );


void DDRSS_wrlvl (DDR_STRUCT *ddr,
                  uint8 ch,
                  uint8 cs,
                  PHY_BUS dq,
                  PHY_BUS ca,
                  uint32 clk_freq_khz,
                  uint32 wrlvl_clk_freq_idx,
                  training_params_t *training_params_ptr);

void DDRSS_wrlvl_ca(DDR_STRUCT *ddr,
                    uint8 ch,
                    uint8 cs,
                    PHY_BUS ca,
                    PHY_BUS dq,
                    uint32 clk_freq_khz,
                    training_params_t *training_params_ptr,
                    uint32 wrlvl_clk_freq_idx);

void DDRSS_wrlvl_dqs(DDR_STRUCT *ddr,
                     uint8 ch,
                     uint8 cs,
                     PHY_BUS dq,
                     uint32 clk_freq_khz,
                     training_params_t *training_params_ptr,
                     uint32 wrlvl_clk_freq_idx);

//CDC
int DDRSS_set_cdcext_slave_rd(uint8 ch, uint8 cs, uint8 dq, uint32 freq_khz, uint8 coarse_delay, uint8 fine_delay);
int DDRSS_get_active_cdc_slave_rd(uint8 ch, uint8 cs, uint8 dq, uint8* const coarse_delay, uint8* const fine_delay);
/***************************************************************************************************
 Write and Read training
 ***************************************************************************************************/
#if defined(DSF_LPDDR3)
void Training_DDRSS_RD_DQDQS_LPDDR3(DDR_STRUCT *ddr, 
                                    DDR_CHANNEL channel, 
                                    DDR_CHIPSELECT chip_select, 
                                    uint32 clk_freq_khz, 
                                    uint8 prfs_index, 
                                    training_params_t *training_params_ptr,
                                    uint8             *local_vars);
#else
void Training_DDRSS_RD_DQDQS_LPDDR4(DDR_STRUCT *ddr, 
                                    DDR_CHANNEL channel, 
                                    DDR_CHIPSELECT chip_select, 
                                    uint32 clk_freq_khz, 
                                    uint8 prfs_index, 
                                    training_params_t *training_params_ptr,
                                    uint8             *local_vars);
#endif

uint8 DDRSS_wich_phase (uint32 _inst_, uint8 rank, int dcc_adj);
 
uint16 DDRSS_rd_dcc2csr ( int     dcc_adj);
uint16 DDRSS_wr_dcc2csr ( int     dcc_adj);
int    DDRSS_wr_csr2dcc ( uint16  dcc_csr);

void DDRSS_passing_region_scan( uint8 *start, uint8 *stop, uint8 fail_count_histogram[HISTOGRAM_SIZE], uint32 histogram_start, uint32 histogram_max);

boolean DDRSS_rd_dqdqs_1D_pbcf(DDR_STRUCT                   *ddr, 
                                   uint8                        ch, 
                                   uint8                        cs, 
                                   PHY_BUS                      ca,
                                   PHY_BUS                      dq,
                                   training_params_t            *training_params_ptr,
                                   ddrss_rdwr_dqdqs_local_vars  *local_vars,
                                   uint32                       clk_freq_khz,
                                   uint8                        prfs_indx
                                   );
boolean DDRSS_rd_dqdqs_1D_cf(DDR_STRUCT             *ddr,
                        uint8                        ch,
                        uint8                        cs,
                        PHY_BUS                      ca,
                        PHY_BUS                      dq,
                        training_params_t            *training_params_ptr,
                        ddrss_rdwr_dqdqs_local_vars  *local_vars,
                        uint32                       clk_freq_khz,
                        uint8                        prfs_index
                        );

boolean DDRSS_rd_VREF_CDC_training( DDR_STRUCT			  *ddr, 
									 uint8						  ch, 
									 uint8						  cs,
									 DDR_CHIPSELECT 			  chip_select,
									 PHY_BUS					  ca,
									 PHY_BUS					  dq,
									 training_params_t			  *training_params_ptr,
									 ddrss_rdwr_dqdqs_local_vars  *local_vars,
									 uint32 					  clk_freq_khz,
									 uint8 					  vref_count
									);
									
 boolean DDRSS_RD_2D_sweep(DDR_STRUCT			  *ddr, 
				   uint8					  ch, 
				   uint8					  cs,
				   //DDR_CHIPSELECT 			chip_select, 
				   PHY_BUS					  ca,
				   PHY_BUS					  dq,
				   training_params_t		  *training_params_ptr,
				   ddrss_rdwr_dqdqs_local_vars	*local_vars,
				   uint32						clk_freq_khz,
				   uint8                        vref_count,
				   uint8                        sweep_step
				   );
/* uint16 DDRSS_rd_dqdqs_get_min_eyewith(DDR_STRUCT             *ddr,
                        uint8                        ch,
                        uint8                        cs,
                        PHY_BUS                      ca,
                        PHY_BUS                      dq,
                        training_params_t            *training_params_ptr,
                        ddrss_rdwr_dqdqs_local_vars  *local_vars,
                        uint32                       clk_freq_khz,
                        uint8                        prfs_index
                        );*/
/*boolean DDRSS_rd_2D_scrn(DDR_STRUCT             *ddr,
                       uint8                        ch,
                       uint8                        cs,
                       PHY_BUS                      ca,
                       PHY_BUS                      dq,
                       training_params_t            *training_params_ptr,
                       ddrss_rdwr_dqdqs_local_vars  *local_vars,
                       uint32                       clk_freq_khz,
                       uint8                        prfs_index
                       );*/						
boolean DDRSS_rd_Vref_1D_lprx2(DDR_STRUCT                   *ddr, 
                                   uint8                        ch, 
                                   DDR_CHIPSELECT               chip_select,
                                   PHY_BUS                      ca,
                                   PHY_BUS                      dq,
                                   training_params_t            *training_params_ptr,
                                   ddrss_rdwr_dqdqs_local_vars  *local_vars
                                  );
// for global and local vref training (gen3.2)								  
boolean DDRSS_rd_Vref_1D_hprx(DDR_STRUCT                   *ddr, 
                                   uint8                        ch, 
                                   DDR_CHIPSELECT               chip_select,
                                   PHY_BUS                      ca,
                                   PHY_BUS                      dq,
                                   training_params_t            *training_params_ptr,
                                   ddrss_rdwr_dqdqs_local_vars  *local_vars,
								   uint32 clk_freq_khz
                                   );
boolean DDRSS_rd_dqdqs_log (DDR_STRUCT                   *ddr, 
                                   uint8                        ch, 
                                   uint8                        cs, 
                                   PHY_BUS                      ca,
                                   PHY_BUS                      dq,
                                   training_params_t            *training_params_ptr,
                                   ddrss_rdwr_dqdqs_local_vars  *local_vars,
                                   uint32                       clk_freq_khz,
                                   uint8                        prfs_indx);

void DDRSS_rd_dqdqs_coarse_fine_plot_pivot (DDR_STRUCT *ddr,
                                            training_params_t *training_params_ptr,
                                            uint32 clk_freq_khz,
                                            uint64* output_iter
                                            );

void HAL_DDRSS_rd_dqdqs_trained_vref_coarse_fine_print_pivot (DDR_STRUCT *ddr,
											uint8 trained_vref[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_coarse_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_fine_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
                                            uint32 clk_freq_khz
                                            );

void HAL_DDRSS_wr_dqdqs_trained_vref_coarse_fine_print_pivot (DDR_STRUCT *ddr,
											uint8 trained_vref[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_coarse_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
											uint8 trained_fine_cdc[NUM_CH][NUM_CS][NUM_DQ_PCH],
                                            uint32 clk_freq_khz
                                            );  
/***************************************************************************************************
VREF DQ WRITE TRAINING
 ***************************************************************************************************/
#if defined(DSF_LPDDR3)
void Training_DDRSS_WR_DQDQS_LPDDR3 (DDR_STRUCT *ddr, 
									 DDR_CHANNEL channel, 
									 DDR_CHIPSELECT chip_select, 
									 uint32 clk_freq_khz, 
									 uint8 prfs_index, 
									 training_params_t *training_params_ptr,
									 uint8			   *local_vars
									 );

void DDRSS_wr_dqdqs_lpddr3 (DDR_STRUCT *ddr,
                               uint8 ch,
                               uint8 cs,
                               PHY_BUS dq,
							   //PHY_BUS ca,
                               training_params_t *training_params_ptr,
                               ddrss_rdwr_dqdqs_local_vars *local_vars,
                               uint32 clk_freq_khz,
                               uint8 max_prfs_index);
#else
void Training_DDRSS_WR_DQDQS_LPDDR4 (DDR_STRUCT *ddr, 
									 DDR_CHANNEL channel, 
									 DDR_CHIPSELECT chip_select, 
									 uint32 clk_freq_khz, 
									 uint8 prfs_index, 
									 training_params_t *training_params_ptr,
									 uint8			   *local_vars
									 );

void DDRSS_wr_dqdqs_lpddr4 (DDR_STRUCT *ddr,
                               uint8 ch,
                               uint8 cs,
                               PHY_BUS dq,
							   PHY_BUS ca,
                               training_params_t *training_params_ptr,
                               ddrss_rdwr_dqdqs_local_vars *local_vars,
                               uint32 clk_freq_khz,
                               uint8 max_prfs_index);
#endif									


boolean DDRSS_wr_dqdqs_1D_pbcf(DDR_STRUCT             *ddr,
                            uint8                        ch, 
                            uint8                        cs, 
                            PHY_BUS                      dq,
                            training_params_t            *training_params_ptr,
                            training_data                *training_data_ptr,
                            ddrss_rdwr_dqdqs_local_vars  *local_vars,
                            uint32                       clk_freq_khz,
                            uint8                        prfs_indx,
                            uint8 training_ddr_freq_indx_eq_training_table_index,
                            uint8                        dd_offset
                            );
                         
boolean DDRSS_wr_dqdqs_1D_cf(DDR_STRUCT                   *ddr,
                                   uint8                        ch,
                                   uint8                        cs,
                                   PHY_BUS                      dq,
                                   training_params_t            *training_params_ptr,
                                   training_data                *training_data_ptr,
                                   ddrss_rdwr_dqdqs_local_vars  *local_vars,
                                   uint32                       clk_freq_khz,
                                   uint8                        prfs_indx
                                   );                                   
boolean DDRSS_wr_dqdqs_2D_vcf(DDR_STRUCT                   *ddr,
                                   uint8                        ch,
                                   uint8                        cs,
                                   PHY_BUS                      dq,
								   PHY_BUS                      ca,
                                   training_params_t            *training_params_ptr,
                                   training_data                *training_data_ptr,
                                   ddrss_rdwr_dqdqs_local_vars  *local_vars,
                                   uint32                       clk_freq_khz,
                                   uint8                        prfs_indx,
                                   uint8 training_ddr_freq_indx_eq_training_table_index,
								   uint8 vref_count
                                   );
boolean DDRSS_wr_dqdqs_log (DDR_STRUCT            *ddr,
                            uint8                        ch,
                            uint8                        cs,
                            PHY_BUS                      dq,
                            training_params_t            *training_params_ptr,
                            training_data                *training_data_ptr,							
                            ddrss_rdwr_dqdqs_local_vars  *local_vars,
                            uint32                       clk_freq_khz,
                            uint8                        prfs_indx
							);
								   
void DDRSS_wr_dqdqs_coarse_fine_plot_pivot (DDR_STRUCT *ddr, 
                                            training_params_t *training_params_ptr,
                                            uint32 clk_freq_khz,
											uint8 prfs_index,
                                            uint64* output_iter
                                            ); 

                                


void DDRSS_set_global_vref ( uint32 global_vref,  uint32 ch );

void Training_DDRSS_RCW(DDR_STRUCT *ddr, 
                        DDR_CHANNEL channel, 
                        DDR_CHIPSELECT chip_select, 
                        training_params_t *training_params_ptr
                        ); 

void DDRSS_rcw (DDR_STRUCT *ddr,
                uint8 ch,
                uint8 cs,
                PHY_BUS dq,
                training_params_t *training_params_ptr
                );

void read_rcw_status (uint8 *byte_one_cnt, uint8 *byte_zero_cnt, PHY_BUS dq, uint8 ch);
void set_rcw_cdc_delay ( uint8 rcw_delay,  uint8 coarse_fine, uint8 mode, uint8 ch, uint8 cs, uint8 enable[NUM_DQ_PCH], PHY_BUS dq );
void cdc_delay_search (DDR_STRUCT *ddr,
					   uint8 loop_cnt, 
                       uint8 max_coarse_delay, 
                       uint8 max_fine_delay, 
                       uint8 coarse_fine_sel,  
                       uint8 *all_found, 
                       uint8 ch, 
                       uint8 cs, 
                       uint8 *byte_done, 
                       uint8 *byte_not_done, 
                       uint8 num_half_cycle,
                       PHY_BUS dq);
void set_rcw_enable (uint8 enable[4],  uint8 num_cycle,  uint8 ch, PHY_BUS dq);

void DDRSS_bimc_rcw_start_delay_write_flash_params (DDR_STRUCT *ddr,
                                                    uint8 ch,
                                                    uint8 cs,
                                                    PHY_BUS dq,
                                                    training_params_t *training_params_ptr
                                                    );

                                 
void DDRSS_wr_dqdqs_dq_dcc (DDR_STRUCT *ddr, 
                            uint8 ch, 
                            uint8 cs, 
                            PHY_BUS dq,
                            training_params_t *training_params_ptr, 
                            ddrss_rdwr_dqdqs_local_vars *local_vars,
                            uint8 *coarse_cdc_left_start_value,
                            uint32 clk_freq_khz);
                                
void DDRSS_wr_dqdqs_dqs_dcc (DDR_STRUCT *ddr, 
                             uint8 ch, 
                             uint8 cs, 
                             PHY_BUS dq,
                             training_params_t *training_params_ptr, 
                             ddrss_rdwr_dqdqs_local_vars *local_vars,
                             uint8 *coarse_cdc_left_start_value,
                             uint32 clk_freq_khz);
                                
/***************************************************************************************************
VREF DQ WRITE TRAINING
 ***************************************************************************************************/

void DDRSS_WR_Vref_CDC_Coarse_Schmoo (DDR_STRUCT *ddr,
                                      uint8 ch,
                                      uint8 cs,
                                      PHY_BUS dq,
                                      training_data *training_data_ptr,
                                      training_params_t *training_params_ptr,
                                      uint8 *coarse_wrlvl_delay,
                                      uint8 *fine_wrlvl_delay,
                                      best_eye_struct *best_eye_ptr,
                                      ddrss_rdwr_dqdqs_local_vars *local_vars,
                                      uint8 phase,
                                      uint32 clk_freq_khz,
                                      uint8 max_prfs_index);

void Training_DDRSS_WR_TDQS2DQ(DDR_STRUCT *ddr, 
                               DDR_CHANNEL channel, 
                               DDR_CHIPSELECT chip_select,  
                               training_params_t *training_params_ptr
							  );
                                    
boolean DDRSS_wr_dqdqs_lpddr4_tdqs2dq_cal (DDR_STRUCT *ddr, 
                                           uint8 ch, 
                                           uint8 cs, 
                                           PHY_BUS dq,
                                           training_params_t *training_params_ptr, 
                                           uint32 clk_freq_khz);


void DDRSS_wr_pbit_schmoo (DDR_STRUCT *ddr, 
                           uint8 ch, 
                           uint8 cs, 
                           PHY_BUS dq,
                           training_params_t *training_params_ptr, 
                           ddrss_rdwr_dqdqs_local_vars *local_vars,
                           uint8 *coarse_cdc_left_start_value,
                           uint32 clk_freq_khz);
                           
void DDRSS_WR_DQS_IO_DCC_training (DDR_STRUCT *ddr, 
                                      uint8 ch,
                                      uint8 cs,
                                      PHY_BUS dq,
                                      training_data *training_data_ptr,
                                      training_params_t *training_params_ptr,
                                      ddrss_rdwr_dqdqs_local_vars *local_vars,
                                      uint32 clk_freq_khz);

void DDRSS_WR_coarse_fine_phase_schmoo (DDR_STRUCT *ddr, 
                                        uint8 ch,
                                        uint8 cs,
                                        PHY_BUS dq, 
                                        training_data *training_data_ptr,
                                        training_params_t *training_params_ptr,
                                        ddrss_rdwr_dqdqs_local_vars *local_vars,
                                        uint32 clk_freq_khz);
void DDRSS_WR_DQS_IO_DCC_schmoo (DDR_STRUCT *ddr, 
                                 uint8 ch,
                                 uint8 cs,
                                 PHY_BUS dq,
                                 training_data *training_data_ptr,
                                 training_params_t *training_params_ptr,                                                       
                                 ddrss_rdwr_dqdqs_local_vars *local_vars,
                                 uint8 byte_lane,
                                 uint8 phase);                                                      

void DDRSS_WR_CDC_1D_Fine_Schmoo (DDR_STRUCT *ddr, 
                                  uint8 ch, 
                                  uint8 cs, 
                                  PHY_BUS dq,
                                  training_data *training_data_ptr,
                                  training_params_t *training_params_ptr, 
                                  ddrss_rdwr_dqdqs_local_vars *local_vars,
                                  best_eye_struct *best_eye_ptr,
                                  uint8 *coarse_cdc_value,
                                  uint32 clk_freq_khz,
                                  uint8 max_prfs_index,
                                  uint8 direction);
                                  
void DDRSS_WR_CDC_1D_Schmoo (DDR_STRUCT *ddr, 
                             uint8 ch, 
                             uint8 cs, 
                             PHY_BUS dq,
                             training_data *training_data_ptr,
                             training_params_t *training_params_ptr, 
                             ddrss_rdwr_dqdqs_local_vars *local_vars,
                             best_eye_struct *best_eye_ptr,
                             uint8 *coarse_cdc_left_start_value,
                             uint8 *coarse_cdc_right_start_value,
                             uint32 clk_freq_khz,
                             uint8 max_prfs_index);

void DDRSS_WR_half_full_cycle_search  (DDR_STRUCT *ddr, 
                                  uint8 ch, 
                                  uint8 cs, 
                                  PHY_BUS dq,
                                  training_data *training_data_ptr,
                                  training_params_t *training_params_ptr,
                                  uint8 *coarse_wrlvl_delay,
                                  uint8 *fine_wrlvl_delay,
                                  ddrss_rdwr_dqdqs_local_vars *local_vars,
                                  uint32 clk_freq_khz,
                                  uint8 max_prfs_index);
                                 
/***************************************************************************************************
 Memory read/write routine used for training. 
 ***************************************************************************************************/
void __blocksCopy(uint32 *source, uint32 *destination, uint32 num_words);

#if DSF_PXI_TRAINING_EN
void Calculate_RCW_PXI                      (DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint32 curr_clk_khz);
void Write_PXI_Table_Data(uint32 base_address, uint32* table_data, uint8 table_depth);
void Initialize_PXI_Tables                  (DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 wr_rd, uint8 dbi);
void DDRSS_mem_write_PXI                    (DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 dbi, uint8 prbs);
uint8 *DDRSS_mem_read_per_byte_phase_PXI    (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 phase, uint8 prbs);
uint8 *DDRSS_mem_read_per_byte_DBI_phase_PXI(DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 read_test_loop_cnt, uint8 phase);
uint32 DDRSS_mem_read_per_bit_phase_PXI     (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 compare_result_acc[NUM_DQ_PCH][PINS_PER_PHY], uint8 phase, uint8 prbs);
#else
uint8 *DDRSS_mem_read_per_byte_phase        (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 phase);
uint8 *DDRSS_mem_read_per_byte_DBI_phase    (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 read_test_loop_cnt, uint8 phase);
uint32 DDRSS_mem_read_per_bit_phase         (DDR_STRUCT *ddr, uint8 ch, uint8 cs, PHY_BUS dq, uint8 compare_result_acc[NUM_DQ_PCH][PINS_PER_PHY], uint8 phase);
void DDRSS_mem_write (DDR_STRUCT *ddr, uint8 ch, uint8 cs);
#endif
//================================================================================================//
// DDR PHY DQ READ/WRITE/VREF training
//================================================================================================//


void    DDRSS_cdcref_init               (uint32 cdc_ref[HISTOGRAM_SIZE][4]);                                                              ;
void    DDRSS_cdcref_init_wr            (DDR_STRUCT *ddr, uint32 cdc_ref[HISTOGRAM_SIZE][4]);                                                              ;

//convert steps into LP4 WR Vref split range format
uint8 vknob2vrange(uint8 vknob);
//convert LP4 WR Vref split range format into steps
uint8 vrange2vknob(uint8 lp4_mr_vref);


int DDRSS_get_wr_vref(DDR_STRUCT *ddr, uint8 ch, uint8 cs, uint8 dq, uint32 freq_khz);
int DDRSS_get_active_rd_vref(uint8 ch, uint8 dq, uint32 freq_khz, uint8);
void DDR_PHY_hal_cfg_global_vref_lprx2( uint32 _inst_, uint32 vref_val);
uint8 DDR_PHY_hal_get_global_vref_lprx2( uint32 _inst_ );
void DDR_PHY_hal_cfg_global_vref_hprx( uint32 _inst_, uint32 vref_val);
uint8 DDR_PHY_hal_get_global_vref_hprx( uint32 _inst_ );

/***************************************************************************************************
 Periodic Training
 ***************************************************************************************************/
#define REG_OFFSET_DTTS_SRAM(uint8)     ((uint8 == 0) ? \
                                        BIMC_BASE + SEQ_BIMC_BIMC_S_DDR0_DTTS_SRAM_OFFSET  : \
                                        BIMC_BASE + SEQ_BIMC_BIMC_S_DDR0_DTTS_SRAM_OFFSET)


void Training_DDRSS_DIT(DDR_STRUCT *ddr, 
							DDR_CHANNEL channel, 
							DDR_CHIPSELECT chip_select, 
							uint32 freq, 
							uint8 prfs_index, 
							training_params_t *training_params_ptr,
							uint8			  *local_vars,
							uint8 pre_post
							);

void  DDRSS_DIT_Read (DDR_STRUCT *ddr, 
                      uint8 ch, 
                      uint8 cs, 
                      training_params_t *training_params_ptr,
                      uint8 dit_ave,
                      uint32 (*dit_count)[NUM_CS][NUM_DIE_PCH],
                      uint32 clk_freq_khz);

void  DDRSS_DIT_Runtime (DDR_STRUCT *ddr,
                      uint8 ch,
                      uint8 cs,
                      training_params_t *training_params_ptr,
                      uint32 (*dit_count)[NUM_CS][NUM_DIE_PCH],
                      uint32 clk_freq_khz);

void DDRSS_DIT_Slope(DDR_STRUCT *ddr, 
                     uint8 ch, 
                     uint8 cs, 
                     uint8 die, 
                     uint32 clk_freq_khz,
                     uint16 (*dit_mid_count));

void DDRSS_DIT_Capture(DDR_STRUCT *ddr, 
					   uint8 ch, 
                       uint8 cs, 
                       uint16 dit_runtime_count, 
                       uint32 (*MR_19_18_data));

boolean DDRSS_Periodic_Training_load_dit_struct_to_dtts(DDR_STRUCT *ddr, 
                                                        uint8  ch, 
                                                        DDR_CHIPSELECT chip_select);

/***************************************************************************************************
 Training Data Based on Bus Width
 ***************************************************************************************************/
void DDRSS_Create_Training_Data(uint8 bus_width_pch);


uint32 DDRSS_fail2bit( uint32 fail_pat ,  uint8 fail_perbit[3][NUM_DQ_PCH][PINS_PER_PHY]);
#if defined(DSF_LPDDR3)
void DDRSS_cpy_cdcext_slave_rd_r0tor1(uint8 prfs_x, uint8 ch, training_data *training_data_ptr);
void DDRSS_cpy_cdcext_slave_wr_r0tor1(uint8 prfs_x, uint8 ch, training_data *training_data_ptr);
void DDRSS_cpy_cdcext_slave_wr_r0tor1_CA(uint8 prfs_x, uint8 ch, training_data *training_data_ptr);
#else
void DDRSS_cpy_cdcext_slave_rd_r0tor1(uint8 prfs_x, uint8 ch, training_data *training_data_ptr);
void DDRSS_cpy_cdcext_slave_wr_r0tor1(uint8 prfs_x, uint8 ch, training_data *training_data_ptr);
#endif


void DDRSS_cpy_dram_wr_vref_r0tor1  (DDR_STRUCT *ddr,uint8 ch );



/***************************************************************************************************
 Data eye plots
 ***************************************************************************************************/
void DDRSS_rd_dqdqs_coarse_fine_plot (DDR_STRUCT *ddr, 
                                      training_params_t *training_params_ptr,
                                      uint32 clk_freq_khz);
void DDRSS_wr_dqdqs_coarse_fine_plot (DDR_STRUCT *ddr, 
                                      training_params_t *training_params_ptr,
                                      uint32 clk_freq_khz);

/***************************************************************************************************
 eCDT 2.0
 ***************************************************************************************************/                              
typedef struct
{
    uint8 manufacturer_id;
    uint8 revision_id_1;
    uint8 revision_id_2;
    uint8 density;
} DRAM_INFO;

boolean DDRSS_eCDT_Decode_Entry(DDR_STRUCT *ddr, DDR_CHANNEL channel, uint16 *list, DRAM_INFO *dram);

typedef struct __attribute__((packed)) ddi_train_record
{
  uint8 vref;
  uint8 coarse;
  uint8 fine;
} ddi_train_record;

typedef struct __attribute__((packed)) ddi_plot_record
{
  uint8 vref;
  uint8 coarse;
  uint8 fine;
  uint32 chcs[NUM_CH][NUM_CS];
} ddi_plot_record;

void DDRSS_SED_prints(char training[10],
                             char  param_name[25],
                             uint32  param_steps,
                             uint32  param_value,    
                             char  param_units[25],                          
                             char  vref_type[25],
                             uint32  vref_steps,
                             uint32  vref_value,
                             uint32 freq,
                             uint8  ch,
                             uint32  cs,
                             uint32  byte_lane
                             );
void DDRSS_Post_Config(DDR_STRUCT *ddr);                             
typedef struct sed_print_struct
{
    char    *training;
    char    *param_name;
    uint32  param_steps;
    uint32  param_value;    
    char    *param_units;
    char    *vref_type;
    uint32  vref_steps;
    uint32  vref_value;
    uint32  freq;
    uint32  ch;
    uint32  cs;
    uint32  byte_lane;
}
sed_print_struct_t;
extern uint8 g_abort_flag;
extern uint8 g_sed_flag;
extern sed_print_struct_t g_sed_struct_val;
void DDRSS_SED_prints_struct(void);
extern char g_str_default[]; // define in ddrss_training.c; declare extern in ddrss.h
extern char g_str_dcc_pll0[];
extern char g_str_dcc_pll1[];
extern char *tmp_string_p;
extern char g_str_write[];
extern char g_str_read[];
extern char g_str_error[];
extern char g_str_unit_ps[];
extern char g_str_unit_mV[];
extern char g_str_print_s[];
extern char g_str_print_d[];
void ddr_external_snprintf(char* str, size_t size, const char* format, ...);

void DDRSS_RD_DQS_DCC_Monitor_Based ( DDR_STRUCT              *ddr,
                        uint8                        ch,
                        uint8                        cs,
                        DDR_CHIPSELECT               chip_select,
                        training_params_t            *training_params_ptr,
                        ddrss_rdwr_dqdqs_local_vars  *local_vars,
                        uint32                       clk_freq_khz,
                        uint8                        prfs_index);
void DDR_PHY_hal_rd_io_dqdcc( uint32 _inst_, uint8 rank, uint8 dq_num, short rd_dq_dcc_adj, uint8 prfs_index);
void DDR_PHY_hal_wr_dqdcc_cpy( uint32 _inst_);
void DDR_PHY_hal_wr_io_dqdcc( uint32 _inst_, uint8 rank, uint8 dq_num, short wr_dq_dcc_adj, uint8 prfs_index);
#endif /* __DDRSS_H__ */
 

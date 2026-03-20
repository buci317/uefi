/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Settings/DSF/boot/common/ddr_training_params.c#4 $
$DateTime: 2020/07/30 07:47:09 $
$Author: pwbldsvc $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
06/20/14   ejose        First edit history header. Add new entries at top.
================================================================================*/

#include "ddrss.h"
#include "ddrss_training.h"
void DDRSS_set_training_params (training_params_t *training_params_ptr)
{

   training_params_ptr->dit.max_loopcnt = 10;
   training_params_ptr->dcc.max_loopcnt = 0;

   training_params_ptr->ca_vref.max_loopcnt              = 5;
   training_params_ptr->ca_vref.cdc_training_enable      = 0;
   training_params_ptr->ca_vref.coarse_vref_start_value  = 30;// Start searching only range1
   training_params_ptr->ca_vref.coarse_vref_max_value    = 80; //cover both range0 and range1.
   training_params_ptr->ca_vref.coarse_vref_step         = 1;  //step size of 1 would violate the array size of 0x32.
   training_params_ptr->ca_vref.coarse_cdc_start_value   = 0;
   training_params_ptr->ca_vref.coarse_cdc_max_value     = 0;  //set to 0 if cdc_training_enable = 0
   training_params_ptr->ca_vref.coarse_cdc_step          = 1;
   training_params_ptr->ca_vref.fine_training_enable     = 0; // set to 0 if cdc_training_enable = 0
   training_params_ptr->ca_vref.fine_cdc_max_value       = 0; // set to 0 if cdc_training_enable = 0
   training_params_ptr->ca_vref.fine_cdc_step            = 1;
   training_params_ptr->ca_vref.fine_vref_enable         = 1;
   training_params_ptr->ca_vref.fine_vref_step           = 1;
   training_params_ptr->ca_vref.fine_perbit_start_value  = 0;

   training_params_ptr->wrlvl.max_loopcnt       = 5;
   training_params_ptr->wrlvl.max_coarse_cdc    = 24;
   training_params_ptr->wrlvl.max_fine_cdc      = 12;
   training_params_ptr->wrlvl.coarse_cdc_step   = 1;
   training_params_ptr->wrlvl.fine_cdc_step     = 1;
   training_params_ptr->wrlvl.feedback_percent  = 100;

   training_params_ptr->rcw.max_loopcnt         = 1;
   training_params_ptr->rcw.max_coarse_cdc      = 24;
   training_params_ptr->rcw.max_fine_cdc        = 6;
   training_params_ptr->rcw.coarse_cdc_step     = COARSE_STEP_IN_PS;
   training_params_ptr->rcw.fine_cdc_step       = FINE_STEP_IN_PS;

   training_params_ptr->rd_dqdqs.max_loopcnt                    = 5;
  // training_params_ptr->rd_dqdqs.coarse_vref_start_mprx         = 23;//34
   training_params_ptr->rd_dqdqs.coarse_vref_min_mprx           = 5;//10 //15
   training_params_ptr->rd_dqdqs.coarse_vref_max_mprx           = 45;//48 //30
   training_params_ptr->rd_dqdqs.coarse_vref_start_hprx         = 28;//5
   training_params_ptr->rd_dqdqs.coarse_vref_min_hprx           = 1;//5
   training_params_ptr->rd_dqdqs.coarse_vref_max_hprx           = 18;//63     LPDDR4x = 8 LPDDR4 = 32;
   training_params_ptr->rd_dqdqs.vref_start_value        = 0;
   training_params_ptr->rd_dqdqs.vref_max_value          = 63;
   training_params_ptr->rd_dqdqs.vref_step               = 1;
   training_params_ptr->rd_dqdqs.coarse_cdc_start_value         = 0;
   training_params_ptr->rd_dqdqs.coarse_cdc_max_value           = 24;
   training_params_ptr->rd_dqdqs.cdc_step_2D                = 2;
   training_params_ptr->rd_dqdqs.fine_cdc_start_value           = 0;
   training_params_ptr->rd_dqdqs.fine_cdc_max_value             = 12;//15
   training_params_ptr->rd_dqdqs.min_eye_width_mask_top_enable  = 0;
   training_params_ptr->rd_dqdqs.min_eye_width_mask_top = 5;
   training_params_ptr->rd_dqdqs.min_eye_width_mask_bottom_enable = 0;
   training_params_ptr->rd_dqdqs.min_eye_width_mask_bottom = 5;
   training_params_ptr->rd_dqdqs.min_eye_height_enable = 0;
   training_params_ptr->rd_dqdqs.min_eye_height = 25;
   training_params_ptr->rd_dqdqs.min_eye_width_enable = 0;
   training_params_ptr->rd_dqdqs.min_eye_width = 1;
   training_params_ptr->rd_dqdqs.max_dq_dcc_enable = 0;
   training_params_ptr->rd_dqdqs.max_dq_dcc = 12;

#if defined(DSF_LPDDR3)
training_params_ptr->rd_dqdqs.coarse_vref_start_mprx         = 31;//34
#else
training_params_ptr->rd_dqdqs.coarse_vref_start_mprx         = 23;//34
#endif



   training_params_ptr->wr_dqdqs.max_loopcnt                        = 5;
   training_params_ptr->wr_dqdqs.vref_start_value            = 10;
   training_params_ptr->wr_dqdqs.vref_max_value              = 80;
   training_params_ptr->wr_dqdqs.vref_step                   = 1;
   training_params_ptr->wr_dqdqs.coarse_cdc_start_value             = 0;
   training_params_ptr->wr_dqdqs.coarse_cdc_max_value               = 24;
   training_params_ptr->wr_dqdqs.cdc_step_2D                    = 2;
   training_params_ptr->wr_dqdqs.fine_cdc_start_value               = 0;
   training_params_ptr->wr_dqdqs.fine_cdc_max_value                 = 0xF;
   training_params_ptr->wr_dqdqs.dbi_offset  = 4;
   training_params_ptr->wr_dqdqs.min_eye_width_mask_top_enable = 0;
   training_params_ptr->wr_dqdqs.min_eye_width_mask_top = 10;
   training_params_ptr->wr_dqdqs.min_eye_width_mask_bottom_enable = 0;
   training_params_ptr->wr_dqdqs.min_eye_width_mask_bottom = 10;
   training_params_ptr->wr_dqdqs.min_eye_height_enable = 0;
   training_params_ptr->wr_dqdqs.min_eye_height = 38;
   training_params_ptr->wr_dqdqs.min_eye_width_enable = 0;
   training_params_ptr->wr_dqdqs.min_eye_width = 1;
   training_params_ptr->wr_dqdqs.max_dqs_io_dcc_enable = 0;
   training_params_ptr->wr_dqdqs.max_dqs_io_dcc = 12; 

  #if defined(DSF_LPDDR3)
   training_params_ptr->ca.max_loopcnt              = 10;//5
   training_params_ptr->ca.coarse_cdc_start_value   = 1;
   training_params_ptr->ca.coarse_cdc_max_value     = 24;
   training_params_ptr->ca.coarse_cdc_step          = 1;
   training_params_ptr->ca.fine_training_enable     = 1;
   training_params_ptr->ca.fine_cdc_max_value       =12;
   training_params_ptr->ca.fine_cdc_step            = 1;
  #endif

// DDR abort values for SLT prints
   	training_params_ptr->ddr_abort.g_sed_flag								= 1;     
	training_params_ptr->ddr_abort.rcw_range_enable							= 1;
	training_params_ptr->ddr_abort.min_tDQSCK								= 1500;
	training_params_ptr->ddr_abort.max_tDQSCK								= 3500;
	training_params_ptr->ddr_abort.tdqs2dq_range_enable						= 1;
	training_params_ptr->ddr_abort.min_tdqs2dq								= 200;
	training_params_ptr->ddr_abort.max_tdqs2dq								= 800;
	training_params_ptr->ddr_abort.wrlvl_delta_enable						= 1;
	training_params_ptr->ddr_abort.max_dqs_cm_dcc_enable					= 1;
	training_params_ptr->ddr_abort.max_dqs_cm_dcc							= 12;
	training_params_ptr->ddr_abort.max_dqs_io_dcc_enable					= 1;
	training_params_ptr->ddr_abort.max_dqs_io_dcc							= 12;
	training_params_ptr->ddr_abort.max_ck_cm_dcc_enable						= 1;
	training_params_ptr->ddr_abort.max_ck_cm_dcc							= 12;
	training_params_ptr->ddr_abort.max_ck_io_dcc_enable						= 1;
	training_params_ptr->ddr_abort.max_ck_io_dcc							= 12;
	training_params_ptr->ddr_abort.max_rd_dqs_dcc_enable					= 1;
	training_params_ptr->ddr_abort.max_rd_dqs_dcc							= 14; 
	training_params_ptr->ddr_abort.min_rd_eye_width_enable					= 1;
	training_params_ptr->ddr_abort.min_rd_eye_width							= 14;
	training_params_ptr->ddr_abort.min_rd_eye_width_mask_top_enable			= 1;
	training_params_ptr->ddr_abort.min_rd_eye_width_mask_top				= 5; 
	training_params_ptr->ddr_abort.min_rd_eye_width_mask_bottom_enable		= 1;
	training_params_ptr->ddr_abort.min_rd_eye_width_mask_bottom				= 5;
	training_params_ptr->ddr_abort.min_rd_eye_height_HP_enable				= 1;
	training_params_ptr->ddr_abort.min_rd_eye_height_HP						= 25;
	training_params_ptr->ddr_abort.min_rd_eye_height_MP_enable				= 1;
	training_params_ptr->ddr_abort.min_rd_eye_height_MP						= 8; // Modify this
	training_params_ptr->ddr_abort.min_rd_setup_enable						= 1;
	training_params_ptr->ddr_abort.min_rd_setup								= 3; // Modify this
	training_params_ptr->ddr_abort.min_rd_hold_enable						= 1;
	training_params_ptr->ddr_abort.min_rd_hold								= 3; // Modify this
	training_params_ptr->ddr_abort.min_wr_eye_width_enable					= 1;
	training_params_ptr->ddr_abort.min_wr_eye_width							= 14;
	training_params_ptr->ddr_abort.min_wr_eye_width_mask_top_enable			= 1;
	training_params_ptr->ddr_abort.min_wr_eye_width_mask_top				= 10; // Kamorta
	training_params_ptr->ddr_abort.min_wr_eye_width_mask_bottom_enable		= 1;
	training_params_ptr->ddr_abort.min_wr_eye_width_mask_bottom				= 10; // Kamorta
	training_params_ptr->ddr_abort.min_wr_eye_height_enable					= 1;
	training_params_ptr->ddr_abort.min_wr_eye_height						= 28;
	training_params_ptr->ddr_abort.min_wr_setup_enable						= 1;
	training_params_ptr->ddr_abort.min_wr_setup								= 3;
	training_params_ptr->ddr_abort.min_wr_hold_enable						= 1;
	training_params_ptr->ddr_abort.min_wr_hold								= 3;
	//training_params_ptr->ddr_abort.rx_io_cal_enable							= 1;
	//training_params_ptr->ddr_abort.rx_cal_min								= 0;
	//training_params_ptr->ddr_abort.rx_cal_max								= 31;

}


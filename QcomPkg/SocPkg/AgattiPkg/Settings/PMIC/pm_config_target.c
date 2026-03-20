/*! \file
 *  
 *  \brief  
 *   pm_config_target.c
 *  \details 
 *   This file contains customizable target specific 
 *   driver settings & PMIC registers. This file is generated from database functional
 *   configuration information that is maintained for each of the targets.
 *  
 *    PMIC code generation Version: 1.0.0.0
 *    PMIC code generation Resource Setting Information Version: VU.Please Provide Valid Label - Not Approved
 *    PMIC code generation Software Register Information Version: VU.Please Provide Valid Label - Not Approved
 *    PMIC code generation Processor Allocation Information Version: VU.Please Provide Valid Label - Not Approved
 *    This file contains code for Target specific settings and modes.
 *  
 *  &copy; Copyright 2010-2020 QUALCOMM Technologies Incorporated, All Rights Reserved
 */

/*===========================================================================

                        EDIT HISTORY FOR MODULE

  This document is created by a code generator, therefore this section will
  not contain comments describing changes made to the module.


when       who     what, where, why
--------   ---     ----------------------------------------------------------
02/02/18   pxm     Revise LPG channel for RGB.
07/29/17   sv      Added support for pm_rgb_pmic_index_type config data
05/15/17   aab     Added more config items on sbl_schg_pbs_temp_monitor_config[]
05/01/17   aab     Added support for pm_rgb_specific_data_type config data
04/28/17   aab     Added pm_device_index_type config data
03/14/17   pxm     Enable ICL and set to 1500 mA.
02/13/17    al     Add support to read PBS from REV_ID
01/11/17   pxm     add support for PBS triggered AFP
12/16/16   pxm     Added support for fake battery id range configuration
10/20/16   aab     Added support for Batt_therm Out of bound temperature check
10/13/16   pxm     Updated charger Wdog default configuration
09/17/16   aab     Updated Wipower charger default power level. 
09/17/16   aab     Added WiPower charging wait time as configurable 
08/25/16   pxm     Add skin temperature threshold configuration parameter  
08/12/16   aab     Added debugboard detection support
07/05/16   aab     Cleanup unused data
05/27/16   pxm     Add sbl_schg_wipower_specific_data[1]
04/29/16   aab     Added sbl_pon_specific_data[]
03/24/16   al      Add keypress support
03/29/16   al      Updating for newer target
03/15/16   aab     Driver update (Support for PMI8998)
02/16/16   aab     Creation
===========================================================================*/
/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/
#include "pm_lpg_driver.h"
#include "pm_vib_driver.h"
#include "pm_bmd_driver.h"

#include "pm_resource_manager.h"
#include "pm_pbs_info.h"
#include "pm_pbs_driver.h"
#include "pm_config_target.h"
#include "pm_sbl_boot.h"

#include "pm_chg.h"
#include "pm_app_pon.h"

#include "rpmh_common.h"
#include "device_info.h"
#include "pm_app_rgb.h"
#include "pm_app_haptics.h"


 /************************************************ DRIVER DATA *********************************/
                         //PM2xx, 
uint32 num_of_ldo[]        = {22,    0,     0,     0,       0,       0 };  
uint32 num_of_smps[]       = { 4,    0,     0,     0,       0,       0 };  
uint32 num_of_gpio[]       = {10,    0,     0,     0,       0,       0 };  
uint32 num_of_rtc[]        = { 1,    0,     0,     0,       0,       0 }; 
uint32 num_of_megaxo[]     = { 0,    0,     0,     0,       0,       0 };  
uint32 num_of_boost[]      = { 0,    0,     0,     0,       0,       0 };  
uint32 num_of_bob[]        = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_vs[]         = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_lpg_chan[]   = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_pwron[]      = { 1,    0,     0,     0,       0,       0 }; 
uint32 num_of_misc[]       = { 1,    0,     0,     0,       0,       0 }; 
uint32 num_of_rgb[]        = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_wled[]       = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_charger[]    = { 1,    0,     0,     0,       0,       0 }; 
uint32 num_of_bmd[]        = { 1,    0,     0,     0,       0,       0 }; 
uint32 num_of_coincell[]   = { 1,    0,     0,     0,       0,       0 }; 
uint32 num_of_fg[]         = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_ibb[]        = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_lab[]        = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_ab[]         = { 0,    0,     0,     0,       0,       0 };   
uint32 num_of_oledb[]      = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_vib[]        = { 1,    0,     0,     0,       0,       0 };   
uint32 num_of_pbs_client[] = { 2,    0,     0,     0,       0,       0 }; 
uint32 num_of_haptics[]    = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_lcdb[]       = { 0,    0,     0,     0,       0,       0 }; 
uint32 num_of_pwm[]        = { 3,    0,     0,     0,       0,       0 }; 
uint32 num_of_sdam[]       = { 7,    0,     0,     0,       0,       0 }; 
uint32 num_of_qgauge[]     = { 1,    0,     0,     0,       0,       0 }; 

pm_lpg_specific_info_type lpg_specific[1] =  
{
    {49}
};

pm_vib_specific_data_type
vib_specific[1] = 
{
  {1200, 3100}
};


pm_sbl_pon_specific_data_type
sbl_pon_specific_data[1] = 
{
   {
      {
         16,                              // s3 timer value  (max value: 128 sec)
         PM_APP_PON_RESET_SOURCE_KPDPWR,  // pm_app_pon_reset_source_type
         PM_DISABLE_CONFIG                // PM_DISABLE_CONFIG / PM_ENABLE_CONFIG
      }, 
   }
};



pm_chg_charger_config_type pm_charger_config =
{
  .pmic_index_charger                 = 0,                                          // PMIC_A, Cocos
  .dead_battery_threshold             = 3450,                                       // Increase UEFI bootup threshold to 3.45V. This will allow UEFI to draw additional current from USBIN 
  .debug_board_id_range               = {.min_in_ohm = 2000, .max_in_ohm = 14000 }, // The battery ID range for debug board
  .afp                                = {.too_hot_afp_threshold = 75, .enable_afp_hot = TRUE,
                                         .too_cold_afp_threshold = -20, .enable_afp_cold = TRUE}
};



pm_sbl_specific_data_type
sbl_specific_data[1] = {
  {
    .verbose_uart_logging = FALSE,      // Enable/disable verbose UART logging
    .rfclk2_config_flag   = FALSE,      // FALSE: Default, TRUE: Disable RFCLK2
    .swire_cfg            = {FALSE, PM_SWIRE_MAP_A},  // Swire map configuration
  }
};



pm_device_index_type pm_device_index =
{
   0,  //Primary PMIC Device Index   (PM6125)
   0,  //Interface PMIC Device Index (PMI632)
   0,  //Haptics pmic index
};

pm_rgb_pmic_index_type pm_rgb_pmic_index =
{
   0,   // RGB LED is on PMI632
   //0   // Notification RGB LED PMIC index - future purpose when multiple RGB exists on different PMIC's
};

pm_rgb_specific_data_type
rgb_specific_data =
{
  .rgb_pmic                   = PMIC_A,
  .is_rgb_periph_present      = FALSE, //Misc is controlling RG LED
  .rgb_dim_level_max          = 0x1FF,
  .led_pwm_rsc                = {PM_PWM_RESOURCE_PWM_2, PM_PWM_RESOURCE_PWM_2,  PM_PWM_RESOURCE_PWM_1}, //Turn on Green Led instead of Blue (SD card ramdump collection uses blue)
}; 


pm_pbs_info_data_type pm_pbs_info_data_a =
{
  .pbs_otp_start_addr    = 0x0,                /* PBS OTP MEMORY Start Address */
  .pbs_otp_mem_size      = 512,                /* PBS OTP MEMORY Size */
  .pbs_ram_start_addr    = 0x800,              /* PBS RAM MEMORY Start Address */
  .pbs_ram_mem_size      = 1536,               /* PBS RAM MEMORY Size */
  .skip_verify_supported = TRUE,               /* Skip Ram Image Word Range Supported */
  .skip_verify_start     = 0x4,                 /* Skip Ram Image Word Range Start Word */
  .skip_verify_end       = 0x5,                 /* Skip Ram Image Word Range End Word */
  .pbs_info_place_holder = PM_PBS_INFO_IN_OTP, /* Place where PBS Info stored */
  .perph_base_addr       = 0x00,               /* Periph BASE_ADDRESS */
  .trim_num              = 0x00,               /* trim_num  */
  .tp_rev                = 0x00,               /* tp_rev    */
  .fab_id                = 0x00,               /* fab_id    */
  .wafer_id              = 0x00,               /* wafer_id  */
  .x_co_ordi             = 0x00,               /* x_co_ordi */
  .y_co_ordi             = 0x00,               /* y_co_ordi */
  .lot_id                = 0x00,               /* lot_id_01_00 */
  .mfg_id                = 0x00,               /* mfg_id    */
 
};


pm_pbs_info_data_type *pm_pbs_info_data[] = {&pm_pbs_info_data_a};


/* max_num_seqs, ram_start_addr, poff_trig_id, poff_otp_addr, warmreset_trig_id, warmreset_otp_addr */
pm_pbs_custom_seq_data_type pbs_custom_seq_data_a = {2, 0x07DC, 3, 0x000C, 2, 0x0008};


pm_pbs_custom_seq_data_type* pbs_custom_seq_data[] = 
{
   NULL,
   NULL,
   NULL,
   NULL,
};

const uint8 pm_periph_bitmap[][PM_MAX_NUM_SLAVE_IDS_PER_PMIC][PM_MAX_BITMAP_ENTRIES] =
{
  /* cocos */
  {
    {
      0x72, 0x1f, 0x6f, 0x04, 
      0x10, 0x11, 0xc7, 0x12, 
      0x00, 0x01, 0x77, 0x0e, 
      0x07, 0x00, 0xff, 0x00, 
      0x00, 0x00, 0x00, 0x00, 
      0x40, 0x80, 0x7f, 0x00, 
      0xff, 0x03, 0x00, 0x00, 
      0x00, 0x00, 0x0e, 0x00, 
      
    },
    {
      0x02, 0x00, 0xd1, 0xb6, 
      0x00, 0x00, 0x00, 0x00, 
      0xff, 0xff, 0x7f, 0x00, 
      0x00, 0x00, 0x00, 0x00, 
      0x00, 0x00, 0x00, 0x02, 
      0x00, 0x00, 0x00, 0x70, 
      0x00, 0x00, 0x08, 0x00, 
      0x00, 0x00, 0x00, 0x00, 
      
    },
  },
  
};

/*key press in milli seconds for valid boot*/
pm_pwrkey_dbnc_chk_type pm_pon_pwrkey_dbnc_chk[] =
{
  {
    .chk_at = PM_PON_PWRKEY_DBNC_CHK_AT_CORE,  // check key press at
    .dbnc_time_msec = 1200,                    // valid debounce time msec
    .sdam_dbnc_supported = TRUE,               // SDAM support for reading dbnc time
    .pmic_index = 0,                           // primary pmic index
    .min_pmic_rev = 1,                         // minimum revision of pmic supporting SDAM RTC VAL
    .sdam_periph_index = PM_SDAM_2,            // SDAM peripheral
    .sdam_key_press_offset = 26,               // MEM_026
    .sdam_key_release_offset = 30,             // MEM_030
  }
};

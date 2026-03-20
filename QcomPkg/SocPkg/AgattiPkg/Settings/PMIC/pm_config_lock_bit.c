/*! \file
 *  
 *  \brief  
 *   pm_config_lock_bit.c
 *  \details 
 *   This file contains customizable target specific 
 *   driver settings & PMIC registers.
 *  
 * &copy; Copyright (c) 2018 Qualcomm Technologies, Inc.  All Rights Reserved. 
 */

/*===========================================================================

                        EDIT HISTORY FOR MODULE

  This document is created by a code generator, therefore this section will
  not contain comments describing changes made to the module.


when       who     what, where, why
--------   ---     ----------------------------------------------------------
05/01/18   al      Creation
===========================================================================*/
/*===========================================================================

                     INCLUDE FILES 

===========================================================================*/


#include "pm_resources_and_types.h"

pm_lock_by_bit_info pm_lock_by_bit_arr [] =
{ 
#if 0
 /*Periph ID, SID, Lock Owner, Lock Value */ 
  { 0x04,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* BUS   */
  { 0x05,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* INT   */
  { 0x06,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* SPMI   */
  { 0x09,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC   */
  { 0x0A,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VREF_LPDDR3   */
  { 0x0B,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VREF_MSM   */
  { 0x0C,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VREF_TXDAC   */
  { 0x28,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* COIN   */
  { 0x2C,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MBG1   */
  { 0x30,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* ADC_QG7_CMN2   */
  { 0x32,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* ADC_QG2_MDM   */
  { 0x36,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* ADC_QG3_PBS   */
  { 0x39,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* ADC_QG6_CMN   */
  { 0x3C,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VDDGEN   */
  { 0x50,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* XO   */
  { 0x51,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* LN_BB_CLK1   */
  { 0x52,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* LN_BB_CLK2   */
  { 0x54,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* RF_CLK1   */
  { 0x55,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* RF_CLK2   */
  { 0x56,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* RF_CLK3   */
  { 0x59,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* CLK_DIST   */
  { 0x5A,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* SLEEP_CLK1   */
  { 0x60,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* RTC_RW   */
  { 0x70,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CORE   */
  { 0x71,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CLIENT0   */
  { 0x72,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CLIENT1   */
  { 0x73,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS1   */
  { 0x74,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS2   */
  { 0x75,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS3   */
  { 0x76,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS4   */
  { 0x77,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_TIMERS   */
  { 0xC0,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* GPIO01   */
  { 0x14,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S1_CTRL   */
  { 0x16,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S1_FREQ   */
  { 0x17,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S2_CTRL   */
  { 0x19,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S2_FREQ   */
  { 0x1A,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S3_CTRL   */
  { 0x1C,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S3_FREQ   */
  { 0x1D,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S4_CTRL   */
  { 0x1F,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S4_FREQ   */
  { 0x10,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_L_CHGR   */
  { 0x11,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_L_DCDC   */
  { 0x12,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_L_BATIF   */
  { 0x13,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_L_USB   */
  { 0x15,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_L_TYPEC   */
  { 0x16,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_L_MISC   */
  { 0x1A,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* BMD   */
  { 0x24,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* TEMP_ALARM   */
  { 0x31,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* ADC_QG1_USR   */
  { 0x37,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* ADC_QG4_CAL   */
  { 0x48,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* QGAUGE   */
  { 0x5B,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* DIV_CLK1   */
  { 0x61,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* RTC_ALARM   */
  { 0x62,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* RTC_TIMER   */
  { 0xA6,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_L_FLASH   */
  { 0xAF,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SDAM_CORE   */
  { 0xC1,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO02   */
  { 0xC2,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO03   */
  { 0xC3,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO04   */
  { 0xC4,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO05   */
  { 0xC5,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO06   */
  { 0xC6,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO07   */
  { 0xC7,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO08   */
  { 0xC8,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO09   */
  { 0xC9,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO10   */
  { 0xF1,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* CDC_ANA_P0   */
  { 0xF2,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* CDC_DIG_P4   */
  { 0xF3,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* CDC_DIG_P8   */
  { 0x01,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* REVID   */
  { 0x08,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* PON   */
  { 0xB0,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM1   */
  { 0xB1,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM2   */
  { 0xB2,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM3   */
  { 0xB3,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM4   */
  { 0xB4,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM5   */
  { 0xB5,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM6   */
  { 0xB6,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM7   */
  { 0x01,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* REVID1   */
  { 0x10,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* BUCK_CMN_MOD   */
  { 0x40,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO01   */
  { 0x41,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO02   */
  { 0x42,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO03   */
  { 0x43,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO04   */
  { 0x44,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO05   */
  { 0x45,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO06   */
  { 0x46,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO07   */
  { 0x47,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO08   */
  { 0x48,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO09   */
  { 0x49,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO10   */
  { 0x4A,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO11   */
  { 0x4B,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO12   */
  { 0x4C,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO13   */
  { 0x4D,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO14   */
  { 0x4E,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO15   */
  { 0x4F,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO16   */
  { 0x50,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO17   */
  { 0x51,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO18   */
  { 0x52,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO19   */
  { 0x53,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO20   */
  { 0x54,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO21   */
  { 0x55,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO22   */
  { 0x56,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* VIB_LDO   */
  { 0x99,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* BCAL_VIRTUAL_SLAVE   */
  { 0xBC,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* PWM1   */
  { 0xBD,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* PWM2   */
  { 0xBE,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* PWM3   */
  { 0xD3,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* MVFLASH   */ 
#endif
};

uint32 lock_by_bit_arr_size[] = {sizeof(pm_lock_by_bit_arr)/sizeof(pm_lock_by_bit_info)};

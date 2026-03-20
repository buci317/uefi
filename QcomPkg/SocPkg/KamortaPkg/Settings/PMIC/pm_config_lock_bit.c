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
/*Periph ID, SID, Lock Owner, Lock Value */ 
  { 0x01,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* REVID   */
  { 0x08,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* PON   */
  { 0x31,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_CORE1_USR   */
  { 0x32,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_CORE2_MDM   */
  { 0x35,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_CORE5_BTM4   */
  { 0x36,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_CORE3_PBS   */
  { 0x37,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_CORE4_CAL   */
  { 0x38,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_CORE5_BTM2   */
  { 0x39,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_CORE6_CMN   */
  { 0xB0,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM1   */
  { 0xB1,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM2   */
  { 0xB2,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM3   */
  { 0xB3,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM4   */
  { 0xB4,  0,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM5   */
  { 0x01,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* REVID1   */
  { 0x0F,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* BCAL_VIRTUAL_SLAVE   */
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
  { 0x56,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO23   */
  { 0x57,  1,  PM_IMG_NONE,  LOCKED_NONE},   /* LDO24   */
  { 0x01,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* REVID   */
  { 0x08,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* PON   */
  { 0x30,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_QG7_CMN2   */
  { 0x31,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_QG1_USR   */
  { 0x32,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_QG2_MDM   */
  { 0x35,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_QG5_BTM4   */
  { 0x37,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_QG4_CAL   */
  { 0x38,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_QG5_BTM2   */
  { 0x39,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* ADC_QG6_CMN   */
  { 0x3D,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* BCLBIG_COMP   */
  { 0x3E,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* BCLBIG_PLM   */
  { 0x3F,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* BCL_COMP_MDM   */
  { 0xB0,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM1   */
  { 0xB1,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM2   */
  { 0xB2,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM3   */
  { 0xB3,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM4   */
  { 0xB4,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM5   */
  { 0xB5,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM6   */
  { 0xB6,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM7   */
  { 0xB7,  2,  PM_IMG_NONE,  LOCKED_NONE},   /* SDAM8   */
  { 0x01,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* REVID1   */
  { 0x57,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* VIB_LDO   */
  { 0xB3,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* PWM1   */
  { 0xB4,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* PWM2   */
  { 0xB5,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* PWM3   */
  { 0xB6,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* PWM4   */
  { 0xB7,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* PWM5   */
  { 0xD0,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* RGB   */
  { 0xD3,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* MVFLASH   */
  { 0xEC,  3,  PM_IMG_NONE,  LOCKED_NONE},   /* LCDB   */
  { 0x24,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* TEMP_ALARM   */
  { 0x5B,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* DIV_CLK   */
  { 0x61,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* RTC_ALARM   */
  { 0x62,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* RTC_TIMER   */
  { 0xC0,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO01   */
  { 0xC2,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO03   */
  { 0xC4,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO05   */
  { 0xC6,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO07   */
  { 0xC7,  0,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO08   */
  { 0xB3,  1,  PM_IMG_CORE,  LOCKED_CLOSED},   /* PWM   */
  { 0x10,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_CHGR   */
  { 0x11,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_DCDC   */
  { 0x12,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_BATIF   */
  { 0x13,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_USB   */
  { 0x15,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_TYPE_C   */
  { 0x16,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_MISC   */
  { 0x18,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_FREQ   */
  { 0x19,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_OTP_HDR   */
  { 0x1A,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* BMD   */
  { 0x24,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* TEMP_ALARM   */
  { 0x2C,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* MBG1   */
  { 0x48,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* QGAUGE   */
  { 0x5B,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* DIV_CLK1   */
  { 0x73,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* PBS_CLIENT2   */
  { 0x74,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* PBS_CLIENT3   */
  { 0xA6,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* SCHG_M_FLASH   */
  { 0xC0,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO01   */
  { 0xC1,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO02   */
  { 0xC2,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO03   */
  { 0xC4,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO05   */
  { 0xC5,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO06   */
  { 0xC6,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO07   */
  { 0xC7,  2,  PM_IMG_CORE,  LOCKED_CLOSED},   /* GPIO08   */
  { 0x04,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* BUS   */
  { 0x05,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* INT   */
  { 0x06,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* SPMI   */
  { 0x07,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* SPMI_MASTER   */
  { 0x09,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC   */
  { 0x0A,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VREF_LPDDR3   */
  { 0x0B,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VREF_MSM   */
  { 0x28,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* COIN   */
  { 0x2C,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MBG1   */
  { 0x3C,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VDDGEN   */
  { 0x3D,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VREG_SPMI   */
  { 0x50,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* XO   */
  { 0x51,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* LN_BB_CLK1   */
  { 0x52,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* LN_BB_CLK2   */
  { 0x53,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* LN_BB_CLK3   */
  { 0x54,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* RF_CLK1   */
  { 0x55,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* RF_CLK2   */
  { 0x56,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* CLK_NOCONN   */
  { 0x59,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* CLK_DIST   */
  { 0x5A,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* SLEEP_CLK1   */
  { 0x60,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* RTC_RW   */
  { 0x70,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CORE   */
  { 0x71,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CLIENT0   */
  { 0x72,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CLIENT1   */
  { 0x73,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS1   */
  { 0x74,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS2   */
  { 0x75,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS3   */
  { 0x76,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PSTM1   */
  { 0xC1,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* GPIO02   */
  { 0xC3,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* GPIO04   */
  { 0xC5,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* GPIO06   */
  { 0xC8,  0,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* GPIO09   */
  { 0x14,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S1_CTRL   */
  { 0x15,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S1_PS   */
  { 0x16,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S1_FREQ   */
  { 0x17,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S2_CTRL   */
  { 0x18,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S2_PS   */
  { 0x19,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S2_FREQ   */
  { 0x1A,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S3_CTRL   */
  { 0x1B,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S3_PS   */
  { 0x1C,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S3_FREQ   */
  { 0x1D,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S4_CTRL   */
  { 0x1E,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S4_PS   */
  { 0x1F,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S4_FREQ   */
  { 0x20,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S5_CTRL   */
  { 0x21,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S5_PS   */
  { 0x22,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S5_FREQ   */
  { 0x23,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S6_CTRL   */
  { 0x24,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S6_PS   */
  { 0x25,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S6_FREQ   */
  { 0x26,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S7_CTRL   */
  { 0x27,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S7_PS   */
  { 0x28,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S7_FREQ   */
  { 0x29,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S8_CTRL   */
  { 0x2A,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S8_PS   */
  { 0x2B,  1,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* S8_FREQ   */
  { 0x04,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* BUS   */
  { 0x05,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* INT   */
  { 0x06,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* SPMI_S   */
  { 0x09,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC   */
  { 0x3C,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* VDDGEN   */
  { 0x59,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* CLK_DIST   */
  { 0x70,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CORE   */
  { 0x71,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CLIENT0   */
  { 0x72,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* PBS_CLIENT1   */
  { 0x75,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS1   */
  { 0x76,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS2   */
  { 0x77,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* MISC_PBS3   */
  { 0xC3,  2,  PM_IMG_LOADER,  LOCKED_CLOSED},   /* GPIO04   */
};

uint32 lock_by_bit_arr_size[] = {sizeof(pm_lock_by_bit_arr)/sizeof(pm_lock_by_bit_info)};

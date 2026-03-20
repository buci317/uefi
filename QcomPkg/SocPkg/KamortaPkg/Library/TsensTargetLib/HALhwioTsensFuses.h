#ifndef __HALHWIOTSENSFUSES_H__
#define __HALHWIOTSENSFUSES_H__
/*
===========================================================================
*/
/**
  @file HALhwioTsensFuses.h
  @brief Auto-generated HWIO interface include file.

  Reference chip release:
  (Kamorta) [kamorta_v1_security_control_1.0_p3q3r22]
 
  This file contains HWIO register definitions for the following modules:
    SECURITY_CONTROL_CORE

  'Include' filters applied: QFPROM_CORR_CALIB.*[SECURITY_CONTROL_CORE] 

  Generation parameters: 
  { 'filename': 'HALhwioTsensFuses.h',
    'header': '#include "msmhwiobase.h"',
    'module-filter-exclude': {},
    'module-filter-include': {'SECURITY_CONTROL_CORE': ['QFPROM_CORR_CALIB.*']},
    'modules': ['SECURITY_CONTROL_CORE']}
*/
/*
  ===========================================================================

  Copyright (c) 2019 Qualcomm Technologies, Inc.
  All Rights Reserved.
  Confidential and Proprietary - Qualcomm Technologies, Inc.

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  Qualcomm Technologies, Inc. and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of Qualcomm Technologies, Inc.

  ===========================================================================

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Library/TsensTargetLib/HALhwioTsensFuses.h#3 $
  $DateTime: 2019/11/28 00:26:32 $
  $Author: pwbldsvc $

  ===========================================================================
*/

#include "msmhwiobase.h"

/*----------------------------------------------------------------------------
 * MODULE: SECURITY_CONTROL_CORE
 *--------------------------------------------------------------------------*/

#define SECURITY_CONTROL_CORE_REG_BASE                                                               (SECURITY_CONTROL_BASE      + 0x00000000)
#define SECURITY_CONTROL_CORE_REG_BASE_SIZE                                                          0x7000
#define SECURITY_CONTROL_CORE_REG_BASE_USED                                                          0x6400




#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042bc)
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW12_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW12_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B63_BMSK                                          0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B63_SHFT                                                0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B62_BMSK                                          0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B62_SHFT                                                0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B61_BMSK                                          0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B61_SHFT                                                0x1d
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B60_BMSK                                          0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B60_SHFT                                                0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B59_BMSK                                           0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B59_SHFT                                                0x1b
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B58_BMSK                                           0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B58_SHFT                                                0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B57_BMSK                                           0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B57_SHFT                                                0x19
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B56_BMSK                                           0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B56_SHFT                                                0x18
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B55_BMSK                                            0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B55_SHFT                                                0x17
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B54_BMSK                                            0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B54_SHFT                                                0x16
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B53_BMSK                                            0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B53_SHFT                                                0x15
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B52_BMSK                                            0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B52_SHFT                                                0x14
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_TSENS0_BASE1_BMSK                                              0xffc00
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_TSENS0_BASE1_SHFT                                                  0xa
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_TSENS0_BASE0_BMSK                                                0x3ff
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_TSENS0_BASE0_SHFT                                                  0x0

#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042c0)
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW13_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW13_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_SPARE_R88_B31_BMSK                                          0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_SPARE_R88_B31_SHFT                                                0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_SPARE_R88_B30_BMSK                                          0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_SPARE_R88_B30_SHFT                                                0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS5_OFFSET_BMSK                                          0x3e000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS5_OFFSET_SHFT                                                0x19
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS4_OFFSET_BMSK                                           0x1f00000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS4_OFFSET_SHFT                                                0x14
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS3_OFFSET_BMSK                                             0xf8000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS3_OFFSET_SHFT                                                 0xf
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS2_OFFSET_BMSK                                              0x7c00
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS2_OFFSET_SHFT                                                 0xa
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS1_OFFSET_BMSK                                               0x3e0
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS1_OFFSET_SHFT                                                 0x5
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS0_OFFSET_BMSK                                                0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS0_OFFSET_SHFT                                                 0x0

#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042c4)
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW13_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW13_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B63_BMSK                                          0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B63_SHFT                                                0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B62_BMSK                                          0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B62_SHFT                                                0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS11_OFFSET_BMSK                                         0x3e000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS11_OFFSET_SHFT                                               0x19
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS10_OFFSET_BMSK                                          0x1f00000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS10_OFFSET_SHFT                                               0x14
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS9_OFFSET_BMSK                                             0xf8000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS9_OFFSET_SHFT                                                 0xf
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS8_OFFSET_BMSK                                              0x7c00
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS8_OFFSET_SHFT                                                 0xa
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS7_OFFSET_BMSK                                               0x3e0
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS7_OFFSET_SHFT                                                 0x5
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS6_OFFSET_BMSK                                                0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS6_OFFSET_SHFT                                                 0x0

#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042c8)
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW14_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW14_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_CPR_RESERVED_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_CPR_RESERVED_SHFT                                                 0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS_CAL_SEL_BMSK                                          0x70000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS_CAL_SEL_SHFT                                                0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B27_BMSK                                           0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B27_SHFT                                                0x1b
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B26_BMSK                                           0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B26_SHFT                                                0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B25_BMSK                                           0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B25_SHFT                                                0x19
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B24_BMSK                                           0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B24_SHFT                                                0x18
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B23_BMSK                                            0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B23_SHFT                                                0x17
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B22_BMSK                                            0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B22_SHFT                                                0x16
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B21_BMSK                                            0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B21_SHFT                                                0x15
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B20_BMSK                                            0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B20_SHFT                                                0x14
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS15_OFFSET_BMSK                                            0xf8000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS15_OFFSET_SHFT                                                0xf
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS14_OFFSET_BMSK                                             0x7c00
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS14_OFFSET_SHFT                                                0xa
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS13_OFFSET_BMSK                                              0x3e0
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS13_OFFSET_SHFT                                                0x5
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS12_OFFSET_BMSK                                               0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS12_OFFSET_SHFT                                                0x0


#endif /* __HALHWIOTSENSFUSES_H__ */

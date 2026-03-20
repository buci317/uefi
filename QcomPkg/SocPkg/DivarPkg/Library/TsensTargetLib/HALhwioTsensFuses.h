#ifndef __HALHWIOTSENSFUSES_H__
#define __HALHWIOTSENSFUSES_H__
/*
===========================================================================
*/
/**
    @file HALhwioTsensFuses.h
    @brief Auto-generated HWIO interface include file.

    Reference chip release:
        SM6225 (Divar) [divar_v1.0_p3q2r40_BTO]
 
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

    Copyright (c) 2021 Qualcomm Technologies, Inc.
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

    $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/TsensTargetLib/HALhwioTsensFuses.h#2 $
    $DateTime: 2021/04/21 05:18:29 $
    $Author: pwbldsvc $

    ===========================================================================
*/

#include "msmhwiobase.h"

/*----------------------------------------------------------------------------
 * MODULE: SECURITY_CONTROL_CORE
 *--------------------------------------------------------------------------*/

#define SECURITY_CONTROL_CORE_REG_BASE                                                                (SECURITY_CONTROL_BASE            + 0x00000000)
#define SECURITY_CONTROL_CORE_REG_BASE_SIZE                                                           0x7000
#define SECURITY_CONTROL_CORE_REG_BASE_USED                                                           0x6400

#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4268)
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW0_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW0_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B31_BMSK                                            0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B31_SHFT                                                    31
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B30_BMSK                                            0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B30_SHFT                                                    30
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HS_REFCLK_SEL_BMSK                                 0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HS_REFCLK_SEL_SHFT                                         29
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HSTX_TRIM_LSB_BMSK                                 0x1e000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HSTX_TRIM_LSB_SHFT                                         25
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_24_BMSK                                               0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_24_SHFT                                                      24
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_23_BMSK                                                0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_23_SHFT                                                      23
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_22_BMSK                                                0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_22_SHFT                                                      22
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_21_BMSK                                                0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_21_SHFT                                                      21
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_20_BMSK                                                0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_61_20_SHFT                                                      20
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B19_BMSK                                               0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B19_SHFT                                                    19
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QTISSOT_TRIM_VAL_BMSK                                            0x7f000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QTISSOT_TRIM_VAL_SHFT                                                 12
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B11_BMSK                                                 0x800
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B11_SHFT                                                    11
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_MODEM_TXDAC_FUSELAG_BMSK                                           0x400
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_MODEM_TXDAC_FUSELAG_SHFT                                              10
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_COMBOTXDAC_RANGE_CORR_BMSK                                         0x200
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_COMBOTXDAC_RANGE_CORR_SHFT                                             9
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_COMBOTXDAC_AVEG_CORR_BMSK                                          0x100
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_COMBOTXDAC_AVEG_CORR_SHFT                                              8
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_COMBOTXDAC_RPOLY_CAL_BMSK                                           0xff
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_COMBOTXDAC_RPOLY_CAL_SHFT                                              0

#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x426c)
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW0_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW0_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B63_BMSK                                            0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B63_SHFT                                                    31
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B62_BMSK                                            0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B62_SHFT                                                    30
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_61_BMSK                                              0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_61_SHFT                                                      29
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_60_BMSK                                              0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_60_SHFT                                                      28
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_59_BMSK                                               0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_59_SHFT                                                      27
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_58_BMSK                                               0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_58_SHFT                                                      26
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_57_BMSK                                               0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_57_SHFT                                                      25
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_56_BMSK                                               0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_56_SHFT                                                      24
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_55_BMSK                                                0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_55_SHFT                                                      23
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_54_BMSK                                                0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_54_SHFT                                                      22
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_53_BMSK                                                0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_53_SHFT                                                      21
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_52_BMSK                                                0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_52_SHFT                                                      20
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_51_BMSK                                                 0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_51_SHFT                                                      19
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_50_BMSK                                                 0x40000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_50_SHFT                                                      18
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_49_BMSK                                                 0x20000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_49_SHFT                                                      17
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_48_BMSK                                                 0x10000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_48_SHFT                                                      16
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_47_BMSK                                                  0x8000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_47_SHFT                                                      15
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_46_BMSK                                                  0x4000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_46_SHFT                                                      14
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_45_BMSK                                                  0x2000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_45_SHFT                                                      13
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_44_BMSK                                                  0x1000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_44_SHFT                                                      12
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_43_BMSK                                                   0x800
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_61_43_SHFT                                                      11
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B42_BMSK                                                 0x400
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B42_SHFT                                                    10
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B41_BMSK                                                 0x200
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B41_SHFT                                                     9
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B40_BMSK                                                 0x100
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B40_SHFT                                                     8
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B39_BMSK                                                  0x80
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B39_SHFT                                                     7
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B38_BMSK                                                  0x40
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B38_SHFT                                                     6
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B37_BMSK                                                  0x20
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B37_SHFT                                                     5
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B36_BMSK                                                  0x10
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B36_SHFT                                                     4
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_USB2PHY_RCAL_CODE_BMSK                                               0xf
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_USB2PHY_RCAL_CODE_SHFT                                                 0

#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4270)
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW1_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW1_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_SPARE1_BMSK                                                   0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_SPARE1_SHFT                                                            0

#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4274)
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW1_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW1_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_63_BMSK                                              0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_63_SHFT                                                      31
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B62_BMSK                                            0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B62_SHFT                                                    30
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B61_BMSK                                            0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B61_SHFT                                                    29
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B60_BMSK                                            0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B60_SHFT                                                    28
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B59_BMSK                                             0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B59_SHFT                                                    27
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B58_BMSK                                             0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B58_SHFT                                                    26
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B57_BMSK                                             0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B57_SHFT                                                    25
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B56_BMSK                                             0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B56_SHFT                                                    24
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B55_BMSK                                              0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B55_SHFT                                                    23
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_REFGEN_SOUTH_BGV_TRIM_BMSK                                      0x7f8000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_REFGEN_SOUTH_BGV_TRIM_SHFT                                            15
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B46_BMSK                                                0x4000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B46_SHFT                                                    14
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B45_BMSK                                                0x2000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B45_SHFT                                                    13
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B44_BMSK                                                0x1000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B44_SHFT                                                    12
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B43_BMSK                                                 0x800
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B43_SHFT                                                    11
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B42_BMSK                                                 0x400
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B42_SHFT                                                    10
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B41_BMSK                                                 0x200
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_R76_B41_SHFT                                                     9
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_40_BMSK                                                   0x100
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_40_SHFT                                                       8
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_39_BMSK                                                    0x80
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_39_SHFT                                                       7
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_38_BMSK                                                    0x40
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_38_SHFT                                                       6
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_37_BMSK                                                    0x20
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_37_SHFT                                                       5
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_36_BMSK                                                    0x10
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_36_SHFT                                                       4
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_35_BMSK                                                     0x8
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_35_SHFT                                                       3
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_34_BMSK                                                     0x4
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_34_SHFT                                                       2
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_33_BMSK                                                     0x2
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_33_SHFT                                                       1
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_32_BMSK                                                     0x1
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE_62_32_SHFT                                                       0

#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4278)
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW2_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW2_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_SVS_BMSK                                0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_SVS_SHFT                                        28
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_NOM_BMSK                                 0xf000000
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_NOM_SHFT                                        24
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_TUR_BMSK                                  0xf00000
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_TUR_SHFT                                        20
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_SVS2_BMSK                                         0xf8000
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_SVS2_SHFT                                              15
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_SVS_BMSK                                           0x7c00
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_SVS_SHFT                                               10
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_NOM_BMSK                                            0x3e0
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_NOM_SHFT                                                5
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_TURL1_BMSK                                           0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_TURL1_SHFT                                              0

#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x427c)
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW2_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW2_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR2_TARG_VOLT_NOM_BMSK                                       0xf8000000
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR2_TARG_VOLT_NOM_SHFT                                               27
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR_AON_TARG_VOLT_BMSK                                         0x7c00000
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR_AON_TARG_VOLT_SHFT                                                22
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR1_TARG_VOLT_NOM_BMSK                                         0x3e0000
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR1_TARG_VOLT_NOM_SHFT                                               17
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR1_TARG_VOLT_TUR_BMSK                                          0x1f000
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR1_TARG_VOLT_TUR_SHFT                                               12
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR0_AGING_BMSK                                                    0xff0
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR0_AGING_SHFT                                                        4
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR0_TARG_VOLT_OFFSET_SVS2_BMSK                                      0xf
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR0_TARG_VOLT_OFFSET_SVS2_SHFT                                        0

#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4280)
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW3_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW3_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR3_TARG_VOLT_NOM_3_0_BMSK                                   0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR3_TARG_VOLT_NOM_3_0_SHFT                                           28
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR4_TARG_VOLT_TURL1_BMSK                                      0xfc00000
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR4_TARG_VOLT_TURL1_SHFT                                             22
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR4_TARG_VOLT_TURL2_BMSK                                       0x3f0000
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR4_TARG_VOLT_TURL2_SHFT                                             16
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR0_TARG_VOLT_OFFSET_NOML1_BMSK                                  0xf000
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR0_TARG_VOLT_OFFSET_NOML1_SHFT                                      12
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR0_TARG_VOLT_OFFSET_SVSL1_BMSK                                   0xf00
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR0_TARG_VOLT_OFFSET_SVSL1_SHFT                                       8
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR1_TARG_VOLT_OFFSET_NOM_BMSK                                      0xf0
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR1_TARG_VOLT_OFFSET_NOM_SHFT                                         4
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR1_TARG_VOLT_OFFSET_TUR_BMSK                                       0xf
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR1_TARG_VOLT_OFFSET_TUR_SHFT                                         0

#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4284)
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW3_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW3_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_SVS2_3_0_BMSK                                  0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_SVS2_3_0_SHFT                                          28
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_SVSL1_BMSK                                      0xfc00000
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_SVSL1_SHFT                                             22
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_NOML1_BMSK                                       0x3f0000
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_NOML1_SHFT                                             16
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR0_TARG_VOLT_OFFSET_TURL1_BMSK                                  0xf000
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR0_TARG_VOLT_OFFSET_TURL1_SHFT                                      12
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_RESERVED_BMSK                                                  0xc00
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_RESERVED_SHFT                                                     10
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_CX_MODE_DISABLE_BMSK                                           0x380
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_CX_MODE_DISABLE_SHFT                                               7
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_LOCAL_RC_BMSK                                                   0x70
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_LOCAL_RC_SHFT                                                      4
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_GLOBAL_RC_BMSK                                                   0xe
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_GLOBAL_RC_SHFT                                                     1
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR3_TARG_VOLT_NOM_4_BMSK                                            0x1
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR3_TARG_VOLT_NOM_4_SHFT                                              0

#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4288)
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW4_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW4_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_NOML1_QUOT_VMIN_5_0_BMSK                                 0xfc000000
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_NOML1_QUOT_VMIN_5_0_SHFT                                         26
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TURL1_QUOT_VMIN_BMSK                                      0x3ffc000
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TURL1_QUOT_VMIN_SHFT                                             14
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TURL2_QUOT_VMIN_BMSK                                         0x3ffc
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TURL2_QUOT_VMIN_SHFT                                              2
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TARG_VOLT_SVS2_5_4_BMSK                                         0x3
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TARG_VOLT_SVS2_5_4_SHFT                                           0

#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x428c)
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW4_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW4_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_SVS2_QUOT_VMIN_8_0_BMSK                                  0xff800000
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_SVS2_QUOT_VMIN_8_0_SHFT                                          23
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_SVSL1_QUOT_VMIN_BMSK                                       0x7ff800
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_SVSL1_QUOT_VMIN_SHFT                                             11
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B42_BMSK                                                 0x400
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B42_SHFT                                                    10
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B41_BMSK                                                 0x200
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B41_SHFT                                                     9
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B40_BMSK                                                 0x100
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B40_SHFT                                                     8
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B39_BMSK                                                  0x80
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B39_SHFT                                                     7
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B38_BMSK                                                  0x40
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B38_SHFT                                                     6
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_NOML1_QUOT_VMIN_11_6_BMSK                                      0x3f
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_NOML1_QUOT_VMIN_11_6_SHFT                                         0

#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4290)
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW5_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW5_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_QUOT_OFFSET_TURL2_3_0_BMSK                               0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_QUOT_OFFSET_TURL2_3_0_SHFT                                       28
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVS2_ROSEL_BMSK                                           0xf000000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVS2_ROSEL_SHFT                                                  24
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVSL1_ROSEL_BMSK                                           0xf00000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVSL1_ROSEL_SHFT                                                 20
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_NOML1_ROSEL_BMSK                                            0xf0000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_NOML1_ROSEL_SHFT                                                 16
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_TURL1_ROSEL_BMSK                                             0xf000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_TURL1_ROSEL_SHFT                                                 12
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_TURL2_ROSEL_BMSK                                              0xf00
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_TURL2_ROSEL_SHFT                                                  8
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B7_BMSK                                                   0x80
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B7_SHFT                                                      7
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B6_BMSK                                                   0x40
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B6_SHFT                                                      6
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B5_BMSK                                                   0x20
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B5_SHFT                                                      5
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B4_BMSK                                                   0x10
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B4_SHFT                                                      4
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B3_BMSK                                                    0x8
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B3_SHFT                                                      3
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVS2_QUOT_VMIN_11_9_BMSK                                        0x7
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVS2_QUOT_VMIN_11_9_SHFT                                          0

#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4294)
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW5_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW5_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_AGING_3_0_BMSK                                           0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_AGING_3_0_SHFT                                                   28
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_SVSL1_BMSK                                    0xff00000
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_SVSL1_SHFT                                           20
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_NOML1_BMSK                                      0xff000
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_NOML1_SHFT                                           12
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_TURL1_BMSK                                        0xff0
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_TURL1_SHFT                                            4
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_TURL2_7_4_BMSK                                      0xf
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_TURL2_7_4_SHFT                                        0

#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x4298)
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW6_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW6_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_SVS2_3_0_BMSK                                  0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_SVS2_3_0_SHFT                                          28
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_SVSL1_BMSK                                      0xfc00000
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_SVSL1_SHFT                                             22
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_NOML1_BMSK                                       0x3f0000
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_NOML1_SHFT                                             16
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_TURL1_BMSK                                         0xfc00
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_TURL1_SHFT                                             10
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_TURL2_BMSK                                          0x3f0
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_TURL2_SHFT                                              4
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR4_AGING_7_4_BMSK                                                  0xf
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR4_AGING_7_4_SHFT                                                    0

#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x429c)
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW6_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW6_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_NOML1_QUOT_VMIN_5_0_BMSK                                 0xfc000000
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_NOML1_QUOT_VMIN_5_0_SHFT                                         26
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TURL1_QUOT_VMIN_BMSK                                      0x3ffc000
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TURL1_QUOT_VMIN_SHFT                                             14
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TURL2_QUOT_VMIN_BMSK                                         0x3ffc
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TURL2_QUOT_VMIN_SHFT                                              2
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TARG_VOLT_SVS2_5_4_BMSK                                         0x3
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TARG_VOLT_SVS2_5_4_SHFT                                           0

#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x42a0)
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW7_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW7_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_TURL2_ROSEL_1_0_BMSK                                     0xc0000000
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_TURL2_ROSEL_1_0_SHFT                                             30
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_SVS2_QUOT_VMIN_BMSK                                      0x3ffc0000
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_SVS2_QUOT_VMIN_SHFT                                              18
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_SVSL1_QUOT_VMIN_BMSK                                        0x3ffc0
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_SVSL1_QUOT_VMIN_SHFT                                              6
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_NOML1_QUOT_VMIN_11_6_BMSK                                      0x3f
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_NOML1_QUOT_VMIN_11_6_SHFT                                         0

#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x42a4)
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW7_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW7_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_QUOT_OFFSET_TURL1_5_0_BMSK                               0xfc000000
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_QUOT_OFFSET_TURL1_5_0_SHFT                                       26
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_QUOT_OFFSET_TURL2_BMSK                                    0x3fc0000
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_QUOT_OFFSET_TURL2_SHFT                                           18
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_SVS2_ROSEL_BMSK                                             0x3c000
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_SVS2_ROSEL_SHFT                                                  14
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_SVSL1_ROSEL_BMSK                                             0x3c00
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_SVSL1_ROSEL_SHFT                                                 10
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_NOML1_ROSEL_BMSK                                              0x3c0
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_NOML1_ROSEL_SHFT                                                  6
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_TURL1_ROSEL_BMSK                                               0x3c
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_TURL1_ROSEL_SHFT                                                  2
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_TURL2_ROSEL_3_2_BMSK                                            0x3
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_TURL2_ROSEL_3_2_SHFT                                              0

#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x42a8)
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW8_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW8_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR3_TARG_VOLT_TUR_2_0_BMSK                                   0xe0000000
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR3_TARG_VOLT_TUR_2_0_SHFT                                           29
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR_MX_MODE_DISABLE_BMSK                                      0x1c000000
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR_MX_MODE_DISABLE_SHFT                                              26
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_AON_AGING_BMSK                                                 0x3fc0000
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_AON_AGING_SHFT                                                        18
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_SVSL1_BMSK                                      0x3fc00
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_SVSL1_SHFT                                           10
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_NOML1_BMSK                                        0x3fc
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_NOML1_SHFT                                            2
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_TURL1_7_6_BMSK                                      0x3
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_TURL1_7_6_SHFT                                        0

#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x42ac)
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW8_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW8_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR7_TARG_VOLT_NOM_BMSK                                       0xf8000000
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR7_TARG_VOLT_NOM_SHFT                                               27
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR7_TARG_VOLT_TUR_BMSK                                        0x7c00000
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR7_TARG_VOLT_TUR_SHFT                                               22
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR6_TARG_VOLT_SVS2_BMSK                                        0x3e0000
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR6_TARG_VOLT_SVS2_SHFT                                              17
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR6_TARG_VOLT_SVS_BMSK                                          0x1f000
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR6_TARG_VOLT_SVS_SHFT                                               12
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR6_TARG_VOLT_NOM_BMSK                                            0xf80
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR6_TARG_VOLT_NOM_SHFT                                                7
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR6_TARG_VOLT_TUR_BMSK                                             0x7c
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR6_TARG_VOLT_TUR_SHFT                                                2
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR3_TARG_VOLT_TUR_4_3_BMSK                                          0x3
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR3_TARG_VOLT_TUR_4_3_SHFT                                            0

#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x42b0)
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW9_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW9_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_CPR_RESERVED_BMSK                                             0xffffff00
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_CPR_RESERVED_SHFT                                                      8
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_CPR3_TARG_VOLT_OFFSET_NOM_BMSK                                      0xf0
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_CPR3_TARG_VOLT_OFFSET_NOM_SHFT                                         4
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_CPR3_TARG_VOLT_OFFSET_TUR_BMSK                                       0xf
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_CPR3_TARG_VOLT_OFFSET_TUR_SHFT                                         0

#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_ADDR                                                          (SECURITY_CONTROL_CORE_REG_BASE            + 0x42b4)
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_RMSK                                                          0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW9_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW9_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_CPR_RESERVED_BMSK                                             0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_CPR_RESERVED_SHFT                                                      0

#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42b8)
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW10_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW10_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_CPR_RESERVED_BMSK                                            0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_CPR_RESERVED_SHFT                                                     0

#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42bc)
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW10_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW10_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_CPR_RESERVED_BMSK                                            0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_CPR_RESERVED_SHFT                                                     0

#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42c0)
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW11_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW11_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_CPR_RESERVED_BMSK                                            0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_CPR_RESERVED_SHFT                                                     0

#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42c4)
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW11_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW11_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_CPR_RESERVED_BMSK                                            0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_CPR_RESERVED_SHFT                                                     0

#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42c8)
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW12_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW12_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B31_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B31_SHFT                                                   31
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B30_BMSK                                           0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B30_SHFT                                                   30
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B29_BMSK                                           0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B29_SHFT                                                   29
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B28_BMSK                                           0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B28_SHFT                                                   28
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B27_BMSK                                            0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B27_SHFT                                                   27
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B26_BMSK                                            0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B26_SHFT                                                   26
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B25_BMSK                                            0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B25_SHFT                                                   25
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SRAM_AGING_SENSOR_1_BMSK                                      0x1fe0000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SRAM_AGING_SENSOR_1_SHFT                                             17
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SRAM_AGING_SENSOR_0_BMSK                                        0x1fe00
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SRAM_AGING_SENSOR_0_SHFT                                              9
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_CPR_RESERVED_BMSK                                                 0x1ff
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_CPR_RESERVED_SHFT                                                     0

#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42cc)
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW12_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW12_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B63_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B63_SHFT                                                   31
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B62_BMSK                                           0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B62_SHFT                                                   30
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B61_BMSK                                           0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B61_SHFT                                                   29
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B60_BMSK                                           0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B60_SHFT                                                   28
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B59_BMSK                                            0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B59_SHFT                                                   27
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B58_BMSK                                            0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B58_SHFT                                                   26
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B57_BMSK                                            0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B57_SHFT                                                   25
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B56_BMSK                                            0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B56_SHFT                                                   24
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B55_BMSK                                             0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B55_SHFT                                                   23
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B54_BMSK                                             0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B54_SHFT                                                   22
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B53_BMSK                                             0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B53_SHFT                                                   21
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B52_BMSK                                             0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_SPARE_R87_B52_SHFT                                                   20
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_TSENS0_BASE1_BMSK                                               0xffc00
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_TSENS0_BASE1_SHFT                                                    10
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_TSENS0_BASE0_BMSK                                                 0x3ff
#define HWIO_QFPROM_CORR_CALIB_ROW12_MSB_TSENS0_BASE0_SHFT                                                     0

#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42d0)
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW13_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW13_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_SPARE_R88_B31_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_SPARE_R88_B31_SHFT                                                   31
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_SPARE_R88_B30_BMSK                                           0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_SPARE_R88_B30_SHFT                                                   30
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS5_OFFSET_BMSK                                           0x3e000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS5_OFFSET_SHFT                                                   25
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS4_OFFSET_BMSK                                            0x1f00000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS4_OFFSET_SHFT                                                   20
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS3_OFFSET_BMSK                                              0xf8000
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS3_OFFSET_SHFT                                                   15
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS2_OFFSET_BMSK                                               0x7c00
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS2_OFFSET_SHFT                                                   10
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS1_OFFSET_BMSK                                                0x3e0
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS1_OFFSET_SHFT                                                    5
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS0_OFFSET_BMSK                                                 0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW13_LSB_TSENS0_OFFSET_SHFT                                                    0

#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42d4)
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW13_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW13_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B63_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B63_SHFT                                                   31
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B62_BMSK                                           0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B62_SHFT                                                   30
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS11_OFFSET_BMSK                                          0x3e000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS11_OFFSET_SHFT                                                  25
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS10_OFFSET_BMSK                                           0x1f00000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS10_OFFSET_SHFT                                                  20
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS9_OFFSET_BMSK                                              0xf8000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS9_OFFSET_SHFT                                                   15
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS8_OFFSET_BMSK                                               0x7c00
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS8_OFFSET_SHFT                                                   10
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS7_OFFSET_BMSK                                                0x3e0
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS7_OFFSET_SHFT                                                    5
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS6_OFFSET_BMSK                                                 0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_TSENS6_OFFSET_SHFT                                                    0

#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42d8)
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW14_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW14_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_CPR_RESERVED_BMSK                                            0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_CPR_RESERVED_SHFT                                                    31
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS_CAL_SEL_BMSK                                           0x70000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS_CAL_SEL_SHFT                                                   28
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B27_BMSK                                            0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B27_SHFT                                                   27
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B26_BMSK                                            0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B26_SHFT                                                   26
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B25_BMSK                                            0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B25_SHFT                                                   25
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B24_BMSK                                            0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B24_SHFT                                                   24
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B23_BMSK                                             0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B23_SHFT                                                   23
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B22_BMSK                                             0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B22_SHFT                                                   22
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B21_BMSK                                             0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B21_SHFT                                                   21
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B20_BMSK                                             0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B20_SHFT                                                   20
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS15_OFFSET_BMSK                                             0xf8000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS15_OFFSET_SHFT                                                  15
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS14_OFFSET_BMSK                                              0x7c00
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS14_OFFSET_SHFT                                                  10
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS13_OFFSET_BMSK                                               0x3e0
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS13_OFFSET_SHFT                                                   5
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS12_OFFSET_BMSK                                                0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_TSENS12_OFFSET_SHFT                                                   0

#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42dc)
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW14_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW14_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B63_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B63_SHFT                                                   31
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B62_BMSK                                           0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B62_SHFT                                                   30
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B61_BMSK                                           0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B61_SHFT                                                   29
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B60_BMSK                                           0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B60_SHFT                                                   28
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B59_BMSK                                            0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B59_SHFT                                                   27
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B58_BMSK                                            0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B58_SHFT                                                   26
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B57_BMSK                                            0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B57_SHFT                                                   25
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B56_BMSK                                            0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B56_SHFT                                                   24
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B55_BMSK                                             0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B55_SHFT                                                   23
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B54_BMSK                                             0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B54_SHFT                                                   22
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B53_BMSK                                             0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B53_SHFT                                                   21
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B52_BMSK                                             0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B52_SHFT                                                   20
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B51_BMSK                                              0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B51_SHFT                                                   19
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B50_BMSK                                              0x40000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B50_SHFT                                                   18
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B49_BMSK                                              0x20000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B49_SHFT                                                   17
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B48_BMSK                                              0x10000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B48_SHFT                                                   16
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B47_BMSK                                               0x8000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B47_SHFT                                                   15
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B46_BMSK                                               0x4000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B46_SHFT                                                   14
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B45_BMSK                                               0x2000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B45_SHFT                                                   13
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B44_BMSK                                               0x1000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B44_SHFT                                                   12
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B43_BMSK                                                0x800
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B43_SHFT                                                   11
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B42_BMSK                                                0x400
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B42_SHFT                                                   10
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B41_BMSK                                                0x200
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B41_SHFT                                                    9
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B40_BMSK                                                0x100
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B40_SHFT                                                    8
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B39_BMSK                                                 0x80
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B39_SHFT                                                    7
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B38_BMSK                                                 0x40
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B38_SHFT                                                    6
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B37_BMSK                                                 0x20
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B37_SHFT                                                    5
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_CPR_RESERVED_BMSK                                                  0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_CPR_RESERVED_SHFT                                                     0

#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42e0)
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW15_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW15_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S5_0_BMSK                                       0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S5_0_SHFT                                               31
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S4_BMSK                                         0x70000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S4_SHFT                                                 28
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S3_BMSK                                          0xe000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S3_SHFT                                                 25
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S2_BMSK                                          0x1c00000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S2_SHFT                                                 22
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S1_BMSK                                           0x380000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S1_SHFT                                                 19
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S0_BMSK                                            0x70000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S0_SHFT                                                 16
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE2_BMSK                                                0xff00
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE2_SHFT                                                     8
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_BMSK                                                  0xff
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_SHFT                                                     0

#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42e4)
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW15_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW15_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S5_BMSK                                         0xc0000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S5_SHFT                                                 30
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S4_BMSK                                         0x30000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S4_SHFT                                                 28
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S3_BMSK                                          0xc000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S3_SHFT                                                 26
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S2_BMSK                                          0x3000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S2_SHFT                                                 24
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S1_BMSK                                           0xc00000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S1_SHFT                                                 22
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S0_BMSK                                           0x300000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S0_SHFT                                                 20
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B51_BMSK                                              0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B51_SHFT                                                   19
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B50_BMSK                                              0x40000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B50_SHFT                                                   18
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B49_BMSK                                              0x20000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B49_SHFT                                                   17
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B48_BMSK                                              0x10000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B48_SHFT                                                   16
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B47_BMSK                                               0x8000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B47_SHFT                                                   15
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B46_BMSK                                               0x4000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B46_SHFT                                                   14
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B45_BMSK                                               0x2000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B45_SHFT                                                   13
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B44_BMSK                                               0x1000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B44_SHFT                                                   12
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B43_BMSK                                                0x800
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B43_SHFT                                                   11
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S8_BMSK                                              0x700
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S8_SHFT                                                  8
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S7_BMSK                                               0xe0
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S7_SHFT                                                  5
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S6_BMSK                                               0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S6_SHFT                                                  2
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S5_2_1_BMSK                                            0x3
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S5_2_1_SHFT                                              0

#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42e8)
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW16_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW16_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_OFFSET2_BMSK                                    0xfc000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_OFFSET2_SHFT                                            26
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_OFFSET1_BMSK                                     0x3f00000
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_OFFSET1_SHFT                                            20
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_BASE_BMSK                                          0xff000
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_BASE_SHFT                                               12
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B11_BMSK                                                0x800
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B11_SHFT                                                   11
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B10_BMSK                                                0x400
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B10_SHFT                                                   10
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B9_BMSK                                                 0x200
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B9_SHFT                                                     9
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B8_BMSK                                                 0x100
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B8_SHFT                                                     8
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B7_BMSK                                                  0x80
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B7_SHFT                                                     7
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B6_BMSK                                                  0x40
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B6_SHFT                                                     6
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S8_BMSK                                               0x30
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S8_SHFT                                                  4
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S7_BMSK                                                0xc
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S7_SHFT                                                  2
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S6_BMSK                                                0x3
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S6_SHFT                                                  0

#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42ec)
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW16_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW16_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B63_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B63_SHFT                                                   31
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B62_BMSK                                           0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B62_SHFT                                                   30
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B61_BMSK                                           0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B61_SHFT                                                   29
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B60_BMSK                                           0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B60_SHFT                                                   28
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B59_BMSK                                            0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B59_SHFT                                                   27
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B58_BMSK                                            0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B58_SHFT                                                   26
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B57_BMSK                                            0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B57_SHFT                                                   25
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B56_BMSK                                            0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B56_SHFT                                                   24
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B55_BMSK                                             0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B55_SHFT                                                   23
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B54_BMSK                                             0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B54_SHFT                                                   22
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B53_BMSK                                             0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B53_SHFT                                                   21
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B52_BMSK                                             0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R77_B52_SHFT                                                   20
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_OFFSET2_BMSK                                       0xfc000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_OFFSET2_SHFT                                            14
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_OFFSET1_BMSK                                        0x3f00
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_OFFSET1_SHFT                                             8
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_BASE_BMSK                                             0xff
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_BASE_SHFT                                                0

#define HWIO_QFPROM_CORR_CALIB_ROW17_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42f0)
#define HWIO_QFPROM_CORR_CALIB_ROW17_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW17_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW17_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW17_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW17_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW17_LSB_RSVD_BMSK                                                    0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW17_LSB_RSVD_SHFT                                                             0

#define HWIO_QFPROM_CORR_CALIB_ROW17_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42f4)
#define HWIO_QFPROM_CORR_CALIB_ROW17_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW17_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW17_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW17_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW17_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW17_MSB_RSVD_BMSK                                                    0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW17_MSB_RSVD_SHFT                                                             0

#define HWIO_QFPROM_CORR_CALIB_ROW18_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42f8)
#define HWIO_QFPROM_CORR_CALIB_ROW18_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW18_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW18_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW18_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW18_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW18_LSB_RSVD_BMSK                                                    0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW18_LSB_RSVD_SHFT                                                             0

#define HWIO_QFPROM_CORR_CALIB_ROW18_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x42fc)
#define HWIO_QFPROM_CORR_CALIB_ROW18_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW18_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW18_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW18_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW18_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW18_MSB_RSVD_BMSK                                                    0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW18_MSB_RSVD_SHFT                                                             0

#define HWIO_QFPROM_CORR_CALIB_ROW19_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x4300)
#define HWIO_QFPROM_CORR_CALIB_ROW19_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW19_LSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW19_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW19_LSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW19_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW19_LSB_RSVD_BMSK                                                    0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW19_LSB_RSVD_SHFT                                                             0

#define HWIO_QFPROM_CORR_CALIB_ROW19_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE            + 0x4304)
#define HWIO_QFPROM_CORR_CALIB_ROW19_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW19_MSB_IN                    \
                in_dword(HWIO_QFPROM_CORR_CALIB_ROW19_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW19_MSB_INM(m)            \
                in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW19_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW19_MSB_RSVD_BMSK                                                    0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW19_MSB_RSVD_SHFT                                                             0


#endif /* __HALHWIOTSENSFUSES_H__ */

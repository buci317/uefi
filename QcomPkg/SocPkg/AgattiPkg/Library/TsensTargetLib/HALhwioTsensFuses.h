#ifndef __HALHWIOTSENSFUSES_H__
#define __HALHWIOTSENSFUSES_H__
/*
===========================================================================
*/
/**
  @file HALhwioTsensFuses.h
  @brief Auto-generated HWIO interface include file.

  Reference chip release:
    QM2xx (Agatti) [agatti_v1.0_p3q3r56_MTO]
 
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

  Copyright (c) 2020 Qualcomm Technologies, Inc.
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

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/TsensTargetLib/HALhwioTsensFuses.h#2 $
  $DateTime: 2020/02/17 05:15:53 $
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

#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004258)
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW0_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW0_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B31_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B31_SHFT                                                 0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B30_BMSK                                           0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B30_SHFT                                                 0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HS_REFCLK_SEL_BMSK                                0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HS_REFCLK_SEL_SHFT                                      0x1d
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HSTX_TRIM_LSB_BMSK                                0x1e000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HSTX_TRIM_LSB_SHFT                                      0x19
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B24_BMSK                                            0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B24_SHFT                                                 0x18
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B23_BMSK                                             0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B23_SHFT                                                 0x17
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B22_BMSK                                             0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B22_SHFT                                                 0x16
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B21_BMSK                                             0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B21_SHFT                                                 0x15
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B20_BMSK                                             0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B20_SHFT                                                 0x14
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B19_BMSK                                              0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_SPARE_R75_B19_SHFT                                                 0x13
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QTISSOT_TRIM_VAL_BMSK                                           0x7f000
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QTISSOT_TRIM_VAL_SHFT                                               0xc
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B11_BMSK                                                 0x800
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B11_SHFT                                                   0xb
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B10_BMSK                                                 0x400
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B10_SHFT                                                   0xa
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B9_BMSK                                                  0x200
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B9_SHFT                                                    0x9
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B8_BMSK                                                  0x100
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B8_SHFT                                                    0x8
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B7_BMSK                                                   0x80
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B7_SHFT                                                    0x7
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B6_BMSK                                                   0x40
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B6_SHFT                                                    0x6
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B5_BMSK                                                   0x20
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B5_SHFT                                                    0x5
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B4_BMSK                                                   0x10
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B4_SHFT                                                    0x4
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B3_BMSK                                                    0x8
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B3_SHFT                                                    0x3
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B2_BMSK                                                    0x4
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B2_SHFT                                                    0x2
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B1_BMSK                                                    0x2
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B1_SHFT                                                    0x1
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B0_BMSK                                                    0x1
#define HWIO_QFPROM_CORR_CALIB_ROW0_LSB_RSVD_R75_B0_SHFT                                                    0x0

#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x0000425c)
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW0_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW0_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B63_BMSK                                           0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B63_SHFT                                                 0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B62_BMSK                                           0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B62_SHFT                                                 0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B61_BMSK                                           0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B61_SHFT                                                 0x1d
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B60_BMSK                                           0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B60_SHFT                                                 0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B59_BMSK                                            0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B59_SHFT                                                 0x1b
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B58_BMSK                                            0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B58_SHFT                                                 0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B57_BMSK                                            0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B57_SHFT                                                 0x19
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B56_BMSK                                            0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B56_SHFT                                                 0x18
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B55_BMSK                                             0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B55_SHFT                                                 0x17
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B54_BMSK                                             0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B54_SHFT                                                 0x16
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_COMBOTXDAC_RPOLY_CAL_BMSK                                      0x3fc000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_COMBOTXDAC_RPOLY_CAL_SHFT                                           0xe
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_MODEM_TXDAC_FUSELAG_BMSK                                         0x2000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_MODEM_TXDAC_FUSELAG_SHFT                                            0xd
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_COMBOTXDAC_RANGE_CORR_BMSK                                       0x1000
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_COMBOTXDAC_RANGE_CORR_SHFT                                          0xc
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_COMBOTXDAC_AVEG_CORR_BMSK                                         0x800
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_COMBOTXDAC_AVEG_CORR_SHFT                                           0xb
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B42_BMSK                                                 0x400
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B42_SHFT                                                   0xa
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B41_BMSK                                                 0x200
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B41_SHFT                                                   0x9
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B40_BMSK                                                 0x100
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B40_SHFT                                                   0x8
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B39_BMSK                                                  0x80
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B39_SHFT                                                   0x7
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B38_BMSK                                                  0x40
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B38_SHFT                                                   0x6
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B37_BMSK                                                  0x20
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B37_SHFT                                                   0x5
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B36_BMSK                                                  0x10
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B36_SHFT                                                   0x4
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B35_BMSK                                                   0x8
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_RSVD_R75_B35_SHFT                                                   0x3
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B34_BMSK                                                  0x4
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B34_SHFT                                                  0x2
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B33_BMSK                                                  0x2
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B33_SHFT                                                  0x1
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B32_BMSK                                                  0x1
#define HWIO_QFPROM_CORR_CALIB_ROW0_MSB_SPARE_R75_B32_SHFT                                                  0x0

#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004260)
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW1_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW1_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_SPARE0_BMSK                                                  0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW1_LSB_SPARE0_SHFT                                                         0x0

#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004264)
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_RMSK                                                         0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW1_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW1_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE2_BMSK                                                  0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW1_MSB_SPARE2_SHFT                                                        0x1f

#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004268)
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW2_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW2_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_SVS_BMSK                               0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_SVS_SHFT                                     0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_NOM_BMSK                                0xf000000
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_NOM_SHFT                                     0x18
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_TUR_BMSK                                 0xf00000
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_OFFSET_TUR_SHFT                                     0x14
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_SVS2_BMSK                                        0xf8000
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_SVS2_SHFT                                            0xf
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_SVS_BMSK                                          0x7c00
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_SVS_SHFT                                             0xa
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_NOM_BMSK                                           0x3e0
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_NOM_SHFT                                             0x5
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_TURL1_BMSK                                          0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW2_LSB_CPR0_TARG_VOLT_TURL1_SHFT                                           0x0

#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x0000426c)
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW2_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW2_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR2_TARG_VOLT_NOM_BMSK                                      0xf8000000
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR2_TARG_VOLT_NOM_SHFT                                            0x1b
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR_AON_TARG_VOLT_BMSK                                        0x7c00000
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR_AON_TARG_VOLT_SHFT                                             0x16
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR1_TARG_VOLT_NOM_BMSK                                        0x3e0000
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR1_TARG_VOLT_NOM_SHFT                                            0x11
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR1_TARG_VOLT_TUR_BMSK                                         0x1f000
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR1_TARG_VOLT_TUR_SHFT                                             0xc
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR0_AGING_BMSK                                                   0xff0
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR0_AGING_SHFT                                                     0x4
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR0_TARG_VOLT_OFFSET_SVS2_BMSK                                     0xf
#define HWIO_QFPROM_CORR_CALIB_ROW2_MSB_CPR0_TARG_VOLT_OFFSET_SVS2_SHFT                                     0x0

#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004270)
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW3_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW3_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR3_TARG_VOLT_NOM_3_0_BMSK                                  0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR3_TARG_VOLT_NOM_3_0_SHFT                                        0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR4_TARG_VOLT_TURL1_BMSK                                     0xfc00000
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR4_TARG_VOLT_TURL1_SHFT                                          0x16
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR4_TARG_VOLT_TURL2_BMSK                                      0x3f0000
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR4_TARG_VOLT_TURL2_SHFT                                          0x10
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR0_TARG_VOLT_OFFSET_NOML1_BMSK                                 0xf000
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR0_TARG_VOLT_OFFSET_NOML1_SHFT                                    0xc
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR0_TARG_VOLT_OFFSET_SVSL1_BMSK                                  0xf00
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR0_TARG_VOLT_OFFSET_SVSL1_SHFT                                    0x8
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR1_TARG_VOLT_OFFSET_NOM_BMSK                                     0xf0
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR1_TARG_VOLT_OFFSET_NOM_SHFT                                      0x4
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR1_TARG_VOLT_OFFSET_TUR_BMSK                                      0xf
#define HWIO_QFPROM_CORR_CALIB_ROW3_LSB_CPR1_TARG_VOLT_OFFSET_TUR_SHFT                                      0x0

#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004274)
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW3_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW3_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_SVS2_3_0_BMSK                                 0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_SVS2_3_0_SHFT                                       0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_SVSL1_BMSK                                     0xfc00000
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_SVSL1_SHFT                                          0x16
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_NOML1_BMSK                                      0x3f0000
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR4_TARG_VOLT_NOML1_SHFT                                          0x10
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR0_TARG_VOLT_OFFSET_TURL1_BMSK                                 0xf000
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR0_TARG_VOLT_OFFSET_TURL1_SHFT                                    0xc
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_RESERVED_BMSK                                                 0xc00
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_RESERVED_SHFT                                                   0xa
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_CX_MODE_DISABLE_BMSK                                          0x380
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_CX_MODE_DISABLE_SHFT                                            0x7
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_LOCAL_RC_BMSK                                                  0x70
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_LOCAL_RC_SHFT                                                   0x4
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_GLOBAL_RC_BMSK                                                  0xe
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR_GLOBAL_RC_SHFT                                                  0x1
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR3_TARG_VOLT_NOM_4_BMSK                                           0x1
#define HWIO_QFPROM_CORR_CALIB_ROW3_MSB_CPR3_TARG_VOLT_NOM_4_SHFT                                           0x0

#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004278)
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW4_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW4_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_NOML1_QUOT_VMIN_5_0_BMSK                                0xfc000000
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_NOML1_QUOT_VMIN_5_0_SHFT                                      0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TURL1_QUOT_VMIN_BMSK                                     0x3ffc000
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TURL1_QUOT_VMIN_SHFT                                           0xe
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TURL2_QUOT_VMIN_BMSK                                        0x3ffc
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TURL2_QUOT_VMIN_SHFT                                           0x2
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TARG_VOLT_SVS2_5_4_BMSK                                        0x3
#define HWIO_QFPROM_CORR_CALIB_ROW4_LSB_CPR4_TARG_VOLT_SVS2_5_4_SHFT                                        0x0

#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x0000427c)
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW4_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW4_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_SVS2_QUOT_VMIN_8_0_BMSK                                 0xff800000
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_SVS2_QUOT_VMIN_8_0_SHFT                                       0x17
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_SVSL1_QUOT_VMIN_BMSK                                      0x7ff800
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_SVSL1_QUOT_VMIN_SHFT                                           0xb
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B42_BMSK                                                0x400
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B42_SHFT                                                  0xa
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B41_BMSK                                                0x200
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B41_SHFT                                                  0x9
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B40_BMSK                                                0x100
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B40_SHFT                                                  0x8
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B39_BMSK                                                 0x80
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B39_SHFT                                                  0x7
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B38_BMSK                                                 0x40
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_SPARE_R79_B38_SHFT                                                  0x6
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_NOML1_QUOT_VMIN_11_6_BMSK                                     0x3f
#define HWIO_QFPROM_CORR_CALIB_ROW4_MSB_CPR4_NOML1_QUOT_VMIN_11_6_SHFT                                      0x0

#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004280)
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW5_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW5_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_QUOT_OFFSET_TURL2_3_0_BMSK                              0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_QUOT_OFFSET_TURL2_3_0_SHFT                                    0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVS2_ROSEL_BMSK                                          0xf000000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVS2_ROSEL_SHFT                                               0x18
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVSL1_ROSEL_BMSK                                          0xf00000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVSL1_ROSEL_SHFT                                              0x14
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_NOML1_ROSEL_BMSK                                           0xf0000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_NOML1_ROSEL_SHFT                                              0x10
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_TURL1_ROSEL_BMSK                                            0xf000
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_TURL1_ROSEL_SHFT                                               0xc
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_TURL2_ROSEL_BMSK                                             0xf00
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_TURL2_ROSEL_SHFT                                               0x8
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B7_BMSK                                                  0x80
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B7_SHFT                                                   0x7
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B6_BMSK                                                  0x40
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B6_SHFT                                                   0x6
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B5_BMSK                                                  0x20
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B5_SHFT                                                   0x5
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B4_BMSK                                                  0x10
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B4_SHFT                                                   0x4
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B3_BMSK                                                   0x8
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_SPARE_R80_B3_SHFT                                                   0x3
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVS2_QUOT_VMIN_11_9_BMSK                                       0x7
#define HWIO_QFPROM_CORR_CALIB_ROW5_LSB_CPR4_SVS2_QUOT_VMIN_11_9_SHFT                                       0x0

#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004284)
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW5_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW5_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_AGING_3_0_BMSK                                          0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_AGING_3_0_SHFT                                                0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_SVSL1_BMSK                                   0xff00000
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_SVSL1_SHFT                                        0x14
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_NOML1_BMSK                                     0xff000
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_NOML1_SHFT                                         0xc
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_TURL1_BMSK                                       0xff0
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_TURL1_SHFT                                         0x4
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_TURL2_7_4_BMSK                                     0xf
#define HWIO_QFPROM_CORR_CALIB_ROW5_MSB_CPR4_QUOT_OFFSET_TURL2_7_4_SHFT                                     0x0

#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004288)
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW6_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW6_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_SVS2_3_0_BMSK                                 0xf0000000
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_SVS2_3_0_SHFT                                       0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_SVSL1_BMSK                                     0xfc00000
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_SVSL1_SHFT                                          0x16
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_NOML1_BMSK                                      0x3f0000
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_NOML1_SHFT                                          0x10
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_TURL1_BMSK                                        0xfc00
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_TURL1_SHFT                                           0xa
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_TURL2_BMSK                                         0x3f0
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR5_TARG_VOLT_TURL2_SHFT                                           0x4
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR4_AGING_7_4_BMSK                                                 0xf
#define HWIO_QFPROM_CORR_CALIB_ROW6_LSB_CPR4_AGING_7_4_SHFT                                                 0x0

#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x0000428c)
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW6_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW6_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_NOML1_QUOT_VMIN_5_0_BMSK                                0xfc000000
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_NOML1_QUOT_VMIN_5_0_SHFT                                      0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TURL1_QUOT_VMIN_BMSK                                     0x3ffc000
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TURL1_QUOT_VMIN_SHFT                                           0xe
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TURL2_QUOT_VMIN_BMSK                                        0x3ffc
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TURL2_QUOT_VMIN_SHFT                                           0x2
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TARG_VOLT_SVS2_5_4_BMSK                                        0x3
#define HWIO_QFPROM_CORR_CALIB_ROW6_MSB_CPR5_TARG_VOLT_SVS2_5_4_SHFT                                        0x0

#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004290)
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW7_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW7_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_TURL2_ROSEL_1_0_BMSK                                    0xc0000000
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_TURL2_ROSEL_1_0_SHFT                                          0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_SVS2_QUOT_VMIN_BMSK                                     0x3ffc0000
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_SVS2_QUOT_VMIN_SHFT                                           0x12
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_SVSL1_QUOT_VMIN_BMSK                                       0x3ffc0
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_SVSL1_QUOT_VMIN_SHFT                                           0x6
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_NOML1_QUOT_VMIN_11_6_BMSK                                     0x3f
#define HWIO_QFPROM_CORR_CALIB_ROW7_LSB_CPR5_NOML1_QUOT_VMIN_11_6_SHFT                                      0x0

#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004294)
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW7_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW7_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_QUOT_OFFSET_TURL1_5_0_BMSK                              0xfc000000
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_QUOT_OFFSET_TURL1_5_0_SHFT                                    0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_QUOT_OFFSET_TURL2_BMSK                                   0x3fc0000
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_QUOT_OFFSET_TURL2_SHFT                                        0x12
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_SVS2_ROSEL_BMSK                                            0x3c000
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_SVS2_ROSEL_SHFT                                                0xe
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_SVSL1_ROSEL_BMSK                                            0x3c00
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_SVSL1_ROSEL_SHFT                                               0xa
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_NOML1_ROSEL_BMSK                                             0x3c0
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_NOML1_ROSEL_SHFT                                               0x6
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_TURL1_ROSEL_BMSK                                              0x3c
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_TURL1_ROSEL_SHFT                                               0x2
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_TURL2_ROSEL_3_2_BMSK                                           0x3
#define HWIO_QFPROM_CORR_CALIB_ROW7_MSB_CPR5_TURL2_ROSEL_3_2_SHFT                                           0x0

#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x00004298)
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW8_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW8_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR_RESERVED_BMSK                                            0xe0000000
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR_RESERVED_SHFT                                                  0x1d
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR_MX_MODE_DISABLE_BMSK                                     0x1c000000
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR_MX_MODE_DISABLE_SHFT                                           0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_AON_AGING_BMSK                                                0x3fc0000
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_AON_AGING_SHFT                                                     0x12
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_SVSL1_BMSK                                     0x3fc00
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_SVSL1_SHFT                                         0xa
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_NOML1_BMSK                                       0x3fc
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_NOML1_SHFT                                         0x2
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_TURL1_7_6_BMSK                                     0x3
#define HWIO_QFPROM_CORR_CALIB_ROW8_LSB_CPR5_QUOT_OFFSET_TURL1_7_6_SHFT                                     0x0

#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x0000429c)
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW8_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW8_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR_RESERVED_BMSK                                            0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW8_MSB_CPR_RESERVED_SHFT                                                   0x0

#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042a0)
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW9_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW9_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_CPR_RESERVED_BMSK                                            0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW9_LSB_CPR_RESERVED_SHFT                                                   0x0

#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_ADDR                                                         (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042a4)
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_RMSK                                                         0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW9_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW9_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_CPR_RESERVED_BMSK                                            0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW9_MSB_CPR_RESERVED_SHFT                                                   0x0

#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042a8)
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW10_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW10_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_CPR_RESERVED_BMSK                                           0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW10_LSB_CPR_RESERVED_SHFT                                                  0x0

#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042ac)
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW10_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW10_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_CPR_RESERVED_BMSK                                           0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW10_MSB_CPR_RESERVED_SHFT                                                  0x0

#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042b0)
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW11_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW11_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_CPR_RESERVED_BMSK                                           0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW11_LSB_CPR_RESERVED_SHFT                                                  0x0

#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042b4)
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW11_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW11_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_CPR_RESERVED_BMSK                                           0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW11_MSB_CPR_RESERVED_SHFT                                                  0x0

#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042b8)
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW12_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW12_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B31_BMSK                                          0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B31_SHFT                                                0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B30_BMSK                                          0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B30_SHFT                                                0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B29_BMSK                                          0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B29_SHFT                                                0x1d
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B28_BMSK                                          0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R87_B28_SHFT                                                0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B27_BMSK                                           0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B27_SHFT                                                0x1b
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B26_BMSK                                           0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B26_SHFT                                                0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B25_BMSK                                           0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SPARE_R73_B25_SHFT                                                0x19
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SRAM_AGING_SENSOR_1_BMSK                                     0x1fe0000
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SRAM_AGING_SENSOR_1_SHFT                                          0x11
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SRAM_AGING_SENSOR_0_BMSK                                       0x1fe00
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_SRAM_AGING_SENSOR_0_SHFT                                           0x9
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_CPR_RESERVED_BMSK                                                0x1ff
#define HWIO_QFPROM_CORR_CALIB_ROW12_LSB_CPR_RESERVED_SHFT                                                  0x0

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
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B61_BMSK                                          0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B61_SHFT                                                0x1d
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B60_BMSK                                          0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B60_SHFT                                                0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B59_BMSK                                           0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B59_SHFT                                                0x1b
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B58_BMSK                                           0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B58_SHFT                                                0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B57_BMSK                                           0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B57_SHFT                                                0x19
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B56_BMSK                                           0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B56_SHFT                                                0x18
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B55_BMSK                                            0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B55_SHFT                                                0x17
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B54_BMSK                                            0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B54_SHFT                                                0x16
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B53_BMSK                                            0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B53_SHFT                                                0x15
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B52_BMSK                                            0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B52_SHFT                                                0x14
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B51_BMSK                                             0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B51_SHFT                                                0x13
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B50_BMSK                                             0x40000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B50_SHFT                                                0x12
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B49_BMSK                                             0x20000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B49_SHFT                                                0x11
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B48_BMSK                                             0x10000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B48_SHFT                                                0x10
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B47_BMSK                                              0x8000
#define HWIO_QFPROM_CORR_CALIB_ROW13_MSB_SPARE_R88_B47_SHFT                                                 0xf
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
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B31_BMSK                                          0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B31_SHFT                                                0x1f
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
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B19_BMSK                                             0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B19_SHFT                                                0x13
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B18_BMSK                                             0x40000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B18_SHFT                                                0x12
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B17_BMSK                                             0x20000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B17_SHFT                                                0x11
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B16_BMSK                                             0x10000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B16_SHFT                                                0x10
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B15_BMSK                                              0x8000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B15_SHFT                                                 0xf
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B14_BMSK                                              0x4000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B14_SHFT                                                 0xe
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B13_BMSK                                              0x2000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B13_SHFT                                                 0xd
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B12_BMSK                                              0x1000
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B12_SHFT                                                 0xc
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B11_BMSK                                               0x800
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B11_SHFT                                                 0xb
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B10_BMSK                                               0x400
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B10_SHFT                                                 0xa
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B9_BMSK                                                0x200
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B9_SHFT                                                  0x9
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B8_BMSK                                                0x100
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B8_SHFT                                                  0x8
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B7_BMSK                                                 0x80
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B7_SHFT                                                  0x7
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B6_BMSK                                                 0x40
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B6_SHFT                                                  0x6
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B5_BMSK                                                 0x20
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B5_SHFT                                                  0x5
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B4_BMSK                                                 0x10
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B4_SHFT                                                  0x4
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B3_BMSK                                                  0x8
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B3_SHFT                                                  0x3
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B2_BMSK                                                  0x4
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B2_SHFT                                                  0x2
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B1_BMSK                                                  0x2
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B1_SHFT                                                  0x1
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B0_BMSK                                                  0x1
#define HWIO_QFPROM_CORR_CALIB_ROW14_LSB_SPARE_R89_B0_SHFT                                                  0x0

#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042cc)
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW14_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW14_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B63_BMSK                                          0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B63_SHFT                                                0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B62_BMSK                                          0x40000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B62_SHFT                                                0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B61_BMSK                                          0x20000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B61_SHFT                                                0x1d
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B60_BMSK                                          0x10000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B60_SHFT                                                0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B59_BMSK                                           0x8000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B59_SHFT                                                0x1b
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B58_BMSK                                           0x4000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B58_SHFT                                                0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B57_BMSK                                           0x2000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B57_SHFT                                                0x19
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B56_BMSK                                           0x1000000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B56_SHFT                                                0x18
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B55_BMSK                                            0x800000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B55_SHFT                                                0x17
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B54_BMSK                                            0x400000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B54_SHFT                                                0x16
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B53_BMSK                                            0x200000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B53_SHFT                                                0x15
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B52_BMSK                                            0x100000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B52_SHFT                                                0x14
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B51_BMSK                                             0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B51_SHFT                                                0x13
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B50_BMSK                                             0x40000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B50_SHFT                                                0x12
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B49_BMSK                                             0x20000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B49_SHFT                                                0x11
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B48_BMSK                                             0x10000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B48_SHFT                                                0x10
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B47_BMSK                                              0x8000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B47_SHFT                                                 0xf
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B46_BMSK                                              0x4000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B46_SHFT                                                 0xe
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B45_BMSK                                              0x2000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B45_SHFT                                                 0xd
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B44_BMSK                                              0x1000
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B44_SHFT                                                 0xc
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B43_BMSK                                               0x800
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B43_SHFT                                                 0xb
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B42_BMSK                                               0x400
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B42_SHFT                                                 0xa
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B41_BMSK                                               0x200
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B41_SHFT                                                 0x9
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B40_BMSK                                               0x100
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B40_SHFT                                                 0x8
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B39_BMSK                                                0x80
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B39_SHFT                                                 0x7
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B38_BMSK                                                0x40
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B38_SHFT                                                 0x6
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B37_BMSK                                                0x20
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B37_SHFT                                                 0x5
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B36_BMSK                                                0x10
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B36_SHFT                                                 0x4
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B35_BMSK                                                 0x8
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B35_SHFT                                                 0x3
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B34_BMSK                                                 0x4
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B34_SHFT                                                 0x2
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B33_BMSK                                                 0x2
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B33_SHFT                                                 0x1
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B32_BMSK                                                 0x1
#define HWIO_QFPROM_CORR_CALIB_ROW14_MSB_SPARE_R89_B32_SHFT                                                 0x0

#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042d0)
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW15_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW15_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S5_0_BMSK                                      0x80000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S5_0_SHFT                                            0x1f
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S4_BMSK                                        0x70000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S4_SHFT                                              0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S3_BMSK                                         0xe000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S3_SHFT                                              0x19
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S2_BMSK                                         0x1c00000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S2_SHFT                                              0x16
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S1_BMSK                                          0x380000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S1_SHFT                                              0x13
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S0_BMSK                                           0x70000
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_S0_SHFT                                              0x10
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE2_BMSK                                               0xff00
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE2_SHFT                                                  0x8
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_BMSK                                                 0xff
#define HWIO_QFPROM_CORR_CALIB_ROW15_LSB_VSENSE_FUSE1_SHFT                                                  0x0

#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042d4)
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW15_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW15_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S5_BMSK                                        0xc0000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S5_SHFT                                              0x1e
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S4_BMSK                                        0x30000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S4_SHFT                                              0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S3_BMSK                                         0xc000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S3_SHFT                                              0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S2_BMSK                                         0x3000000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S2_SHFT                                              0x18
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S1_BMSK                                          0xc00000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S1_SHFT                                              0x16
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S0_BMSK                                          0x300000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE2_S0_SHFT                                              0x14
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B51_BMSK                                             0x80000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B51_SHFT                                                0x13
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B50_BMSK                                             0x40000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B50_SHFT                                                0x12
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B49_BMSK                                             0x20000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B49_SHFT                                                0x11
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B48_BMSK                                             0x10000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B48_SHFT                                                0x10
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B47_BMSK                                              0x8000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B47_SHFT                                                 0xf
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B46_BMSK                                              0x4000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B46_SHFT                                                 0xe
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B45_BMSK                                              0x2000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B45_SHFT                                                 0xd
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B44_BMSK                                              0x1000
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B44_SHFT                                                 0xc
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B43_BMSK                                               0x800
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B43_SHFT                                                 0xb
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B42_BMSK                                               0x400
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B42_SHFT                                                 0xa
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B41_BMSK                                               0x200
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B41_SHFT                                                 0x9
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B40_BMSK                                               0x100
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_SPARE_R90_B40_SHFT                                                 0x8
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S7_BMSK                                              0xe0
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S7_SHFT                                               0x5
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S6_BMSK                                              0x1c
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S6_SHFT                                               0x2
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S5_2_1_BMSK                                           0x3
#define HWIO_QFPROM_CORR_CALIB_ROW15_MSB_VSENSE_FUSE1_S5_2_1_SHFT                                           0x0

#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042d8)
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW16_LSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW16_LSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_OFFSET2_BMSK                                   0xfc000000
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_OFFSET2_SHFT                                         0x1a
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_OFFSET1_BMSK                                    0x3f00000
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_OFFSET1_SHFT                                         0x14
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_BASE_BMSK                                         0xff000
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_RAIL2_BASE_SHFT                                             0xc
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B11_BMSK                                               0x800
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B11_SHFT                                                 0xb
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B10_BMSK                                               0x400
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B10_SHFT                                                 0xa
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B9_BMSK                                                0x200
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B9_SHFT                                                  0x9
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B8_BMSK                                                0x100
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B8_SHFT                                                  0x8
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B7_BMSK                                                 0x80
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B7_SHFT                                                  0x7
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B6_BMSK                                                 0x40
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B6_SHFT                                                  0x6
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B5_BMSK                                                 0x20
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B5_SHFT                                                  0x5
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B4_BMSK                                                 0x10
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_SPARE_R91_B4_SHFT                                                  0x4
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S7_BMSK                                               0xc
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S7_SHFT                                               0x2
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S6_BMSK                                               0x3
#define HWIO_QFPROM_CORR_CALIB_ROW16_LSB_VSENSE_FUSE2_S6_SHFT                                               0x0

#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_ADDR                                                        (SECURITY_CONTROL_CORE_REG_BASE      + 0x000042dc)
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_RMSK                                                        0xffffffff
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_IN          \
        in_dword(HWIO_QFPROM_CORR_CALIB_ROW16_MSB_ADDR)
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_INM(m)      \
        in_dword_masked(HWIO_QFPROM_CORR_CALIB_ROW16_MSB_ADDR, m)
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R91_B63_BMSK                                          0xfff00000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_SPARE_R91_B63_SHFT                                                0x14
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_OFFSET2_BMSK                                      0xfc000
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_OFFSET2_SHFT                                          0xe
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_OFFSET1_BMSK                                       0x3f00
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_OFFSET1_SHFT                                          0x8
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_BASE_BMSK                                            0xff
#define HWIO_QFPROM_CORR_CALIB_ROW16_MSB_VSENSE_RAIL1_BASE_SHFT                                             0x0


#endif /* __HALHWIOTSENSFUSES_H__ */

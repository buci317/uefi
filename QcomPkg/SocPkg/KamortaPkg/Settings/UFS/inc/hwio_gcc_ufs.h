#ifndef __HWIO_GCC_UFS_H__
#define __HWIO_GCC_UFS_H__
/*
===========================================================================
*/
/**
  @file hwio_gcc_ufs.h
  @brief Auto-generated HWIO interface include file.

  Reference chip release:
  (Kamorta) [kamorta_v1.0_p3q2r42]
 
  This file contains HWIO register definitions for the following modules:
    GCC_CLK_CTL_REG


  Generation parameters: 
  { 'filename': 'hwio_gcc_ufs.h',
    'module-filter-exclude': {},
    'module-filter-include': {},
    'modules': ['GCC_CLK_CTL_REG'],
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

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Settings/UFS/inc/hwio_gcc_ufs.h#4 $
  $DateTime: 2019/11/28 00:26:32 $
  $Author: pwbldsvc $

  ===========================================================================
*/

/*----------------------------------------------------------------------------
 * MODULE: GCC_CLK_CTL_REG
 *--------------------------------------------------------------------------*/

#define GCC_CLK_CTL_REG_REG_BASE                                                                   (CLK_CTL_BASE      + 0x00000000)
#define GCC_CLK_CTL_REG_REG_BASE_SIZE                                                              0x1f0000
#define GCC_CLK_CTL_REG_REG_BASE_USED                                                              0xc7000

#define HWIO_GCC_UFS_PHY_BCR_ADDR                                                                  (GCC_CLK_CTL_REG_REG_BASE      + 0x00045000)
#define HWIO_GCC_UFS_PHY_BCR_RMSK                                                                         0x1
#define HWIO_GCC_UFS_PHY_BCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_BCR_ADDR)
#define HWIO_GCC_UFS_PHY_BCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_BCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_BCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_BCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_BCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_BCR_ADDR,m,v,HWIO_GCC_UFS_PHY_BCR_IN)
#define HWIO_GCC_UFS_PHY_BCR_BLK_ARES_BMSK                                                                0x1
#define HWIO_GCC_UFS_PHY_BCR_BLK_ARES_SHFT                                                                0x0

#define HWIO_GCC_UFS_PHY_GDSCR_ADDR                                                                (GCC_CLK_CTL_REG_REG_BASE      + 0x00045004)
#define HWIO_GCC_UFS_PHY_GDSCR_RMSK                                                                0xf8ffffff
#define HWIO_GCC_UFS_PHY_GDSCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_GDSCR_ADDR)
#define HWIO_GCC_UFS_PHY_GDSCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_GDSCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_GDSCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_GDSCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_GDSCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_GDSCR_ADDR,m,v,HWIO_GCC_UFS_PHY_GDSCR_IN)
#define HWIO_GCC_UFS_PHY_GDSCR_PWR_ON_BMSK                                                         0x80000000
#define HWIO_GCC_UFS_PHY_GDSCR_PWR_ON_SHFT                                                               0x1f
#define HWIO_GCC_UFS_PHY_GDSCR_GDSC_STATE_BMSK                                                     0x78000000
#define HWIO_GCC_UFS_PHY_GDSCR_GDSC_STATE_SHFT                                                           0x1b
#define HWIO_GCC_UFS_PHY_GDSCR_EN_REST_WAIT_BMSK                                                     0xf00000
#define HWIO_GCC_UFS_PHY_GDSCR_EN_REST_WAIT_SHFT                                                         0x14
#define HWIO_GCC_UFS_PHY_GDSCR_EN_FEW_WAIT_BMSK                                                       0xf0000
#define HWIO_GCC_UFS_PHY_GDSCR_EN_FEW_WAIT_SHFT                                                          0x10
#define HWIO_GCC_UFS_PHY_GDSCR_CLK_DIS_WAIT_BMSK                                                       0xf000
#define HWIO_GCC_UFS_PHY_GDSCR_CLK_DIS_WAIT_SHFT                                                          0xc
#define HWIO_GCC_UFS_PHY_GDSCR_RETAIN_FF_ENABLE_BMSK                                                    0x800
#define HWIO_GCC_UFS_PHY_GDSCR_RETAIN_FF_ENABLE_SHFT                                                      0xb
#define HWIO_GCC_UFS_PHY_GDSCR_RESTORE_BMSK                                                             0x400
#define HWIO_GCC_UFS_PHY_GDSCR_RESTORE_SHFT                                                               0xa
#define HWIO_GCC_UFS_PHY_GDSCR_SAVE_BMSK                                                                0x200
#define HWIO_GCC_UFS_PHY_GDSCR_SAVE_SHFT                                                                  0x9
#define HWIO_GCC_UFS_PHY_GDSCR_RETAIN_BMSK                                                              0x100
#define HWIO_GCC_UFS_PHY_GDSCR_RETAIN_SHFT                                                                0x8
#define HWIO_GCC_UFS_PHY_GDSCR_EN_REST_BMSK                                                              0x80
#define HWIO_GCC_UFS_PHY_GDSCR_EN_REST_SHFT                                                               0x7
#define HWIO_GCC_UFS_PHY_GDSCR_EN_FEW_BMSK                                                               0x40
#define HWIO_GCC_UFS_PHY_GDSCR_EN_FEW_SHFT                                                                0x6
#define HWIO_GCC_UFS_PHY_GDSCR_CLAMP_IO_BMSK                                                             0x20
#define HWIO_GCC_UFS_PHY_GDSCR_CLAMP_IO_SHFT                                                              0x5
#define HWIO_GCC_UFS_PHY_GDSCR_CLK_DISABLE_BMSK                                                          0x10
#define HWIO_GCC_UFS_PHY_GDSCR_CLK_DISABLE_SHFT                                                           0x4
#define HWIO_GCC_UFS_PHY_GDSCR_PD_ARES_BMSK                                                               0x8
#define HWIO_GCC_UFS_PHY_GDSCR_PD_ARES_SHFT                                                               0x3
#define HWIO_GCC_UFS_PHY_GDSCR_SW_OVERRIDE_BMSK                                                           0x4
#define HWIO_GCC_UFS_PHY_GDSCR_SW_OVERRIDE_SHFT                                                           0x2
#define HWIO_GCC_UFS_PHY_GDSCR_HW_CONTROL_BMSK                                                            0x2
#define HWIO_GCC_UFS_PHY_GDSCR_HW_CONTROL_SHFT                                                            0x1
#define HWIO_GCC_UFS_PHY_GDSCR_SW_COLLAPSE_BMSK                                                           0x1
#define HWIO_GCC_UFS_PHY_GDSCR_SW_COLLAPSE_SHFT                                                           0x0

#define HWIO_GCC_UFS_PHY_CFG_GDSCR_ADDR                                                            (GCC_CLK_CTL_REG_REG_BASE      + 0x00045008)
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_RMSK                                                            0xffffffff
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_CFG_GDSCR_ADDR)
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_CFG_GDSCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_CFG_GDSCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_CFG_GDSCR_ADDR,m,v,HWIO_GCC_UFS_PHY_CFG_GDSCR_IN)
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_SPARE_CTRL_IN_BMSK                                         0xf0000000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_SPARE_CTRL_IN_SHFT                                               0x1c
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_SPARE_CTRL_OUT_BMSK                                         0xc000000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_SPARE_CTRL_OUT_SHFT                                              0x1a
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PWR_DWN_START_BMSK                                          0x2000000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PWR_DWN_START_SHFT                                               0x19
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PWR_UP_START_BMSK                                           0x1000000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PWR_UP_START_SHFT                                                0x18
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_CFG_FSM_STATE_STATUS_BMSK                                    0xf00000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_CFG_FSM_STATE_STATUS_SHFT                                        0x14
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_MEM_PWR_ACK_STATUS_BMSK                                       0x80000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_MEM_PWR_ACK_STATUS_SHFT                                          0x13
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_ENR_ACK_STATUS_BMSK                                           0x40000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_ENR_ACK_STATUS_SHFT                                              0x12
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_ENF_ACK_STATUS_BMSK                                           0x20000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_ENF_ACK_STATUS_SHFT                                              0x11
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_POWER_UP_COMPLETE_BMSK                                        0x10000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_POWER_UP_COMPLETE_SHFT                                           0x10
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_POWER_DOWN_COMPLETE_BMSK                                       0x8000
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_POWER_DOWN_COMPLETE_SHFT                                          0xf
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_SOFTWARE_CONTROL_OVERRIDE_BMSK                                      0x7800
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_SOFTWARE_CONTROL_OVERRIDE_SHFT                                         0xb
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_HANDSHAKE_DIS_BMSK                                              0x400
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_HANDSHAKE_DIS_SHFT                                                0xa
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_MEM_PERI_FORCE_IN_SW_BMSK                                       0x200
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_MEM_PERI_FORCE_IN_SW_SHFT                                         0x9
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_MEM_CORE_FORCE_IN_SW_BMSK                                       0x100
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_MEM_CORE_FORCE_IN_SW_SHFT                                         0x8
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PHASE_RESET_EN_SW_BMSK                                           0x80
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PHASE_RESET_EN_SW_SHFT                                            0x7
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PHASE_RESET_DELAY_COUNT_SW_BMSK                                  0x60
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PHASE_RESET_DELAY_COUNT_SW_SHFT                                   0x5
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PSCBC_PWR_DWN_SW_BMSK                                            0x10
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_GDSC_PSCBC_PWR_DWN_SW_SHFT                                             0x4
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_UNCLAMP_IO_SOFTWARE_OVERRIDE_BMSK                                      0x8
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_UNCLAMP_IO_SOFTWARE_OVERRIDE_SHFT                                      0x3
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_SAVE_RESTORE_SOFTWARE_OVERRIDE_BMSK                                    0x4
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_SAVE_RESTORE_SOFTWARE_OVERRIDE_SHFT                                    0x2
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_CLAMP_IO_SOFTWARE_OVERRIDE_BMSK                                        0x2
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_CLAMP_IO_SOFTWARE_OVERRIDE_SHFT                                        0x1
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_DISABLE_CLK_SOFTWARE_OVERRIDE_BMSK                                     0x1
#define HWIO_GCC_UFS_PHY_CFG_GDSCR_DISABLE_CLK_SOFTWARE_OVERRIDE_SHFT                                     0x0

#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_ADDR                                                           (GCC_CLK_CTL_REG_REG_BASE      + 0x0004500c)
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_RMSK                                                              0x7ffff
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_CFG2_GDSCR_ADDR)
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_CFG2_GDSCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_CFG2_GDSCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_CFG2_GDSCR_ADDR,m,v,HWIO_GCC_UFS_PHY_CFG2_GDSCR_IN)
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_GDSC_MEM_PWRUP_ACK_OVERRIDE_BMSK                                  0x40000
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_GDSC_MEM_PWRUP_ACK_OVERRIDE_SHFT                                     0x12
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_GDSC_PWRDWN_ENABLE_ACK_OVERRIDE_BMSK                              0x20000
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_GDSC_PWRDWN_ENABLE_ACK_OVERRIDE_SHFT                                 0x11
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_GDSC_CLAMP_MEM_SW_BMSK                                            0x10000
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_GDSC_CLAMP_MEM_SW_SHFT                                               0x10
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_DLY_MEM_PWR_UP_BMSK                                                0xf000
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_DLY_MEM_PWR_UP_SHFT                                                   0xc
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_DLY_DEASSERT_CLAMP_MEM_BMSK                                         0xf00
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_DLY_DEASSERT_CLAMP_MEM_SHFT                                           0x8
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_DLY_ASSERT_CLAMP_MEM_BMSK                                            0xf0
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_DLY_ASSERT_CLAMP_MEM_SHFT                                             0x4
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_MEM_PWR_DWN_TIMEOUT_BMSK                                              0xf
#define HWIO_GCC_UFS_PHY_CFG2_GDSCR_MEM_PWR_DWN_TIMEOUT_SHFT                                              0x0

#define HWIO_GCC_UFS_PHY_AXI_CBCR_ADDR                                                             (GCC_CLK_CTL_REG_REG_BASE      + 0x00045010)
#define HWIO_GCC_UFS_PHY_AXI_CBCR_RMSK                                                             0x81c07fff
#define HWIO_GCC_UFS_PHY_AXI_CBCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_AXI_CBCR_ADDR)
#define HWIO_GCC_UFS_PHY_AXI_CBCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_AXI_CBCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_AXI_CBCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_AXI_CBCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_AXI_CBCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_AXI_CBCR_ADDR,m,v,HWIO_GCC_UFS_PHY_AXI_CBCR_IN)
#define HWIO_GCC_UFS_PHY_AXI_CBCR_CLK_OFF_BMSK                                                     0x80000000
#define HWIO_GCC_UFS_PHY_AXI_CBCR_CLK_OFF_SHFT                                                           0x1f
#define HWIO_GCC_UFS_PHY_AXI_CBCR_IGNORE_ALL_ARES_BMSK                                              0x1000000
#define HWIO_GCC_UFS_PHY_AXI_CBCR_IGNORE_ALL_ARES_SHFT                                                   0x18
#define HWIO_GCC_UFS_PHY_AXI_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                            0x800000
#define HWIO_GCC_UFS_PHY_AXI_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                                0x17
#define HWIO_GCC_UFS_PHY_AXI_CBCR_CLK_DIS_BMSK                                                       0x400000
#define HWIO_GCC_UFS_PHY_AXI_CBCR_CLK_DIS_SHFT                                                           0x16
#define HWIO_GCC_UFS_PHY_AXI_CBCR_FORCE_MEM_CORE_ON_BMSK                                               0x4000
#define HWIO_GCC_UFS_PHY_AXI_CBCR_FORCE_MEM_CORE_ON_SHFT                                                  0xe
#define HWIO_GCC_UFS_PHY_AXI_CBCR_FORCE_MEM_PERIPH_ON_BMSK                                             0x2000
#define HWIO_GCC_UFS_PHY_AXI_CBCR_FORCE_MEM_PERIPH_ON_SHFT                                                0xd
#define HWIO_GCC_UFS_PHY_AXI_CBCR_FORCE_MEM_PERIPH_OFF_BMSK                                            0x1000
#define HWIO_GCC_UFS_PHY_AXI_CBCR_FORCE_MEM_PERIPH_OFF_SHFT                                               0xc
#define HWIO_GCC_UFS_PHY_AXI_CBCR_WAKEUP_BMSK                                                           0xf00
#define HWIO_GCC_UFS_PHY_AXI_CBCR_WAKEUP_SHFT                                                             0x8
#define HWIO_GCC_UFS_PHY_AXI_CBCR_SLEEP_BMSK                                                             0xf0
#define HWIO_GCC_UFS_PHY_AXI_CBCR_SLEEP_SHFT                                                              0x4
#define HWIO_GCC_UFS_PHY_AXI_CBCR_SW_ONLY_EN_BMSK                                                         0x8
#define HWIO_GCC_UFS_PHY_AXI_CBCR_SW_ONLY_EN_SHFT                                                         0x3
#define HWIO_GCC_UFS_PHY_AXI_CBCR_CLK_ARES_BMSK                                                           0x4
#define HWIO_GCC_UFS_PHY_AXI_CBCR_CLK_ARES_SHFT                                                           0x2
#define HWIO_GCC_UFS_PHY_AXI_CBCR_HW_CTL_BMSK                                                             0x2
#define HWIO_GCC_UFS_PHY_AXI_CBCR_HW_CTL_SHFT                                                             0x1
#define HWIO_GCC_UFS_PHY_AXI_CBCR_CLK_ENABLE_BMSK                                                         0x1
#define HWIO_GCC_UFS_PHY_AXI_CBCR_CLK_ENABLE_SHFT                                                         0x0

#define HWIO_GCC_UFS_PHY_AHB_CBCR_ADDR                                                             (GCC_CLK_CTL_REG_REG_BASE      + 0x00045014)
#define HWIO_GCC_UFS_PHY_AHB_CBCR_RMSK                                                             0x81d0000f
#define HWIO_GCC_UFS_PHY_AHB_CBCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_AHB_CBCR_ADDR)
#define HWIO_GCC_UFS_PHY_AHB_CBCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_AHB_CBCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_AHB_CBCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_AHB_CBCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_AHB_CBCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_AHB_CBCR_ADDR,m,v,HWIO_GCC_UFS_PHY_AHB_CBCR_IN)
#define HWIO_GCC_UFS_PHY_AHB_CBCR_CLK_OFF_BMSK                                                     0x80000000
#define HWIO_GCC_UFS_PHY_AHB_CBCR_CLK_OFF_SHFT                                                           0x1f
#define HWIO_GCC_UFS_PHY_AHB_CBCR_IGNORE_ALL_ARES_BMSK                                              0x1000000
#define HWIO_GCC_UFS_PHY_AHB_CBCR_IGNORE_ALL_ARES_SHFT                                                   0x18
#define HWIO_GCC_UFS_PHY_AHB_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                            0x800000
#define HWIO_GCC_UFS_PHY_AHB_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                                0x17
#define HWIO_GCC_UFS_PHY_AHB_CBCR_CLK_DIS_BMSK                                                       0x400000
#define HWIO_GCC_UFS_PHY_AHB_CBCR_CLK_DIS_SHFT                                                           0x16
#define HWIO_GCC_UFS_PHY_AHB_CBCR_IGNORE_RPMH_CLK_DIS_BMSK                                           0x100000
#define HWIO_GCC_UFS_PHY_AHB_CBCR_IGNORE_RPMH_CLK_DIS_SHFT                                               0x14
#define HWIO_GCC_UFS_PHY_AHB_CBCR_SW_ONLY_EN_BMSK                                                         0x8
#define HWIO_GCC_UFS_PHY_AHB_CBCR_SW_ONLY_EN_SHFT                                                         0x3
#define HWIO_GCC_UFS_PHY_AHB_CBCR_CLK_ARES_BMSK                                                           0x4
#define HWIO_GCC_UFS_PHY_AHB_CBCR_CLK_ARES_SHFT                                                           0x2
#define HWIO_GCC_UFS_PHY_AHB_CBCR_HW_CTL_BMSK                                                             0x2
#define HWIO_GCC_UFS_PHY_AHB_CBCR_HW_CTL_SHFT                                                             0x1
#define HWIO_GCC_UFS_PHY_AHB_CBCR_CLK_ENABLE_BMSK                                                         0x1
#define HWIO_GCC_UFS_PHY_AHB_CBCR_CLK_ENABLE_SHFT                                                         0x0

#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_ADDR                                                     (GCC_CLK_CTL_REG_REG_BASE      + 0x00045018)
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_RMSK                                                     0x81c0000d
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_ADDR)
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_ADDR,m,v,HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_IN)
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_CLK_OFF_BMSK                                             0x80000000
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_CLK_OFF_SHFT                                                   0x1f
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_IGNORE_ALL_ARES_BMSK                                      0x1000000
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_IGNORE_ALL_ARES_SHFT                                           0x18
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                    0x800000
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                        0x17
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_CLK_DIS_BMSK                                               0x400000
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_CLK_DIS_SHFT                                                   0x16
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_SW_ONLY_EN_BMSK                                                 0x8
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_SW_ONLY_EN_SHFT                                                 0x3
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_CLK_ARES_BMSK                                                   0x4
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_CLK_ARES_SHFT                                                   0x2
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_CLK_ENABLE_BMSK                                                 0x1
#define HWIO_GCC_UFS_PHY_TX_SYMBOL_0_CBCR_CLK_ENABLE_SHFT                                                 0x0

#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_ADDR                                                     (GCC_CLK_CTL_REG_REG_BASE      + 0x0004501c)
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_RMSK                                                     0x81c0000d
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_ADDR)
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_ADDR,m,v,HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_IN)
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_CLK_OFF_BMSK                                             0x80000000
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_CLK_OFF_SHFT                                                   0x1f
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_IGNORE_ALL_ARES_BMSK                                      0x1000000
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_IGNORE_ALL_ARES_SHFT                                           0x18
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                    0x800000
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                        0x17
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_CLK_DIS_BMSK                                               0x400000
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_CLK_DIS_SHFT                                                   0x16
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_SW_ONLY_EN_BMSK                                                 0x8
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_SW_ONLY_EN_SHFT                                                 0x3
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_CLK_ARES_BMSK                                                   0x4
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_CLK_ARES_SHFT                                                   0x2
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_CLK_ENABLE_BMSK                                                 0x1
#define HWIO_GCC_UFS_PHY_RX_SYMBOL_0_CBCR_CLK_ENABLE_SHFT                                                 0x0

#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ADDR                                                         (GCC_CLK_CTL_REG_REG_BASE      + 0x00045020)
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_RMSK                                                         0x800000f3
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ADDR)
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ADDR, m)
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ADDR,v)
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ADDR,m,v,HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_IN)
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ROOT_OFF_BMSK                                                0x80000000
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ROOT_OFF_SHFT                                                      0x1f
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_DIRTY_D_BMSK                                                       0x80
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_DIRTY_D_SHFT                                                        0x7
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_DIRTY_N_BMSK                                                       0x40
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_DIRTY_N_SHFT                                                        0x6
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_DIRTY_M_BMSK                                                       0x20
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_DIRTY_M_SHFT                                                        0x5
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_DIRTY_CFG_RCGR_BMSK                                                0x10
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_DIRTY_CFG_RCGR_SHFT                                                 0x4
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ROOT_EN_BMSK                                                        0x2
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_ROOT_EN_SHFT                                                        0x1
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_UPDATE_BMSK                                                         0x1
#define HWIO_GCC_UFS_PHY_AXI_CMD_RCGR_UPDATE_SHFT                                                         0x0

#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_ADDR                                                         (GCC_CLK_CTL_REG_REG_BASE      + 0x00045024)
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_RMSK                                                           0x10371f
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_ADDR)
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_ADDR, m)
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_ADDR,v)
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_ADDR,m,v,HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_IN)
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_HW_CLK_CONTROL_BMSK                                            0x100000
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_HW_CLK_CONTROL_SHFT                                                0x14
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_MODE_BMSK                                                        0x3000
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_MODE_SHFT                                                           0xc
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_SRC_SEL_BMSK                                                      0x700
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_SRC_SEL_SHFT                                                        0x8
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_SRC_DIV_BMSK                                                       0x1f
#define HWIO_GCC_UFS_PHY_AXI_CFG_RCGR_SRC_DIV_SHFT                                                        0x0

#define HWIO_GCC_UFS_PHY_AXI_M_ADDR                                                                (GCC_CLK_CTL_REG_REG_BASE      + 0x00045028)
#define HWIO_GCC_UFS_PHY_AXI_M_RMSK                                                                      0xff
#define HWIO_GCC_UFS_PHY_AXI_M_IN          \
        in_dword(HWIO_GCC_UFS_PHY_AXI_M_ADDR)
#define HWIO_GCC_UFS_PHY_AXI_M_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_AXI_M_ADDR, m)
#define HWIO_GCC_UFS_PHY_AXI_M_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_AXI_M_ADDR,v)
#define HWIO_GCC_UFS_PHY_AXI_M_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_AXI_M_ADDR,m,v,HWIO_GCC_UFS_PHY_AXI_M_IN)
#define HWIO_GCC_UFS_PHY_AXI_M_M_BMSK                                                                    0xff
#define HWIO_GCC_UFS_PHY_AXI_M_M_SHFT                                                                     0x0

#define HWIO_GCC_UFS_PHY_AXI_N_ADDR                                                                (GCC_CLK_CTL_REG_REG_BASE      + 0x0004502c)
#define HWIO_GCC_UFS_PHY_AXI_N_RMSK                                                                      0xff
#define HWIO_GCC_UFS_PHY_AXI_N_IN          \
        in_dword(HWIO_GCC_UFS_PHY_AXI_N_ADDR)
#define HWIO_GCC_UFS_PHY_AXI_N_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_AXI_N_ADDR, m)
#define HWIO_GCC_UFS_PHY_AXI_N_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_AXI_N_ADDR,v)
#define HWIO_GCC_UFS_PHY_AXI_N_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_AXI_N_ADDR,m,v,HWIO_GCC_UFS_PHY_AXI_N_IN)
#define HWIO_GCC_UFS_PHY_AXI_N_NOT_N_MINUS_M_BMSK                                                        0xff
#define HWIO_GCC_UFS_PHY_AXI_N_NOT_N_MINUS_M_SHFT                                                         0x0

#define HWIO_GCC_UFS_PHY_AXI_D_ADDR                                                                (GCC_CLK_CTL_REG_REG_BASE      + 0x00045030)
#define HWIO_GCC_UFS_PHY_AXI_D_RMSK                                                                      0xff
#define HWIO_GCC_UFS_PHY_AXI_D_IN          \
        in_dword(HWIO_GCC_UFS_PHY_AXI_D_ADDR)
#define HWIO_GCC_UFS_PHY_AXI_D_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_AXI_D_ADDR, m)
#define HWIO_GCC_UFS_PHY_AXI_D_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_AXI_D_ADDR,v)
#define HWIO_GCC_UFS_PHY_AXI_D_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_AXI_D_ADDR,m,v,HWIO_GCC_UFS_PHY_AXI_D_IN)
#define HWIO_GCC_UFS_PHY_AXI_D_NOT_2D_BMSK                                                               0xff
#define HWIO_GCC_UFS_PHY_AXI_D_NOT_2D_SHFT                                                                0x0

#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_ADDR                                                     (GCC_CLK_CTL_REG_REG_BASE      + 0x00045040)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_RMSK                                                     0x81c07fff
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_ADDR)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_ADDR,m,v,HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_IN)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_CLK_OFF_BMSK                                             0x80000000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_CLK_OFF_SHFT                                                   0x1f
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_IGNORE_ALL_ARES_BMSK                                      0x1000000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_IGNORE_ALL_ARES_SHFT                                           0x18
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                    0x800000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                        0x17
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_CLK_DIS_BMSK                                               0x400000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_CLK_DIS_SHFT                                                   0x16
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_FORCE_MEM_CORE_ON_BMSK                                       0x4000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_FORCE_MEM_CORE_ON_SHFT                                          0xe
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_FORCE_MEM_PERIPH_ON_BMSK                                     0x2000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_FORCE_MEM_PERIPH_ON_SHFT                                        0xd
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_FORCE_MEM_PERIPH_OFF_BMSK                                    0x1000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_FORCE_MEM_PERIPH_OFF_SHFT                                       0xc
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_WAKEUP_BMSK                                                   0xf00
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_WAKEUP_SHFT                                                     0x8
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_SLEEP_BMSK                                                     0xf0
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_SLEEP_SHFT                                                      0x4
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_SW_ONLY_EN_BMSK                                                 0x8
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_SW_ONLY_EN_SHFT                                                 0x3
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_CLK_ARES_BMSK                                                   0x4
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_CLK_ARES_SHFT                                                   0x2
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_HW_CTL_BMSK                                                     0x2
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_HW_CTL_SHFT                                                     0x1
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_CLK_ENABLE_BMSK                                                 0x1
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CBCR_CLK_ENABLE_SHFT                                                 0x0

#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_ADDR                                                        (GCC_CLK_CTL_REG_REG_BASE      + 0x00045044)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_RMSK                                                        0x81c07fff
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_ADDR)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_ADDR,m,v,HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_IN)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_CLK_OFF_BMSK                                                0x80000000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_CLK_OFF_SHFT                                                      0x1f
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_IGNORE_ALL_ARES_BMSK                                         0x1000000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_IGNORE_ALL_ARES_SHFT                                              0x18
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                       0x800000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                           0x17
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_CLK_DIS_BMSK                                                  0x400000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_CLK_DIS_SHFT                                                      0x16
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_FORCE_MEM_CORE_ON_BMSK                                          0x4000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_FORCE_MEM_CORE_ON_SHFT                                             0xe
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_FORCE_MEM_PERIPH_ON_BMSK                                        0x2000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_FORCE_MEM_PERIPH_ON_SHFT                                           0xd
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_FORCE_MEM_PERIPH_OFF_BMSK                                       0x1000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_FORCE_MEM_PERIPH_OFF_SHFT                                          0xc
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_WAKEUP_BMSK                                                      0xf00
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_WAKEUP_SHFT                                                        0x8
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_SLEEP_BMSK                                                        0xf0
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_SLEEP_SHFT                                                         0x4
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_SW_ONLY_EN_BMSK                                                    0x8
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_SW_ONLY_EN_SHFT                                                    0x3
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_CLK_ARES_BMSK                                                      0x4
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_CLK_ARES_SHFT                                                      0x2
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_HW_CTL_BMSK                                                        0x2
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_HW_CTL_SHFT                                                        0x1
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_CLK_ENABLE_BMSK                                                    0x1
#define HWIO_GCC_UFS_PHY_ICE_CORE_CBCR_CLK_ENABLE_SHFT                                                    0x0

#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ADDR                                                    (GCC_CLK_CTL_REG_REG_BASE      + 0x00045048)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_RMSK                                                    0x80000013
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ADDR)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ADDR, m)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ADDR,v)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ADDR,m,v,HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_IN)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ROOT_OFF_BMSK                                           0x80000000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ROOT_OFF_SHFT                                                 0x1f
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_DIRTY_CFG_RCGR_BMSK                                           0x10
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_DIRTY_CFG_RCGR_SHFT                                            0x4
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ROOT_EN_BMSK                                                   0x2
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_ROOT_EN_SHFT                                                   0x1
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_UPDATE_BMSK                                                    0x1
#define HWIO_GCC_UFS_PHY_ICE_CORE_CMD_RCGR_UPDATE_SHFT                                                    0x0

#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_ADDR                                                    (GCC_CLK_CTL_REG_REG_BASE      + 0x0004504c)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_RMSK                                                      0x11071f
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_ADDR)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_ADDR, m)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_ADDR,v)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_ADDR,m,v,HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_IN)
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_HW_CLK_CONTROL_BMSK                                       0x100000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_HW_CLK_CONTROL_SHFT                                           0x14
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_RCGLITE_DISABLE_BMSK                                       0x10000
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_RCGLITE_DISABLE_SHFT                                          0x10
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_SRC_SEL_BMSK                                                 0x700
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_SRC_SEL_SHFT                                                   0x8
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_SRC_DIV_BMSK                                                  0x1f
#define HWIO_GCC_UFS_PHY_ICE_CORE_CFG_RCGR_SRC_DIV_SHFT                                                   0x0

#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ADDR                                                 (GCC_CLK_CTL_REG_REG_BASE      + 0x00045060)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_RMSK                                                 0x80000013
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ADDR)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ADDR, m)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ADDR,v)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ADDR,m,v,HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_IN)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ROOT_OFF_BMSK                                        0x80000000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ROOT_OFF_SHFT                                              0x1f
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_DIRTY_CFG_RCGR_BMSK                                        0x10
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_DIRTY_CFG_RCGR_SHFT                                         0x4
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ROOT_EN_BMSK                                                0x2
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_ROOT_EN_SHFT                                                0x1
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_UPDATE_BMSK                                                 0x1
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CMD_RCGR_UPDATE_SHFT                                                 0x0

#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_ADDR                                                 (GCC_CLK_CTL_REG_REG_BASE      + 0x00045064)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_RMSK                                                   0x11071f
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_ADDR)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_ADDR, m)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_ADDR,v)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_ADDR,m,v,HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_IN)
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_HW_CLK_CONTROL_BMSK                                    0x100000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_HW_CLK_CONTROL_SHFT                                        0x14
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_RCGLITE_DISABLE_BMSK                                    0x10000
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_RCGLITE_DISABLE_SHFT                                       0x10
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_SRC_SEL_BMSK                                              0x700
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_SRC_SEL_SHFT                                                0x8
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_SRC_DIV_BMSK                                               0x1f
#define HWIO_GCC_UFS_PHY_UNIPRO_CORE_CFG_RCGR_SRC_DIV_SHFT                                                0x0

#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_ADDR                                                         (GCC_CLK_CTL_REG_REG_BASE      + 0x00045078)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_RMSK                                                         0x81c0000f
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_ADDR)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_ADDR, m)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_ADDR,v)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_ADDR,m,v,HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_IN)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_CLK_OFF_BMSK                                                 0x80000000
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_CLK_OFF_SHFT                                                       0x1f
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_IGNORE_ALL_ARES_BMSK                                          0x1000000
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_IGNORE_ALL_ARES_SHFT                                               0x18
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                        0x800000
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                            0x17
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_CLK_DIS_BMSK                                                   0x400000
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_CLK_DIS_SHFT                                                       0x16
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_SW_ONLY_EN_BMSK                                                     0x8
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_SW_ONLY_EN_SHFT                                                     0x3
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_CLK_ARES_BMSK                                                       0x4
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_CLK_ARES_SHFT                                                       0x2
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_HW_CTL_BMSK                                                         0x2
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_HW_CTL_SHFT                                                         0x1
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_CLK_ENABLE_BMSK                                                     0x1
#define HWIO_GCC_UFS_PHY_PHY_AUX_CBCR_CLK_ENABLE_SHFT                                                     0x0

#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ADDR                                                     (GCC_CLK_CTL_REG_REG_BASE      + 0x0004507c)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_RMSK                                                     0x80000013
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ADDR)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ADDR, m)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ADDR,v)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ADDR,m,v,HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_IN)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ROOT_OFF_BMSK                                            0x80000000
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ROOT_OFF_SHFT                                                  0x1f
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_DIRTY_CFG_RCGR_BMSK                                            0x10
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_DIRTY_CFG_RCGR_SHFT                                             0x4
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ROOT_EN_BMSK                                                    0x2
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_ROOT_EN_SHFT                                                    0x1
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_UPDATE_BMSK                                                     0x1
#define HWIO_GCC_UFS_PHY_PHY_AUX_CMD_RCGR_UPDATE_SHFT                                                     0x0

#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_ADDR                                                     (GCC_CLK_CTL_REG_REG_BASE      + 0x00045080)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_RMSK                                                       0x11071f
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_IN          \
        in_dword(HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_ADDR)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_INM(m)      \
        in_dword_masked(HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_ADDR, m)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_OUT(v)      \
        out_dword(HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_ADDR,v)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_ADDR,m,v,HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_IN)
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_HW_CLK_CONTROL_BMSK                                        0x100000
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_HW_CLK_CONTROL_SHFT                                            0x14
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_RCGLITE_DISABLE_BMSK                                        0x10000
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_RCGLITE_DISABLE_SHFT                                           0x10
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_SRC_SEL_BMSK                                                  0x700
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_SRC_SEL_SHFT                                                    0x8
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_SRC_DIV_BMSK                                                   0x1f
#define HWIO_GCC_UFS_PHY_PHY_AUX_CFG_RCGR_SRC_DIV_SHFT                                                    0x0

#endif /* __HWIO_GCC_UFS_H__ */

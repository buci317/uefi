#ifndef __HWIO_GCC_SDCC_H__
#define __HWIO_GCC_SDCC_H__
/*
===========================================================================
*/
/**
    @file hwio_gcc_sdcc.h
    @brief Auto-generated HWIO interface include file.

    Reference chip release:
        SM6225 (Divar) [divar_v1.0_p3q2r39_BTO_minus]
 
    This file contains HWIO register definitions for the following modules:
        GCC_CLK_CTL_REG


    Generation parameters: 
    { 'filename': 'hwio_gcc_sdcc.h',
      'module-filter-exclude': {},
      'module-filter-include': {},
      'modules': ['GCC_CLK_CTL_REG']}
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

    $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Settings/SDCC/inc/hwio_gcc_sdcc.h#2 $
    $DateTime: 2021/04/19 00:06:19 $
    $Author: pwbldsvc $

    ===========================================================================
*/

/*----------------------------------------------------------------------------
 * MODULE: GCC_CLK_CTL_REG
 *--------------------------------------------------------------------------*/

#define GCC_CLK_CTL_REG_REG_BASE                                                                   (CLK_CTL_BASE            + 0x00000000)
#define GCC_CLK_CTL_REG_REG_BASE_SIZE                                                              0x1f0000
#define GCC_CLK_CTL_REG_REG_BASE_USED                                                              0xc7000

#define HWIO_GCC_SDCC2_BCR_ADDR                                                                    (GCC_CLK_CTL_REG_REG_BASE            + 0x1e000)
#define HWIO_GCC_SDCC2_BCR_RMSK                                                                           0x1
#define HWIO_GCC_SDCC2_BCR_IN                    \
                in_dword(HWIO_GCC_SDCC2_BCR_ADDR)
#define HWIO_GCC_SDCC2_BCR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC2_BCR_ADDR, m)
#define HWIO_GCC_SDCC2_BCR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC2_BCR_ADDR,v)
#define HWIO_GCC_SDCC2_BCR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC2_BCR_ADDR,m,v,HWIO_GCC_SDCC2_BCR_IN)
#define HWIO_GCC_SDCC2_BCR_BLK_ARES_BMSK                                                                  0x1
#define HWIO_GCC_SDCC2_BCR_BLK_ARES_SHFT                                                                    0

#define HWIO_GCC_SDCC2_APPS_CBCR_ADDR                                                              (GCC_CLK_CTL_REG_REG_BASE            + 0x1e004)
#define HWIO_GCC_SDCC2_APPS_CBCR_RMSK                                                              0x81e07ffd
#define HWIO_GCC_SDCC2_APPS_CBCR_IN                    \
                in_dword(HWIO_GCC_SDCC2_APPS_CBCR_ADDR)
#define HWIO_GCC_SDCC2_APPS_CBCR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC2_APPS_CBCR_ADDR, m)
#define HWIO_GCC_SDCC2_APPS_CBCR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC2_APPS_CBCR_ADDR,v)
#define HWIO_GCC_SDCC2_APPS_CBCR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC2_APPS_CBCR_ADDR,m,v,HWIO_GCC_SDCC2_APPS_CBCR_IN)
#define HWIO_GCC_SDCC2_APPS_CBCR_CLK_OFF_BMSK                                                      0x80000000
#define HWIO_GCC_SDCC2_APPS_CBCR_CLK_OFF_SHFT                                                              31
#define HWIO_GCC_SDCC2_APPS_CBCR_IGNORE_ALL_ARES_BMSK                                               0x1000000
#define HWIO_GCC_SDCC2_APPS_CBCR_IGNORE_ALL_ARES_SHFT                                                      24
#define HWIO_GCC_SDCC2_APPS_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                             0x800000
#define HWIO_GCC_SDCC2_APPS_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                                   23
#define HWIO_GCC_SDCC2_APPS_CBCR_CLK_DIS_BMSK                                                        0x400000
#define HWIO_GCC_SDCC2_APPS_CBCR_CLK_DIS_SHFT                                                              22
#define HWIO_GCC_SDCC2_APPS_CBCR_IGNORE_PMU_CLK_DIS_BMSK                                             0x200000
#define HWIO_GCC_SDCC2_APPS_CBCR_IGNORE_PMU_CLK_DIS_SHFT                                                   21
#define HWIO_GCC_SDCC2_APPS_CBCR_FORCE_MEM_CORE_ON_BMSK                                                0x4000
#define HWIO_GCC_SDCC2_APPS_CBCR_FORCE_MEM_CORE_ON_SHFT                                                    14
#define HWIO_GCC_SDCC2_APPS_CBCR_FORCE_MEM_PERIPH_ON_BMSK                                              0x2000
#define HWIO_GCC_SDCC2_APPS_CBCR_FORCE_MEM_PERIPH_ON_SHFT                                                  13
#define HWIO_GCC_SDCC2_APPS_CBCR_FORCE_MEM_PERIPH_OFF_BMSK                                             0x1000
#define HWIO_GCC_SDCC2_APPS_CBCR_FORCE_MEM_PERIPH_OFF_SHFT                                                 12
#define HWIO_GCC_SDCC2_APPS_CBCR_WAKEUP_BMSK                                                            0xf00
#define HWIO_GCC_SDCC2_APPS_CBCR_WAKEUP_SHFT                                                                8
#define HWIO_GCC_SDCC2_APPS_CBCR_SLEEP_BMSK                                                              0xf0
#define HWIO_GCC_SDCC2_APPS_CBCR_SLEEP_SHFT                                                                 4
#define HWIO_GCC_SDCC2_APPS_CBCR_SW_ONLY_EN_BMSK                                                          0x8
#define HWIO_GCC_SDCC2_APPS_CBCR_SW_ONLY_EN_SHFT                                                            3
#define HWIO_GCC_SDCC2_APPS_CBCR_CLK_ARES_BMSK                                                            0x4
#define HWIO_GCC_SDCC2_APPS_CBCR_CLK_ARES_SHFT                                                              2
#define HWIO_GCC_SDCC2_APPS_CBCR_CLK_ENABLE_BMSK                                                          0x1
#define HWIO_GCC_SDCC2_APPS_CBCR_CLK_ENABLE_SHFT                                                            0

#define HWIO_GCC_SDCC2_AHB_CBCR_ADDR                                                               (GCC_CLK_CTL_REG_REG_BASE            + 0x1e008)
#define HWIO_GCC_SDCC2_AHB_CBCR_RMSK                                                               0x81f0000d
#define HWIO_GCC_SDCC2_AHB_CBCR_IN                    \
                in_dword(HWIO_GCC_SDCC2_AHB_CBCR_ADDR)
#define HWIO_GCC_SDCC2_AHB_CBCR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC2_AHB_CBCR_ADDR, m)
#define HWIO_GCC_SDCC2_AHB_CBCR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC2_AHB_CBCR_ADDR,v)
#define HWIO_GCC_SDCC2_AHB_CBCR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC2_AHB_CBCR_ADDR,m,v,HWIO_GCC_SDCC2_AHB_CBCR_IN)
#define HWIO_GCC_SDCC2_AHB_CBCR_CLK_OFF_BMSK                                                       0x80000000
#define HWIO_GCC_SDCC2_AHB_CBCR_CLK_OFF_SHFT                                                               31
#define HWIO_GCC_SDCC2_AHB_CBCR_IGNORE_ALL_ARES_BMSK                                                0x1000000
#define HWIO_GCC_SDCC2_AHB_CBCR_IGNORE_ALL_ARES_SHFT                                                       24
#define HWIO_GCC_SDCC2_AHB_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                              0x800000
#define HWIO_GCC_SDCC2_AHB_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                                    23
#define HWIO_GCC_SDCC2_AHB_CBCR_CLK_DIS_BMSK                                                         0x400000
#define HWIO_GCC_SDCC2_AHB_CBCR_CLK_DIS_SHFT                                                               22
#define HWIO_GCC_SDCC2_AHB_CBCR_IGNORE_PMU_CLK_DIS_BMSK                                              0x200000
#define HWIO_GCC_SDCC2_AHB_CBCR_IGNORE_PMU_CLK_DIS_SHFT                                                    21
#define HWIO_GCC_SDCC2_AHB_CBCR_IGNORE_RPMH_CLK_DIS_BMSK                                             0x100000
#define HWIO_GCC_SDCC2_AHB_CBCR_IGNORE_RPMH_CLK_DIS_SHFT                                                   20
#define HWIO_GCC_SDCC2_AHB_CBCR_SW_ONLY_EN_BMSK                                                           0x8
#define HWIO_GCC_SDCC2_AHB_CBCR_SW_ONLY_EN_SHFT                                                             3
#define HWIO_GCC_SDCC2_AHB_CBCR_CLK_ARES_BMSK                                                             0x4
#define HWIO_GCC_SDCC2_AHB_CBCR_CLK_ARES_SHFT                                                               2
#define HWIO_GCC_SDCC2_AHB_CBCR_CLK_ENABLE_BMSK                                                           0x1
#define HWIO_GCC_SDCC2_AHB_CBCR_CLK_ENABLE_SHFT                                                             0

#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_ADDR                                                          (GCC_CLK_CTL_REG_REG_BASE            + 0x1e00c)
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_RMSK                                                          0x800000f3
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_IN                    \
                in_dword(HWIO_GCC_SDCC2_APPS_CMD_RCGR_ADDR)
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC2_APPS_CMD_RCGR_ADDR, m)
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC2_APPS_CMD_RCGR_ADDR,v)
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC2_APPS_CMD_RCGR_ADDR,m,v,HWIO_GCC_SDCC2_APPS_CMD_RCGR_IN)
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_ROOT_OFF_BMSK                                                 0x80000000
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_ROOT_OFF_SHFT                                                         31
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_DIRTY_D_BMSK                                                        0x80
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_DIRTY_D_SHFT                                                           7
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_DIRTY_N_BMSK                                                        0x40
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_DIRTY_N_SHFT                                                           6
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_DIRTY_M_BMSK                                                        0x20
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_DIRTY_M_SHFT                                                           5
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_DIRTY_CFG_RCGR_BMSK                                                 0x10
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_DIRTY_CFG_RCGR_SHFT                                                    4
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_ROOT_EN_BMSK                                                         0x2
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_ROOT_EN_SHFT                                                           1
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_UPDATE_BMSK                                                          0x1
#define HWIO_GCC_SDCC2_APPS_CMD_RCGR_UPDATE_SHFT                                                            0

#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_ADDR                                                          (GCC_CLK_CTL_REG_REG_BASE            + 0x1e010)
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_RMSK                                                            0x10371f
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_IN                    \
                in_dword(HWIO_GCC_SDCC2_APPS_CFG_RCGR_ADDR)
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC2_APPS_CFG_RCGR_ADDR, m)
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC2_APPS_CFG_RCGR_ADDR,v)
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC2_APPS_CFG_RCGR_ADDR,m,v,HWIO_GCC_SDCC2_APPS_CFG_RCGR_IN)
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_HW_CLK_CONTROL_BMSK                                             0x100000
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_HW_CLK_CONTROL_SHFT                                                   20
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_MODE_BMSK                                                         0x3000
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_MODE_SHFT                                                             12
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_SRC_SEL_BMSK                                                       0x700
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_SRC_SEL_SHFT                                                           8
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_SRC_DIV_BMSK                                                        0x1f
#define HWIO_GCC_SDCC2_APPS_CFG_RCGR_SRC_DIV_SHFT                                                           0

#define HWIO_GCC_SDCC2_APPS_M_ADDR                                                                 (GCC_CLK_CTL_REG_REG_BASE            + 0x1e014)
#define HWIO_GCC_SDCC2_APPS_M_RMSK                                                                       0xff
#define HWIO_GCC_SDCC2_APPS_M_IN                    \
                in_dword(HWIO_GCC_SDCC2_APPS_M_ADDR)
#define HWIO_GCC_SDCC2_APPS_M_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC2_APPS_M_ADDR, m)
#define HWIO_GCC_SDCC2_APPS_M_OUT(v)            \
                out_dword(HWIO_GCC_SDCC2_APPS_M_ADDR,v)
#define HWIO_GCC_SDCC2_APPS_M_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC2_APPS_M_ADDR,m,v,HWIO_GCC_SDCC2_APPS_M_IN)
#define HWIO_GCC_SDCC2_APPS_M_M_BMSK                                                                     0xff
#define HWIO_GCC_SDCC2_APPS_M_M_SHFT                                                                        0

#define HWIO_GCC_SDCC2_APPS_N_ADDR                                                                 (GCC_CLK_CTL_REG_REG_BASE            + 0x1e018)
#define HWIO_GCC_SDCC2_APPS_N_RMSK                                                                       0xff
#define HWIO_GCC_SDCC2_APPS_N_IN                    \
                in_dword(HWIO_GCC_SDCC2_APPS_N_ADDR)
#define HWIO_GCC_SDCC2_APPS_N_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC2_APPS_N_ADDR, m)
#define HWIO_GCC_SDCC2_APPS_N_OUT(v)            \
                out_dword(HWIO_GCC_SDCC2_APPS_N_ADDR,v)
#define HWIO_GCC_SDCC2_APPS_N_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC2_APPS_N_ADDR,m,v,HWIO_GCC_SDCC2_APPS_N_IN)
#define HWIO_GCC_SDCC2_APPS_N_NOT_N_MINUS_M_BMSK                                                         0xff
#define HWIO_GCC_SDCC2_APPS_N_NOT_N_MINUS_M_SHFT                                                            0

#define HWIO_GCC_SDCC2_APPS_D_ADDR                                                                 (GCC_CLK_CTL_REG_REG_BASE            + 0x1e01c)
#define HWIO_GCC_SDCC2_APPS_D_RMSK                                                                       0xff
#define HWIO_GCC_SDCC2_APPS_D_IN                    \
                in_dword(HWIO_GCC_SDCC2_APPS_D_ADDR)
#define HWIO_GCC_SDCC2_APPS_D_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC2_APPS_D_ADDR, m)
#define HWIO_GCC_SDCC2_APPS_D_OUT(v)            \
                out_dword(HWIO_GCC_SDCC2_APPS_D_ADDR,v)
#define HWIO_GCC_SDCC2_APPS_D_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC2_APPS_D_ADDR,m,v,HWIO_GCC_SDCC2_APPS_D_IN)
#define HWIO_GCC_SDCC2_APPS_D_NOT_2D_BMSK                                                                0xff
#define HWIO_GCC_SDCC2_APPS_D_NOT_2D_SHFT                                                                   0

#define HWIO_GCC_SDCC1_BCR_ADDR                                                                    (GCC_CLK_CTL_REG_REG_BASE            + 0x38000)
#define HWIO_GCC_SDCC1_BCR_RMSK                                                                           0x1
#define HWIO_GCC_SDCC1_BCR_IN                    \
                in_dword(HWIO_GCC_SDCC1_BCR_ADDR)
#define HWIO_GCC_SDCC1_BCR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_BCR_ADDR, m)
#define HWIO_GCC_SDCC1_BCR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_BCR_ADDR,v)
#define HWIO_GCC_SDCC1_BCR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_BCR_ADDR,m,v,HWIO_GCC_SDCC1_BCR_IN)
#define HWIO_GCC_SDCC1_BCR_BLK_ARES_BMSK                                                                  0x1
#define HWIO_GCC_SDCC1_BCR_BLK_ARES_SHFT                                                                    0

#define HWIO_GCC_SDCC1_APPS_CBCR_ADDR                                                              (GCC_CLK_CTL_REG_REG_BASE            + 0x38004)
#define HWIO_GCC_SDCC1_APPS_CBCR_RMSK                                                              0x81e07ffd
#define HWIO_GCC_SDCC1_APPS_CBCR_IN                    \
                in_dword(HWIO_GCC_SDCC1_APPS_CBCR_ADDR)
#define HWIO_GCC_SDCC1_APPS_CBCR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_APPS_CBCR_ADDR, m)
#define HWIO_GCC_SDCC1_APPS_CBCR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_APPS_CBCR_ADDR,v)
#define HWIO_GCC_SDCC1_APPS_CBCR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_APPS_CBCR_ADDR,m,v,HWIO_GCC_SDCC1_APPS_CBCR_IN)
#define HWIO_GCC_SDCC1_APPS_CBCR_CLK_OFF_BMSK                                                      0x80000000
#define HWIO_GCC_SDCC1_APPS_CBCR_CLK_OFF_SHFT                                                              31
#define HWIO_GCC_SDCC1_APPS_CBCR_IGNORE_ALL_ARES_BMSK                                               0x1000000
#define HWIO_GCC_SDCC1_APPS_CBCR_IGNORE_ALL_ARES_SHFT                                                      24
#define HWIO_GCC_SDCC1_APPS_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                             0x800000
#define HWIO_GCC_SDCC1_APPS_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                                   23
#define HWIO_GCC_SDCC1_APPS_CBCR_CLK_DIS_BMSK                                                        0x400000
#define HWIO_GCC_SDCC1_APPS_CBCR_CLK_DIS_SHFT                                                              22
#define HWIO_GCC_SDCC1_APPS_CBCR_IGNORE_PMU_CLK_DIS_BMSK                                             0x200000
#define HWIO_GCC_SDCC1_APPS_CBCR_IGNORE_PMU_CLK_DIS_SHFT                                                   21
#define HWIO_GCC_SDCC1_APPS_CBCR_FORCE_MEM_CORE_ON_BMSK                                                0x4000
#define HWIO_GCC_SDCC1_APPS_CBCR_FORCE_MEM_CORE_ON_SHFT                                                    14
#define HWIO_GCC_SDCC1_APPS_CBCR_FORCE_MEM_PERIPH_ON_BMSK                                              0x2000
#define HWIO_GCC_SDCC1_APPS_CBCR_FORCE_MEM_PERIPH_ON_SHFT                                                  13
#define HWIO_GCC_SDCC1_APPS_CBCR_FORCE_MEM_PERIPH_OFF_BMSK                                             0x1000
#define HWIO_GCC_SDCC1_APPS_CBCR_FORCE_MEM_PERIPH_OFF_SHFT                                                 12
#define HWIO_GCC_SDCC1_APPS_CBCR_WAKEUP_BMSK                                                            0xf00
#define HWIO_GCC_SDCC1_APPS_CBCR_WAKEUP_SHFT                                                                8
#define HWIO_GCC_SDCC1_APPS_CBCR_SLEEP_BMSK                                                              0xf0
#define HWIO_GCC_SDCC1_APPS_CBCR_SLEEP_SHFT                                                                 4
#define HWIO_GCC_SDCC1_APPS_CBCR_SW_ONLY_EN_BMSK                                                          0x8
#define HWIO_GCC_SDCC1_APPS_CBCR_SW_ONLY_EN_SHFT                                                            3
#define HWIO_GCC_SDCC1_APPS_CBCR_CLK_ARES_BMSK                                                            0x4
#define HWIO_GCC_SDCC1_APPS_CBCR_CLK_ARES_SHFT                                                              2
#define HWIO_GCC_SDCC1_APPS_CBCR_CLK_ENABLE_BMSK                                                          0x1
#define HWIO_GCC_SDCC1_APPS_CBCR_CLK_ENABLE_SHFT                                                            0

#define HWIO_GCC_SDCC1_AHB_CBCR_ADDR                                                               (GCC_CLK_CTL_REG_REG_BASE            + 0x38008)
#define HWIO_GCC_SDCC1_AHB_CBCR_RMSK                                                               0x81f0000d
#define HWIO_GCC_SDCC1_AHB_CBCR_IN                    \
                in_dword(HWIO_GCC_SDCC1_AHB_CBCR_ADDR)
#define HWIO_GCC_SDCC1_AHB_CBCR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_AHB_CBCR_ADDR, m)
#define HWIO_GCC_SDCC1_AHB_CBCR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_AHB_CBCR_ADDR,v)
#define HWIO_GCC_SDCC1_AHB_CBCR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_AHB_CBCR_ADDR,m,v,HWIO_GCC_SDCC1_AHB_CBCR_IN)
#define HWIO_GCC_SDCC1_AHB_CBCR_CLK_OFF_BMSK                                                       0x80000000
#define HWIO_GCC_SDCC1_AHB_CBCR_CLK_OFF_SHFT                                                               31
#define HWIO_GCC_SDCC1_AHB_CBCR_IGNORE_ALL_ARES_BMSK                                                0x1000000
#define HWIO_GCC_SDCC1_AHB_CBCR_IGNORE_ALL_ARES_SHFT                                                       24
#define HWIO_GCC_SDCC1_AHB_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                              0x800000
#define HWIO_GCC_SDCC1_AHB_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                                    23
#define HWIO_GCC_SDCC1_AHB_CBCR_CLK_DIS_BMSK                                                         0x400000
#define HWIO_GCC_SDCC1_AHB_CBCR_CLK_DIS_SHFT                                                               22
#define HWIO_GCC_SDCC1_AHB_CBCR_IGNORE_PMU_CLK_DIS_BMSK                                              0x200000
#define HWIO_GCC_SDCC1_AHB_CBCR_IGNORE_PMU_CLK_DIS_SHFT                                                    21
#define HWIO_GCC_SDCC1_AHB_CBCR_IGNORE_RPMH_CLK_DIS_BMSK                                             0x100000
#define HWIO_GCC_SDCC1_AHB_CBCR_IGNORE_RPMH_CLK_DIS_SHFT                                                   20
#define HWIO_GCC_SDCC1_AHB_CBCR_SW_ONLY_EN_BMSK                                                           0x8
#define HWIO_GCC_SDCC1_AHB_CBCR_SW_ONLY_EN_SHFT                                                             3
#define HWIO_GCC_SDCC1_AHB_CBCR_CLK_ARES_BMSK                                                             0x4
#define HWIO_GCC_SDCC1_AHB_CBCR_CLK_ARES_SHFT                                                               2
#define HWIO_GCC_SDCC1_AHB_CBCR_CLK_ENABLE_BMSK                                                           0x1
#define HWIO_GCC_SDCC1_AHB_CBCR_CLK_ENABLE_SHFT                                                             0

#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_ADDR                                                          (GCC_CLK_CTL_REG_REG_BASE            + 0x3800c)
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_RMSK                                                          0x81e07fff
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_IN                    \
                in_dword(HWIO_GCC_SDCC1_ICE_CORE_CBCR_ADDR)
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_ICE_CORE_CBCR_ADDR, m)
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_ICE_CORE_CBCR_ADDR,v)
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_ICE_CORE_CBCR_ADDR,m,v,HWIO_GCC_SDCC1_ICE_CORE_CBCR_IN)
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_CLK_OFF_BMSK                                                  0x80000000
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_CLK_OFF_SHFT                                                          31
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_IGNORE_ALL_ARES_BMSK                                           0x1000000
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_IGNORE_ALL_ARES_SHFT                                                  24
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_IGNORE_ALL_CLK_DIS_BMSK                                         0x800000
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_IGNORE_ALL_CLK_DIS_SHFT                                               23
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_CLK_DIS_BMSK                                                    0x400000
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_CLK_DIS_SHFT                                                          22
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_IGNORE_PMU_CLK_DIS_BMSK                                         0x200000
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_IGNORE_PMU_CLK_DIS_SHFT                                               21
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_FORCE_MEM_CORE_ON_BMSK                                            0x4000
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_FORCE_MEM_CORE_ON_SHFT                                                14
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_FORCE_MEM_PERIPH_ON_BMSK                                          0x2000
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_FORCE_MEM_PERIPH_ON_SHFT                                              13
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_FORCE_MEM_PERIPH_OFF_BMSK                                         0x1000
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_FORCE_MEM_PERIPH_OFF_SHFT                                             12
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_WAKEUP_BMSK                                                        0xf00
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_WAKEUP_SHFT                                                            8
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_SLEEP_BMSK                                                          0xf0
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_SLEEP_SHFT                                                             4
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_SW_ONLY_EN_BMSK                                                      0x8
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_SW_ONLY_EN_SHFT                                                        3
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_CLK_ARES_BMSK                                                        0x4
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_CLK_ARES_SHFT                                                          2
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_HW_CTL_BMSK                                                          0x2
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_HW_CTL_SHFT                                                            1
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_CLK_ENABLE_BMSK                                                      0x1
#define HWIO_GCC_SDCC1_ICE_CORE_CBCR_CLK_ENABLE_SHFT                                                        0

#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ADDR                                                      (GCC_CLK_CTL_REG_REG_BASE            + 0x38010)
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_RMSK                                                      0x80000013
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_IN                    \
                in_dword(HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ADDR)
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ADDR, m)
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ADDR,v)
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ADDR,m,v,HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_IN)
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ROOT_OFF_BMSK                                             0x80000000
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ROOT_OFF_SHFT                                                     31
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_DIRTY_CFG_RCGR_BMSK                                             0x10
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_DIRTY_CFG_RCGR_SHFT                                                4
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ROOT_EN_BMSK                                                     0x2
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_ROOT_EN_SHFT                                                       1
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_UPDATE_BMSK                                                      0x1
#define HWIO_GCC_SDCC1_ICE_CORE_CMD_RCGR_UPDATE_SHFT                                                        0

#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_ADDR                                                      (GCC_CLK_CTL_REG_REG_BASE            + 0x38014)
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_RMSK                                                        0x11071f
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_IN                    \
                in_dword(HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_ADDR)
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_ADDR, m)
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_ADDR,v)
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_ADDR,m,v,HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_IN)
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_HW_CLK_CONTROL_BMSK                                         0x100000
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_HW_CLK_CONTROL_SHFT                                               20
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_RCGLITE_DISABLE_BMSK                                         0x10000
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_RCGLITE_DISABLE_SHFT                                              16
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_SRC_SEL_BMSK                                                   0x700
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_SRC_SEL_SHFT                                                       8
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_SRC_DIV_BMSK                                                    0x1f
#define HWIO_GCC_SDCC1_ICE_CORE_CFG_RCGR_SRC_DIV_SHFT                                                       0

#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_ADDR                                                          (GCC_CLK_CTL_REG_REG_BASE            + 0x38028)
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_RMSK                                                          0x800000f3
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_IN                    \
                in_dword(HWIO_GCC_SDCC1_APPS_CMD_RCGR_ADDR)
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_APPS_CMD_RCGR_ADDR, m)
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_APPS_CMD_RCGR_ADDR,v)
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_APPS_CMD_RCGR_ADDR,m,v,HWIO_GCC_SDCC1_APPS_CMD_RCGR_IN)
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_ROOT_OFF_BMSK                                                 0x80000000
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_ROOT_OFF_SHFT                                                         31
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_DIRTY_D_BMSK                                                        0x80
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_DIRTY_D_SHFT                                                           7
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_DIRTY_N_BMSK                                                        0x40
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_DIRTY_N_SHFT                                                           6
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_DIRTY_M_BMSK                                                        0x20
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_DIRTY_M_SHFT                                                           5
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_DIRTY_CFG_RCGR_BMSK                                                 0x10
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_DIRTY_CFG_RCGR_SHFT                                                    4
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_ROOT_EN_BMSK                                                         0x2
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_ROOT_EN_SHFT                                                           1
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_UPDATE_BMSK                                                          0x1
#define HWIO_GCC_SDCC1_APPS_CMD_RCGR_UPDATE_SHFT                                                            0

#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_ADDR                                                          (GCC_CLK_CTL_REG_REG_BASE            + 0x3802c)
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_RMSK                                                            0x10371f
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_IN                    \
                in_dword(HWIO_GCC_SDCC1_APPS_CFG_RCGR_ADDR)
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_APPS_CFG_RCGR_ADDR, m)
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_APPS_CFG_RCGR_ADDR,v)
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_APPS_CFG_RCGR_ADDR,m,v,HWIO_GCC_SDCC1_APPS_CFG_RCGR_IN)
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_HW_CLK_CONTROL_BMSK                                             0x100000
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_HW_CLK_CONTROL_SHFT                                                   20
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_MODE_BMSK                                                         0x3000
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_MODE_SHFT                                                             12
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_SRC_SEL_BMSK                                                       0x700
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_SRC_SEL_SHFT                                                           8
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_SRC_DIV_BMSK                                                        0x1f
#define HWIO_GCC_SDCC1_APPS_CFG_RCGR_SRC_DIV_SHFT                                                           0

#define HWIO_GCC_SDCC1_APPS_M_ADDR                                                                 (GCC_CLK_CTL_REG_REG_BASE            + 0x38030)
#define HWIO_GCC_SDCC1_APPS_M_RMSK                                                                       0xff
#define HWIO_GCC_SDCC1_APPS_M_IN                    \
                in_dword(HWIO_GCC_SDCC1_APPS_M_ADDR)
#define HWIO_GCC_SDCC1_APPS_M_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_APPS_M_ADDR, m)
#define HWIO_GCC_SDCC1_APPS_M_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_APPS_M_ADDR,v)
#define HWIO_GCC_SDCC1_APPS_M_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_APPS_M_ADDR,m,v,HWIO_GCC_SDCC1_APPS_M_IN)
#define HWIO_GCC_SDCC1_APPS_M_M_BMSK                                                                     0xff
#define HWIO_GCC_SDCC1_APPS_M_M_SHFT                                                                        0

#define HWIO_GCC_SDCC1_APPS_N_ADDR                                                                 (GCC_CLK_CTL_REG_REG_BASE            + 0x38034)
#define HWIO_GCC_SDCC1_APPS_N_RMSK                                                                       0xff
#define HWIO_GCC_SDCC1_APPS_N_IN                    \
                in_dword(HWIO_GCC_SDCC1_APPS_N_ADDR)
#define HWIO_GCC_SDCC1_APPS_N_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_APPS_N_ADDR, m)
#define HWIO_GCC_SDCC1_APPS_N_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_APPS_N_ADDR,v)
#define HWIO_GCC_SDCC1_APPS_N_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_APPS_N_ADDR,m,v,HWIO_GCC_SDCC1_APPS_N_IN)
#define HWIO_GCC_SDCC1_APPS_N_NOT_N_MINUS_M_BMSK                                                         0xff
#define HWIO_GCC_SDCC1_APPS_N_NOT_N_MINUS_M_SHFT                                                            0

#define HWIO_GCC_SDCC1_APPS_D_ADDR                                                                 (GCC_CLK_CTL_REG_REG_BASE            + 0x38038)
#define HWIO_GCC_SDCC1_APPS_D_RMSK                                                                       0xff
#define HWIO_GCC_SDCC1_APPS_D_IN                    \
                in_dword(HWIO_GCC_SDCC1_APPS_D_ADDR)
#define HWIO_GCC_SDCC1_APPS_D_INM(m)            \
                in_dword_masked(HWIO_GCC_SDCC1_APPS_D_ADDR, m)
#define HWIO_GCC_SDCC1_APPS_D_OUT(v)            \
                out_dword(HWIO_GCC_SDCC1_APPS_D_ADDR,v)
#define HWIO_GCC_SDCC1_APPS_D_OUTM(m,v) \
                out_dword_masked_ns(HWIO_GCC_SDCC1_APPS_D_ADDR,m,v,HWIO_GCC_SDCC1_APPS_D_IN)
#define HWIO_GCC_SDCC1_APPS_D_NOT_2D_BMSK                                                                0xff
#define HWIO_GCC_SDCC1_APPS_D_NOT_2D_SHFT                                                                   0

#endif /* __HWIO_GCC_SDCC_H__ */

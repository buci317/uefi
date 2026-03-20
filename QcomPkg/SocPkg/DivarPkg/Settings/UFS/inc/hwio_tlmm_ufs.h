#ifndef __HWIO_TLMM_UFS_H__
#define __HWIO_TLMM_UFS_H__
/*
===========================================================================
*/
/**
    @file hwio_tlmm_ufs.h
    @brief Auto-generated HWIO interface include file.

    Reference chip release:
        SM6225 (Divar) [divar_v1.0_p3q2r35_F02]
 
    This file contains HWIO register definitions for the following modules:
        TLMM_WEST


    Generation parameters: 
    { 'filename': 'hwio_tlmm_ufs.h',
      'module-filter-exclude': {},
      'module-filter-include': {},
      'modules': ['TLMM_WEST'],
      'rmsk-input': True}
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

    $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Settings/UFS/inc/hwio_tlmm_ufs.h#2 $
    $DateTime: 2021/04/02 08:08:01 $
    $Author: pwbldsvc $

    ===========================================================================
*/

/*----------------------------------------------------------------------------
 * MODULE: TLMM_WEST
 *--------------------------------------------------------------------------*/

#define TLMM_WEST_REG_BASE                                                 (TLMM_BASE            + 0x00100000)
#define TLMM_WEST_REG_BASE_SIZE                                            0x300000
#define TLMM_WEST_REG_BASE_USED                                            0x82004

#define HWIO_TLMM_GPIO_CFG0_ADDR                                           (TLMM_WEST_REG_BASE            + 0x0)
#define HWIO_TLMM_GPIO_CFG0_RMSK                                               0x1fff
#define HWIO_TLMM_GPIO_CFG0_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG0_ADDR, HWIO_TLMM_GPIO_CFG0_RMSK)
#define HWIO_TLMM_GPIO_CFG0_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG0_ADDR, m)
#define HWIO_TLMM_GPIO_CFG0_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG0_ADDR,v)
#define HWIO_TLMM_GPIO_CFG0_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG0_ADDR,m,v,HWIO_TLMM_GPIO_CFG0_IN)
#define HWIO_TLMM_GPIO_CFG0_EGPIO_ENABLE_BMSK                                  0x1000
#define HWIO_TLMM_GPIO_CFG0_EGPIO_ENABLE_SHFT                                      12
#define HWIO_TLMM_GPIO_CFG0_EGPIO_PRESENT_BMSK                                  0x800
#define HWIO_TLMM_GPIO_CFG0_EGPIO_PRESENT_SHFT                                     11
#define HWIO_TLMM_GPIO_CFG0_GPIO_HIHYS_EN_BMSK                                  0x400
#define HWIO_TLMM_GPIO_CFG0_GPIO_HIHYS_EN_SHFT                                     10
#define HWIO_TLMM_GPIO_CFG0_GPIO_OE_BMSK                                        0x200
#define HWIO_TLMM_GPIO_CFG0_GPIO_OE_SHFT                                            9
#define HWIO_TLMM_GPIO_CFG0_DRV_STRENGTH_BMSK                                   0x1c0
#define HWIO_TLMM_GPIO_CFG0_DRV_STRENGTH_SHFT                                       6
#define HWIO_TLMM_GPIO_CFG0_FUNC_SEL_BMSK                                        0x3c
#define HWIO_TLMM_GPIO_CFG0_FUNC_SEL_SHFT                                           2
#define HWIO_TLMM_GPIO_CFG0_GPIO_PULL_BMSK                                        0x3
#define HWIO_TLMM_GPIO_CFG0_GPIO_PULL_SHFT                                          0

#define HWIO_TLMM_GPIO_IN_OUT0_ADDR                                        (TLMM_WEST_REG_BASE            + 0x4)
#define HWIO_TLMM_GPIO_IN_OUT0_RMSK                                               0x3
#define HWIO_TLMM_GPIO_IN_OUT0_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT0_ADDR, HWIO_TLMM_GPIO_IN_OUT0_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT0_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT0_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT0_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT0_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT0_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT0_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT0_IN)
#define HWIO_TLMM_GPIO_IN_OUT0_GPIO_OUT_BMSK                                      0x2
#define HWIO_TLMM_GPIO_IN_OUT0_GPIO_OUT_SHFT                                        1
#define HWIO_TLMM_GPIO_IN_OUT0_GPIO_IN_BMSK                                       0x1
#define HWIO_TLMM_GPIO_IN_OUT0_GPIO_IN_SHFT                                         0

#define HWIO_TLMM_GPIO_INTR_CFG0_ADDR                                      (TLMM_WEST_REG_BASE            + 0x8)
#define HWIO_TLMM_GPIO_INTR_CFG0_RMSK                                           0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG0_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG0_ADDR, HWIO_TLMM_GPIO_INTR_CFG0_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG0_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG0_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG0_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG0_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG0_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG0_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG0_IN)
#define HWIO_TLMM_GPIO_INTR_CFG0_DIR_CONN_EN_BMSK                               0x100
#define HWIO_TLMM_GPIO_INTR_CFG0_DIR_CONN_EN_SHFT                                   8
#define HWIO_TLMM_GPIO_INTR_CFG0_TARGET_PROC_BMSK                                0xe0
#define HWIO_TLMM_GPIO_INTR_CFG0_TARGET_PROC_SHFT                                   5
#define HWIO_TLMM_GPIO_INTR_CFG0_INTR_RAW_STATUS_EN_BMSK                         0x10
#define HWIO_TLMM_GPIO_INTR_CFG0_INTR_RAW_STATUS_EN_SHFT                            4
#define HWIO_TLMM_GPIO_INTR_CFG0_INTR_DECT_CTL_BMSK                               0xc
#define HWIO_TLMM_GPIO_INTR_CFG0_INTR_DECT_CTL_SHFT                                 2
#define HWIO_TLMM_GPIO_INTR_CFG0_INTR_POL_CTL_BMSK                                0x2
#define HWIO_TLMM_GPIO_INTR_CFG0_INTR_POL_CTL_SHFT                                  1
#define HWIO_TLMM_GPIO_INTR_CFG0_INTR_ENABLE_BMSK                                 0x1
#define HWIO_TLMM_GPIO_INTR_CFG0_INTR_ENABLE_SHFT                                   0

#define HWIO_TLMM_GPIO_INTR_STATUS0_ADDR                                   (TLMM_WEST_REG_BASE            + 0xc)
#define HWIO_TLMM_GPIO_INTR_STATUS0_RMSK                                          0x1
#define HWIO_TLMM_GPIO_INTR_STATUS0_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS0_ADDR, HWIO_TLMM_GPIO_INTR_STATUS0_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS0_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS0_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS0_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS0_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS0_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS0_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS0_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS0_INTR_STATUS_BMSK                              0x1
#define HWIO_TLMM_GPIO_INTR_STATUS0_INTR_STATUS_SHFT                                0

#define HWIO_TLMM_GPIO_ID_STATUS0_ADDR                                     (TLMM_WEST_REG_BASE            + 0x10)
#define HWIO_TLMM_GPIO_ID_STATUS0_RMSK                                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS0_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS0_ADDR, HWIO_TLMM_GPIO_ID_STATUS0_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS0_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS0_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS0_GPIO_ID_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_ID_STATUS0_GPIO_ID_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_LP_CFG0_ADDR                                        (TLMM_WEST_REG_BASE            + 0x14)
#define HWIO_TLMM_GPIO_LP_CFG0_RMSK                                            0x3fff
#define HWIO_TLMM_GPIO_LP_CFG0_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG0_ADDR, HWIO_TLMM_GPIO_LP_CFG0_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG0_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG0_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG0_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG0_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG0_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG0_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG0_IN)
#define HWIO_TLMM_GPIO_LP_CFG0_GPIO_VALID_BMSK                                 0x2000
#define HWIO_TLMM_GPIO_LP_CFG0_GPIO_VALID_SHFT                                     13
#define HWIO_TLMM_GPIO_LP_CFG0_EGPIO_ENABLE_BMSK                               0x1000
#define HWIO_TLMM_GPIO_LP_CFG0_EGPIO_ENABLE_SHFT                                   12
#define HWIO_TLMM_GPIO_LP_CFG0_EGPIO_PRESENT_BMSK                               0x800
#define HWIO_TLMM_GPIO_LP_CFG0_EGPIO_PRESENT_SHFT                                  11
#define HWIO_TLMM_GPIO_LP_CFG0_GPIO_OUT_BMSK                                    0x400
#define HWIO_TLMM_GPIO_LP_CFG0_GPIO_OUT_SHFT                                       10
#define HWIO_TLMM_GPIO_LP_CFG0_GPIO_OE_BMSK                                     0x200
#define HWIO_TLMM_GPIO_LP_CFG0_GPIO_OE_SHFT                                         9
#define HWIO_TLMM_GPIO_LP_CFG0_DRV_STRENGTH_BMSK                                0x1c0
#define HWIO_TLMM_GPIO_LP_CFG0_DRV_STRENGTH_SHFT                                    6
#define HWIO_TLMM_GPIO_LP_CFG0_FUNC_SEL_BMSK                                     0x3c
#define HWIO_TLMM_GPIO_LP_CFG0_FUNC_SEL_SHFT                                        2
#define HWIO_TLMM_GPIO_LP_CFG0_GPIO_PULL_BMSK                                     0x3
#define HWIO_TLMM_GPIO_LP_CFG0_GPIO_PULL_SHFT                                       0

#define HWIO_TLMM_GPIO_CFG1_ADDR                                           (TLMM_WEST_REG_BASE            + 0x1000)
#define HWIO_TLMM_GPIO_CFG1_RMSK                                               0x1fff
#define HWIO_TLMM_GPIO_CFG1_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG1_ADDR, HWIO_TLMM_GPIO_CFG1_RMSK)
#define HWIO_TLMM_GPIO_CFG1_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG1_ADDR, m)
#define HWIO_TLMM_GPIO_CFG1_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG1_ADDR,v)
#define HWIO_TLMM_GPIO_CFG1_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG1_ADDR,m,v,HWIO_TLMM_GPIO_CFG1_IN)
#define HWIO_TLMM_GPIO_CFG1_EGPIO_ENABLE_BMSK                                  0x1000
#define HWIO_TLMM_GPIO_CFG1_EGPIO_ENABLE_SHFT                                      12
#define HWIO_TLMM_GPIO_CFG1_EGPIO_PRESENT_BMSK                                  0x800
#define HWIO_TLMM_GPIO_CFG1_EGPIO_PRESENT_SHFT                                     11
#define HWIO_TLMM_GPIO_CFG1_GPIO_HIHYS_EN_BMSK                                  0x400
#define HWIO_TLMM_GPIO_CFG1_GPIO_HIHYS_EN_SHFT                                     10
#define HWIO_TLMM_GPIO_CFG1_GPIO_OE_BMSK                                        0x200
#define HWIO_TLMM_GPIO_CFG1_GPIO_OE_SHFT                                            9
#define HWIO_TLMM_GPIO_CFG1_DRV_STRENGTH_BMSK                                   0x1c0
#define HWIO_TLMM_GPIO_CFG1_DRV_STRENGTH_SHFT                                       6
#define HWIO_TLMM_GPIO_CFG1_FUNC_SEL_BMSK                                        0x3c
#define HWIO_TLMM_GPIO_CFG1_FUNC_SEL_SHFT                                           2
#define HWIO_TLMM_GPIO_CFG1_GPIO_PULL_BMSK                                        0x3
#define HWIO_TLMM_GPIO_CFG1_GPIO_PULL_SHFT                                          0

#define HWIO_TLMM_GPIO_IN_OUT1_ADDR                                        (TLMM_WEST_REG_BASE            + 0x1004)
#define HWIO_TLMM_GPIO_IN_OUT1_RMSK                                               0x3
#define HWIO_TLMM_GPIO_IN_OUT1_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT1_ADDR, HWIO_TLMM_GPIO_IN_OUT1_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT1_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT1_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT1_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT1_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT1_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT1_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT1_IN)
#define HWIO_TLMM_GPIO_IN_OUT1_GPIO_OUT_BMSK                                      0x2
#define HWIO_TLMM_GPIO_IN_OUT1_GPIO_OUT_SHFT                                        1
#define HWIO_TLMM_GPIO_IN_OUT1_GPIO_IN_BMSK                                       0x1
#define HWIO_TLMM_GPIO_IN_OUT1_GPIO_IN_SHFT                                         0

#define HWIO_TLMM_GPIO_INTR_CFG1_ADDR                                      (TLMM_WEST_REG_BASE            + 0x1008)
#define HWIO_TLMM_GPIO_INTR_CFG1_RMSK                                           0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG1_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG1_ADDR, HWIO_TLMM_GPIO_INTR_CFG1_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG1_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG1_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG1_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG1_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG1_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG1_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG1_IN)
#define HWIO_TLMM_GPIO_INTR_CFG1_DIR_CONN_EN_BMSK                               0x100
#define HWIO_TLMM_GPIO_INTR_CFG1_DIR_CONN_EN_SHFT                                   8
#define HWIO_TLMM_GPIO_INTR_CFG1_TARGET_PROC_BMSK                                0xe0
#define HWIO_TLMM_GPIO_INTR_CFG1_TARGET_PROC_SHFT                                   5
#define HWIO_TLMM_GPIO_INTR_CFG1_INTR_RAW_STATUS_EN_BMSK                         0x10
#define HWIO_TLMM_GPIO_INTR_CFG1_INTR_RAW_STATUS_EN_SHFT                            4
#define HWIO_TLMM_GPIO_INTR_CFG1_INTR_DECT_CTL_BMSK                               0xc
#define HWIO_TLMM_GPIO_INTR_CFG1_INTR_DECT_CTL_SHFT                                 2
#define HWIO_TLMM_GPIO_INTR_CFG1_INTR_POL_CTL_BMSK                                0x2
#define HWIO_TLMM_GPIO_INTR_CFG1_INTR_POL_CTL_SHFT                                  1
#define HWIO_TLMM_GPIO_INTR_CFG1_INTR_ENABLE_BMSK                                 0x1
#define HWIO_TLMM_GPIO_INTR_CFG1_INTR_ENABLE_SHFT                                   0

#define HWIO_TLMM_GPIO_INTR_STATUS1_ADDR                                   (TLMM_WEST_REG_BASE            + 0x100c)
#define HWIO_TLMM_GPIO_INTR_STATUS1_RMSK                                          0x1
#define HWIO_TLMM_GPIO_INTR_STATUS1_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS1_ADDR, HWIO_TLMM_GPIO_INTR_STATUS1_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS1_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS1_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS1_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS1_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS1_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS1_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS1_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS1_INTR_STATUS_BMSK                              0x1
#define HWIO_TLMM_GPIO_INTR_STATUS1_INTR_STATUS_SHFT                                0

#define HWIO_TLMM_GPIO_ID_STATUS1_ADDR                                     (TLMM_WEST_REG_BASE            + 0x1010)
#define HWIO_TLMM_GPIO_ID_STATUS1_RMSK                                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS1_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS1_ADDR, HWIO_TLMM_GPIO_ID_STATUS1_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS1_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS1_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS1_GPIO_ID_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_ID_STATUS1_GPIO_ID_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_LP_CFG1_ADDR                                        (TLMM_WEST_REG_BASE            + 0x1014)
#define HWIO_TLMM_GPIO_LP_CFG1_RMSK                                            0x3fff
#define HWIO_TLMM_GPIO_LP_CFG1_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG1_ADDR, HWIO_TLMM_GPIO_LP_CFG1_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG1_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG1_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG1_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG1_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG1_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG1_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG1_IN)
#define HWIO_TLMM_GPIO_LP_CFG1_GPIO_VALID_BMSK                                 0x2000
#define HWIO_TLMM_GPIO_LP_CFG1_GPIO_VALID_SHFT                                     13
#define HWIO_TLMM_GPIO_LP_CFG1_EGPIO_ENABLE_BMSK                               0x1000
#define HWIO_TLMM_GPIO_LP_CFG1_EGPIO_ENABLE_SHFT                                   12
#define HWIO_TLMM_GPIO_LP_CFG1_EGPIO_PRESENT_BMSK                               0x800
#define HWIO_TLMM_GPIO_LP_CFG1_EGPIO_PRESENT_SHFT                                  11
#define HWIO_TLMM_GPIO_LP_CFG1_GPIO_OUT_BMSK                                    0x400
#define HWIO_TLMM_GPIO_LP_CFG1_GPIO_OUT_SHFT                                       10
#define HWIO_TLMM_GPIO_LP_CFG1_GPIO_OE_BMSK                                     0x200
#define HWIO_TLMM_GPIO_LP_CFG1_GPIO_OE_SHFT                                         9
#define HWIO_TLMM_GPIO_LP_CFG1_DRV_STRENGTH_BMSK                                0x1c0
#define HWIO_TLMM_GPIO_LP_CFG1_DRV_STRENGTH_SHFT                                    6
#define HWIO_TLMM_GPIO_LP_CFG1_FUNC_SEL_BMSK                                     0x3c
#define HWIO_TLMM_GPIO_LP_CFG1_FUNC_SEL_SHFT                                        2
#define HWIO_TLMM_GPIO_LP_CFG1_GPIO_PULL_BMSK                                     0x3
#define HWIO_TLMM_GPIO_LP_CFG1_GPIO_PULL_SHFT                                       0

#define HWIO_TLMM_GPIO_CFG2_ADDR                                           (TLMM_WEST_REG_BASE            + 0x2000)
#define HWIO_TLMM_GPIO_CFG2_RMSK                                               0x1fff
#define HWIO_TLMM_GPIO_CFG2_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG2_ADDR, HWIO_TLMM_GPIO_CFG2_RMSK)
#define HWIO_TLMM_GPIO_CFG2_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG2_ADDR, m)
#define HWIO_TLMM_GPIO_CFG2_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG2_ADDR,v)
#define HWIO_TLMM_GPIO_CFG2_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG2_ADDR,m,v,HWIO_TLMM_GPIO_CFG2_IN)
#define HWIO_TLMM_GPIO_CFG2_EGPIO_ENABLE_BMSK                                  0x1000
#define HWIO_TLMM_GPIO_CFG2_EGPIO_ENABLE_SHFT                                      12
#define HWIO_TLMM_GPIO_CFG2_EGPIO_PRESENT_BMSK                                  0x800
#define HWIO_TLMM_GPIO_CFG2_EGPIO_PRESENT_SHFT                                     11
#define HWIO_TLMM_GPIO_CFG2_GPIO_HIHYS_EN_BMSK                                  0x400
#define HWIO_TLMM_GPIO_CFG2_GPIO_HIHYS_EN_SHFT                                     10
#define HWIO_TLMM_GPIO_CFG2_GPIO_OE_BMSK                                        0x200
#define HWIO_TLMM_GPIO_CFG2_GPIO_OE_SHFT                                            9
#define HWIO_TLMM_GPIO_CFG2_DRV_STRENGTH_BMSK                                   0x1c0
#define HWIO_TLMM_GPIO_CFG2_DRV_STRENGTH_SHFT                                       6
#define HWIO_TLMM_GPIO_CFG2_FUNC_SEL_BMSK                                        0x3c
#define HWIO_TLMM_GPIO_CFG2_FUNC_SEL_SHFT                                           2
#define HWIO_TLMM_GPIO_CFG2_GPIO_PULL_BMSK                                        0x3
#define HWIO_TLMM_GPIO_CFG2_GPIO_PULL_SHFT                                          0

#define HWIO_TLMM_GPIO_IN_OUT2_ADDR                                        (TLMM_WEST_REG_BASE            + 0x2004)
#define HWIO_TLMM_GPIO_IN_OUT2_RMSK                                               0x3
#define HWIO_TLMM_GPIO_IN_OUT2_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT2_ADDR, HWIO_TLMM_GPIO_IN_OUT2_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT2_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT2_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT2_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT2_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT2_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT2_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT2_IN)
#define HWIO_TLMM_GPIO_IN_OUT2_GPIO_OUT_BMSK                                      0x2
#define HWIO_TLMM_GPIO_IN_OUT2_GPIO_OUT_SHFT                                        1
#define HWIO_TLMM_GPIO_IN_OUT2_GPIO_IN_BMSK                                       0x1
#define HWIO_TLMM_GPIO_IN_OUT2_GPIO_IN_SHFT                                         0

#define HWIO_TLMM_GPIO_INTR_CFG2_ADDR                                      (TLMM_WEST_REG_BASE            + 0x2008)
#define HWIO_TLMM_GPIO_INTR_CFG2_RMSK                                           0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG2_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG2_ADDR, HWIO_TLMM_GPIO_INTR_CFG2_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG2_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG2_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG2_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG2_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG2_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG2_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG2_IN)
#define HWIO_TLMM_GPIO_INTR_CFG2_DIR_CONN_EN_BMSK                               0x100
#define HWIO_TLMM_GPIO_INTR_CFG2_DIR_CONN_EN_SHFT                                   8
#define HWIO_TLMM_GPIO_INTR_CFG2_TARGET_PROC_BMSK                                0xe0
#define HWIO_TLMM_GPIO_INTR_CFG2_TARGET_PROC_SHFT                                   5
#define HWIO_TLMM_GPIO_INTR_CFG2_INTR_RAW_STATUS_EN_BMSK                         0x10
#define HWIO_TLMM_GPIO_INTR_CFG2_INTR_RAW_STATUS_EN_SHFT                            4
#define HWIO_TLMM_GPIO_INTR_CFG2_INTR_DECT_CTL_BMSK                               0xc
#define HWIO_TLMM_GPIO_INTR_CFG2_INTR_DECT_CTL_SHFT                                 2
#define HWIO_TLMM_GPIO_INTR_CFG2_INTR_POL_CTL_BMSK                                0x2
#define HWIO_TLMM_GPIO_INTR_CFG2_INTR_POL_CTL_SHFT                                  1
#define HWIO_TLMM_GPIO_INTR_CFG2_INTR_ENABLE_BMSK                                 0x1
#define HWIO_TLMM_GPIO_INTR_CFG2_INTR_ENABLE_SHFT                                   0

#define HWIO_TLMM_GPIO_INTR_STATUS2_ADDR                                   (TLMM_WEST_REG_BASE            + 0x200c)
#define HWIO_TLMM_GPIO_INTR_STATUS2_RMSK                                          0x1
#define HWIO_TLMM_GPIO_INTR_STATUS2_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS2_ADDR, HWIO_TLMM_GPIO_INTR_STATUS2_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS2_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS2_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS2_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS2_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS2_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS2_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS2_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS2_INTR_STATUS_BMSK                              0x1
#define HWIO_TLMM_GPIO_INTR_STATUS2_INTR_STATUS_SHFT                                0

#define HWIO_TLMM_GPIO_ID_STATUS2_ADDR                                     (TLMM_WEST_REG_BASE            + 0x2010)
#define HWIO_TLMM_GPIO_ID_STATUS2_RMSK                                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS2_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS2_ADDR, HWIO_TLMM_GPIO_ID_STATUS2_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS2_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS2_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS2_GPIO_ID_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_ID_STATUS2_GPIO_ID_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_LP_CFG2_ADDR                                        (TLMM_WEST_REG_BASE            + 0x2014)
#define HWIO_TLMM_GPIO_LP_CFG2_RMSK                                            0x3fff
#define HWIO_TLMM_GPIO_LP_CFG2_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG2_ADDR, HWIO_TLMM_GPIO_LP_CFG2_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG2_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG2_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG2_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG2_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG2_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG2_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG2_IN)
#define HWIO_TLMM_GPIO_LP_CFG2_GPIO_VALID_BMSK                                 0x2000
#define HWIO_TLMM_GPIO_LP_CFG2_GPIO_VALID_SHFT                                     13
#define HWIO_TLMM_GPIO_LP_CFG2_EGPIO_ENABLE_BMSK                               0x1000
#define HWIO_TLMM_GPIO_LP_CFG2_EGPIO_ENABLE_SHFT                                   12
#define HWIO_TLMM_GPIO_LP_CFG2_EGPIO_PRESENT_BMSK                               0x800
#define HWIO_TLMM_GPIO_LP_CFG2_EGPIO_PRESENT_SHFT                                  11
#define HWIO_TLMM_GPIO_LP_CFG2_GPIO_OUT_BMSK                                    0x400
#define HWIO_TLMM_GPIO_LP_CFG2_GPIO_OUT_SHFT                                       10
#define HWIO_TLMM_GPIO_LP_CFG2_GPIO_OE_BMSK                                     0x200
#define HWIO_TLMM_GPIO_LP_CFG2_GPIO_OE_SHFT                                         9
#define HWIO_TLMM_GPIO_LP_CFG2_DRV_STRENGTH_BMSK                                0x1c0
#define HWIO_TLMM_GPIO_LP_CFG2_DRV_STRENGTH_SHFT                                    6
#define HWIO_TLMM_GPIO_LP_CFG2_FUNC_SEL_BMSK                                     0x3c
#define HWIO_TLMM_GPIO_LP_CFG2_FUNC_SEL_SHFT                                        2
#define HWIO_TLMM_GPIO_LP_CFG2_GPIO_PULL_BMSK                                     0x3
#define HWIO_TLMM_GPIO_LP_CFG2_GPIO_PULL_SHFT                                       0

#define HWIO_TLMM_GPIO_CFG3_ADDR                                           (TLMM_WEST_REG_BASE            + 0x3000)
#define HWIO_TLMM_GPIO_CFG3_RMSK                                               0x1fff
#define HWIO_TLMM_GPIO_CFG3_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG3_ADDR, HWIO_TLMM_GPIO_CFG3_RMSK)
#define HWIO_TLMM_GPIO_CFG3_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG3_ADDR, m)
#define HWIO_TLMM_GPIO_CFG3_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG3_ADDR,v)
#define HWIO_TLMM_GPIO_CFG3_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG3_ADDR,m,v,HWIO_TLMM_GPIO_CFG3_IN)
#define HWIO_TLMM_GPIO_CFG3_EGPIO_ENABLE_BMSK                                  0x1000
#define HWIO_TLMM_GPIO_CFG3_EGPIO_ENABLE_SHFT                                      12
#define HWIO_TLMM_GPIO_CFG3_EGPIO_PRESENT_BMSK                                  0x800
#define HWIO_TLMM_GPIO_CFG3_EGPIO_PRESENT_SHFT                                     11
#define HWIO_TLMM_GPIO_CFG3_GPIO_HIHYS_EN_BMSK                                  0x400
#define HWIO_TLMM_GPIO_CFG3_GPIO_HIHYS_EN_SHFT                                     10
#define HWIO_TLMM_GPIO_CFG3_GPIO_OE_BMSK                                        0x200
#define HWIO_TLMM_GPIO_CFG3_GPIO_OE_SHFT                                            9
#define HWIO_TLMM_GPIO_CFG3_DRV_STRENGTH_BMSK                                   0x1c0
#define HWIO_TLMM_GPIO_CFG3_DRV_STRENGTH_SHFT                                       6
#define HWIO_TLMM_GPIO_CFG3_FUNC_SEL_BMSK                                        0x3c
#define HWIO_TLMM_GPIO_CFG3_FUNC_SEL_SHFT                                           2
#define HWIO_TLMM_GPIO_CFG3_GPIO_PULL_BMSK                                        0x3
#define HWIO_TLMM_GPIO_CFG3_GPIO_PULL_SHFT                                          0

#define HWIO_TLMM_GPIO_IN_OUT3_ADDR                                        (TLMM_WEST_REG_BASE            + 0x3004)
#define HWIO_TLMM_GPIO_IN_OUT3_RMSK                                               0x3
#define HWIO_TLMM_GPIO_IN_OUT3_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT3_ADDR, HWIO_TLMM_GPIO_IN_OUT3_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT3_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT3_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT3_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT3_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT3_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT3_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT3_IN)
#define HWIO_TLMM_GPIO_IN_OUT3_GPIO_OUT_BMSK                                      0x2
#define HWIO_TLMM_GPIO_IN_OUT3_GPIO_OUT_SHFT                                        1
#define HWIO_TLMM_GPIO_IN_OUT3_GPIO_IN_BMSK                                       0x1
#define HWIO_TLMM_GPIO_IN_OUT3_GPIO_IN_SHFT                                         0

#define HWIO_TLMM_GPIO_INTR_CFG3_ADDR                                      (TLMM_WEST_REG_BASE            + 0x3008)
#define HWIO_TLMM_GPIO_INTR_CFG3_RMSK                                           0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG3_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG3_ADDR, HWIO_TLMM_GPIO_INTR_CFG3_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG3_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG3_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG3_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG3_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG3_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG3_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG3_IN)
#define HWIO_TLMM_GPIO_INTR_CFG3_DIR_CONN_EN_BMSK                               0x100
#define HWIO_TLMM_GPIO_INTR_CFG3_DIR_CONN_EN_SHFT                                   8
#define HWIO_TLMM_GPIO_INTR_CFG3_TARGET_PROC_BMSK                                0xe0
#define HWIO_TLMM_GPIO_INTR_CFG3_TARGET_PROC_SHFT                                   5
#define HWIO_TLMM_GPIO_INTR_CFG3_INTR_RAW_STATUS_EN_BMSK                         0x10
#define HWIO_TLMM_GPIO_INTR_CFG3_INTR_RAW_STATUS_EN_SHFT                            4
#define HWIO_TLMM_GPIO_INTR_CFG3_INTR_DECT_CTL_BMSK                               0xc
#define HWIO_TLMM_GPIO_INTR_CFG3_INTR_DECT_CTL_SHFT                                 2
#define HWIO_TLMM_GPIO_INTR_CFG3_INTR_POL_CTL_BMSK                                0x2
#define HWIO_TLMM_GPIO_INTR_CFG3_INTR_POL_CTL_SHFT                                  1
#define HWIO_TLMM_GPIO_INTR_CFG3_INTR_ENABLE_BMSK                                 0x1
#define HWIO_TLMM_GPIO_INTR_CFG3_INTR_ENABLE_SHFT                                   0

#define HWIO_TLMM_GPIO_INTR_STATUS3_ADDR                                   (TLMM_WEST_REG_BASE            + 0x300c)
#define HWIO_TLMM_GPIO_INTR_STATUS3_RMSK                                          0x1
#define HWIO_TLMM_GPIO_INTR_STATUS3_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS3_ADDR, HWIO_TLMM_GPIO_INTR_STATUS3_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS3_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS3_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS3_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS3_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS3_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS3_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS3_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS3_INTR_STATUS_BMSK                              0x1
#define HWIO_TLMM_GPIO_INTR_STATUS3_INTR_STATUS_SHFT                                0

#define HWIO_TLMM_GPIO_ID_STATUS3_ADDR                                     (TLMM_WEST_REG_BASE            + 0x3010)
#define HWIO_TLMM_GPIO_ID_STATUS3_RMSK                                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS3_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS3_ADDR, HWIO_TLMM_GPIO_ID_STATUS3_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS3_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS3_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS3_GPIO_ID_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_ID_STATUS3_GPIO_ID_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_LP_CFG3_ADDR                                        (TLMM_WEST_REG_BASE            + 0x3014)
#define HWIO_TLMM_GPIO_LP_CFG3_RMSK                                            0x3fff
#define HWIO_TLMM_GPIO_LP_CFG3_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG3_ADDR, HWIO_TLMM_GPIO_LP_CFG3_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG3_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG3_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG3_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG3_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG3_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG3_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG3_IN)
#define HWIO_TLMM_GPIO_LP_CFG3_GPIO_VALID_BMSK                                 0x2000
#define HWIO_TLMM_GPIO_LP_CFG3_GPIO_VALID_SHFT                                     13
#define HWIO_TLMM_GPIO_LP_CFG3_EGPIO_ENABLE_BMSK                               0x1000
#define HWIO_TLMM_GPIO_LP_CFG3_EGPIO_ENABLE_SHFT                                   12
#define HWIO_TLMM_GPIO_LP_CFG3_EGPIO_PRESENT_BMSK                               0x800
#define HWIO_TLMM_GPIO_LP_CFG3_EGPIO_PRESENT_SHFT                                  11
#define HWIO_TLMM_GPIO_LP_CFG3_GPIO_OUT_BMSK                                    0x400
#define HWIO_TLMM_GPIO_LP_CFG3_GPIO_OUT_SHFT                                       10
#define HWIO_TLMM_GPIO_LP_CFG3_GPIO_OE_BMSK                                     0x200
#define HWIO_TLMM_GPIO_LP_CFG3_GPIO_OE_SHFT                                         9
#define HWIO_TLMM_GPIO_LP_CFG3_DRV_STRENGTH_BMSK                                0x1c0
#define HWIO_TLMM_GPIO_LP_CFG3_DRV_STRENGTH_SHFT                                    6
#define HWIO_TLMM_GPIO_LP_CFG3_FUNC_SEL_BMSK                                     0x3c
#define HWIO_TLMM_GPIO_LP_CFG3_FUNC_SEL_SHFT                                        2
#define HWIO_TLMM_GPIO_LP_CFG3_GPIO_PULL_BMSK                                     0x3
#define HWIO_TLMM_GPIO_LP_CFG3_GPIO_PULL_SHFT                                       0

#define HWIO_TLMM_GPIO_CFG4_ADDR                                           (TLMM_WEST_REG_BASE            + 0x4000)
#define HWIO_TLMM_GPIO_CFG4_RMSK                                               0x1fff
#define HWIO_TLMM_GPIO_CFG4_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG4_ADDR, HWIO_TLMM_GPIO_CFG4_RMSK)
#define HWIO_TLMM_GPIO_CFG4_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG4_ADDR, m)
#define HWIO_TLMM_GPIO_CFG4_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG4_ADDR,v)
#define HWIO_TLMM_GPIO_CFG4_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG4_ADDR,m,v,HWIO_TLMM_GPIO_CFG4_IN)
#define HWIO_TLMM_GPIO_CFG4_EGPIO_ENABLE_BMSK                                  0x1000
#define HWIO_TLMM_GPIO_CFG4_EGPIO_ENABLE_SHFT                                      12
#define HWIO_TLMM_GPIO_CFG4_EGPIO_PRESENT_BMSK                                  0x800
#define HWIO_TLMM_GPIO_CFG4_EGPIO_PRESENT_SHFT                                     11
#define HWIO_TLMM_GPIO_CFG4_GPIO_HIHYS_EN_BMSK                                  0x400
#define HWIO_TLMM_GPIO_CFG4_GPIO_HIHYS_EN_SHFT                                     10
#define HWIO_TLMM_GPIO_CFG4_GPIO_OE_BMSK                                        0x200
#define HWIO_TLMM_GPIO_CFG4_GPIO_OE_SHFT                                            9
#define HWIO_TLMM_GPIO_CFG4_DRV_STRENGTH_BMSK                                   0x1c0
#define HWIO_TLMM_GPIO_CFG4_DRV_STRENGTH_SHFT                                       6
#define HWIO_TLMM_GPIO_CFG4_FUNC_SEL_BMSK                                        0x3c
#define HWIO_TLMM_GPIO_CFG4_FUNC_SEL_SHFT                                           2
#define HWIO_TLMM_GPIO_CFG4_GPIO_PULL_BMSK                                        0x3
#define HWIO_TLMM_GPIO_CFG4_GPIO_PULL_SHFT                                          0

#define HWIO_TLMM_GPIO_IN_OUT4_ADDR                                        (TLMM_WEST_REG_BASE            + 0x4004)
#define HWIO_TLMM_GPIO_IN_OUT4_RMSK                                               0x3
#define HWIO_TLMM_GPIO_IN_OUT4_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT4_ADDR, HWIO_TLMM_GPIO_IN_OUT4_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT4_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT4_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT4_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT4_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT4_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT4_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT4_IN)
#define HWIO_TLMM_GPIO_IN_OUT4_GPIO_OUT_BMSK                                      0x2
#define HWIO_TLMM_GPIO_IN_OUT4_GPIO_OUT_SHFT                                        1
#define HWIO_TLMM_GPIO_IN_OUT4_GPIO_IN_BMSK                                       0x1
#define HWIO_TLMM_GPIO_IN_OUT4_GPIO_IN_SHFT                                         0

#define HWIO_TLMM_GPIO_INTR_CFG4_ADDR                                      (TLMM_WEST_REG_BASE            + 0x4008)
#define HWIO_TLMM_GPIO_INTR_CFG4_RMSK                                           0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG4_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG4_ADDR, HWIO_TLMM_GPIO_INTR_CFG4_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG4_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG4_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG4_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG4_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG4_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG4_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG4_IN)
#define HWIO_TLMM_GPIO_INTR_CFG4_DIR_CONN_EN_BMSK                               0x100
#define HWIO_TLMM_GPIO_INTR_CFG4_DIR_CONN_EN_SHFT                                   8
#define HWIO_TLMM_GPIO_INTR_CFG4_TARGET_PROC_BMSK                                0xe0
#define HWIO_TLMM_GPIO_INTR_CFG4_TARGET_PROC_SHFT                                   5
#define HWIO_TLMM_GPIO_INTR_CFG4_INTR_RAW_STATUS_EN_BMSK                         0x10
#define HWIO_TLMM_GPIO_INTR_CFG4_INTR_RAW_STATUS_EN_SHFT                            4
#define HWIO_TLMM_GPIO_INTR_CFG4_INTR_DECT_CTL_BMSK                               0xc
#define HWIO_TLMM_GPIO_INTR_CFG4_INTR_DECT_CTL_SHFT                                 2
#define HWIO_TLMM_GPIO_INTR_CFG4_INTR_POL_CTL_BMSK                                0x2
#define HWIO_TLMM_GPIO_INTR_CFG4_INTR_POL_CTL_SHFT                                  1
#define HWIO_TLMM_GPIO_INTR_CFG4_INTR_ENABLE_BMSK                                 0x1
#define HWIO_TLMM_GPIO_INTR_CFG4_INTR_ENABLE_SHFT                                   0

#define HWIO_TLMM_GPIO_INTR_STATUS4_ADDR                                   (TLMM_WEST_REG_BASE            + 0x400c)
#define HWIO_TLMM_GPIO_INTR_STATUS4_RMSK                                          0x1
#define HWIO_TLMM_GPIO_INTR_STATUS4_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS4_ADDR, HWIO_TLMM_GPIO_INTR_STATUS4_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS4_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS4_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS4_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS4_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS4_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS4_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS4_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS4_INTR_STATUS_BMSK                              0x1
#define HWIO_TLMM_GPIO_INTR_STATUS4_INTR_STATUS_SHFT                                0

#define HWIO_TLMM_GPIO_ID_STATUS4_ADDR                                     (TLMM_WEST_REG_BASE            + 0x4010)
#define HWIO_TLMM_GPIO_ID_STATUS4_RMSK                                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS4_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS4_ADDR, HWIO_TLMM_GPIO_ID_STATUS4_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS4_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS4_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS4_GPIO_ID_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_ID_STATUS4_GPIO_ID_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_LP_CFG4_ADDR                                        (TLMM_WEST_REG_BASE            + 0x4014)
#define HWIO_TLMM_GPIO_LP_CFG4_RMSK                                            0x3fff
#define HWIO_TLMM_GPIO_LP_CFG4_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG4_ADDR, HWIO_TLMM_GPIO_LP_CFG4_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG4_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG4_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG4_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG4_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG4_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG4_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG4_IN)
#define HWIO_TLMM_GPIO_LP_CFG4_GPIO_VALID_BMSK                                 0x2000
#define HWIO_TLMM_GPIO_LP_CFG4_GPIO_VALID_SHFT                                     13
#define HWIO_TLMM_GPIO_LP_CFG4_EGPIO_ENABLE_BMSK                               0x1000
#define HWIO_TLMM_GPIO_LP_CFG4_EGPIO_ENABLE_SHFT                                   12
#define HWIO_TLMM_GPIO_LP_CFG4_EGPIO_PRESENT_BMSK                               0x800
#define HWIO_TLMM_GPIO_LP_CFG4_EGPIO_PRESENT_SHFT                                  11
#define HWIO_TLMM_GPIO_LP_CFG4_GPIO_OUT_BMSK                                    0x400
#define HWIO_TLMM_GPIO_LP_CFG4_GPIO_OUT_SHFT                                       10
#define HWIO_TLMM_GPIO_LP_CFG4_GPIO_OE_BMSK                                     0x200
#define HWIO_TLMM_GPIO_LP_CFG4_GPIO_OE_SHFT                                         9
#define HWIO_TLMM_GPIO_LP_CFG4_DRV_STRENGTH_BMSK                                0x1c0
#define HWIO_TLMM_GPIO_LP_CFG4_DRV_STRENGTH_SHFT                                    6
#define HWIO_TLMM_GPIO_LP_CFG4_FUNC_SEL_BMSK                                     0x3c
#define HWIO_TLMM_GPIO_LP_CFG4_FUNC_SEL_SHFT                                        2
#define HWIO_TLMM_GPIO_LP_CFG4_GPIO_PULL_BMSK                                     0x3
#define HWIO_TLMM_GPIO_LP_CFG4_GPIO_PULL_SHFT                                       0

#define HWIO_TLMM_GPIO_CFG5_ADDR                                           (TLMM_WEST_REG_BASE            + 0x5000)
#define HWIO_TLMM_GPIO_CFG5_RMSK                                               0x1fff
#define HWIO_TLMM_GPIO_CFG5_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG5_ADDR, HWIO_TLMM_GPIO_CFG5_RMSK)
#define HWIO_TLMM_GPIO_CFG5_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG5_ADDR, m)
#define HWIO_TLMM_GPIO_CFG5_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG5_ADDR,v)
#define HWIO_TLMM_GPIO_CFG5_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG5_ADDR,m,v,HWIO_TLMM_GPIO_CFG5_IN)
#define HWIO_TLMM_GPIO_CFG5_EGPIO_ENABLE_BMSK                                  0x1000
#define HWIO_TLMM_GPIO_CFG5_EGPIO_ENABLE_SHFT                                      12
#define HWIO_TLMM_GPIO_CFG5_EGPIO_PRESENT_BMSK                                  0x800
#define HWIO_TLMM_GPIO_CFG5_EGPIO_PRESENT_SHFT                                     11
#define HWIO_TLMM_GPIO_CFG5_GPIO_HIHYS_EN_BMSK                                  0x400
#define HWIO_TLMM_GPIO_CFG5_GPIO_HIHYS_EN_SHFT                                     10
#define HWIO_TLMM_GPIO_CFG5_GPIO_OE_BMSK                                        0x200
#define HWIO_TLMM_GPIO_CFG5_GPIO_OE_SHFT                                            9
#define HWIO_TLMM_GPIO_CFG5_DRV_STRENGTH_BMSK                                   0x1c0
#define HWIO_TLMM_GPIO_CFG5_DRV_STRENGTH_SHFT                                       6
#define HWIO_TLMM_GPIO_CFG5_FUNC_SEL_BMSK                                        0x3c
#define HWIO_TLMM_GPIO_CFG5_FUNC_SEL_SHFT                                           2
#define HWIO_TLMM_GPIO_CFG5_GPIO_PULL_BMSK                                        0x3
#define HWIO_TLMM_GPIO_CFG5_GPIO_PULL_SHFT                                          0

#define HWIO_TLMM_GPIO_IN_OUT5_ADDR                                        (TLMM_WEST_REG_BASE            + 0x5004)
#define HWIO_TLMM_GPIO_IN_OUT5_RMSK                                               0x3
#define HWIO_TLMM_GPIO_IN_OUT5_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT5_ADDR, HWIO_TLMM_GPIO_IN_OUT5_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT5_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT5_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT5_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT5_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT5_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT5_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT5_IN)
#define HWIO_TLMM_GPIO_IN_OUT5_GPIO_OUT_BMSK                                      0x2
#define HWIO_TLMM_GPIO_IN_OUT5_GPIO_OUT_SHFT                                        1
#define HWIO_TLMM_GPIO_IN_OUT5_GPIO_IN_BMSK                                       0x1
#define HWIO_TLMM_GPIO_IN_OUT5_GPIO_IN_SHFT                                         0

#define HWIO_TLMM_GPIO_INTR_CFG5_ADDR                                      (TLMM_WEST_REG_BASE            + 0x5008)
#define HWIO_TLMM_GPIO_INTR_CFG5_RMSK                                           0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG5_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG5_ADDR, HWIO_TLMM_GPIO_INTR_CFG5_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG5_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG5_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG5_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG5_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG5_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG5_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG5_IN)
#define HWIO_TLMM_GPIO_INTR_CFG5_DIR_CONN_EN_BMSK                               0x100
#define HWIO_TLMM_GPIO_INTR_CFG5_DIR_CONN_EN_SHFT                                   8
#define HWIO_TLMM_GPIO_INTR_CFG5_TARGET_PROC_BMSK                                0xe0
#define HWIO_TLMM_GPIO_INTR_CFG5_TARGET_PROC_SHFT                                   5
#define HWIO_TLMM_GPIO_INTR_CFG5_INTR_RAW_STATUS_EN_BMSK                         0x10
#define HWIO_TLMM_GPIO_INTR_CFG5_INTR_RAW_STATUS_EN_SHFT                            4
#define HWIO_TLMM_GPIO_INTR_CFG5_INTR_DECT_CTL_BMSK                               0xc
#define HWIO_TLMM_GPIO_INTR_CFG5_INTR_DECT_CTL_SHFT                                 2
#define HWIO_TLMM_GPIO_INTR_CFG5_INTR_POL_CTL_BMSK                                0x2
#define HWIO_TLMM_GPIO_INTR_CFG5_INTR_POL_CTL_SHFT                                  1
#define HWIO_TLMM_GPIO_INTR_CFG5_INTR_ENABLE_BMSK                                 0x1
#define HWIO_TLMM_GPIO_INTR_CFG5_INTR_ENABLE_SHFT                                   0

#define HWIO_TLMM_GPIO_INTR_STATUS5_ADDR                                   (TLMM_WEST_REG_BASE            + 0x500c)
#define HWIO_TLMM_GPIO_INTR_STATUS5_RMSK                                          0x1
#define HWIO_TLMM_GPIO_INTR_STATUS5_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS5_ADDR, HWIO_TLMM_GPIO_INTR_STATUS5_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS5_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS5_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS5_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS5_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS5_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS5_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS5_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS5_INTR_STATUS_BMSK                              0x1
#define HWIO_TLMM_GPIO_INTR_STATUS5_INTR_STATUS_SHFT                                0

#define HWIO_TLMM_GPIO_ID_STATUS5_ADDR                                     (TLMM_WEST_REG_BASE            + 0x5010)
#define HWIO_TLMM_GPIO_ID_STATUS5_RMSK                                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS5_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS5_ADDR, HWIO_TLMM_GPIO_ID_STATUS5_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS5_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS5_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS5_GPIO_ID_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_ID_STATUS5_GPIO_ID_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_LP_CFG5_ADDR                                        (TLMM_WEST_REG_BASE            + 0x5014)
#define HWIO_TLMM_GPIO_LP_CFG5_RMSK                                            0x3fff
#define HWIO_TLMM_GPIO_LP_CFG5_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG5_ADDR, HWIO_TLMM_GPIO_LP_CFG5_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG5_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG5_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG5_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG5_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG5_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG5_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG5_IN)
#define HWIO_TLMM_GPIO_LP_CFG5_GPIO_VALID_BMSK                                 0x2000
#define HWIO_TLMM_GPIO_LP_CFG5_GPIO_VALID_SHFT                                     13
#define HWIO_TLMM_GPIO_LP_CFG5_EGPIO_ENABLE_BMSK                               0x1000
#define HWIO_TLMM_GPIO_LP_CFG5_EGPIO_ENABLE_SHFT                                   12
#define HWIO_TLMM_GPIO_LP_CFG5_EGPIO_PRESENT_BMSK                               0x800
#define HWIO_TLMM_GPIO_LP_CFG5_EGPIO_PRESENT_SHFT                                  11
#define HWIO_TLMM_GPIO_LP_CFG5_GPIO_OUT_BMSK                                    0x400
#define HWIO_TLMM_GPIO_LP_CFG5_GPIO_OUT_SHFT                                       10
#define HWIO_TLMM_GPIO_LP_CFG5_GPIO_OE_BMSK                                     0x200
#define HWIO_TLMM_GPIO_LP_CFG5_GPIO_OE_SHFT                                         9
#define HWIO_TLMM_GPIO_LP_CFG5_DRV_STRENGTH_BMSK                                0x1c0
#define HWIO_TLMM_GPIO_LP_CFG5_DRV_STRENGTH_SHFT                                    6
#define HWIO_TLMM_GPIO_LP_CFG5_FUNC_SEL_BMSK                                     0x3c
#define HWIO_TLMM_GPIO_LP_CFG5_FUNC_SEL_SHFT                                        2
#define HWIO_TLMM_GPIO_LP_CFG5_GPIO_PULL_BMSK                                     0x3
#define HWIO_TLMM_GPIO_LP_CFG5_GPIO_PULL_SHFT                                       0

#define HWIO_TLMM_GPIO_CFG6_ADDR                                           (TLMM_WEST_REG_BASE            + 0x6000)
#define HWIO_TLMM_GPIO_CFG6_RMSK                                               0x1fff
#define HWIO_TLMM_GPIO_CFG6_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG6_ADDR, HWIO_TLMM_GPIO_CFG6_RMSK)
#define HWIO_TLMM_GPIO_CFG6_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG6_ADDR, m)
#define HWIO_TLMM_GPIO_CFG6_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG6_ADDR,v)
#define HWIO_TLMM_GPIO_CFG6_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG6_ADDR,m,v,HWIO_TLMM_GPIO_CFG6_IN)
#define HWIO_TLMM_GPIO_CFG6_EGPIO_ENABLE_BMSK                                  0x1000
#define HWIO_TLMM_GPIO_CFG6_EGPIO_ENABLE_SHFT                                      12
#define HWIO_TLMM_GPIO_CFG6_EGPIO_PRESENT_BMSK                                  0x800
#define HWIO_TLMM_GPIO_CFG6_EGPIO_PRESENT_SHFT                                     11
#define HWIO_TLMM_GPIO_CFG6_GPIO_HIHYS_EN_BMSK                                  0x400
#define HWIO_TLMM_GPIO_CFG6_GPIO_HIHYS_EN_SHFT                                     10
#define HWIO_TLMM_GPIO_CFG6_GPIO_OE_BMSK                                        0x200
#define HWIO_TLMM_GPIO_CFG6_GPIO_OE_SHFT                                            9
#define HWIO_TLMM_GPIO_CFG6_DRV_STRENGTH_BMSK                                   0x1c0
#define HWIO_TLMM_GPIO_CFG6_DRV_STRENGTH_SHFT                                       6
#define HWIO_TLMM_GPIO_CFG6_FUNC_SEL_BMSK                                        0x3c
#define HWIO_TLMM_GPIO_CFG6_FUNC_SEL_SHFT                                           2
#define HWIO_TLMM_GPIO_CFG6_GPIO_PULL_BMSK                                        0x3
#define HWIO_TLMM_GPIO_CFG6_GPIO_PULL_SHFT                                          0

#define HWIO_TLMM_GPIO_IN_OUT6_ADDR                                        (TLMM_WEST_REG_BASE            + 0x6004)
#define HWIO_TLMM_GPIO_IN_OUT6_RMSK                                               0x3
#define HWIO_TLMM_GPIO_IN_OUT6_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT6_ADDR, HWIO_TLMM_GPIO_IN_OUT6_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT6_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT6_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT6_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT6_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT6_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT6_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT6_IN)
#define HWIO_TLMM_GPIO_IN_OUT6_GPIO_OUT_BMSK                                      0x2
#define HWIO_TLMM_GPIO_IN_OUT6_GPIO_OUT_SHFT                                        1
#define HWIO_TLMM_GPIO_IN_OUT6_GPIO_IN_BMSK                                       0x1
#define HWIO_TLMM_GPIO_IN_OUT6_GPIO_IN_SHFT                                         0

#define HWIO_TLMM_GPIO_INTR_CFG6_ADDR                                      (TLMM_WEST_REG_BASE            + 0x6008)
#define HWIO_TLMM_GPIO_INTR_CFG6_RMSK                                           0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG6_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG6_ADDR, HWIO_TLMM_GPIO_INTR_CFG6_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG6_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG6_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG6_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG6_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG6_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG6_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG6_IN)
#define HWIO_TLMM_GPIO_INTR_CFG6_DIR_CONN_EN_BMSK                               0x100
#define HWIO_TLMM_GPIO_INTR_CFG6_DIR_CONN_EN_SHFT                                   8
#define HWIO_TLMM_GPIO_INTR_CFG6_TARGET_PROC_BMSK                                0xe0
#define HWIO_TLMM_GPIO_INTR_CFG6_TARGET_PROC_SHFT                                   5
#define HWIO_TLMM_GPIO_INTR_CFG6_INTR_RAW_STATUS_EN_BMSK                         0x10
#define HWIO_TLMM_GPIO_INTR_CFG6_INTR_RAW_STATUS_EN_SHFT                            4
#define HWIO_TLMM_GPIO_INTR_CFG6_INTR_DECT_CTL_BMSK                               0xc
#define HWIO_TLMM_GPIO_INTR_CFG6_INTR_DECT_CTL_SHFT                                 2
#define HWIO_TLMM_GPIO_INTR_CFG6_INTR_POL_CTL_BMSK                                0x2
#define HWIO_TLMM_GPIO_INTR_CFG6_INTR_POL_CTL_SHFT                                  1
#define HWIO_TLMM_GPIO_INTR_CFG6_INTR_ENABLE_BMSK                                 0x1
#define HWIO_TLMM_GPIO_INTR_CFG6_INTR_ENABLE_SHFT                                   0

#define HWIO_TLMM_GPIO_INTR_STATUS6_ADDR                                   (TLMM_WEST_REG_BASE            + 0x600c)
#define HWIO_TLMM_GPIO_INTR_STATUS6_RMSK                                          0x1
#define HWIO_TLMM_GPIO_INTR_STATUS6_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS6_ADDR, HWIO_TLMM_GPIO_INTR_STATUS6_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS6_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS6_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS6_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS6_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS6_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS6_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS6_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS6_INTR_STATUS_BMSK                              0x1
#define HWIO_TLMM_GPIO_INTR_STATUS6_INTR_STATUS_SHFT                                0

#define HWIO_TLMM_GPIO_ID_STATUS6_ADDR                                     (TLMM_WEST_REG_BASE            + 0x6010)
#define HWIO_TLMM_GPIO_ID_STATUS6_RMSK                                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS6_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS6_ADDR, HWIO_TLMM_GPIO_ID_STATUS6_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS6_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS6_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS6_GPIO_ID_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_ID_STATUS6_GPIO_ID_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_LP_CFG6_ADDR                                        (TLMM_WEST_REG_BASE            + 0x6014)
#define HWIO_TLMM_GPIO_LP_CFG6_RMSK                                            0x3fff
#define HWIO_TLMM_GPIO_LP_CFG6_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG6_ADDR, HWIO_TLMM_GPIO_LP_CFG6_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG6_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG6_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG6_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG6_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG6_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG6_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG6_IN)
#define HWIO_TLMM_GPIO_LP_CFG6_GPIO_VALID_BMSK                                 0x2000
#define HWIO_TLMM_GPIO_LP_CFG6_GPIO_VALID_SHFT                                     13
#define HWIO_TLMM_GPIO_LP_CFG6_EGPIO_ENABLE_BMSK                               0x1000
#define HWIO_TLMM_GPIO_LP_CFG6_EGPIO_ENABLE_SHFT                                   12
#define HWIO_TLMM_GPIO_LP_CFG6_EGPIO_PRESENT_BMSK                               0x800
#define HWIO_TLMM_GPIO_LP_CFG6_EGPIO_PRESENT_SHFT                                  11
#define HWIO_TLMM_GPIO_LP_CFG6_GPIO_OUT_BMSK                                    0x400
#define HWIO_TLMM_GPIO_LP_CFG6_GPIO_OUT_SHFT                                       10
#define HWIO_TLMM_GPIO_LP_CFG6_GPIO_OE_BMSK                                     0x200
#define HWIO_TLMM_GPIO_LP_CFG6_GPIO_OE_SHFT                                         9
#define HWIO_TLMM_GPIO_LP_CFG6_DRV_STRENGTH_BMSK                                0x1c0
#define HWIO_TLMM_GPIO_LP_CFG6_DRV_STRENGTH_SHFT                                    6
#define HWIO_TLMM_GPIO_LP_CFG6_FUNC_SEL_BMSK                                     0x3c
#define HWIO_TLMM_GPIO_LP_CFG6_FUNC_SEL_SHFT                                        2
#define HWIO_TLMM_GPIO_LP_CFG6_GPIO_PULL_BMSK                                     0x3
#define HWIO_TLMM_GPIO_LP_CFG6_GPIO_PULL_SHFT                                       0

#define HWIO_TLMM_GPIO_CFG7_ADDR                                           (TLMM_WEST_REG_BASE            + 0x7000)
#define HWIO_TLMM_GPIO_CFG7_RMSK                                               0x1fff
#define HWIO_TLMM_GPIO_CFG7_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG7_ADDR, HWIO_TLMM_GPIO_CFG7_RMSK)
#define HWIO_TLMM_GPIO_CFG7_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG7_ADDR, m)
#define HWIO_TLMM_GPIO_CFG7_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG7_ADDR,v)
#define HWIO_TLMM_GPIO_CFG7_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG7_ADDR,m,v,HWIO_TLMM_GPIO_CFG7_IN)
#define HWIO_TLMM_GPIO_CFG7_EGPIO_ENABLE_BMSK                                  0x1000
#define HWIO_TLMM_GPIO_CFG7_EGPIO_ENABLE_SHFT                                      12
#define HWIO_TLMM_GPIO_CFG7_EGPIO_PRESENT_BMSK                                  0x800
#define HWIO_TLMM_GPIO_CFG7_EGPIO_PRESENT_SHFT                                     11
#define HWIO_TLMM_GPIO_CFG7_GPIO_HIHYS_EN_BMSK                                  0x400
#define HWIO_TLMM_GPIO_CFG7_GPIO_HIHYS_EN_SHFT                                     10
#define HWIO_TLMM_GPIO_CFG7_GPIO_OE_BMSK                                        0x200
#define HWIO_TLMM_GPIO_CFG7_GPIO_OE_SHFT                                            9
#define HWIO_TLMM_GPIO_CFG7_DRV_STRENGTH_BMSK                                   0x1c0
#define HWIO_TLMM_GPIO_CFG7_DRV_STRENGTH_SHFT                                       6
#define HWIO_TLMM_GPIO_CFG7_FUNC_SEL_BMSK                                        0x3c
#define HWIO_TLMM_GPIO_CFG7_FUNC_SEL_SHFT                                           2
#define HWIO_TLMM_GPIO_CFG7_GPIO_PULL_BMSK                                        0x3
#define HWIO_TLMM_GPIO_CFG7_GPIO_PULL_SHFT                                          0

#define HWIO_TLMM_GPIO_IN_OUT7_ADDR                                        (TLMM_WEST_REG_BASE            + 0x7004)
#define HWIO_TLMM_GPIO_IN_OUT7_RMSK                                               0x3
#define HWIO_TLMM_GPIO_IN_OUT7_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT7_ADDR, HWIO_TLMM_GPIO_IN_OUT7_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT7_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT7_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT7_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT7_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT7_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT7_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT7_IN)
#define HWIO_TLMM_GPIO_IN_OUT7_GPIO_OUT_BMSK                                      0x2
#define HWIO_TLMM_GPIO_IN_OUT7_GPIO_OUT_SHFT                                        1
#define HWIO_TLMM_GPIO_IN_OUT7_GPIO_IN_BMSK                                       0x1
#define HWIO_TLMM_GPIO_IN_OUT7_GPIO_IN_SHFT                                         0

#define HWIO_TLMM_GPIO_INTR_CFG7_ADDR                                      (TLMM_WEST_REG_BASE            + 0x7008)
#define HWIO_TLMM_GPIO_INTR_CFG7_RMSK                                           0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG7_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG7_ADDR, HWIO_TLMM_GPIO_INTR_CFG7_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG7_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG7_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG7_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG7_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG7_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG7_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG7_IN)
#define HWIO_TLMM_GPIO_INTR_CFG7_DIR_CONN_EN_BMSK                               0x100
#define HWIO_TLMM_GPIO_INTR_CFG7_DIR_CONN_EN_SHFT                                   8
#define HWIO_TLMM_GPIO_INTR_CFG7_TARGET_PROC_BMSK                                0xe0
#define HWIO_TLMM_GPIO_INTR_CFG7_TARGET_PROC_SHFT                                   5
#define HWIO_TLMM_GPIO_INTR_CFG7_INTR_RAW_STATUS_EN_BMSK                         0x10
#define HWIO_TLMM_GPIO_INTR_CFG7_INTR_RAW_STATUS_EN_SHFT                            4
#define HWIO_TLMM_GPIO_INTR_CFG7_INTR_DECT_CTL_BMSK                               0xc
#define HWIO_TLMM_GPIO_INTR_CFG7_INTR_DECT_CTL_SHFT                                 2
#define HWIO_TLMM_GPIO_INTR_CFG7_INTR_POL_CTL_BMSK                                0x2
#define HWIO_TLMM_GPIO_INTR_CFG7_INTR_POL_CTL_SHFT                                  1
#define HWIO_TLMM_GPIO_INTR_CFG7_INTR_ENABLE_BMSK                                 0x1
#define HWIO_TLMM_GPIO_INTR_CFG7_INTR_ENABLE_SHFT                                   0

#define HWIO_TLMM_GPIO_INTR_STATUS7_ADDR                                   (TLMM_WEST_REG_BASE            + 0x700c)
#define HWIO_TLMM_GPIO_INTR_STATUS7_RMSK                                          0x1
#define HWIO_TLMM_GPIO_INTR_STATUS7_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS7_ADDR, HWIO_TLMM_GPIO_INTR_STATUS7_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS7_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS7_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS7_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS7_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS7_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS7_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS7_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS7_INTR_STATUS_BMSK                              0x1
#define HWIO_TLMM_GPIO_INTR_STATUS7_INTR_STATUS_SHFT                                0

#define HWIO_TLMM_GPIO_ID_STATUS7_ADDR                                     (TLMM_WEST_REG_BASE            + 0x7010)
#define HWIO_TLMM_GPIO_ID_STATUS7_RMSK                                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS7_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS7_ADDR, HWIO_TLMM_GPIO_ID_STATUS7_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS7_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS7_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS7_GPIO_ID_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_ID_STATUS7_GPIO_ID_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_LP_CFG7_ADDR                                        (TLMM_WEST_REG_BASE            + 0x7014)
#define HWIO_TLMM_GPIO_LP_CFG7_RMSK                                            0x3fff
#define HWIO_TLMM_GPIO_LP_CFG7_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG7_ADDR, HWIO_TLMM_GPIO_LP_CFG7_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG7_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG7_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG7_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG7_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG7_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG7_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG7_IN)
#define HWIO_TLMM_GPIO_LP_CFG7_GPIO_VALID_BMSK                                 0x2000
#define HWIO_TLMM_GPIO_LP_CFG7_GPIO_VALID_SHFT                                     13
#define HWIO_TLMM_GPIO_LP_CFG7_EGPIO_ENABLE_BMSK                               0x1000
#define HWIO_TLMM_GPIO_LP_CFG7_EGPIO_ENABLE_SHFT                                   12
#define HWIO_TLMM_GPIO_LP_CFG7_EGPIO_PRESENT_BMSK                               0x800
#define HWIO_TLMM_GPIO_LP_CFG7_EGPIO_PRESENT_SHFT                                  11
#define HWIO_TLMM_GPIO_LP_CFG7_GPIO_OUT_BMSK                                    0x400
#define HWIO_TLMM_GPIO_LP_CFG7_GPIO_OUT_SHFT                                       10
#define HWIO_TLMM_GPIO_LP_CFG7_GPIO_OE_BMSK                                     0x200
#define HWIO_TLMM_GPIO_LP_CFG7_GPIO_OE_SHFT                                         9
#define HWIO_TLMM_GPIO_LP_CFG7_DRV_STRENGTH_BMSK                                0x1c0
#define HWIO_TLMM_GPIO_LP_CFG7_DRV_STRENGTH_SHFT                                    6
#define HWIO_TLMM_GPIO_LP_CFG7_FUNC_SEL_BMSK                                     0x3c
#define HWIO_TLMM_GPIO_LP_CFG7_FUNC_SEL_SHFT                                        2
#define HWIO_TLMM_GPIO_LP_CFG7_GPIO_PULL_BMSK                                     0x3
#define HWIO_TLMM_GPIO_LP_CFG7_GPIO_PULL_SHFT                                       0

#define HWIO_TLMM_GPIO_CFG12_ADDR                                          (TLMM_WEST_REG_BASE            + 0xc000)
#define HWIO_TLMM_GPIO_CFG12_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG12_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG12_ADDR, HWIO_TLMM_GPIO_CFG12_RMSK)
#define HWIO_TLMM_GPIO_CFG12_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG12_ADDR, m)
#define HWIO_TLMM_GPIO_CFG12_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG12_ADDR,v)
#define HWIO_TLMM_GPIO_CFG12_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG12_ADDR,m,v,HWIO_TLMM_GPIO_CFG12_IN)
#define HWIO_TLMM_GPIO_CFG12_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG12_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG12_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG12_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG12_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG12_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG12_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG12_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG12_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG12_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG12_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG12_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG12_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG12_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT12_ADDR                                       (TLMM_WEST_REG_BASE            + 0xc004)
#define HWIO_TLMM_GPIO_IN_OUT12_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT12_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT12_ADDR, HWIO_TLMM_GPIO_IN_OUT12_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT12_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT12_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT12_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT12_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT12_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT12_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT12_IN)
#define HWIO_TLMM_GPIO_IN_OUT12_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT12_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT12_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT12_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG12_ADDR                                     (TLMM_WEST_REG_BASE            + 0xc008)
#define HWIO_TLMM_GPIO_INTR_CFG12_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG12_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG12_ADDR, HWIO_TLMM_GPIO_INTR_CFG12_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG12_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG12_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG12_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG12_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG12_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG12_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG12_IN)
#define HWIO_TLMM_GPIO_INTR_CFG12_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG12_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG12_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG12_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG12_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG12_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG12_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG12_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG12_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG12_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG12_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG12_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS12_ADDR                                  (TLMM_WEST_REG_BASE            + 0xc00c)
#define HWIO_TLMM_GPIO_INTR_STATUS12_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS12_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS12_ADDR, HWIO_TLMM_GPIO_INTR_STATUS12_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS12_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS12_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS12_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS12_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS12_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS12_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS12_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS12_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS12_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS12_ADDR                                    (TLMM_WEST_REG_BASE            + 0xc010)
#define HWIO_TLMM_GPIO_ID_STATUS12_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS12_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS12_ADDR, HWIO_TLMM_GPIO_ID_STATUS12_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS12_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS12_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS12_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS12_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG12_ADDR                                       (TLMM_WEST_REG_BASE            + 0xc014)
#define HWIO_TLMM_GPIO_LP_CFG12_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG12_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG12_ADDR, HWIO_TLMM_GPIO_LP_CFG12_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG12_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG12_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG12_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG12_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG12_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG12_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG12_IN)
#define HWIO_TLMM_GPIO_LP_CFG12_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG12_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG12_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG12_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG12_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG12_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG12_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG12_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG12_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG12_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG12_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG12_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG12_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG12_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG12_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG12_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG13_ADDR                                          (TLMM_WEST_REG_BASE            + 0xd000)
#define HWIO_TLMM_GPIO_CFG13_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG13_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG13_ADDR, HWIO_TLMM_GPIO_CFG13_RMSK)
#define HWIO_TLMM_GPIO_CFG13_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG13_ADDR, m)
#define HWIO_TLMM_GPIO_CFG13_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG13_ADDR,v)
#define HWIO_TLMM_GPIO_CFG13_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG13_ADDR,m,v,HWIO_TLMM_GPIO_CFG13_IN)
#define HWIO_TLMM_GPIO_CFG13_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG13_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG13_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG13_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG13_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG13_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG13_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG13_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG13_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG13_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG13_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG13_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG13_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG13_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT13_ADDR                                       (TLMM_WEST_REG_BASE            + 0xd004)
#define HWIO_TLMM_GPIO_IN_OUT13_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT13_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT13_ADDR, HWIO_TLMM_GPIO_IN_OUT13_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT13_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT13_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT13_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT13_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT13_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT13_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT13_IN)
#define HWIO_TLMM_GPIO_IN_OUT13_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT13_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT13_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT13_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG13_ADDR                                     (TLMM_WEST_REG_BASE            + 0xd008)
#define HWIO_TLMM_GPIO_INTR_CFG13_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG13_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG13_ADDR, HWIO_TLMM_GPIO_INTR_CFG13_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG13_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG13_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG13_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG13_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG13_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG13_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG13_IN)
#define HWIO_TLMM_GPIO_INTR_CFG13_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG13_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG13_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG13_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG13_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG13_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG13_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG13_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG13_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG13_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG13_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG13_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS13_ADDR                                  (TLMM_WEST_REG_BASE            + 0xd00c)
#define HWIO_TLMM_GPIO_INTR_STATUS13_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS13_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS13_ADDR, HWIO_TLMM_GPIO_INTR_STATUS13_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS13_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS13_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS13_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS13_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS13_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS13_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS13_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS13_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS13_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS13_ADDR                                    (TLMM_WEST_REG_BASE            + 0xd010)
#define HWIO_TLMM_GPIO_ID_STATUS13_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS13_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS13_ADDR, HWIO_TLMM_GPIO_ID_STATUS13_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS13_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS13_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS13_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS13_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG13_ADDR                                       (TLMM_WEST_REG_BASE            + 0xd014)
#define HWIO_TLMM_GPIO_LP_CFG13_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG13_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG13_ADDR, HWIO_TLMM_GPIO_LP_CFG13_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG13_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG13_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG13_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG13_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG13_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG13_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG13_IN)
#define HWIO_TLMM_GPIO_LP_CFG13_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG13_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG13_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG13_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG13_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG13_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG13_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG13_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG13_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG13_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG13_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG13_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG13_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG13_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG13_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG13_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG14_ADDR                                          (TLMM_WEST_REG_BASE            + 0xe000)
#define HWIO_TLMM_GPIO_CFG14_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG14_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG14_ADDR, HWIO_TLMM_GPIO_CFG14_RMSK)
#define HWIO_TLMM_GPIO_CFG14_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG14_ADDR, m)
#define HWIO_TLMM_GPIO_CFG14_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG14_ADDR,v)
#define HWIO_TLMM_GPIO_CFG14_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG14_ADDR,m,v,HWIO_TLMM_GPIO_CFG14_IN)
#define HWIO_TLMM_GPIO_CFG14_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG14_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG14_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG14_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG14_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG14_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG14_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG14_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG14_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG14_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG14_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG14_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG14_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG14_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT14_ADDR                                       (TLMM_WEST_REG_BASE            + 0xe004)
#define HWIO_TLMM_GPIO_IN_OUT14_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT14_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT14_ADDR, HWIO_TLMM_GPIO_IN_OUT14_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT14_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT14_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT14_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT14_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT14_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT14_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT14_IN)
#define HWIO_TLMM_GPIO_IN_OUT14_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT14_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT14_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT14_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG14_ADDR                                     (TLMM_WEST_REG_BASE            + 0xe008)
#define HWIO_TLMM_GPIO_INTR_CFG14_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG14_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG14_ADDR, HWIO_TLMM_GPIO_INTR_CFG14_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG14_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG14_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG14_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG14_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG14_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG14_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG14_IN)
#define HWIO_TLMM_GPIO_INTR_CFG14_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG14_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG14_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG14_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG14_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG14_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG14_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG14_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG14_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG14_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG14_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG14_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS14_ADDR                                  (TLMM_WEST_REG_BASE            + 0xe00c)
#define HWIO_TLMM_GPIO_INTR_STATUS14_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS14_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS14_ADDR, HWIO_TLMM_GPIO_INTR_STATUS14_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS14_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS14_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS14_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS14_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS14_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS14_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS14_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS14_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS14_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS14_ADDR                                    (TLMM_WEST_REG_BASE            + 0xe010)
#define HWIO_TLMM_GPIO_ID_STATUS14_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS14_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS14_ADDR, HWIO_TLMM_GPIO_ID_STATUS14_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS14_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS14_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS14_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS14_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG14_ADDR                                       (TLMM_WEST_REG_BASE            + 0xe014)
#define HWIO_TLMM_GPIO_LP_CFG14_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG14_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG14_ADDR, HWIO_TLMM_GPIO_LP_CFG14_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG14_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG14_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG14_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG14_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG14_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG14_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG14_IN)
#define HWIO_TLMM_GPIO_LP_CFG14_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG14_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG14_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG14_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG14_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG14_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG14_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG14_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG14_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG14_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG14_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG14_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG14_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG14_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG14_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG14_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG15_ADDR                                          (TLMM_WEST_REG_BASE            + 0xf000)
#define HWIO_TLMM_GPIO_CFG15_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG15_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG15_ADDR, HWIO_TLMM_GPIO_CFG15_RMSK)
#define HWIO_TLMM_GPIO_CFG15_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG15_ADDR, m)
#define HWIO_TLMM_GPIO_CFG15_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG15_ADDR,v)
#define HWIO_TLMM_GPIO_CFG15_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG15_ADDR,m,v,HWIO_TLMM_GPIO_CFG15_IN)
#define HWIO_TLMM_GPIO_CFG15_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG15_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG15_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG15_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG15_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG15_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG15_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG15_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG15_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG15_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG15_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG15_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG15_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG15_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT15_ADDR                                       (TLMM_WEST_REG_BASE            + 0xf004)
#define HWIO_TLMM_GPIO_IN_OUT15_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT15_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT15_ADDR, HWIO_TLMM_GPIO_IN_OUT15_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT15_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT15_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT15_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT15_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT15_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT15_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT15_IN)
#define HWIO_TLMM_GPIO_IN_OUT15_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT15_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT15_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT15_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG15_ADDR                                     (TLMM_WEST_REG_BASE            + 0xf008)
#define HWIO_TLMM_GPIO_INTR_CFG15_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG15_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG15_ADDR, HWIO_TLMM_GPIO_INTR_CFG15_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG15_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG15_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG15_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG15_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG15_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG15_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG15_IN)
#define HWIO_TLMM_GPIO_INTR_CFG15_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG15_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG15_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG15_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG15_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG15_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG15_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG15_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG15_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG15_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG15_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG15_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS15_ADDR                                  (TLMM_WEST_REG_BASE            + 0xf00c)
#define HWIO_TLMM_GPIO_INTR_STATUS15_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS15_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS15_ADDR, HWIO_TLMM_GPIO_INTR_STATUS15_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS15_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS15_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS15_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS15_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS15_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS15_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS15_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS15_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS15_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS15_ADDR                                    (TLMM_WEST_REG_BASE            + 0xf010)
#define HWIO_TLMM_GPIO_ID_STATUS15_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS15_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS15_ADDR, HWIO_TLMM_GPIO_ID_STATUS15_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS15_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS15_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS15_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS15_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG15_ADDR                                       (TLMM_WEST_REG_BASE            + 0xf014)
#define HWIO_TLMM_GPIO_LP_CFG15_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG15_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG15_ADDR, HWIO_TLMM_GPIO_LP_CFG15_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG15_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG15_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG15_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG15_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG15_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG15_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG15_IN)
#define HWIO_TLMM_GPIO_LP_CFG15_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG15_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG15_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG15_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG15_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG15_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG15_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG15_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG15_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG15_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG15_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG15_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG15_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG15_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG15_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG15_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG16_ADDR                                          (TLMM_WEST_REG_BASE            + 0x10000)
#define HWIO_TLMM_GPIO_CFG16_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG16_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG16_ADDR, HWIO_TLMM_GPIO_CFG16_RMSK)
#define HWIO_TLMM_GPIO_CFG16_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG16_ADDR, m)
#define HWIO_TLMM_GPIO_CFG16_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG16_ADDR,v)
#define HWIO_TLMM_GPIO_CFG16_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG16_ADDR,m,v,HWIO_TLMM_GPIO_CFG16_IN)
#define HWIO_TLMM_GPIO_CFG16_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG16_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG16_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG16_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG16_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG16_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG16_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG16_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG16_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG16_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG16_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG16_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG16_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG16_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT16_ADDR                                       (TLMM_WEST_REG_BASE            + 0x10004)
#define HWIO_TLMM_GPIO_IN_OUT16_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT16_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT16_ADDR, HWIO_TLMM_GPIO_IN_OUT16_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT16_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT16_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT16_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT16_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT16_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT16_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT16_IN)
#define HWIO_TLMM_GPIO_IN_OUT16_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT16_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT16_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT16_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG16_ADDR                                     (TLMM_WEST_REG_BASE            + 0x10008)
#define HWIO_TLMM_GPIO_INTR_CFG16_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG16_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG16_ADDR, HWIO_TLMM_GPIO_INTR_CFG16_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG16_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG16_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG16_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG16_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG16_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG16_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG16_IN)
#define HWIO_TLMM_GPIO_INTR_CFG16_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG16_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG16_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG16_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG16_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG16_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG16_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG16_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG16_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG16_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG16_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG16_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS16_ADDR                                  (TLMM_WEST_REG_BASE            + 0x1000c)
#define HWIO_TLMM_GPIO_INTR_STATUS16_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS16_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS16_ADDR, HWIO_TLMM_GPIO_INTR_STATUS16_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS16_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS16_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS16_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS16_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS16_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS16_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS16_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS16_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS16_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS16_ADDR                                    (TLMM_WEST_REG_BASE            + 0x10010)
#define HWIO_TLMM_GPIO_ID_STATUS16_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS16_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS16_ADDR, HWIO_TLMM_GPIO_ID_STATUS16_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS16_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS16_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS16_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS16_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG16_ADDR                                       (TLMM_WEST_REG_BASE            + 0x10014)
#define HWIO_TLMM_GPIO_LP_CFG16_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG16_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG16_ADDR, HWIO_TLMM_GPIO_LP_CFG16_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG16_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG16_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG16_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG16_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG16_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG16_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG16_IN)
#define HWIO_TLMM_GPIO_LP_CFG16_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG16_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG16_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG16_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG16_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG16_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG16_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG16_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG16_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG16_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG16_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG16_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG16_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG16_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG16_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG16_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG17_ADDR                                          (TLMM_WEST_REG_BASE            + 0x11000)
#define HWIO_TLMM_GPIO_CFG17_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG17_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG17_ADDR, HWIO_TLMM_GPIO_CFG17_RMSK)
#define HWIO_TLMM_GPIO_CFG17_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG17_ADDR, m)
#define HWIO_TLMM_GPIO_CFG17_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG17_ADDR,v)
#define HWIO_TLMM_GPIO_CFG17_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG17_ADDR,m,v,HWIO_TLMM_GPIO_CFG17_IN)
#define HWIO_TLMM_GPIO_CFG17_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG17_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG17_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG17_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG17_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG17_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG17_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG17_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG17_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG17_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG17_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG17_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG17_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG17_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT17_ADDR                                       (TLMM_WEST_REG_BASE            + 0x11004)
#define HWIO_TLMM_GPIO_IN_OUT17_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT17_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT17_ADDR, HWIO_TLMM_GPIO_IN_OUT17_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT17_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT17_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT17_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT17_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT17_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT17_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT17_IN)
#define HWIO_TLMM_GPIO_IN_OUT17_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT17_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT17_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT17_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG17_ADDR                                     (TLMM_WEST_REG_BASE            + 0x11008)
#define HWIO_TLMM_GPIO_INTR_CFG17_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG17_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG17_ADDR, HWIO_TLMM_GPIO_INTR_CFG17_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG17_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG17_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG17_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG17_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG17_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG17_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG17_IN)
#define HWIO_TLMM_GPIO_INTR_CFG17_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG17_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG17_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG17_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG17_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG17_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG17_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG17_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG17_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG17_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG17_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG17_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS17_ADDR                                  (TLMM_WEST_REG_BASE            + 0x1100c)
#define HWIO_TLMM_GPIO_INTR_STATUS17_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS17_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS17_ADDR, HWIO_TLMM_GPIO_INTR_STATUS17_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS17_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS17_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS17_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS17_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS17_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS17_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS17_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS17_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS17_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS17_ADDR                                    (TLMM_WEST_REG_BASE            + 0x11010)
#define HWIO_TLMM_GPIO_ID_STATUS17_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS17_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS17_ADDR, HWIO_TLMM_GPIO_ID_STATUS17_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS17_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS17_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS17_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS17_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG17_ADDR                                       (TLMM_WEST_REG_BASE            + 0x11014)
#define HWIO_TLMM_GPIO_LP_CFG17_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG17_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG17_ADDR, HWIO_TLMM_GPIO_LP_CFG17_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG17_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG17_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG17_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG17_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG17_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG17_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG17_IN)
#define HWIO_TLMM_GPIO_LP_CFG17_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG17_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG17_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG17_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG17_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG17_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG17_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG17_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG17_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG17_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG17_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG17_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG17_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG17_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG17_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG17_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG65_ADDR                                          (TLMM_WEST_REG_BASE            + 0x41000)
#define HWIO_TLMM_GPIO_CFG65_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG65_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG65_ADDR, HWIO_TLMM_GPIO_CFG65_RMSK)
#define HWIO_TLMM_GPIO_CFG65_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG65_ADDR, m)
#define HWIO_TLMM_GPIO_CFG65_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG65_ADDR,v)
#define HWIO_TLMM_GPIO_CFG65_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG65_ADDR,m,v,HWIO_TLMM_GPIO_CFG65_IN)
#define HWIO_TLMM_GPIO_CFG65_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG65_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG65_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG65_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG65_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG65_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG65_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG65_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG65_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG65_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG65_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG65_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG65_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG65_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT65_ADDR                                       (TLMM_WEST_REG_BASE            + 0x41004)
#define HWIO_TLMM_GPIO_IN_OUT65_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT65_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT65_ADDR, HWIO_TLMM_GPIO_IN_OUT65_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT65_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT65_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT65_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT65_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT65_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT65_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT65_IN)
#define HWIO_TLMM_GPIO_IN_OUT65_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT65_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT65_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT65_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG65_ADDR                                     (TLMM_WEST_REG_BASE            + 0x41008)
#define HWIO_TLMM_GPIO_INTR_CFG65_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG65_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG65_ADDR, HWIO_TLMM_GPIO_INTR_CFG65_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG65_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG65_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG65_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG65_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG65_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG65_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG65_IN)
#define HWIO_TLMM_GPIO_INTR_CFG65_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG65_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG65_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG65_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG65_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG65_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG65_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG65_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG65_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG65_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG65_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG65_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS65_ADDR                                  (TLMM_WEST_REG_BASE            + 0x4100c)
#define HWIO_TLMM_GPIO_INTR_STATUS65_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS65_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS65_ADDR, HWIO_TLMM_GPIO_INTR_STATUS65_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS65_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS65_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS65_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS65_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS65_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS65_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS65_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS65_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS65_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS65_ADDR                                    (TLMM_WEST_REG_BASE            + 0x41010)
#define HWIO_TLMM_GPIO_ID_STATUS65_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS65_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS65_ADDR, HWIO_TLMM_GPIO_ID_STATUS65_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS65_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS65_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS65_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS65_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG65_ADDR                                       (TLMM_WEST_REG_BASE            + 0x41014)
#define HWIO_TLMM_GPIO_LP_CFG65_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG65_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG65_ADDR, HWIO_TLMM_GPIO_LP_CFG65_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG65_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG65_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG65_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG65_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG65_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG65_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG65_IN)
#define HWIO_TLMM_GPIO_LP_CFG65_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG65_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG65_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG65_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG65_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG65_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG65_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG65_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG65_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG65_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG65_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG65_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG65_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG65_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG65_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG65_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG66_ADDR                                          (TLMM_WEST_REG_BASE            + 0x42000)
#define HWIO_TLMM_GPIO_CFG66_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG66_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG66_ADDR, HWIO_TLMM_GPIO_CFG66_RMSK)
#define HWIO_TLMM_GPIO_CFG66_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG66_ADDR, m)
#define HWIO_TLMM_GPIO_CFG66_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG66_ADDR,v)
#define HWIO_TLMM_GPIO_CFG66_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG66_ADDR,m,v,HWIO_TLMM_GPIO_CFG66_IN)
#define HWIO_TLMM_GPIO_CFG66_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG66_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG66_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG66_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG66_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG66_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG66_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG66_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG66_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG66_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG66_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG66_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG66_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG66_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT66_ADDR                                       (TLMM_WEST_REG_BASE            + 0x42004)
#define HWIO_TLMM_GPIO_IN_OUT66_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT66_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT66_ADDR, HWIO_TLMM_GPIO_IN_OUT66_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT66_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT66_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT66_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT66_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT66_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT66_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT66_IN)
#define HWIO_TLMM_GPIO_IN_OUT66_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT66_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT66_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT66_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG66_ADDR                                     (TLMM_WEST_REG_BASE            + 0x42008)
#define HWIO_TLMM_GPIO_INTR_CFG66_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG66_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG66_ADDR, HWIO_TLMM_GPIO_INTR_CFG66_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG66_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG66_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG66_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG66_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG66_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG66_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG66_IN)
#define HWIO_TLMM_GPIO_INTR_CFG66_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG66_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG66_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG66_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG66_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG66_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG66_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG66_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG66_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG66_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG66_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG66_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS66_ADDR                                  (TLMM_WEST_REG_BASE            + 0x4200c)
#define HWIO_TLMM_GPIO_INTR_STATUS66_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS66_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS66_ADDR, HWIO_TLMM_GPIO_INTR_STATUS66_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS66_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS66_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS66_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS66_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS66_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS66_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS66_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS66_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS66_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS66_ADDR                                    (TLMM_WEST_REG_BASE            + 0x42010)
#define HWIO_TLMM_GPIO_ID_STATUS66_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS66_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS66_ADDR, HWIO_TLMM_GPIO_ID_STATUS66_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS66_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS66_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS66_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS66_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG66_ADDR                                       (TLMM_WEST_REG_BASE            + 0x42014)
#define HWIO_TLMM_GPIO_LP_CFG66_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG66_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG66_ADDR, HWIO_TLMM_GPIO_LP_CFG66_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG66_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG66_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG66_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG66_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG66_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG66_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG66_IN)
#define HWIO_TLMM_GPIO_LP_CFG66_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG66_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG66_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG66_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG66_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG66_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG66_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG66_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG66_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG66_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG66_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG66_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG66_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG66_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG66_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG66_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG67_ADDR                                          (TLMM_WEST_REG_BASE            + 0x43000)
#define HWIO_TLMM_GPIO_CFG67_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG67_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG67_ADDR, HWIO_TLMM_GPIO_CFG67_RMSK)
#define HWIO_TLMM_GPIO_CFG67_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG67_ADDR, m)
#define HWIO_TLMM_GPIO_CFG67_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG67_ADDR,v)
#define HWIO_TLMM_GPIO_CFG67_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG67_ADDR,m,v,HWIO_TLMM_GPIO_CFG67_IN)
#define HWIO_TLMM_GPIO_CFG67_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG67_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG67_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG67_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG67_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG67_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG67_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG67_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG67_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG67_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG67_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG67_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG67_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG67_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT67_ADDR                                       (TLMM_WEST_REG_BASE            + 0x43004)
#define HWIO_TLMM_GPIO_IN_OUT67_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT67_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT67_ADDR, HWIO_TLMM_GPIO_IN_OUT67_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT67_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT67_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT67_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT67_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT67_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT67_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT67_IN)
#define HWIO_TLMM_GPIO_IN_OUT67_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT67_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT67_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT67_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG67_ADDR                                     (TLMM_WEST_REG_BASE            + 0x43008)
#define HWIO_TLMM_GPIO_INTR_CFG67_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG67_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG67_ADDR, HWIO_TLMM_GPIO_INTR_CFG67_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG67_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG67_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG67_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG67_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG67_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG67_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG67_IN)
#define HWIO_TLMM_GPIO_INTR_CFG67_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG67_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG67_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG67_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG67_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG67_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG67_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG67_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG67_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG67_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG67_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG67_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS67_ADDR                                  (TLMM_WEST_REG_BASE            + 0x4300c)
#define HWIO_TLMM_GPIO_INTR_STATUS67_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS67_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS67_ADDR, HWIO_TLMM_GPIO_INTR_STATUS67_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS67_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS67_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS67_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS67_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS67_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS67_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS67_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS67_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS67_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS67_ADDR                                    (TLMM_WEST_REG_BASE            + 0x43010)
#define HWIO_TLMM_GPIO_ID_STATUS67_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS67_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS67_ADDR, HWIO_TLMM_GPIO_ID_STATUS67_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS67_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS67_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS67_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS67_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG67_ADDR                                       (TLMM_WEST_REG_BASE            + 0x43014)
#define HWIO_TLMM_GPIO_LP_CFG67_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG67_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG67_ADDR, HWIO_TLMM_GPIO_LP_CFG67_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG67_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG67_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG67_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG67_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG67_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG67_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG67_IN)
#define HWIO_TLMM_GPIO_LP_CFG67_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG67_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG67_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG67_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG67_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG67_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG67_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG67_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG67_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG67_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG67_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG67_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG67_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG67_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG67_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG67_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG68_ADDR                                          (TLMM_WEST_REG_BASE            + 0x44000)
#define HWIO_TLMM_GPIO_CFG68_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG68_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG68_ADDR, HWIO_TLMM_GPIO_CFG68_RMSK)
#define HWIO_TLMM_GPIO_CFG68_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG68_ADDR, m)
#define HWIO_TLMM_GPIO_CFG68_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG68_ADDR,v)
#define HWIO_TLMM_GPIO_CFG68_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG68_ADDR,m,v,HWIO_TLMM_GPIO_CFG68_IN)
#define HWIO_TLMM_GPIO_CFG68_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG68_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG68_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG68_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG68_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG68_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG68_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG68_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG68_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG68_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG68_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG68_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG68_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG68_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT68_ADDR                                       (TLMM_WEST_REG_BASE            + 0x44004)
#define HWIO_TLMM_GPIO_IN_OUT68_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT68_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT68_ADDR, HWIO_TLMM_GPIO_IN_OUT68_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT68_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT68_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT68_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT68_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT68_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT68_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT68_IN)
#define HWIO_TLMM_GPIO_IN_OUT68_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT68_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT68_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT68_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG68_ADDR                                     (TLMM_WEST_REG_BASE            + 0x44008)
#define HWIO_TLMM_GPIO_INTR_CFG68_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG68_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG68_ADDR, HWIO_TLMM_GPIO_INTR_CFG68_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG68_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG68_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG68_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG68_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG68_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG68_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG68_IN)
#define HWIO_TLMM_GPIO_INTR_CFG68_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG68_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG68_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG68_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG68_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG68_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG68_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG68_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG68_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG68_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG68_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG68_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS68_ADDR                                  (TLMM_WEST_REG_BASE            + 0x4400c)
#define HWIO_TLMM_GPIO_INTR_STATUS68_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS68_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS68_ADDR, HWIO_TLMM_GPIO_INTR_STATUS68_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS68_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS68_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS68_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS68_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS68_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS68_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS68_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS68_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS68_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS68_ADDR                                    (TLMM_WEST_REG_BASE            + 0x44010)
#define HWIO_TLMM_GPIO_ID_STATUS68_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS68_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS68_ADDR, HWIO_TLMM_GPIO_ID_STATUS68_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS68_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS68_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS68_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS68_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG68_ADDR                                       (TLMM_WEST_REG_BASE            + 0x44014)
#define HWIO_TLMM_GPIO_LP_CFG68_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG68_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG68_ADDR, HWIO_TLMM_GPIO_LP_CFG68_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG68_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG68_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG68_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG68_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG68_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG68_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG68_IN)
#define HWIO_TLMM_GPIO_LP_CFG68_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG68_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG68_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG68_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG68_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG68_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG68_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG68_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG68_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG68_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG68_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG68_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG68_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG68_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG68_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG68_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG69_ADDR                                          (TLMM_WEST_REG_BASE            + 0x45000)
#define HWIO_TLMM_GPIO_CFG69_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG69_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG69_ADDR, HWIO_TLMM_GPIO_CFG69_RMSK)
#define HWIO_TLMM_GPIO_CFG69_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG69_ADDR, m)
#define HWIO_TLMM_GPIO_CFG69_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG69_ADDR,v)
#define HWIO_TLMM_GPIO_CFG69_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG69_ADDR,m,v,HWIO_TLMM_GPIO_CFG69_IN)
#define HWIO_TLMM_GPIO_CFG69_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG69_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG69_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG69_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG69_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG69_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG69_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG69_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG69_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG69_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG69_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG69_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG69_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG69_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT69_ADDR                                       (TLMM_WEST_REG_BASE            + 0x45004)
#define HWIO_TLMM_GPIO_IN_OUT69_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT69_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT69_ADDR, HWIO_TLMM_GPIO_IN_OUT69_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT69_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT69_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT69_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT69_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT69_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT69_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT69_IN)
#define HWIO_TLMM_GPIO_IN_OUT69_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT69_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT69_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT69_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG69_ADDR                                     (TLMM_WEST_REG_BASE            + 0x45008)
#define HWIO_TLMM_GPIO_INTR_CFG69_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG69_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG69_ADDR, HWIO_TLMM_GPIO_INTR_CFG69_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG69_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG69_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG69_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG69_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG69_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG69_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG69_IN)
#define HWIO_TLMM_GPIO_INTR_CFG69_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG69_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG69_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG69_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG69_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG69_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG69_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG69_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG69_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG69_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG69_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG69_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS69_ADDR                                  (TLMM_WEST_REG_BASE            + 0x4500c)
#define HWIO_TLMM_GPIO_INTR_STATUS69_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS69_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS69_ADDR, HWIO_TLMM_GPIO_INTR_STATUS69_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS69_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS69_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS69_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS69_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS69_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS69_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS69_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS69_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS69_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS69_ADDR                                    (TLMM_WEST_REG_BASE            + 0x45010)
#define HWIO_TLMM_GPIO_ID_STATUS69_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS69_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS69_ADDR, HWIO_TLMM_GPIO_ID_STATUS69_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS69_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS69_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS69_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS69_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG69_ADDR                                       (TLMM_WEST_REG_BASE            + 0x45014)
#define HWIO_TLMM_GPIO_LP_CFG69_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG69_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG69_ADDR, HWIO_TLMM_GPIO_LP_CFG69_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG69_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG69_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG69_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG69_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG69_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG69_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG69_IN)
#define HWIO_TLMM_GPIO_LP_CFG69_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG69_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG69_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG69_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG69_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG69_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG69_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG69_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG69_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG69_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG69_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG69_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG69_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG69_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG69_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG69_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG70_ADDR                                          (TLMM_WEST_REG_BASE            + 0x46000)
#define HWIO_TLMM_GPIO_CFG70_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG70_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG70_ADDR, HWIO_TLMM_GPIO_CFG70_RMSK)
#define HWIO_TLMM_GPIO_CFG70_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG70_ADDR, m)
#define HWIO_TLMM_GPIO_CFG70_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG70_ADDR,v)
#define HWIO_TLMM_GPIO_CFG70_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG70_ADDR,m,v,HWIO_TLMM_GPIO_CFG70_IN)
#define HWIO_TLMM_GPIO_CFG70_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG70_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG70_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG70_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG70_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG70_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG70_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG70_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG70_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG70_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG70_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG70_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG70_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG70_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT70_ADDR                                       (TLMM_WEST_REG_BASE            + 0x46004)
#define HWIO_TLMM_GPIO_IN_OUT70_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT70_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT70_ADDR, HWIO_TLMM_GPIO_IN_OUT70_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT70_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT70_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT70_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT70_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT70_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT70_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT70_IN)
#define HWIO_TLMM_GPIO_IN_OUT70_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT70_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT70_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT70_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG70_ADDR                                     (TLMM_WEST_REG_BASE            + 0x46008)
#define HWIO_TLMM_GPIO_INTR_CFG70_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG70_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG70_ADDR, HWIO_TLMM_GPIO_INTR_CFG70_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG70_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG70_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG70_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG70_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG70_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG70_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG70_IN)
#define HWIO_TLMM_GPIO_INTR_CFG70_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG70_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG70_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG70_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG70_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG70_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG70_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG70_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG70_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG70_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG70_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG70_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS70_ADDR                                  (TLMM_WEST_REG_BASE            + 0x4600c)
#define HWIO_TLMM_GPIO_INTR_STATUS70_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS70_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS70_ADDR, HWIO_TLMM_GPIO_INTR_STATUS70_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS70_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS70_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS70_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS70_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS70_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS70_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS70_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS70_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS70_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS70_ADDR                                    (TLMM_WEST_REG_BASE            + 0x46010)
#define HWIO_TLMM_GPIO_ID_STATUS70_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS70_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS70_ADDR, HWIO_TLMM_GPIO_ID_STATUS70_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS70_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS70_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS70_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS70_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG70_ADDR                                       (TLMM_WEST_REG_BASE            + 0x46014)
#define HWIO_TLMM_GPIO_LP_CFG70_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG70_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG70_ADDR, HWIO_TLMM_GPIO_LP_CFG70_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG70_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG70_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG70_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG70_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG70_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG70_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG70_IN)
#define HWIO_TLMM_GPIO_LP_CFG70_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG70_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG70_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG70_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG70_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG70_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG70_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG70_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG70_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG70_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG70_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG70_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG70_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG70_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG70_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG70_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG71_ADDR                                          (TLMM_WEST_REG_BASE            + 0x47000)
#define HWIO_TLMM_GPIO_CFG71_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG71_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG71_ADDR, HWIO_TLMM_GPIO_CFG71_RMSK)
#define HWIO_TLMM_GPIO_CFG71_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG71_ADDR, m)
#define HWIO_TLMM_GPIO_CFG71_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG71_ADDR,v)
#define HWIO_TLMM_GPIO_CFG71_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG71_ADDR,m,v,HWIO_TLMM_GPIO_CFG71_IN)
#define HWIO_TLMM_GPIO_CFG71_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG71_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG71_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG71_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG71_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG71_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG71_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG71_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG71_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG71_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG71_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG71_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG71_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG71_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT71_ADDR                                       (TLMM_WEST_REG_BASE            + 0x47004)
#define HWIO_TLMM_GPIO_IN_OUT71_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT71_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT71_ADDR, HWIO_TLMM_GPIO_IN_OUT71_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT71_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT71_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT71_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT71_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT71_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT71_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT71_IN)
#define HWIO_TLMM_GPIO_IN_OUT71_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT71_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT71_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT71_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG71_ADDR                                     (TLMM_WEST_REG_BASE            + 0x47008)
#define HWIO_TLMM_GPIO_INTR_CFG71_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG71_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG71_ADDR, HWIO_TLMM_GPIO_INTR_CFG71_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG71_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG71_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG71_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG71_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG71_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG71_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG71_IN)
#define HWIO_TLMM_GPIO_INTR_CFG71_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG71_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG71_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG71_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG71_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG71_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG71_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG71_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG71_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG71_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG71_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG71_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS71_ADDR                                  (TLMM_WEST_REG_BASE            + 0x4700c)
#define HWIO_TLMM_GPIO_INTR_STATUS71_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS71_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS71_ADDR, HWIO_TLMM_GPIO_INTR_STATUS71_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS71_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS71_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS71_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS71_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS71_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS71_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS71_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS71_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS71_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS71_ADDR                                    (TLMM_WEST_REG_BASE            + 0x47010)
#define HWIO_TLMM_GPIO_ID_STATUS71_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS71_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS71_ADDR, HWIO_TLMM_GPIO_ID_STATUS71_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS71_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS71_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS71_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS71_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG71_ADDR                                       (TLMM_WEST_REG_BASE            + 0x47014)
#define HWIO_TLMM_GPIO_LP_CFG71_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG71_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG71_ADDR, HWIO_TLMM_GPIO_LP_CFG71_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG71_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG71_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG71_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG71_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG71_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG71_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG71_IN)
#define HWIO_TLMM_GPIO_LP_CFG71_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG71_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG71_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG71_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG71_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG71_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG71_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG71_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG71_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG71_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG71_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG71_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG71_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG71_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG71_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG71_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG80_ADDR                                          (TLMM_WEST_REG_BASE            + 0x50000)
#define HWIO_TLMM_GPIO_CFG80_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG80_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG80_ADDR, HWIO_TLMM_GPIO_CFG80_RMSK)
#define HWIO_TLMM_GPIO_CFG80_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG80_ADDR, m)
#define HWIO_TLMM_GPIO_CFG80_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG80_ADDR,v)
#define HWIO_TLMM_GPIO_CFG80_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG80_ADDR,m,v,HWIO_TLMM_GPIO_CFG80_IN)
#define HWIO_TLMM_GPIO_CFG80_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG80_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG80_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG80_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG80_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG80_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG80_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG80_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG80_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG80_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG80_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG80_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG80_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG80_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT80_ADDR                                       (TLMM_WEST_REG_BASE            + 0x50004)
#define HWIO_TLMM_GPIO_IN_OUT80_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT80_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT80_ADDR, HWIO_TLMM_GPIO_IN_OUT80_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT80_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT80_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT80_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT80_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT80_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT80_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT80_IN)
#define HWIO_TLMM_GPIO_IN_OUT80_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT80_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT80_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT80_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG80_ADDR                                     (TLMM_WEST_REG_BASE            + 0x50008)
#define HWIO_TLMM_GPIO_INTR_CFG80_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG80_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG80_ADDR, HWIO_TLMM_GPIO_INTR_CFG80_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG80_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG80_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG80_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG80_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG80_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG80_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG80_IN)
#define HWIO_TLMM_GPIO_INTR_CFG80_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG80_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG80_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG80_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG80_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG80_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG80_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG80_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG80_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG80_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG80_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG80_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS80_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5000c)
#define HWIO_TLMM_GPIO_INTR_STATUS80_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS80_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS80_ADDR, HWIO_TLMM_GPIO_INTR_STATUS80_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS80_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS80_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS80_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS80_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS80_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS80_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS80_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS80_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS80_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS80_ADDR                                    (TLMM_WEST_REG_BASE            + 0x50010)
#define HWIO_TLMM_GPIO_ID_STATUS80_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS80_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS80_ADDR, HWIO_TLMM_GPIO_ID_STATUS80_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS80_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS80_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS80_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS80_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG80_ADDR                                       (TLMM_WEST_REG_BASE            + 0x50014)
#define HWIO_TLMM_GPIO_LP_CFG80_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG80_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG80_ADDR, HWIO_TLMM_GPIO_LP_CFG80_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG80_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG80_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG80_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG80_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG80_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG80_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG80_IN)
#define HWIO_TLMM_GPIO_LP_CFG80_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG80_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG80_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG80_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG80_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG80_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG80_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG80_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG80_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG80_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG80_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG80_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG80_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG80_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG80_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG80_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG81_ADDR                                          (TLMM_WEST_REG_BASE            + 0x51000)
#define HWIO_TLMM_GPIO_CFG81_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG81_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG81_ADDR, HWIO_TLMM_GPIO_CFG81_RMSK)
#define HWIO_TLMM_GPIO_CFG81_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG81_ADDR, m)
#define HWIO_TLMM_GPIO_CFG81_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG81_ADDR,v)
#define HWIO_TLMM_GPIO_CFG81_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG81_ADDR,m,v,HWIO_TLMM_GPIO_CFG81_IN)
#define HWIO_TLMM_GPIO_CFG81_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG81_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG81_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG81_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG81_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG81_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG81_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG81_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG81_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG81_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG81_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG81_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG81_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG81_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT81_ADDR                                       (TLMM_WEST_REG_BASE            + 0x51004)
#define HWIO_TLMM_GPIO_IN_OUT81_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT81_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT81_ADDR, HWIO_TLMM_GPIO_IN_OUT81_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT81_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT81_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT81_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT81_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT81_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT81_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT81_IN)
#define HWIO_TLMM_GPIO_IN_OUT81_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT81_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT81_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT81_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG81_ADDR                                     (TLMM_WEST_REG_BASE            + 0x51008)
#define HWIO_TLMM_GPIO_INTR_CFG81_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG81_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG81_ADDR, HWIO_TLMM_GPIO_INTR_CFG81_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG81_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG81_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG81_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG81_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG81_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG81_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG81_IN)
#define HWIO_TLMM_GPIO_INTR_CFG81_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG81_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG81_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG81_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG81_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG81_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG81_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG81_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG81_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG81_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG81_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG81_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS81_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5100c)
#define HWIO_TLMM_GPIO_INTR_STATUS81_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS81_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS81_ADDR, HWIO_TLMM_GPIO_INTR_STATUS81_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS81_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS81_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS81_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS81_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS81_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS81_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS81_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS81_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS81_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS81_ADDR                                    (TLMM_WEST_REG_BASE            + 0x51010)
#define HWIO_TLMM_GPIO_ID_STATUS81_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS81_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS81_ADDR, HWIO_TLMM_GPIO_ID_STATUS81_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS81_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS81_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS81_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS81_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG81_ADDR                                       (TLMM_WEST_REG_BASE            + 0x51014)
#define HWIO_TLMM_GPIO_LP_CFG81_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG81_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG81_ADDR, HWIO_TLMM_GPIO_LP_CFG81_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG81_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG81_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG81_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG81_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG81_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG81_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG81_IN)
#define HWIO_TLMM_GPIO_LP_CFG81_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG81_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG81_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG81_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG81_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG81_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG81_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG81_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG81_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG81_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG81_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG81_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG81_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG81_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG81_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG81_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG82_ADDR                                          (TLMM_WEST_REG_BASE            + 0x52000)
#define HWIO_TLMM_GPIO_CFG82_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG82_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG82_ADDR, HWIO_TLMM_GPIO_CFG82_RMSK)
#define HWIO_TLMM_GPIO_CFG82_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG82_ADDR, m)
#define HWIO_TLMM_GPIO_CFG82_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG82_ADDR,v)
#define HWIO_TLMM_GPIO_CFG82_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG82_ADDR,m,v,HWIO_TLMM_GPIO_CFG82_IN)
#define HWIO_TLMM_GPIO_CFG82_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG82_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG82_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG82_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG82_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG82_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG82_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG82_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG82_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG82_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG82_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG82_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG82_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG82_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT82_ADDR                                       (TLMM_WEST_REG_BASE            + 0x52004)
#define HWIO_TLMM_GPIO_IN_OUT82_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT82_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT82_ADDR, HWIO_TLMM_GPIO_IN_OUT82_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT82_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT82_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT82_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT82_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT82_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT82_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT82_IN)
#define HWIO_TLMM_GPIO_IN_OUT82_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT82_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT82_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT82_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG82_ADDR                                     (TLMM_WEST_REG_BASE            + 0x52008)
#define HWIO_TLMM_GPIO_INTR_CFG82_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG82_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG82_ADDR, HWIO_TLMM_GPIO_INTR_CFG82_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG82_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG82_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG82_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG82_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG82_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG82_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG82_IN)
#define HWIO_TLMM_GPIO_INTR_CFG82_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG82_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG82_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG82_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG82_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG82_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG82_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG82_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG82_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG82_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG82_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG82_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS82_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5200c)
#define HWIO_TLMM_GPIO_INTR_STATUS82_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS82_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS82_ADDR, HWIO_TLMM_GPIO_INTR_STATUS82_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS82_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS82_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS82_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS82_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS82_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS82_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS82_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS82_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS82_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS82_ADDR                                    (TLMM_WEST_REG_BASE            + 0x52010)
#define HWIO_TLMM_GPIO_ID_STATUS82_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS82_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS82_ADDR, HWIO_TLMM_GPIO_ID_STATUS82_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS82_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS82_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS82_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS82_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG82_ADDR                                       (TLMM_WEST_REG_BASE            + 0x52014)
#define HWIO_TLMM_GPIO_LP_CFG82_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG82_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG82_ADDR, HWIO_TLMM_GPIO_LP_CFG82_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG82_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG82_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG82_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG82_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG82_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG82_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG82_IN)
#define HWIO_TLMM_GPIO_LP_CFG82_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG82_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG82_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG82_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG82_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG82_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG82_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG82_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG82_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG82_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG82_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG82_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG82_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG82_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG82_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG82_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG83_ADDR                                          (TLMM_WEST_REG_BASE            + 0x53000)
#define HWIO_TLMM_GPIO_CFG83_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG83_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG83_ADDR, HWIO_TLMM_GPIO_CFG83_RMSK)
#define HWIO_TLMM_GPIO_CFG83_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG83_ADDR, m)
#define HWIO_TLMM_GPIO_CFG83_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG83_ADDR,v)
#define HWIO_TLMM_GPIO_CFG83_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG83_ADDR,m,v,HWIO_TLMM_GPIO_CFG83_IN)
#define HWIO_TLMM_GPIO_CFG83_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG83_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG83_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG83_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG83_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG83_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG83_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG83_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG83_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG83_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG83_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG83_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG83_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG83_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT83_ADDR                                       (TLMM_WEST_REG_BASE            + 0x53004)
#define HWIO_TLMM_GPIO_IN_OUT83_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT83_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT83_ADDR, HWIO_TLMM_GPIO_IN_OUT83_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT83_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT83_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT83_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT83_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT83_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT83_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT83_IN)
#define HWIO_TLMM_GPIO_IN_OUT83_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT83_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT83_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT83_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG83_ADDR                                     (TLMM_WEST_REG_BASE            + 0x53008)
#define HWIO_TLMM_GPIO_INTR_CFG83_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG83_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG83_ADDR, HWIO_TLMM_GPIO_INTR_CFG83_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG83_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG83_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG83_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG83_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG83_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG83_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG83_IN)
#define HWIO_TLMM_GPIO_INTR_CFG83_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG83_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG83_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG83_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG83_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG83_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG83_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG83_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG83_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG83_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG83_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG83_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS83_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5300c)
#define HWIO_TLMM_GPIO_INTR_STATUS83_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS83_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS83_ADDR, HWIO_TLMM_GPIO_INTR_STATUS83_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS83_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS83_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS83_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS83_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS83_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS83_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS83_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS83_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS83_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS83_ADDR                                    (TLMM_WEST_REG_BASE            + 0x53010)
#define HWIO_TLMM_GPIO_ID_STATUS83_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS83_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS83_ADDR, HWIO_TLMM_GPIO_ID_STATUS83_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS83_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS83_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS83_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS83_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG83_ADDR                                       (TLMM_WEST_REG_BASE            + 0x53014)
#define HWIO_TLMM_GPIO_LP_CFG83_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG83_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG83_ADDR, HWIO_TLMM_GPIO_LP_CFG83_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG83_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG83_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG83_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG83_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG83_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG83_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG83_IN)
#define HWIO_TLMM_GPIO_LP_CFG83_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG83_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG83_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG83_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG83_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG83_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG83_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG83_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG83_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG83_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG83_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG83_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG83_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG83_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG83_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG83_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG84_ADDR                                          (TLMM_WEST_REG_BASE            + 0x54000)
#define HWIO_TLMM_GPIO_CFG84_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG84_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG84_ADDR, HWIO_TLMM_GPIO_CFG84_RMSK)
#define HWIO_TLMM_GPIO_CFG84_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG84_ADDR, m)
#define HWIO_TLMM_GPIO_CFG84_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG84_ADDR,v)
#define HWIO_TLMM_GPIO_CFG84_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG84_ADDR,m,v,HWIO_TLMM_GPIO_CFG84_IN)
#define HWIO_TLMM_GPIO_CFG84_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG84_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG84_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG84_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG84_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG84_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG84_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG84_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG84_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG84_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG84_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG84_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG84_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG84_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT84_ADDR                                       (TLMM_WEST_REG_BASE            + 0x54004)
#define HWIO_TLMM_GPIO_IN_OUT84_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT84_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT84_ADDR, HWIO_TLMM_GPIO_IN_OUT84_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT84_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT84_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT84_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT84_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT84_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT84_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT84_IN)
#define HWIO_TLMM_GPIO_IN_OUT84_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT84_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT84_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT84_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG84_ADDR                                     (TLMM_WEST_REG_BASE            + 0x54008)
#define HWIO_TLMM_GPIO_INTR_CFG84_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG84_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG84_ADDR, HWIO_TLMM_GPIO_INTR_CFG84_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG84_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG84_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG84_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG84_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG84_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG84_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG84_IN)
#define HWIO_TLMM_GPIO_INTR_CFG84_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG84_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG84_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG84_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG84_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG84_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG84_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG84_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG84_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG84_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG84_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG84_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS84_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5400c)
#define HWIO_TLMM_GPIO_INTR_STATUS84_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS84_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS84_ADDR, HWIO_TLMM_GPIO_INTR_STATUS84_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS84_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS84_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS84_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS84_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS84_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS84_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS84_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS84_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS84_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS84_ADDR                                    (TLMM_WEST_REG_BASE            + 0x54010)
#define HWIO_TLMM_GPIO_ID_STATUS84_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS84_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS84_ADDR, HWIO_TLMM_GPIO_ID_STATUS84_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS84_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS84_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS84_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS84_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG84_ADDR                                       (TLMM_WEST_REG_BASE            + 0x54014)
#define HWIO_TLMM_GPIO_LP_CFG84_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG84_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG84_ADDR, HWIO_TLMM_GPIO_LP_CFG84_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG84_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG84_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG84_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG84_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG84_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG84_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG84_IN)
#define HWIO_TLMM_GPIO_LP_CFG84_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG84_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG84_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG84_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG84_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG84_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG84_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG84_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG84_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG84_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG84_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG84_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG84_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG84_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG84_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG84_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG85_ADDR                                          (TLMM_WEST_REG_BASE            + 0x55000)
#define HWIO_TLMM_GPIO_CFG85_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG85_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG85_ADDR, HWIO_TLMM_GPIO_CFG85_RMSK)
#define HWIO_TLMM_GPIO_CFG85_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG85_ADDR, m)
#define HWIO_TLMM_GPIO_CFG85_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG85_ADDR,v)
#define HWIO_TLMM_GPIO_CFG85_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG85_ADDR,m,v,HWIO_TLMM_GPIO_CFG85_IN)
#define HWIO_TLMM_GPIO_CFG85_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG85_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG85_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG85_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG85_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG85_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG85_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG85_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG85_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG85_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG85_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG85_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG85_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG85_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT85_ADDR                                       (TLMM_WEST_REG_BASE            + 0x55004)
#define HWIO_TLMM_GPIO_IN_OUT85_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT85_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT85_ADDR, HWIO_TLMM_GPIO_IN_OUT85_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT85_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT85_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT85_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT85_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT85_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT85_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT85_IN)
#define HWIO_TLMM_GPIO_IN_OUT85_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT85_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT85_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT85_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG85_ADDR                                     (TLMM_WEST_REG_BASE            + 0x55008)
#define HWIO_TLMM_GPIO_INTR_CFG85_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG85_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG85_ADDR, HWIO_TLMM_GPIO_INTR_CFG85_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG85_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG85_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG85_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG85_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG85_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG85_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG85_IN)
#define HWIO_TLMM_GPIO_INTR_CFG85_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG85_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG85_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG85_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG85_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG85_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG85_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG85_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG85_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG85_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG85_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG85_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS85_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5500c)
#define HWIO_TLMM_GPIO_INTR_STATUS85_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS85_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS85_ADDR, HWIO_TLMM_GPIO_INTR_STATUS85_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS85_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS85_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS85_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS85_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS85_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS85_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS85_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS85_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS85_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS85_ADDR                                    (TLMM_WEST_REG_BASE            + 0x55010)
#define HWIO_TLMM_GPIO_ID_STATUS85_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS85_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS85_ADDR, HWIO_TLMM_GPIO_ID_STATUS85_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS85_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS85_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS85_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS85_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG85_ADDR                                       (TLMM_WEST_REG_BASE            + 0x55014)
#define HWIO_TLMM_GPIO_LP_CFG85_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG85_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG85_ADDR, HWIO_TLMM_GPIO_LP_CFG85_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG85_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG85_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG85_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG85_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG85_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG85_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG85_IN)
#define HWIO_TLMM_GPIO_LP_CFG85_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG85_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG85_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG85_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG85_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG85_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG85_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG85_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG85_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG85_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG85_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG85_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG85_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG85_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG85_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG85_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG86_ADDR                                          (TLMM_WEST_REG_BASE            + 0x56000)
#define HWIO_TLMM_GPIO_CFG86_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG86_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG86_ADDR, HWIO_TLMM_GPIO_CFG86_RMSK)
#define HWIO_TLMM_GPIO_CFG86_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG86_ADDR, m)
#define HWIO_TLMM_GPIO_CFG86_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG86_ADDR,v)
#define HWIO_TLMM_GPIO_CFG86_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG86_ADDR,m,v,HWIO_TLMM_GPIO_CFG86_IN)
#define HWIO_TLMM_GPIO_CFG86_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG86_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG86_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG86_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG86_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG86_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG86_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG86_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG86_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG86_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG86_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG86_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG86_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG86_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT86_ADDR                                       (TLMM_WEST_REG_BASE            + 0x56004)
#define HWIO_TLMM_GPIO_IN_OUT86_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT86_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT86_ADDR, HWIO_TLMM_GPIO_IN_OUT86_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT86_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT86_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT86_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT86_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT86_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT86_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT86_IN)
#define HWIO_TLMM_GPIO_IN_OUT86_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT86_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT86_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT86_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG86_ADDR                                     (TLMM_WEST_REG_BASE            + 0x56008)
#define HWIO_TLMM_GPIO_INTR_CFG86_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG86_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG86_ADDR, HWIO_TLMM_GPIO_INTR_CFG86_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG86_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG86_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG86_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG86_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG86_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG86_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG86_IN)
#define HWIO_TLMM_GPIO_INTR_CFG86_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG86_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG86_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG86_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG86_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG86_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG86_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG86_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG86_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG86_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG86_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG86_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS86_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5600c)
#define HWIO_TLMM_GPIO_INTR_STATUS86_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS86_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS86_ADDR, HWIO_TLMM_GPIO_INTR_STATUS86_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS86_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS86_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS86_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS86_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS86_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS86_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS86_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS86_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS86_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS86_ADDR                                    (TLMM_WEST_REG_BASE            + 0x56010)
#define HWIO_TLMM_GPIO_ID_STATUS86_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS86_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS86_ADDR, HWIO_TLMM_GPIO_ID_STATUS86_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS86_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS86_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS86_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS86_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG86_ADDR                                       (TLMM_WEST_REG_BASE            + 0x56014)
#define HWIO_TLMM_GPIO_LP_CFG86_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG86_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG86_ADDR, HWIO_TLMM_GPIO_LP_CFG86_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG86_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG86_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG86_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG86_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG86_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG86_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG86_IN)
#define HWIO_TLMM_GPIO_LP_CFG86_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG86_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG86_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG86_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG86_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG86_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG86_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG86_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG86_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG86_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG86_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG86_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG86_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG86_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG86_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG86_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG89_ADDR                                          (TLMM_WEST_REG_BASE            + 0x59000)
#define HWIO_TLMM_GPIO_CFG89_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG89_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG89_ADDR, HWIO_TLMM_GPIO_CFG89_RMSK)
#define HWIO_TLMM_GPIO_CFG89_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG89_ADDR, m)
#define HWIO_TLMM_GPIO_CFG89_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG89_ADDR,v)
#define HWIO_TLMM_GPIO_CFG89_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG89_ADDR,m,v,HWIO_TLMM_GPIO_CFG89_IN)
#define HWIO_TLMM_GPIO_CFG89_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG89_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG89_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG89_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG89_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG89_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG89_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG89_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG89_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG89_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG89_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG89_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG89_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG89_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT89_ADDR                                       (TLMM_WEST_REG_BASE            + 0x59004)
#define HWIO_TLMM_GPIO_IN_OUT89_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT89_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT89_ADDR, HWIO_TLMM_GPIO_IN_OUT89_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT89_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT89_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT89_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT89_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT89_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT89_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT89_IN)
#define HWIO_TLMM_GPIO_IN_OUT89_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT89_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT89_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT89_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG89_ADDR                                     (TLMM_WEST_REG_BASE            + 0x59008)
#define HWIO_TLMM_GPIO_INTR_CFG89_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG89_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG89_ADDR, HWIO_TLMM_GPIO_INTR_CFG89_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG89_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG89_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG89_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG89_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG89_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG89_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG89_IN)
#define HWIO_TLMM_GPIO_INTR_CFG89_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG89_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG89_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG89_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG89_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG89_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG89_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG89_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG89_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG89_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG89_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG89_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS89_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5900c)
#define HWIO_TLMM_GPIO_INTR_STATUS89_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS89_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS89_ADDR, HWIO_TLMM_GPIO_INTR_STATUS89_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS89_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS89_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS89_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS89_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS89_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS89_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS89_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS89_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS89_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS89_ADDR                                    (TLMM_WEST_REG_BASE            + 0x59010)
#define HWIO_TLMM_GPIO_ID_STATUS89_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS89_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS89_ADDR, HWIO_TLMM_GPIO_ID_STATUS89_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS89_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS89_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS89_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS89_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG89_ADDR                                       (TLMM_WEST_REG_BASE            + 0x59014)
#define HWIO_TLMM_GPIO_LP_CFG89_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG89_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG89_ADDR, HWIO_TLMM_GPIO_LP_CFG89_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG89_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG89_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG89_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG89_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG89_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG89_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG89_IN)
#define HWIO_TLMM_GPIO_LP_CFG89_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG89_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG89_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG89_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG89_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG89_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG89_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG89_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG89_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG89_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG89_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG89_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG89_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG89_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG89_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG89_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG92_ADDR                                          (TLMM_WEST_REG_BASE            + 0x5c000)
#define HWIO_TLMM_GPIO_CFG92_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG92_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG92_ADDR, HWIO_TLMM_GPIO_CFG92_RMSK)
#define HWIO_TLMM_GPIO_CFG92_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG92_ADDR, m)
#define HWIO_TLMM_GPIO_CFG92_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG92_ADDR,v)
#define HWIO_TLMM_GPIO_CFG92_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG92_ADDR,m,v,HWIO_TLMM_GPIO_CFG92_IN)
#define HWIO_TLMM_GPIO_CFG92_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG92_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG92_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG92_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG92_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG92_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG92_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG92_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG92_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG92_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG92_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG92_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG92_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG92_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT92_ADDR                                       (TLMM_WEST_REG_BASE            + 0x5c004)
#define HWIO_TLMM_GPIO_IN_OUT92_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT92_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT92_ADDR, HWIO_TLMM_GPIO_IN_OUT92_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT92_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT92_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT92_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT92_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT92_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT92_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT92_IN)
#define HWIO_TLMM_GPIO_IN_OUT92_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT92_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT92_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT92_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG92_ADDR                                     (TLMM_WEST_REG_BASE            + 0x5c008)
#define HWIO_TLMM_GPIO_INTR_CFG92_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG92_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG92_ADDR, HWIO_TLMM_GPIO_INTR_CFG92_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG92_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG92_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG92_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG92_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG92_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG92_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG92_IN)
#define HWIO_TLMM_GPIO_INTR_CFG92_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG92_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG92_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG92_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG92_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG92_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG92_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG92_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG92_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG92_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG92_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG92_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS92_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5c00c)
#define HWIO_TLMM_GPIO_INTR_STATUS92_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS92_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS92_ADDR, HWIO_TLMM_GPIO_INTR_STATUS92_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS92_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS92_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS92_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS92_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS92_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS92_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS92_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS92_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS92_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS92_ADDR                                    (TLMM_WEST_REG_BASE            + 0x5c010)
#define HWIO_TLMM_GPIO_ID_STATUS92_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS92_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS92_ADDR, HWIO_TLMM_GPIO_ID_STATUS92_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS92_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS92_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS92_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS92_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG92_ADDR                                       (TLMM_WEST_REG_BASE            + 0x5c014)
#define HWIO_TLMM_GPIO_LP_CFG92_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG92_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG92_ADDR, HWIO_TLMM_GPIO_LP_CFG92_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG92_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG92_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG92_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG92_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG92_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG92_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG92_IN)
#define HWIO_TLMM_GPIO_LP_CFG92_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG92_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG92_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG92_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG92_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG92_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG92_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG92_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG92_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG92_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG92_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG92_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG92_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG92_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG92_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG92_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG93_ADDR                                          (TLMM_WEST_REG_BASE            + 0x5d000)
#define HWIO_TLMM_GPIO_CFG93_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG93_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG93_ADDR, HWIO_TLMM_GPIO_CFG93_RMSK)
#define HWIO_TLMM_GPIO_CFG93_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG93_ADDR, m)
#define HWIO_TLMM_GPIO_CFG93_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG93_ADDR,v)
#define HWIO_TLMM_GPIO_CFG93_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG93_ADDR,m,v,HWIO_TLMM_GPIO_CFG93_IN)
#define HWIO_TLMM_GPIO_CFG93_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG93_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG93_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG93_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG93_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG93_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG93_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG93_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG93_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG93_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG93_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG93_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG93_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG93_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT93_ADDR                                       (TLMM_WEST_REG_BASE            + 0x5d004)
#define HWIO_TLMM_GPIO_IN_OUT93_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT93_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT93_ADDR, HWIO_TLMM_GPIO_IN_OUT93_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT93_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT93_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT93_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT93_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT93_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT93_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT93_IN)
#define HWIO_TLMM_GPIO_IN_OUT93_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT93_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT93_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT93_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG93_ADDR                                     (TLMM_WEST_REG_BASE            + 0x5d008)
#define HWIO_TLMM_GPIO_INTR_CFG93_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG93_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG93_ADDR, HWIO_TLMM_GPIO_INTR_CFG93_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG93_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG93_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG93_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG93_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG93_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG93_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG93_IN)
#define HWIO_TLMM_GPIO_INTR_CFG93_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG93_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG93_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG93_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG93_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG93_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG93_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG93_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG93_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG93_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG93_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG93_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS93_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5d00c)
#define HWIO_TLMM_GPIO_INTR_STATUS93_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS93_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS93_ADDR, HWIO_TLMM_GPIO_INTR_STATUS93_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS93_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS93_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS93_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS93_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS93_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS93_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS93_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS93_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS93_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS93_ADDR                                    (TLMM_WEST_REG_BASE            + 0x5d010)
#define HWIO_TLMM_GPIO_ID_STATUS93_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS93_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS93_ADDR, HWIO_TLMM_GPIO_ID_STATUS93_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS93_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS93_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS93_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS93_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG93_ADDR                                       (TLMM_WEST_REG_BASE            + 0x5d014)
#define HWIO_TLMM_GPIO_LP_CFG93_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG93_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG93_ADDR, HWIO_TLMM_GPIO_LP_CFG93_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG93_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG93_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG93_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG93_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG93_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG93_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG93_IN)
#define HWIO_TLMM_GPIO_LP_CFG93_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG93_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG93_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG93_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG93_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG93_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG93_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG93_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG93_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG93_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG93_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG93_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG93_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG93_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG93_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG93_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG94_ADDR                                          (TLMM_WEST_REG_BASE            + 0x5e000)
#define HWIO_TLMM_GPIO_CFG94_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG94_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG94_ADDR, HWIO_TLMM_GPIO_CFG94_RMSK)
#define HWIO_TLMM_GPIO_CFG94_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG94_ADDR, m)
#define HWIO_TLMM_GPIO_CFG94_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG94_ADDR,v)
#define HWIO_TLMM_GPIO_CFG94_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG94_ADDR,m,v,HWIO_TLMM_GPIO_CFG94_IN)
#define HWIO_TLMM_GPIO_CFG94_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG94_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG94_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG94_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG94_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG94_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG94_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG94_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG94_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG94_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG94_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG94_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG94_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG94_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT94_ADDR                                       (TLMM_WEST_REG_BASE            + 0x5e004)
#define HWIO_TLMM_GPIO_IN_OUT94_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT94_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT94_ADDR, HWIO_TLMM_GPIO_IN_OUT94_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT94_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT94_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT94_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT94_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT94_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT94_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT94_IN)
#define HWIO_TLMM_GPIO_IN_OUT94_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT94_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT94_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT94_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG94_ADDR                                     (TLMM_WEST_REG_BASE            + 0x5e008)
#define HWIO_TLMM_GPIO_INTR_CFG94_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG94_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG94_ADDR, HWIO_TLMM_GPIO_INTR_CFG94_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG94_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG94_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG94_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG94_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG94_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG94_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG94_IN)
#define HWIO_TLMM_GPIO_INTR_CFG94_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG94_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG94_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG94_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG94_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG94_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG94_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG94_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG94_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG94_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG94_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG94_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS94_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5e00c)
#define HWIO_TLMM_GPIO_INTR_STATUS94_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS94_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS94_ADDR, HWIO_TLMM_GPIO_INTR_STATUS94_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS94_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS94_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS94_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS94_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS94_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS94_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS94_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS94_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS94_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS94_ADDR                                    (TLMM_WEST_REG_BASE            + 0x5e010)
#define HWIO_TLMM_GPIO_ID_STATUS94_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS94_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS94_ADDR, HWIO_TLMM_GPIO_ID_STATUS94_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS94_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS94_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS94_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS94_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG94_ADDR                                       (TLMM_WEST_REG_BASE            + 0x5e014)
#define HWIO_TLMM_GPIO_LP_CFG94_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG94_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG94_ADDR, HWIO_TLMM_GPIO_LP_CFG94_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG94_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG94_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG94_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG94_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG94_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG94_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG94_IN)
#define HWIO_TLMM_GPIO_LP_CFG94_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG94_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG94_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG94_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG94_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG94_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG94_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG94_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG94_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG94_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG94_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG94_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG94_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG94_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG94_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG94_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG95_ADDR                                          (TLMM_WEST_REG_BASE            + 0x5f000)
#define HWIO_TLMM_GPIO_CFG95_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG95_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG95_ADDR, HWIO_TLMM_GPIO_CFG95_RMSK)
#define HWIO_TLMM_GPIO_CFG95_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG95_ADDR, m)
#define HWIO_TLMM_GPIO_CFG95_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG95_ADDR,v)
#define HWIO_TLMM_GPIO_CFG95_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG95_ADDR,m,v,HWIO_TLMM_GPIO_CFG95_IN)
#define HWIO_TLMM_GPIO_CFG95_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG95_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG95_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG95_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG95_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG95_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG95_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG95_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG95_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG95_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG95_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG95_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG95_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG95_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT95_ADDR                                       (TLMM_WEST_REG_BASE            + 0x5f004)
#define HWIO_TLMM_GPIO_IN_OUT95_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT95_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT95_ADDR, HWIO_TLMM_GPIO_IN_OUT95_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT95_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT95_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT95_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT95_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT95_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT95_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT95_IN)
#define HWIO_TLMM_GPIO_IN_OUT95_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT95_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT95_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT95_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG95_ADDR                                     (TLMM_WEST_REG_BASE            + 0x5f008)
#define HWIO_TLMM_GPIO_INTR_CFG95_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG95_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG95_ADDR, HWIO_TLMM_GPIO_INTR_CFG95_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG95_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG95_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG95_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG95_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG95_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG95_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG95_IN)
#define HWIO_TLMM_GPIO_INTR_CFG95_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG95_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG95_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG95_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG95_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG95_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG95_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG95_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG95_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG95_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG95_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG95_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS95_ADDR                                  (TLMM_WEST_REG_BASE            + 0x5f00c)
#define HWIO_TLMM_GPIO_INTR_STATUS95_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS95_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS95_ADDR, HWIO_TLMM_GPIO_INTR_STATUS95_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS95_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS95_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS95_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS95_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS95_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS95_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS95_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS95_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS95_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS95_ADDR                                    (TLMM_WEST_REG_BASE            + 0x5f010)
#define HWIO_TLMM_GPIO_ID_STATUS95_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS95_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS95_ADDR, HWIO_TLMM_GPIO_ID_STATUS95_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS95_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS95_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS95_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS95_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG95_ADDR                                       (TLMM_WEST_REG_BASE            + 0x5f014)
#define HWIO_TLMM_GPIO_LP_CFG95_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG95_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG95_ADDR, HWIO_TLMM_GPIO_LP_CFG95_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG95_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG95_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG95_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG95_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG95_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG95_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG95_IN)
#define HWIO_TLMM_GPIO_LP_CFG95_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG95_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG95_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG95_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG95_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG95_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG95_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG95_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG95_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG95_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG95_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG95_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG95_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG95_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG95_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG95_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG96_ADDR                                          (TLMM_WEST_REG_BASE            + 0x60000)
#define HWIO_TLMM_GPIO_CFG96_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG96_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG96_ADDR, HWIO_TLMM_GPIO_CFG96_RMSK)
#define HWIO_TLMM_GPIO_CFG96_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG96_ADDR, m)
#define HWIO_TLMM_GPIO_CFG96_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG96_ADDR,v)
#define HWIO_TLMM_GPIO_CFG96_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG96_ADDR,m,v,HWIO_TLMM_GPIO_CFG96_IN)
#define HWIO_TLMM_GPIO_CFG96_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG96_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG96_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG96_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG96_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG96_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG96_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG96_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG96_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG96_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG96_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG96_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG96_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG96_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT96_ADDR                                       (TLMM_WEST_REG_BASE            + 0x60004)
#define HWIO_TLMM_GPIO_IN_OUT96_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT96_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT96_ADDR, HWIO_TLMM_GPIO_IN_OUT96_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT96_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT96_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT96_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT96_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT96_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT96_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT96_IN)
#define HWIO_TLMM_GPIO_IN_OUT96_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT96_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT96_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT96_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG96_ADDR                                     (TLMM_WEST_REG_BASE            + 0x60008)
#define HWIO_TLMM_GPIO_INTR_CFG96_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG96_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG96_ADDR, HWIO_TLMM_GPIO_INTR_CFG96_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG96_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG96_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG96_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG96_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG96_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG96_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG96_IN)
#define HWIO_TLMM_GPIO_INTR_CFG96_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG96_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG96_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG96_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG96_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG96_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG96_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG96_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG96_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG96_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG96_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG96_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS96_ADDR                                  (TLMM_WEST_REG_BASE            + 0x6000c)
#define HWIO_TLMM_GPIO_INTR_STATUS96_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS96_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS96_ADDR, HWIO_TLMM_GPIO_INTR_STATUS96_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS96_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS96_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS96_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS96_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS96_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS96_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS96_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS96_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS96_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS96_ADDR                                    (TLMM_WEST_REG_BASE            + 0x60010)
#define HWIO_TLMM_GPIO_ID_STATUS96_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS96_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS96_ADDR, HWIO_TLMM_GPIO_ID_STATUS96_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS96_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS96_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS96_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS96_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG96_ADDR                                       (TLMM_WEST_REG_BASE            + 0x60014)
#define HWIO_TLMM_GPIO_LP_CFG96_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG96_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG96_ADDR, HWIO_TLMM_GPIO_LP_CFG96_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG96_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG96_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG96_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG96_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG96_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG96_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG96_IN)
#define HWIO_TLMM_GPIO_LP_CFG96_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG96_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG96_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG96_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG96_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG96_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG96_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG96_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG96_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG96_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG96_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG96_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG96_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG96_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG96_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG96_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_GPIO_CFG97_ADDR                                          (TLMM_WEST_REG_BASE            + 0x61000)
#define HWIO_TLMM_GPIO_CFG97_RMSK                                              0x1fff
#define HWIO_TLMM_GPIO_CFG97_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_CFG97_ADDR, HWIO_TLMM_GPIO_CFG97_RMSK)
#define HWIO_TLMM_GPIO_CFG97_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_CFG97_ADDR, m)
#define HWIO_TLMM_GPIO_CFG97_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_CFG97_ADDR,v)
#define HWIO_TLMM_GPIO_CFG97_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_CFG97_ADDR,m,v,HWIO_TLMM_GPIO_CFG97_IN)
#define HWIO_TLMM_GPIO_CFG97_EGPIO_ENABLE_BMSK                                 0x1000
#define HWIO_TLMM_GPIO_CFG97_EGPIO_ENABLE_SHFT                                     12
#define HWIO_TLMM_GPIO_CFG97_EGPIO_PRESENT_BMSK                                 0x800
#define HWIO_TLMM_GPIO_CFG97_EGPIO_PRESENT_SHFT                                    11
#define HWIO_TLMM_GPIO_CFG97_GPIO_HIHYS_EN_BMSK                                 0x400
#define HWIO_TLMM_GPIO_CFG97_GPIO_HIHYS_EN_SHFT                                    10
#define HWIO_TLMM_GPIO_CFG97_GPIO_OE_BMSK                                       0x200
#define HWIO_TLMM_GPIO_CFG97_GPIO_OE_SHFT                                           9
#define HWIO_TLMM_GPIO_CFG97_DRV_STRENGTH_BMSK                                  0x1c0
#define HWIO_TLMM_GPIO_CFG97_DRV_STRENGTH_SHFT                                      6
#define HWIO_TLMM_GPIO_CFG97_FUNC_SEL_BMSK                                       0x3c
#define HWIO_TLMM_GPIO_CFG97_FUNC_SEL_SHFT                                          2
#define HWIO_TLMM_GPIO_CFG97_GPIO_PULL_BMSK                                       0x3
#define HWIO_TLMM_GPIO_CFG97_GPIO_PULL_SHFT                                         0

#define HWIO_TLMM_GPIO_IN_OUT97_ADDR                                       (TLMM_WEST_REG_BASE            + 0x61004)
#define HWIO_TLMM_GPIO_IN_OUT97_RMSK                                              0x3
#define HWIO_TLMM_GPIO_IN_OUT97_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT97_ADDR, HWIO_TLMM_GPIO_IN_OUT97_RMSK)
#define HWIO_TLMM_GPIO_IN_OUT97_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_IN_OUT97_ADDR, m)
#define HWIO_TLMM_GPIO_IN_OUT97_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_IN_OUT97_ADDR,v)
#define HWIO_TLMM_GPIO_IN_OUT97_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_IN_OUT97_ADDR,m,v,HWIO_TLMM_GPIO_IN_OUT97_IN)
#define HWIO_TLMM_GPIO_IN_OUT97_GPIO_OUT_BMSK                                     0x2
#define HWIO_TLMM_GPIO_IN_OUT97_GPIO_OUT_SHFT                                       1
#define HWIO_TLMM_GPIO_IN_OUT97_GPIO_IN_BMSK                                      0x1
#define HWIO_TLMM_GPIO_IN_OUT97_GPIO_IN_SHFT                                        0

#define HWIO_TLMM_GPIO_INTR_CFG97_ADDR                                     (TLMM_WEST_REG_BASE            + 0x61008)
#define HWIO_TLMM_GPIO_INTR_CFG97_RMSK                                          0x1ff
#define HWIO_TLMM_GPIO_INTR_CFG97_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG97_ADDR, HWIO_TLMM_GPIO_INTR_CFG97_RMSK)
#define HWIO_TLMM_GPIO_INTR_CFG97_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_CFG97_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_CFG97_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_CFG97_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_CFG97_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_CFG97_ADDR,m,v,HWIO_TLMM_GPIO_INTR_CFG97_IN)
#define HWIO_TLMM_GPIO_INTR_CFG97_DIR_CONN_EN_BMSK                              0x100
#define HWIO_TLMM_GPIO_INTR_CFG97_DIR_CONN_EN_SHFT                                  8
#define HWIO_TLMM_GPIO_INTR_CFG97_TARGET_PROC_BMSK                               0xe0
#define HWIO_TLMM_GPIO_INTR_CFG97_TARGET_PROC_SHFT                                  5
#define HWIO_TLMM_GPIO_INTR_CFG97_INTR_RAW_STATUS_EN_BMSK                        0x10
#define HWIO_TLMM_GPIO_INTR_CFG97_INTR_RAW_STATUS_EN_SHFT                           4
#define HWIO_TLMM_GPIO_INTR_CFG97_INTR_DECT_CTL_BMSK                              0xc
#define HWIO_TLMM_GPIO_INTR_CFG97_INTR_DECT_CTL_SHFT                                2
#define HWIO_TLMM_GPIO_INTR_CFG97_INTR_POL_CTL_BMSK                               0x2
#define HWIO_TLMM_GPIO_INTR_CFG97_INTR_POL_CTL_SHFT                                 1
#define HWIO_TLMM_GPIO_INTR_CFG97_INTR_ENABLE_BMSK                                0x1
#define HWIO_TLMM_GPIO_INTR_CFG97_INTR_ENABLE_SHFT                                  0

#define HWIO_TLMM_GPIO_INTR_STATUS97_ADDR                                  (TLMM_WEST_REG_BASE            + 0x6100c)
#define HWIO_TLMM_GPIO_INTR_STATUS97_RMSK                                         0x1
#define HWIO_TLMM_GPIO_INTR_STATUS97_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS97_ADDR, HWIO_TLMM_GPIO_INTR_STATUS97_RMSK)
#define HWIO_TLMM_GPIO_INTR_STATUS97_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_INTR_STATUS97_ADDR, m)
#define HWIO_TLMM_GPIO_INTR_STATUS97_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_INTR_STATUS97_ADDR,v)
#define HWIO_TLMM_GPIO_INTR_STATUS97_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_INTR_STATUS97_ADDR,m,v,HWIO_TLMM_GPIO_INTR_STATUS97_IN)
#define HWIO_TLMM_GPIO_INTR_STATUS97_INTR_STATUS_BMSK                             0x1
#define HWIO_TLMM_GPIO_INTR_STATUS97_INTR_STATUS_SHFT                               0

#define HWIO_TLMM_GPIO_ID_STATUS97_ADDR                                    (TLMM_WEST_REG_BASE            + 0x61010)
#define HWIO_TLMM_GPIO_ID_STATUS97_RMSK                                           0x1
#define HWIO_TLMM_GPIO_ID_STATUS97_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS97_ADDR, HWIO_TLMM_GPIO_ID_STATUS97_RMSK)
#define HWIO_TLMM_GPIO_ID_STATUS97_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_ID_STATUS97_ADDR, m)
#define HWIO_TLMM_GPIO_ID_STATUS97_GPIO_ID_STATUS_BMSK                            0x1
#define HWIO_TLMM_GPIO_ID_STATUS97_GPIO_ID_STATUS_SHFT                              0

#define HWIO_TLMM_GPIO_LP_CFG97_ADDR                                       (TLMM_WEST_REG_BASE            + 0x61014)
#define HWIO_TLMM_GPIO_LP_CFG97_RMSK                                           0x3fff
#define HWIO_TLMM_GPIO_LP_CFG97_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG97_ADDR, HWIO_TLMM_GPIO_LP_CFG97_RMSK)
#define HWIO_TLMM_GPIO_LP_CFG97_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_LP_CFG97_ADDR, m)
#define HWIO_TLMM_GPIO_LP_CFG97_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_LP_CFG97_ADDR,v)
#define HWIO_TLMM_GPIO_LP_CFG97_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_LP_CFG97_ADDR,m,v,HWIO_TLMM_GPIO_LP_CFG97_IN)
#define HWIO_TLMM_GPIO_LP_CFG97_GPIO_VALID_BMSK                                0x2000
#define HWIO_TLMM_GPIO_LP_CFG97_GPIO_VALID_SHFT                                    13
#define HWIO_TLMM_GPIO_LP_CFG97_EGPIO_ENABLE_BMSK                              0x1000
#define HWIO_TLMM_GPIO_LP_CFG97_EGPIO_ENABLE_SHFT                                  12
#define HWIO_TLMM_GPIO_LP_CFG97_EGPIO_PRESENT_BMSK                              0x800
#define HWIO_TLMM_GPIO_LP_CFG97_EGPIO_PRESENT_SHFT                                 11
#define HWIO_TLMM_GPIO_LP_CFG97_GPIO_OUT_BMSK                                   0x400
#define HWIO_TLMM_GPIO_LP_CFG97_GPIO_OUT_SHFT                                      10
#define HWIO_TLMM_GPIO_LP_CFG97_GPIO_OE_BMSK                                    0x200
#define HWIO_TLMM_GPIO_LP_CFG97_GPIO_OE_SHFT                                        9
#define HWIO_TLMM_GPIO_LP_CFG97_DRV_STRENGTH_BMSK                               0x1c0
#define HWIO_TLMM_GPIO_LP_CFG97_DRV_STRENGTH_SHFT                                   6
#define HWIO_TLMM_GPIO_LP_CFG97_FUNC_SEL_BMSK                                    0x3c
#define HWIO_TLMM_GPIO_LP_CFG97_FUNC_SEL_SHFT                                       2
#define HWIO_TLMM_GPIO_LP_CFG97_GPIO_PULL_BMSK                                    0x3
#define HWIO_TLMM_GPIO_LP_CFG97_GPIO_PULL_SHFT                                      0

#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_ADDR                            (TLMM_WEST_REG_BASE            + 0x71000)
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_RMSK                             0x1ffffff
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_IN                    \
                in_dword_masked(HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_ADDR, HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_RMSK)
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_INM(m)            \
                in_dword_masked(HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_ADDR, m)
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_OUT(v)            \
                out_dword(HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_ADDR,v)
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_ADDR,m,v,HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_IN)
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_97_BMSK                     0x1000000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_97_SHFT                            24
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_96_BMSK                      0x800000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_96_SHFT                            23
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_95_BMSK                      0x400000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_95_SHFT                            22
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_94_BMSK                      0x200000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_94_SHFT                            21
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_93_BMSK                      0x100000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_93_SHFT                            20
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_89_BMSK                       0x80000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_89_SHFT                            19
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_71_BMSK                       0x40000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_71_SHFT                            18
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_85_BMSK                       0x20000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_85_SHFT                            17
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_84_BMSK                       0x10000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_84_SHFT                            16
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_83_BMSK                        0x8000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_83_SHFT                            15
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_81_BMSK                        0x4000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_81_SHFT                            14
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_80_BMSK                        0x2000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_80_SHFT                            13
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_70_BMSK                        0x1000
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_70_SHFT                            12
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_69_BMSK                         0x800
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_69_SHFT                            11
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_67_BMSK                         0x400
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_67_SHFT                            10
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_66_BMSK                         0x200
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_66_SHFT                             9
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_65_BMSK                         0x100
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_65_SHFT                             8
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_17_BMSK                          0x80
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_17_SHFT                             7
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_14_BMSK                          0x40
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_14_SHFT                             6
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_13_BMSK                          0x20
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_13_SHFT                             5
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_6_BMSK                           0x10
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_6_SHFT                              4
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_4_BMSK                            0x8
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_4_SHFT                              3
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_3_BMSK                            0x4
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_3_SHFT                              2
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_0_BMSK                            0x2
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_GPIO_0_SHFT                              1
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_SDC1_DATA_1_BMSK                       0x1
#define HWIO_TLMM_WEST_MPM_WAKEUP_INT_EN_0_SDC1_DATA_1_SHFT                         0

#define HWIO_TLMM_WEST_CLK_GATE_EN_ADDR                                    (TLMM_WEST_REG_BASE            + 0x72000)
#define HWIO_TLMM_WEST_CLK_GATE_EN_RMSK                                           0x7
#define HWIO_TLMM_WEST_CLK_GATE_EN_IN                    \
                in_dword_masked(HWIO_TLMM_WEST_CLK_GATE_EN_ADDR, HWIO_TLMM_WEST_CLK_GATE_EN_RMSK)
#define HWIO_TLMM_WEST_CLK_GATE_EN_INM(m)            \
                in_dword_masked(HWIO_TLMM_WEST_CLK_GATE_EN_ADDR, m)
#define HWIO_TLMM_WEST_CLK_GATE_EN_OUT(v)            \
                out_dword(HWIO_TLMM_WEST_CLK_GATE_EN_ADDR,v)
#define HWIO_TLMM_WEST_CLK_GATE_EN_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_WEST_CLK_GATE_EN_ADDR,m,v,HWIO_TLMM_WEST_CLK_GATE_EN_IN)
#define HWIO_TLMM_WEST_CLK_GATE_EN_AHB_HCLK_EN_BMSK                               0x4
#define HWIO_TLMM_WEST_CLK_GATE_EN_AHB_HCLK_EN_SHFT                                 2
#define HWIO_TLMM_WEST_CLK_GATE_EN_SUMMARY_INTR_EN_BMSK                           0x2
#define HWIO_TLMM_WEST_CLK_GATE_EN_SUMMARY_INTR_EN_SHFT                             1
#define HWIO_TLMM_WEST_CLK_GATE_EN_CRIF_READ_EN_BMSK                              0x1
#define HWIO_TLMM_WEST_CLK_GATE_EN_CRIF_READ_EN_SHFT                                0

#define HWIO_TLMM_WEST_IE_CTRL_DISABLE_ADDR                                (TLMM_WEST_REG_BASE            + 0x72004)
#define HWIO_TLMM_WEST_IE_CTRL_DISABLE_RMSK                                       0x1
#define HWIO_TLMM_WEST_IE_CTRL_DISABLE_IN                    \
                in_dword_masked(HWIO_TLMM_WEST_IE_CTRL_DISABLE_ADDR, HWIO_TLMM_WEST_IE_CTRL_DISABLE_RMSK)
#define HWIO_TLMM_WEST_IE_CTRL_DISABLE_INM(m)            \
                in_dword_masked(HWIO_TLMM_WEST_IE_CTRL_DISABLE_ADDR, m)
#define HWIO_TLMM_WEST_IE_CTRL_DISABLE_OUT(v)            \
                out_dword(HWIO_TLMM_WEST_IE_CTRL_DISABLE_ADDR,v)
#define HWIO_TLMM_WEST_IE_CTRL_DISABLE_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_WEST_IE_CTRL_DISABLE_ADDR,m,v,HWIO_TLMM_WEST_IE_CTRL_DISABLE_IN)
#define HWIO_TLMM_WEST_IE_CTRL_DISABLE_IE_CTRL_DISABLE_BMSK                       0x1
#define HWIO_TLMM_WEST_IE_CTRL_DISABLE_IE_CTRL_DISABLE_SHFT                         0

#define HWIO_TLMM_INT_JTAG_CTL_ADDR                                        (TLMM_WEST_REG_BASE            + 0x73000)
#define HWIO_TLMM_INT_JTAG_CTL_RMSK                                               0x1
#define HWIO_TLMM_INT_JTAG_CTL_IN                    \
                in_dword_masked(HWIO_TLMM_INT_JTAG_CTL_ADDR, HWIO_TLMM_INT_JTAG_CTL_RMSK)
#define HWIO_TLMM_INT_JTAG_CTL_INM(m)            \
                in_dword_masked(HWIO_TLMM_INT_JTAG_CTL_ADDR, m)
#define HWIO_TLMM_INT_JTAG_CTL_OUT(v)            \
                out_dword(HWIO_TLMM_INT_JTAG_CTL_ADDR,v)
#define HWIO_TLMM_INT_JTAG_CTL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_INT_JTAG_CTL_ADDR,m,v,HWIO_TLMM_INT_JTAG_CTL_IN)
#define HWIO_TLMM_INT_JTAG_CTL_TAP_SEL_BMSK                                       0x1
#define HWIO_TLMM_INT_JTAG_CTL_TAP_SEL_SHFT                                         0

#define HWIO_TLMM_DBG_BUS_OUT_SEL_ADDR                                     (TLMM_WEST_REG_BASE            + 0x73008)
#define HWIO_TLMM_DBG_BUS_OUT_SEL_RMSK                                            0x3
#define HWIO_TLMM_DBG_BUS_OUT_SEL_IN                    \
                in_dword_masked(HWIO_TLMM_DBG_BUS_OUT_SEL_ADDR, HWIO_TLMM_DBG_BUS_OUT_SEL_RMSK)
#define HWIO_TLMM_DBG_BUS_OUT_SEL_INM(m)            \
                in_dword_masked(HWIO_TLMM_DBG_BUS_OUT_SEL_ADDR, m)
#define HWIO_TLMM_DBG_BUS_OUT_SEL_OUT(v)            \
                out_dword(HWIO_TLMM_DBG_BUS_OUT_SEL_ADDR,v)
#define HWIO_TLMM_DBG_BUS_OUT_SEL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_DBG_BUS_OUT_SEL_ADDR,m,v,HWIO_TLMM_DBG_BUS_OUT_SEL_IN)
#define HWIO_TLMM_DBG_BUS_OUT_SEL_COPY_SEL_BMSK                                   0x3
#define HWIO_TLMM_DBG_BUS_OUT_SEL_COPY_SEL_SHFT                                     0

#define HWIO_TLMM_CHIP_MODE_ADDR                                           (TLMM_WEST_REG_BASE            + 0x7300c)
#define HWIO_TLMM_CHIP_MODE_RMSK                                                  0x3
#define HWIO_TLMM_CHIP_MODE_IN                    \
                in_dword_masked(HWIO_TLMM_CHIP_MODE_ADDR, HWIO_TLMM_CHIP_MODE_RMSK)
#define HWIO_TLMM_CHIP_MODE_INM(m)            \
                in_dword_masked(HWIO_TLMM_CHIP_MODE_ADDR, m)
#define HWIO_TLMM_CHIP_MODE_MODE1_PIN_BMSK                                        0x2
#define HWIO_TLMM_CHIP_MODE_MODE1_PIN_SHFT                                          1
#define HWIO_TLMM_CHIP_MODE_MODE0_PIN_BMSK                                        0x1
#define HWIO_TLMM_CHIP_MODE_MODE0_PIN_SHFT                                          0

#define HWIO_TLMM_PERIPH_CHAR_TEST_MODE_ADDR                               (TLMM_WEST_REG_BASE            + 0x73014)
#define HWIO_TLMM_PERIPH_CHAR_TEST_MODE_RMSK                                      0x1
#define HWIO_TLMM_PERIPH_CHAR_TEST_MODE_IN                    \
                in_dword_masked(HWIO_TLMM_PERIPH_CHAR_TEST_MODE_ADDR, HWIO_TLMM_PERIPH_CHAR_TEST_MODE_RMSK)
#define HWIO_TLMM_PERIPH_CHAR_TEST_MODE_INM(m)            \
                in_dword_masked(HWIO_TLMM_PERIPH_CHAR_TEST_MODE_ADDR, m)
#define HWIO_TLMM_PERIPH_CHAR_TEST_MODE_OUT(v)            \
                out_dword(HWIO_TLMM_PERIPH_CHAR_TEST_MODE_ADDR,v)
#define HWIO_TLMM_PERIPH_CHAR_TEST_MODE_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_PERIPH_CHAR_TEST_MODE_ADDR,m,v,HWIO_TLMM_PERIPH_CHAR_TEST_MODE_IN)
#define HWIO_TLMM_PERIPH_CHAR_TEST_MODE_CHAR_TEST_MODE_BMSK                       0x1
#define HWIO_TLMM_PERIPH_CHAR_TEST_MODE_CHAR_TEST_MODE_SHFT                         0

#define HWIO_TLMM_DBG_BUS_OUT_ADDR                                         (TLMM_WEST_REG_BASE            + 0x73018)
#define HWIO_TLMM_DBG_BUS_OUT_RMSK                                         0xffffffff
#define HWIO_TLMM_DBG_BUS_OUT_IN                    \
                in_dword_masked(HWIO_TLMM_DBG_BUS_OUT_ADDR, HWIO_TLMM_DBG_BUS_OUT_RMSK)
#define HWIO_TLMM_DBG_BUS_OUT_INM(m)            \
                in_dword_masked(HWIO_TLMM_DBG_BUS_OUT_ADDR, m)
#define HWIO_TLMM_DBG_BUS_OUT_OUT(v)            \
                out_dword(HWIO_TLMM_DBG_BUS_OUT_ADDR,v)
#define HWIO_TLMM_DBG_BUS_OUT_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_DBG_BUS_OUT_ADDR,m,v,HWIO_TLMM_DBG_BUS_OUT_IN)
#define HWIO_TLMM_DBG_BUS_OUT_DBG_BUS_OUT_BMSK                             0xffffffff
#define HWIO_TLMM_DBG_BUS_OUT_DBG_BUS_OUT_SHFT                                      0

#define HWIO_TLMM_DBG_BUS_EN_ADDR                                          (TLMM_WEST_REG_BASE            + 0x7301c)
#define HWIO_TLMM_DBG_BUS_EN_RMSK                                                 0x1
#define HWIO_TLMM_DBG_BUS_EN_IN                    \
                in_dword_masked(HWIO_TLMM_DBG_BUS_EN_ADDR, HWIO_TLMM_DBG_BUS_EN_RMSK)
#define HWIO_TLMM_DBG_BUS_EN_INM(m)            \
                in_dword_masked(HWIO_TLMM_DBG_BUS_EN_ADDR, m)
#define HWIO_TLMM_DBG_BUS_EN_OUT(v)            \
                out_dword(HWIO_TLMM_DBG_BUS_EN_ADDR,v)
#define HWIO_TLMM_DBG_BUS_EN_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_DBG_BUS_EN_ADDR,m,v,HWIO_TLMM_DBG_BUS_EN_IN)
#define HWIO_TLMM_DBG_BUS_EN_DBG_BUS_ENABLE_BMSK                                  0x1
#define HWIO_TLMM_DBG_BUS_EN_DBG_BUS_ENABLE_SHFT                                    0

#define HWIO_TLMM_DBG_BUS_READ_ADDR                                        (TLMM_WEST_REG_BASE            + 0x73020)
#define HWIO_TLMM_DBG_BUS_READ_RMSK                                        0xffffffff
#define HWIO_TLMM_DBG_BUS_READ_IN                    \
                in_dword_masked(HWIO_TLMM_DBG_BUS_READ_ADDR, HWIO_TLMM_DBG_BUS_READ_RMSK)
#define HWIO_TLMM_DBG_BUS_READ_INM(m)            \
                in_dword_masked(HWIO_TLMM_DBG_BUS_READ_ADDR, m)
#define HWIO_TLMM_DBG_BUS_READ_DBG_BUS_READ_BMSK                           0xffffffff
#define HWIO_TLMM_DBG_BUS_READ_DBG_BUS_READ_SHFT                                    0

#define HWIO_TLMM_MODE_PULL_CTL_ADDR                                       (TLMM_WEST_REG_BASE            + 0x74000)
#define HWIO_TLMM_MODE_PULL_CTL_RMSK                                              0xf
#define HWIO_TLMM_MODE_PULL_CTL_IN                    \
                in_dword_masked(HWIO_TLMM_MODE_PULL_CTL_ADDR, HWIO_TLMM_MODE_PULL_CTL_RMSK)
#define HWIO_TLMM_MODE_PULL_CTL_INM(m)            \
                in_dword_masked(HWIO_TLMM_MODE_PULL_CTL_ADDR, m)
#define HWIO_TLMM_MODE_PULL_CTL_OUT(v)            \
                out_dword(HWIO_TLMM_MODE_PULL_CTL_ADDR,v)
#define HWIO_TLMM_MODE_PULL_CTL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_MODE_PULL_CTL_ADDR,m,v,HWIO_TLMM_MODE_PULL_CTL_IN)
#define HWIO_TLMM_MODE_PULL_CTL_MODE_1_PULL_BMSK                                  0xc
#define HWIO_TLMM_MODE_PULL_CTL_MODE_1_PULL_SHFT                                    2
#define HWIO_TLMM_MODE_PULL_CTL_MODE_0_PULL_BMSK                                  0x3
#define HWIO_TLMM_MODE_PULL_CTL_MODE_0_PULL_SHFT                                    0

#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_ADDR                                  (TLMM_WEST_REG_BASE            + 0x75000)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_RMSK                                    0x1fffff
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_IN                    \
                in_dword_masked(HWIO_TLMM_SDC1_HDRV_PULL_CTL_ADDR, HWIO_TLMM_SDC1_HDRV_PULL_CTL_RMSK)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_INM(m)            \
                in_dword_masked(HWIO_TLMM_SDC1_HDRV_PULL_CTL_ADDR, m)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_OUT(v)            \
                out_dword(HWIO_TLMM_SDC1_HDRV_PULL_CTL_ADDR,v)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_SDC1_HDRV_PULL_CTL_ADDR,m,v,HWIO_TLMM_SDC1_HDRV_PULL_CTL_IN)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_DATA_HIHYS_EN_BMSK                 0x100000
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_DATA_HIHYS_EN_SHFT                       20
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CMD_HIHYS_EN_BMSK                   0x80000
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CMD_HIHYS_EN_SHFT                        19
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CLK_HIHYS_EN_BMSK                   0x40000
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CLK_HIHYS_EN_SHFT                        18
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_RCLK_HIHYS_EN_BMSK                  0x20000
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_RCLK_HIHYS_EN_SHFT                       17
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_RCLK_PULL_BMSK                      0x18000
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_RCLK_PULL_SHFT                           15
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CLK_PULL_BMSK                        0x6000
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CLK_PULL_SHFT                            13
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CMD_PULL_BMSK                        0x1800
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CMD_PULL_SHFT                            11
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_DATA_PULL_BMSK                        0x600
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_DATA_PULL_SHFT                            9
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CLK_HDRV_BMSK                         0x1c0
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CLK_HDRV_SHFT                             6
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CMD_HDRV_BMSK                          0x38
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_CMD_HDRV_SHFT                             3
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_DATA_HDRV_BMSK                          0x7
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_SDC1_DATA_HDRV_SHFT                            0

#define HWIO_TLMM_JTAG_HDRV_CTL_ADDR                                       (TLMM_WEST_REG_BASE            + 0x76000)
#define HWIO_TLMM_JTAG_HDRV_CTL_RMSK                                            0x3ff
#define HWIO_TLMM_JTAG_HDRV_CTL_IN                    \
                in_dword_masked(HWIO_TLMM_JTAG_HDRV_CTL_ADDR, HWIO_TLMM_JTAG_HDRV_CTL_RMSK)
#define HWIO_TLMM_JTAG_HDRV_CTL_INM(m)            \
                in_dword_masked(HWIO_TLMM_JTAG_HDRV_CTL_ADDR, m)
#define HWIO_TLMM_JTAG_HDRV_CTL_OUT(v)            \
                out_dword(HWIO_TLMM_JTAG_HDRV_CTL_ADDR,v)
#define HWIO_TLMM_JTAG_HDRV_CTL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_JTAG_HDRV_CTL_ADDR,m,v,HWIO_TLMM_JTAG_HDRV_CTL_IN)
#define HWIO_TLMM_JTAG_HDRV_CTL_TDI_PULL_BMSK                                   0x300
#define HWIO_TLMM_JTAG_HDRV_CTL_TDI_PULL_SHFT                                       8
#define HWIO_TLMM_JTAG_HDRV_CTL_TMS_PULL_BMSK                                    0xc0
#define HWIO_TLMM_JTAG_HDRV_CTL_TMS_PULL_SHFT                                       6
#define HWIO_TLMM_JTAG_HDRV_CTL_TMS_HDRV_BMSK                                    0x38
#define HWIO_TLMM_JTAG_HDRV_CTL_TMS_HDRV_SHFT                                       3
#define HWIO_TLMM_JTAG_HDRV_CTL_TDO_HDRV_BMSK                                     0x7
#define HWIO_TLMM_JTAG_HDRV_CTL_TDO_HDRV_SHFT                                       0

#define HWIO_TLMM_UFS_REF_CLK_CTL_ADDR                                     (TLMM_WEST_REG_BASE            + 0x77000)
#define HWIO_TLMM_UFS_REF_CLK_CTL_RMSK                                           0x1f
#define HWIO_TLMM_UFS_REF_CLK_CTL_IN                    \
                in_dword_masked(HWIO_TLMM_UFS_REF_CLK_CTL_ADDR, HWIO_TLMM_UFS_REF_CLK_CTL_RMSK)
#define HWIO_TLMM_UFS_REF_CLK_CTL_INM(m)            \
                in_dword_masked(HWIO_TLMM_UFS_REF_CLK_CTL_ADDR, m)
#define HWIO_TLMM_UFS_REF_CLK_CTL_OUT(v)            \
                out_dword(HWIO_TLMM_UFS_REF_CLK_CTL_ADDR,v)
#define HWIO_TLMM_UFS_REF_CLK_CTL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_UFS_REF_CLK_CTL_ADDR,m,v,HWIO_TLMM_UFS_REF_CLK_CTL_IN)
#define HWIO_TLMM_UFS_REF_CLK_CTL_UFS_REF_CLK_PULL_BMSK                          0x18
#define HWIO_TLMM_UFS_REF_CLK_CTL_UFS_REF_CLK_PULL_SHFT                             3
#define HWIO_TLMM_UFS_REF_CLK_CTL_UFS_REF_CLK_HDRV_BMSK                           0x7
#define HWIO_TLMM_UFS_REF_CLK_CTL_UFS_REF_CLK_HDRV_SHFT                             0

#define HWIO_TLMM_UFS_RESET_CTL_ADDR                                       (TLMM_WEST_REG_BASE            + 0x78000)
#define HWIO_TLMM_UFS_RESET_CTL_RMSK                                             0x1f
#define HWIO_TLMM_UFS_RESET_CTL_IN                    \
                in_dword_masked(HWIO_TLMM_UFS_RESET_CTL_ADDR, HWIO_TLMM_UFS_RESET_CTL_RMSK)
#define HWIO_TLMM_UFS_RESET_CTL_INM(m)            \
                in_dword_masked(HWIO_TLMM_UFS_RESET_CTL_ADDR, m)
#define HWIO_TLMM_UFS_RESET_CTL_OUT(v)            \
                out_dword(HWIO_TLMM_UFS_RESET_CTL_ADDR,v)
#define HWIO_TLMM_UFS_RESET_CTL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_UFS_RESET_CTL_ADDR,m,v,HWIO_TLMM_UFS_RESET_CTL_IN)
#define HWIO_TLMM_UFS_RESET_CTL_UFS_RESET_PULL_BMSK                              0x18
#define HWIO_TLMM_UFS_RESET_CTL_UFS_RESET_PULL_SHFT                                 3
#define HWIO_TLMM_UFS_RESET_CTL_UFS_RESET_HDRV_BMSK                               0x7
#define HWIO_TLMM_UFS_RESET_CTL_UFS_RESET_HDRV_SHFT                                 0

#define HWIO_TLMM_UFS_RESET_ADDR                                           (TLMM_WEST_REG_BASE            + 0x78004)
#define HWIO_TLMM_UFS_RESET_RMSK                                                  0x1
#define HWIO_TLMM_UFS_RESET_IN                    \
                in_dword_masked(HWIO_TLMM_UFS_RESET_ADDR, HWIO_TLMM_UFS_RESET_RMSK)
#define HWIO_TLMM_UFS_RESET_INM(m)            \
                in_dword_masked(HWIO_TLMM_UFS_RESET_ADDR, m)
#define HWIO_TLMM_UFS_RESET_OUT(v)            \
                out_dword(HWIO_TLMM_UFS_RESET_ADDR,v)
#define HWIO_TLMM_UFS_RESET_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_UFS_RESET_ADDR,m,v,HWIO_TLMM_UFS_RESET_IN)
#define HWIO_TLMM_UFS_RESET_UFS_RESET_BMSK                                        0x1
#define HWIO_TLMM_UFS_RESET_UFS_RESET_SHFT                                          0

#define HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_ADDR                           (TLMM_WEST_REG_BASE            + 0x79000)
#define HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_RMSK                                  0x7
#define HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_IN                    \
                in_dword_masked(HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_ADDR, HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_RMSK)
#define HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_INM(m)            \
                in_dword_masked(HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_ADDR, m)
#define HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_OUT(v)            \
                out_dword(HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_ADDR,v)
#define HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_ADDR,m,v,HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_IN)
#define HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_DDR_RESET_N_HDRV_BMSK                 0x7
#define HWIO_TLMM_DDR_RESET_N_HDRV_PULL_CTL_DDR_RESET_N_HDRV_SHFT                   0

#define HWIO_TLMM_WEST_SPARE_ADDR                                          (TLMM_WEST_REG_BASE            + 0x7a000)
#define HWIO_TLMM_WEST_SPARE_RMSK                                          0xffffffff
#define HWIO_TLMM_WEST_SPARE_IN                    \
                in_dword_masked(HWIO_TLMM_WEST_SPARE_ADDR, HWIO_TLMM_WEST_SPARE_RMSK)
#define HWIO_TLMM_WEST_SPARE_INM(m)            \
                in_dword_masked(HWIO_TLMM_WEST_SPARE_ADDR, m)
#define HWIO_TLMM_WEST_SPARE_OUT(v)            \
                out_dword(HWIO_TLMM_WEST_SPARE_ADDR,v)
#define HWIO_TLMM_WEST_SPARE_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_WEST_SPARE_ADDR,m,v,HWIO_TLMM_WEST_SPARE_IN)
#define HWIO_TLMM_WEST_SPARE_SPARE_BMSK                                    0xffffff00
#define HWIO_TLMM_WEST_SPARE_SPARE_SHFT                                             8
#define HWIO_TLMM_WEST_SPARE_MISC_BMSK                                           0xff
#define HWIO_TLMM_WEST_SPARE_MISC_SHFT                                              0

#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_ADDR                                (TLMM_WEST_REG_BASE            + 0x7b000)
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_RMSK                                      0x3f
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_ADDR, HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_RMSK)
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_ADDR, m)
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_ADDR,v)
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_ADDR,m,v,HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_IN)
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_I3C_MODE_SCL_BMSK                         0x38
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_I3C_MODE_SCL_SHFT                            3
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_I3C_MODE_SDA_BMSK                          0x7
#define HWIO_TLMM_GPIO_QUP1_I3C_0_MODE_I3C_MODE_SDA_SHFT                            0

#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_ADDR                                (TLMM_WEST_REG_BASE            + 0x7c000)
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_RMSK                                      0x3f
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_IN                    \
                in_dword_masked(HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_ADDR, HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_RMSK)
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_INM(m)            \
                in_dword_masked(HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_ADDR, m)
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_OUT(v)            \
                out_dword(HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_ADDR,v)
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_ADDR,m,v,HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_IN)
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_I3C_MODE_SCL_BMSK                         0x38
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_I3C_MODE_SCL_SHFT                            3
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_I3C_MODE_SDA_BMSK                          0x7
#define HWIO_TLMM_GPIO_QUP0_I3C_3_MODE_I3C_MODE_SDA_SHFT                            0

#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_ADDR(n)                  (TLMM_WEST_REG_BASE            + 0X7D000 + (0x4*(n)))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_RMSK                          0x1ff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_MAXn                              1
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_INI(n)                \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_ADDR(n), HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_RMSK)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_INMI(n,mask)        \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_ADDR(n), mask)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_OUTI(n,val)        \
                out_dword(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_ADDR(n),val)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_OUTMI(n,mask,val) \
                out_dword_masked_ns(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_ADDR(n),mask,val,HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_INI(n))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_POLARITY_BMSK                 0x100
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_POLARITY_SHFT                     8
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_GPIO_SEL_BMSK                  0xff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_SENSORS_GPIO_SEL_SHFT                     0

#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_ADDR(n)                  (TLMM_WEST_REG_BASE            + 0X7E000 + (0x4*(n)))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_RMSK                          0x1ff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_MAXn                              5
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_INI(n)                \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_ADDR(n), HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_RMSK)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_INMI(n,mask)        \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_ADDR(n), mask)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_OUTI(n,val)        \
                out_dword(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_ADDR(n),val)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_OUTMI(n,mask,val) \
                out_dword_masked_ns(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_ADDR(n),mask,val,HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_INI(n))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_POLARITY_BMSK                 0x100
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_POLARITY_SHFT                     8
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_GPIO_SEL_BMSK                  0xff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_LPA_DSP_GPIO_SEL_SHFT                     0

#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_ADDR(n)                   (TLMM_WEST_REG_BASE            + 0X7F000 + (0x4*(n)))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_RMSK                           0x1ff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_MAXn                               1
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_INI(n)                \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_ADDR(n), HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_RMSK)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_INMI(n,mask)        \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_ADDR(n), mask)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_OUTI(n,val)        \
                out_dword(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_ADDR(n),val)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_OUTMI(n,mask,val) \
                out_dword_masked_ns(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_ADDR(n),mask,val,HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_INI(n))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_POLARITY_BMSK                  0x100
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_POLARITY_SHFT                      8
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_GPIO_SEL_BMSK                   0xff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_TURING_GPIO_SEL_SHFT                      0

#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_ADDR(n)                      (TLMM_WEST_REG_BASE            + 0X80000 + (0x4*(n)))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_RMSK                              0x1ff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_MAXn                                  0
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_INI(n)                \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_ADDR(n), HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_RMSK)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_INMI(n,mask)        \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_ADDR(n), mask)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_OUTI(n,val)        \
                out_dword(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_ADDR(n),val)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_OUTMI(n,mask,val) \
                out_dword_masked_ns(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_ADDR(n),mask,val,HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_INI(n))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_POLARITY_BMSK                     0x100
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_POLARITY_SHFT                         8
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_GPIO_SEL_BMSK                      0xff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_RPM_GPIO_SEL_SHFT                         0

#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_ADDR(n)                     (TLMM_WEST_REG_BASE            + 0X81000 + (0x4*(n)))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_RMSK                             0x1ff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_MAXn                                 7
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_INI(n)                \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_ADDR(n), HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_RMSK)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_INMI(n,mask)        \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_ADDR(n), mask)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_OUTI(n,val)        \
                out_dword(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_ADDR(n),val)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_OUTMI(n,mask,val) \
                out_dword_masked_ns(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_ADDR(n),mask,val,HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_INI(n))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_POLARITY_BMSK                    0x100
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_POLARITY_SHFT                        8
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_GPIO_SEL_BMSK                     0xff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_HMSS_GPIO_SEL_SHFT                        0

#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_ADDR(n)                      (TLMM_WEST_REG_BASE            + 0X82000 + (0x4*(n)))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_RMSK                              0x1ff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_MAXn                                  1
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_INI(n)                \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_ADDR(n), HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_RMSK)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_INMI(n,mask)        \
                in_dword_masked(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_ADDR(n), mask)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_OUTI(n,val)        \
                out_dword(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_ADDR(n),val)
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_OUTMI(n,mask,val) \
                out_dword_masked_ns(HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_ADDR(n),mask,val,HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_INI(n))
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_POLARITY_BMSK                     0x100
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_POLARITY_SHFT                         8
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_GPIO_SEL_BMSK                      0xff
#define HWIO_TLMM_WEST_DIR_CONN_INTRn_CFG_MSS_GPIO_SEL_SHFT                         0


#endif /* __HWIO_TLMM_UFS_H__ */

#ifndef __HWIO_TLMM_SDCC_H__
#define __HWIO_TLMM_SDCC_H__
/*
===========================================================================
*/
/**
  @file hwio_tlmm_sdcc.h
  @brief Auto-generated HWIO interface include file.

  Reference chip release:
    QM2xx (Agatti) [agatti_v1.0_p3q1r32]
 
  This file contains HWIO register definitions for the following modules:
    TLMM_REG

  'Include' filters applied: SDC[TLMM_REG] 

  Generation parameters: 
  { 'filename': 'hwio_tlmm_sdcc.h',
    'module-filter-exclude': {},
    'module-filter-include': {'TLMM_REG': ['SDC']},
    'modules': ['TLMM_REG']}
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

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Settings/SDCC/inc/hwio_tlmm_sdcc.h#3 $
  $DateTime: 2020/04/03 15:51:44 $
  $Author: pwbldsvc $

  ===========================================================================
*/

/*----------------------------------------------------------------------------
 * MODULE: TLMM_REG
 *--------------------------------------------------------------------------*/

#define TLMM_REG_REG_BASE                                                    (TLMM_BASE      + 0x00100000)
#define TLMM_REG_REG_BASE_SIZE                                               0x300000
#define TLMM_REG_REG_BASE_USED                                               0x98004

#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_ADDR                                  (TLMM_REG_REG_BASE      + 0x00084000)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_RMSK                                      0x7fff
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_IN          \
        in_dword(HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_ADDR)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_INM(m)      \
        in_dword_masked(HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_ADDR, m)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_OUT(v)      \
        out_dword(HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_ADDR,v)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_ADDR,m,v,HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_IN)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_CLK_PULL_BMSK                        0x6000
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_CLK_PULL_SHFT                           0xd
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_CMD_PULL_BMSK                        0x1800
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_CMD_PULL_SHFT                           0xb
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_DATA_PULL_BMSK                        0x600
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_DATA_PULL_SHFT                          0x9
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_CLK_HDRV_BMSK                         0x1c0
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_CLK_HDRV_SHFT                           0x6
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_CMD_HDRV_BMSK                          0x38
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_CMD_HDRV_SHFT                           0x3
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_DATA_HDRV_BMSK                          0x7
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_0_SDC1_DATA_HDRV_SHFT                          0x0

#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_ADDR                                  (TLMM_REG_REG_BASE      + 0x00084004)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_RMSK                                         0x3
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_IN          \
        in_dword(HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_ADDR)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_INM(m)      \
        in_dword_masked(HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_ADDR, m)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_OUT(v)      \
        out_dword(HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_ADDR,v)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_ADDR,m,v,HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_IN)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_SDC1_RCLK_PULL_BMSK                          0x3
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_1_SDC1_RCLK_PULL_SHFT                          0x0

#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR                                    (TLMM_REG_REG_BASE      + 0x00086000)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_RMSK                                        0xffff
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_IN          \
        in_dword(HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_INM(m)      \
        in_dword_masked(HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR, m)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_OUT(v)      \
        out_dword(HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR,v)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR,m,v,HWIO_TLMM_SDC2_HDRV_PULL_CTL_IN)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CLK_PULL_BMSK                          0xc000
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CLK_PULL_SHFT                             0xe
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_HYS_CTL_BMSK                           0x2000
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_HYS_CTL_SHFT                              0xd
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CMD_PULL_BMSK                          0x1800
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CMD_PULL_SHFT                             0xb
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_DATA_PULL_BMSK                          0x600
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_DATA_PULL_SHFT                            0x9
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CLK_HDRV_BMSK                           0x1c0
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CLK_HDRV_SHFT                             0x6
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CMD_HDRV_BMSK                            0x38
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CMD_HDRV_SHFT                             0x3
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_DATA_HDRV_BMSK                            0x7
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_DATA_HDRV_SHFT                            0x0

#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_ADDR                           (TLMM_REG_REG_BASE      + 0x0008500c)
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_RMSK                               0xffff
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_IN          \
        in_dword(HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_ADDR)
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_INM(m)      \
        in_dword_masked(HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_ADDR, m)
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_OUT(v)      \
        out_dword(HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_ADDR,v)
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_ADDR,m,v,HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_IN)
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_NAND_RDY_HDRV_BMSK                 0xe000
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_NAND_RDY_HDRV_SHFT                    0xd
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_EBI2_BOOT_BMSK                     0x1000
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_EBI2_BOOT_SHFT                        0xc
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_EMMC_BOOT_BMSK                      0x800
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_EMMC_BOOT_SHFT                        0xb
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_MISC2_BMSK                          0x7ff
#define HWIO_TLMM_NAND_HDRV_PULL_CTL_BOOT_SEL_MISC2_SHFT                            0x0

#endif /* __HWIO_TLMM_SDCC_H__ */

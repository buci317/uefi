#ifndef __HWIO_TLMM_SDCC_H__
#define __HWIO_TLMM_SDCC_H__
/*
===========================================================================
*/
/**
    @file hwio_tlmm_sdcc.h
    @brief Auto-generated HWIO interface include file.

    Reference chip release:
        SM6225 (Divar) [divar_v1.0_p3q2r39_BTO_minus]
 
    This file contains HWIO register definitions for the following modules:
        TLMM_WEST
        TLMM_SOUTH


    Generation parameters: 
    { 'filename': 'hwio_tlmm_sdcc.h',
      'module-filter-exclude': {},
      'module-filter-include': {},
      'modules': ['TLMM_WEST', 'TLMM_SOUTH']}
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

    $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Settings/SDCC/inc/hwio_tlmm_sdcc.h#2 $
    $DateTime: 2021/04/19 00:06:19 $
    $Author: pwbldsvc $

    ===========================================================================
*/

/*----------------------------------------------------------------------------
 * MODULE: TLMM_WEST
 *--------------------------------------------------------------------------*/

#define TLMM_WEST_REG_BASE                                                 (TLMM_BASE            + 0x00100000)
#define TLMM_WEST_REG_BASE_SIZE                                            0x300000
#define TLMM_WEST_REG_BASE_USED                                            0x82004

#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_ADDR                                  (TLMM_WEST_REG_BASE            + 0x75000)
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_RMSK                                    0x1fffff
#define HWIO_TLMM_SDC1_HDRV_PULL_CTL_IN                    \
                in_dword(HWIO_TLMM_SDC1_HDRV_PULL_CTL_ADDR)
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


/*----------------------------------------------------------------------------
 * MODULE: TLMM_SOUTH
 *--------------------------------------------------------------------------*/

#define TLMM_SOUTH_REG_BASE                                                (TLMM_BASE            + 0x00500000)
#define TLMM_SOUTH_REG_BASE_SIZE                                           0x300000
#define TLMM_SOUTH_REG_BASE_USED                                           0x7c004

#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR                                  (TLMM_SOUTH_REG_BASE            + 0x73000)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_RMSK                                      0xffff
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_IN                    \
                in_dword(HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_INM(m)            \
                in_dword_masked(HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR, m)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_OUT(v)            \
                out_dword(HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR,v)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_OUTM(m,v) \
                out_dword_masked_ns(HWIO_TLMM_SDC2_HDRV_PULL_CTL_ADDR,m,v,HWIO_TLMM_SDC2_HDRV_PULL_CTL_IN)
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CLK_PULL_BMSK                        0xc000
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CLK_PULL_SHFT                            14
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_HYS_CTL_BMSK                         0x2000
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_HYS_CTL_SHFT                             13
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CMD_PULL_BMSK                        0x1800
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CMD_PULL_SHFT                            11
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_DATA_PULL_BMSK                        0x600
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_DATA_PULL_SHFT                            9
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CLK_HDRV_BMSK                         0x1c0
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CLK_HDRV_SHFT                             6
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CMD_HDRV_BMSK                          0x38
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_CMD_HDRV_SHFT                             3
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_DATA_HDRV_BMSK                          0x7
#define HWIO_TLMM_SDC2_HDRV_PULL_CTL_SDC2_DATA_HDRV_SHFT                            0


#endif /* __HWIO_TLMM_SDCC_H__ */

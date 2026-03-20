#ifndef __RSC_HWIO_H__
#define __RSC_HWIO_H__
/*
===========================================================================
*/
/**
  @file rsc_hwio.h
  @brief Auto-generated HWIO interface include file.

  Reference chip release:
    SDM855 (Hana) [hana_v1.0_p3q2r43_MTO_partitioned_rtl]
 
  This file contains HWIO register definitions for the following modules:
    A53SS_RSC_RSCC_RSCC_RSC


  Generation parameters: 
  { u'filename': u'rsc_hwio.h',
    u'header': u'#include "msmhwiobase.h"',
    u'module-filter-exclude': { },
    u'module-filter-include': { },
    u'modules': [u'A53SS_RSC_RSCC_RSCC_RSC']}
*/
/*
  ===========================================================================

  Copyright (c) 2018 Qualcomm Technologies, Inc.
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

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Include/rsc_hwio.h#1 $
  $DateTime: 2019/05/02 05:29:44 $
  $Author: pwbldsvc $

  ===========================================================================
*/

#include "msmhwiobase.h"
#include "HALhwio.h"

/*----------------------------------------------------------------------------
 * MODULE: RPM_MSG_RAM
 *--------------------------------------------------------------------------*/

#define RPM_MSG_RAM_REG_BASE (RPM_MSG_RAM_BASE      + 0x00000000)
#define RPM_MSG_RAM_REG_BASE_SIZE 0x8000
#define RPM_MSG_RAM_REG_BASE_USED 0x0

/*----------------------------------------------------------------------------
 * MODULE: RPM_F1_QTMR_V1_F1
 *--------------------------------------------------------------------------*/

#define RPM_F1_QTMR_V1_F1_REG_BASE                                  (RPM_BASE      + 0x00084000)
#define RPM_F1_QTMR_V1_F1_REG_BASE_SIZE                             0x1000
#define RPM_F1_QTMR_V1_F1_REG_BASE_USED                             0xfd0

#define HWIO_RPM_F1_QTMR_V1_CNTPCT_LO_ADDR                          (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000000)
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_LO_RMSK                          0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_LO_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTPCT_LO_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTPCT_LO_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_LO_CNTPCT_LO_BMSK                0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_LO_CNTPCT_LO_SHFT                       0x0

#define HWIO_RPM_F1_QTMR_V1_CNTPCT_HI_ADDR                          (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000004)
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_HI_RMSK                            0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_HI_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTPCT_HI_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTPCT_HI_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_HI_CNTPCT_HI_BMSK                  0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTPCT_HI_CNTPCT_HI_SHFT                       0x0

#define HWIO_RPM_F1_QTMR_V1_CNTVCT_LO_ADDR                          (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000008)
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_LO_RMSK                          0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_LO_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTVCT_LO_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTVCT_LO_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_LO_CNTVCT_LO_BMSK                0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_LO_CNTVCT_LO_SHFT                       0x0

#define HWIO_RPM_F1_QTMR_V1_CNTVCT_HI_ADDR                          (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x0000000c)
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_HI_RMSK                            0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_HI_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTVCT_HI_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTVCT_HI_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_HI_CNTVCT_HI_BMSK                  0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTVCT_HI_CNTVCT_HI_SHFT                       0x0

#define HWIO_RPM_F1_QTMR_V1_CNTFRQ_ADDR                             (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000010)
#define HWIO_RPM_F1_QTMR_V1_CNTFRQ_RMSK                             0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTFRQ_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTFRQ_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTFRQ_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTFRQ_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTFRQ_CNTFRQ_BMSK                      0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTFRQ_CNTFRQ_SHFT                             0x0

#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_ADDR                          (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000014)
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_RMSK                               0x303
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_PL0CTEN_BMSK                       0x200
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_PL0CTEN_SHFT                         0x9
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_PL0VTEN_BMSK                       0x100
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_PL0VTEN_SHFT                         0x8
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_PL0VCTEN_BMSK                        0x2
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_PL0VCTEN_SHFT                        0x1
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_PL0PCTEN_BMSK                        0x1
#define HWIO_RPM_F1_QTMR_V1_CNTPL0ACR_PL0PCTEN_SHFT                        0x0

#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_LO_ADDR                         (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000018)
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_LO_RMSK                         0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_LO_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTVOFF_LO_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTVOFF_LO_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_LO_CNTVOFF_L0_BMSK              0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_LO_CNTVOFF_L0_SHFT                     0x0

#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_HI_ADDR                         (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x0000001c)
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_HI_RMSK                           0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_HI_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTVOFF_HI_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTVOFF_HI_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_HI_CNTVOFF_HI_BMSK                0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTVOFF_HI_CNTVOFF_HI_SHFT                     0x0

#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_ADDR                       (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000020)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_RMSK                       0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_CNTP_CVAL_L0_BMSK          0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_LO_CNTP_CVAL_L0_SHFT                 0x0

#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_ADDR                       (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000024)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_RMSK                         0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_CNTP_CVAL_HI_BMSK            0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTP_CVAL_HI_CNTP_CVAL_HI_SHFT                 0x0

#define HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_ADDR                          (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000028)
#define HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_RMSK                          0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_CNTP_TVAL_BMSK                0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTP_TVAL_CNTP_TVAL_SHFT                       0x0

#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_ADDR                           (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x0000002c)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_RMSK                                  0x7
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTP_CTL_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTP_CTL_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTP_CTL_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTP_CTL_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTP_CTL_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_ISTAT_BMSK                            0x4
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_ISTAT_SHFT                            0x2
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_IMSK_BMSK                             0x2
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_IMSK_SHFT                             0x1
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_EN_BMSK                               0x1
#define HWIO_RPM_F1_QTMR_V1_CNTP_CTL_EN_SHFT                               0x0

#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_ADDR                       (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000030)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_RMSK                       0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_CNTV_CVAL_L0_BMSK          0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_LO_CNTV_CVAL_L0_SHFT                 0x0

#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_ADDR                       (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000034)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_RMSK                         0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_CNTV_CVAL_HI_BMSK            0xffffff
#define HWIO_RPM_F1_QTMR_V1_CNTV_CVAL_HI_CNTV_CVAL_HI_SHFT                 0x0

#define HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_ADDR                          (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000038)
#define HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_RMSK                          0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_CNTV_TVAL_BMSK                0xffffffff
#define HWIO_RPM_F1_QTMR_V1_CNTV_TVAL_CNTV_TVAL_SHFT                       0x0

#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_ADDR                           (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x0000003c)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_RMSK                                  0x7
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_CNTV_CTL_ADDR)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_CNTV_CTL_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_OUT(v)      \
        out_dword(HWIO_RPM_F1_QTMR_V1_CNTV_CTL_ADDR,v)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F1_QTMR_V1_CNTV_CTL_ADDR,m,v,HWIO_RPM_F1_QTMR_V1_CNTV_CTL_IN)
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_ISTAT_BMSK                            0x4
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_ISTAT_SHFT                            0x2
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_IMSK_BMSK                             0x2
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_IMSK_SHFT                             0x1
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_EN_BMSK                               0x1
#define HWIO_RPM_F1_QTMR_V1_CNTV_CTL_EN_SHFT                               0x0

#define HWIO_RPM_F1_QTMR_V1_VERSION_ADDR                            (RPM_F1_QTMR_V1_F1_REG_BASE      + 0x00000fd0)
#define HWIO_RPM_F1_QTMR_V1_VERSION_RMSK                            0xffffffff
#define HWIO_RPM_F1_QTMR_V1_VERSION_IN          \
        in_dword(HWIO_RPM_F1_QTMR_V1_VERSION_ADDR)
#define HWIO_RPM_F1_QTMR_V1_VERSION_INM(m)      \
        in_dword_masked(HWIO_RPM_F1_QTMR_V1_VERSION_ADDR, m)
#define HWIO_RPM_F1_QTMR_V1_VERSION_MAJOR_BMSK                      0xf0000000
#define HWIO_RPM_F1_QTMR_V1_VERSION_MAJOR_SHFT                            0x1c
#define HWIO_RPM_F1_QTMR_V1_VERSION_MINOR_BMSK                       0xfff0000
#define HWIO_RPM_F1_QTMR_V1_VERSION_MINOR_SHFT                            0x10
#define HWIO_RPM_F1_QTMR_V1_VERSION_STEP_BMSK                           0xffff
#define HWIO_RPM_F1_QTMR_V1_VERSION_STEP_SHFT                              0x0

/*----------------------------------------------------------------------------
 * MODULE: RPM_F0_QTMR_V1_F0
 *--------------------------------------------------------------------------*/

#define RPM_F0_QTMR_V1_F0_REG_BASE                                  (RPM_BASE      + 0x00083000)
#define RPM_F0_QTMR_V1_F0_REG_BASE_SIZE                             0x1000
#define RPM_F0_QTMR_V1_F0_REG_BASE_USED                             0xfd0

#define HWIO_RPM_F0_QTMR_V1_CNTPCT_LO_ADDR                          (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000000)
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_LO_RMSK                          0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_LO_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTPCT_LO_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTPCT_LO_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_LO_CNTPCT_LO_BMSK                0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_LO_CNTPCT_LO_SHFT                       0x0

#define HWIO_RPM_F0_QTMR_V1_CNTPCT_HI_ADDR                          (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000004)
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_HI_RMSK                            0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_HI_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTPCT_HI_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTPCT_HI_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_HI_CNTPCT_HI_BMSK                  0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTPCT_HI_CNTPCT_HI_SHFT                       0x0

#define HWIO_RPM_F0_QTMR_V1_CNTVCT_LO_ADDR                          (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000008)
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_LO_RMSK                          0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_LO_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTVCT_LO_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTVCT_LO_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_LO_CNTVCT_LO_BMSK                0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_LO_CNTVCT_LO_SHFT                       0x0

#define HWIO_RPM_F0_QTMR_V1_CNTVCT_HI_ADDR                          (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x0000000c)
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_HI_RMSK                            0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_HI_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTVCT_HI_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTVCT_HI_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_HI_CNTVCT_HI_BMSK                  0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTVCT_HI_CNTVCT_HI_SHFT                       0x0

#define HWIO_RPM_F0_QTMR_V1_CNTFRQ_ADDR                             (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000010)
#define HWIO_RPM_F0_QTMR_V1_CNTFRQ_RMSK                             0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTFRQ_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTFRQ_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTFRQ_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTFRQ_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTFRQ_CNTFRQ_BMSK                      0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTFRQ_CNTFRQ_SHFT                             0x0

#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_ADDR                          (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000014)
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_RMSK                               0x303
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_PL0CTEN_BMSK                       0x200
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_PL0CTEN_SHFT                         0x9
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_PL0VTEN_BMSK                       0x100
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_PL0VTEN_SHFT                         0x8
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_PL0VCTEN_BMSK                        0x2
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_PL0VCTEN_SHFT                        0x1
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_PL0PCTEN_BMSK                        0x1
#define HWIO_RPM_F0_QTMR_V1_CNTPL0ACR_PL0PCTEN_SHFT                        0x0

#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_LO_ADDR                         (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000018)
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_LO_RMSK                         0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_LO_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTVOFF_LO_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTVOFF_LO_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_LO_CNTVOFF_L0_BMSK              0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_LO_CNTVOFF_L0_SHFT                     0x0

#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_HI_ADDR                         (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x0000001c)
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_HI_RMSK                           0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_HI_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTVOFF_HI_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTVOFF_HI_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_HI_CNTVOFF_HI_BMSK                0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTVOFF_HI_CNTVOFF_HI_SHFT                     0x0

#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_ADDR                       (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000020)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_RMSK                       0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_CNTP_CVAL_L0_BMSK          0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_LO_CNTP_CVAL_L0_SHFT                 0x0

#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_ADDR                       (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000024)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_RMSK                         0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_CNTP_CVAL_HI_BMSK            0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTP_CVAL_HI_CNTP_CVAL_HI_SHFT                 0x0

#define HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_ADDR                          (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000028)
#define HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_RMSK                          0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_CNTP_TVAL_BMSK                0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTP_TVAL_CNTP_TVAL_SHFT                       0x0

#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_ADDR                           (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x0000002c)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_RMSK                                  0x7
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTP_CTL_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTP_CTL_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTP_CTL_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTP_CTL_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTP_CTL_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_ISTAT_BMSK                            0x4
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_ISTAT_SHFT                            0x2
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_IMSK_BMSK                             0x2
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_IMSK_SHFT                             0x1
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_EN_BMSK                               0x1
#define HWIO_RPM_F0_QTMR_V1_CNTP_CTL_EN_SHFT                               0x0

#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_ADDR                       (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000030)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_RMSK                       0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_CNTV_CVAL_L0_BMSK          0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_LO_CNTV_CVAL_L0_SHFT                 0x0

#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_ADDR                       (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000034)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_RMSK                         0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_CNTV_CVAL_HI_BMSK            0xffffff
#define HWIO_RPM_F0_QTMR_V1_CNTV_CVAL_HI_CNTV_CVAL_HI_SHFT                 0x0

#define HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_ADDR                          (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000038)
#define HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_RMSK                          0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_CNTV_TVAL_BMSK                0xffffffff
#define HWIO_RPM_F0_QTMR_V1_CNTV_TVAL_CNTV_TVAL_SHFT                       0x0

#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_ADDR                           (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x0000003c)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_RMSK                                  0x7
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_CNTV_CTL_ADDR)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_CNTV_CTL_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_OUT(v)      \
        out_dword(HWIO_RPM_F0_QTMR_V1_CNTV_CTL_ADDR,v)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_RPM_F0_QTMR_V1_CNTV_CTL_ADDR,m,v,HWIO_RPM_F0_QTMR_V1_CNTV_CTL_IN)
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_ISTAT_BMSK                            0x4
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_ISTAT_SHFT                            0x2
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_IMSK_BMSK                             0x2
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_IMSK_SHFT                             0x1
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_EN_BMSK                               0x1
#define HWIO_RPM_F0_QTMR_V1_CNTV_CTL_EN_SHFT                               0x0

#define HWIO_RPM_F0_QTMR_V1_VERSION_ADDR                            (RPM_F0_QTMR_V1_F0_REG_BASE      + 0x00000fd0)
#define HWIO_RPM_F0_QTMR_V1_VERSION_RMSK                            0xffffffff
#define HWIO_RPM_F0_QTMR_V1_VERSION_IN          \
        in_dword(HWIO_RPM_F0_QTMR_V1_VERSION_ADDR)
#define HWIO_RPM_F0_QTMR_V1_VERSION_INM(m)      \
        in_dword_masked(HWIO_RPM_F0_QTMR_V1_VERSION_ADDR, m)
#define HWIO_RPM_F0_QTMR_V1_VERSION_MAJOR_BMSK                      0xf0000000
#define HWIO_RPM_F0_QTMR_V1_VERSION_MAJOR_SHFT                            0x1c
#define HWIO_RPM_F0_QTMR_V1_VERSION_MINOR_BMSK                       0xfff0000
#define HWIO_RPM_F0_QTMR_V1_VERSION_MINOR_SHFT                            0x10
#define HWIO_RPM_F0_QTMR_V1_VERSION_STEP_BMSK                           0xffff
#define HWIO_RPM_F0_QTMR_V1_VERSION_STEP_SHFT                              0x0

/*----------------------------------------------------------------------------
 * MODULE: QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI
 *--------------------------------------------------------------------------*/

#define QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE                         (QDSS_SOC_DBG_BASE      + 0x00b30000)
#define QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE_SIZE                    0x1000
#define QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE_USED                    0xffc

#define HWIO_QDSS_RPM_M3_CTI_CTICONTROL_ADDR                              (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000000)
#define HWIO_QDSS_RPM_M3_CTI_CTICONTROL_RMSK                                     0x1
#define HWIO_QDSS_RPM_M3_CTI_CTICONTROL_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTICONTROL_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTICONTROL_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTICONTROL_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTICONTROL_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTICONTROL_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTICONTROL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTICONTROL_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTICONTROL_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTICONTROL_GLBEN_BMSK                               0x1
#define HWIO_QDSS_RPM_M3_CTI_CTICONTROL_GLBEN_SHFT                               0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINTACK_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000010)
#define HWIO_QDSS_RPM_M3_CTI_CTIINTACK_RMSK                                     0xff
#define HWIO_QDSS_RPM_M3_CTI_CTIINTACK_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINTACK_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINTACK_INTACK_BMSK                              0xff
#define HWIO_QDSS_RPM_M3_CTI_CTIINTACK_INTACK_SHFT                               0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIAPPSET_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000014)
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPSET_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPSET_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIAPPSET_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPSET_APPSET_BMSK                               0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPSET_APPSET_SHFT                               0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIAPPCLEAR_ADDR                             (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000018)
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPCLEAR_RMSK                                    0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPCLEAR_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIAPPCLEAR_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPCLEAR_APPCLEAR_BMSK                           0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPCLEAR_APPCLEAR_SHFT                           0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIAPPPULSE_ADDR                             (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x0000001c)
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPPULSE_RMSK                                    0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPPULSE_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIAPPPULSE_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPPULSE_APPULSE_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIAPPPULSE_APPULSE_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINEN0_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000020)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN0_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN0_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN0_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN0_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIINEN0_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN0_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN0_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIINEN0_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIINEN0_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN0_TRIGINEN_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN0_TRIGINEN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINEN1_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000024)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN1_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN1_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN1_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN1_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIINEN1_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN1_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN1_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIINEN1_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIINEN1_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN1_TRIGINEN_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN1_TRIGINEN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINEN2_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000028)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN2_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN2_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN2_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN2_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIINEN2_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN2_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN2_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIINEN2_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIINEN2_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN2_TRIGINEN_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN2_TRIGINEN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINEN3_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x0000002c)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN3_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN3_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN3_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN3_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIINEN3_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN3_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN3_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIINEN3_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIINEN3_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN3_TRIGINEN_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN3_TRIGINEN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINEN4_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000030)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN4_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN4_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN4_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN4_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIINEN4_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN4_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN4_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN4_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIINEN4_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIINEN4_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN4_TRIGINEN_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN4_TRIGINEN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINEN5_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000034)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN5_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN5_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN5_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN5_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIINEN5_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN5_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN5_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN5_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIINEN5_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIINEN5_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN5_TRIGINEN_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN5_TRIGINEN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINEN6_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000038)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN6_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN6_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN6_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN6_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIINEN6_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN6_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN6_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN6_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIINEN6_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIINEN6_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN6_TRIGINEN_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN6_TRIGINEN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIINEN7_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x0000003c)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN7_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN7_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN7_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN7_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIINEN7_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN7_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIINEN7_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN7_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIINEN7_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIINEN7_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN7_TRIGINEN_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIINEN7_TRIGINEN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x000000a0)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_TRIGOUTEN_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN0_TRIGOUTEN_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x000000a4)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_TRIGOUTEN_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN1_TRIGOUTEN_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x000000a8)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_TRIGOUTEN_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN2_TRIGOUTEN_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x000000ac)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_TRIGOUTEN_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN3_TRIGOUTEN_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x000000b0)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_TRIGOUTEN_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN4_TRIGOUTEN_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x000000b4)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_TRIGOUTEN_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN5_TRIGOUTEN_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x000000b8)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_TRIGOUTEN_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN6_TRIGOUTEN_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x000000bc)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_TRIGOUTEN_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIOUTEN7_TRIGOUTEN_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_CTITRIGINSTATUS_ADDR                         (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000130)
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGINSTATUS_RMSK                               0xff
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGINSTATUS_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTITRIGINSTATUS_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGINSTATUS_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTITRIGINSTATUS_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGINSTATUS_TRIGINSTATUS_BMSK                  0xff
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGINSTATUS_TRIGINSTATUS_SHFT                   0x0

#define HWIO_QDSS_RPM_M3_CTI_CTITRIGOUTSTATUS_ADDR                        (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000134)
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGOUTSTATUS_RMSK                              0xff
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGOUTSTATUS_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTITRIGOUTSTATUS_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGOUTSTATUS_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTITRIGOUTSTATUS_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGOUTSTATUS_TRIGOUTSTATUS_BMSK                0xff
#define HWIO_QDSS_RPM_M3_CTI_CTITRIGOUTSTATUS_TRIGOUTSTATUS_SHFT                 0x0

#define HWIO_QDSS_RPM_M3_CTI_CTICHINSTATUS_ADDR                           (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000138)
#define HWIO_QDSS_RPM_M3_CTI_CTICHINSTATUS_RMSK                                  0xf
#define HWIO_QDSS_RPM_M3_CTI_CTICHINSTATUS_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTICHINSTATUS_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTICHINSTATUS_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTICHINSTATUS_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTICHINSTATUS_CTICHINSTATUS_BMSK                    0xf
#define HWIO_QDSS_RPM_M3_CTI_CTICHINSTATUS_CTICHINSTATUS_SHFT                    0x0

#define HWIO_QDSS_RPM_M3_CTI_CTICHOUTSTATUS_ADDR                          (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x0000013c)
#define HWIO_QDSS_RPM_M3_CTI_CTICHOUTSTATUS_RMSK                                 0xf
#define HWIO_QDSS_RPM_M3_CTI_CTICHOUTSTATUS_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTICHOUTSTATUS_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTICHOUTSTATUS_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTICHOUTSTATUS_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTICHOUTSTATUS_CTICHOUTSTATUS_BMSK                  0xf
#define HWIO_QDSS_RPM_M3_CTI_CTICHOUTSTATUS_CTICHOUTSTATUS_SHFT                  0x0

#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_ADDR                                 (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000140)
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_RMSK                                        0xf
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CTIGATE_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CTIGATE_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CTIGATE_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CTIGATE_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CTIGATE_IN)
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_CTIGATEEN3_BMSK                             0x8
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_CTIGATEEN3_SHFT                             0x3
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_CTIGATEEN2_BMSK                             0x4
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_CTIGATEEN2_SHFT                             0x2
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_CTIGATEEN1_BMSK                             0x2
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_CTIGATEEN1_SHFT                             0x1
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_CTIGATEEN0_BMSK                             0x1
#define HWIO_QDSS_RPM_M3_CTI_CTIGATE_CTIGATEEN0_SHFT                             0x0

#define HWIO_QDSS_RPM_M3_CTI_ASICCTL_ADDR                                 (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000144)
#define HWIO_QDSS_RPM_M3_CTI_ASICCTL_RMSK                                       0xff
#define HWIO_QDSS_RPM_M3_CTI_ASICCTL_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_ASICCTL_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_ASICCTL_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_ASICCTL_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_ASICCTL_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_ASICCTL_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_ASICCTL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_ASICCTL_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_ASICCTL_IN)
#define HWIO_QDSS_RPM_M3_CTI_ASICCTL_ASICCTL_BMSK                               0xff
#define HWIO_QDSS_RPM_M3_CTI_ASICCTL_ASICCTL_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_ITCHINACK_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000edc)
#define HWIO_QDSS_RPM_M3_CTI_ITCHINACK_RMSK                                      0xf
#define HWIO_QDSS_RPM_M3_CTI_ITCHINACK_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_ITCHINACK_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_ITCHINACK_CTCHINACK_BMSK                            0xf
#define HWIO_QDSS_RPM_M3_CTI_ITCHINACK_CTCHINACK_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_ITTRIGINACK_ADDR                             (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ee0)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGINACK_RMSK                                   0xff
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGINACK_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_ITTRIGINACK_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGINACK_CTTRIGINACK_BMSK                       0xff
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGINACK_CTTRIGINACK_SHFT                        0x0

#define HWIO_QDSS_RPM_M3_CTI_ITCHOUT_ADDR                                 (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ee4)
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUT_RMSK                                        0xf
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUT_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_ITCHOUT_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUT_CTCHOUT_BMSK                                0xf
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUT_CTCHOUT_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUT_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ee8)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUT_RMSK                                     0xff
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUT_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_ITTRIGOUT_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUT_CTTRIGOUT_BMSK                           0xff
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUT_CTTRIGOUT_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_ITCHOUTACK_ADDR                              (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000eec)
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUTACK_RMSK                                     0xf
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUTACK_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_ITCHOUTACK_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUTACK_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_ITCHOUTACK_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUTACK_CTCHOUTACK_BMSK                          0xf
#define HWIO_QDSS_RPM_M3_CTI_ITCHOUTACK_CTCHOUTACK_SHFT                          0x0

#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUTACK_ADDR                            (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ef0)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUTACK_RMSK                                  0xff
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUTACK_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_ITTRIGOUTACK_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUTACK_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_ITTRIGOUTACK_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUTACK_CTTRIGOUTACK_BMSK                     0xff
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGOUTACK_CTTRIGOUTACK_SHFT                      0x0

#define HWIO_QDSS_RPM_M3_CTI_ITCHIN_ADDR                                  (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ef4)
#define HWIO_QDSS_RPM_M3_CTI_ITCHIN_RMSK                                         0xf
#define HWIO_QDSS_RPM_M3_CTI_ITCHIN_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_ITCHIN_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_ITCHIN_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_ITCHIN_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_ITCHIN_CTCHIN_BMSK                                  0xf
#define HWIO_QDSS_RPM_M3_CTI_ITCHIN_CTCHIN_SHFT                                  0x0

#define HWIO_QDSS_RPM_M3_CTI_ITTRIGIN_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ef8)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGIN_RMSK                                      0xff
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGIN_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_ITTRIGIN_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGIN_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_ITTRIGIN_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGIN_CTTRIGIN_BMSK                             0xff
#define HWIO_QDSS_RPM_M3_CTI_ITTRIGIN_CTTRIGIN_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_ITCTRL_ADDR                                  (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000f00)
#define HWIO_QDSS_RPM_M3_CTI_ITCTRL_RMSK                                         0x1
#define HWIO_QDSS_RPM_M3_CTI_ITCTRL_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_ITCTRL_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_ITCTRL_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_ITCTRL_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_ITCTRL_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_ITCTRL_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_ITCTRL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_ITCTRL_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_ITCTRL_IN)
#define HWIO_QDSS_RPM_M3_CTI_ITCTRL_INTEGRATION_MODE_BMSK                        0x1
#define HWIO_QDSS_RPM_M3_CTI_ITCTRL_INTEGRATION_MODE_SHFT                        0x0

#define HWIO_QDSS_RPM_M3_CTI_CLAIMSET_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fa0)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMSET_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CLAIMSET_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CLAIMSET_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMSET_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CLAIMSET_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMSET_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CLAIMSET_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMSET_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CLAIMSET_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CLAIMSET_IN)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMSET_CLAIMSET_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CLAIMSET_CLAIMSET_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_ADDR                                (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fa4)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_RMSK                                       0xf
#define HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_ADDR,m,v,HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_IN)
#define HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_CLAIMCLR_BMSK                              0xf
#define HWIO_QDSS_RPM_M3_CTI_CLAIMCLR_CLAIMCLR_SHFT                              0x0

#define HWIO_QDSS_RPM_M3_CTI_LAR_ADDR                                     (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fb0)
#define HWIO_QDSS_RPM_M3_CTI_LAR_RMSK                                     0xffffffff
#define HWIO_QDSS_RPM_M3_CTI_LAR_OUT(v)      \
        out_dword(HWIO_QDSS_RPM_M3_CTI_LAR_ADDR,v)
#define HWIO_QDSS_RPM_M3_CTI_LAR_ACCESS_W_BMSK                            0xffffffff
#define HWIO_QDSS_RPM_M3_CTI_LAR_ACCESS_W_SHFT                                   0x0

#define HWIO_QDSS_RPM_M3_CTI_LSR_ADDR                                     (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fb4)
#define HWIO_QDSS_RPM_M3_CTI_LSR_RMSK                                            0x7
#define HWIO_QDSS_RPM_M3_CTI_LSR_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_LSR_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_LSR_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_LSR_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_LSR_LOCKTYPE_BMSK                                   0x4
#define HWIO_QDSS_RPM_M3_CTI_LSR_LOCKTYPE_SHFT                                   0x2
#define HWIO_QDSS_RPM_M3_CTI_LSR_LOCKGRANT_BMSK                                  0x2
#define HWIO_QDSS_RPM_M3_CTI_LSR_LOCKGRANT_SHFT                                  0x1
#define HWIO_QDSS_RPM_M3_CTI_LSR_LOCKEXIST_BMSK                                  0x1
#define HWIO_QDSS_RPM_M3_CTI_LSR_LOCKEXIST_SHFT                                  0x0

#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_ADDR                              (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fb8)
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_RMSK                                    0xff
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_SNID_BMSK                               0xc0
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_SNID_SHFT                                0x6
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_SID_BMSK                                0x30
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_SID_SHFT                                 0x4
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_NSNID_BMSK                               0xc
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_NSNID_SHFT                               0x2
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_NSID_BMSK                                0x3
#define HWIO_QDSS_RPM_M3_CTI_AUTHSTATUS_NSID_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_DEVID_ADDR                                   (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fc8)
#define HWIO_QDSS_RPM_M3_CTI_DEVID_RMSK                                      0xfff1f
#define HWIO_QDSS_RPM_M3_CTI_DEVID_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_DEVID_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_DEVID_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_DEVID_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_DEVID_NUMCH_BMSK                                0xf0000
#define HWIO_QDSS_RPM_M3_CTI_DEVID_NUMCH_SHFT                                   0x10
#define HWIO_QDSS_RPM_M3_CTI_DEVID_NUMTRIG_BMSK                               0xff00
#define HWIO_QDSS_RPM_M3_CTI_DEVID_NUMTRIG_SHFT                                  0x8
#define HWIO_QDSS_RPM_M3_CTI_DEVID_EXTMUXNUM_BMSK                               0x1f
#define HWIO_QDSS_RPM_M3_CTI_DEVID_EXTMUXNUM_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_DEVTYPE_ADDR                                 (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fcc)
#define HWIO_QDSS_RPM_M3_CTI_DEVTYPE_RMSK                                       0xff
#define HWIO_QDSS_RPM_M3_CTI_DEVTYPE_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_DEVTYPE_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_DEVTYPE_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_DEVTYPE_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_DEVTYPE_SUB_TYPE_BMSK                              0xf0
#define HWIO_QDSS_RPM_M3_CTI_DEVTYPE_SUB_TYPE_SHFT                               0x4
#define HWIO_QDSS_RPM_M3_CTI_DEVTYPE_MAJOR_TYPE_BMSK                             0xf
#define HWIO_QDSS_RPM_M3_CTI_DEVTYPE_MAJOR_TYPE_SHFT                             0x0

#define HWIO_QDSS_RPM_M3_CTI_PERIPHID0_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fe0)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID0_RMSK                                     0xff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID0_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_PERIPHID0_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID0_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_PERIPHID0_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID0_PART_0_BMSK                              0xff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID0_PART_0_SHFT                               0x0

#define HWIO_QDSS_RPM_M3_CTI_PERIPHID1_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fe4)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID1_RMSK                                     0xff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID1_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_PERIPHID1_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID1_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_PERIPHID1_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID1_DES_0_BMSK                               0xf0
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID1_DES_0_SHFT                                0x4
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID1_PART_1_BMSK                               0xf
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID1_PART_1_SHFT                               0x0

#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fe8)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_RMSK                                     0xff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_PERIPHID2_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_PERIPHID2_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_REVISION_BMSK                            0xf0
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_REVISION_SHFT                             0x4
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_JEDEC_BMSK                                0x8
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_JEDEC_SHFT                                0x3
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_DES_1_BMSK                                0x7
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID2_DES_1_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_PERIPHID3_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fec)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID3_RMSK                                     0xff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID3_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_PERIPHID3_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID3_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_PERIPHID3_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID3_REVAND_BMSK                              0xf0
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID3_REVAND_SHFT                               0x4
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID3_CMOD_BMSK                                 0xf
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID3_CMOD_SHFT                                 0x0

#define HWIO_QDSS_RPM_M3_CTI_PERIPHID4_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fd0)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID4_RMSK                                     0xff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID4_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_PERIPHID4_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID4_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_PERIPHID4_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID4_SIZE_BMSK                                0xf0
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID4_SIZE_SHFT                                 0x4
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID4_DES_2_BMSK                                0xf
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID4_DES_2_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_PERIPHID5_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fd4)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID5_RMSK                               0xffffffff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID5_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_PERIPHID5_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID5_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_PERIPHID5_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID5_PERIPHID5_BMSK                     0xffffffff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID5_PERIPHID5_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_PERIPHID6_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fd8)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID6_RMSK                               0xffffffff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID6_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_PERIPHID6_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID6_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_PERIPHID6_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID6_PERIPHID6_BMSK                     0xffffffff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID6_PERIPHID6_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_PERIPHID7_ADDR                               (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000fdc)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID7_RMSK                               0xffffffff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID7_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_PERIPHID7_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID7_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_PERIPHID7_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID7_PERIPHID7_BMSK                     0xffffffff
#define HWIO_QDSS_RPM_M3_CTI_PERIPHID7_PERIPHID7_SHFT                            0x0

#define HWIO_QDSS_RPM_M3_CTI_COMPID0_ADDR                                 (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ff0)
#define HWIO_QDSS_RPM_M3_CTI_COMPID0_RMSK                                       0xff
#define HWIO_QDSS_RPM_M3_CTI_COMPID0_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_COMPID0_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_COMPID0_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_COMPID0_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_COMPID0_PRMBL_0_BMSK                               0xff
#define HWIO_QDSS_RPM_M3_CTI_COMPID0_PRMBL_0_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_COMPID1_ADDR                                 (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ff4)
#define HWIO_QDSS_RPM_M3_CTI_COMPID1_RMSK                                       0xff
#define HWIO_QDSS_RPM_M3_CTI_COMPID1_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_COMPID1_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_COMPID1_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_COMPID1_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_COMPID1_CLASS_BMSK                                 0xf0
#define HWIO_QDSS_RPM_M3_CTI_COMPID1_CLASS_SHFT                                  0x4
#define HWIO_QDSS_RPM_M3_CTI_COMPID1_PRMBL_1_BMSK                                0xf
#define HWIO_QDSS_RPM_M3_CTI_COMPID1_PRMBL_1_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_COMPID2_ADDR                                 (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ff8)
#define HWIO_QDSS_RPM_M3_CTI_COMPID2_RMSK                                       0xff
#define HWIO_QDSS_RPM_M3_CTI_COMPID2_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_COMPID2_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_COMPID2_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_COMPID2_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_COMPID2_PRMBL_2_BMSK                               0xff
#define HWIO_QDSS_RPM_M3_CTI_COMPID2_PRMBL_2_SHFT                                0x0

#define HWIO_QDSS_RPM_M3_CTI_COMPID3_ADDR                                 (QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI_REG_BASE      + 0x00000ffc)
#define HWIO_QDSS_RPM_M3_CTI_COMPID3_RMSK                                       0xff
#define HWIO_QDSS_RPM_M3_CTI_COMPID3_IN          \
        in_dword(HWIO_QDSS_RPM_M3_CTI_COMPID3_ADDR)
#define HWIO_QDSS_RPM_M3_CTI_COMPID3_INM(m)      \
        in_dword_masked(HWIO_QDSS_RPM_M3_CTI_COMPID3_ADDR, m)
#define HWIO_QDSS_RPM_M3_CTI_COMPID3_PRMBL_3_BMSK                               0xff
#define HWIO_QDSS_RPM_M3_CTI_COMPID3_PRMBL_3_SHFT                                0x0


/*----------------------------------------------------------------------------
 * MODULE: A53SS_RSC_RSCC_RSCC_RSC
 *--------------------------------------------------------------------------*/

#define A53SS_RSC_RSCC_RSCC_RSC_REG_BASE                                                                              (A53SS_BASE      + 0x00a00000)

#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_ADDR(d)                                                                       (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000000 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_RMSK                                                                            0xffffff
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_MAXd                                                                                   2
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_MAJOR_VER_BMSK                                                                  0xff0000
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_MAJOR_VER_SHFT                                                                      0x10
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_MINOR_VER_BMSK                                                                    0xff00
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_MINOR_VER_SHFT                                                                       0x8
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_STEP_VER_BMSK                                                                       0xff
#define HWIO_A53SS_RSC_RSCC_RSC_ID_DRVd_STEP_VER_SHFT                                                                        0x0

#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_ADDR(d)                                                      (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000004 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_RMSK                                                          0x71f1f1f
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_MAXd                                                                  2
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_SEQ_EXTENDED_BMSK                                             0x4000000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_SEQ_EXTENDED_SHFT                                                  0x1a
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_IS_CHILD_RSC_BMSK                                             0x2000000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_IS_CHILD_RSC_SHFT                                                  0x19
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_HW_SOLVER_BMSK                                                0x1000000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_HW_SOLVER_SHFT                                                     0x18
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_SOLVER_SLOTS_BMSK                                              0x1f0000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_SOLVER_SLOTS_SHFT                                                  0x10
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_SOLVER_MODES_BMSK                                                0x1f00
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_SOLVER_MODES_SHFT                                                   0x8
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_NUM_TIMERS_BMSK                                                    0x1f
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_SOLVER_CONFIG_DRVd_NUM_TIMERS_SHFT                                                     0x0

#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000008 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_RMSK                                                             0x7ff0f1f
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_NUM_DRV_BMSK                                                     0x7000000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_NUM_DRV_SHFT                                                          0x18
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_NUM_SEQ_CMD_WORDS_BMSK                                            0xff0000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_NUM_SEQ_CMD_WORDS_SHFT                                                0x10
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_NUM_TS_EVENTS_BMSK                                                   0xf00
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_NUM_TS_EVENTS_SHFT                                                     0x8
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_DELAY_CNTR_BITWIDTH_BMSK                                              0x1f
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_CONFIG_DRVd_DELAY_CNTR_BITWIDTH_SHFT                                               0x0

#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_ADDR(d)                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000000c + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_RMSK                                                0xf8ffffff
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_MAXd                                                         2
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_CMDS_PER_TCS_BMSK                               0xf8000000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_CMDS_PER_TCS_SHFT                                     0x1b
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_TCS_DRV3_BMSK                                     0xfc0000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_TCS_DRV3_SHFT                                         0x12
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_TCS_DRV2_BMSK                                      0x3f000
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_TCS_DRV2_SHFT                                          0xc
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_TCS_DRV1_BMSK                                        0xfc0
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_TCS_DRV1_SHFT                                          0x6
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_TCS_DRV0_BMSK                                         0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_PARAM_RSC_PARENTCHILD_CONFIG_DRVd_NUM_TCS_DRV0_SHFT                                          0x0

#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_ADDR(d)                                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000010 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_RMSK                                                                      0x101ffff
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_MAXd                                                                              2
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_OUTI(d,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_ADDR(d),val)
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_OUTMI(d,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_ADDR(d),mask,val,HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_INI(d))
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_CLK_GATE_DISABLE_BMSK                                                     0x1000000
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_CLK_GATE_DISABLE_SHFT                                                          0x18
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_STATUS_SLEEP_ENTRY_DONE_BMSK                                                0x10000
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_STATUS_SLEEP_ENTRY_DONE_SHFT                                                   0x10
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_STATUS_SLEEP_CTL_FSM_BMSK                                                    0xffff
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS0_DRVd_STATUS_SLEEP_CTL_FSM_SHFT                                                       0x0

#define HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_ADDR(d)                                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000014 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_RMSK                                                                     0xffffffff
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_MAXd                                                                              2
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_PDC_MATCH_VALUE_LO_BMSK                                                  0xffffffff
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS1_DRVd_PDC_MATCH_VALUE_LO_SHFT                                                         0x0

#define HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_ADDR(d)                                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000018 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_RMSK                                                                       0xffffff
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_MAXd                                                                              2
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_PDC_MATCH_VALUE_HI_BMSK                                                    0xffffff
#define HWIO_A53SS_RSC_RSCC_RSC_STATUS2_DRVd_PDC_MATCH_VALUE_HI_SHFT                                                         0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_ADDR                                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000001c)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_RMSK                                                                    0x10003
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_HIDDEN_TCS_TRIGGER_BMSK                                                 0x10000
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_HIDDEN_TCS_TRIGGER_SHFT                                                    0x10
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_HIDDEN_TCS_PDC_TIMER_DRV_OWNER_BMSK                                         0x3
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRV0_HIDDEN_TCS_PDC_TIMER_DRV_OWNER_SHFT                                         0x0

#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_ADDR                                                   (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000020)
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_RMSK                                                       0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_PDC_SEQ_START_ADDR_REG_OFFSET_BMSK                         0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRV0_PDC_SEQ_START_ADDR_REG_OFFSET_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_ADDR                                                   (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000024)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_RMSK                                                       0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_PDC_MATCH_VALUE_LO_REG_OFFSET_BMSK                         0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRV0_PDC_MATCH_VALUE_LO_REG_OFFSET_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_ADDR                                                   (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000028)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_RMSK                                                       0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_PDC_MATCH_VALUE_HI_REG_OFFSET_BMSK                         0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRV0_PDC_MATCH_VALUE_HI_REG_OFFSET_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_ADDR                                                                    (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000002c)
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_RMSK                                                                           0x7
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_PDC_SLAVE_ID_BMSK                                                              0x7
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRV0_PDC_SLAVE_ID_SHFT                                                              0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_ADDR(d)                                                              (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000001c + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_RMSK                                                                        0x3
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_MAXd                                                                          2
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_HIDDEN_TCS_PDC_TIMER_DRV_OWNER_BMSK                                         0x3
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CTRL_DRVd_HIDDEN_TCS_PDC_TIMER_DRV_OWNER_SHFT                                         0x0

#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_ADDR(d)                                                (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000020 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_RMSK                                                       0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_MAXd                                                            2
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_PDC_SEQ_START_ADDR_REG_OFFSET_BMSK                         0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_SEQ_START_ADDR_REG_OFFSET_DRVd_PDC_SEQ_START_ADDR_REG_OFFSET_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_ADDR(d)                                                (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000024 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_RMSK                                                       0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_MAXd                                                            2
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_PDC_MATCH_VALUE_LO_REG_OFFSET_BMSK                         0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_LO_REG_OFFSET_DRVd_PDC_MATCH_VALUE_LO_REG_OFFSET_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_ADDR(d)                                                (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000028 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_RMSK                                                       0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_MAXd                                                            2
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_PDC_MATCH_VALUE_HI_REG_OFFSET_BMSK                         0xffff
#define HWIO_A53SS_RSC_RSCC_PDC_MATCH_VALUE_HI_REG_OFFSET_DRVd_PDC_MATCH_VALUE_HI_REG_OFFSET_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_ADDR(d)                                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000002c + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_RMSK                                                                           0x7
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_MAXd                                                                             2
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_PDC_SLAVE_ID_BMSK                                                              0x7
#define HWIO_A53SS_RSC_RSCC_PDC_SLAVE_ID_DRVd_PDC_SLAVE_ID_SHFT                                                              0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_ADDR(d)                                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000030 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_RMSK                                                                  0x70707
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_MAXd                                                                        2
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_COMPLETED_BMSK                                                        0x70000
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_COMPLETED_SHFT                                                           0x10
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_ISSUED_BMSK                                                             0x700
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_ISSUED_SHFT                                                               0x8
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_TRIGGERED_BMSK                                                            0x7
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_STATUS_DRVd_TRIGGERED_SHFT                                                            0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000034 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_RMSK                                                            0xffffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_ADDR_BMSK                                                       0xffffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_ADDR_DRVd_ADDR_SHFT                                                              0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000038 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_RMSK                                                            0x80ffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_OUTI(d,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_ADDR(d),val)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_OUTMI(d,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_ADDR(d),mask,val,HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_INI(d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_PDC_MATCH_VALUE_VALID_BMSK                                      0x80000000
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_PDC_MATCH_VALUE_VALID_SHFT                                            0x1f
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_PDC_MATCH_VALUE_HI_BMSK                                           0xffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD0_DATA_DRVd_PDC_MATCH_VALUE_HI_SHFT                                                0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000003c + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_RMSK                                                            0xffffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_ADDR_BMSK                                                       0xffffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_ADDR_DRVd_ADDR_SHFT                                                              0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000040 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_RMSK                                                            0xffffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_OUTI(d,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_ADDR(d),val)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_OUTMI(d,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_ADDR(d),mask,val,HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_INI(d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_PDC_MATCH_VALUE_LO_BMSK                                         0xffffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD1_DATA_DRVd_PDC_MATCH_VALUE_LO_SHFT                                                0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000044 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_RMSK                                                            0xffffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_ADDR_BMSK                                                       0xffffffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_ADDR_DRVd_ADDR_SHFT                                                              0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_ADDR                                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000048)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_RMSK                                                            0x8000ffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_PDC_SEQ_START_ADDR_VALID_BMSK                                   0x80000000
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_PDC_SEQ_START_ADDR_VALID_SHFT                                         0x1f
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_PDC_SEQ_START_ADDR_BMSK                                             0xffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRV0_PDC_SEQ_START_ADDR_SHFT                                                0x0

#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000048 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_RMSK                                                            0x8000ffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_PDC_SEQ_START_ADDR_VALID_BMSK                                   0x80000000
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_PDC_SEQ_START_ADDR_VALID_SHFT                                         0x1f
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_PDC_SEQ_START_ADDR_BMSK                                             0xffff
#define HWIO_A53SS_RSC_RSCC_HIDDEN_TCS_CMD2_DATA_DRVd_PDC_SEQ_START_ADDR_SHFT                                                0x0

#define HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_ADDR                                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000004c)
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_RMSK                                                                         0x3
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_OWNER_BMSK                                                                   0x3
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_OWNER_DRV0_OWNER_SHFT                                                                   0x0

#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_ADDR(d,m)                                                       (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000050 + 0x4 * (m) + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_RMSK                                                            0x80000007
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_MAXm                                                                    31
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_INI2(d,m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_ADDR(d,m), HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_INMI2(d,m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_ADDR(d,m), mask)
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_OUTI2(d,m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_ADDR(d,m),val)
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_OUTMI2(d,m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_ADDR(d,m),mask,val,HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_INI2(d,m))
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_ENABLE_BMSK                                                     0x80000000
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_ENABLE_SHFT                                                           0x1f
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_EVENT_SELECT_BMSK                                                      0x7
#define HWIO_A53SS_RSC_RSCC_HW_EVENT_MUXm_SELECT_DRVd_EVENT_SELECT_SHFT                                                      0x0

#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_ADDR                                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000000d0)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_RMSK                                                                   0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_EPCB_TIMEOUT_IRQ_BMSK                                                  0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRV0_EPCB_TIMEOUT_IRQ_SHFT                                                  0x0

#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_CLEAR_DRV0_ADDR                                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000000d4)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_CLEAR_DRV0_RMSK                                                                    0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_CLEAR_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_CLEAR_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_CLEAR_DRV0_CLR_EPCB_TIMEOUT_IRQ_BMSK                                               0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_CLEAR_DRV0_CLR_EPCB_TIMEOUT_IRQ_SHFT                                               0x0

#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_ADDR                                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000000d8)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_RMSK                                                              0x10ffff
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_EPCB_TIMEOUT_IRQ_EN_BMSK                                          0x100000
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_EPCB_TIMEOUT_IRQ_EN_SHFT                                              0x14
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_EPCB_TIMEOUT_THRESHOLD_BMSK                                         0xffff
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRV0_EPCB_TIMEOUT_THRESHOLD_SHFT                                            0x0

#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_ADDR                                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000100)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_RMSK                                                                    0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_ERROR_RESP_FOR_INVALID_ADDR_BMSK                                        0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRV0_ERROR_RESP_FOR_INVALID_ADDR_SHFT                                        0x0

#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000000d0 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_RMSK                                                                   0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_EPCB_TIMEOUT_IRQ_BMSK                                                  0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_STATUS_DRVd_EPCB_TIMEOUT_IRQ_SHFT                                                  0x0

#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_ADDR(d)                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000000d8 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_RMSK                                                              0x10ffff
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_MAXd                                                                     2
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_EPCB_TIMEOUT_IRQ_EN_BMSK                                          0x100000
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_EPCB_TIMEOUT_IRQ_EN_SHFT                                              0x14
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_EPCB_TIMEOUT_THRESHOLD_BMSK                                         0xffff
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_IRQ_ENABLE_DRVd_EPCB_TIMEOUT_THRESHOLD_SHFT                                            0x0

#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_ADDR(d)                                                          (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000100 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_RMSK                                                                    0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_MAXd                                                                      2
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_ERROR_RESP_FOR_INVALID_ADDR_BMSK                                        0x1
#define HWIO_A53SS_RSC_RSCC_RSC_ERROR_RESP_CTRL_DRVd_ERROR_RESP_FOR_INVALID_ADDR_SHFT                                        0x0

#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_ADDR                                                        (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000200)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_RMSK                                                               0x3
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_OWNER_BMSK                                                         0x3
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNIT_OWNER_DRV0_OWNER_SHFT                                                         0x0

#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_ADDR(d,m)                                                     (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000204 + 0x20 * (m) + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_RMSK                                                                 0x1
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_MAXd                                                                   2
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_MAXm                                                                   7
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_INI2(d,m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_ADDR(d,m), HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_INMI2(d,m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_ADDR(d,m), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_OUTI2(d,m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_ADDR(d,m),val)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_OUTMI2(d,m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_ADDR(d,m),mask,val,HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_INI2(d,m))
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_ENABLE_BMSK                                                          0x1
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_EN_DRVd_ENABLE_SHFT                                                          0x0

#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_ADDR(d,m)                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000208 + 0x20 * (m) + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_RMSK                                                 0xffffffff
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_MAXd                                                          2
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_MAXm                                                          7
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_INI2(d,m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_ADDR(d,m), HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_INMI2(d,m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_ADDR(d,m), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_TS_DATA_L_BMSK                                       0xffffffff
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_L_DRVd_TS_DATA_L_SHFT                                              0x0

#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_ADDR(d,m)                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000020c + 0x20 * (m) + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_RMSK                                                   0xffffff
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_MAXd                                                          2
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_MAXm                                                          7
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_INI2(d,m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_ADDR(d,m), HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_INMI2(d,m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_ADDR(d,m), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_TS_DATA_H_BMSK                                         0xffffff
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_TIMESTAMP_H_DRVd_TS_DATA_H_SHFT                                              0x0

#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_ADDR(d,m)                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000210 + 0x20 * (m) + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_RMSK                                                           0x101
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_MAXd                                                               2
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_MAXm                                                               7
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_INI2(d,m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_ADDR(d,m), HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_INMI2(d,m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_ADDR(d,m), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_TS_OVERFLOW_BMSK                                               0x100
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_TS_OVERFLOW_SHFT                                                 0x8
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_TS_VALID_BMSK                                                    0x1
#define HWIO_A53SS_RSC_RSCC_RSC_TIMESTAMP_UNITm_OUTPUT_DRVd_TS_VALID_SHFT                                                    0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_ADDR                                                     (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000400)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_RMSK                                                     0x800003ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_VALID_BMSK                                               0x80000000
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_VALID_SHFT                                                     0x1f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_ADDR_BMSK                                                     0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRV0_ADDR_SHFT                                                       0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_ADDR                                                                    (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000404)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_RMSK                                                                           0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_BUSY_STAT_BMSK                                                                 0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRV0_BUSY_STAT_SHFT                                                                 0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_ADDR                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000408)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_RMSK                                                              0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_CURRENT_INSTR_ADDR_BMSK                                           0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRV0_CURRENT_INSTR_ADDR_SHFT                                             0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_ADDR(i)                                                        (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000410 + 0x4 * (i))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_RMSK                                                                0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_MAXi                                                                    3
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_INI(i)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_ADDR(i), HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_INMI(i,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_ADDR(i), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_OUTI(i,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_ADDR(i),val)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_OUTMI(i,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_ADDR(i),mask,val,HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_INI(i))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_ADDR_BMSK                                                           0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRV0_ADDR_SHFT                                                             0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_ADDR(i)                                                      (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000450 + 0x4 * (i))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_RMSK                                                            0xfffff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_MAXi                                                                  3
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_INI(i)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_ADDR(i), HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_INMI(i,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_ADDR(i), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_OUTI(i,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_ADDR(i),val)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_OUTMI(i,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_ADDR(i),mask,val,HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_INI(i))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_DELAY_VAL_BMSK                                                  0xfffff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRV0_DELAY_VAL_SHFT                                                      0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_ADDR                                                        (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000460)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_RMSK                                                               0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_SEQ_OVERRIDE_TRIGGER_BMSK                                          0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRV0_SEQ_OVERRIDE_TRIGGER_SHFT                                          0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_ADDR                                          (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000464)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_RMSK                                               0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_SEQ_OVERRIDE_TRIGGER_START_ADDR_BMSK               0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRV0_SEQ_OVERRIDE_TRIGGER_START_ADDR_SHFT                 0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_ADDR(d)                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000400 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_RMSK                                                     0x800003ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_MAXd                                                              2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_VALID_BMSK                                               0x80000000
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_VALID_SHFT                                                     0x1f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_ADDR_BMSK                                                     0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_START_ADDR_DRVd_ADDR_SHFT                                                       0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_ADDR(d)                                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000404 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_RMSK                                                                           0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_MAXd                                                                             2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_BUSY_STAT_BMSK                                                                 0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_BUSY_DRVd_BUSY_STAT_SHFT                                                                 0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_ADDR(d)                                                      (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000408 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_RMSK                                                              0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_MAXd                                                                  2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_CURRENT_INSTR_ADDR_BMSK                                           0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_PROGRAM_COUNTER_DRVd_CURRENT_INSTR_ADDR_SHFT                                             0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_ADDR(d,i)                                                      (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000410 + 0x4 * (i) + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_RMSK                                                                0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_MAXd                                                                    2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_MAXi                                                                    3
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_INI2(d,i)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_ADDR(d,i), HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_INMI2(d,i,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_ADDR(d,i), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_ADDR_BMSK                                                           0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_BR_ADDR_i_DRVd_ADDR_SHFT                                                             0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_ADDR(d,i)                                                    (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000450 + 0x4 * (i) + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_RMSK                                                            0xfffff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_MAXd                                                                  2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_MAXi                                                                  3
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_INI2(d,i)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_ADDR(d,i), HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_INMI2(d,i,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_ADDR(d,i), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_DELAY_VAL_BMSK                                                  0xfffff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_CFG_DELAY_VAL_i_DRVd_DELAY_VAL_SHFT                                                      0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_ADDR(d)                                                     (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000460 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_RMSK                                                               0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_MAXd                                                                 2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_SEQ_OVERRIDE_TRIGGER_BMSK                                          0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_DRVd_SEQ_OVERRIDE_TRIGGER_SHFT                                          0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_ADDR(d)                                       (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000464 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_RMSK                                               0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_MAXd                                                   2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_SEQ_OVERRIDE_TRIGGER_START_ADDR_BMSK               0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_TRIGGER_START_ADDRESS_DRVd_SEQ_OVERRIDE_TRIGGER_START_ADDR_SHFT                 0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_ADDR                                                     (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000490)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_RMSK                                                     0x800003ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_DBG_BREAKPOINT_VALID_BMSK                                0x80000000
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_DBG_BREAKPOINT_VALID_SHFT                                      0x1f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_DBG_BREAKPOINT_ADDR_BMSK                                      0x3ff
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_BREAKPOINT_ADDR_DRV0_DBG_BREAKPOINT_ADDR_SHFT                                        0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_ADDR                                                                (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000494)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_RMSK                                                                       0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_DBG_STEP_TRIGGER_BMSK                                                      0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STEP_DRV0_DBG_STEP_TRIGGER_SHFT                                                      0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_ADDR                                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000498)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_RMSK                                                                   0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_DBG_STEP_CONTINUE_BMSK                                                 0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_CONTINUE_DRV0_DBG_STEP_CONTINUE_SHFT                                                 0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_ADDR                                                                (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x0000049c)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_RMSK                                                                       0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_DBG_STEPPING_STATUS_BMSK                                                   0x1
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_DBG_STAT_DRV0_DBG_STEPPING_STATUS_SHFT                                                   0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_ADDR                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000004a0)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_RMSK                                                       0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_SEQ_OVERRIDE_PWR_CNTRL_MASK_BMSK                           0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRV0_SEQ_OVERRIDE_PWR_CNTRL_MASK_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_ADDR                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000004a4)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_RMSK                                                        0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_SEQ_OVERRIDE_PWR_CNTRL_VAL_BMSK                             0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRV0_SEQ_OVERRIDE_PWR_CNTRL_VAL_SHFT                              0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_ADDR                                                (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000004a8)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_RMSK                                                      0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_SEQ_OVERRIDE_WAIT_EVENT_MASK_BMSK                         0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRV0_SEQ_OVERRIDE_WAIT_EVENT_MASK_SHFT                          0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_ADDR                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000004ac)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_RMSK                                                       0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_SEQ_OVERRIDE_WAIT_EVENT_VAL_BMSK                           0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRV0_SEQ_OVERRIDE_WAIT_EVENT_VAL_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_ADDR(d)                                              (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000004a0 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_RMSK                                                       0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_MAXd                                                          2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_SEQ_OVERRIDE_PWR_CNTRL_MASK_BMSK                           0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_MASK_DRVd_SEQ_OVERRIDE_PWR_CNTRL_MASK_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_ADDR(d)                                               (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000004a4 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_RMSK                                                        0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_MAXd                                                           2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_SEQ_OVERRIDE_PWR_CNTRL_VAL_BMSK                             0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_PWR_CNTRL_VAL_DRVd_SEQ_OVERRIDE_PWR_CNTRL_VAL_SHFT                              0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_ADDR(d)                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000004a8 + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_RMSK                                                      0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_MAXd                                                         2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_SEQ_OVERRIDE_WAIT_EVENT_MASK_BMSK                         0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_MASK_DRVd_SEQ_OVERRIDE_WAIT_EVENT_MASK_SHFT                          0x0

#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_ADDR(d)                                              (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x000004ac + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_RMSK                                                       0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_MAXd                                                          2
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_INI(d)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_ADDR(d), HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_INMI(d,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_ADDR(d), mask)
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_SEQ_OVERRIDE_WAIT_EVENT_VAL_BMSK                           0x3f
#define HWIO_A53SS_RSC_RSCC_RSC_SEQ_OVERRIDE_WAIT_EVENT_VAL_DRVd_SEQ_OVERRIDE_WAIT_EVENT_VAL_SHFT                            0x0

#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_ADDR(m)                                                                    (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000600 + 0x4 * (m))
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_RMSK                                                                       0xffffffff
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_MAXm                                                                              127
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_ADDR(m), HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_INI(m))
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_CMD_WORD_BMSK                                                              0xffffffff
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRV0_CMD_WORD_SHFT                                                                     0x0

#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_ADDR(d,m)                                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000600 + 0x4 * (m) + 0x10000 * (d))
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_RMSK                                                                       0xffffffff
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_MAXd                                                                                2
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_MAXm                                                                              127
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_INI2(d,m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_ADDR(d,m), HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_RMSK)
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_INMI2(d,m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_ADDR(d,m), mask)
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_CMD_WORD_BMSK                                                              0xffffffff
#define HWIO_A53SS_RSC_RSCC_SEQ_MEM_m_DRVd_CMD_WORD_SHFT                                                                     0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_ADDR                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d00)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_RMSK                                                                0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_ADDR,m,v,HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_IN)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_AMC_COMPLETION_IRQ_ENABLE_BMSK                                      0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV0_AMC_COMPLETION_IRQ_ENABLE_SHFT                                      0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_ADDR                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d04)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_RMSK                                                                0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_ADDR, HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_AMC_COMPLETION_IRQ_STATUS_BMSK                                      0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV0_AMC_COMPLETION_IRQ_STATUS_SHFT                                      0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV0_ADDR                                                          (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d08)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV0_RMSK                                                                 0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV0_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV0_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV0_AMC_COMPLETION_IRQ_CLEAR_BMSK                                        0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV0_AMC_COMPLETION_IRQ_CLEAR_SHFT                                        0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_ADDR(m)                                                       (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d10 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_RMSK                                                              0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_MAXm                                                                   3
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_CMD_WAIT_FOR_CMPL_BMSK                                            0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_WAIT_FOR_CMPL_CMD_WAIT_FOR_CMPL_SHFT                                               0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_ADDR(m)                                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d14 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_RMSK                                                                     0x1010000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_MAXm                                                                             3
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_AMC_MODE_TRIGGER_BMSK                                                    0x1000000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_AMC_MODE_TRIGGER_SHFT                                                         0x18
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_AMC_MODE_EN_BMSK                                                           0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CONTROL_AMC_MODE_EN_SHFT                                                              0x10

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_ADDR(m)                                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d18 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_RMSK                                                                            0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_MAXm                                                                              3
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_CONTROLLER_IDLE_BMSK                                                            0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_STATUS_CONTROLLER_IDLE_SHFT                                                            0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_ADDR(m)                                                              (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d1c + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_RMSK                                                                     0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_MAXm                                                                          3
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_INDIVIDUAL_CMD_ENABLE_MASK_BMSK                                          0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV0_CMD_ENABLE_INDIVIDUAL_CMD_ENABLE_MASK_SHFT                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_ADDR(m,n)                                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d30 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_RMSK                                                                    0x1010f
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_MAXm                                                                          3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_MAXn                                                                         15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_READ_OR_WRITE_BMSK                                                      0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_READ_OR_WRITE_SHFT                                                         0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_RES_REQ_BMSK                                                              0x100
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_RES_REQ_SHFT                                                                0x8
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_MSG_LENGTH_BMSK                                                             0xf
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_MSGID_MSG_LENGTH_SHFT                                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_ADDR(m,n)                                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d34 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_RMSK                                                                     0x7ffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_MAXm                                                                           3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_MAXn                                                                          15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_SLV_ID_BMSK                                                              0x70000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_SLV_ID_SHFT                                                                 0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_OFFSET_BMSK                                                               0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_ADDR_OFFSET_SHFT                                                                  0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_ADDR(m,n)                                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d38 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_RMSK                                                                  0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_MAXm                                                                           3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_MAXn                                                                          15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_DATA_BMSK                                                             0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_DATA_DATA_SHFT                                                                    0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_ADDR(m,n)                                                           (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d3c + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_RMSK                                                                   0x10101
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_MAXm                                                                         3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_MAXn                                                                        15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_COMPLETED_BMSK                                                         0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_COMPLETED_SHFT                                                            0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_ISSUED_BMSK                                                              0x100
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_ISSUED_SHFT                                                                0x8
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_TRIGGERED_BMSK                                                             0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_STATUS_TRIGGERED_SHFT                                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_ADDR(m,n)                                               (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00000d40 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_RMSK                                                    0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_MAXm                                                             3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_MAXn                                                            15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_READ_RESPONSE_DATA_BMSK                                 0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV0_READ_RESPONSE_DATA_READ_RESPONSE_DATA_SHFT                                        0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_ADDR                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d00)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_RMSK                                                                0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_ADDR, HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_ADDR,m,v,HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_IN)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_AMC_COMPLETION_IRQ_ENABLE_BMSK                                      0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV1_AMC_COMPLETION_IRQ_ENABLE_SHFT                                      0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_ADDR                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d04)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_RMSK                                                                0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_ADDR, HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_AMC_COMPLETION_IRQ_STATUS_BMSK                                      0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV1_AMC_COMPLETION_IRQ_STATUS_SHFT                                      0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV1_ADDR                                                          (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d08)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV1_RMSK                                                                 0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV1_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV1_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV1_AMC_COMPLETION_IRQ_CLEAR_BMSK                                        0xf
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV1_AMC_COMPLETION_IRQ_CLEAR_SHFT                                        0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_ADDR(m)                                                       (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d10 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_RMSK                                                              0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_MAXm                                                                   3
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_CMD_WAIT_FOR_CMPL_BMSK                                            0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_WAIT_FOR_CMPL_CMD_WAIT_FOR_CMPL_SHFT                                               0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_ADDR(m)                                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d14 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_RMSK                                                                     0x1010000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_MAXm                                                                             3
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_AMC_MODE_TRIGGER_BMSK                                                    0x1000000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_AMC_MODE_TRIGGER_SHFT                                                         0x18
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_AMC_MODE_EN_BMSK                                                           0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CONTROL_AMC_MODE_EN_SHFT                                                              0x10

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_ADDR(m)                                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d18 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_RMSK                                                                            0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_MAXm                                                                              3
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_CONTROLLER_IDLE_BMSK                                                            0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_STATUS_CONTROLLER_IDLE_SHFT                                                            0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_ADDR(m)                                                              (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d1c + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_RMSK                                                                     0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_MAXm                                                                          3
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_INDIVIDUAL_CMD_ENABLE_MASK_BMSK                                          0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV1_CMD_ENABLE_INDIVIDUAL_CMD_ENABLE_MASK_SHFT                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_ADDR(m,n)                                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d30 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_RMSK                                                                    0x1010f
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_MAXm                                                                          3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_MAXn                                                                         15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_READ_OR_WRITE_BMSK                                                      0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_READ_OR_WRITE_SHFT                                                         0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_RES_REQ_BMSK                                                              0x100
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_RES_REQ_SHFT                                                                0x8
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_MSG_LENGTH_BMSK                                                             0xf
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_MSGID_MSG_LENGTH_SHFT                                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_ADDR(m,n)                                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d34 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_RMSK                                                                     0x7ffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_MAXm                                                                           3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_MAXn                                                                          15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_SLV_ID_BMSK                                                              0x70000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_SLV_ID_SHFT                                                                 0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_OFFSET_BMSK                                                               0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_ADDR_OFFSET_SHFT                                                                  0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_ADDR(m,n)                                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d38 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_RMSK                                                                  0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_MAXm                                                                           3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_MAXn                                                                          15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_DATA_BMSK                                                             0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_DATA_DATA_SHFT                                                                    0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_ADDR(m,n)                                                           (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d3c + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_RMSK                                                                   0x10101
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_MAXm                                                                         3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_MAXn                                                                        15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_COMPLETED_BMSK                                                         0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_COMPLETED_SHFT                                                            0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_ISSUED_BMSK                                                              0x100
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_ISSUED_SHFT                                                                0x8
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_TRIGGERED_BMSK                                                             0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_STATUS_TRIGGERED_SHFT                                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_ADDR(m,n)                                               (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00010d40 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_RMSK                                                    0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_MAXm                                                             3
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_MAXn                                                            15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_READ_RESPONSE_DATA_BMSK                                 0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV1_READ_RESPONSE_DATA_READ_RESPONSE_DATA_SHFT                                        0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_ADDR                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d00)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_RMSK                                                               0xff
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_ADDR, HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_ADDR,m,v,HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_IN)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_AMC_COMPLETION_IRQ_ENABLE_BMSK                                     0xff
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_ENABLE_DRV2_AMC_COMPLETION_IRQ_ENABLE_SHFT                                      0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_ADDR                                                         (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d04)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_RMSK                                                               0xff
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_IN          \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_ADDR, HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_INM(m)      \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_ADDR, m)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_AMC_COMPLETION_IRQ_STATUS_BMSK                                     0xff
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_STATUS_DRV2_AMC_COMPLETION_IRQ_STATUS_SHFT                                      0x0

#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV2_ADDR                                                          (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d08)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV2_RMSK                                                                0xff
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV2_OUT(v)      \
        out_dword(HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV2_ADDR,v)
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV2_AMC_COMPLETION_IRQ_CLEAR_BMSK                                       0xff
#define HWIO_A53SS_RSC_RSCC_TCS_AMC_MODE_IRQ_CLEAR_DRV2_AMC_COMPLETION_IRQ_CLEAR_SHFT                                        0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_ADDR(m)                                                       (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d10 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_RMSK                                                              0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_MAXm                                                                   7
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_CMD_WAIT_FOR_CMPL_BMSK                                            0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_WAIT_FOR_CMPL_CMD_WAIT_FOR_CMPL_SHFT                                               0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_ADDR(m)                                                                 (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d14 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_RMSK                                                                     0x1010000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_MAXm                                                                             7
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_AMC_MODE_TRIGGER_BMSK                                                    0x1000000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_AMC_MODE_TRIGGER_SHFT                                                         0x18
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_AMC_MODE_EN_BMSK                                                           0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CONTROL_AMC_MODE_EN_SHFT                                                              0x10

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_ADDR(m)                                                                  (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d18 + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_RMSK                                                                            0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_MAXm                                                                              7
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_CONTROLLER_IDLE_BMSK                                                            0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_STATUS_CONTROLLER_IDLE_SHFT                                                            0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_ADDR(m)                                                              (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d1c + 0x2A0 * (m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_RMSK                                                                     0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_MAXm                                                                          7
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_INI(m)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_ADDR(m), HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_INMI(m,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_ADDR(m), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_OUTI(m,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_ADDR(m),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_OUTMI(m,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_ADDR(m),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_INI(m))
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_INDIVIDUAL_CMD_ENABLE_MASK_BMSK                                          0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_DRV2_CMD_ENABLE_INDIVIDUAL_CMD_ENABLE_MASK_SHFT                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_ADDR(m,n)                                                            (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d30 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_RMSK                                                                    0x1010f
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_MAXm                                                                          7
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_MAXn                                                                         15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_READ_OR_WRITE_BMSK                                                      0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_READ_OR_WRITE_SHFT                                                         0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_RES_REQ_BMSK                                                              0x100
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_RES_REQ_SHFT                                                                0x8
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_MSG_LENGTH_BMSK                                                             0xf
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_MSGID_MSG_LENGTH_SHFT                                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_ADDR(m,n)                                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d34 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_RMSK                                                                     0x7ffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_MAXm                                                                           7
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_MAXn                                                                          15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_SLV_ID_BMSK                                                              0x70000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_SLV_ID_SHFT                                                                 0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_OFFSET_BMSK                                                               0xffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_ADDR_OFFSET_SHFT                                                                  0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_ADDR(m,n)                                                             (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d38 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_RMSK                                                                  0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_MAXm                                                                           7
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_MAXn                                                                          15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_OUTI2(m,n,val)    \
        out_dword(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_ADDR(m,n),val)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_ADDR(m,n),mask,val,HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_INI2(m,n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_DATA_BMSK                                                             0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_DATA_DATA_SHFT                                                                    0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_ADDR(m,n)                                                           (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d3c + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_RMSK                                                                   0x10101
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_MAXm                                                                         7
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_MAXn                                                                        15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_COMPLETED_BMSK                                                         0x10000
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_COMPLETED_SHFT                                                            0x10
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_ISSUED_BMSK                                                              0x100
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_ISSUED_SHFT                                                                0x8
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_TRIGGERED_BMSK                                                             0x1
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_STATUS_TRIGGERED_SHFT                                                             0x0

#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_ADDR(m,n)                                               (A53SS_RSC_RSCC_RSCC_RSC_REG_BASE      + 0x00020d40 + 0x2A0 * (m) + 0x14 * (n))
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_RMSK                                                    0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_MAXm                                                             7
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_MAXn                                                            15
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_INI2(m,n)        \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_ADDR(m,n), HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_RMSK)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_ADDR(m,n), mask)
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_READ_RESPONSE_DATA_BMSK                                 0xffffffff
#define HWIO_A53SS_RSC_RSCC_TCSm_CMDn_DRV2_READ_RESPONSE_DATA_READ_RESPONSE_DATA_SHFT                                        0x0


#endif /* __RSC_HWIO_H__ */

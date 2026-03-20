#ifndef __MSS_CLAMP_IO_H__
#define __MSS_CLAMP_IO_H__
/*
===========================================================================
*/
/**
  @file mss_clamp_io.h
  @brief Auto-generated HWIO interface include file.

  Reference chip release:
    SM6125 (Agatti) [Agatti_v1.0_p3q3r111_SWI]
 
  This file contains HWIO register definitions for the following modules:
    MPSS_PERPH

  'Include' filters applied: MSS_CLAMP_IO[MPSS_PERPH] MSS_CLAMP_MEM[MPSS_PERPH] 

  Generation parameters: 
  { u'filename': u'mss_clamp_io.h',
    u'header': u'#include "msmhwiobase.h"',
    u'module-filter-exclude': { },
    u'module-filter-include': { u'MPSS_PERPH': [ u'MSS_CLAMP_IO',
                                                 u'MSS_CLAMP_MEM']},
    u'modules': [u'MPSS_PERPH'],
    u'output-fvals': True,
    u'output-offsets': True,
    u'rmsk-input': True}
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

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/AgattiPkg/Library/CPRTargetLib/target/Agatti/hwio/mss_clamp_io.h#1 $
  $DateTime: 2019/09/19 02:17:02 $
  $Author: pwbldsvc $

  ===========================================================================
*/

#include "msmhwiobase.h"

/*----------------------------------------------------------------------------
 * MODULE: MPSS_PERPH
 *--------------------------------------------------------------------------*/

#define MPSS_PERPH_REG_BASE                                                        (MODEM_TOP_BASE      + 0x001a8000)
#define MPSS_PERPH_REG_BASE_SIZE                                                   0x8000
#define MPSS_PERPH_REG_BASE_USED                                                   0x2148
#define MPSS_PERPH_REG_BASE_OFFS                                                   0x001a8000

#define HWIO_MSS_CLAMP_MEM_ADDR                                                    (MPSS_PERPH_REG_BASE      + 0x00001100)
#define HWIO_MSS_CLAMP_MEM_OFFS                                                    (MPSS_PERPH_REG_BASE_OFFS + 0x00001100)
#define HWIO_MSS_CLAMP_MEM_RMSK                                                           0xf
#define HWIO_MSS_CLAMP_MEM_IN          \
        in_dword_masked(HWIO_MSS_CLAMP_MEM_ADDR, HWIO_MSS_CLAMP_MEM_RMSK)
#define HWIO_MSS_CLAMP_MEM_INM(m)      \
        in_dword_masked(HWIO_MSS_CLAMP_MEM_ADDR, m)
#define HWIO_MSS_CLAMP_MEM_OUT(v)      \
        out_dword(HWIO_MSS_CLAMP_MEM_ADDR,v)
#define HWIO_MSS_CLAMP_MEM_OUTM(m,v) \
        out_dword_masked_ns(HWIO_MSS_CLAMP_MEM_ADDR,m,v,HWIO_MSS_CLAMP_MEM_IN)
#define HWIO_MSS_CLAMP_MEM_UNCLAMP_ALL_BMSK                                               0x8
#define HWIO_MSS_CLAMP_MEM_UNCLAMP_ALL_SHFT                                               0x3
#define HWIO_MSS_CLAMP_MEM_UNCLAMP_ALL_CLAMP_ALL_FVAL                                     0x0
#define HWIO_MSS_CLAMP_MEM_UNCLAMP_ALL_UNCLAMP_ALL_FVAL                                   0x1
#define HWIO_MSS_CLAMP_MEM_SPARE_2_TO_1_BMSK                                              0x6
#define HWIO_MSS_CLAMP_MEM_SPARE_2_TO_1_SHFT                                              0x1
#define HWIO_MSS_CLAMP_MEM_CLAMP_MEM_BMSK                                                 0x1
#define HWIO_MSS_CLAMP_MEM_CLAMP_MEM_SHFT                                                 0x0
#define HWIO_MSS_CLAMP_MEM_CLAMP_MEM_OFF_FVAL                                             0x0
#define HWIO_MSS_CLAMP_MEM_CLAMP_MEM_ON_FVAL                                              0x1

#define HWIO_MSS_CLAMP_IO_ADDR                                                     (MPSS_PERPH_REG_BASE      + 0x00001104)
#define HWIO_MSS_CLAMP_IO_OFFS                                                     (MPSS_PERPH_REG_BASE_OFFS + 0x00001104)
#define HWIO_MSS_CLAMP_IO_RMSK                                                           0x3b
#define HWIO_MSS_CLAMP_IO_IN          \
        in_dword_masked(HWIO_MSS_CLAMP_IO_ADDR, HWIO_MSS_CLAMP_IO_RMSK)
#define HWIO_MSS_CLAMP_IO_INM(m)      \
        in_dword_masked(HWIO_MSS_CLAMP_IO_ADDR, m)
#define HWIO_MSS_CLAMP_IO_OUT(v)      \
        out_dword(HWIO_MSS_CLAMP_IO_ADDR,v)
#define HWIO_MSS_CLAMP_IO_OUTM(m,v) \
        out_dword_masked_ns(HWIO_MSS_CLAMP_IO_ADDR,m,v,HWIO_MSS_CLAMP_IO_IN)
#define HWIO_MSS_CLAMP_IO_SPARE_5_TO_4_BMSK                                              0x30
#define HWIO_MSS_CLAMP_IO_SPARE_5_TO_4_SHFT                                               0x4
#define HWIO_MSS_CLAMP_IO_UNCLAMP_ALL_BMSK                                                0x8
#define HWIO_MSS_CLAMP_IO_UNCLAMP_ALL_SHFT                                                0x3
#define HWIO_MSS_CLAMP_IO_UNCLAMP_ALL_CLAMP_ALL_FVAL                                      0x0
#define HWIO_MSS_CLAMP_IO_UNCLAMP_ALL_UNCLAMP_ALL_FVAL                                    0x1
#define HWIO_MSS_CLAMP_IO_QLINK_PHY_BMSK                                                  0x2
#define HWIO_MSS_CLAMP_IO_QLINK_PHY_SHFT                                                  0x1
#define HWIO_MSS_CLAMP_IO_QLINK_PHY_OFF_FVAL                                              0x0
#define HWIO_MSS_CLAMP_IO_QLINK_PHY_ON_FVAL                                               0x1
#define HWIO_MSS_CLAMP_IO_MODEM_BMSK                                                      0x1
#define HWIO_MSS_CLAMP_IO_MODEM_SHFT                                                      0x0
#define HWIO_MSS_CLAMP_IO_MODEM_OFF_FVAL                                                  0x0
#define HWIO_MSS_CLAMP_IO_MODEM_ON_FVAL                                                   0x1


#endif /* __MSS_CLAMP_IO_H__ */

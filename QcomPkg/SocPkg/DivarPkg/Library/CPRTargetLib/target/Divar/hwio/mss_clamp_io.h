#ifndef __MSS_CLAMP_IO_H__
#define __MSS_CLAMP_IO_H__
/*
===========================================================================
*/
/**
    @file mss_clamp_io.h
    @brief Auto-generated HWIO interface include file.

    Reference chip release:
        SM6225 (Divar) [divar_v1.0_p3q3r44.1_MTO]
 
    This file contains HWIO register definitions for the following modules:
        MSS_PERPH_MSS_PERPH

    'Include' filters applied: MSS_PERPH_MSS_CLAMP_MEM[MSS_PERPH_MSS_PERPH] MSS_PERPH_MSS_CLAMP_IO[MSS_PERPH_MSS_PERPH] 

    Generation parameters: 
    { 'filename': 'mss_clamp_io.h',
      'header': '#include "msmhwiobase.h"',
      'module-filter-exclude': {},
      'module-filter-include': { 'MSS_PERPH_MSS_PERPH': [ 'MSS_PERPH_MSS_CLAMP_MEM',
                                                          'MSS_PERPH_MSS_CLAMP_IO']},
      'modules': ['MSS_PERPH_MSS_PERPH'],
      'output-fvals': True,
      'output-offsets': True,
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

    $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/CPRTargetLib/target/Divar/hwio/mss_clamp_io.h#2 $
    $DateTime: 2021/06/24 11:23:35 $
    $Author: pwbldsvc $

    ===========================================================================
*/

#include "msmhwiobase.h"

/*----------------------------------------------------------------------------
 * MODULE: MSS_PERPH_MSS_PERPH
 *--------------------------------------------------------------------------*/

#define MSS_PERPH_MSS_PERPH_REG_BASE                                                  (MSS_TOP_BASE            + 0x00181770)
#define MSS_PERPH_MSS_PERPH_REG_BASE_SIZE                                             0xd8b0
#define MSS_PERPH_MSS_PERPH_REG_BASE_USED                                             0xd890
#define MSS_PERPH_MSS_PERPH_REG_BASE_OFFS                                             0x00181770

#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_ADDR                                             (MSS_PERPH_MSS_PERPH_REG_BASE            + 0x4)
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_OFFS                                             (MSS_PERPH_MSS_PERPH_REG_BASE_OFFS + 0x4)
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_RMSK                                                    0x7
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_IN                    \
                in_dword_masked(HWIO_MSS_PERPH_MSS_CLAMP_MEM_ADDR, HWIO_MSS_PERPH_MSS_CLAMP_MEM_RMSK)
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_INM(m)            \
                in_dword_masked(HWIO_MSS_PERPH_MSS_CLAMP_MEM_ADDR, m)
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_OUT(v)            \
                out_dword(HWIO_MSS_PERPH_MSS_CLAMP_MEM_ADDR,v)
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_OUTM(m,v) \
                out_dword_masked_ns(HWIO_MSS_PERPH_MSS_CLAMP_MEM_ADDR,m,v,HWIO_MSS_PERPH_MSS_CLAMP_MEM_IN)
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_SPARE_BMSK                                              0x4
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_SPARE_SHFT                                                2
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_UNCLAMP_ALL_BMSK                                        0x2
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_UNCLAMP_ALL_SHFT                                          1
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_UNCLAMP_ALL_CLAMP_ALL_FVAL                              0x0
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_UNCLAMP_ALL_UNCLAMP_ALL_FVAL                            0x1
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_HM_CLAMP_BMSK                                           0x1
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_HM_CLAMP_SHFT                                             0
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_HM_CLAMP_OFF_FVAL                                       0x0
#define HWIO_MSS_PERPH_MSS_CLAMP_MEM_HM_CLAMP_ON_FVAL                                        0x1

#define HWIO_MSS_PERPH_MSS_CLAMP_IO_ADDR                                              (MSS_PERPH_MSS_PERPH_REG_BASE            + 0x8)
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_OFFS                                              (MSS_PERPH_MSS_PERPH_REG_BASE_OFFS + 0x8)
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_RMSK                                                    0xd0
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_IN                    \
                in_dword_masked(HWIO_MSS_PERPH_MSS_CLAMP_IO_ADDR, HWIO_MSS_PERPH_MSS_CLAMP_IO_RMSK)
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_INM(m)            \
                in_dword_masked(HWIO_MSS_PERPH_MSS_CLAMP_IO_ADDR, m)
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_OUT(v)            \
                out_dword(HWIO_MSS_PERPH_MSS_CLAMP_IO_ADDR,v)
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_OUTM(m,v) \
                out_dword_masked_ns(HWIO_MSS_PERPH_MSS_CLAMP_IO_ADDR,m,v,HWIO_MSS_PERPH_MSS_CLAMP_IO_IN)
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_SPARE_7_BMSK                                            0x80
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_SPARE_7_SHFT                                               7
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_UNCLAMP_ALL_BMSK                                        0x40
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_UNCLAMP_ALL_SHFT                                           6
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_UNCLAMP_ALL_CLAMP_ALL_FVAL                               0x0
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_UNCLAMP_ALL_UNCLAMP_ALL_FVAL                             0x1
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_BBRX_ADC_BMSK                                           0x10
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_BBRX_ADC_SHFT                                              4
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_BBRX_ADC_OFF_FVAL                                        0x0
#define HWIO_MSS_PERPH_MSS_CLAMP_IO_BBRX_ADC_ON_FVAL                                         0x1


#endif /* __MSS_CLAMP_IO_H__ */

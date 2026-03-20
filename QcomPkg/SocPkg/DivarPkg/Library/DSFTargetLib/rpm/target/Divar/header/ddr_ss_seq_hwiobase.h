///////////////////////////////////////////////////////////////////////////////////////////////
//
//  Qualcomm Technologies, Inc. Proprietary and Confidential.
//  Copyright(c) 2010-2021, Qualcomm Technologies, Inc. All rights reserved.
// 
//  All data and information contained herein is confidential and proprietary
//  information of Qualcomm Technologies, Inc. and all rights therein are
//  expressly reserved and protected by copyright or trade secret law. By
//  accepting or using this software, the recipient or user agrees that this
//  software and the information contained therein are held in confidence. Any
//  copy, reproduction or dissemination in whole or in part, without the prior
//  express written permission of Qualcomm Technologies, Inc is strictly
//  prohibited.
// 
//  This software may be subject to U.S. and international export, re-export
//  or transfer ("export") laws.  Diversion contrary to U.S. and international
//  law is strictly prohibited
// 
//  
///////////////////////////////////////////////////////////////////////////////////////////////
#ifndef __DDR_SS_SEQ_BASE_H__
#define __DDR_SS_SEQ_BASE_H__

	#include "HALhwio.h"


///////////////////////////////////////////////////////////////////////////////////////////////
// Instance Relative Offsets from Block ddr_ss
///////////////////////////////////////////////////////////////////////////////////////////////

#define SEQ_DDR_SS_MCCC_MCCC_OFFSET                                  0x00000000
#define SEQ_DDR_SS_MCCC_MCCC_MCCC_CH0_MCCC_CH_REGS_OFFSET            0x00000000
#define SEQ_DDR_SS_MCCC_MCCC_MCCC_MCCC_REGS_OFFSET                   0x00000200
#define SEQ_DDR_SS_BIMC_OFFSET                                       0x00003000
#define SEQ_DDR_SS_BIMC_GLOBAL0_OFFSET                               0x00003000
#define SEQ_DDR_SS_BIMC_GLOBAL1_OFFSET                               0x00004000
#define SEQ_DDR_SS_BIMC_GLOBAL2_OFFSET                               0x00005000
#define SEQ_DDR_SS_BIMC_BIMC_CONFIG_APU_OFFSET                       0x00007000
#define SEQ_DDR_SS_BIMC_BIMC_PERFMON_OFFSET                          0x00006000
#define SEQ_DDR_SS_BIMC_BIMC_DTE_OFFSET                              0x00009000
#define SEQ_DDR_SS_BIMC_BIMC_M_APP_MPORT_OFFSET                      0x0000b000
#define SEQ_DDR_SS_BIMC_BIMC_M_GPU_MPORT_OFFSET                      0x0000f000
#define SEQ_DDR_SS_BIMC_BIMC_M_MMSS_RT_MPORT_OFFSET                  0x00013000
#define SEQ_DDR_SS_BIMC_BIMC_M_MMSS_NRT_MPORT_OFFSET                 0x00017000
#define SEQ_DDR_SS_BIMC_BIMC_M_TCU_MPORT_OFFSET                      0x0001b000
#define SEQ_DDR_SS_BIMC_BIMC_M_MDSP_MPORT_OFFSET                     0x0001f000
#define SEQ_DDR_SS_BIMC_BIMC_M_SYS_MPORT_OFFSET                      0x00023000
#define SEQ_DDR_SS_BIMC_BIMC_M_APP_PROF_OFFSET                       0x0000c000
#define SEQ_DDR_SS_BIMC_BIMC_M_GPU_PROF_OFFSET                       0x00010000
#define SEQ_DDR_SS_BIMC_BIMC_M_MMSS_RT_PROF_OFFSET                   0x00014000
#define SEQ_DDR_SS_BIMC_BIMC_M_MMSS_NRT_PROF_OFFSET                  0x00018000
#define SEQ_DDR_SS_BIMC_BIMC_M_TCU_PROF_OFFSET                       0x0001c000
#define SEQ_DDR_SS_BIMC_BIMC_M_MDSP_PROF_OFFSET                      0x00020000
#define SEQ_DDR_SS_BIMC_BIMC_M_SYS_PROF_OFFSET                       0x00024000
#define SEQ_DDR_SS_BIMC_BIMC_S_DDR0_SCMO_OFFSET                      0x00033000
#define SEQ_DDR_SS_BIMC_BIMC_S_SYS_SWAY_OFFSET                       0x0003f000
#define SEQ_DDR_SS_BIMC_BIMC_S_DEFAULT_SWAY_OFFSET                   0x00047000
#define SEQ_DDR_SS_BIMC_BIMC_S_DDR0_ARB_OFFSET                       0x00034000
#define SEQ_DDR_SS_BIMC_BIMC_S_SYS_ARB_OFFSET                        0x00040000
#define SEQ_DDR_SS_BIMC_BIMC_S_DEFAULT_ARB_OFFSET                    0x00048000
#define SEQ_DDR_SS_BIMC_BIMC_S_DDR0_OFFSET                           0x00035000
#define SEQ_DDR_SS_BIMC_BIMC_S_DDR0_DPE_OFFSET                       0x00037000
#define SEQ_DDR_SS_BIMC_BIMC_S_DDR0_SHKE_OFFSET                      0x00038000
#define SEQ_DDR_SS_BIMC_BIMC_S_DDR0_DTTS_CFG_OFFSET                  0x00039000
#define SEQ_DDR_SS_BIMC_BIMC_S_DDR0_DTTS_SRAM_OFFSET                 0x0003a000
#define SEQ_DDR_SS_CH0_CA0_DDR_PHY_OFFSET                            0x00000000
#define SEQ_DDR_SS_CH0_CA1_DDR_PHY_OFFSET                            0x00001000
#define SEQ_DDR_SS_CH0_DQ0_DDR_PHY_OFFSET                            0x00002000
#define SEQ_DDR_SS_CH0_DQ1_DDR_PHY_OFFSET                            0x00003000
#define SEQ_DDR_SS_CH0_DQ2_DDR_PHY_OFFSET                            0x00004000
#define SEQ_DDR_SS_CH0_DQ3_DDR_PHY_OFFSET                            0x00005000
#define SEQ_DDR_SS_CH0_DDR_CC_OFFSET                                 0x00006000
#define SEQ_DDR_SS_DDR_REG_DDR_SS_REGS_OFFSET                        0x0000e000
#define SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET                        0x0001e000
#define SEQ_DDR_SS_DDRSS_AHB2PHY_BROADCAST_SWMAN1_OFFSET             0x0001f000


///////////////////////////////////////////////////////////////////////////////////////////////
// Instance Relative Offsets from Block mccc
///////////////////////////////////////////////////////////////////////////////////////////////

#define SEQ_MCCC_MCCC_CH0_MCCC_CH_REGS_OFFSET                        0x00000000
#define SEQ_MCCC_MCCC_MCCC_REGS_OFFSET                               0x00000200


///////////////////////////////////////////////////////////////////////////////////////////////
// Instance Relative Offsets from Block bimc
///////////////////////////////////////////////////////////////////////////////////////////////

#define SEQ_BIMC_GLOBAL0_OFFSET                                      0x00000000
#define SEQ_BIMC_GLOBAL1_OFFSET                                      0x00001000
#define SEQ_BIMC_GLOBAL2_OFFSET                                      0x00002000
#define SEQ_BIMC_BIMC_CONFIG_APU_OFFSET                              0x00004000
#define SEQ_BIMC_BIMC_PERFMON_OFFSET                                 0x00003000
#define SEQ_BIMC_BIMC_DTE_OFFSET                                     0x00006000
#define SEQ_BIMC_BIMC_M_APP_MPORT_OFFSET                             0x00008000
#define SEQ_BIMC_BIMC_M_GPU_MPORT_OFFSET                             0x0000c000
#define SEQ_BIMC_BIMC_M_MMSS_RT_MPORT_OFFSET                         0x00010000
#define SEQ_BIMC_BIMC_M_MMSS_NRT_MPORT_OFFSET                        0x00014000
#define SEQ_BIMC_BIMC_M_TCU_MPORT_OFFSET                             0x00018000
#define SEQ_BIMC_BIMC_M_MDSP_MPORT_OFFSET                            0x0001c000
#define SEQ_BIMC_BIMC_M_SYS_MPORT_OFFSET                             0x00020000
#define SEQ_BIMC_BIMC_M_APP_PROF_OFFSET                              0x00009000
#define SEQ_BIMC_BIMC_M_GPU_PROF_OFFSET                              0x0000d000
#define SEQ_BIMC_BIMC_M_MMSS_RT_PROF_OFFSET                          0x00011000
#define SEQ_BIMC_BIMC_M_MMSS_NRT_PROF_OFFSET                         0x00015000
#define SEQ_BIMC_BIMC_M_TCU_PROF_OFFSET                              0x00019000
#define SEQ_BIMC_BIMC_M_MDSP_PROF_OFFSET                             0x0001d000
#define SEQ_BIMC_BIMC_M_SYS_PROF_OFFSET                              0x00021000
#define SEQ_BIMC_BIMC_S_DDR0_SCMO_OFFSET                             0x00030000
#define SEQ_BIMC_BIMC_S_SYS_SWAY_OFFSET                              0x0003c000
#define SEQ_BIMC_BIMC_S_DEFAULT_SWAY_OFFSET                          0x00044000
#define SEQ_BIMC_BIMC_S_DDR0_ARB_OFFSET                              0x00031000
#define SEQ_BIMC_BIMC_S_SYS_ARB_OFFSET                               0x0003d000
#define SEQ_BIMC_BIMC_S_DEFAULT_ARB_OFFSET                           0x00045000
#define SEQ_BIMC_BIMC_S_DDR0_OFFSET                                  0x00032000
#define SEQ_BIMC_BIMC_S_DDR0_DPE_OFFSET                              0x00034000
#define SEQ_BIMC_BIMC_S_DDR0_SHKE_OFFSET                             0x00035000
#define SEQ_BIMC_BIMC_S_DDR0_DTTS_CFG_OFFSET                         0x00036000
#define SEQ_BIMC_BIMC_S_DDR0_DTTS_SRAM_OFFSET                        0x00037000


#endif


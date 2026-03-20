
/*
===========================================================================
*/
/**
  @file HWIOBaseMap.c
  @brief Auto-generated HWIO Device Configuration base file.

  DESCRIPTION:
    This file contains Device Configuration data structures for mapping
    physical and virtual memory for HWIO blocks.
*/
/*
  ===========================================================================
  
  Copyright (c) 2021 Qualcomm Technologies Incorporated.
  All Rights Reserved.
  Qualcomm Confidential and Proprietary
  
  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.
  
  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  Qualcomm Technologies Incorporated and all rights therein are expressly 
  reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of Qualcomm Technologies Incorporated.
  
  ===========================================================================

  $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Settings/HWIO/core/HWIOBaseMap.c#3 $
  $DateTime: 2021/06/21 23:53:15 $
  $Author: pwbldsvc $

  ===========================================================================
*/

/*=========================================================================
            Include Files
==========================================================================*/

#include "Drivers/HWIODxe/DalHWIO.h"
#include "../../../Include/msmhwiobase.h"

/*=========================================================================
            Data Definitions
==========================================================================*/

static HWIOModuleType HWIOModules_BOOT_ROM[] =
{
    { "BOOT_ROM_MPU32Q2N7S1V0_4_CL36M17L10_AHB",     0x000fe000, 0x00001200 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CORE_TOP_CSR[] =
{
    { "TCSR_MUTEX_RPU32Q2N7S1V0_64_CL36L12",         0x00000000, 0x00003000 },
    { "TCSR_TCSR_MUTEX",                             0x00040000, 0x00040000 },
    { "TCSR_REGS_RPU32Q2N7S1V0_64_CL36L12",          0x00080000, 0x00003000 },
    { "TCSR_TCSR_REGS",                              0x000c0000, 0x00040000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_TLMM[] =
{
    { "TLMM_XPU_EAST_XE",                            0x00800000, 0x00006780 },
    { "TLMM_EAST",                                   0x00900000, 0x00300000 },
    { "TLMM_XPU_SOUTH_XS",                           0x00400000, 0x00006780 },
    { "TLMM_SOUTH",                                  0x00500000, 0x00300000 },
    { "TLMM_XPU_WEST_XW",                            0x00000000, 0x00006780 },
    { "TLMM_WEST",                                   0x00100000, 0x00300000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CLK_CTL[] =
{
    { "GCC_CLK_CTL_REG",                             0x00000000, 0x001f0000 },
    { "GCC_RPU_RPU32Q2N7S1V0_200_CL36L12",           0x001f0000, 0x00007400 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_AHB2PHY_REFGENAHB2PHY_0[] =
{
    { "AHB2PHY_REFGENAHB2PHY_0_AHB2PHY_0_AHB2PHY_BROADCAST_SWMAN", 0x00003000, 0x00000400 },
    { "AHB2PHY_REFGENAHB2PHY_0_AHB2PHY_0_AHB2PHY_SWMAN", 0x00002000, 0x00000400 },
    { "AHB2PHY_REFGENPHY_REFGEN_0_PHY_REFGEN_0_CM_PHY_REFGEN", 0x00000000, 0x00000084 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_AHB2PHY_USBAHB2PHY_1[] =
{
    { "AHB2PHY_USBAHB2PHY_1_AHB2PHY_1_AHB2PHY_BROADCAST_SWMAN", 0x0000f000, 0x00000400 },
    { "AHB2PHY_USBAHB2PHY_1_AHB2PHY_1_AHB2PHY_SWMAN", 0x0000e000, 0x00000400 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_DP_PHY_CM_USB3_DP_CON_SW", 0x00005000, 0x00003000 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_DP_COM_USB3_DP_COM_USB3_DP_COM", 0x00005000, 0x0000003c },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_QSERDES_COM_USB3_QSERDES_COM_USB3_DP_QMP_PLL", 0x00006000, 0x000001c0 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_QSERDES_TXA_USB3_QSERDES_TXA_USB3_DP_QMP_TX", 0x00006200, 0x00000170 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_QSERDES_RXA_USB3_QSERDES_RXA_USB3_DP_QMP_RX", 0x00006400, 0x00000200 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_QSERDES_TXB_USB3_QSERDES_TXB_USB3_DP_QMP_TX", 0x00006600, 0x00000170 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_QSERDES_RXB_USB3_QSERDES_RXB_USB3_DP_QMP_RX", 0x00006800, 0x00000200 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_PCS_MISC_USB3_PCS_MISC_USB3_PCS_MISC", 0x00006a00, 0x00000018 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_PCS_USB3_PCS_USB3_PCS", 0x00006c00, 0x000001f0 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_PCS_USB3_USB3_PCS_USB3_USB3_PCS_USB3", 0x00006f00, 0x00000060 },
    { "AHB2PHY_USBUSB3_DP_PHY_USB3_PCS_LN_USB3_PCS_LN_USB3_PCS_LANE", 0x00006b00, 0x00000044 },
    { "AHB2PHY_USBUSB3_DP_PHY_DP_QSERDES_COM_DP_QSERDES_COM_USB3_DP_QMP_PLL", 0x00007000, 0x000001c0 },
    { "AHB2PHY_USBUSB3_DP_PHY_DP_QSERDES_TX0_DP_QSERDES_TX0_USB3_DP_QMP_TX", 0x00007200, 0x00000170 },
    { "AHB2PHY_USBUSB3_DP_PHY_DP_QSERDES_RX0_DP_QSERDES_RX0_USB3_DP_QMP_RX", 0x00007400, 0x00000200 },
    { "AHB2PHY_USBUSB3_DP_PHY_DP_QSERDES_TX1_DP_QSERDES_TX1_USB3_DP_QMP_TX", 0x00007600, 0x00000170 },
    { "AHB2PHY_USBUSB3_DP_PHY_DP_QSERDES_RX1_DP_QSERDES_RX1_USB3_DP_QMP_RX", 0x00007800, 0x00000200 },
    { "AHB2PHY_USBUSB3_DP_PHY_DP_DP_DP_PHY",         0x00007a00, 0x00000198 },
    { "AHB2PHY_USBUSB2PHY_PRIM_USB2PHY_PRIM_CM_DWC_USB2", 0x00003000, 0x00000114 },
    { "AHB2PHY_USBEUD_EUD_EUD",                      0x00000000, 0x00003000 },
    { "AHB2PHY_USBEUD_ACORE",                        0x00000000, 0x00001000 },
    { "AHB2PHY_USBEUD_MODE_MANAGER",                 0x00001000, 0x00001000 },
    { "AHB2PHY_USBEUD_MODE_MANAGER2",                0x00002000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_VSENSE_CONTROLLER[] =
{
    { "VSENSE_CONTROLLER",                           0x00000000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CX_CPR3[] =
{
    { "CX_CPR3",                                     0x00000000, 0x00004000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_MX_CPR3[] =
{
    { "MX_CPR3",                                     0x00000000, 0x00004000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_QM_MPU_CFG_QM_MPU_WRAPPER[] =
{
    { "QM_MPU_CFG_QM_MPU_CFG_QM_MPU_CFG_MPU32Q2N7S1V0_4_CL36M23L12_AHB", 0x00000000, 0x00001200 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CNOC_MS_MPU_CFG[] =
{
    { "CNOC_MS_MPU_CFG",                             0x00000000, 0x00002400 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CNOC_SNOC_MS_MPU_CFG[] =
{
    { "CNOC_SNOC_MS_MPU_CFG",                        0x00000000, 0x00002000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_MDSP_MPU_CFG_MPU32Q2N7S1V0_16_CL36M35L12_AHB[] =
{
    { "MDSP_MPU_CFG_MPU32Q2N7S1V0_16_CL36M35L12_AHB", 0x00000000, 0x00001800 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_SYSTEM_NOC[] =
{
    { "SYSTEM_NOC",                                  0x00000000, 0x0005d080 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CONFIG_NOC[] =
{
    { "CONFIG_NOC",                                  0x00000000, 0x00009200 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CRYPTO0_CRYPTO_TOP[] =
{
    { "CRYPTO0_CRYPTO",                              0x0003a000, 0x00006000 },
    { "CRYPTO0_CRYPTO_BAM",                          0x00004000, 0x00024000 },
    { "CRYPTO0_CRYPTO_BAM_XPU3_BAM",                 0x00001000, 0x00003000 },
    { "CRYPTO0_CRYPTO_BAM_VMIDMT_BAM",               0x00000000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_SECURITY_CONTROL[] =
{
    { "SECURITY_CONTROL_CORE",                       0x00000000, 0x00007000 },
    { "SECURE_CHANNEL",                              0x00008000, 0x00003000 },
    { "SEC_CTRL_APU_APU32Q2N7S1V0_25_CL36",          0x0000e000, 0x00001c80 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_PRNG_CFG_PRNG_TOP[] =
{
    { "PRNG_CFG_CM_CM_PRNG_CM",                      0x00000000, 0x00001000 },
    { "PRNG_CFG_TZ_TZ_PRNG_TZ",                      0x00001000, 0x00001000 },
    { "PRNG_CFG_MSA_MSA_PRNG_SUB",                   0x00002000, 0x00001000 },
    { "PRNG_CFG_EE2_EE2_PRNG_SUB",                   0x00003000, 0x00001000 },
    { "PRNG_CFG_EE3_EE3_PRNG_SUB",                   0x00004000, 0x00001000 },
    { "PRNG_CFG_EE4_EE4_PRNG_SUB",                   0x00005000, 0x00001000 },
    { "PRNG_CFG_EE5_EE5_PRNG_SUB",                   0x00006000, 0x00001000 },
    { "PRNG_CFG_EE6_EE6_PRNG_SUB",                   0x00007000, 0x00001000 },
    { "PRNG_CFG_EE7_EE7_PRNG_SUB",                   0x00008000, 0x00001000 },
    { "PRNG_CFG_EE8_EE8_PRNG_SUB",                   0x00009000, 0x00001000 },
    { "PRNG_CFG_EE9_EE9_PRNG_SUB",                   0x0000a000, 0x00001000 },
    { "PRNG_CFG_EE10_EE10_PRNG_SUB",                 0x0000b000, 0x00001000 },
    { "PRNG_CFG_EE11_EE11_PRNG_SUB",                 0x0000c000, 0x00001000 },
    { "PRNG_CFG_EE12_EE12_PRNG_SUB",                 0x0000d000, 0x00001000 },
    { "PRNG_CFG_EE13_EE13_PRNG_SUB",                 0x0000e000, 0x00001000 },
    { "PRNG_CFG_EE14_EE14_PRNG_SUB",                 0x0000f000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_RAMBLUR_PIMEM[] =
{
    { "RAMBLUR_PIMEM_REGS",                          0x00000000, 0x00004000 },
    { "RAMBLUR_PIMEM_APU_APU32Q2N7S1V1_2_CL36",      0x00004000, 0x00001100 },
    { "RAMBLUR_PIMEM_MPU_MPU32Q2N7S1V1_8_CL36M25L10_AXI", 0x00006000, 0x00001400 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_QM[] =
{
    { "QM",                                          0x00000000, 0x00004000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CAMERA_RT_THROTTLE_THROTTLE_WRAPPER_1[] =
{
    { "CAMERA_RT_THROTTLE_THROTTLE_0_THROTTLE_0_THROTTLE", 0x00000000, 0x00000100 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CAMERA_NRT_THROTTLE_THROTTLE_WRAPPER_1[] =
{
    { "CAMERA_NRT_THROTTLE_THROTTLE_0_THROTTLE_0_THROTTLE", 0x00000000, 0x00000100 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_MDSS_THROTTLE_THROTTLE_WRAPPER_1[] =
{
    { "MDSS_THROTTLE_THROTTLE_0_THROTTLE_0_THROTTLE", 0x00000000, 0x00000100 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_VIDEO_THROTTLE_THROTTLE_BWMON_WRAPPER_1[] =
{
    { "VIDEO_THROTTLE_THROTTLE_0_THROTTLE_0_THROTTLE", 0x00000000, 0x00000100 },
    { "VIDEO_THROTTLE_BWMON_BWMON_BWMON_1_2",        0x00000200, 0x00000600 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_GPU_THROTTLE_THROTTLE_BWMON_WRAPPER_1[] =
{
    { "GPU_THROTTLE_THROTTLE_0_THROTTLE_0_THROTTLE", 0x00000000, 0x00000100 },
    { "GPU_THROTTLE_BWMON_BWMON_BWMON_1_2",          0x00000200, 0x00000600 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CDSP_THROTTLE_THROTTLE_BWMON_WRAPPER_1[] =
{
    { "CDSP_THROTTLE_THROTTLE_0_THROTTLE_0_THROTTLE", 0x00000000, 0x00000100 },
    { "CDSP_THROTTLE_BWMON_BWMON_BWMON_1_2",         0x00000200, 0x00000600 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_APSS_THROTTLE_THROTTLE_BWMON_WRAPPER_1[] =
{
    { "APSS_THROTTLE_THROTTLE_0_THROTTLE_0_THROTTLE", 0x00000000, 0x00000100 },
    { "APSS_THROTTLE_BWMON_BWMON_BWMON_1_2",         0x00000200, 0x00000600 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_OCIMEM_WRAPPER_CSR[] =
{
    { "OCIMEM_CSR",                                  0x00000000, 0x00000800 },
    { "OCIMEM_APU_WRAPPER",                          0x00002000, 0x00001100 },
    { "OCIMEM_APU",                                  0x00002000, 0x00001100 },
    { "OCIMEM_MPU_WRAPPER",                          0x00004000, 0x00001400 },
    { "OCIMEM_MPU",                                  0x00004000, 0x00001400 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_QC_DCC_KAMORTA_12KB4LL[] =
{
    { "DCC_APU",                                     0x00000000, 0x00001300 },
    { "DCC_CFG",                                     0x00002000, 0x00001000 },
    { "DCC_RAM",                                     0x0000d000, 0x00003000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_PMIC_ARB[] =
{
    { "SPMI_CFG_TOP",                                0x00000000, 0x00030000 },
    { "SPMI_GENI_CFG",                               0x0000a000, 0x00000700 },
    { "SPMI_CFG",                                    0x0000a700, 0x00025900 },
    { "SPMI_PIC_OWNER",                              0x02300000, 0x000a0000 },
    { "PMIC_ARB_MGPI",                               0x00060000, 0x00080008 },
    { "PMIC_ARB_MPU32Q2N7S1V1_25_CL36M27L12_AHB",    0x00030000, 0x00001c80 },
    { "PMIC_ARB_CORE",                               0x00040000, 0x00010000 },
    { "PMIC_ARB_CORE_REGISTERS",                     0x00200000, 0x02000000 },
    { "PMIC_ARB_CORE_REGISTERS_OBS",                 0x02200000, 0x00100000 },
    { "OBS_ACC",                                     0x00050000, 0x00000400 },
    { "PMIC_ARB_XBL_SEC",                            0x00170000, 0x00000040 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_MAPSS[] =
{
    { "MPM",                                         0x00000000, 0x00001000 },
    { "G_CTRL_CNTR",                                 0x00001000, 0x00001000 },
    { "G_RD_CNTR",                                   0x00002000, 0x00001000 },
    { "SLP_CNTR",                                    0x00003000, 0x00001000 },
    { "QTIMR_AC",                                    0x00004000, 0x00001000 },
    { "QTIMR_V1",                                    0x00005000, 0x00001000 },
    { "TSYNC",                                       0x00006000, 0x00001000 },
    { "WDOG",                                        0x00007000, 0x00000020 },
    { "MAPSS_APU",                                   0x00008000, 0x00001880 },
    { "PSHOLD",                                      0x0000b000, 0x00001000 },
    { "MAPSS_CC",                                    0x0000c000, 0x00004000 },
    { "TSENS0",                                      0x00010000, 0x00001000 },
    { "TSENS0_TM",                                   0x00011000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_DDR_SS[] =
{
    { "MCCC_MCCC",                                   0x00000000, 0x00000800 },
    { "MCCC_MCCC_CH0_MCCC_CH0_MCCC_CH_REGS",         0x00000000, 0x00000100 },
    { "MCCC_MCCC_REGS",                              0x00000200, 0x00000100 },
    { "BIMC",                                        0x00003000, 0x00080000 },
    { "BIMC_GLOBAL0",                                0x00003000, 0x00001000 },
    { "BIMC_GLOBAL1",                                0x00004000, 0x00001000 },
    { "BIMC_GLOBAL2",                                0x00005000, 0x00001000 },
    { "BIMC_CONFIG_APU",                             0x00007000, 0x00001800 },
    { "BIMC_PERFMON",                                0x00006000, 0x00001000 },
    { "BIMC_DTE",                                    0x00009000, 0x0000005c },
    { "BIMC_M_APP_MPORT",                            0x0000b000, 0x00001000 },
    { "BIMC_M_GPU_MPORT",                            0x0000f000, 0x00001000 },
    { "BIMC_M_MMSS_RT_MPORT",                        0x00013000, 0x00001000 },
    { "BIMC_M_MMSS_NRT_MPORT",                       0x00017000, 0x00001000 },
    { "BIMC_M_TCU_MPORT",                            0x0001b000, 0x00001000 },
    { "BIMC_M_MDSP_MPORT",                           0x0001f000, 0x00001000 },
    { "BIMC_M_SYS_MPORT",                            0x00023000, 0x00001000 },
    { "BIMC_M_APP_PROF",                             0x0000c000, 0x00001000 },
    { "BIMC_M_GPU_PROF",                             0x00010000, 0x00001000 },
    { "BIMC_M_MMSS_RT_PROF",                         0x00014000, 0x00001000 },
    { "BIMC_M_MMSS_NRT_PROF",                        0x00018000, 0x00001000 },
    { "BIMC_M_TCU_PROF",                             0x0001c000, 0x00001000 },
    { "BIMC_M_MDSP_PROF",                            0x00020000, 0x00001000 },
    { "BIMC_M_SYS_PROF",                             0x00024000, 0x00001000 },
    { "BIMC_S_DDR0_SCMO",                            0x00033000, 0x00001000 },
    { "BIMC_S_SYS_SWAY",                             0x0003f000, 0x00001000 },
    { "BIMC_S_DEFAULT_SWAY",                         0x00047000, 0x00001000 },
    { "BIMC_S_DDR0_ARB",                             0x00034000, 0x00001000 },
    { "BIMC_S_SYS_ARB",                              0x00040000, 0x00001000 },
    { "BIMC_S_DEFAULT_ARB",                          0x00048000, 0x00001000 },
    { "BIMC_S_DDR0",                                 0x00035000, 0x00001c80 },
    { "BIMC_S_DDR0_DPE",                             0x00037000, 0x00001000 },
    { "BIMC_S_DDR0_SHKE",                            0x00038000, 0x00001000 },
    { "BIMC_S_DDR0_DTTS_CFG",                        0x00039000, 0x00001000 },
    { "BIMC_S_DDR0_DTTS_SRAM",                       0x0003a000, 0x00004000 },
    { "CH0_CA0_DDR_PHY",                             0x00083000, 0x00001000 },
    { "CH0_CA1_DDR_PHY",                             0x00084000, 0x00001000 },
    { "CH0_DQ0_DDR_PHY",                             0x00085000, 0x00001000 },
    { "CH0_DQ1_DDR_PHY",                             0x00086000, 0x00001000 },
    { "CH0_DQ2_DDR_PHY",                             0x00087000, 0x00001000 },
    { "CH0_DQ3_DDR_PHY",                             0x00088000, 0x00001000 },
    { "CH0_DDR_CC",                                  0x00089000, 0x00001000 },
    { "DDR_REG_DDR_SS_REGS",                         0x00091000, 0x00000400 },
    { "DDRSS_AHB2PHY_SWMAN",                         0x000a1000, 0x00000400 },
    { "DDRSS_AHB2PHY_BROADCAST_SWMAN1",              0x000a2000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_RPM_MSG_RAM[] =
{
    { "RPM_MSG_RAM",                                 0x00000000, 0x00008000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_RPM[] =
{
    { "RPM_CODE",                                    0x00000000, 0x00028000 },
    { "RPM_DATA",                                    0x00090000, 0x00014000 },
    { "RPM_DEC",                                     0x00080000, 0x00002000 },
    { "RPM_QTMR_AC",                                 0x00082000, 0x00001000 },
    { "RPM_F0_QTMR_V1_F0",                           0x00083000, 0x00001000 },
    { "RPM_F1_QTMR_V1_F1",                           0x00084000, 0x00001000 },
    { "RPM_MSTR_MPU",                                0x00086000, 0x00001a00 },
    { "RPM_VMIDMT",                                  0x00088000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_PERIPH_SS_PDM_PERPH_WEB[] =
{
    { "PERIPH_SS_PDM_WEB_TCXO4",                     0x00000000, 0x00004000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_PERIPH_SS_SDC1_SDCC5_TOP[] =
{
    { "PERIPH_SS_SDC1_SDCC_SDCC5_HC",                0x00004000, 0x00001000 },
    { "PERIPH_SS_SDC1_SDCC_SDCC5_HC_CMDQ",           0x00005000, 0x00001000 },
    { "PERIPH_SS_SDC1_SDCC_ICE",                     0x00008000, 0x00008000 },
    { "PERIPH_SS_SDC1_SDCC_ICE_REGS",                0x00008000, 0x00002000 },
    { "PERIPH_SS_SDC1_SDCC_ICE_LUT_KEYS",            0x0000a000, 0x00002000 },
    { "PERIPH_SS_SDC1_SDCC_ICE_XPU3",                0x0000c000, 0x00001200 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_PERIPH_SS_SDC2_SDCC5_TOP[] =
{
    { "PERIPH_SS_SDC2_SDCC_SDCC5_HC",                0x00004000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_UFS_MEM_UFS_2LANE_G3_REGS[] =
{
    { "UFS_MEM_UFS",                                 0x00004000, 0x00003000 },
    { "UFS_MEM_MPHY_UFS",                            0x00007000, 0x00000e00 },
    { "UFS_MEM_QSERDES_COM_QSERDES_COM_UFS_QMP_PLL", 0x00007000, 0x000001c0 },
    { "UFS_MEM_UFS_PHY_UFS_PHY_UFS_PCS_2",           0x00007200, 0x00000040 },
    { "UFS_MEM_QSERDES_TX0_QSERDES_TX0_UFS_QMP_TX",  0x00007400, 0x00000170 },
    { "UFS_MEM_QSERDES_RX0_QSERDES_RX0_UFS_QMP_RX",  0x00007600, 0x00000200 },
    { "UFS_MEM_QSERDES_TX1_QSERDES_TX1_UFS_QMP_TX",  0x00007800, 0x00000170 },
    { "UFS_MEM_QSERDES_RX1_QSERDES_RX1_UFS_QMP_RX",  0x00007a00, 0x00000200 },
    { "UFS_MEM_UFS_PHY_UFS_PHY_UFS_PCS",             0x00007c00, 0x00000200 },
    { "UFS_MEM_ICE",                                 0x00010000, 0x00008000 },
    { "UFS_MEM_ICE_REGS",                            0x00010000, 0x00002000 },
    { "UFS_MEM_ICE_LUT_KEYS",                        0x00012000, 0x00002000 },
    { "UFS_MEM_ICE_XPU3",                            0x00014000, 0x00001200 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_QUPV3_0_QUPV3_ID_3[] =
{
    { "QUPV3_0_GSI_TOP",                             0x00000000, 0x00060000 },
    { "QUPV3_0_GSI",                                 0x00004000, 0x00050000 },
    { "QUPV3_0_XPU3",                                0x00000000, 0x00003000 },
    { "QUPV3_0_QUPV3_SE_WRAPPER",                    0x00080000, 0x00020000 },
    { "QUPV3_0_SE0",                                 0x00080000, 0x00004000 },
    { "QUPV3_0_SE0_GENI4_CFG",                       0x00080000, 0x00000100 },
    { "QUPV3_0_SE0_GENI4_IMAGE_REGS",                0x00080100, 0x00000500 },
    { "QUPV3_0_SE0_GENI4_DATA",                      0x00080600, 0x00000600 },
    { "QUPV3_0_SE0_QUPV3_SE_DMA",                    0x00080c00, 0x00000400 },
    { "QUPV3_0_SE0_GENI4_IMAGE",                     0x00081000, 0x00001000 },
    { "QUPV3_0_SE0_QUPV3_SEC",                       0x00082000, 0x00001000 },
    { "QUPV3_0_SE1",                                 0x00084000, 0x00004000 },
    { "QUPV3_0_SE1_GENI4_CFG",                       0x00084000, 0x00000100 },
    { "QUPV3_0_SE1_GENI4_IMAGE_REGS",                0x00084100, 0x00000500 },
    { "QUPV3_0_SE1_GENI4_DATA",                      0x00084600, 0x00000600 },
    { "QUPV3_0_SE1_QUPV3_SE_DMA",                    0x00084c00, 0x00000400 },
    { "QUPV3_0_SE1_GENI4_IMAGE",                     0x00085000, 0x00001000 },
    { "QUPV3_0_SE1_QUPV3_SEC",                       0x00086000, 0x00001000 },
    { "QUPV3_0_SE2",                                 0x00088000, 0x00004000 },
    { "QUPV3_0_SE2_GENI4_CFG",                       0x00088000, 0x00000100 },
    { "QUPV3_0_SE2_GENI4_IMAGE_REGS",                0x00088100, 0x00000500 },
    { "QUPV3_0_SE2_GENI4_DATA",                      0x00088600, 0x00000600 },
    { "QUPV3_0_SE2_QUPV3_SE_DMA",                    0x00088c00, 0x00000400 },
    { "QUPV3_0_SE2_GENI4_IMAGE",                     0x00089000, 0x00001000 },
    { "QUPV3_0_SE2_QUPV3_SEC",                       0x0008a000, 0x00001000 },
    { "QUPV3_0_SE3",                                 0x0008c000, 0x00004000 },
    { "QUPV3_0_SE3_GENI4_CFG",                       0x0008c000, 0x00000100 },
    { "QUPV3_0_SE3_GENI4_IMAGE_REGS",                0x0008c100, 0x00000500 },
    { "QUPV3_0_SE3_GENI4_DATA",                      0x0008c600, 0x00000600 },
    { "QUPV3_0_SE3_QUPV3_SE_DMA",                    0x0008cc00, 0x00000400 },
    { "QUPV3_0_SE3_GENI4_IMAGE",                     0x0008d000, 0x00001000 },
    { "QUPV3_0_SE3_QUPV3_SEC",                       0x0008e000, 0x00001000 },
    { "QUPV3_0_SE4",                                 0x00090000, 0x00004000 },
    { "QUPV3_0_SE4_GENI4_CFG",                       0x00090000, 0x00000100 },
    { "QUPV3_0_SE4_GENI4_IMAGE_REGS",                0x00090100, 0x00000500 },
    { "QUPV3_0_SE4_GENI4_DATA",                      0x00090600, 0x00000600 },
    { "QUPV3_0_SE4_QUPV3_SE_DMA",                    0x00090c00, 0x00000400 },
    { "QUPV3_0_SE4_GENI4_IMAGE",                     0x00091000, 0x00001000 },
    { "QUPV3_0_SE4_QUPV3_SEC",                       0x00092000, 0x00001000 },
    { "QUPV3_0_SE5",                                 0x00094000, 0x00004000 },
    { "QUPV3_0_SE5_GENI4_CFG",                       0x00094000, 0x00000100 },
    { "QUPV3_0_SE5_GENI4_IMAGE_REGS",                0x00094100, 0x00000500 },
    { "QUPV3_0_SE5_GENI4_DATA",                      0x00094600, 0x00000600 },
    { "QUPV3_0_SE5_QUPV3_SE_DMA",                    0x00094c00, 0x00000400 },
    { "QUPV3_0_SE5_GENI4_IMAGE",                     0x00095000, 0x00001000 },
    { "QUPV3_0_SE5_QUPV3_SEC",                       0x00096000, 0x00001000 },
    { "QUPV3_0_QUPV3_COMMON",                        0x000c0000, 0x00002000 },
    { "QUPV3_0_VMIDMT_SMR_48_SSD6_SID6_MA48_SP48_36", 0x000c6000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_USB3_PRI_USB30_PRIM[] =
{
    { "USB3_PRI_DWC_USB3",                           0x00000000, 0x0000e000 },
    { "USB3_PRI_USB30_QSRAM_REGS",                   0x000fc000, 0x00000100 },
    { "USB3_PRI_USB30_QSCRATCH",                     0x000f8800, 0x00000400 },
    { "USB3_PRI_USB30_DBM_REGFILE",                  0x000f8000, 0x00000400 },
    { "USB3_PRI_USB30_BAM",                          0x00104000, 0x00017000 },
    { "USB3_PRI_USB30_LPC_DESC_RAM_REGS",            0x00180000, 0x00004000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_IPA_0_IPA_WRAPPER[] =
{
    { "IPA_0_IPA_UC",                                0x00060000, 0x00014000 },
    { "IPA_0_IPA_UC_IPA_UC_RAM",                     0x00060000, 0x0000a000 },
    { "IPA_0_IPA_UC_IPA_UC_PER",                     0x00070000, 0x00002000 },
    { "IPA_0_IPA_UC_IPA_UC_MBOX",                    0x00072000, 0x00002000 },
    { "IPA_0_IPA_RAM",                               0x00047000, 0x00019000 },
    { "IPA_0_IPA_EE",                                0x00043000, 0x00004000 },
    { "IPA_0_IPA_DEBUG",                             0x00042000, 0x00001000 },
    { "IPA_0_IPA_CFG",                               0x00040000, 0x00002000 },
    { "IPA_0_IPA_VMIDMT",                            0x00030000, 0x00001000 },
    { "IPA_0_GSI_TOP",                               0x00000000, 0x00030000 },
    { "IPA_0_GSI_TOP_GSI",                           0x00004000, 0x00028000 },
    { "IPA_0_GSI_TOP_XPU3",                          0x00000000, 0x00002000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_GFX[] =
{
    { "GPU_RBBM_BLK_DEC0",                           0x00000000, 0x00001800 },
    { "GPU_RBBM_BLK_DEC1",                           0x0003d000, 0x00003000 },
    { "GPU_CP_BLK_DEC0",                             0x00002000, 0x00001000 },
    { "GPU_CP_BLK_DEC1",                             0x0003c000, 0x00001000 },
    { "GPU_VSC_BLK_DEC0",                            0x00003000, 0x00000800 },
    { "GPU_UCHE_BLK_DEC0",                           0x00003800, 0x00000800 },
    { "GPU_GBIF_BLK_DEC0",                           0x0000c000, 0x00014000 },
    { "GPU_GRAS_BLK_DEC0",                           0x00020000, 0x00001000 },
    { "GPU_GRAS_BLK_DEC1",                           0x00021000, 0x00000800 },
    { "GPU_GRAS_BLK_DEC2",                           0x00021800, 0x00000800 },
    { "GPU_RB_BLK_DEC0",                             0x00022000, 0x00001000 },
    { "GPU_RB_BLK_DEC1",                             0x00023000, 0x00000800 },
    { "GPU_RB_BLK_DEC2",                             0x00023800, 0x00000800 },
    { "GPU_VPC_BLK_DEC0",                            0x00024000, 0x00000400 },
    { "GPU_VPC_BLK_DEC1",                            0x00024400, 0x00000400 },
    { "GPU_VPC_BLK_DEC2",                            0x00024800, 0x00000400 },
    { "GPU_VPC_BLK_DEC3",                            0x00024c00, 0x00000400 },
    { "GPU_VPC_BLK_DEC4",                            0x00025000, 0x00000200 },
    { "GPU_VPC_BLK_DEC5",                            0x00025200, 0x00000200 },
    { "GPU_VPC_BLK_DEC6",                            0x00025400, 0x00000200 },
    { "GPU_VPC_BLK_DEC7",                            0x00025600, 0x00000200 },
    { "GPU_VPC_BLK_DEC8",                            0x00025800, 0x00000800 },
    { "GPU_VPC_BLK_DEC9",                            0x00035000, 0x00000800 },
    { "GPU_PC_BLK_DEC0",                             0x00026000, 0x00000600 },
    { "GPU_PC_BLK_DEC1",                             0x00026600, 0x00000600 },
    { "GPU_PC_BLK_DEC2",                             0x00026c00, 0x00000400 },
    { "GPU_PC_BLK_DEC3",                             0x00027000, 0x00000300 },
    { "GPU_PC_BLK_DEC4",                             0x00027300, 0x00000300 },
    { "GPU_PC_BLK_DEC5",                             0x00027600, 0x00000200 },
    { "GPU_PC_BLK_DEC6",                             0x00027800, 0x00000800 },
    { "GPU_VFD_BLK_DEC0",                            0x00028000, 0x00001000 },
    { "GPU_VFD_BLK_DEC1",                            0x00029000, 0x00000800 },
    { "GPU_VFD_BLK_DEC2",                            0x00029800, 0x00000800 },
    { "GPU_SP_BLK_DEC0",                             0x0002a000, 0x00000600 },
    { "GPU_SP_BLK_DEC1",                             0x0002a600, 0x00000600 },
    { "GPU_SP_BLK_DEC2",                             0x0002ac00, 0x00000400 },
    { "GPU_SP_BLK_DEC3",                             0x0002b000, 0x00000300 },
    { "GPU_SP_BLK_DEC4",                             0x0002b300, 0x00000300 },
    { "GPU_SP_BLK_DEC5",                             0x0002b600, 0x00000200 },
    { "GPU_SP_BLK_DEC6",                             0x0002b800, 0x00000800 },
    { "GPU_TPL1_BLK_DEC0",                           0x0002c000, 0x00000600 },
    { "GPU_TPL1_BLK_DEC1",                           0x0002c600, 0x00000600 },
    { "GPU_TPL1_BLK_DEC2",                           0x0002cc00, 0x00000400 },
    { "GPU_TPL1_BLK_DEC3",                           0x0002d000, 0x00000300 },
    { "GPU_TPL1_BLK_DEC4",                           0x0002d300, 0x00000300 },
    { "GPU_TPL1_BLK_DEC5",                           0x0002d600, 0x00000200 },
    { "GPU_TPL1_BLK_DEC6",                           0x0002d800, 0x00000800 },
    { "GPU_HLSQ_BLK_DEC0",                           0x0002e000, 0x00000600 },
    { "GPU_HLSQ_BLK_DEC1",                           0x0002e600, 0x00000600 },
    { "GPU_HLSQ_BLK_DEC2",                           0x0002ec00, 0x00000400 },
    { "GPU_HLSQ_BLK_DEC3",                           0x0002f000, 0x00000300 },
    { "GPU_HLSQ_BLK_DEC4",                           0x0002f300, 0x00000300 },
    { "GPU_HLSQ_BLK_DEC5",                           0x0002f600, 0x00000200 },
    { "GPU_HLSQ_BLK_DEC6",                           0x0002f800, 0x00002800 },
    { "GPU_HLSQ_BLK_DEC7",                           0x00032000, 0x00002800 },
    { "GPU_GMU_AO_BLK_DEC0",                         0x0008ec00, 0x00000400 },
    { "GPU_GMU_CX_BLK_DEC0",                         0x0007d000, 0x0000c000 },
    { "GPU_DBGC_BLK_DEC0",                           0x00001800, 0x00000800 },
    { "GPU_CX_DBGC_BLK_DEC0",                        0x00061000, 0x00000800 },
    { "GPU_BROADCAST_BLK_DEC0",                      0x00035800, 0x00000400 },
    { "GPU_BROADCAST_BLK_DEC1",                      0x00035c00, 0x00000400 },
    { "GPU_SMMU_APERTURE_BLK_DEC0",                  0x00060000, 0x00001000 },
    { "GPU_CX_MISC_BLK_DEC0",                        0x0009e000, 0x00001000 },
    { "GPU_SMMU",                                    0x000a0000, 0x00040000 },
    { "GPU_GFX_MMU500_SMMU_GFX",                     0x000a0000, 0x00010000 },
    { "GPU_SMMU_SS_LOCAL",                           0x000c0000, 0x00020000 },
    { "GPUCC",                                       0x00090000, 0x00009000 },
    { "GPUCC_GPU_CC_GPU_CC_GPU_CC_REG",              0x00090000, 0x00009000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_VIDEO_SS_WRAPPER[] =
{
    { "VENUS",                                       0x00000000, 0x000f0000 },
    { "TOP_BASE",                                    0x00000000, 0x00000400 },
    { "VCODEC_TOP",                                  0x00000000, 0x00000400 },
    { "VSP_BASE",                                    0x00000400, 0x00000c00 },
    { "VCODEC_VSP_TOP",                              0x00000400, 0x00000400 },
    { "VCODEC_VSP_CCE",                              0x00000800, 0x00000400 },
    { "VCODEC_VSP_BSE",                              0x00000c00, 0x00000400 },
    { "VPP_BASE",                                    0x00001000, 0x00001c00 },
    { "VCODEC_VPP_TOP",                              0x00001000, 0x00000400 },
    { "VCODEC_VPP_SE",                               0x00001400, 0x00000400 },
    { "VCODEC_VPP_PE",                               0x00001800, 0x00000400 },
    { "VCODEC_VPP_TE",                               0x00001c00, 0x00000400 },
    { "VCODEC_VPP_FE",                               0x00002000, 0x00000400 },
    { "VCODEC_VPP_ISE",                              0x00002400, 0x00000400 },
    { "DMA_BASE",                                    0x00003800, 0x00000800 },
    { "VCODEC_DMA",                                  0x00003800, 0x00000800 },
    { "VIDEO_NOC",                                   0x00004000, 0x00000580 },
    { "VENUS_CPU_BASE",                              0x00090000, 0x00020000 },
    { "CPU_WD",                                      0x00090000, 0x00001000 },
    { "CPU_CS",                                      0x000a0000, 0x00001000 },
    { "VENUS_WRAPPER_BASE",                          0x000b0000, 0x00020000 },
    { "VENUS_WRAPPER_TOP",                           0x000b0000, 0x00002000 },
    { "VENUS_WRAPPER_TZ",                            0x000c0000, 0x00002000 },
    { "VENUS_CPU_NOC_LT",                            0x000d0080, 0x00000400 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_CAMSS_CAMERA[] =
{
    { "CAMSS_A_TOP_SEC",                             0x00000000, 0x00010000 },
    { "CAMSS_A_TOP",                                 0x00011000, 0x00001000 },
    { "CAMSS_A_CAMNOC_CAM_NOC",                      0x00013000, 0x00005800 },
    { "CAMSS_A_CCI",                                 0x0001b000, 0x00001000 },
    { "CAMSS_A_CDM",                                 0x00023000, 0x00000400 },
    { "CAMSS_A_XPU3",                                0x0003d000, 0x00001100 },
    { "CAMSS_A_OPE",                                 0x00042000, 0x00006000 },
    { "CAMSS_A_OPE_CDM",                             0x00042000, 0x00000400 },
    { "CAMSS_A_OPE_TOP",                             0x00042400, 0x00000200 },
    { "CAMSS_A_OPE_QOS",                             0x00042600, 0x00000200 },
    { "CAMSS_A_OPE_PP",                              0x00042800, 0x00004400 },
    { "CAMSS_A_OPE_PP_CLC_CHROMA_UP",                0x00042800, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_WB_GAIN",                  0x00042a00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_BPC_ABF",                  0x00042c00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_BLS",                      0x00042e00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_DEMO",                     0x00043000, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_COLOR_CORRECT",            0x00043200, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_GTM",                      0x00043400, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_LTM",                      0x00043600, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_GLUT",                     0x00043800, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_CHROMA_ENHAN",             0x00043a00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_MCE",                      0x00043c00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_SKIN_ENHAN",               0x00043e00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_DEMUX",                    0x00044000, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_CROP_RND_CLAMP_PRE_WNR_Y", 0x00044200, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_DOWNSCALE_MN_C_PRE_WNR_C", 0x00044400, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_WNR_Y",                    0x00044600, 0x00000400 },
    { "CAMSS_A_OPE_PP_CLC_WNR_C",                    0x00044a00, 0x00000400 },
    { "CAMSS_A_OPE_PP_CLC_ASF",                      0x00044e00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_UPSCALE_Y",                0x00045000, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_UPSCALE_C",                0x00045200, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_CROP_RND_CLAMP_Y_VIDEO_OUT", 0x00045400, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_CROP_RND_CLAMP_C_VIDEO_OUT", 0x00045600, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_DOWNSCALE_MN_Y_DISP",      0x00045800, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_DOWNSCALE_MN_C_DISP",      0x00045a00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_CROP_RND_CLAMP_Y_DISP_OUT", 0x00045c00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_CROP_RND_CLAMP_C_DISP_OUT", 0x00045e00, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_STATS_RS",                 0x00046000, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_STATS_IHIST",              0x00046200, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_COLOR_XFORM",              0x00046400, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_CG_CLC_CHANNEL_GAINS",     0x00046600, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_LRO_CLC_LENS_ROLLOFF",     0x00046800, 0x00000200 },
    { "CAMSS_A_OPE_PP_CLC_CRC_CLC_CROP_RND_CLAMP",   0x00046a00, 0x00000200 },
    { "CAMSS_A_OPE_BUS_RD",                          0x00046c00, 0x00000190 },
    { "CAMSS_A_OPE_BUS_WR",                          0x00046d90, 0x00000a00 },
    { "CAMSS_A_PHY_0",                               0x00052000, 0x00002000 },
    { "CAMSS_A_PHY_0_CSIPHY_LN0_CSIPHY_LN0_CSI_2PHASE_DATALN", 0x00052000, 0x000000dc },
    { "CAMSS_A_PHY_0_CSIPHY_LN1_CSIPHY_LN1_CSI_3PHASE_DATALN", 0x00052100, 0x00000100 },
    { "CAMSS_A_PHY_0_CSIPHY_LN2_CSIPHY_LN2_CSI_2PHASE_DATALN", 0x00052200, 0x000000dc },
    { "CAMSS_A_PHY_0_CSIPHY_LN3_CSIPHY_LN3_CSI_3PHASE_DATALN", 0x00052300, 0x00000100 },
    { "CAMSS_A_PHY_0_CSIPHY_LN4_CSIPHY_LN4_CSI_2PHASE_DATALN", 0x00052400, 0x000000dc },
    { "CAMSS_A_PHY_0_CSIPHY_LN5_CSIPHY_LN5_CSI_3PHASE_DATALN", 0x00052500, 0x00000100 },
    { "CAMSS_A_PHY_0_CSIPHY_LN6_CSIPHY_LN6_CSI_2PHASE_DATALN", 0x00052600, 0x000000dc },
    { "CAMSS_A_PHY_0_CSIPHY_LNCK_CSIPHY_LNCK_CSI_2PHASE_DATALN", 0x00052700, 0x000000dc },
    { "CAMSS_A_PHY_0_CSIPHY_CMN_CSIPHY_CMN_CSI_3PHASE_COMMON", 0x00052800, 0x00000100 },
    { "CAMSS_A_PHY_0_CSIPHY_EXT0_CSIPHY_EXT0_CSI_2PHASE_EXTRA", 0x00052900, 0x00000080 },
    { "CAMSS_A_PHY_0_CSIPHY_EXT1_CSIPHY_EXT1_CSI_3PHASE_EXTRA", 0x00052980, 0x00000080 },
    { "CAMSS_A_PHY_0_CSIPHY_EXT2_CSIPHY_EXT2_CSI_2PHASE_EXTRA", 0x00052a00, 0x00000080 },
    { "CAMSS_A_PHY_0_CSIPHY_EXT3_CSIPHY_EXT3_CSI_3PHASE_EXTRA", 0x00052a80, 0x00000080 },
    { "CAMSS_A_PHY_0_CSIPHY_EXT4_CSIPHY_EXT4_CSI_2PHASE_EXTRA", 0x00052b00, 0x00000080 },
    { "CAMSS_A_PHY_0_CSIPHY_EXT5_CSIPHY_EXT5_CSI_3PHASE_EXTRA", 0x00052b80, 0x00000080 },
    { "CAMSS_A_PHY_0_CSIPHY_EXT6_CSIPHY_EXT6_CSI_2PHASE_EXTRA", 0x00052c00, 0x00000080 },
    { "CAMSS_A_PHY_0_CSIPHY_EXTCK_CSIPHY_EXTCK_CSI_2PHASE_EXTRA", 0x00052c80, 0x00000080 },
    { "CAMSS_A_PHY_1",                               0x00054000, 0x00002000 },
    { "CAMSS_A_PHY_1_CSIPHY_LN0_CSIPHY_LN0_CSI_2PHASE_DATALN", 0x00054000, 0x000000dc },
    { "CAMSS_A_PHY_1_CSIPHY_LN1_CSIPHY_LN1_CSI_3PHASE_DATALN", 0x00054100, 0x00000100 },
    { "CAMSS_A_PHY_1_CSIPHY_LN2_CSIPHY_LN2_CSI_2PHASE_DATALN", 0x00054200, 0x000000dc },
    { "CAMSS_A_PHY_1_CSIPHY_LN3_CSIPHY_LN3_CSI_3PHASE_DATALN", 0x00054300, 0x00000100 },
    { "CAMSS_A_PHY_1_CSIPHY_LN4_CSIPHY_LN4_CSI_2PHASE_DATALN", 0x00054400, 0x000000dc },
    { "CAMSS_A_PHY_1_CSIPHY_LN5_CSIPHY_LN5_CSI_3PHASE_DATALN", 0x00054500, 0x00000100 },
    { "CAMSS_A_PHY_1_CSIPHY_LN6_CSIPHY_LN6_CSI_2PHASE_DATALN", 0x00054600, 0x000000dc },
    { "CAMSS_A_PHY_1_CSIPHY_LNCK_CSIPHY_LNCK_CSI_2PHASE_DATALN", 0x00054700, 0x000000dc },
    { "CAMSS_A_PHY_1_CSIPHY_CMN_CSIPHY_CMN_CSI_3PHASE_COMMON", 0x00054800, 0x00000100 },
    { "CAMSS_A_PHY_1_CSIPHY_EXT0_CSIPHY_EXT0_CSI_2PHASE_EXTRA", 0x00054900, 0x00000080 },
    { "CAMSS_A_PHY_1_CSIPHY_EXT1_CSIPHY_EXT1_CSI_3PHASE_EXTRA", 0x00054980, 0x00000080 },
    { "CAMSS_A_PHY_1_CSIPHY_EXT2_CSIPHY_EXT2_CSI_2PHASE_EXTRA", 0x00054a00, 0x00000080 },
    { "CAMSS_A_PHY_1_CSIPHY_EXT3_CSIPHY_EXT3_CSI_3PHASE_EXTRA", 0x00054a80, 0x00000080 },
    { "CAMSS_A_PHY_1_CSIPHY_EXT4_CSIPHY_EXT4_CSI_2PHASE_EXTRA", 0x00054b00, 0x00000080 },
    { "CAMSS_A_PHY_1_CSIPHY_EXT5_CSIPHY_EXT5_CSI_3PHASE_EXTRA", 0x00054b80, 0x00000080 },
    { "CAMSS_A_PHY_1_CSIPHY_EXT6_CSIPHY_EXT6_CSI_2PHASE_EXTRA", 0x00054c00, 0x00000080 },
    { "CAMSS_A_PHY_1_CSIPHY_EXTCK_CSIPHY_EXTCK_CSI_2PHASE_EXTRA", 0x00054c80, 0x00000080 },
    { "CAMSS_A_PHY_2",                               0x00056000, 0x00002000 },
    { "CAMSS_A_PHY_2_CSIPHY_LN0_CSIPHY_LN0_CSI_2PHASE_DATALN", 0x00056000, 0x000000dc },
    { "CAMSS_A_PHY_2_CSIPHY_LN1_CSIPHY_LN1_CSI_3PHASE_DATALN", 0x00056100, 0x00000100 },
    { "CAMSS_A_PHY_2_CSIPHY_LN2_CSIPHY_LN2_CSI_2PHASE_DATALN", 0x00056200, 0x000000dc },
    { "CAMSS_A_PHY_2_CSIPHY_LN3_CSIPHY_LN3_CSI_3PHASE_DATALN", 0x00056300, 0x00000100 },
    { "CAMSS_A_PHY_2_CSIPHY_LN4_CSIPHY_LN4_CSI_2PHASE_DATALN", 0x00056400, 0x000000dc },
    { "CAMSS_A_PHY_2_CSIPHY_LN5_CSIPHY_LN5_CSI_3PHASE_DATALN", 0x00056500, 0x00000100 },
    { "CAMSS_A_PHY_2_CSIPHY_LN6_CSIPHY_LN6_CSI_2PHASE_DATALN", 0x00056600, 0x000000dc },
    { "CAMSS_A_PHY_2_CSIPHY_LNCK_CSIPHY_LNCK_CSI_2PHASE_DATALN", 0x00056700, 0x000000dc },
    { "CAMSS_A_PHY_2_CSIPHY_CMN_CSIPHY_CMN_CSI_3PHASE_COMMON", 0x00056800, 0x00000100 },
    { "CAMSS_A_PHY_2_CSIPHY_EXT0_CSIPHY_EXT0_CSI_2PHASE_EXTRA", 0x00056900, 0x00000080 },
    { "CAMSS_A_PHY_2_CSIPHY_EXT1_CSIPHY_EXT1_CSI_3PHASE_EXTRA", 0x00056980, 0x00000080 },
    { "CAMSS_A_PHY_2_CSIPHY_EXT2_CSIPHY_EXT2_CSI_2PHASE_EXTRA", 0x00056a00, 0x00000080 },
    { "CAMSS_A_PHY_2_CSIPHY_EXT3_CSIPHY_EXT3_CSI_3PHASE_EXTRA", 0x00056a80, 0x00000080 },
    { "CAMSS_A_PHY_2_CSIPHY_EXT4_CSIPHY_EXT4_CSI_2PHASE_EXTRA", 0x00056b00, 0x00000080 },
    { "CAMSS_A_PHY_2_CSIPHY_EXT5_CSIPHY_EXT5_CSI_3PHASE_EXTRA", 0x00056b80, 0x00000080 },
    { "CAMSS_A_PHY_2_CSIPHY_EXT6_CSIPHY_EXT6_CSI_2PHASE_EXTRA", 0x00056c00, 0x00000080 },
    { "CAMSS_A_PHY_2_CSIPHY_EXTCK_CSIPHY_EXTCK_CSI_2PHASE_EXTRA", 0x00056c80, 0x00000080 },
    { "CAMSS_A_CSID_TPG_0_CSID_TPG0",                0x00066000, 0x00000400 },
    { "CAMSS_A_CSID_TPG_1_CSID_TPG1",                0x00068000, 0x00000400 },
    { "CAMSS_A_TFE_0",                               0x0006e000, 0x00005000 },
    { "CAMSS_A_TFE_0_CLC_CSID",                      0x0006e000, 0x00001000 },
    { "CAMSS_A_TFE_0_TOP",                           0x0006f000, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_CAMIF",                  0x0006f200, 0x00000200 },
    { "CAMSS_A_TFE_0_RDI0_CLC_CAMIF",                0x0006f400, 0x00000200 },
    { "CAMSS_A_TFE_0_RDI1_CLC_CAMIF",                0x0006f600, 0x00000200 },
    { "CAMSS_A_TFE_0_RDI2_CLC_CAMIF",                0x0006f800, 0x00000200 },
    { "CAMSS_A_TFE_0_CLC_BUS_WR",                    0x0006fa00, 0x00000c00 },
    { "CAMSS_A_TFE_0_PP",                            0x00070600, 0x00002000 },
    { "CAMSS_A_TFE_0_PP_CLC_CHANNEL_GAIN",           0x00070600, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_LENS_ROLLOFF",           0x00070800, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_WB_BDS",                 0x00070a00, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_STATS_BHIST",            0x00070c00, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_STATS_TINTLESS_BG_18",   0x00070e00, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_STATS_BAF_27",           0x00071000, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_STATS_AWB_BG",           0x00071200, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_STATS_AEC_BG",           0x00071400, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_CRC_RAW_OUT",            0x00071600, 0x00000200 },
    { "CAMSS_A_TFE_0_PP_CLC_CROP_RND_CLAMP_POST_BDS", 0x00071800, 0x00000200 },
    { "CAMSS_A_TFE_1",                               0x00075000, 0x00005000 },
    { "CAMSS_A_TFE_1_CLC_CSID",                      0x00075000, 0x00001000 },
    { "CAMSS_A_TFE_1_TOP",                           0x00076000, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_CAMIF",                  0x00076200, 0x00000200 },
    { "CAMSS_A_TFE_1_RDI0_CLC_CAMIF",                0x00076400, 0x00000200 },
    { "CAMSS_A_TFE_1_RDI1_CLC_CAMIF",                0x00076600, 0x00000200 },
    { "CAMSS_A_TFE_1_RDI2_CLC_CAMIF",                0x00076800, 0x00000200 },
    { "CAMSS_A_TFE_1_CLC_BUS_WR",                    0x00076a00, 0x00000c00 },
    { "CAMSS_A_TFE_1_PP",                            0x00077600, 0x00002000 },
    { "CAMSS_A_TFE_1_PP_CLC_CHANNEL_GAIN",           0x00077600, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_LENS_ROLLOFF",           0x00077800, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_WB_BDS",                 0x00077a00, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_STATS_BHIST",            0x00077c00, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_STATS_TINTLESS_BG_18",   0x00077e00, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_STATS_BAF_27",           0x00078000, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_STATS_AWB_BG",           0x00078200, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_STATS_AEC_BG",           0x00078400, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_CRC_RAW_OUT",            0x00078600, 0x00000200 },
    { "CAMSS_A_TFE_1_PP_CLC_CROP_RND_CLAMP_POST_BDS", 0x00078800, 0x00000200 },
    { "CAMSS_A_TFE_2",                               0x0007c000, 0x00005000 },
    { "CAMSS_A_TFE_2_CLC_CSID",                      0x0007c000, 0x00001000 },
    { "CAMSS_A_TFE_2_TOP",                           0x0007d000, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_CAMIF",                  0x0007d200, 0x00000200 },
    { "CAMSS_A_TFE_2_RDI0_CLC_CAMIF",                0x0007d400, 0x00000200 },
    { "CAMSS_A_TFE_2_RDI1_CLC_CAMIF",                0x0007d600, 0x00000200 },
    { "CAMSS_A_TFE_2_RDI2_CLC_CAMIF",                0x0007d800, 0x00000200 },
    { "CAMSS_A_TFE_2_CLC_BUS_WR",                    0x0007da00, 0x00000c00 },
    { "CAMSS_A_TFE_2_PP",                            0x0007e600, 0x00002000 },
    { "CAMSS_A_TFE_2_PP_CLC_CHANNEL_GAIN",           0x0007e600, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_LENS_ROLLOFF",           0x0007e800, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_WB_BDS",                 0x0007ea00, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_STATS_BHIST",            0x0007ec00, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_STATS_TINTLESS_BG_18",   0x0007ee00, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_STATS_BAF_27",           0x0007f000, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_STATS_AWB_BG",           0x0007f200, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_STATS_AEC_BG",           0x0007f400, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_CRC_RAW_OUT",            0x0007f600, 0x00000200 },
    { "CAMSS_A_TFE_2_PP_CLC_CROP_RND_CLAMP_POST_BDS", 0x0007f800, 0x00000200 },
    { "CAMSS_A_CCI_1",                               0x0001c000, 0x00001000 },
    { "CAMSS_A_PHY_3",                               0x00058000, 0x00002000 },
    { "CAMSS_A_PHY_3_CSIPHY_LN0_CSIPHY_LN0_CSI_2PHASE_DATALN", 0x00058000, 0x000000dc },
    { "CAMSS_A_PHY_3_CSIPHY_LN1_CSIPHY_LN1_CSI_3PHASE_DATALN", 0x00058100, 0x00000100 },
    { "CAMSS_A_PHY_3_CSIPHY_LN2_CSIPHY_LN2_CSI_2PHASE_DATALN", 0x00058200, 0x000000dc },
    { "CAMSS_A_PHY_3_CSIPHY_LN3_CSIPHY_LN3_CSI_3PHASE_DATALN", 0x00058300, 0x00000100 },
    { "CAMSS_A_PHY_3_CSIPHY_LN4_CSIPHY_LN4_CSI_2PHASE_DATALN", 0x00058400, 0x000000dc },
    { "CAMSS_A_PHY_3_CSIPHY_LN5_CSIPHY_LN5_CSI_3PHASE_DATALN", 0x00058500, 0x00000100 },
    { "CAMSS_A_PHY_3_CSIPHY_LN6_CSIPHY_LN6_CSI_2PHASE_DATALN", 0x00058600, 0x000000dc },
    { "CAMSS_A_PHY_3_CSIPHY_LNCK_CSIPHY_LNCK_CSI_2PHASE_DATALN", 0x00058700, 0x000000dc },
    { "CAMSS_A_PHY_3_CSIPHY_CMN_CSIPHY_CMN_CSI_3PHASE_COMMON", 0x00058800, 0x00000100 },
    { "CAMSS_A_PHY_3_CSIPHY_EXT0_CSIPHY_EXT0_CSI_2PHASE_EXTRA", 0x00058900, 0x00000080 },
    { "CAMSS_A_PHY_3_CSIPHY_EXT1_CSIPHY_EXT1_CSI_3PHASE_EXTRA", 0x00058980, 0x00000080 },
    { "CAMSS_A_PHY_3_CSIPHY_EXT2_CSIPHY_EXT2_CSI_2PHASE_EXTRA", 0x00058a00, 0x00000080 },
    { "CAMSS_A_PHY_3_CSIPHY_EXT3_CSIPHY_EXT3_CSI_3PHASE_EXTRA", 0x00058a80, 0x00000080 },
    { "CAMSS_A_PHY_3_CSIPHY_EXT4_CSIPHY_EXT4_CSI_2PHASE_EXTRA", 0x00058b00, 0x00000080 },
    { "CAMSS_A_PHY_3_CSIPHY_EXT5_CSIPHY_EXT5_CSI_3PHASE_EXTRA", 0x00058b80, 0x00000080 },
    { "CAMSS_A_PHY_3_CSIPHY_EXT6_CSIPHY_EXT6_CSI_2PHASE_EXTRA", 0x00058c00, 0x00000080 },
    { "CAMSS_A_PHY_3_CSIPHY_EXTCK_CSIPHY_EXTCK_CSI_2PHASE_EXTRA", 0x00058c80, 0x00000080 },
    { "CAMSS_A_CSID_PPI_0",                          0x000b3000, 0x00000200 },
    { "CAMSS_A_CSID_PPI_1",                          0x000b3200, 0x00000200 },
    { "CAMSS_A_CSID_PPI_2",                          0x000b3400, 0x00000200 },
    { "CAMSS_A_CSID_PPI_3",                          0x000b3600, 0x00000200 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_MDSS[] =
{
    { "MDSS_HW",                                     0x00000000, 0x00001000 },
    { "MDP",                                         0x00001000, 0x0008f000 },
    { "MDP_SSPP_TOP0",                               0x00001000, 0x00000030 },
    { "MDP_SMP_TOP0",                                0x00001030, 0x000001b8 },
    { "MDP_SSPP_TOP1",                               0x000011e8, 0x00000114 },
    { "MDP_SMP_TOP1",                                0x000012fc, 0x00000004 },
    { "MDP_DSPP_TOP0",                               0x00001300, 0x00000080 },
    { "MDP_PERIPH_TOP0",                             0x00001380, 0x00000028 },
    { "MDP_SSPP_TOP2",                               0x000013a8, 0x00000048 },
    { "MDP_PERIPH_TOP1",                             0x000013f0, 0x00000c10 },
    { "MDP_CTL_0",                                   0x00002000, 0x00000200 },
    { "MDP_CTL_1",                                   0x00002200, 0x00000200 },
    { "MDP_CTL_2",                                   0x00002400, 0x00000200 },
    { "MDP_CTL_3",                                   0x00002600, 0x00000200 },
    { "MDP_CTL_4",                                   0x00002800, 0x00000200 },
    { "MDP_CTL_5",                                   0x00002a00, 0x00000200 },
    { "MDP_VP_0_VIG_0_SSPP",                         0x00005000, 0x00000200 },
    { "MDP_VP_0_VIG_0",                              0x00005200, 0x00001d80 },
    { "MDP_VP_0_VIG_0_QSEED3",                       0x00005a00, 0x00000800 },
    { "MDP_VP_0_VIG_0_QSEED3_COEF_LUT",              0x00005b00, 0x00000700 },
    { "MDP_VP_0_VIG_0_CSC_1",                        0x00006a00, 0x00000100 },
    { "MDP_VP_0_VIG_0_GAMUT_10B",                    0x00006d00, 0x00000200 },
    { "MDP_VP_0_VIG_1_SSPP",                         0x00007000, 0x00000200 },
    { "MDP_VP_0_VIG_1",                              0x00007200, 0x00001d80 },
    { "MDP_VP_0_VIG_1_QSEED3",                       0x00007a00, 0x00000800 },
    { "MDP_VP_0_VIG_1_QSEED3_COEF_LUT",              0x00007b00, 0x00000700 },
    { "MDP_VP_0_VIG_1_CSC_1",                        0x00008a00, 0x00000100 },
    { "MDP_VP_0_VIG_1_GAMUT_10B",                    0x00008d00, 0x00000200 },
    { "MDP_VP_0_VIG_2_SSPP",                         0x00009000, 0x00000200 },
    { "MDP_VP_0_VIG_2",                              0x00009200, 0x00001d80 },
    { "MDP_VP_0_VIG_2_QSEED3",                       0x00009a00, 0x00000800 },
    { "MDP_VP_0_VIG_2_QSEED3_COEF_LUT",              0x00009b00, 0x00000700 },
    { "MDP_VP_0_VIG_2_CSC_1",                        0x0000aa00, 0x00000100 },
    { "MDP_VP_0_VIG_2_GAMUT_10B",                    0x0000ad00, 0x00000200 },
    { "MDP_VP_0_VIG_3_SSPP",                         0x0000b000, 0x00000200 },
    { "MDP_VP_0_VIG_3",                              0x0000b200, 0x00001d80 },
    { "MDP_VP_0_VIG_3_QSEED3",                       0x0000ba00, 0x00000800 },
    { "MDP_VP_0_VIG_3_QSEED3_COEF_LUT",              0x0000bb00, 0x00000700 },
    { "MDP_VP_0_VIG_3_CSC_1",                        0x0000ca00, 0x00000100 },
    { "MDP_VP_0_VIG_3_GAMUT_10B",                    0x0000cd00, 0x00000200 },
    { "MDP_VP_0_RGB_0_SSPP",                         0x00015000, 0x00000200 },
    { "MDP_VP_0_RGB_0",                              0x00015200, 0x00000400 },
    { "MDP_VP_0_RGB_1_SSPP",                         0x00017000, 0x00000200 },
    { "MDP_VP_0_RGB_1",                              0x00017200, 0x00000400 },
    { "MDP_VP_0_RGB_2_SSPP",                         0x00019000, 0x00000200 },
    { "MDP_VP_0_RGB_2",                              0x00019200, 0x00000400 },
    { "MDP_VP_0_RGB_3_SSPP",                         0x0001b000, 0x00000200 },
    { "MDP_VP_0_RGB_3",                              0x0001b200, 0x00000400 },
    { "MDP_VP_0_DMA_0_SSPP",                         0x00025000, 0x00000200 },
    { "MDP_VP_0_DMA_0",                              0x00025200, 0x00001d00 },
    { "MDP_VP_0_DMA_0_DGM_0",                        0x00025200, 0x00000800 },
    { "MDP_VP_0_DMA_0_DGM_0_CSC",                    0x00025200, 0x00000100 },
    { "MDP_VP_0_DMA_0_DGM_1",                        0x00026200, 0x00000800 },
    { "MDP_VP_0_DMA_0_DGM_1_CSC",                    0x00026200, 0x00000100 },
    { "MDP_VP_0_DMA_1_SSPP",                         0x00027000, 0x00000200 },
    { "MDP_VP_0_DMA_1",                              0x00027200, 0x00001d00 },
    { "MDP_VP_0_DMA_1_DGM_0",                        0x00027200, 0x00000800 },
    { "MDP_VP_0_DMA_1_DGM_0_CSC",                    0x00027200, 0x00000100 },
    { "MDP_VP_0_DMA_1_DGM_1",                        0x00028200, 0x00000800 },
    { "MDP_VP_0_DMA_1_DGM_1_CSC",                    0x00028200, 0x00000100 },
    { "MDP_VP_0_DMA_2_SSPP",                         0x00029000, 0x00000200 },
    { "MDP_VP_0_DMA_2",                              0x00029200, 0x00001d00 },
    { "MDP_VP_0_DMA_2_DGM_0",                        0x00029200, 0x00000800 },
    { "MDP_VP_0_DMA_2_DGM_0_CSC",                    0x00029200, 0x00000100 },
    { "MDP_VP_0_DMA_2_DGM_1",                        0x0002a200, 0x00000800 },
    { "MDP_VP_0_DMA_2_DGM_1_CSC",                    0x0002a200, 0x00000100 },
    { "MDP_VP_0_DMA_3_SSPP",                         0x0002b000, 0x00000200 },
    { "MDP_VP_0_DMA_3",                              0x0002b200, 0x00001d00 },
    { "MDP_VP_0_DMA_3_DGM_0",                        0x0002b200, 0x00000800 },
    { "MDP_VP_0_DMA_3_DGM_0_CSC",                    0x0002b200, 0x00000100 },
    { "MDP_VP_0_DMA_3_DGM_1",                        0x0002c200, 0x00000800 },
    { "MDP_VP_0_DMA_3_DGM_1_CSC",                    0x0002c200, 0x00000100 },
    { "MDP_VP_0_CURSOR_0",                           0x00035000, 0x00000400 },
    { "MDP_VP_0_CURSOR_0_SSPP",                      0x00035000, 0x00000200 },
    { "MDP_VP_0_CURSOR_1",                           0x00037000, 0x00000400 },
    { "MDP_VP_0_CURSOR_1_SSPP",                      0x00037000, 0x00000200 },
    { "MDP_VP_0_LAYER_0",                            0x00045000, 0x00000400 },
    { "MDP_VP_0_LAYER_1",                            0x00046000, 0x00000400 },
    { "MDP_VP_0_LAYER_2",                            0x00047000, 0x00000400 },
    { "MDP_VP_0_LAYER_3",                            0x00048000, 0x00000400 },
    { "MDP_VP_0_LAYER_4",                            0x00049000, 0x00000400 },
    { "MDP_VP_0_LAYER_5",                            0x0004a000, 0x00000400 },
    { "MDP_VP_0_DSPP_0",                             0x00055000, 0x00001800 },
    { "MDP_VP_0_DSPP_0_PA_HIST",                     0x00055800, 0x00000800 },
    { "MDP_VP_0_DSPP_0_PA_MEMCOL",                   0x00055880, 0x00000080 },
    { "MDP_VP_0_DSPP_0_PA_SZONE",                    0x00055900, 0x00000020 },
    { "MDP_VP_0_DSPP_0_LUTV_RAM",                    0x00055a00, 0x00000200 },
    { "MDP_VP_0_DSPP_0_HIST_RAM",                    0x00055c00, 0x00000400 },
    { "MDP_VP_0_DSPP_0_GAMUT",                       0x00056000, 0x00000200 },
    { "MDP_VP_0_DSPP_0_ROI_MISR",                    0x00056200, 0x00000060 },
    { "MDP_VP_0_DSPP_0_PCC",                         0x00056700, 0x00000090 },
    { "MDP_VP_0_DSPP_0_PGC",                         0x000567c0, 0x00000040 },
    { "MDP_VP_0_DSPP_1",                             0x00057000, 0x00001800 },
    { "MDP_VP_0_DSPP_1_PA_HIST",                     0x00057800, 0x00000800 },
    { "MDP_VP_0_DSPP_1_PA_MEMCOL",                   0x00057880, 0x00000080 },
    { "MDP_VP_0_DSPP_1_PA_SZONE",                    0x00057900, 0x00000020 },
    { "MDP_VP_0_DSPP_1_LUTV_RAM",                    0x00057a00, 0x00000200 },
    { "MDP_VP_0_DSPP_1_HIST_RAM",                    0x00057c00, 0x00000400 },
    { "MDP_VP_0_DSPP_1_GAMUT",                       0x00058000, 0x00000200 },
    { "MDP_VP_0_DSPP_1_ROI_MISR",                    0x00058200, 0x00000060 },
    { "MDP_VP_0_DSPP_1_PCC",                         0x00058700, 0x00000090 },
    { "MDP_VP_0_DSPP_1_PGC",                         0x000587c0, 0x00000040 },
    { "MDP_VP_0_DSPP_2",                             0x00059000, 0x00001800 },
    { "MDP_VP_0_DSPP_2_PA_HIST",                     0x00059800, 0x00000800 },
    { "MDP_VP_0_DSPP_2_PA_MEMCOL",                   0x00059880, 0x00000080 },
    { "MDP_VP_0_DSPP_2_PA_SZONE",                    0x00059900, 0x00000020 },
    { "MDP_VP_0_DSPP_2_LUTV_RAM",                    0x00059a00, 0x00000200 },
    { "MDP_VP_0_DSPP_2_HIST_RAM",                    0x00059c00, 0x00000400 },
    { "MDP_VP_0_DSPP_2_GAMUT",                       0x0005a000, 0x00000200 },
    { "MDP_VP_0_DSPP_2_ROI_MISR",                    0x0005a200, 0x00000060 },
    { "MDP_VP_0_DSPP_2_PCC",                         0x0005a700, 0x00000090 },
    { "MDP_VP_0_DSPP_2_PGC",                         0x0005a7c0, 0x00000040 },
    { "MDP_VP_0_DSPP_3",                             0x0005b000, 0x00001800 },
    { "MDP_VP_0_DSPP_3_PA_HIST",                     0x0005b800, 0x00000800 },
    { "MDP_VP_0_DSPP_3_PA_MEMCOL",                   0x0005b880, 0x00000080 },
    { "MDP_VP_0_DSPP_3_PA_SZONE",                    0x0005b900, 0x00000020 },
    { "MDP_VP_0_DSPP_3_LUTV_RAM",                    0x0005ba00, 0x00000200 },
    { "MDP_VP_0_DSPP_3_HIST_RAM",                    0x0005bc00, 0x00000400 },
    { "MDP_VP_0_DSPP_3_GAMUT",                       0x0005c000, 0x00000200 },
    { "MDP_VP_0_DSPP_3_ROI_MISR",                    0x0005c200, 0x00000060 },
    { "MDP_VP_0_DSPP_3_PCC",                         0x0005c700, 0x00000090 },
    { "MDP_VP_0_DSPP_3_PGC",                         0x0005c7c0, 0x00000040 },
    { "MDP_DEST_SCALER_0",                           0x00061000, 0x00003000 },
    { "MDP_DEST_SCALER_0_DEST_SCL0",                 0x00061800, 0x00000800 },
    { "MDP_DEST_SCALER_0_DEST_SCL0_COEF_LUT",        0x00061900, 0x00000700 },
    { "MDP_DEST_SCALER_0_DEST_SCL1",                 0x00062000, 0x00000800 },
    { "MDP_DEST_SCALER_0_DEST_SCL1_COEF_LUT",        0x00062100, 0x00000700 },
    { "MDP_WB_0",                                    0x00065000, 0x00000400 },
    { "MDP_WB_1",                                    0x00065800, 0x00000400 },
    { "MDP_WB_2",                                    0x00066000, 0x00000400 },
    { "MDP_INTF_0",                                  0x0006b000, 0x00000300 },
    { "MDP_INTF_1",                                  0x0006b800, 0x00000300 },
    { "MDP_INTF_1_TEAR",                             0x0006ba80, 0x00000080 },
    { "MDP_INTF_2",                                  0x0006c000, 0x00000300 },
    { "MDP_INTF_2_TEAR",                             0x0006c280, 0x00000080 },
    { "MDP_INTF_3",                                  0x0006c800, 0x00000300 },
    { "MDP_INTF_4",                                  0x0006d000, 0x00000300 },
    { "MDP_INTF_5",                                  0x0006d800, 0x00000300 },
    { "MDP_INTF_1_TEAR_IRQ",                         0x0006e800, 0x00000100 },
    { "MDP_INTF_2_TEAR_IRQ",                         0x0006e900, 0x00000100 },
    { "MDP_PP_0",                                    0x00071000, 0x00000100 },
    { "MDP_PP_1",                                    0x00071800, 0x00000100 },
    { "MDP_PP_2",                                    0x00072000, 0x00000100 },
    { "MDP_PP_3",                                    0x00072800, 0x00000100 },
    { "MDP_PP_4",                                    0x00073000, 0x00000100 },
    { "MDP_PP_5",                                    0x00073800, 0x00000100 },
    { "MDP_PPB_0",                                   0x00074000, 0x00000100 },
    { "MDP_PPB_0_DITHER",                            0x000740e0, 0x00000020 },
    { "MDP_PPB_1",                                   0x00074800, 0x00000100 },
    { "MDP_PPB_1_DITHER",                            0x000748e0, 0x00000020 },
    { "MDP_PPB_2",                                   0x00075000, 0x00000100 },
    { "MDP_PPB_2_DITHER",                            0x000750e0, 0x00000020 },
    { "MDP_PPB_3",                                   0x00075800, 0x00000100 },
    { "MDP_PPB_3_DITHER",                            0x000758e0, 0x00000020 },
    { "MDP_PPB_4",                                   0x00076000, 0x00000100 },
    { "MDP_PPB_4_DITHER",                            0x000760e0, 0x00000020 },
    { "MDP_PPB_5",                                   0x00076800, 0x00000100 },
    { "MDP_PPB_5_DITHER",                            0x000768e0, 0x00000020 },
    { "MDP_RC_0",                                    0x0006a800, 0x00000100 },
    { "MDP_ENCR_NS_0",                               0x00077000, 0x00000010 },
    { "MDP_ENCR_S_0",                                0x00077400, 0x00000030 },
    { "MDP_CDM_0",                                   0x0007a200, 0x00000240 },
    { "MDP_CDM_0_CSC_10",                            0x0007a200, 0x00000100 },
    { "MDP_CDM_0_CDWN2",                             0x0007a300, 0x00000100 },
    { "MDP_CDM_0_HDMI_PACK",                         0x0007a400, 0x00000010 },
    { "MDP_LTM_0",                                   0x0007f000, 0x00000100 },
    { "MDP_LTM_1",                                   0x0007f100, 0x00000100 },
    { "MDP_UIDLE",                                   0x00080000, 0x00000100 },
    { "MDP_DSC_0",                                   0x00081000, 0x00000200 },
    { "MDP_DSC_1",                                   0x00081400, 0x00000200 },
    { "MDP_DSC_2",                                   0x00081800, 0x00000200 },
    { "MDP_DSC_3",                                   0x00081c00, 0x00000200 },
    { "MDP_DSC_4",                                   0x00082000, 0x00000200 },
    { "MDP_DSC_5",                                   0x00082400, 0x00000200 },
    { "MDP_DSC_CTL",                                 0x00082800, 0x00000300 },
    { "MDP_DSC_CTL_ROI_MISR_0",                      0x00082820, 0x00000060 },
    { "MDP_DSC_CTL_ROI_MISR_1",                      0x00082880, 0x00000060 },
    { "MDP_DSC_CTL_ROI_MISR_2",                      0x000828e0, 0x00000060 },
    { "MDP_DSC_CTL_ROI_MISR_3",                      0x00082940, 0x00000060 },
    { "MDP_DSC_CTL_ROI_MISR_4",                      0x000829a0, 0x00000060 },
    { "MDP_DSC_CTL_ROI_MISR_5",                      0x00082a00, 0x00000060 },
    { "MDP_QDSS",                                    0x00081a00, 0x00000200 },
    { "MDP_CWB_0",                                   0x00083000, 0x00000100 },
    { "MDP_CWB_1",                                   0x00083100, 0x00000100 },
    { "MDP_CWB_2",                                   0x00083200, 0x00000100 },
    { "MDP_CWB_3",                                   0x00083300, 0x00000100 },
    { "MDP_CWB_4",                                   0x00083400, 0x00000100 },
    { "MDP_CWB_5",                                   0x00083500, 0x00000100 },
    { "MDP_MERGE_3D_0",                              0x00084000, 0x00000100 },
    { "MDP_MERGE_3D_1",                              0x00084100, 0x00000100 },
    { "MDP_MERGE_3D_2",                              0x00084200, 0x00000100 },
    { "MDP_VDC_CMN",                                 0x00085000, 0x00000100 },
    { "MDP_VDC_0",                                   0x00085100, 0x00000200 },
    { "MDP_VDC_1",                                   0x00085300, 0x00000200 },
    { "MDP_SID",                                     0x0008f000, 0x00001000 },
    { "DP",                                          0x00090000, 0x00001800 },
    { "DP_AHBCLK",                                   0x00090000, 0x00000200 },
    { "DP_AUXCLK",                                   0x00090200, 0x00000200 },
    { "DP_LCLK",                                     0x00090400, 0x00000c00 },
    { "DP_P0CLK",                                    0x00091000, 0x00000400 },
    { "DP_P1CLK",                                    0x00091400, 0x00000400 },
    { "DSI_0",                                       0x00094000, 0x00001000 },
    { "DSI_0_DSI",                                   0x00094000, 0x00000400 },
    { "DSI_0_PHY",                                   0x00094400, 0x00000800 },
    { "DSI_0_PHY_DSIPHY_CMN_DSIPHY_CMN_DSI_COMMON",  0x00094400, 0x00000184 },
    { "DSI_0_PHY_DSIPHY_DLN0_DSIPHY_DLN0_DSI_DATALN", 0x00094600, 0x00000080 },
    { "DSI_0_PHY_DSIPHY_DLN1_DSIPHY_DLN1_DSI_DATALN", 0x00094680, 0x00000080 },
    { "DSI_0_PHY_DSIPHY_DLN2_DSIPHY_DLN2_DSI_DATALN", 0x00094700, 0x00000080 },
    { "DSI_0_PHY_DSIPHY_DLN3_DSIPHY_DLN3_DSI_DATALN", 0x00094780, 0x00000080 },
    { "DSI_0_PHY_DSIPHY_CKLN_DSIPHY_CKLN_DSI_DATALN", 0x00094800, 0x00000080 },
    { "DSI_0_PHY_DSIPHY_PLL_DSIPHY_PLL_DSI_QDIG_PLL", 0x00094900, 0x00000264 },
    { "DSI_1",                                       0x00096000, 0x00001000 },
    { "DSI_1_DSI",                                   0x00096000, 0x00000400 },
    { "DSI_1_PHY",                                   0x00096400, 0x00000800 },
    { "DSI_1_PHY_DSIPHY_CMN_DSIPHY_CMN_DSI_COMMON",  0x00096400, 0x00000184 },
    { "DSI_1_PHY_DSIPHY_DLN0_DSIPHY_DLN0_DSI_DATALN", 0x00096600, 0x00000080 },
    { "DSI_1_PHY_DSIPHY_DLN1_DSIPHY_DLN1_DSI_DATALN", 0x00096680, 0x00000080 },
    { "DSI_1_PHY_DSIPHY_DLN2_DSIPHY_DLN2_DSI_DATALN", 0x00096700, 0x00000080 },
    { "DSI_1_PHY_DSIPHY_DLN3_DSIPHY_DLN3_DSI_DATALN", 0x00096780, 0x00000080 },
    { "DSI_1_PHY_DSIPHY_CKLN_DSIPHY_CKLN_DSI_DATALN", 0x00096800, 0x00000080 },
    { "DSI_1_PHY_DSIPHY_PLL_DSIPHY_PLL_DSI_QDIG_PLL", 0x00096900, 0x00000264 },
    { "DP_TX1",                                      0x00098000, 0x00001800 },
    { "DP_TX1_AHBCLK",                               0x00098000, 0x00000200 },
    { "DP_TX1_AUXCLK",                               0x00098200, 0x00000200 },
    { "DP_TX1_LCLK",                                 0x00098400, 0x00000c00 },
    { "DP_TX1_P0CLK",                                0x00099000, 0x00000400 },
    { "DP_TX1_P1CLK",                                0x00099400, 0x00000400 },
    { "EDP",                                         0x0009a000, 0x00001800 },
    { "EDP_AHBCLK",                                  0x0009a000, 0x00000200 },
    { "EDP_AUXCLK",                                  0x0009a200, 0x00000200 },
    { "EDP_LCLK",                                    0x0009a400, 0x00000c00 },
    { "EDP_P0CLK",                                   0x0009b000, 0x00000400 },
    { "EDP_P1CLK",                                   0x0009b400, 0x00000400 },
    { "HDMI",                                        0x000a0000, 0x00001300 },
    { "HDMI_PHY_QSERDES_COM_QSERDES_COM_HDMI_COM",   0x000a0600, 0x0000018c },
    { "HDMI_PHY_QSERDES_TX_L0_QSERDES_TX_L0_HDMI_TX", 0x000a0a00, 0x00000038 },
    { "HDMI_PHY_QSERDES_TX_L1_QSERDES_TX_L1_HDMI_TX", 0x000a0c00, 0x00000038 },
    { "HDMI_PHY_QSERDES_TX_L2_QSERDES_TX_L2_HDMI_TX", 0x000a0e00, 0x00000038 },
    { "HDMI_PHY_QSERDES_TX_L3_QSERDES_TX_L3_HDMI_TX", 0x000a1000, 0x00000038 },
    { "HDMI_PHY",                                    0x000a1200, 0x000000e8 },
    { "MHL",                                         0x000a8000, 0x00000800 },
    { "MHL_CBUS",                                    0x000a8400, 0x00000100 },
    { "MHL_PHY",                                     0x000a8500, 0x00000124 },
    { "MHL_PHY_PLL",                                 0x000a8700, 0x000000f4 },
    { "ROT",                                         0x000a8800, 0x00002900 },
    { "ROT_ROTTOP",                                  0x000a8800, 0x00000100 },
    { "ROT_SSPP",                                    0x000a8900, 0x00000200 },
    { "ROT_WB",                                      0x000a8b00, 0x00000300 },
    { "ROT_REGDMA",                                  0x000a8e00, 0x00002100 },
    { "ROT_REGDMA_RAM",                              0x000a8e00, 0x00002000 },
    { "ROT_REGDMA_CSR",                              0x000aae00, 0x00000100 },
    { "LUT_DMA",                                     0x000ac000, 0x00000400 },
    { "VBIF",                                        0x000b0000, 0x00003000 },
    { "VBIF_MDSS_VBIF_SDE",                          0x000b0000, 0x00003000 },
    { "VBIF_NRT",                                    0x000b8000, 0x00003000 },
    { "VBIF_NRT_MDSS_VBIF_ROT",                      0x000b8000, 0x00003000 },
    { "AHB2EDPPHY",                                  0x000c0000, 0x00008000 },
    { "AHB2EDPPHY_CM_EDP_PHY",                       0x000c0000, 0x00003000 },
    { "AHB2EDPPHY_CM_EDP_PHY_EDP_QSERDES_COM_EDP_QSERDES_COM_EDP_QMP_PLL", 0x000c2000, 0x000001c0 },
    { "AHB2EDPPHY_CM_EDP_PHY_EDP_LANE_TX0_EDP_LANE_TX0_EDP_LANE", 0x000c2200, 0x000000a0 },
    { "AHB2EDPPHY_CM_EDP_PHY_EDP_LANE_TX1_EDP_LANE_TX1_EDP_LANE", 0x000c2600, 0x000000a0 },
    { "AHB2EDPPHY_CM_EDP_PHY_EDP_EDP_EDP_PHY",       0x000c2a00, 0x0000019c },
    { "AHB2EDPPHY_CM_DPPHY2",                        0x000c3000, 0x00003000 },
    { "AHB2EDPPHY_CM_DPPHY2_EDP_QSERDES_COM_EDP_QSERDES_COM_EDP_QMP_PLL", 0x000c5000, 0x000001c0 },
    { "AHB2EDPPHY_CM_DPPHY2_EDP_LANE_TX0_EDP_LANE_TX0_EDP_LANE", 0x000c5200, 0x000000a0 },
    { "AHB2EDPPHY_CM_DPPHY2_EDP_LANE_TX1_EDP_LANE_TX1_EDP_LANE", 0x000c5600, 0x000000a0 },
    { "AHB2EDPPHY_CM_DPPHY2_EDP_EDP_EDP_PHY",        0x000c5a00, 0x0000019c },
    { "AHB2EDPPHY_AHB2PHY",                          0x000c6000, 0x00000400 },
    { "AHB2EDPPHY_AHB2PHY_BROADCAST",                0x000c7000, 0x00000400 },
    { "MDSS_XPU",                                    0x000c8000, 0x00001400 },
    { "MDSS_SEC",                                    0x000d0000, 0x00030000 },
    { "MDSS_SEC_HDCP_SEC_TZ_ONLY",                   0x000d0000, 0x00001000 },
    { "MDSS_SEC_DP_HDCP_SEC_TZ_ONLY",                0x000d1000, 0x00001000 },
    { "MDSS_SEC_DP1_HDCP_SEC_TZ_ONLY",               0x000d2000, 0x00001000 },
    { "MDSS_SEC_EDP_HDCP_SEC_TZ_ONLY",               0x000d3000, 0x00001000 },
    { "MDSS_SEC_HDCP_SEC_TZ_HV",                     0x000d8000, 0x00001000 },
    { "MDSS_SEC_DSI_0_SEC",                          0x000d9000, 0x00001000 },
    { "MDSS_SEC_DSI_1_SEC",                          0x000da000, 0x00001000 },
    { "MDSS_SEC_DP_HDCP_SEC_TZ_HV",                  0x000db000, 0x00001000 },
    { "MDSS_SEC_DP1_HDCP_SEC_TZ_HV",                 0x000dc000, 0x00001000 },
    { "MDSS_SEC_EDP_HDCP_SEC_TZ_HV",                 0x000dd000, 0x00001000 },
    { "MDSS_SEC_HDCP_SEC_TZ_HV_HLOS",                0x000e0000, 0x00001000 },
    { "MDSS_SEC_DP_HDCP_SEC_TZ_HV_HLOS",             0x000e1000, 0x00001000 },
    { "MDSS_SEC_DP1_HDCP_SEC_TZ_HV_HLOS",            0x000e2000, 0x00001000 },
    { "MDSS_SEC_EDP_HDCP_SEC_TZ_HV_HLOS",            0x000e3000, 0x00001000 },
    { "MDSS_SEC_HDCP_SEC_DBG",                       0x000f0000, 0x00001000 },
    { "MDSS_SEC_DP_HDCP_SEC_DBG",                    0x000f1000, 0x00001000 },
    { "MDSS_SEC_DP1_HDCP_SEC_DBG",                   0x000f2000, 0x00001000 },
    { "MDSS_SEC_EDP_HDCP_SEC_DBG",                   0x000f3000, 0x00001000 },
    { "DISP_CC",                                     0x00100000, 0x00020000 },
    { "DISP_CC_DISP_CC_REG",                         0x00100000, 0x00020000 },
    { "SDE_RSCC_WRAPPER",                            0x00120000, 0x00020000 },
    { "SDE_SDE_RSCC",                                0x00120000, 0x00010000 },
    { "SDE_RSCC_RSCC_MDP_RSC",                       0x00120000, 0x00010000 },
    { "SDE_RSCC_WRAPPER_LOCAL",                      0x00130000, 0x00001000 },
    { "SDE_RSCC_MDP_QTMR_AC",                        0x00131000, 0x00001000 },
    { "SDE_RSCC_F0_MDP_QTMR_V1",                     0x00132000, 0x00001000 },
    { "SDE_RSCC_F1_MDP_QTMR_V1",                     0x00133000, 0x00001000 },
    { "SW_FUSE",                                     0x00150000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_MSS_TOP[] =
{
    { "MSS_APU32Q2N7S1V0_5_CL36",                    0x00000000, 0x00001280 },
    { "MSS_RMB",                                     0x00020000, 0x00010000 },
    { "MSS_QDSP6V671SS_MSS",                         0x00080000, 0x00100000 },
    { "MSS_QDSP6V671SS",                             0x00080000, 0x00100000 },
    { "MSS_QDSP6V671SS_PUBLIC",                      0x00080000, 0x00020000 },
    { "MSS_QDSP6V671SS_PUB",                         0x00080000, 0x00010000 },
    { "MSS_QDSP6SS_QDSP6V671SS_PLL",                 0x00090000, 0x00010000 },
    { "MSS_QDSP6V671SS_PRIVATE",                     0x00100000, 0x00080000 },
    { "MSS_QDSP6V671SS_CSR",                         0x00100000, 0x0000d000 },
    { "MSS_QDSP6V671SS_L2VIC",                       0x00110000, 0x00001000 },
    { "MSS_QDSP6SS_QDSP6SS_QTMR_AC",                 0x00120000, 0x00001000 },
    { "MSS_QDSP6SS_QTMR_F0_0",                       0x00121000, 0x00001000 },
    { "MSS_QDSP6SS_QTMR_F1_1",                       0x00122000, 0x00001000 },
    { "MSS_QDSP6SS_QTMR_F2_2",                       0x00123000, 0x00001000 },
    { "MSS_QDSP6SS_QDSP6V671SS_RSCC",                0x00130000, 0x00010000 },
    { "MSS_QDSP6SS_RSCC_RSCC_RSC",                   0x00130000, 0x00010000 },
    { "MSS_CC_MSS_CC_REG",                           0x00180000, 0x0000176d },
    { "MSS_PERPH_MSS_PERPH",                         0x00181770, 0x0000d8b0 },
    { "MSS_UIM0_UART_DM",                            0x00190000, 0x00000200 },
    { "MSS_UIM1_UART_DM",                            0x00198000, 0x00000200 },
    { "MSS_CXM_UART_DM",                             0x001a0000, 0x00000204 },
    { "MSS_CONF_BUS_TIMEOUT",                        0x001b0000, 0x00001000 },
    { "MSS_TXDAC_COMP",                              0x001b2000, 0x00001000 },
    { "MODEM_DTR_DAC_CALIB_0",                       0x001b2000, 0x00000400 },
    { "DAC_REGARRAY_0",                              0x001b2400, 0x00000400 },
    { "MSS_MGPI",                                    0x001b3000, 0x00000128 },
    { "MSS_CRYPTO_TOP",                              0x001c0000, 0x00040000 },
    { "MSS_CRYPTO",                                  0x001fa000, 0x00006000 },
    { "MSS_CRYPTO_BAM",                              0x001c4000, 0x00024000 },
    { "MSS_NAV_SS",                                  0x00200000, 0x000f888d },
    { "MSS_NAV_BASE_REGS",                           0x00200000, 0x000f888d },
    { "MSS_NAV_WTR_BASE",                            0x00200000, 0x00001900 },
    { "MSS_NAV_ADC_BASE",                            0x00201900, 0x00000100 },
    { "MSS_NAV_CC_NAV_CC_REG_BASE",                  0x00201a00, 0x00000200 },
    { "MSS_NAV_BB_BASE",                             0x00202000, 0x000c6000 },
    { "MODEM_TOP",                                   0x00300000, 0x000b8000 },
    { "TDEC_TOP",                                    0x003b4000, 0x00004000 },
    { "TDEC",                                        0x003b4000, 0x000000a8 },
    { "TD_CFG_TRIF",                                 0x003b5000, 0x00000a00 },
    { "TD_TRIF",                                     0x003b6000, 0x00000900 },
    { "TDECIB_MEM",                                  0x003b7000, 0x00001000 },
    { "TX_TOP",                                      0x003a0000, 0x00010000 },
    { "TX",                                          0x003a0000, 0x00001000 },
    { "TX_UNIFIED_TOP",                              0x003a1000, 0x00001000 },
    { "TX_UNIFIED",                                  0x003a1000, 0x00000800 },
    { "TX_UNIFIED_MEM",                              0x003a1800, 0x00000800 },
    { "TX_MEM",                                      0x003a2000, 0x00001000 },
    { "TX_BRDG",                                     0x003a3000, 0x00000050 },
    { "TXR_A0",                                      0x003a5000, 0x00001000 },
    { "TXC_A0",                                      0x003a4000, 0x00001000 },
    { "TXC_MEM",                                     0x003a8000, 0x00001800 },
    { "O_TX",                                        0x003aa000, 0x00000200 },
    { "O_TX_WMORE_TS_TRIF",                          0x003aa200, 0x00000400 },
    { "O_TX_ENC_TS_TRIF",                            0x003aa600, 0x00000200 },
    { "O_TX_MOD_TS_TRIF",                            0x003aa800, 0x00000700 },
    { "O_TX_CA",                                     0x003ab000, 0x00000200 },
    { "O_TX_WMORE_TS_TRIF_CA",                       0x003ab200, 0x00000400 },
    { "O_TX_ENC_TS_TRIF_CA",                         0x003ab600, 0x00000200 },
    { "O_TX_MOD_TS_TRIF_CA",                         0x003ab800, 0x00000700 },
    { "RXFE",                                        0x00380000, 0x00020000 },
    { "RXFE_TOP_CFG",                                0x00380000, 0x00001000 },
    { "RXFE_ADC_ADC0",                               0x00382000, 0x00000100 },
    { "RXFE_ADC_ADC1",                               0x00382100, 0x00000100 },
    { "RXFE_ADC_ADC2",                               0x00382200, 0x00000100 },
    { "RXFE_ADC_ADC3",                               0x00382300, 0x00000100 },
    { "RXFE_WB_WB0",                                 0x00384000, 0x00001000 },
    { "RXFE_WB_WB1",                                 0x00385000, 0x00001000 },
    { "RXFE_WB_WB2",                                 0x00386000, 0x00001000 },
    { "RXFE_WB_WB3",                                 0x00387000, 0x00001000 },
    { "RXFE_NB_NB0",                                 0x00390000, 0x00001000 },
    { "RXFE_NB_NB1",                                 0x00391000, 0x00001000 },
    { "RXFE_NB_NB2",                                 0x00392000, 0x00001000 },
    { "RXFE_NB_NB3",                                 0x00393000, 0x00001000 },
    { "RXFE_NB_NB4",                                 0x00394000, 0x00001000 },
    { "RXFE_NB_NB5",                                 0x00395000, 0x00001000 },
    { "RXFE_BRDG",                                   0x0039f000, 0x00000100 },
    { "DEMBACK_TOP",                                 0x00340000, 0x00040000 },
    { "DEMBACK_COMMON",                              0x00340000, 0x00000100 },
    { "DEMBACK_BRDG",                                0x00340100, 0x00000100 },
    { "LTE_DEMBACK",                                 0x00341000, 0x00000050 },
    { "UMTS_DEMBACK",                                0x00342000, 0x00000300 },
    { "TDS_DEMBACK",                                 0x00342400, 0x00000100 },
    { "CDMA_DEINT",                                  0x00342600, 0x00000100 },
    { "CDMA_WIDGET",                                 0x00342900, 0x00000100 },
    { "HDR_DEINT",                                   0x00342c00, 0x00000100 },
    { "TBVD_CCH_TRIF",                               0x00343000, 0x00000400 },
    { "DB_BUF",                                      0x00344000, 0x00004000 },
    { "SVD_TBVD",                                    0x00348000, 0x00000300 },
    { "LTE_DEMBACK_SCH_TRIF",                        0x00349000, 0x00000300 },
    { "LTE_DEMBACK_CCH_TRIF",                        0x0034a000, 0x00000c00 },
    { "LTE_REENC_TS_TRIF",                           0x0034b000, 0x00000400 },
    { "W_DBACK_HS_TRIF",                             0x0034c000, 0x00000400 },
    { "W_DBACK_NONHS_TRIF",                          0x0034d000, 0x00000400 },
    { "T_DBACK_TRIF",                                0x0034e000, 0x00000500 },
    { "HDR_DEINT_TS_TRIF",                           0x0034f000, 0x00000300 },
    { "DB_BUF_PAGE",                                 0x0035c000, 0x00004000 },
    { "DECOB",                                       0x00360000, 0x0000ce01 },
    { "MTC_TOP",                                     0x00300000, 0x00040000 },
    { "CCS",                                         0x00300000, 0x00020000 },
    { "PDMEM",                                       0x00300000, 0x00018000 },
    { "CONTROL",                                     0x0031fc00, 0x00000400 },
    { "MTC_CLK",                                     0x00320000, 0x00000400 },
    { "MCDMA",                                       0x00320400, 0x00000400 },
    { "A2",                                          0x00320800, 0x00000400 },
    { "DBG",                                         0x00320c00, 0x00000400 },
    { "MTC_BRDG",                                    0x00321000, 0x00000400 },
    { "MODEM_PLL_LUCID_BLK",                         0x00321400, 0x00000400 },
    { "A2_MEM",                                      0x00322000, 0x00002000 },
    { "MCDMA_TS_TRIF",                               0x00324000, 0x00000800 },
    { "DBG_TS_TRIF",                                 0x00324c00, 0x00000200 },
    { "STMR_EXPY",                                   0x00325000, 0x00000400 },
    { "ENCRYPT",                                     0x00325400, 0x000000fd },
    { "UNIV_STMR",                                   0x00328800, 0x00000400 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_QDSS_SOC_DBG[] =
{
    { "QDSS_APSS_APSS_APSS_DBG",                     0x01000000, 0x01000000 },
    { "QDSS_APSS_TGU_TGU_QC_TGU_APCLK_CS1EAD12DF",   0x01900000, 0x00001000 },
    { "QDSS_APSS_CTI_1_CTI_1_CSCTI",                 0x018f0000, 0x00001000 },
    { "QDSS_APSS_CTI_0_CTI_0_CSCTI",                 0x018e0000, 0x00001000 },
    { "QDSS_APSS_LLM_TPDA_SILVER_LLM_TPDA_SILVER_TPDA_S1_W32_D2_M32_CS78201FC2", 0x018c0000, 0x00001000 },
    { "QDSS_APSS_LLM_TPDM_SILVER_LLM_TPDM_SILVER_TPDM_ATB32_APCLK_CMB32_CSE533A018", 0x018a0000, 0x00001000 },
    { "QDSS_APSS_LLM_TPDM_SILVER_TPDM_ATB32_APCLK_CMB32_CSE533A018_SUB", 0x018a0280, 0x00000d80 },
    { "QDSS_APSS_LLM_TPDM_SILVER_TPDM_ATB32_APCLK_CMB32_CSE533A018_GPR", 0x018a0000, 0x0000027d },
    { "QDSS_APSS_APSS_APB_APSS_APB_APSS_APB_MDUMP",  0x01880000, 0x00010000 },
    { "QDSS_APSS_APSS_APB_APSS_APB_APSS_APB_DFD",    0x01870000, 0x00010000 },
    { "QDSS_APSS_DL_DL_DRAGONLINK_SLV_CS8254B64",    0x01860000, 0x00003000 },
    { "QDSS_APSS_DL_TPDM0_TPDM0_TPDM_ATB32_DSB64_CSF8B13A8B", 0x01860000, 0x00001000 },
    { "QDSS_APSS_DL_TPDM0_TPDM_ATB32_DSB64_CSF8B13A8B_SUB", 0x01860280, 0x00000d80 },
    { "QDSS_APSS_DL_TPDM0_TPDM_ATB32_DSB64_CSF8B13A8B_GPR", 0x01860000, 0x0000027d },
    { "QDSS_APSS_DL_CTI0_CTI0_QC_CTI_CORE",          0x01861000, 0x00001000 },
    { "QDSS_APSS_DL_TPDA_TPDA_TPDA_S1_W32_D2_M32_CS78201FC2_EMBED", 0x01862000, 0x00001000 },
    { "QDSS_APSS_GNOC_APB_GNOC_APB_GLADIATOR_NOC_APB", 0x01840000, 0x0000dc00 },
    { "QDSS_APSS_DL_ACPM_DL_ACPM_DRAGONLINK_SLV_CS2CE2C3AD", 0x01830000, 0x00003000 },
    { "QDSS_APSS_DL_ACPM_TPDM0_TPDM0_TPDM_ATB32_CMB64_CSE183A91F", 0x01830000, 0x00001000 },
    { "QDSS_APSS_DL_ACPM_TPDM0_TPDM_ATB32_CMB64_CSE183A91F_SUB", 0x01830280, 0x00000d80 },
    { "QDSS_APSS_DL_ACPM_TPDM0_TPDM_ATB32_CMB64_CSE183A91F_GPR", 0x01830000, 0x0000027d },
    { "QDSS_APSS_DL_ACPM_CTI0_CTI0_QC_CTI_CORE",     0x01831000, 0x00001000 },
    { "QDSS_APSS_DL_ACPM_TPDA_TPDA_TPDA_S1_W32_D2_M64_CSE87E6F2_EMBED", 0x01832000, 0x00001000 },
    { "QDSS_APSS_FUN_FUN_CXATBFUNNEL_128W8SP",       0x01810000, 0x00001000 },
    { "QDSS_APSS_FUN_ATB_FUN_ATB_CXATBFUNNEL_128W8SP", 0x01800000, 0x00001000 },
    { "QDSS_APSS_APSS_GOLD_APB_APSS_GOLD_APB_A53_APB", 0x01400000, 0x00341000 },
    { "QDSS_APSS_APSS_SILVER_APB_APSS_SILVER_APB_A53_APB", 0x01000000, 0x00341000 },
    { "QDSS_DLCT_DLCT_DRAGONLINK_SLV_POIPU_TILE_CENTER_ASYNC_CTM", 0x00b58000, 0x00005000 },
    { "QDSS_DLCT_TPDM0_TPDM0_TPDM_ATB32_DSB128_1",   0x00b58000, 0x00001000 },
    { "QDSS_DLCT_TPDM0_TPDM_ATB32_DSB128_1_SUB",     0x00b58280, 0x00000d80 },
    { "QDSS_DLCT_TPDM0_TPDM_ATB32_DSB128_1_GPR",     0x00b58000, 0x0000027d },
    { "QDSS_DLCT_CTI0_CTI0_QC_CTI_CORE",             0x00b59000, 0x00001000 },
    { "QDSS_DLCT_CTI1_CTI1_QC_CTI_CORE",             0x00b5a000, 0x00001000 },
    { "QDSS_DLCT_CTI2_CTI2_QC_CTI_CORE",             0x00b5b000, 0x00001000 },
    { "QDSS_DLCT_CTI3_CTI3_QC_CTI_CORE",             0x00b5c000, 0x00001000 },
    { "QDSS_RPM_M3_CTI_RPM_M3_CTI_CSCTI",            0x00b30000, 0x00001000 },
    { "QDSS_TPDMWT_TPDMWT_TPDM_ATB32_APCLK_DSB128_CSD9C89B96", 0x00a58000, 0x00001000 },
    { "QDSS_TPDMWT_TPDM_ATB32_APCLK_DSB128_CSD9C89B96_SUB", 0x00a58280, 0x00000d80 },
    { "QDSS_TPDMWT_TPDM_ATB32_APCLK_DSB128_CSD9C89B96_GPR", 0x00a58000, 0x0000027d },
    { "QDSS_DDRSS_DDRSS_DDR_SS_APB",                 0x00a48000, 0x00008000 },
    { "QDSS_DDRSS_CH0_TGU0_CH0_TGU0_QC_TGU_APCLK_TC_CS734CAB6E", 0x00a48000, 0x00001000 },
    { "QDSS_DDRSS_CH0_TGU1_CH0_TGU1_QC_TGU_APCLK_TC_CS734CAB6E", 0x00a49000, 0x00001000 },
    { "QDSS_DDRSS_CH0_TGU2_CH0_TGU2_QC_TGU_APCLK_TC_CSFA82A8A7", 0x00a4a000, 0x00001000 },
    { "QDSS_LPASS_LPI_LPASS_LPI_LPASS_LPI_APB_DBG",  0x00a20000, 0x00020000 },
    { "QDSS_LPASS_LPI_TRACE32_DBG",                  0x00a20000, 0x00001000 },
    { "QDSS_LPASS_LPI_CTI_1_CTI_1_CSCTI",            0x00a21000, 0x00001000 },
    { "QDSS_LPASS_LPI_REPLICATOR_REPLICATOR_CXATBREPLICATOR_64WP", 0x00a22000, 0x00001000 },
    { "QDSS_LPASS_LPI_STM_STM_CXSTM500_8_32_32_TRUE", 0x00a23000, 0x00001000 },
    { "QDSS_LPASS_LPI_FUN0_FUN0_CXATBFUNNEL_64W8SP", 0x00a24000, 0x00001000 },
    { "QDSS_LPASS_LPI_LPASS_ETFETB_LPASS_ETFETB_CXTMC_F64W32K", 0x00a25000, 0x00001000 },
    { "QDSS_LPASS_LPI_DL_DL_DRAGONLINK_SLV_LPASS_LPI", 0x00a26000, 0x00002000 },
    { "QDSS_LPASS_LPI_DL_TPDM0_TPDM0_TPDM_ATB64_APCLK_DSB256", 0x00a26000, 0x00001000 },
    { "QDSS_LPASS_LPI_DL_TPDM0_TPDM_ATB64_APCLK_DSB256_SUB", 0x00a26280, 0x00000d80 },
    { "QDSS_LPASS_LPI_DL_TPDM0_TPDM_ATB64_APCLK_DSB256_GPR", 0x00a26000, 0x0000027d },
    { "QDSS_LPASS_LPI_DL_TPDA_TPDA_TPDA_S1_W64_D8_M64_CS3BABB64A_EMBED", 0x00a27000, 0x00001000 },
    { "QDSS_LPASS_LPI_QDSP6_QDSP6_QDSP6V67SS_LPASS_APB", 0x00a28000, 0x00008000 },
    { "QDSS_LPASS_LPI_QDSP6_Q6V66T_APB",             0x00a28000, 0x00002000 },
    { "QDSS_LPASS_LPI_QDSP6_Q6V66T_ETM",             0x00a28000, 0x00000800 },
    { "QDSS_LPASS_LPI_QDSP6_Q6V66T_ISDB",            0x00a29000, 0x00001000 },
    { "QDSS_LPASS_LPI_QDSP6_QDSP6SS_QDSP6SS_CSCTI",  0x00a2b000, 0x00001000 },
    { "QDSS_LPASS_LPI_LPASS_APB2AHB_REMAPPER0_DBG",  0x00a30000, 0x00004000 },
    { "QDSS_LPASS_LPI_LPASS_APB2AHB_REMAPPER1_DBG",  0x00a34000, 0x00004000 },
    { "QDSS_LPASS_LPI_LPASS_APB2AHB_REMAPPER2_DBG",  0x00a38000, 0x00004000 },
    { "QDSS_LPASS_LPI_LPASS_APB2AHB_REMAPPER3_DBG",  0x00a3c000, 0x00004000 },
    { "QDSS_AODBG_AODBG_AODBG",                      0x00a00000, 0x00010000 },
    { "QDSS_AODBG_TPDM_TPDM_TPDM_ATB32_CMB64_DSB128", 0x00a01000, 0x00001000 },
    { "QDSS_AODBG_TPDM_TPDM_ATB32_CMB64_DSB128_SUB", 0x00a01280, 0x00000d80 },
    { "QDSS_AODBG_TPDM_TPDM_ATB32_CMB64_DSB128_GPR", 0x00a01000, 0x0000027d },
    { "QDSS_AODBG_SWAO_CTI_QC_CTI_CORE",             0x00a02000, 0x00001000 },
    { "QDSS_AODBG_SWAOCSR_SWAOCSR_SWAOCSR",          0x00a03000, 0x00001000 },
    { "QDSS_AODBG_TPDA_TPDA_TPDA_S1_W32_D2_M64_CSE87E6F2", 0x00a04000, 0x00001000 },
    { "QDSS_AODBG_PMIC_ARB_PMIC_ARB_PMIC_ARB_DEBUG", 0x00a08000, 0x0000005d },
    { "QDSS_QM_QM_TPDM_ATB32_APCLK_GPRCLK_BC32_DSB128_CSFE693679", 0x009d0000, 0x00001000 },
    { "QDSS_QM_TPDM_ATB32_APCLK_GPRCLK_BC32_DSB128_CSFE693679_SUB", 0x009d0280, 0x00000d80 },
    { "QDSS_QM_TPDM_ATB32_APCLK_GPRCLK_BC32_DSB128_CSFE693679_GPR", 0x009d0000, 0x0000027d },
    { "QDSS_WCSS_WCSS_WCSS_DBG",                     0x00998000, 0x00020000 },
    { "QDSS_WCSS_ROM_ROM_WCSS_DBG_DAPROM",           0x00998000, 0x00001000 },
    { "QDSS_WCSS_CSR_CSR_WCSS_DBG_CSR",              0x00999000, 0x00001000 },
    { "QDSS_WCSS_TSGEN_TSGEN_CXTSGEN",               0x0099a000, 0x00001000 },
    { "QDSS_WCSS_TPDM_TPDM_TPDM_ATB64_GPRCLK_CMB40_DSB256_CSC0E9EC9D", 0x0099c000, 0x00001000 },
    { "QDSS_WCSS_TPDM_TPDM_ATB64_GPRCLK_CMB40_DSB256_CSC0E9EC9D_SUB", 0x0099c280, 0x00000d80 },
    { "QDSS_WCSS_TPDM_TPDM_ATB64_GPRCLK_CMB40_DSB256_CSC0E9EC9D_GPR", 0x0099c000, 0x0000027d },
    { "QDSS_WCSS_TPDA_TPDA_TPDA_S1_W128_D8_M64_CS5CD79236", 0x0099d000, 0x00001000 },
    { "QDSS_WCSS_FUN_FUN_CXATBFUNNEL_128W2SP",       0x0099e000, 0x00001000 },
    { "QDSS_WCSS_ETFETB_ETFETB_CXTMC_F128W8K",       0x0099f000, 0x00001000 },
    { "QDSS_WCSS_CTI0_CTI0_CSCTI",                   0x009a4000, 0x00001000 },
    { "QDSS_WCSS_CTI1_CTI1_CSCTI",                   0x009a5000, 0x00001000 },
    { "QDSS_WCSS_CTI2_CTI2_CSCTI",                   0x009a6000, 0x00001000 },
    { "QDSS_WCSS_GPR_GPR_CXGPR_8M",                  0x009b6000, 0x00001000 },
    { "QDSS_WCSS_DSBMUX_DSBMUX_WCSS_DBG_DSBMUX",     0x009b7000, 0x00001000 },
    { "QDSS_A6X_A6X_GFX_DBG",                        0x00900000, 0x00080000 },
    { "QDSS_A6X_SP0_ISDB_SP0_ISDB_GFX_ISDB_0",       0x00900000, 0x00001000 },
    { "QDSS_A6X_HLSQ_ISDB_HLSQ_ISDB_ISDB_HLSQ_REG_DB", 0x00910000, 0x00001000 },
    { "QDSS_A6X_TPDM_TPDM_TPDM_ATB32_APCLK_DSB32_CS6666B348", 0x00940000, 0x00001000 },
    { "QDSS_A6X_TPDM_TPDM_ATB32_APCLK_DSB32_CS6666B348_SUB", 0x00940280, 0x00000d80 },
    { "QDSS_A6X_TPDM_TPDM_ATB32_APCLK_DSB32_CS6666B348_GPR", 0x00940000, 0x0000027d },
    { "QDSS_A6X_ISDB_CTI_ISDB_CTI_CSCTI",            0x00941000, 0x00001000 },
    { "QDSS_A6X_CX_DBGC_ATBF_CX_DBGC_ATBF_CXATBFUNNEL_128W4SP", 0x00943000, 0x00001000 },
    { "QDSS_A6X_CX_DRGN_ATBF_CX_DRGN_ATBF_QATBFUNNEL_32W8SP", 0x00944000, 0x00001000 },
    { "QDSS_DCC_DCC_QC_DCC_KAMORTA_12KB4LL_APB",     0x00870000, 0x00001000 },
    { "QDSS_DCC_DCC_TPDM_DCC_TPDM_TPDM_ATB8_ATCLK_CMB32_CS6DCF0636", 0x00870000, 0x00001000 },
    { "QDSS_DCC_DCC_TPDM_TPDM_ATB8_ATCLK_CMB32_CS6DCF0636_SUB", 0x00870280, 0x00000d80 },
    { "QDSS_DCC_DCC_TPDM_TPDM_ATB8_ATCLK_CMB32_CS6DCF0636_GPR", 0x00870000, 0x0000027d },
    { "QDSS_TURING_APB_TURING_APB_TURING_APB",       0x00860000, 0x00010000 },
    { "QDSS_TURING_APB_TURING_TURING_DRAGONLINK_SLV_TURING", 0x00860000, 0x00004000 },
    { "QDSS_TURING_APB_TURING_TPDM0_TPDM0_TPDM_ATB32_APCLK_DSB128_CSD9C89B96", 0x00860000, 0x00001000 },
    { "QDSS_TURING_APB_TURING_TPDM0_TPDM_ATB32_APCLK_DSB128_CSD9C89B96_SUB", 0x00860280, 0x00000d80 },
    { "QDSS_TURING_APB_TURING_TPDM0_TPDM_ATB32_APCLK_DSB128_CSD9C89B96_GPR", 0x00860000, 0x0000027d },
    { "QDSS_TURING_APB_TURING_TPDM1_TPDM1_TPDM_ATB32_APCLK_CMB32_CSE533A018", 0x00861000, 0x00001000 },
    { "QDSS_TURING_APB_TURING_TPDM1_TPDM_ATB32_APCLK_CMB32_CSE533A018_SUB", 0x00861280, 0x00000d80 },
    { "QDSS_TURING_APB_TURING_TPDM1_TPDM_ATB32_APCLK_CMB32_CSE533A018_GPR", 0x00861000, 0x0000027d },
    { "QDSS_TURING_APB_TURING_CTI0_CTI0_QC_CTI_CORE", 0x00862000, 0x00001000 },
    { "QDSS_TURING_APB_TURING_QATBFUNNEL_QATBFUNNEL_QATBFUNNEL_64W8SP", 0x00863000, 0x00001000 },
    { "QDSS_TURING_APB_TURING_TURING_QDSP6V67SS_CSS_APB", 0x00868000, 0x00008000 },
    { "QDSS_TURING_APB_TURING_Q6V66A_APB",           0x00868000, 0x00002000 },
    { "QDSS_TURING_APB_TURING_Q6V66A_ETM",           0x00868000, 0x00000800 },
    { "QDSS_TURING_APB_TURING_Q6V66A_ISDB",          0x00869000, 0x00001000 },
    { "QDSS_TURING_APB_TURING_QDSP6SS_QDSP6SS_CSCTI", 0x0086b000, 0x00001000 },
    { "QDSS_APB2JTAG_APB2JTAG_APB2JTAG",             0x00858000, 0x00001000 },
    { "QDSS_PIMEM_PIMEM_RAMBLUR_PIMEM_APB",          0x00850000, 0x00001000 },
    { "QDSS_PIMEM_PIMEM_TPDM_PIMEM_TPDM_TPDM_ATB64_APCLK_GPRCLK_BC8_TC2_CMB64_DSB64_CSAF4CCF0", 0x00850000, 0x00001000 },
    { "QDSS_PIMEM_PIMEM_TPDM_TPDM_ATB64_APCLK_GPRCLK_BC8_TC2_CMB64_DSB64_CSAF4CCF0_SUB", 0x00850280, 0x00000d80 },
    { "QDSS_PIMEM_PIMEM_TPDM_TPDM_ATB64_APCLK_GPRCLK_BC8_TC2_CMB64_DSB64_CSAF4CCF0_GPR", 0x00850000, 0x0000027d },
    { "QDSS_PRNG_PRNG_PRNG_DBG",                     0x0084c000, 0x00004000 },
    { "QDSS_PRNG_PRNG_TPDM_PRNG_TPDM_TPDM_ATB32_APCLK_CMB32_CSA14715CD", 0x0084c000, 0x00001000 },
    { "QDSS_PRNG_PRNG_TPDM_TPDM_ATB32_APCLK_CMB32_CSA14715CD_SUB", 0x0084c280, 0x00000d80 },
    { "QDSS_PRNG_PRNG_TPDM_TPDM_ATB32_APCLK_CMB32_CSA14715CD_GPR", 0x0084c000, 0x0000027d },
    { "QDSS_VSENSE_VSENSE_VSENSE_CONTROLLER_DBG",    0x00840000, 0x00001000 },
    { "QDSS_VSENSE_TPDM_ATB8_ATCLK_CMB32_CS6DCF0636", 0x00840000, 0x00001000 },
    { "QDSS_VSENSE_TPDM_ATB8_ATCLK_CMB32_CS6DCF0636_SUB", 0x00840280, 0x00000d80 },
    { "QDSS_VSENSE_TPDM_ATB8_ATCLK_CMB32_CS6DCF0636_GPR", 0x00840000, 0x0000027d },
    { "QDSS_MSS_MSS_QDSP6V671SS_APB",                0x00830000, 0x00008000 },
    { "QDSS_MSS_QDSP6SS_QDSP6SS_CSCTI",              0x00833000, 0x00001000 },
    { "QDSS_QDSS",                                   0x00000000, 0x00800000 },
    { "QDSS_QDSS_QDSS_APB",                          0x00000000, 0x00080000 },
    { "QDSS_QDSS_QDSS_CSR",                          0x00001000, 0x00001000 },
    { "QDSS_QDSS_CXSTM_8_32_32_TRUE",                0x00002000, 0x00001000 },
    { "QDSS_QDSS_QDSS_DL_SLV_QDSS_DL_SLV_DRAGONLINK_SLV_KAMORTA_QDSS", 0x00004000, 0x00002000 },
    { "QDSS_QDSS_QDSS_DL_SLV_TPDA_TPDA_TPDA_S16_W64_D8_M64_EMBED", 0x00004000, 0x00001000 },
    { "QDSS_QDSS_QDSS_DL_SLV_QATBFUNNEL_QATBFUNNEL_QATBFUNNEL_64W8SP", 0x00005000, 0x00001000 },
    { "QDSS_QDSS_QDSS_SPDM_TPDM_QDSS_SPDM_TPDM_TPDM_ATB32_APCLK_CMB32_CSA14715CD", 0x0000f000, 0x00001000 },
    { "QDSS_QDSS_QDSS_SPDM_TPDM_TPDM_ATB32_APCLK_CMB32_CSA14715CD_SUB", 0x0000f280, 0x00000d80 },
    { "QDSS_QDSS_QDSS_SPDM_TPDM_TPDM_ATB32_APCLK_CMB32_CSA14715CD_GPR", 0x0000f000, 0x0000027d },
    { "QDSS_QDSS_CTI0_CTI0_CSCTI",                   0x00010000, 0x00001000 },
    { "QDSS_QDSS_CTI1_CTI1_CSCTI",                   0x00011000, 0x00001000 },
    { "QDSS_QDSS_CTI2_CTI2_CSCTI",                   0x00012000, 0x00001000 },
    { "QDSS_QDSS_CTI3_CTI3_CSCTI",                   0x00013000, 0x00001000 },
    { "QDSS_QDSS_CTI4_CTI4_CSCTI",                   0x00014000, 0x00001000 },
    { "QDSS_QDSS_CTI5_CTI5_CSCTI",                   0x00015000, 0x00001000 },
    { "QDSS_QDSS_CTI6_CTI6_CSCTI",                   0x00016000, 0x00001000 },
    { "QDSS_QDSS_CTI7_CTI7_CSCTI",                   0x00017000, 0x00001000 },
    { "QDSS_QDSS_CTI8_CTI8_CSCTI",                   0x00018000, 0x00001000 },
    { "QDSS_QDSS_CTI9_CTI9_CSCTI",                   0x00019000, 0x00001000 },
    { "QDSS_QDSS_CTI10_CTI10_CSCTI",                 0x0001a000, 0x00001000 },
    { "QDSS_QDSS_CTI11_CTI11_CSCTI",                 0x0001b000, 0x00001000 },
    { "QDSS_QDSS_CTI12_CTI12_CSCTI",                 0x0001c000, 0x00001000 },
    { "QDSS_QDSS_CTI13_CTI13_CSCTI",                 0x0001d000, 0x00001000 },
    { "QDSS_QDSS_CTI14_CTI14_CSCTI",                 0x0001e000, 0x00001000 },
    { "QDSS_QDSS_CTI15_CTI15_CSCTI",                 0x0001f000, 0x00001000 },
    { "QDSS_QDSS_CSTPIU_CSTPIU_CSTPIU",              0x00040000, 0x00001000 },
    { "QDSS_QDSS_IN_FUN0_IN_FUN0_CXATBFUNNEL_128W8SP", 0x00041000, 0x00001000 },
    { "QDSS_QDSS_REPL64_REPL64_CXATBREPLICATOR_64WP", 0x00046000, 0x00001000 },
    { "QDSS_QDSS_ETR_ETR_CXTMC_R64W32D",             0x00048000, 0x00001000 },
    { "QDSS_QDSS_IN_FUN1_IN_FUN1_CXATBFUNNEL_128W8SP", 0x00042000, 0x00001000 },
    { "QDSS_QDSS_MERG_FUN_MERG_FUN_CXATBFUNNEL_128W2SP", 0x00045000, 0x00001000 },
    { "QDSS_QDSS_ETFETB_ETFETB_CXTMC_F128W16K",      0x00047000, 0x00001000 },
    { "QDSS_QDSS_VMIDETR_VMIDETR_VMIDMT_IDX_2_SSD1", 0x00049000, 0x00001000 },
    { "QDSS_QDSS_NDPBAM_NDPBAM_BAM_NDP_TOP_AUTO_SCALE_V2_0_XPU3", 0x00060000, 0x00019000 },
    { "QDSS_QDSS_NDPBAM_BAM",                        0x00064000, 0x00015000 },
    { "QDSS_QDSS_QDSS_AHB",                          0x00080000, 0x00009000 },
    { "QDSS_QDSS_VMIDDAP_VMIDDAP_VMIDMT_IDX_2_SSD1", 0x00088000, 0x00001000 },
    { "QDSS_QDSS_SPDM_SPDM_SPDM_WRAPPER_TOP",        0x00080000, 0x00008000 },
    { "QDSS_QDSS_SPDM_SPDM_SPDM_SPDM_CREG",          0x00080000, 0x00000120 },
    { "QDSS_QDSS_SPDM_SPDM_SPDM_SPDM_OLEM",          0x00081000, 0x0000015c },
    { "QDSS_QDSS_SPDM_SPDM_SPDM_SPDM_RTEM",          0x00082000, 0x00000318 },
    { "QDSS_QDSS_SPDM_SPDM_SPDM_SPDM_SREG",          0x00084000, 0x00000120 },
    { "QDSS_QDSS_SPDM_SPDM_SPDM_APU32Q2N7S1V0_1_CL36", 0x00086000, 0x00001080 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_LPASS[] =
{
    { "LPASS_QDSP6V65SS",                            0x00400000, 0x00100000 },
    { "LPASS_QDSP6V67SS",                            0x00400000, 0x00100000 },
    { "LPASS_QDSP6V67SS_PUBLIC",                     0x00400000, 0x00020000 },
    { "LPASS_QDSP6V67SS_PUB",                        0x00400000, 0x00010000 },
    { "LPASS_QDSP6SS_QDSP6V67SS_PLL",                0x00410000, 0x00010000 },
    { "LPASS_QDSP6V67SS_PRIVATE",                    0x00480000, 0x00080000 },
    { "LPASS_QDSP6V67SS_CSR",                        0x00480000, 0x0000d000 },
    { "LPASS_QDSP6V67SS_L2VIC",                      0x00490000, 0x00001000 },
    { "LPASS_QDSP6SS_QDSP6SS_QTMR_AC",               0x004a0000, 0x00001000 },
    { "LPASS_QDSP6SS_QTMR_F0_0",                     0x004a1000, 0x00001000 },
    { "LPASS_QDSP6SS_QTMR_F1_1",                     0x004a2000, 0x00001000 },
    { "LPASS_QDSP6SS_QTMR_F2_2",                     0x004a3000, 0x00001000 },
    { "LPASS_QDSP6SS_QDSP6V67SS_RSCC",               0x004b0000, 0x00010000 },
    { "LPASS_QDSP6SS_RSCC_RSCC_RSC",                 0x004b0000, 0x00010000 },
    { "LPASS_AUD_LPASS_LPAIF_AUD",                   0x00500000, 0x00029000 },
    { "LPASS_AUD_LPA_IF",                            0x00500000, 0x00029000 },
    { "LPASS_AUD_LPASS_VMIDMT_AUD",                  0x00529000, 0x00001000 },
    { "LPASS_AUD_LPASS_XPU_AUD",                     0x0052a000, 0x00001200 },
    { "AUDIO_CC",                                    0x00540000, 0x00030000 },
    { "LPASS_AUDIO_CC_LPASS_AUDIO_CC_REG",           0x00540000, 0x00030000 },
    { "LPASS_AUD_SB_LPASS_XPU_AUD_SB",               0x0057e000, 0x00001200 },
    { "LPASS_AUD_SB_AUD",                            0x00580000, 0x00080000 },
    { "LPASS_AUD_SB_SLIMBUS_BAM_LITE",               0x00580000, 0x00024000 },
    { "LPASS_AUD_SB_BAM",                            0x00584000, 0x00020000 },
    { "LPASS_AUD_SB_VMIDMT",                         0x00580000, 0x00001000 },
    { "LPASS_AUD_SLIMBUS",                           0x005c0000, 0x0002c000 },
    { "LPASS_RX_RX_MACRO",                           0x00600000, 0x00001000 },
    { "LPASS_RX_RX_TOP",                             0x00600000, 0x000000c0 },
    { "LPASS_RX_RX_CLK_RST_CTRL",                    0x00600100, 0x00000020 },
    { "LPASS_RX_CDC_SOFTCLIP_CDC_SOFTCLIP_CDC_SOFTCLIP", 0x00600140, 0x00000010 },
    { "LPASS_RX_CDC_RX_INP_MUX_CDC_RX_INP_MUX_CDC_RX_INP_MUX", 0x00600180, 0x00000070 },
    { "LPASS_RX_CDC_CLSH_CDC_CLSH_CDC_CLSH",         0x00600200, 0x00000060 },
    { "LPASS_RX_CDC_BCL",                            0x00600280, 0x000000c0 },
    { "LPASS_RX_INTR_CTRL",                          0x00600340, 0x000000c0 },
    { "LPASS_RX_CDC_RX0",                            0x00600400, 0x00000060 },
    { "LPASS_RX_CDC_RX1",                            0x00600480, 0x00000060 },
    { "LPASS_RX_CDC_RX2",                            0x00600500, 0x00000050 },
    { "LPASS_RX_IDLE_DETECT",                        0x00600780, 0x00000020 },
    { "LPASS_RX_CDC_COMPANDER0",                     0x00600800, 0x00000020 },
    { "LPASS_RX_CDC_COMPANDER1",                     0x00600840, 0x00000020 },
    { "LPASS_RX_CDC_SIDETONE_IIR0",                  0x00600a00, 0x00000040 },
    { "LPASS_RX_CDC_SIDETONE_IIR1",                  0x00600a80, 0x00000040 },
    { "LPASS_RX_CDC_IIR_INP_MUX",                    0x00600b00, 0x00000020 },
    { "LPASS_RX_CDC_SIDETONE_SRC0",                  0x00600b40, 0x00000010 },
    { "LPASS_RX_CDC_SIDETONE_SRC1",                  0x00600b50, 0x00000010 },
    { "LPASS_RX_CDC_EC_REF_HQ0",                     0x00600c00, 0x00000020 },
    { "LPASS_RX_CDC_EC_REF_HQ1",                     0x00600c40, 0x00000020 },
    { "LPASS_RX_CDC_EC_REF_HQ2",                     0x00600c80, 0x00000020 },
    { "LPASS_RX_CDC_EC_ASRC0",                       0x00600d00, 0x00000030 },
    { "LPASS_RX_CDC_EC_ASRC1",                       0x00600d40, 0x00000030 },
    { "LPASS_RX_CDC_EC_ASRC2",                       0x00600d80, 0x00000030 },
    { "LPASS_RX_CDC_DSD0",                           0x00600f00, 0x00000040 },
    { "LPASS_RX_CDC_DSD1",                           0x00600f80, 0x00000040 },
    { "LPASS_RX_SWR_MSTR_RX_SWR_RX",                 0x00610000, 0x00010000 },
    { "LPASS_RX_SWR_MSTR_RX_SOUNDWIRE_MASTER",       0x00610000, 0x00010000 },
    { "LPASS_TX_TX_MACRO",                           0x00620000, 0x00001000 },
    { "LPASS_TX_TX_CLK_RST_CTRL_TX_CLK_RST_CTRL_TX_CLK_RST_CTRL", 0x00620000, 0x00000020 },
    { "LPASS_TX_TX_TOP_CSR",                         0x00620080, 0x00000060 },
    { "LPASS_TX_TX_INP_MUX_TX_INP_MUX_TX_INP_MUX",   0x00620100, 0x00000060 },
    { "LPASS_TX_CDC_TX0",                            0x00620400, 0x00000040 },
    { "LPASS_TX_CDC_TX1",                            0x00620480, 0x00000040 },
    { "LPASS_TX_CDC_TX2",                            0x00620500, 0x00000040 },
    { "LPASS_TX_CDC_TX3",                            0x00620580, 0x00000040 },
    { "LPASS_AUDIOAUDIO_LPM",                        0x00660000, 0x00010000 },
    { "LPASS_RXTX_LPASS_VMIDMT_RXTX",                0x0067d000, 0x00001000 },
    { "LPASS_RXTX_LPASS_XPU_RXTX",                   0x0067e000, 0x00001200 },
    { "LPASS_RXTX_LPASS_LPAIF_RXTX",                 0x00680000, 0x00029000 },
    { "LPASS_RXTX_LPA_IF",                           0x00680000, 0x00029000 },
    { "LPASS_AUDIO_LPASS_AUDIO_CSR",                 0x006a9000, 0x00001000 },
    { "LPASS_AUDIO_AHBL_TIME",                       0x006aa000, 0x00001000 },
    { "LPASS_VA_LPAIF_VA",                           0x00700000, 0x00029000 },
    { "LPASS_VA_LPA_IF",                             0x00700000, 0x00029000 },
    { "LPASS_VA_VA_LPM",                             0x0072c000, 0x00003000 },
    { "LPASS_VA_MACRO",                              0x00730000, 0x00001000 },
    { "LPASS_VA_CLK_RST_CTRL_VA_CLK_RST_CTRL_VA_CLK_RST_CTRL", 0x00730000, 0x00000020 },
    { "LPASS_VA_TOP_CSR",                            0x00730080, 0x00000060 },
    { "LPASS_VA_INP_MUX",                            0x00730100, 0x00000060 },
    { "LPASS_CDC_TX0",                               0x00730400, 0x00000040 },
    { "LPASS_CDC_TX1",                               0x00730480, 0x00000040 },
    { "LPASS_VA_TIME",                               0x00731000, 0x00001000 },
    { "LPASS_VA_LPASS_VMIDMT_VA",                    0x00732000, 0x00001000 },
    { "LPASS_VA_LPASS_XPU_VA",                       0x00734000, 0x00001200 },
    { "LPASS_TX_SWR_MSTR_TX_SWR_TX",                 0x00740000, 0x00010000 },
    { "LPASS_TX_SWR_MSTR_TX_SOUNDWIRE_MASTER",       0x00740000, 0x00010000 },
    { "LPASS_MCC_LPASS_AON_CC",                      0x00780000, 0x00030000 },
    { "LPASS_LPASS_TLMM_CSR",                        0x007c0000, 0x00020000 },
    { "LPASS_LPASS_TCSR_REGS",                       0x007e0000, 0x00012000 },
    { "LPASS_AHBE_TIME",                             0x007f2000, 0x00001000 },
    { "LPASS_CX_VOLTAGE_SENSOR",                     0x007f3000, 0x00000100 },
    { "LPASS_MX_VOLTAGE_SENSOR",                     0x007f4000, 0x00000100 },
    { "LPASS_STM",                                   0x00800000, 0x00100000 },
    { "LPASS_LPASS_RSCC",                            0x00900000, 0x00010000 },
    { "LPASS_RSCC_RSCC_RSC",                         0x00900000, 0x00010000 },
    { "LPASS_Q6_QSM",                                0x00910000, 0x00003000 },
    { "LPASS_QOS_QOS_LPASS_GENERIC",                 0x00910000, 0x00000100 },
    { "LPASS_QOS_QOS_LPASS_DANGER",                  0x00910300, 0x00000200 },
    { "LPASS_QOS_QOS_LPASS_INTERRUPTS",              0x00911000, 0x00002000 },
    { "LPASS_Q6_MPU_MPU32Q2N7S1V0_12_CL36M35L11_AHB", 0x00920000, 0x00001600 },
    { "LPASS_MCC_LPASS_REG",                         0x00950000, 0x00010000 },
    { "SSC_LPASS_CORE",                              0x00a00000, 0x00300000 },
    { "SSC_LPM_SSC_LPM",                             0x00a00000, 0x00008000 },
    { "SSC_BUSTIMEOUT_BUS_TIMEOUT",                  0x00a08000, 0x00001000 },
    { "SSC_MPU_MPU32Q2N7S1V1_12_CL36M35L11_AHB",     0x00a90000, 0x00001600 },
    { "SSC_QUPV3_QUPV3_ID_2",                        0x00b00000, 0x00100000 },
    { "SSC_QUPV3_GSI_TOP",                           0x00b00000, 0x00060000 },
    { "SSC_QUPV3_GSI",                               0x00b04000, 0x00050000 },
    { "SSC_QUPV3_XPU3",                              0x00b00000, 0x00003000 },
    { "SSC_QUPV3_QUPV3_SE_WRAPPER",                  0x00b80000, 0x00020000 },
    { "SSC_QUPV3_SE0",                               0x00b80000, 0x00004000 },
    { "SSC_QUPV3_SE0_GENI4_CFG",                     0x00b80000, 0x00000100 },
    { "SSC_QUPV3_SE0_GENI4_IMAGE_REGS",              0x00b80100, 0x00000500 },
    { "SSC_QUPV3_SE0_GENI4_DATA",                    0x00b80600, 0x00000600 },
    { "SSC_QUPV3_SE0_QUPV3_SE_DMA",                  0x00b80c00, 0x00000400 },
    { "SSC_QUPV3_SE0_GENI4_IMAGE",                   0x00b81000, 0x00001000 },
    { "SSC_QUPV3_SE0_QUPV3_SEC",                     0x00b82000, 0x00001000 },
    { "SSC_QUPV3_SE1",                               0x00b84000, 0x00004000 },
    { "SSC_QUPV3_SE1_GENI4_CFG",                     0x00b84000, 0x00000100 },
    { "SSC_QUPV3_SE1_GENI4_IMAGE_REGS",              0x00b84100, 0x00000500 },
    { "SSC_QUPV3_SE1_GENI4_DATA",                    0x00b84600, 0x00000600 },
    { "SSC_QUPV3_SE1_QUPV3_SE_DMA",                  0x00b84c00, 0x00000400 },
    { "SSC_QUPV3_SE1_GENI4_IMAGE",                   0x00b85000, 0x00001000 },
    { "SSC_QUPV3_SE1_QUPV3_SEC",                     0x00b86000, 0x00001000 },
    { "SSC_QUPV3_SE2",                               0x00b88000, 0x00004000 },
    { "SSC_QUPV3_SE2_GENI4_CFG",                     0x00b88000, 0x00000100 },
    { "SSC_QUPV3_SE2_GENI4_IMAGE_REGS",              0x00b88100, 0x00000500 },
    { "SSC_QUPV3_SE2_GENI4_DATA",                    0x00b88600, 0x00000600 },
    { "SSC_QUPV3_SE2_QUPV3_SE_DMA",                  0x00b88c00, 0x00000400 },
    { "SSC_QUPV3_SE2_GENI4_IMAGE",                   0x00b89000, 0x00001000 },
    { "SSC_QUPV3_SE2_QUPV3_SEC",                     0x00b8a000, 0x00001000 },
    { "SSC_QUPV3_SE3",                               0x00b8c000, 0x00004000 },
    { "SSC_QUPV3_SE3_GENI4_CFG",                     0x00b8c000, 0x00000100 },
    { "SSC_QUPV3_SE3_GENI4_IMAGE_REGS",              0x00b8c100, 0x00000500 },
    { "SSC_QUPV3_SE3_GENI4_DATA",                    0x00b8c600, 0x00000600 },
    { "SSC_QUPV3_SE3_QUPV3_SE_DMA",                  0x00b8cc00, 0x00000400 },
    { "SSC_QUPV3_SE3_GENI4_IMAGE",                   0x00b8d000, 0x00001000 },
    { "SSC_QUPV3_SE3_QUPV3_SEC",                     0x00b8e000, 0x00001000 },
    { "SSC_QUPV3_SE4",                               0x00b90000, 0x00004000 },
    { "SSC_QUPV3_SE4_GENI4_CFG",                     0x00b90000, 0x00000100 },
    { "SSC_QUPV3_SE4_GENI4_IMAGE_REGS",              0x00b90100, 0x00000500 },
    { "SSC_QUPV3_SE4_GENI4_DATA",                    0x00b90600, 0x00000600 },
    { "SSC_QUPV3_SE4_QUPV3_SE_DMA",                  0x00b90c00, 0x00000400 },
    { "SSC_QUPV3_SE4_GENI4_IMAGE",                   0x00b91000, 0x00001000 },
    { "SSC_QUPV3_SE4_QUPV3_SEC",                     0x00b92000, 0x00001000 },
    { "SSC_QUPV3_SE5",                               0x00b94000, 0x00004000 },
    { "SSC_QUPV3_SE5_GENI4_CFG",                     0x00b94000, 0x00000100 },
    { "SSC_QUPV3_SE5_GENI4_IMAGE_REGS",              0x00b94100, 0x00000500 },
    { "SSC_QUPV3_SE5_GENI4_DATA",                    0x00b94600, 0x00000600 },
    { "SSC_QUPV3_SE5_QUPV3_SE_DMA",                  0x00b94c00, 0x00000400 },
    { "SSC_QUPV3_SE5_GENI4_IMAGE",                   0x00b95000, 0x00001000 },
    { "SSC_QUPV3_SE5_QUPV3_SEC",                     0x00b96000, 0x00001000 },
    { "SSC_QUPV3_SE6",                               0x00b98000, 0x00004000 },
    { "SSC_QUPV3_SE6_GENI4_CFG",                     0x00b98000, 0x00000100 },
    { "SSC_QUPV3_SE6_GENI4_IMAGE_REGS",              0x00b98100, 0x00000500 },
    { "SSC_QUPV3_SE6_GENI4_DATA",                    0x00b98600, 0x00000600 },
    { "SSC_QUPV3_SE6_QUPV3_SE_DMA",                  0x00b98c00, 0x00000400 },
    { "SSC_QUPV3_SE6_GENI4_IMAGE",                   0x00b99000, 0x00001000 },
    { "SSC_QUPV3_SE6_QUPV3_SEC",                     0x00b9a000, 0x00001000 },
    { "SSC_QUPV3_SE7",                               0x00b9c000, 0x00004000 },
    { "SSC_QUPV3_SE7_GENI4_CFG",                     0x00b9c000, 0x00000100 },
    { "SSC_QUPV3_SE7_GENI4_IMAGE_REGS",              0x00b9c100, 0x00000500 },
    { "SSC_QUPV3_SE7_GENI4_DATA",                    0x00b9c600, 0x00000600 },
    { "SSC_QUPV3_SE7_QUPV3_SE_DMA",                  0x00b9cc00, 0x00000400 },
    { "SSC_QUPV3_SE7_GENI4_IMAGE",                   0x00b9d000, 0x00001000 },
    { "SSC_QUPV3_SE7_QUPV3_SEC",                     0x00b9e000, 0x00001000 },
    { "SSC_QUPV3_QUPV3_COMMON",                      0x00bc0000, 0x00002000 },
    { "SSC_QUPV3_VMIDMT_SMR_48_SSD6_SID6_MA48_SP48_36", 0x00bc6000, 0x00001000 },
    { "SSC_SSC_SLAVE_AHB_DECODER",                   0x00c00000, 0x00080000 },
    { "SSC_SCC",                                     0x00c00000, 0x00030000 },
    { "SSC_SCC_SCC_SCC_REG",                         0x00c00000, 0x00030000 },
    { "SSC_CSR",                                     0x00c30000, 0x00010000 },
    { "SSC_TLMM_CSR",                                0x00c40000, 0x00020000 },
    { "SSC_AHBE",                                    0x00c60000, 0x00001000 },
    { "SSC_AHBE_CSR",                                0x00c60000, 0x00000030 },
    { "LPASS_AON_HM",                                0x00750000, 0x00014100 },
    { "LPASS_AUDIO_AUDIO_PDC",                       0x00750000, 0x00010000 },
    { "LPASS_AUDIO_AUDIO_PDC_SEQ_MEM",               0x00760000, 0x00000100 },
    { "LPASS_AUDIO_LPASSMX_VDD_LPASSMX_APM",         0x00761000, 0x00000100 },
    { "LPASS_AUDIO_AUDIO_LPASS_PDC_GLOBAL",          0x00762000, 0x00001000 },
    { "LPASS_LPASS_AON_HM_CLK",                      0x00763000, 0x00001000 },
    { "LPASS_LPASS_AON_HM_WDOG",                     0x00764000, 0x00001000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_TURING[] =
{
    { "TURING_CC",                                   0x00000000, 0x00030000 },
    { "TURING_CC_REG",                               0x00000000, 0x00030000 },
    { "TURING_TCSR",                                 0x00080000, 0x0000f000 },
    { "TURING_QSM_Q6",                               0x000a0000, 0x00003000 },
    { "TURING_QOS_QOS_TURING_GENERIC",               0x000a0000, 0x00000100 },
    { "TURING_QOS_QOS_TURING_DEBUG",                 0x000a0100, 0x00000200 },
    { "TURING_QOS_QOS_TURING_DANGER",                0x000a0300, 0x00000200 },
    { "TURING_QOS_QOS_TURING_HEALTH",                0x000a0500, 0x00000100 },
    { "TURING_QOS_QOS_TURING_INTERRUPTS",            0x000a1000, 0x00002000 },
    { "TURING_AHBE_TIME",                            0x000b7000, 0x00001000 },
    { "TURING_QDSP6V67SS",                           0x00300000, 0x00100000 },
    { "TURING_QDSP6V67SS_PUBLIC",                    0x00300000, 0x00020000 },
    { "TURING_QDSP6V67SS_PUB",                       0x00300000, 0x00010000 },
    { "TURING_QDSP6SS_QDSP6V67SS_PLL",               0x00310000, 0x00010000 },
    { "TURING_QDSP6V67SS_PRIVATE",                   0x00380000, 0x00080000 },
    { "TURING_QDSP6V67SS_CSR",                       0x00380000, 0x0000d000 },
    { "TURING_QDSP6V67SS_L2VIC",                     0x00390000, 0x00001000 },
    { "TURING_QDSP6SS_QDSP6SS_QTMR_AC",              0x003a0000, 0x00001000 },
    { "TURING_QDSP6SS_QTMR_F0_0",                    0x003a1000, 0x00001000 },
    { "TURING_QDSP6SS_QTMR_F1_1",                    0x003a2000, 0x00001000 },
    { "TURING_QDSP6SS_QTMR_F2_2",                    0x003a3000, 0x00001000 },
    { "TURING_QDSP6SS_QDSP6V67SS_RSCC",              0x003b0000, 0x00010000 },
    { "TURING_QDSP6SS_RSCC_RSCC_RSC",                0x003b0000, 0x00010000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_SNOC_MSSNAV_MS_MPU_CFG[] =
{
    { "SNOC_MSS_NAV_MS_MPU_SNOC_MSSNAV_MS_MPU_CFG",  0x00000000, 0x00001400 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_SNOC_A2NOC_MS_MPU_CFG[] =
{
    { "SNOC_AGGRE_MS_MPU_SNOC_A2NOC_MS_MPU_CFG",     0x00000000, 0x00001800 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_SNOC_BOOTIMEM_SS_MPU_CFG[] =
{
    { "SNOC_BOOTIMEM_MS_MPU_SNOC_BOOTIMEM_SS_MPU_CFG", 0x00000000, 0x00001200 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_SYSTEM_IMEM[] =
{
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_BOOT_IMEM[] =
{
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_SMMU_500_APPS_REG_WRAPPER[] =
{
    { "APPS_MMU500_SMMU_APP",                        0x00000000, 0x00080000 },
    { "SMMU_SS_APPS_LOCAL",                          0x00180000, 0x00080000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_WCSS_WRAPPER[] =
{
    { "WCSS_ECAHB",                                  0x00000000, 0x00000400 },
    { "WCSS_ECAHB_TSLV",                             0x00010000, 0x00001000 },
    { "WCSS_SR",                                     0x00020000, 0x00020000 },
    { "WCSS_HM",                                     0x00080000, 0x00780000 },
    { "WCSS_HM_A_PMM_PMM_DEC",                       0x00080000, 0x0000033c },
    { "WCSS_HM_A_WCSS_WAHB_AHB_SS_WFSS_AHB_SS_DEC",  0x00100000, 0x00000400 },
    { "WCSS_HM_A_WCSS_WAHB_AHB_TSLV_WFSS_WAHB_AHB_TSLV", 0x00101000, 0x00001000 },
    { "WCSS_HM_A_NOC_CFG_WIFI_NOC",                  0x00180000, 0x00008000 },
    { "WCSS_HM_A_WCSS_CLK_CTL_WCSS_CC_REG_DEC",      0x001d0000, 0x00010000 },
    { "WCSS_HM_A_WIFI_APB_1",                        0x00200000, 0x00080000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_WMAC_TOP_REG_T0", 0x00200000, 0x00020000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_PDG_REG",  0x00210000, 0x00000400 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_TXDMA_REG", 0x00210400, 0x00000400 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_RXDMA_REG", 0x00210800, 0x00000800 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_MCMN_REG", 0x00211000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_RXPCU_REG", 0x00212000, 0x00004000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_TXPCU_REG", 0x00216000, 0x00004000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_AMPI_REG", 0x0021a000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_RXOLE_REG", 0x0021b000, 0x00000200 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_A_RXOLE_PARSER_MAC_RXOLE_PARSER_REG", 0x0021b200, 0x00000400 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_CCE_REG",  0x0021b600, 0x00000a00 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_TXOLE_REG", 0x0021c000, 0x00000400 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_A_TXOLE_PARSER_MAC_TXOLE_PARSER_REG", 0x0021c400, 0x00000c00 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_RRI_REG",  0x0021d000, 0x00002000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_CRYPTO_REG", 0x0021f000, 0x00000400 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_HWSCH_REG", 0x0021f400, 0x00000800 },
    { "WCSS_HM_A_WIFI_APB_1_A_WMAC_T0_MAC_MXI_REG",  0x0021fc00, 0x00000400 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE0_WFSS_CE_0_REG", 0x00240000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE1_WFSS_CE_1_REG", 0x00241000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE2_WFSS_CE_2_REG", 0x00242000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE3_WFSS_CE_3_REG", 0x00243000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE4_WFSS_CE_4_REG", 0x00244000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE5_WFSS_CE_5_REG", 0x00245000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE6_WFSS_CE_6_REG", 0x00246000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE7_WFSS_CE_7_REG", 0x00247000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE8_WFSS_CE_8_REG", 0x00248000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE9_WFSS_CE_9_REG", 0x00249000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE10_WFSS_CE_10_REG", 0x0024a000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE11_WFSS_CE_11_REG", 0x0024b000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE_COMMON_WRAPPER", 0x0024c000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_WFSS_CE_SECURE_WRAPPER", 0x0024d000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_MAC_CMN_PARSER_WFSS_CMN_PARSER_REG", 0x0024e000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_MAC_TRC_MAC_TRC_REG",  0x00250000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_1_A_CXC_TOP_CXC_TOP_REG",  0x00260000, 0x00002000 },
    { "WCSS_HM_A_WIFI_APB_1_A_CXC_TOP_CXC_BMH_REG",  0x00260000, 0x00000400 },
    { "WCSS_HM_A_WIFI_APB_1_A_CXC_TOP_CXC_LCMH_REG", 0x00260400, 0x00000400 },
    { "WCSS_HM_A_WIFI_APB_1_A_CXC_TOP_CXC_MCIBASIC_REG", 0x00260800, 0x00000200 },
    { "WCSS_HM_A_WIFI_APB_1_A_CXC_TOP_CXC_LMH_REG",  0x00260a00, 0x00000200 },
    { "WCSS_HM_A_WIFI_APB_1_A_CXC_TOP_CXC_SMH_REG",  0x00260c00, 0x00000200 },
    { "WCSS_HM_A_WIFI_APB_1_A_CXC_TOP_CXC_PMH_REG",  0x00260e00, 0x00000200 },
    { "WCSS_HM_A_WIFI_APB_1_A_WCSS_WAHB_APB_TSLV_WFSS_WAHB_APB_TSLV", 0x00272000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_2",                        0x002c0000, 0x00003000 },
    { "WCSS_HM_A_WIFI_APB_2_A_RFACTRL_CH0_RFACTRL_CH0_REG", 0x002c0000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_2_A_BBANA_RFACTRL_BBANA_RFACTRL_REG", 0x002c2000, 0x00001000 },
    { "WCSS_HM_WLANDAC_1",                           0x002c3000, 0x00000100 },
    { "WCSS_HM_A_WCSS_DBG",                          0x002d0000, 0x00020000 },
    { "WCSS_HM_A_WCSS_DBG_ROM_ROM_WCSS_DBG_DAPROM",  0x002d0000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_CSR_CSR_WCSS_DBG_CSR",     0x002d1000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_TSGEN_TSGEN_CXTSGEN",      0x002d2000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_TPDM_TPDM_TPDM_ATB64_GPRCLK_CMB40_DSB256_CSC0E9EC9D", 0x002d4000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_TPDM_TPDM_ATB64_GPRCLK_CMB40_DSB256_CSC0E9EC9D_SUB", 0x002d4280, 0x00000d80 },
    { "WCSS_HM_A_WCSS_DBG_TPDM_TPDM_ATB64_GPRCLK_CMB40_DSB256_CSC0E9EC9D_GPR", 0x002d4000, 0x0000027d },
    { "WCSS_HM_A_WCSS_DBG_TPDA_TPDA_TPDA_S1_W128_D8_M64_CS5CD79236", 0x002d5000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_FUN_FUN_CXATBFUNNEL_128W2SP", 0x002d6000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_ETFETB_ETFETB_CXTMC_F128W8K", 0x002d7000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_CTI0_CTI0_CSCTI",          0x002dc000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_CTI1_CTI1_CSCTI",          0x002dd000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_CTI2_CTI2_CSCTI",          0x002de000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_GPR_GPR_CXGPR_8M",         0x002ee000, 0x00001000 },
    { "WCSS_HM_A_WCSS_DBG_DSBMUX_DSBMUX_WCSS_DBG_DSBMUX", 0x002ef000, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_3",                        0x002f0000, 0x00110000 },
    { "WCSS_HM_A_WIFI_APB_3_A_WCMN_MAC_WCMN_REG",    0x002f0000, 0x00004000 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_BB_REG_MAP_T0", 0x00300000, 0x00060300 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_RXB_REG_MAP",  0x00300000, 0x00000048 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_AGC_REG_MAP",  0x00300100, 0x00000900 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_RXFE_REG_MAP", 0x00301900, 0x00000c00 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_TXTD_REG_MAP", 0x00302500, 0x00002000 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_TPC_REG_MAP",  0x00304500, 0x00001000 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_RFCNTL_REG_MAP", 0x00305500, 0x00000e00 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_RSFD_REG_MAP", 0x00340500, 0x00001400 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_SM_REG_MAP",   0x00346300, 0x00000200 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_TXBE_REG_MAP", 0x00346500, 0x00000800 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_SVD_REG_MAP",  0x0035e000, 0x00002000 },
    { "WCSS_HM_A_WIFI_APB_3_A_WFAC_T0_DEC_REG_MAP",  0x00360100, 0x00000200 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_A53SS[] =
{
    { "APCS_GIC_NOC",                                0x0011b000, 0x00000080 },
    { "APCS_GIC500_GICD",                            0x00200000, 0x00010000 },
    { "APCS_GIC500_GICM",                            0x00210000, 0x00010000 },
    { "APCS_ALIAS0_GIC500_GICR",                     0x00300000, 0x00020000 },
    { "APCS_ALIAS1_GIC500_GICR",                     0x00320000, 0x00020000 },
    { "APCS_ALIAS2_GIC500_GICR",                     0x00340000, 0x00020000 },
    { "APCS_ALIAS3_GIC500_GICR",                     0x00360000, 0x00020000 },
    { "APCS_ALIAS4_GIC500_GICR",                     0x00380000, 0x00020000 },
    { "APCS_ALIAS5_GIC500_GICR",                     0x003a0000, 0x00020000 },
    { "APCS_ALIAS6_GIC500_GICR",                     0x003c0000, 0x00020000 },
    { "APCS_ALIAS7_GIC500_GICR",                     0x003e0000, 0x00020000 },
    { "APCS_BANKED_APSS_ACS",                        0x00008000, 0x00001000 },
    { "APCS_ALIAS0_APSS_ACS",                        0x00188000, 0x00001000 },
    { "APCS_ALIAS1_APSS_ACS",                        0x00198000, 0x00001000 },
    { "APCS_ALIAS2_APSS_ACS",                        0x001a8000, 0x00001000 },
    { "APCS_ALIAS3_APSS_ACS",                        0x001b8000, 0x00001000 },
    { "APCS_ALIAS4_APSS_ACS",                        0x00088000, 0x00001000 },
    { "APCS_ALIAS5_APSS_ACS",                        0x00098000, 0x00001000 },
    { "APCS_ALIAS6_APSS_ACS",                        0x000a8000, 0x00001000 },
    { "APCS_ALIAS7_APSS_ACS",                        0x000b8000, 0x00001000 },
    { "ACTPM_WRAP",                                  0x00500000, 0x000b0000 },
    { "OSM_OSM_WRAPPER",                             0x00520000, 0x00020000 },
    { "OSM_TOP",                                     0x00520000, 0x00000800 },
    { "OSM_RAIL0_TOP",                               0x00520800, 0x00000800 },
    { "OSM_RAIL0_CLKDOM0_TOP",                       0x00521000, 0x00001400 },
    { "OSM_RAIL0_CLKDOM0_SEQ",                       0x00522400, 0x00000c00 },
    { "OSM_RAIL0_CLKDOM1_TOP",                       0x00523000, 0x00001400 },
    { "OSM_RAIL0_CLKDOM1_SEQ",                       0x00524400, 0x00000c00 },
    { "SILVER_CPRH_WRAPPER",                         0x00510000, 0x00004000 },
    { "SILVER_LLM_PRI_WRAPPER",                      0x00558000, 0x00008000 },
    { "SILVER_LLM_PRIVATE",                          0x00559000, 0x00000800 },
    { "SILVER_LLM_PRIVATE_LLM_PRIVATE_LMH_DCVS",     0x00559800, 0x00000401 },
    { "SILVER_LLM_PUB_WRAPPER",                      0x00550000, 0x00008000 },
    { "SILVER_LLM_PUBLIC",                           0x00550000, 0x00000800 },
    { "SILVER_LLM_PUBLIC_LLM_PUBLIC_LMH_DCVS_PUB",   0x00550800, 0x00000401 },
    { "APSS_APM_WRAP",                               0x00500000, 0x00001000 },
    { "APCS_ALIAS0_APSS_CFG",                        0x00110000, 0x00001000 },
    { "APCS_ALIAS0_APSS_GLB",                        0x00111000, 0x00001000 },
    { "APCS_CLUSTER0_ACD",                           0x00114800, 0x00000800 },
    { "APCLUS0_L2_SAW4_1_1_HMSS_CPU_WRAPPER_L2",     0x00112000, 0x00001000 },
    { "APCLUS0_L2_SAW4_1_1_SPM",                     0x00112000, 0x00000800 },
    { "APCLUS0_L2_SAW4_1_1_AVS",                     0x00112800, 0x00000400 },
    { "APCLUS0_L2_SAW4_1_1_STS",                     0x00112c00, 0x00000400 },
    { "APCS_BANKED_SAW4_1_1_HMSS_CPU_WRAPPER",       0x00009000, 0x00001000 },
    { "APCS_BANKED_SAW4_1_1_SPM",                    0x00009000, 0x00000800 },
    { "APCS_BANKED_SAW4_1_1_AVS",                    0x00009800, 0x00000400 },
    { "APCS_BANKED_SAW4_1_1_STS",                    0x00009c00, 0x00000400 },
    { "APCS_ALIAS0_SAW4_1_1_HMSS_CPU_WRAPPER",       0x00189000, 0x00001000 },
    { "APCS_ALIAS0_SAW4_1_1_SPM",                    0x00189000, 0x00000800 },
    { "APCS_ALIAS0_SAW4_1_1_AVS",                    0x00189800, 0x00000400 },
    { "APCS_ALIAS0_SAW4_1_1_STS",                    0x00189c00, 0x00000400 },
    { "APCS_ALIAS1_SAW4_1_1_HMSS_CPU_WRAPPER",       0x00199000, 0x00001000 },
    { "APCS_ALIAS1_SAW4_1_1_SPM",                    0x00199000, 0x00000800 },
    { "APCS_ALIAS1_SAW4_1_1_AVS",                    0x00199800, 0x00000400 },
    { "APCS_ALIAS1_SAW4_1_1_STS",                    0x00199c00, 0x00000400 },
    { "APCS_ALIAS2_SAW4_1_1_HMSS_CPU_WRAPPER",       0x001a9000, 0x00001000 },
    { "APCS_ALIAS2_SAW4_1_1_SPM",                    0x001a9000, 0x00000800 },
    { "APCS_ALIAS2_SAW4_1_1_AVS",                    0x001a9800, 0x00000400 },
    { "APCS_ALIAS2_SAW4_1_1_STS",                    0x001a9c00, 0x00000400 },
    { "APCS_ALIAS3_SAW4_1_1_HMSS_CPU_WRAPPER",       0x001b9000, 0x00001000 },
    { "APCS_ALIAS3_SAW4_1_1_SPM",                    0x001b9000, 0x00000800 },
    { "APCS_ALIAS3_SAW4_1_1_AVS",                    0x001b9800, 0x00000400 },
    { "APCS_ALIAS3_SAW4_1_1_STS",                    0x001b9c00, 0x00000400 },
    { "APCS_ALIAS4_SAW4_1_1_HMSS_CPU_WRAPPER",       0x00089000, 0x00001000 },
    { "APCS_ALIAS4_SAW4_1_1_SPM",                    0x00089000, 0x00000800 },
    { "APCS_ALIAS4_SAW4_1_1_AVS",                    0x00089800, 0x00000400 },
    { "APCS_ALIAS4_SAW4_1_1_STS",                    0x00089c00, 0x00000400 },
    { "APCS_ALIAS5_SAW4_1_1_HMSS_CPU_WRAPPER",       0x00099000, 0x00001000 },
    { "APCS_ALIAS5_SAW4_1_1_SPM",                    0x00099000, 0x00000800 },
    { "APCS_ALIAS5_SAW4_1_1_AVS",                    0x00099800, 0x00000400 },
    { "APCS_ALIAS5_SAW4_1_1_STS",                    0x00099c00, 0x00000400 },
    { "APCS_ALIAS6_SAW4_1_1_HMSS_CPU_WRAPPER",       0x000a9000, 0x00001000 },
    { "APCS_ALIAS6_SAW4_1_1_SPM",                    0x000a9000, 0x00000800 },
    { "APCS_ALIAS6_SAW4_1_1_AVS",                    0x000a9800, 0x00000400 },
    { "APCS_ALIAS6_SAW4_1_1_STS",                    0x000a9c00, 0x00000400 },
    { "APCS_ALIAS7_SAW4_1_1_HMSS_CPU_WRAPPER",       0x000b9000, 0x00001000 },
    { "APCS_ALIAS7_SAW4_1_1_SPM",                    0x000b9000, 0x00000800 },
    { "APCS_ALIAS7_SAW4_1_1_AVS",                    0x000b9800, 0x00000400 },
    { "APCS_ALIAS7_SAW4_1_1_STS",                    0x000b9c00, 0x00000400 },
    { "APCS_C0_APSS_HF_PLL",                         0x00116000, 0x00001000 },
    { "APCS_CLUSTER0_APSS_HYP",                      0x0011a000, 0x00001000 },
    { "APCS_QTMR0_QTMR_AC",                          0x00120000, 0x00001000 },
    { "APCS_QTMR0_F0V1_QTMR_V1",                     0x00121000, 0x00001000 },
    { "APCS_QTMR0_F0V2_QTMR_V2",                     0x00122000, 0x00001000 },
    { "APCS_QTMR0_F1V1_QTMR_V1",                     0x00123000, 0x00001000 },
    { "APCS_QTMR0_F2V1_QTMR_V1",                     0x00124000, 0x00001000 },
    { "APCS_QTMR0_F3V1_QTMR_V1",                     0x00125000, 0x00001000 },
    { "APCS_QTMR0_F4V1_QTMR_V1",                     0x00126000, 0x00001000 },
    { "APCS_QTMR0_F5V1_QTMR_V1",                     0x00127000, 0x00001000 },
    { "APCS_QTMR0_F6V1_QTMR_V1",                     0x00128000, 0x00001000 },
    { "APCS_ALIAS1_APSS_CFG",                        0x00010000, 0x00001000 },
    { "APCS_ALIAS1_APSS_GLB",                        0x00011000, 0x00001000 },
    { "APCS_CLUSTER1_ACD",                           0x00014800, 0x00000800 },
    { "APCLUS1_L2_SAW4_1_1_HMSS_CPU_WRAPPER_L2",     0x00012000, 0x00001000 },
    { "APCLUS1_L2_SAW4_1_1_SPM",                     0x00012000, 0x00000800 },
    { "APCLUS1_L2_SAW4_1_1_AVS",                     0x00012800, 0x00000400 },
    { "APCLUS1_L2_SAW4_1_1_STS",                     0x00012c00, 0x00000400 },
    { "APCS_C1_APSS_HF_PERF_PLL",                    0x00016000, 0x00001000 },
    { "APCS_WDT_TMR1_APSS_WDT",                      0x00017000, 0x00001000 },
    { "APCS_CLUSTER1_APSS_HYP",                      0x0001a000, 0x00001000 },
    { "APCS_QTMR1_QTMR_AC",                          0x00020000, 0x00001000 },
    { "APCS_QTMR1_F0V1_QTMR_V1",                     0x00021000, 0x00001000 },
    { "APCS_QTMR1_F0V2_QTMR_V2",                     0x00022000, 0x00001000 },
    { "APCS_QTMR1_F1V1_QTMR_V1",                     0x00023000, 0x00001000 },
    { "APCS_QTMR1_F2V1_QTMR_V1",                     0x00024000, 0x00001000 },
    { "APCS_QTMR1_F3V1_QTMR_V1",                     0x00025000, 0x00001000 },
    { "APCS_QTMR1_F4V1_QTMR_V1",                     0x00026000, 0x00001000 },
    { "APCS_QTMR1_F5V1_QTMR_V1",                     0x00027000, 0x00001000 },
    { "APCS_QTMR1_F6V1_QTMR_V1",                     0x00028000, 0x00001000 },
    { "APCS_CCI_GLADIATOR_NOC",                      0x00100000, 0x0000dc00 },
    { "APCS_COMMON_APSS_SHARED",                     0x001d1000, 0x00001000 },
    { "CCI_SAW4_1_1_HMSS_CBF_PDW16_WRAPPER",         0x001d2000, 0x00001000 },
    { "CCI_SAW4_1_1_SPM",                            0x001d2000, 0x00000800 },
    { "CCI_SAW4_1_1_AVS",                            0x001d2800, 0x00000400 },
    { "CCI_SAW4_1_1_STS",                            0x001d2c00, 0x00000400 },
    { "CCI_SAW_APSS_CCI_REGS",                       0x001d4000, 0x00001000 },
    { "CCI_SAW_APSS_CCI_HYP_REGS",                   0x001d5000, 0x00001000 },
    { "APCS_COMMON_APSS_VS",                         0x001d6000, 0x00001000 },
    { "APSS_GIC500_GIC500_LEGACY",                   0x00400000, 0x00040000 },
    { NULL, 0, 0 }
};

static HWIOModuleType HWIOModules_PIMEM[] =
{
    { NULL, 0, 0 }
};

HWIOPhysRegionType HWIOBaseMap[] =
{
    {
        "BOOT_ROM",
        (DALSYSMemAddr)0x00100000,
        0x00100000,
        (DALSYSMemAddr)0x00100000,
        HWIOModules_BOOT_ROM
    },
    {
        "CORE_TOP_CSR",
        (DALSYSMemAddr)0x00300000,
        0x00100000,
        (DALSYSMemAddr)0x00300000,
        HWIOModules_CORE_TOP_CSR
    },
    {
        "TLMM",
        (DALSYSMemAddr)0x00400000,
        0x00c00000,
        (DALSYSMemAddr)0x00400000,
        HWIOModules_TLMM
    },
    {
        "CLK_CTL",
        (DALSYSMemAddr)0x01400000,
        0x00200000,
        (DALSYSMemAddr)0x01400000,
        HWIOModules_CLK_CTL
    },
    {
        "AHB2PHY_REFGENAHB2PHY_0",
        (DALSYSMemAddr)0x01600000,
        0x00004000,
        (DALSYSMemAddr)0x01600000,
        HWIOModules_AHB2PHY_REFGENAHB2PHY_0
    },
    {
        "AHB2PHY_USBAHB2PHY_1",
        (DALSYSMemAddr)0x01610000,
        0x00010000,
        (DALSYSMemAddr)0x01610000,
        HWIOModules_AHB2PHY_USBAHB2PHY_1
    },
    {
        "VSENSE_CONTROLLER",
        (DALSYSMemAddr)0x01640000,
        0x00001000,
        (DALSYSMemAddr)0x01640000,
        HWIOModules_VSENSE_CONTROLLER
    },
    {
        "CX_CPR3",
        (DALSYSMemAddr)0x01648000,
        0x00004000,
        (DALSYSMemAddr)0x01648000,
        HWIOModules_CX_CPR3
    },
    {
        "MX_CPR3",
        (DALSYSMemAddr)0x0164c000,
        0x00004000,
        (DALSYSMemAddr)0x0164c000,
        HWIOModules_MX_CPR3
    },
    {
        "QM_MPU_CFG_QM_MPU_WRAPPER",
        (DALSYSMemAddr)0x01874000,
        0x00001200,
        (DALSYSMemAddr)0x01874000,
        HWIOModules_QM_MPU_CFG_QM_MPU_WRAPPER
    },
    {
        "CNOC_MS_MPU_CFG",
        (DALSYSMemAddr)0x01878000,
        0x00002400,
        (DALSYSMemAddr)0x01878000,
        HWIOModules_CNOC_MS_MPU_CFG
    },
    {
        "CNOC_SNOC_MS_MPU_CFG",
        (DALSYSMemAddr)0x0187c000,
        0x00002000,
        (DALSYSMemAddr)0x0187c000,
        HWIOModules_CNOC_SNOC_MS_MPU_CFG
    },
    {
        "MDSP_MPU_CFG_MPU32Q2N7S1V0_16_CL36M35L12_AHB",
        (DALSYSMemAddr)0x0187e000,
        0x00001800,
        (DALSYSMemAddr)0x0187e000,
        HWIOModules_MDSP_MPU_CFG_MPU32Q2N7S1V0_16_CL36M35L12_AHB
    },
    {
        "SYSTEM_NOC",
        (DALSYSMemAddr)0x01880000,
        0x0005d080,
        (DALSYSMemAddr)0x01880000,
        HWIOModules_SYSTEM_NOC
    },
    {
        "CONFIG_NOC",
        (DALSYSMemAddr)0x01900000,
        0x00009200,
        (DALSYSMemAddr)0x01900000,
        HWIOModules_CONFIG_NOC
    },
    {
        "CRYPTO0_CRYPTO_TOP",
        (DALSYSMemAddr)0x01b00000,
        0x00040000,
        (DALSYSMemAddr)0x01b00000,
        HWIOModules_CRYPTO0_CRYPTO_TOP
    },
    {
        "SECURITY_CONTROL",
        (DALSYSMemAddr)0x01b40000,
        0x00010000,
        (DALSYSMemAddr)0x01b40000,
        HWIOModules_SECURITY_CONTROL
    },
    {
        "PRNG_CFG_PRNG_TOP",
        (DALSYSMemAddr)0x01b50000,
        0x00010000,
        (DALSYSMemAddr)0x01b50000,
        HWIOModules_PRNG_CFG_PRNG_TOP
    },
    {
        "RAMBLUR_PIMEM",
        (DALSYSMemAddr)0x01b60000,
        0x00008000,
        (DALSYSMemAddr)0x01b60000,
        HWIOModules_RAMBLUR_PIMEM
    },
    {
        "QM",
        (DALSYSMemAddr)0x01b80000,
        0x00004000,
        (DALSYSMemAddr)0x01b80000,
        HWIOModules_QM
    },
    {
        "CAMERA_RT_THROTTLE_THROTTLE_WRAPPER_1",
        (DALSYSMemAddr)0x01b88000,
        0x00001000,
        (DALSYSMemAddr)0x01b88000,
        HWIOModules_CAMERA_RT_THROTTLE_THROTTLE_WRAPPER_1
    },
    {
        "CAMERA_NRT_THROTTLE_THROTTLE_WRAPPER_1",
        (DALSYSMemAddr)0x01b89000,
        0x00001000,
        (DALSYSMemAddr)0x01b89000,
        HWIOModules_CAMERA_NRT_THROTTLE_THROTTLE_WRAPPER_1
    },
    {
        "MDSS_THROTTLE_THROTTLE_WRAPPER_1",
        (DALSYSMemAddr)0x01b8a000,
        0x00001000,
        (DALSYSMemAddr)0x01b8a000,
        HWIOModules_MDSS_THROTTLE_THROTTLE_WRAPPER_1
    },
    {
        "VIDEO_THROTTLE_THROTTLE_BWMON_WRAPPER_1",
        (DALSYSMemAddr)0x01b8b000,
        0x00001000,
        (DALSYSMemAddr)0x01b8b000,
        HWIOModules_VIDEO_THROTTLE_THROTTLE_BWMON_WRAPPER_1
    },
    {
        "GPU_THROTTLE_THROTTLE_BWMON_WRAPPER_1",
        (DALSYSMemAddr)0x01b8c000,
        0x00001000,
        (DALSYSMemAddr)0x01b8c000,
        HWIOModules_GPU_THROTTLE_THROTTLE_BWMON_WRAPPER_1
    },
    {
        "CDSP_THROTTLE_THROTTLE_BWMON_WRAPPER_1",
        (DALSYSMemAddr)0x01b8d000,
        0x00001000,
        (DALSYSMemAddr)0x01b8d000,
        HWIOModules_CDSP_THROTTLE_THROTTLE_BWMON_WRAPPER_1
    },
    {
        "APSS_THROTTLE_THROTTLE_BWMON_WRAPPER_1",
        (DALSYSMemAddr)0x01b8e000,
        0x00001000,
        (DALSYSMemAddr)0x01b8e000,
        HWIOModules_APSS_THROTTLE_THROTTLE_BWMON_WRAPPER_1
    },
    {
        "OCIMEM_WRAPPER_CSR",
        (DALSYSMemAddr)0x01bd0000,
        0x00006000,
        (DALSYSMemAddr)0x01bd0000,
        HWIOModules_OCIMEM_WRAPPER_CSR
    },
    {
        "QC_DCC_KAMORTA_12KB4LL",
        (DALSYSMemAddr)0x01be0000,
        0x00010000,
        (DALSYSMemAddr)0x01be0000,
        HWIOModules_QC_DCC_KAMORTA_12KB4LL
    },
    {
        "PMIC_ARB",
        (DALSYSMemAddr)0x01c00000,
        0x02800000,
        (DALSYSMemAddr)0x01c00000,
        HWIOModules_PMIC_ARB
    },
    {
        "MAPSS",
        (DALSYSMemAddr)0x04400000,
        0x00040000,
        (DALSYSMemAddr)0x04400000,
        HWIOModules_MAPSS
    },
    {
        "DDR_SS",
        (DALSYSMemAddr)0x0447d000,
        0x000a3000,
        (DALSYSMemAddr)0x0447d000,
        HWIOModules_DDR_SS
    },
    {
        "RPM_MSG_RAM",
        (DALSYSMemAddr)0x045f0000,
        0x00007000,
        (DALSYSMemAddr)0x045f0000,
        HWIOModules_RPM_MSG_RAM
    },
    {
        "RPM",
        (DALSYSMemAddr)0x04600000,
        0x00100000,
        (DALSYSMemAddr)0x04600000,
        HWIOModules_RPM
    },
    {
        "PERIPH_SS_PDM_PERPH_WEB",
        (DALSYSMemAddr)0x04700000,
        0x00004000,
        (DALSYSMemAddr)0x04700000,
        HWIOModules_PERIPH_SS_PDM_PERPH_WEB
    },
    {
        "PERIPH_SS_SDC1_SDCC5_TOP",
        (DALSYSMemAddr)0x04740000,
        0x00020000,
        (DALSYSMemAddr)0x04740000,
        HWIOModules_PERIPH_SS_SDC1_SDCC5_TOP
    },
    {
        "PERIPH_SS_SDC2_SDCC5_TOP",
        (DALSYSMemAddr)0x04780000,
        0x00020000,
        (DALSYSMemAddr)0x04780000,
        HWIOModules_PERIPH_SS_SDC2_SDCC5_TOP
    },
    {
        "UFS_MEM_UFS_2LANE_G3_REGS",
        (DALSYSMemAddr)0x04800000,
        0x00020000,
        (DALSYSMemAddr)0x04800000,
        HWIOModules_UFS_MEM_UFS_2LANE_G3_REGS
    },
    {
        "QUPV3_0_QUPV3_ID_3",
        (DALSYSMemAddr)0x04a00000,
        0x00100000,
        (DALSYSMemAddr)0x04a00000,
        HWIOModules_QUPV3_0_QUPV3_ID_3
    },
    {
        "USB3_PRI_USB30_PRIM",
        (DALSYSMemAddr)0x04e00000,
        0x00200000,
        (DALSYSMemAddr)0x04e00000,
        HWIOModules_USB3_PRI_USB30_PRIM
    },
    {
        "IPA_0_IPA_WRAPPER",
        (DALSYSMemAddr)0x05800000,
        0x00100000,
        (DALSYSMemAddr)0x05800000,
        HWIOModules_IPA_0_IPA_WRAPPER
    },
    {
        "GFX",
        (DALSYSMemAddr)0x05900000,
        0x000e0000,
        (DALSYSMemAddr)0x05900000,
        HWIOModules_GFX
    },
    {
        "VIDEO_SS_WRAPPER",
        (DALSYSMemAddr)0x05a00000,
        0x00200000,
        (DALSYSMemAddr)0x05a00000,
        HWIOModules_VIDEO_SS_WRAPPER
    },
    {
        "CAMSS_CAMERA",
        (DALSYSMemAddr)0x05c00000,
        0x00100000,
        (DALSYSMemAddr)0x05c00000,
        HWIOModules_CAMSS_CAMERA
    },
    {
        "MDSS",
        (DALSYSMemAddr)0x05e00000,
        0x00200000,
        (DALSYSMemAddr)0x05e00000,
        HWIOModules_MDSS
    },
    {
        "MSS_TOP",
        (DALSYSMemAddr)0x06000000,
        0x01000000,
        (DALSYSMemAddr)0x06000000,
        HWIOModules_MSS_TOP
    },
    {
        "QDSS_SOC_DBG",
        (DALSYSMemAddr)0x08000000,
        0x02000000,
        (DALSYSMemAddr)0x08000000,
        HWIOModules_QDSS_SOC_DBG
    },
    {
        "LPASS",
        (DALSYSMemAddr)0x0a000000,
        0x01000000,
        (DALSYSMemAddr)0x0a000000,
        HWIOModules_LPASS
    },
    {
        "TURING",
        (DALSYSMemAddr)0x0b000000,
        0x00800000,
        (DALSYSMemAddr)0x0b000000,
        HWIOModules_TURING
    },
    {
        "SNOC_MSSNAV_MS_MPU_CFG",
        (DALSYSMemAddr)0x0c000000,
        0x00001400,
        (DALSYSMemAddr)0x0c000000,
        HWIOModules_SNOC_MSSNAV_MS_MPU_CFG
    },
    {
        "SNOC_A2NOC_MS_MPU_CFG",
        (DALSYSMemAddr)0x0c002000,
        0x00001800,
        (DALSYSMemAddr)0x0c002000,
        HWIOModules_SNOC_A2NOC_MS_MPU_CFG
    },
    {
        "SNOC_BOOTIMEM_SS_MPU_CFG",
        (DALSYSMemAddr)0x0c006000,
        0x00001200,
        (DALSYSMemAddr)0x0c006000,
        HWIOModules_SNOC_BOOTIMEM_SS_MPU_CFG
    },
    {
        "SYSTEM_IMEM",
        (DALSYSMemAddr)0x0c100000,
        0x0002a000,
        (DALSYSMemAddr)0x0c100000,
        HWIOModules_SYSTEM_IMEM
    },
    {
        "BOOT_IMEM",
        (DALSYSMemAddr)0x0c200000,
        0x00180000,
        (DALSYSMemAddr)0x0c200000,
        HWIOModules_BOOT_IMEM
    },
    {
        "SMMU_500_APPS_REG_WRAPPER",
        (DALSYSMemAddr)0x0c600000,
        0x00200000,
        (DALSYSMemAddr)0x0c600000,
        HWIOModules_SMMU_500_APPS_REG_WRAPPER
    },
    {
        "WCSS_WRAPPER",
        (DALSYSMemAddr)0x0c800000,
        0x00800000,
        (DALSYSMemAddr)0x0c800000,
        HWIOModules_WCSS_WRAPPER
    },
    {
        "A53SS",
        (DALSYSMemAddr)0x0f000000,
        0x00800000,
        (DALSYSMemAddr)0x0f000000,
        HWIOModules_A53SS
    },
    {
        "PIMEM",
        (DALSYSMemAddr)0x10000000,
        0x04000000,
        (DALSYSMemAddr)0x10000000,
        HWIOModules_PIMEM
    },
    { NULL, 0, 0, 0, NULL }
};


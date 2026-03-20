/*=======================================================================*//**
 * @file        qusb_phy_settings.c
 * @author:     kameya
 * @date        19-Jan-2016
 *
 * @brief       QUSB (Qualcomm High-Speed USB) High Speed(HS) and 
 *              Super Speed (SS) PHY settings.
 *
 * @details     This file contains settings of the HS PHY.
 *
 * @note        
 *
 * 
*//*========================================================================*/
//============================================================================
/**
  Copyright (c) 2016-2018 Qualcomm Technologies, Inc. All rights reserved.
  Portions Copyright (c) 2007 - 2013 Intel Corporation. All rights reserved.<BR>
  This program and the accompanying materials
  are licensed and made available under the terms and conditions of the BSD License
  which accompanies this distribution.  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.php
  
  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.
 */
//============================================================================
// ===========================================================================
// 
//                            EDIT HISTORY FOR FILE
//   This section contains comments describing changes made to the module.
//   Notice that changes are listed in reverse chronological order.
// 
// 
// when          who     what, where, why
// ----------   -----    ----------------------------------------------------------
// 2017-06-06    pm      Updated SS Phy sequence for primary port from Latest HPG 
// 2017-04-26    amitg   Updated QUSB2 Phy confirguration for Host mode low speed devices
// 2017-03-30    pm      Added Configuration for Secondary Core
// 2016-01-19    kameya  First Draft
// 
// ===========================================================================

//----------------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------------
#include "comdef.h" // basic types as byte word uint32 etc
#include "../../Include/HalusbHWIO.h"

#include "qusb_dci_common.h"

//----------------------------------------------------------------------------
// Static Variable Definitions
//----------------------------------------------------------------------------

//============================================================================
// QUSB High-Speed Primary PHY Configuration Array
//============================================================================

ALIGN(4)
static const uint32 qusb_dci_hs_phy_cfg_address[QUSB_DCI_HS_PHY_CFG_ARRAY_ENTRY_CNT] = 
{
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE1_ADDR,                       // 00  : (0xC8)
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE2_ADDR,                       // 01  : (0xB3)
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE3_ADDR,                       // 02  : (0x83)
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE4_ADDR,                       // 03  : (0xC0)
  //---------------------------------------------------------------------------
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TEST2_ADDR,                       // 04  : (0x14)
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_TUNE_ADDR,                         // 05  : (0x30)
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_USER_CTL1_ADDR,                    // 06  : (0x79)
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_USER_CTL2_ADDR,                    // 07  : (0x21)
  //---------------------------------------------------------------------------
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE5_ADDR,                       // 08  : (0x00)
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_PWR_CTL_ADDR,                      // 09  : (0x00)
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_AUTOPGM_CTL1_ADDR,                 // 10  : (0x9F)
  QUSB_HWIO_ADDR_END,                                                // 11  : (0x00)
};

static const uint8 qusb_dci_hs_phy_cfg_value[QUSB_DCI_HS_PHY_CFG_ARRAY_ENTRY_CNT] = 
{
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE1_ADDR,                      00  */ (0xC8),
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE2_ADDR,                      01  */ (0xB3),
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE3_ADDR,                      02  */ (0x83),
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE4_ADDR,                      03  */ (0xC0),
  //---------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TEST2_ADDR,                      04  */ (0x14),
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_TUNE_ADDR,                        05  */ (0x30),
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_USER_CTL1_ADDR,                   06  */ (0x79),
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_USER_CTL2_ADDR,                   07  */ (0x21),
  //----------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE5_ADDR,                      08  */ (0x00),
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_PWR_CTL_ADDR,                     09  */ (0x00),
  /* HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_AUTOPGM_CTL1_ADDR,                10 */ (0x9F),
  /* QUSB_HWIO_ADDR_END,                                               11 */ (0x00),
};


//============================================================================
// QUSB Super-Speed Primary PHY Configuration Array
//============================================================================

// Values according to SS QMP PHY spec. given out by PHY Team JULY 2017

ALIGN(4)
static const uint32 qusb_dci_ss_phy_cfg_address_common[QUSB_DCI_SS_PHY_COMMON_CFG_ARRAY_ENTRY_CNT] =
{
  QUSB_HWIO_ADDR_EMPTY,                                              // 000 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 001 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 002 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_POWER_DOWN_CONTROL_ADDR,                     // 003 : (0x01),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SYSCLK_EN_SEL_ADDR,                  // 004 : (0x14),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_BIAS_EN_CLKBUFLR_EN_ADDR,            // 005 : (0x08),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CLK_SELECT_ADDR,                     // 006 : (0x30),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SYS_CLK_CTRL_ADDR,                   // 007 : (0x06),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_EMPTY,                                              // 008 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_RESETSM_CNTRL_ADDR,                  // 009 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_RESETSM_CNTRL2_ADDR,                 // 010 : (0x08),
  QUSB_HWIO_ADDR_EMPTY,                                              // 011 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_BG_TRIM_ADDR,                        // 012 : (0x0F),
  QUSB_HWIO_ADDR_EMPTY,                                              // 013 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SVS_MODE_CLK_SEL_ADDR,               // 014 : (0x01),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_HSCLK_SEL_ADDR,                      // 015 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_EMPTY,                                              // 016 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_DEC_START_MODE0_ADDR,                // 017 : (0x82),
  QUSB_HWIO_ADDR_EMPTY,                                              // 018 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 019 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_DIV_FRAC_START1_MODE0_ADDR,          // 020 : (0x55),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_DIV_FRAC_START2_MODE0_ADDR,          // 021 : (0x55),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_DIV_FRAC_START3_MODE0_ADDR,          // 022 : (0x03),
  QUSB_HWIO_ADDR_EMPTY,                                              // 023 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CP_CTRL_MODE0_ADDR,                  // 024 : (0x0b),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_PLL_RCTRL_MODE0_ADDR,                // 025 : (0x16),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_PLL_CCTRL_MODE0_ADDR,                // 026 : (0x28),
  QUSB_HWIO_ADDR_EMPTY,                                              // 027 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_INTEGLOOP_GAIN0_MODE0_ADDR,          // 028 : (0x80),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_INTEGLOOP_GAIN1_MODE0_ADDR,          // 029 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CORECLK_DIV_ADDR,                    // 030 : (0x0A),
  QUSB_HWIO_ADDR_EMPTY,                                              // 031 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP1_MODE0_ADDR,                // 032 : (0x15),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP2_MODE0_ADDR,                // 033 : (0x34),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP3_MODE0_ADDR,                // 034 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 035 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP_EN_ADDR,                    // 036 : (0x00), 
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CORE_CLK_EN_ADDR,                    // 037 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 038 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 039 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP_CFG_ADDR,                   // 040 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_VCO_TUNE_MAP_ADDR,                   // 041 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_BG_TIMER_ADDR,                       // 042 : (0x0A),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_EN_CENTER_ADDR,                  // 043 : (0x01),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_PER1_ADDR,                       // 044 : (0x31),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_PER2_ADDR,                       // 045 : (0x01),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_ADJ_PER1_ADDR,                   // 046 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_ADJ_PER2_ADDR,                   // 047 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_EMPTY,                                              // 048 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 049 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_STEP_SIZE1_ADDR,                 // 050 : (0xDE),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_STEP_SIZE2_ADDR,                 // 051 : (0x07),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_PLL_IVCO_ADDR,                       // 052 : (0x0F),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CMN_CONFIG_ADDR,                     // 053 : (0x06),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_INTEGLOOP_INITVAL_ADDR,              // 054 : (0x80),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_BIAS_EN_CTRL_BY_PSM_ADDR,            // 055 : (0x01),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_FASTLOCK_FO_GAIN_ADDR,          // 056 : (0x0B),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_FASTLOCK_FO_GAIN_ADDR,          // 057 : (0x0B),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_PI_CONTROLS_ADDR,               // 058 : (0x80),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_PI_CONTROLS_ADDR,               // 059 : (0x80),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_FASTLOCK_COUNT_LOW_ADDR,        // 060 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_FASTLOCK_COUNT_LOW_ADDR,        // 061 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_FASTLOCK_COUNT_HIGH_ADDR,       // 062 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_FASTLOCK_COUNT_HIGH_ADDR,       // 063 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_FO_GAIN_ADDR,                   // 064 : (0x0A),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_FO_GAIN_ADDR,                   // 065 : (0x0A),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_SO_GAIN_ADDR,                   // 066 : (0x06),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_SO_GAIN_ADDR,                   // 067 : (0x06),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_EMPTY,                                              // 068 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 069 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_SO_SATURATION_AND_ENABLE_ADDR,  // 070 : (0x75),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_SO_SATURATION_AND_ENABLE_ADDR,  // 071 : (0x75),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_EQU_ADAPTOR_CNTRL2_ADDR,          // 072 : (0x02),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_EQU_ADAPTOR_CNTRL2_ADDR,          // 073 : (0x02),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_EQU_ADAPTOR_CNTRL3_ADDR,          // 074 : (0x4E),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_EQU_ADAPTOR_CNTRL3_ADDR,          // 075 : (0x4E),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_EMPTY,                                              // 076 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 077 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_EQU_ADAPTOR_CNTRL4_ADDR,          // 078 : (0x18),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_EQU_ADAPTOR_CNTRL4_ADDR,          // 079 : (0x18),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_EQ_OFFSET_ADAPTOR_CNTRL1_ADDR,    // 080 : (0x77),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_EQ_OFFSET_ADAPTOR_CNTRL1_ADDR,    // 081 : (0x77),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_OFFSET_ADAPTOR_CNTRL2_ADDR,       // 082 : (0x80),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_OFFSET_ADAPTOR_CNTRL2_ADDR,       // 083 : (0x80),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_VGA_CAL_CNTRL2_ADDR,                 // 084 : (0x0A),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_VGA_CAL_CNTRL2_ADDR,                 // 085 : (0x0A),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_SIGDET_CNTRL_ADDR,                   // 086 : (0x03),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_SIGDET_CNTRL_ADDR,                   // 087 : (0x03),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_SIGDET_DEGLITCH_CNTRL_ADDR,          // 088 : (0x16),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_SIGDET_DEGLITCH_CNTRL_ADDR,          // 089 : (0x16),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_SIGDET_ENABLES_ADDR,                 // 090 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_SIGDET_ENABLES_ADDR,                 // 091 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_MODE_00_ADDR,                     // 092 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_MODE_00_ADDR,                     // 093 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_HIGHZ_DRVR_EN_ADDR,                  // 094 : (0x10),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_HIGHZ_DRVR_EN_ADDR,                  // 095 : (0x10),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_RCV_DETECT_LVL_2_ADDR,               // 096: (0x12),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_RCV_DETECT_LVL_2_ADDR,               // 097 : (0x12),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_LANE_MODE_1_ADDR,                    // 098 : (0xC6),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_LANE_MODE_1_ADDR,                    // 099 : (0xC6),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_RES_CODE_LANE_OFFSET_TX_ADDR,        // 100 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_RES_CODE_LANE_OFFSET_TX_ADDR,        // 101 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_RES_CODE_LANE_OFFSET_RX_ADDR,        // 102 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_RES_CODE_LANE_OFFSET_RX_ADDR,        // 103 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_TXMGN_V0_ADDR,                               // 104 : (0x9F),
  QUSB_HWIO_ADDR_EMPTY,                                              // 105 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_TXDEEMPH_M6DB_V0_ADDR,                       // 106 : (0x17),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_TXDEEMPH_M3P5DB_V0_ADDR,                     // 107 : (0x0F),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_CNTRL2_ADDR,                             // 108 : (0x83),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_CNTRL1_ADDR,                             // 109 : (0x02),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_CNT_VAL_L_ADDR,                          // 110 : (0x09),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_CNT_VAL_H_TOL_ADDR,                      // 111 : (0xA2),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_MAN_CODE_ADDR,                           // 112 : (0x85),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_LOCK_DETECT_CONFIG1_ADDR,                    // 113 : (0xD1),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_LOCK_DETECT_CONFIG2_ADDR,                    // 114 : (0x1F),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_LOCK_DETECT_CONFIG3_ADDR,                    // 115 : (0x47),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RXEQTRAINING_WAIT_TIME_ADDR,                 // 116 : (0x75),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RXEQTRAINING_RUN_TIME_ADDR,                  // 117 : (0x13),
  QUSB_HWIO_ADDR_EMPTY,                                              // 118 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 119 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_LFPS_TX_ECSTART_EQTLOCK_ADDR,                // 120 : (0x86),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_PWRUP_RESET_DLY_TIME_AUXCLK_ADDR,            // 121 : (0x04),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_TSYNC_RSYNC_TIME_ADDR,                       // 122 : (0x44),
  QUSB_HWIO_ADDR_EMPTY,                                              // 123 : (0x00),
  //--------------------------------------------------------------------------------------
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RCVR_DTCT_DLY_P1U2_L_ADDR,                   // 124 : (0xE7),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RCVR_DTCT_DLY_P1U2_H_ADDR,                   // 125 : (0x03),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RCVR_DTCT_DLY_U3_L_ADDR,                     // 126 : (0x40),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RCVR_DTCT_DLY_U3_H_ADDR,                     // 127 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_EMPTY,                                              // 128 : (0x00),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RX_SIGDET_LVL_ADDR,                          // 129 : (0x88),
  HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_MISC_TYPEC_CTRL_ADDR,                        // 130 : (0x00),
  QUSB_HWIO_ADDR_EMPTY,                                              // 131 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 132 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 133 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 134 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 135 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 136 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 137 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 138 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 139 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 140 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 141 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 142 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 143 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 144 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 145 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 146 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 147 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 148 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 149 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 150 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 151 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 152 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 153 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 154 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 155 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 156 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 157 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 158 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 159 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 160 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 161 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 162 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 163 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 164 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 165 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 166 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 167 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 168 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 169 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 170 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 171 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 172 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 173 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 174 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 175 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 176 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 177 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 178 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 179 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 180 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 181 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 182 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 183 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 184 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 185 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 186 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 187 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 188 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 189 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 190 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 191 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 192 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 193 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 194 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 195 : (0x00),
  //--------------------------------------------------------------------------------------
  QUSB_HWIO_ADDR_END,                                                // 196 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 197 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 198 : (0x00),
  QUSB_HWIO_ADDR_END,                                                // 199 : (0x00),
};

ALIGN(4)
static const uint8 qusb_dci_ss_phy_cfg_value_common[QUSB_DCI_SS_PHY_COMMON_CFG_ARRAY_ENTRY_CNT] =
{
  /* QUSB_HWIO_ADDR_EMPTY,                                                       000  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                                       001  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                                       002  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_POWER_DOWN_CONTROL_ADDR,                    003  */(0x01),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SYSCLK_EN_SEL_ADDR,                 004  */(0x14),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_BIAS_EN_CLKBUFLR_EN_ADDR,           005  */(0x08),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CLK_SELECT_ADDR,                    006  */(0x30),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SYS_CLK_CTRL_ADDR,                  007  */(0x06),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_EMPTY,                                             008  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_RESETSM_CNTRL_ADDR,                 009  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_RESETSM_CNTRL2_ADDR,                010  */(0x08),
  /* QUSB_HWIO_ADDR_EMPTY,                                             011  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_BG_TRIM_ADDR,                       012  */(0x0F),
  /* QUSB_HWIO_ADDR_EMPTY,                                             013  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SVS_MODE_CLK_SEL_ADDR,              014  */(0x01),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_HSCLK_SEL_ADDR,                     015  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_EMPTY,                                             016  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_DEC_START_MODE0_ADDR,               017  */(0x82),
  /* QUSB_HWIO_ADDR_EMPTY,                                             018  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             019  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_DIV_FRAC_START1_MODE0_ADDR,         020  */(0x55),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_DIV_FRAC_START2_MODE0_ADDR,         021  */(0x55),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_DIV_FRAC_START3_MODE0_ADDR,         022  */(0x03),
  /* QUSB_HWIO_ADDR_EMPTY,                                             023  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CP_CTRL_MODE0_ADDR,                 024  */(0x0b),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_PLL_RCTRL_MODE0_ADDR,               025  */(0x16),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_PLL_CCTRL_MODE0_ADDR,               026  */(0x28),
  /* QUSB_HWIO_ADDR_EMPTY,                                             027  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_INTEGLOOP_GAIN0_MODE0_ADDR,         028  */(0x80),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_INTEGLOOP_GAIN1_MODE0_ADDR,         029  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CORECLK_DIV_ADDR,                   030  */(0x0A),
  /* QUSB_HWIO_ADDR_EMPTY,                                             031  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP1_MODE0_ADDR,               032  */(0x15),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP2_MODE0_ADDR,               033  */(0x34),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP3_MODE0_ADDR,               034  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             035  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP_EN_ADDR,                   036  */(0x00), 
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CORE_CLK_EN_ADDR,                   037  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             038  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             039  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_LOCK_CMP_CFG_ADDR,                  040  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_VCO_TUNE_MAP_ADDR,                  041  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_BG_TIMER_ADDR,                      042  */(0x0A),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_EN_CENTER_ADDR,                 043  */(0x01),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_PER1_ADDR,                      044  */(0x31),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_PER2_ADDR,                      045  */(0x01),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_ADJ_PER1_ADDR,                  046  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_ADJ_PER2_ADDR,                  047  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_EMPTY,                                             048  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             049  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_STEP_SIZE1_ADDR,                050  */(0xDE),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_SSC_STEP_SIZE2_ADDR,                051  */(0x07),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_PLL_IVCO_ADDR,                      052  */(0x0F),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_CMN_CONFIG_ADDR,                    053  */(0x06),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_INTEGLOOP_INITVAL_ADDR,             054  */(0x80),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_COM_BIAS_EN_CTRL_BY_PSM_ADDR,           055  */(0x01),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_FASTLOCK_FO_GAIN_ADDR,         056  */(0x0B),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_FASTLOCK_FO_GAIN_ADDR,         057  */(0x0B),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_PI_CONTROLS_ADDR,              058  */(0x80),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_PI_CONTROLS_ADDR,              059  */(0x80),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_FASTLOCK_COUNT_LOW_ADDR,       060  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_FASTLOCK_COUNT_LOW_ADDR,       061  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_FASTLOCK_COUNT_HIGH_ADDR,      062  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_FASTLOCK_COUNT_HIGH_ADDR,      063  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_FO_GAIN_ADDR,                  064  */(0x0A),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_FO_GAIN_ADDR,                  065  */(0x0A),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_SO_GAIN_ADDR,                  066  */(0x06),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_SO_GAIN_ADDR,                  067  */(0x06),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_EMPTY,                                             068  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             069  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_UCDR_SO_SATURATION_AND_ENABLE_ADDR, 070  */(0x75),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_UCDR_SO_SATURATION_AND_ENABLE_ADDR, 071  */(0x75),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_EQU_ADAPTOR_CNTRL2_ADDR,         072  */(0x02),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_EQU_ADAPTOR_CNTRL2_ADDR,         073  */(0x02),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_EQU_ADAPTOR_CNTRL3_ADDR,         074  */(0x4E),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_EQU_ADAPTOR_CNTRL3_ADDR,         075  */(0x4E),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_EMPTY,                                             076  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             077  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_EQU_ADAPTOR_CNTRL4_ADDR,         078  */(0x18),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_EQU_ADAPTOR_CNTRL4_ADDR,         079  */(0x18),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_EQ_OFFSET_ADAPTOR_CNTRL1_ADDR,   080  */(0x77),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_EQ_OFFSET_ADAPTOR_CNTRL1_ADDR,   081  */(0x77),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_OFFSET_ADAPTOR_CNTRL2_ADDR,      082  */(0x80),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_OFFSET_ADAPTOR_CNTRL2_ADDR,      083  */(0x80),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_VGA_CAL_CNTRL2_ADDR,                084  */(0x0A),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_VGA_CAL_CNTRL2_ADDR,                085  */(0x0A),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_SIGDET_CNTRL_ADDR,                  086  */(0x03),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_SIGDET_CNTRL_ADDR,                  087  */(0x03),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_SIGDET_DEGLITCH_CNTRL_ADDR,         088  */(0x16),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_SIGDET_DEGLITCH_CNTRL_ADDR,         089  */(0x16),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_SIGDET_ENABLES_ADDR,                090  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_SIGDET_ENABLES_ADDR,                091  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXA_RX_MODE_00_ADDR,                    092  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_RXB_RX_MODE_00_ADDR,                    093  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_HIGHZ_DRVR_EN_ADDR,                 094  */(0x10),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_HIGHZ_DRVR_EN_ADDR,                 095  */(0x10),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_RCV_DETECT_LVL_2_ADDR,              096  */(0x12),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_RCV_DETECT_LVL_2_ADDR,              097  */(0x12),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_LANE_MODE_1_ADDR,                   098  */(0xC6),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_LANE_MODE_1_ADDR,                   099  */(0xC6),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_RES_CODE_LANE_OFFSET_TX_ADDR,       100  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_RES_CODE_LANE_OFFSET_TX_ADDR,       101  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXA_RES_CODE_LANE_OFFSET_RX_ADDR,       102  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_QSERDES_TXB_RES_CODE_LANE_OFFSET_RX_ADDR,       103  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_TXMGN_V0_ADDR,                              104  */(0x9F),
  /* QUSB_HWIO_ADDR_EMPTY,                                             105  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_TXDEEMPH_M6DB_V0_ADDR,                      106  */(0x17),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_TXDEEMPH_M3P5DB_V0_ADDR,                    107  */(0x0F),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_CNTRL2_ADDR,                            108  */(0x83),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_CNTRL1_ADDR,                            109  */(0x02),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_CNT_VAL_L_ADDR,                         110  */(0x09),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_CNT_VAL_H_TOL_ADDR,                     111  */(0xA2),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_FLL_MAN_CODE_ADDR,                          112  */(0x85),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_LOCK_DETECT_CONFIG1_ADDR,                   113  */(0xD1),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_LOCK_DETECT_CONFIG2_ADDR,                   114  */(0x1F),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_LOCK_DETECT_CONFIG3_ADDR,                   115  */(0x47),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RXEQTRAINING_WAIT_TIME_ADDR,                116  */(0x75),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RXEQTRAINING_RUN_TIME_ADDR,                 117  */(0x13),
  /* QUSB_HWIO_ADDR_EMPTY,                                             118  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             119  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_LFPS_TX_ECSTART_EQTLOCK_ADDR,               120  */(0x86),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_PWRUP_RESET_DLY_TIME_AUXCLK_ADDR,           121  */(0x04),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_TSYNC_RSYNC_TIME_ADDR,                      122  */(0x44),
  /* QUSB_HWIO_ADDR_EMPTY,                                             123  */(0x00),
  //--------------------------------------------------------------------------------------
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RCVR_DTCT_DLY_P1U2_L_ADDR,                  124  */(0xE7),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RCVR_DTCT_DLY_P1U2_H_ADDR,                  125  */(0x03),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RCVR_DTCT_DLY_U3_L_ADDR,                    126  */(0x40),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RCVR_DTCT_DLY_U3_H_ADDR,                    127  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_EMPTY,                                             128  */(0x00),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_RX_SIGDET_LVL_ADDR,                         129  */(0x88),
  /* HWIO_AHB2PHY_USBUSB0_USB3PHY_PCS_MISC_TYPEC_CTRL_ADDR,                       130  */(0x00),
  /* QUSB_HWIO_ADDR_EMPTY,                                             131  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               132  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               133  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               134  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               135  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               136  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               137  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               138  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               139  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               140  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               141  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               142  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               143  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               144  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               145  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               146  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               147  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               148  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               149  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               150  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               151  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               152  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               153  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               154  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               155  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               156  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               157  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               158  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               159  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               160  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               161  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               162  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               163  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               164  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               165  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               166  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               167  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               168  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               169  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               170  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               171  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               172  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               173  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               174  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               175  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               176  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               177  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               178  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               179  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               180  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               181  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               182  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               183  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               184  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               185  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               186  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               187  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               188  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               189  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               190  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               191  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               192  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               193  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               194  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               195  */(0x00),
  //--------------------------------------------------------------------------------------
  /* QUSB_HWIO_ADDR_END,                                               196  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               197  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               198  */(0x00),
  /* QUSB_HWIO_ADDR_END,                                               199  */(0x00),
};




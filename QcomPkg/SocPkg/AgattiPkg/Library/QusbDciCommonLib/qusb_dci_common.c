/*=======================================================================*//**
 * @file        qusb_dci_common.c
 * @author:     kameya
 * @date        28-Dec-2015
 *
 * @brief       QUSB common parts of DCI shared by QusbFedlLib & QusbTargetLib.
 *
 * @details     This file contains the implementation of basic APIs to be used
 *              by both QusbTargetLib and QusbFedlLib
 *
 * @note        
 *
 * 
*//*========================================================================*/
//============================================================================
/**
  Copyright (c) 2015, 2017-2018, 2020-2021 Qualcomm Technologies, Inc. All rights reserved.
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
// 02/13/18      gk	 Port changes from boot.xf.2.0 and boot.xf.2.2
// 2017-02-02    pm      Add UsbSharedLib
// 2015-12-28    kameya  First Draft
// 
// ===========================================================================

//----------------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------------
#include "comdef.h"    // basic types as byte word uint32 etc
#include "busywait.h"  // busywait APIs
#include "DALSys.h"    // To get phy settings
#include "qusb_dci_common.h"
#include "HalusbHWIO.h"
#include "qusb_log.h"
#include "PlatformInfo.h"
#include "UsbSharedLib.h"
#include "pm_ldo.h"
#include "pm_gpio.h"
#include "DDIChipInfo.h"

#define QUSB_DCI_PMD8998_INDEX      (0)
#define PMIC_INDEX_FOR_GPIO         (0)

//defines for enabling the 1.5k pull up 
#define QUSB2PHY_PORT_UTMI_CTRL1_SUSPEND_N_EN     (HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_SUSPEND_N_BMSK)
#define QUSB2PHY_PORT_UTMI_CTRL1_TERM_SELECT_EN   (HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_TERM_SELECT_BMSK)
#define QUSB2PHY_PORT_UTMI_CTRL1_XCVR_SELECT_FS   (0x1 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_XCVR_SELECT_SHFT)
#define QUSB2PHY_PORT_UTMI_CTRL1_OP_MODE          (0x0 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_OP_MODE_SHFT)
#define QUSB2PHY_PORT_UTMI_CTRL1_OP_NON_MODE      (0x1 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_OP_MODE_SHFT)

#define QUSB_LINESTATE_CHECK_DELAY                (0x5)
#define QUSB_LINESTATE_CHECK_RETRY_CNT            (10000)  //50msec is the total wait time to deal with a bad cable

// ---------------------------------------------------------------------------
// EUD Tuning Parameter register table ++
// ---------------------------------------------------------------------------
#define DIV4(a)                         ((uint8)((a)>>2))
#define QUSB_DCI_EUD_PHY_REG_ARRAY_CNT  (14)

typedef struct 
{
  uint32  eud_addr_reg;
  uint8   phy_addr;
  uint32  eud_val_reg;
  uint8   phy_val;
} qusb_dci_eud_phy_reg_array_t;

static qusb_dci_eud_phy_reg_array_t qusb_dci_eud_phy_reg_array[QUSB_DCI_EUD_PHY_REG_ARRAY_CNT] =
{
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR00_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_POWERDOWN_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT00_ADDR, 0x23 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR01_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE1_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT01_ADDR, 0xC8 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR02_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE2_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT02_ADDR, 0xB3 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR03_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE3_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT03_ADDR, 0x83 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR04_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE4_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT04_ADDR, 0xC0 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR05_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TEST2_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT05_ADDR, 0x14 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR06_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_TUNE_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT06_ADDR, 0x30 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR07_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_USER_CTL1_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT07_ADDR, 0x79 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR08_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_USER_CTL2_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT08_ADDR, 0x21 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR09_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE5_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT09_ADDR, 0x00 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR10_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_PWR_CTL_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT10_ADDR, 0x00 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR11_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_AUTOPGM_CTL1_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT11_ADDR, 0x9F },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR12_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_POWERDOWN_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT12_ADDR, 0x22 },
  { HWIO_AHB2PHY_USBEUD_Q2_TUNE_ADR13_ADDR, DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_TEST_OFFS),
    HWIO_AHB2PHY_USBEUD_Q2_TUNE_DAT13_ADDR, 0x80 },
};
// ---------------------------------------------------------------------------
// EUD Tuning Parameter register table --
// ---------------------------------------------------------------------------

//============================================================================

/**
* @function  qusb_dci_get_platform
*
* @brief Read platforminfo from DAL API and cache it.
*
* @Note : None.
*
* @param None.
*
* @return None.
*
*/
//============================================================================
qusb_dci_platform_type qusb_dci_get_platform(void)
{
  static qusb_dci_platform_type qusb_platform = QUSB_DCI_PLATFORM_UNKNOWN;
  DalPlatformInfoPlatformType platform;

  if (qusb_platform == QUSB_DCI_PLATFORM_UNKNOWN)
  {
    platform = PlatformInfo_Platform();

    switch(platform)
    {
      case DALPLATFORMINFO_TYPE_RUMI:
      {
        qusb_platform = QUSB_DCI_PLATFORM_RUMI;
      }
      break;
      
      case DALPLATFORMINFO_TYPE_VIRTIO:
      {
        qusb_platform = QUSB_DCI_PLATFORM_VIRTIO;
      }
      break;

      default:
        qusb_platform = QUSB_DCI_PLATFORM_SILICON;
    }
  }

  return qusb_platform;
}



//============================================================================

/**
* @function  qusb_dci_delay_ms
*
* @brief Perform delay in milliseconds.
*
* @Note : The USB Timers can not be used before the core is initialized.
*
* @param milliseconds
*
* @return none
*
*/
//============================================================================
void qusb_dci_delay_ms(uint32 msecs)
{
  int counter;

  for (counter = 0; counter < msecs; counter++)
  {
    busywait(1000); // 1 ms
  }   
}


//============================================================================
/**
* @function  qusb_dci_delay_us
*
* @brief Perform delay in microseconds.
*
* @Note : The USB Timers can not be used before the core is initialized.
*
* @param microseconds
*
* @return none
*
*/
//============================================================================
void qusb_dci_delay_us(uint32 usecs)
{
  busywait( usecs );
}

// ===========================================================================
/**
 * @function    qusb_hs_phy_gcc_reset
 * 
 * @brief   API used for resetting High Speed QUSB2 PHY using GCC control
 *  
 * @details API is used for resetting High Speed QUSB2 PHY using GCC control
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void qusb_hs_phy_gcc_reset(void)
{
  HWIO_GCC_QUSB2PHY_PRIM_BCR_OUTM(HWIO_GCC_QUSB2PHY_PRIM_BCR_BLK_ARES_BMSK,(0x1 << HWIO_GCC_QUSB2PHY_PRIM_BCR_BLK_ARES_SHFT));

  qusb_dci_delay_us(100);

  HWIO_GCC_QUSB2PHY_PRIM_BCR_OUTM(HWIO_GCC_QUSB2PHY_PRIM_BCR_BLK_ARES_BMSK,(0x0 << HWIO_GCC_QUSB2PHY_PRIM_BCR_BLK_ARES_SHFT));
}

// ===========================================================================
/**
 * @function    qusb_dci_usb30_gcc_reset
 * 
 * @brief   API used for resetting the Link and PHYs using GCC control
 *  
 * @details This API is used for resetting the Link and PHYs using clock control 
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void qusb_dci_usb30_gcc_reset(boolean is_eud_active)
{
  
  /* Reset SNPS Link controller */
  HWIO_GCC_USB30_PRIM_BCR_OUTM(HWIO_GCC_USB30_PRIM_BCR_BLK_ARES_BMSK,(0x1 << HWIO_GCC_USB30_PRIM_BCR_BLK_ARES_SHFT));
  
  qusb_dci_delay_us(100);
  
  HWIO_GCC_USB30_PRIM_BCR_OUTM(HWIO_GCC_USB30_PRIM_BCR_BLK_ARES_BMSK,(0x0 << HWIO_GCC_USB30_PRIM_BCR_BLK_ARES_SHFT));
  
  /* Reset USB 2.0 and QMP (USB 3.0) PHYs */
  
  // SNPS Femto GCC RESET
  if (FALSE == is_eud_active)
  {
    HWIO_GCC_QUSB2PHY_PRIM_BCR_OUTM(HWIO_GCC_QUSB2PHY_PRIM_BCR_BLK_ARES_BMSK,(0x1 << HWIO_GCC_QUSB2PHY_PRIM_BCR_BLK_ARES_SHFT));
  }
  HWIO_GCC_USB3_PHY_PRIM_SP0_BCR_OUTM(HWIO_GCC_USB3_PHY_PRIM_SP0_BCR_BLK_ARES_BMSK,(0x1 << HWIO_GCC_USB3_PHY_PRIM_SP0_BCR_BLK_ARES_SHFT));
  HWIO_GCC_USB3PHY_PHY_PRIM_SP0_BCR_OUTM(HWIO_GCC_USB3PHY_PHY_PRIM_SP0_BCR_BLK_ARES_BMSK, (0x1 << HWIO_GCC_USB3PHY_PHY_PRIM_SP0_BCR_BLK_ARES_SHFT));

  qusb_dci_delay_us(100);

  HWIO_GCC_USB3PHY_PHY_PRIM_SP0_BCR_OUTM(HWIO_GCC_USB3PHY_PHY_PRIM_SP0_BCR_BLK_ARES_BMSK, (0x0 << HWIO_GCC_USB3PHY_PHY_PRIM_SP0_BCR_BLK_ARES_SHFT));
  HWIO_GCC_USB3_PHY_PRIM_SP0_BCR_OUTM(HWIO_GCC_USB3_PHY_PRIM_SP0_BCR_BLK_ARES_BMSK,(0x0 << HWIO_GCC_USB3_PHY_PRIM_SP0_BCR_BLK_ARES_SHFT));
  if (FALSE == is_eud_active)
  {
    HWIO_GCC_QUSB2PHY_PRIM_BCR_OUTM(HWIO_GCC_QUSB2PHY_PRIM_BCR_BLK_ARES_BMSK,(0x0 << HWIO_GCC_QUSB2PHY_PRIM_BCR_BLK_ARES_SHFT));
  }
  
  qusb_dci_delay_us(100);  

  return; 
}

// ===========================================================================
/**
 * @function    qusb_hs_phy_refclk_enable
 * 
 * @brief   This function will be used to enable / disable HS PHY reference clock.
 * 
 * @param  TRUE or FALSE depending on enable or disable.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void qusb_hs_phy_refclk_enable(boolean enable)
{
  // For future reference
}

// ===========================================================================
/**
 * @function    qusb_dci_select_utmi_clk
 * 
 * @brief   This is used for configuring the core to UTMI clock instead of pipe
 *          clock.  This needs to be called when there is no SS USB PHY.
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void qusb_dci_select_utmi_clk(void)
{
  qusb_error_log(QUSB_DCI_SELECT_UTMI_CLK_LOG, 0, 0);
  
  // If operating without SS PHY, follow this sequence to disable 
  // pipe clock requirement
  HWIO_USB3_PRI_GENERAL_CFG_OUTM(HWIO_USB3_PRI_GENERAL_CFG_PIPE_UTMI_CLK_DIS_BMSK,
    0x1 << HWIO_USB3_PRI_GENERAL_CFG_PIPE_UTMI_CLK_DIS_SHFT);
  
  qusb_dci_delay_us(100);
  
  HWIO_USB3_PRI_GENERAL_CFG_OUTM(HWIO_USB3_PRI_GENERAL_CFG_PIPE_UTMI_CLK_SEL_BMSK,
    0x1 << HWIO_USB3_PRI_GENERAL_CFG_PIPE_UTMI_CLK_SEL_SHFT);
  
  qusb_dci_delay_us(100);
  
  HWIO_USB3_PRI_GENERAL_CFG_OUTM(HWIO_USB3_PRI_GENERAL_CFG_PIPE3_PHYSTATUS_SW_BMSK,
    0x1 << HWIO_USB3_PRI_GENERAL_CFG_PIPE3_PHYSTATUS_SW_SHFT);
  
  qusb_dci_delay_us(100);
  
  HWIO_USB3_PRI_GENERAL_CFG_OUTM(HWIO_USB3_PRI_GENERAL_CFG_PIPE_UTMI_CLK_DIS_BMSK,
    0x0 << HWIO_USB3_PRI_GENERAL_CFG_PIPE_UTMI_CLK_DIS_SHFT);
}

// ===========================================================================
/**
 * @function    qusb_dci_hs_phy_update_hstx_trim
 * 
 * @brief   This function will update TUNE2 HSTX_TRIM register bits if feature is enabled.
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void qusb_dci_hs_phy_update_hstx_trim(void)
{
  // For future reference
}

// =============================================================================
/**
 * @function    qusb_dci_ahb2phy_cfg
 * 
 * @brief   Configures AHB2PHY read/write states to be 1 wait cycle each.
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// =============================================================================
void qusb_dci_ahb2phy_cfg(void)
{
  qusb_dci_delay_us(10);
  
  // Write 0x11 to AHB2PHY bridge CSR PERIPH_SS_AHB2PHY_TOP_CFG so that 
  // writes and reads to/from the PHY use one wait state.
  // This is essential to operate at nominal freq with lower CX rail voltages.
  // HAL_USB_WRITE (AHB2PHY_SOUTH_AHB2PHY_SOUTH_BASE, HWIO_AHB2PHY_SOUTH_AHB2PHY_SOUTH_AHB2PHY_TOP_CFG_OFFS, 0x11);
}

// ===========================================================================
/**
 * @function    qusb_hs_phy_init
 * 
 * @brief   API used to initialize the High Speed PHY.
 * 
 * @param   None.
 * 
 * @return  TRUE if PHY initializes successfully, FALSE otherwise.
 * 
 */
// ===========================================================================
boolean qusb_hs_phy_init(void)
{
  if (usb_shared_is_eud_active())
  {
    return TRUE;
  }
  return usb_shared_hs_phy_init();
}

// ===========================================================================
/**
 * @function    qusb_dci_dp_high
 * 
 * @brief   API used to set D+ high
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void qusb_dci_dp_high(void)
{
  uint32 enable_fs_xvr = 0x0;
   // Enable UTMI_TEST_MUX_SEL
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_OUTM(
    HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_UTMI_TEST_MUX_SEL_BMSK,
    0x1 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_UTMI_TEST_MUX_SEL_SHFT);

  //Disable the D+ Pull down 
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_OUTM(
    HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_DPPULLDOWN_BMSK, 
    (0x0 <<HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_DPPULLDOWN_SHFT ));
    

  // Enable the D- Pull down 
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_OUTM(
      HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_DMPULLDOWN_BMSK,
      (0x1 <<HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_DMPULLDOWN_SHFT));


  //Select the FS transceiver and enable the 1.5k pull-up. 
  enable_fs_xvr = (QUSB2PHY_PORT_UTMI_CTRL1_SUSPEND_N_EN | QUSB2PHY_PORT_UTMI_CTRL1_TERM_SELECT_EN | 
                   QUSB2PHY_PORT_UTMI_CTRL1_XCVR_SELECT_FS | QUSB2PHY_PORT_UTMI_CTRL1_OP_MODE); 

  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_OUT(enable_fs_xvr);
  
  
}
// ===========================================================================
/**
 * @function    qusb_dci_dp_default_state
 * 
 * @brief   API used to set D+ to default state
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void qusb_dci_dp_default_state(void)
{ 
  //disable the 1.5K Pull up resistor
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_OUT(
    HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_TERM_SELECT_BMSK);

  // Disable UTMI_TEST_MUX_SEL
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_OUTM(
    HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_UTMI_TEST_MUX_SEL_BMSK,
    0x0 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_UTMI_TEST_MUX_SEL_SHFT);
}
// ===========================================================================
/**
 * @function    qusb_dci_dp_gnd_check
 * 
 * @brief   API used to check if D+ is grounded.
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
boolean qusb_dci_dp_gnd_check(void)
{
  uint32 linestate = 0x0;
  int32 retries = 0x0;  

 
  qusb_dci_dp_high();  

  usb_shared_delay_us(20);

  do
  {
    //wait for 5 microseconds 
    qusb_dci_delay_us(QUSB_LINESTATE_CHECK_DELAY); 
    
    //read the linestate
    linestate = HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_STATUS_INM(
                    HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_STATUS_LINESTATE_BMSK);
    
    //if D+ is still high, then the device should not enter the EDL Mode 
    if(linestate != 0x0)
    {
      break; 
    }
    
    retries++;

  }while (retries < QUSB_LINESTATE_CHECK_RETRY_CNT);

  qusb_dci_dp_default_state();

  usb_shared_delay_us(20);

  if(linestate != 0x0)
  {
    qusb_error_log(DCI_SKIP_FEDL_LOG, 0, linestate);
    return FALSE;
  }

  //D+ is connected to the GND
  qusb_error_log(DCI_ENTER_FEDL_LOG, 0, linestate);
  return TRUE;
}


// ===========================================================================
/**
 * @function    qusb_dci_dp_toggle
 * 
 * @brief   API used to toggle D+ high then low for interval in milliseconds
 * 
 * @param   interval_ms   interval in milliseconds
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void qusb_dci_dp_toggle(uint32 interval_ms)
{
  qusb_dci_dp_high();

  usb_shared_delay_us(interval_ms * 1000);

  qusb_dci_dp_default_state();

  usb_shared_delay_us(20);
}

// =============================================================================
/**
 * @function    qusb_hs_phy_nondrive_cfg
 * 
 * @brief   Function used to configure High Speed PHY in non-drive mode.
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// =============================================================================
void qusb_hs_phy_nondrive_cfg(void)
{

  uint32 enable_fs_xvr = 0x0;

  //Disable the D+ Pull down 
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_OUTM(
    HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_DPPULLDOWN_BMSK, 
    (0x0 <<HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_DPPULLDOWN_SHFT ));
    

  // Disable the D- Pull down 
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_OUTM(
      HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_DMPULLDOWN_BMSK,
      (0x0 <<HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_DMPULLDOWN_SHFT));
  
  // Select the FS transceiver and put into non-drive mode
  // Putting phy to suspend as SUSPEND_N = 0 (power on default)
  enable_fs_xvr = (QUSB2PHY_PORT_UTMI_CTRL1_TERM_SELECT_EN
                   | QUSB2PHY_PORT_UTMI_CTRL1_XCVR_SELECT_FS
                   | QUSB2PHY_PORT_UTMI_CTRL1_OP_NON_MODE 
                   | QUSB2PHY_PORT_UTMI_CTRL1_SUSPEND_N_EN);

  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_OUT(enable_fs_xvr);

  // Enable UTMI_TEST_MUX_SEL
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_OUTM(
    HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_UTMI_TEST_MUX_SEL_BMSK,
    0x1 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_UTMI_TEST_MUX_SEL_SHFT);


  qusb_dci_delay_us(10);

  // Keep PHY in power down
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_POWERDOWN_OUTM(
    HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_POWERDOWN_POWER_DOWN_BMSK,
    (0x1 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_POWERDOWN_POWER_DOWN_SHFT));

  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_TEST_OUT(0x00);

#if 0 // No secondary PHY for Agatti
  //Power down the Secondary QUSB2 PHY to plug leakage
  //if (DalChipInfo_ChipFamily() == DALCHIPINFO_FAMILY_SDM660)
  {
    HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_OUTM(
	  HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_POWER_DOWN_BMSK,
	  (0x1 << HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_POWER_DOWN_SHFT));
  }
#endif
}


// ===========================================================================
/**
 * @function    qusb_dci_eud_phy_tune
 * 
 * @brief       This function will populate QUSB2PHY registers onto EUD mode 
 *              manager CSR.
 * 
 * @param   none.
 * 
 * @return  none.
 * 
 */
// ===========================================================================
void qusb_dci_eud_phy_tune(void)
{

  qusb_dci_eud_phy_reg_array_t *array         = NULL;
  uint32                        index         = 0;
  uint8                         hstx_trim_val = 0x0;

  for (; index < QUSB_DCI_EUD_PHY_REG_ARRAY_CNT; index++)
  {
    array = &(qusb_dci_eud_phy_reg_array[index]);

    // For TUNE1[HSTX_TRIM], read the fuse value and update the table
    if (DIV4(HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE2_OFFS) == array->phy_addr)
    {
      hstx_trim_val = 
        (HWIO_QFPROM_CORR_CALIB_ROW0_LSB_INM(HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HSTX_TRIM_LSB_BMSK) 
        >> HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HSTX_TRIM_LSB_SHFT);
      
      if(hstx_trim_val)
      {
        out_dword_masked_ns(&(array->phy_val),
          HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_TUNE2_UTM_HSTX_TRIM_BMSK,
          hstx_trim_val, 
          array->phy_val);
      }
    }
    
    out_dword(array->eud_addr_reg, array->phy_addr);
    out_dword(array->eud_val_reg, array->phy_val);
  }

  HWIO_AHB2PHY_USBEUD_PBUS_CTRL_EN_OUTM(HWIO_AHB2PHY_USBEUD_PBUS_CTRL_EN_PBUS_CTRL_EN_0_0_BMSK,
                    0x1 << HWIO_AHB2PHY_USBEUD_PBUS_CTRL_EN_PBUS_CTRL_EN_0_0_SHFT);

  /* TEST CODE to enable EUD ======================
  // Enable EUD immediately
  HWIO_EUD_EUD_EN2_OUTM(HWIO_EUD_EUD_EN2_EUD_EN2_BMSK,
                     1 << HWIO_EUD_EUD_EN2_EUD_EN2_SHFT);

  // Wait 10s
  for (index =0; index < 10; index++)
  {
    qusb_dci_delay_ms(1000);
    qusb_uart_log("waiting for eud to enumerate ....", index);
  }
  ================================================= **/

}


// ===========================================================================
/**
 * @function    qusb_dci_enable_usb2_ldo
 * 
 * @brief   This function will be used to turn ON the USB2 LDO
 * 
 * @param   None
 * 
 * @return  TRUE or FALSE depending on success or failure.
 * 
 */
// ===========================================================================
void qusb_dci_enable_usb2_ldo(boolean enable)
{ 
#if  !defined(BUILD_HOSTDL) && !defined(BUILD_EHOSTDL) && !defined(FEATURE_EMMCBLD)
  pm_err_flag_type  pm_err;
  pm_on_off_type    pm_on_off = PM_OFF;
  boolean           pm_gpio_on_off = FALSE;
  
  if (enable)
  {
    pm_on_off = PM_ON;
    pm_gpio_on_off = TRUE;
  }

  pm_err = PM_ERR_FLAG__SUCCESS;

  if (CHIPINFO_ID_QRB_AGATTI == DalChipInfo_ChipId())
  {
    /* 
     * For QRB210, explicitly vote for 3p1 eLDO resource for USB2PHY operation
     * Without this, USB2 would be unstable and FEDL path would always be triggered 
     * on booting up device with USB cable connected
     */
    pm_err = pm_gpio_enable(PMIC_INDEX_FOR_GPIO, PM_GPIO_9, pm_gpio_on_off);
    if (PM_ERR_FLAG__SUCCESS != pm_err)
    {
      qusb_uart_log("PMIC eLDO en failed", (uint32)pm_err);
    }
  }

  pm_err = pm_ldo_sw_enable(QUSB_DCI_PMD8998_INDEX, PM_LDO_15, pm_on_off, FALSE);

  if (PM_ERR_FLAG__SUCCESS != pm_err)
  {
    qusb_uart_log("3V LDO failed", (uint32)pm_err);
  }

  // Enable in case of debugging
  // qusb_uart_log("3V LDO", enable);
#else
  (void)enable;  // Suppress warning
#endif
}

uint32 qusb_dci_get_chip_serial_number(void)
{
  return HWIO_SERIAL_NUM_INM(HWIO_SERIAL_NUM_SERIAL_NUM_BMSK) >> HWIO_SERIAL_NUM_SERIAL_NUM_SHFT;
}

void qusb_dci_eud_update_serial_number(uint32 serial_num)
{
  // ID_0 is LSB
  HWIO_AHB2PHY_USBEUD_DEV_ID_0_OUT( (serial_num &  0x000000FF)       );
  HWIO_AHB2PHY_USBEUD_DEV_ID_1_OUT( (serial_num &  0x0000FF00) >> 8  );
  HWIO_AHB2PHY_USBEUD_DEV_ID_2_OUT( (serial_num &  0x00FF0000) >> 16 );
  HWIO_AHB2PHY_USBEUD_DEV_ID_3_OUT( (serial_num &  0xFF000000) >> 24 );
}


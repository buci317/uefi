/*=======================================================================*//**
 * @file        UsbSharedLibCharger.c
 * @author:     adithire
 * @date        03-Mar-2020
 *
 * @brief       USB charger detection implementation.
 *
 * @details     This file contains API's and Data Connect Detect sequence 
 *				for Charger detection.
 *
 * @note        
 *              Copyright 2020 QUALCOMM Technologies Incorporated.
 *              All Rights Reserved.
 *              Qualcomm Confidential and Proprietary
 * 
*//*========================================================================*/

// ===========================================================================
// 
//                            EDIT HISTORY FOR FILE
//   This section contains comments describing changes made to the module.
//   Notice that changes are listed in reverse chronological order.
// 
// 
// when          who     what, where, why
// ----------   -----    ----------------------------------------------------------
// 
// 
// ===========================================================================

//----------------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------------
#include "UsbSharedLib.h"
#include "HalusbHWIO.h"

//----------------------------------------------------------------------------
// Preprocessor Definitions and Constants
//----------------------------------------------------------------------------
//defines for enabling the 1.5k pull up 
#define QUSB2PHY_PORT_UTMI_CTRL1_SUSPEND_N_EN     (HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_SUSPEND_N_BMSK)
#define QUSB2PHY_PORT_UTMI_CTRL1_TERM_SELECT_EN   (HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_TERM_SELECT_BMSK)
#define QUSB2PHY_PORT_UTMI_CTRL1_XCVR_SELECT_FS   (0x1 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_XCVR_SELECT_SHFT)
#define QUSB2PHY_PORT_UTMI_CTRL1_OP_MODE          (0x0 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_OP_MODE_SHFT)
#define QUSB2PHY_PORT_UTMI_CTRL1_OP_NON_MODE      (0x1 << HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_OP_MODE_SHFT)


// ===========================================================================
/**
 * @function    usb_shared_charger_detect
 * 
 * @brief   This function contains the register update sequence for dcd and charger
 *          type detection.
 * 
 * @param   None
 *
 * 
 * @return  Chager Type String
 * 
 */
// ===========================================================================
qusb_err_flag_type usb_shared_charger_detect(qusb_chg_detect_type *chg_type)
{ 
  return QUSB_ERR_FLAG_FEATURE_NOT_SUPPORTED;
}

// ===========================================================================
/**
 * @function    usb_shared_charger_dcd_sequence
 * 
 * @brief   This contains the register update sequence for dcd and charger
 *          type detection.
 * 
 * @param   QC1: input value for PORT_QUICKCHARGE1_OUT
 * 			QC2: input value for PORT_QUICKCHARGE2_OUT
 *
 * @return  None.
 * 
 */
// ===========================================================================
void usb_shared_charger_dcd_sequence(uint8 QC1, uint8 QC2)
{ 
  return;

}


// ===========================================================================
/**
 * @function    usb_shared_dp_high
 * 
 * @brief   API used to set D+ to high
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void usb_shared_dp_high(void)
{
  // Set UTMI_PHY_CMN_CNTRL_OVERRIDE_EN
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_CMN_CTRL_OVERRIDE_EN_BMSK, 
    0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_CMN_CTRL_OVERRIDE_EN_SHFT);

  // Set UTMI_PHY_DATAPATH_CTRL_OVERRIDE_EN
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_DATAPATH_CTRL_OVERRIDE_EN_BMSK,
    0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_DATAPATH_CTRL_OVERRIDE_EN_SHFT);

  // Set OPMODE to normal i.e. 0x00
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_OPMODE_BMSK,
    0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_OPMODE_SHFT);

  // Set XCVRSEL and TERMSEL to FS.
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL1_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL1_XCVRSEL_BMSK,
    0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL1_XCVRSEL_SHFT);

  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_TERMSEL_BMSK,
    0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_TERMSEL_SHFT);  
}

// ===========================================================================
/**
 * @function    usb_shared_dp_default_state
 * 
 * @brief   API used to set D+ to default state
 * 
 * @param   None.
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void usb_shared_dp_default_state(void)
{ 
// Clear TERMSEL and XCVRSEL
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_TERMSEL_BMSK,
    0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_TERMSEL_SHFT);

  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL1_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL1_XCVRSEL_BMSK,
    0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL1_XCVRSEL_SHFT);

  // Clear UTMI_PHY_CMN_CTRL_OVERRIDE_EN
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_CMN_CTRL_OVERRIDE_EN_BMSK, 
    0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_CMN_CTRL_OVERRIDE_EN_SHFT);

  // Clear UTMI_PHY_DATAPATH_CTRL_OVERRIDE_EN
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_DATAPATH_CTRL_OVERRIDE_EN_BMSK,
    0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_DATAPATH_CTRL_OVERRIDE_EN_SHFT);
}

// ===========================================================================
/**
 * @function    usb_shared_dp_toggle
 * 
 * @brief   API used to toggle D+ high then low for interval in milliseconds
 * 
 * @param   interval_ms   interval in milliseconds
 * 
 * @return  None.
 * 
 */
// ===========================================================================
void usb_shared_dp_toggle(uint32 interval_ms)
{
  usb_shared_dp_high();

  usb_shared_delay_us(interval_ms * 1000);

  usb_shared_dp_default_state();

  usb_shared_delay_us(20);
}


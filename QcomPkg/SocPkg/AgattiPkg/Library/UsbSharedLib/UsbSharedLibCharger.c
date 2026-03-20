/*=======================================================================*//**
 * @file        UsbSharedLibCharger.c
 * @author:     adithire
 * @date        03-Nov-2019
 *
 * @brief       USB charger detection implementation.
 *
 * @details     This file contains API's and Data Connect Detect sequence 
 *				for Charger detection.
 *
 * @note        
 *              Copyright 2019, 2020 QUALCOMM Technologies Incorporated.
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
#include "qusb_log.h"
#include "UsbSharedLib.h"
#include <api/systemdrivers/ClockBoot.h>
#include "HalusbHWIO.h"
//#include "pm_schg_usb.h"

//----------------------------------------------------------------------------
// Preprocessor Definitions and Constants
//----------------------------------------------------------------------------

#define USB_DCD_QC1_VAL                        (0x08)
#define USB_DCD_QC2_VAL                        (0x01)
#define USB_PRIM_DETECT_QC1_VAL                (0x25)
#define USB_PRIM_DETECT_QC2_VAL                (0x00)
#define USB_SEC_DETECT_QC1_VAL                 (0x72)
#define USB_SEC_DETECT_QC2_VAL                 (0x00)
#define USB_OCP_DETECT_QC1_VAL                 (0x20)
#define USB_OCP_DETECT_QC2_VAL                 (0x01)

#define USB_SDP_DETECT_VAL                	   (0x00)
#define USB_CDP_DETECT_VAL                     (0x00)
#define USB_DPSE_INTR_SET					   (0x01)
#define USB_CHG_DET_INTR_SET				   (0x10)
#define USB_DPSE_CHG_DET_INTR_SET              (0x11)
#define USB_DPSE_DMSE_CHG_DET_INTR_SET         (0x15)
#define USB_DMSE_CHG_DET_INTR_SET			   (0x14)

#define USB_CHG_DET_RETRY_CNT    			   (10) 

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
  
  uint32 dcd_detected, detect_status;
  uint32 chg_det_timeout = USB_CHG_DET_RETRY_CNT;
  uint32 chg_det_timeout_2 = USB_CHG_DET_RETRY_CNT;
  qusb_err_flag_type err_flag = QUSB_ERR_FLAG_SUCCESS;
  
  Clock_Usb30EnableSWCollapse(FALSE);
   
  Clock_InitUSB();

  while(--chg_det_timeout)
  { 
    //usb_shared_uart_log_error("USB_dcd_start", 0);
    //enabling IDP_SRC on D+ line
    usb_shared_charger_dcd_sequence(USB_DCD_QC1_VAL, USB_DCD_QC2_VAL);
  
    usb_shared_delay_ms(100);
    
    dcd_detected = HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_INTR_STATUS_IN;

	if(dcd_detected != USB_DPSE_INTR_SET)
	{
	  //usb_shared_uart_log_error("USB_Data_Contact_Detected", dcd_detected); 
	  break;
	}
	
  }
  
  usb_shared_delay_ms(50);

  //usb_shared_uart_log_error("USB_dcd_stop", 0);
	
  //enabling VDAT_COMP_EN and pull-down resistor across D-
  usb_shared_charger_dcd_sequence(USB_OCP_DETECT_QC1_VAL, USB_OCP_DETECT_QC2_VAL);
    
  usb_shared_delay_ms(100);	
    
   //Other Charging Port	  
  detect_status = HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_INTR_STATUS_IN;
  
  //usb_shared_uart_log_error("detect status val: ",detect_status);	
    
  if((detect_status == USB_DPSE_CHG_DET_INTR_SET) || 
      (detect_status == USB_DPSE_DMSE_CHG_DET_INTR_SET) || 
	   (detect_status == USB_DMSE_CHG_DET_INTR_SET))
  {
    *chg_type = QUSB_CHG_DETECT_TYPE_OCP_CHARGER;
  } 
  else
  {
    //enabling VDAT_COMP_EN, voltage across D+ line (VDP_SRC_EN) and current sink across D- (IDM_SINK_EN)
  	usb_shared_charger_dcd_sequence(USB_PRIM_DETECT_QC1_VAL, USB_PRIM_DETECT_QC2_VAL);
  
    usb_shared_delay_ms(100);
  
    detect_status = HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_INTR_STATUS_IN;
  
    //primary detection  
    if(detect_status == USB_SDP_DETECT_VAL)
    {
       while(--chg_det_timeout_2)
       {
         //usb_shared_uart_log_error("USB_dcd_start", 0);
    	 //enabling IDP_SRC on D+ line
    	 usb_shared_charger_dcd_sequence(USB_DCD_QC1_VAL, USB_DCD_QC2_VAL);
  
    	 usb_shared_delay_ms(100);
    
         dcd_detected = HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_INTR_STATUS_IN;

	     if(dcd_detected != USB_DPSE_INTR_SET)
	     {
	       //usb_shared_uart_log_error("USB_Data_Contact_Detected", dcd_detected); 
		   *chg_type = QUSB_CHG_DETECT_TYPE_SDP_CHARGER;
	       break;
	     }	    
	   }
    
       if(dcd_detected == USB_DPSE_INTR_SET)
       {
         //usb_shared_uart_log_error("No USB_Data_Contact_Detected", dcd_detected);
         *chg_type = QUSB_CHG_DETECT_TYPE_FLOAT_CHARGER;
       }	  
 
    }
    else if(detect_status == USB_CHG_DET_INTR_SET)
    {
      //enabling VDAT_COMP_EN and VDAT_COMP_SEL_DP
      //voltage across D- line (VDM_SRC_EN) and current sink across D+ (IDP_SINK_EN)
      usb_shared_charger_dcd_sequence(USB_SEC_DETECT_QC1_VAL, USB_SEC_DETECT_QC2_VAL);
    
      usb_shared_delay_ms(100);	
      
      detect_status = HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_INTR_STATUS_IN;
    
      //secondary detection
      //CDP/DCP	  
      
      if(detect_status == USB_CDP_DETECT_VAL)
      {
      	*chg_type = QUSB_CHG_DETECT_TYPE_CDP_CHARGER;
      }
      else if(detect_status == USB_CHG_DET_INTR_SET)
      {
      	*chg_type = QUSB_CHG_DETECT_TYPE_DCP_CHARGER;
      }
      else
      {
        *chg_type = QUSB_CHG_DETECT_TYPE_INVALID;
		usb_shared_uart_log_error("charger type INVALID sec: ",detect_status);		
      }
	}
	else
	{
	  *chg_type = QUSB_CHG_DETECT_TYPE_INVALID;
	  usb_shared_uart_log_error("charger type INVALID prim: ",detect_status);	
	}  
  }
  
  //resetting dp-dm lines
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_QUICKCHARGE1_OUT(0x00);
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_QUICKCHARGE2_OUT(0x30);

  usb_shared_delay_us(50);

  //Clock_DisableUSB();

  //Clock_Usb30EnableSWCollapse(TRUE);
  
  return err_flag;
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
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_POWERDOWN_OUT(0x23); 

  /* Put the PHY in non driving mode */
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL1_OUT(0x35);

  /* Set the PHY to register mode */
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_UTMI_CTRL2_OUT(0xC0);

  /* Keep PLL in reset */
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_AUTOPGM_CTL1_OUT(0x05);

  /* Enable  PHY */
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_POWERDOWN_OUT(0x22);

  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_PWR_CTL_OUT(0x17);

  usb_shared_delay_us(5);

  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PLL_AUTOPGM_CTL1_OUT(0x15);
  usb_shared_delay_us(50);
		
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_QUICKCHARGE1_OUT(0x00);
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_QUICKCHARGE2_OUT(0x00);

  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_QUICKCHARGE1_OUT(QC1);
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_QUICKCHARGE2_OUT(QC2);
  
  HWIO_AHB2PHY_USBQUSB2PHY_PRIM_QUSB2PHY_PORT_INTR_CTRL_OUT(0x1F);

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


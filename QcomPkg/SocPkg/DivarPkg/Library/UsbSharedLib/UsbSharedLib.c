/*=======================================================================*//**
 * @file        UsbSharedInit.c
 * @author:     pmahajan
 * @date        03-feb-2017
 *
 * @brief       USB common & shared USB core init implementation.
 *
 * @details     This file contains API's the Init sequence for HS and SS core implementation.
 *
 * @note        
 *              Copyright 2017 QUALCOMM Technologies Incorporated.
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
// 03/30/17     pm       Added configuration for sec Clock and core
// 02/03/17     pm       Initial revision
// 
// ===========================================================================

//----------------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------------
#include "DALSys.h"    // To get phy settings
#include "qusb_log.h"
#include "qusb_dci_common.h"
#include "UsbSharedLib.h"
#include "HalusbHWIO.h"

#include <stdio.h>
#include <string.h>

boolean qusb_dci_ss_lane_phy_override     = FALSE;
boolean qusb_dci_ss_phy_no_csr_reset      = FALSE;

// ===========================================================================
/**
 * @function    usb_shared_lib_process_phy_reg_array
 * 
 * @brief   This function reads from array which define list of hwio writes for
 *          USB PHY
 * 
 * @param   address_array   - array holding address of HW register
 *          value_array     - array holding values to be written to HW register
 *          start_index     - starting index for array processing
 *          array_entry_cnt - number of entries in the array
 * 
 * @return  None
 * 
 */
// ===========================================================================
static void usb_shared_lib_process_phy_reg_array
(
    const qusb_phy_cfg_type* phy_table,
    uint32        start_index, 
    uint32        array_entry_cnt
)
{
    uint32 index = start_index;
  
    if ( (NULL == phy_table)
        || (0 == array_entry_cnt) )
    {
      usb_shared_error_log(QUSB_DCI_PHY_REG_ARRAY_PROCESS__FAIL_LOG, 0, (uint32)phy_table);
      usb_shared_uart_log_error("Process_Array: Null Parameter Passed", (uint32)phy_table);
    }
    else
    {
      usb_shared_error_log(QUSB_DCI_PHY_REG_ARRAY_PROCESS__START_LOG, 0, start_index);

      for (; index < array_entry_cnt; index++)
      {
        if (QUSB_HWIO_ADDR_END == phy_table[index].address)
        {
          break;
        }
  
        if (QUSB_HWIO_ADDR_EMPTY == phy_table[index].address)
        {
          continue;
        }
        
        out_dword(phy_table[index].address, phy_table[index].value);
      }
    }
    usb_shared_error_log(QUSB_DCI_PHY_REG_ARRAY_PROCESS____END_LOG, 0, index);
  
}

//============================================================================

/**
* @function USB_SHARED_HS_PHY_INIT
*
* @brief    API used to initialize the High Speed Primary PHY 
*
*/
//============================================================================
boolean usb_shared_hs_phy_init()
{
  const char *hs_phy_cfg_prop_name = "hs_phy_cfg";
  DALSYSPropertyVar dal_hs_phy;
  const char *hs_phy_cfg_size_prop_name = "hs_phy_cfg_size";
  DALSYSPropertyVar dal_hs_phy_size;

  
  DALResult result;
  DALSYS_PROPERTY_HANDLE_DECLARE(hs_phy_cfg_h);

  usb_shared_uart_log_info("usb_shared_hs_phy_init: ++");
  
  /* get handle to hs phy settings */
  result = DALSYS_GetDALPropertyHandleStr("QUSB_PORT_PRIM", hs_phy_cfg_h);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_hs_phy_init: DALSYS_GetDALPropertyHandleStr Failed", result);
     return FALSE;
  }
  
  /* get hs phy cfg */
  result = DALSYS_GetPropertyValue(hs_phy_cfg_h, hs_phy_cfg_prop_name, 0, &dal_hs_phy);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_hs_phy_init: get hs phy cfg Failed", result);
     return FALSE;
  }

  /* get hs phy cfg size*/
  result = DALSYS_GetPropertyValue(hs_phy_cfg_h, hs_phy_cfg_size_prop_name, 0, &dal_hs_phy_size);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_hs_phy_init: get hs phy cfg size Failed", result);
     return FALSE;
  }
  usb_shared_uart_log_error("usb_shared_hs_phy_init: hs phy cfg size", dal_hs_phy_size.Val.dwVal);
    
  // Set UTMI_PHY_CMN_CNTRL_OVERRIDE_EN
  // >> USB_PHY_CFG0[1] = 1; UTMI_PHY_CMN_CNTRL_OVERRIDE_EN
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_CMN_CTRL_OVERRIDE_EN_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_CMN_CTRL_OVERRIDE_EN_SHFT);

  // Set the POR signal = 1 ; active high 
  // >> USB_PHY_UTMI_CTRL5[1] = 1 ; POR 
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_POR_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_POR_SHFT);

  // Set all strapping options:
  // >> Select reference clock frequency. FSEL[6:4] = 000; for 19.2MHz clock 
  //    USB_PHY_HS_PHY_CTRL_COMMON0[6:4] = 000; FSEL (Note: This control with register is not needed for default settings) 
  //    usb2phy_fsel[2:0]= 000, At the chip top, the usb2phy_fsel I/O need be tied off to 000 for default settings. 
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON0_FSEL_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON0_FSEL_SHFT);

  // Selects the PLL bandwidth, PLLBTUNE=1
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON1_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON1_PLLBTUNE_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON1_PLLBTUNE_SHFT);

  // >> Select reference clock source. REFCLKSEL[1:0] = 10; select the CLKCORE input 
  //    USB_PHY_REFCLK_CTRL[1:0] = 10; REFCLK_SEL 
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_REFCLK_CTRL_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_REFCLK_CTRL_REFCLK_SEL_BMSK, 0x2 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_REFCLK_CTRL_REFCLK_SEL_SHFT);

  // Select external VBUS valid by setting VBUSVLDEXTSEL0 to 1
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON1_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON1_VBUSVLDEXTSEL0_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON1_VBUSVLDEXTSEL0_SHFT);

  // VBUSVLDEXT0 is set to 1. This make VBUS signal valid.  Note, the VBUS and ID are not used in the femtoPHY.  
  // They are used in PMI and information needs to transferred from PMI to AOSS via the SPMI interface
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL1_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL1_VBUSVLDEXT0_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL1_VBUSVLDEXT0_SHFT);

  // Change to REXT (1), default is using EFUSE (0)
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_RTUNE_SEL_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_RTUNE_SEL_RTUNE_SEL_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_RTUNE_SEL_RTUNE_SEL_SHFT);

  // Set Parameter Override (if needed)
  usb_shared_lib_process_phy_reg_array(
      (const qusb_phy_cfg_type*) dal_hs_phy.Val.pStruct,
      0,
      (const uint32) dal_hs_phy_size.Val.dwVal);

  // Set VREGBYPASS = 1; The internal VREG18 is not used and bypassed. It requires VDDH= 1.8V power supply from outside 
  // >> USB_PHY_HS_PHY_CTRL_COMMON2[0] = 1; VREGBYPASS 
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON2_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON2_VREGBYPASS_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON2_VREGBYPASS_SHFT);

  // Set ATERESET = 0 or tie ATERESET with POR: PHYCLOCK is available after atereset is deasserted
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_ATERESET_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_ATERESET_SHFT);

  // Set TESTDATAOUTSEL to 0
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST1_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST1_TESTDATAOUTSEL_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST1_TESTDATAOUTSEL_SHFT);

  // Set TESTCLK = 0
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST1_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST1_TOGGLE_2WR_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST1_TOGGLE_2WR_SHFT);

  // Set VATESTENB = 00
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON0_VATESTENB_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL_COMMON0_VATESTENB_SHFT);

  // Set TESTDATAIN bits to zero until PHYCLOCK is available  
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST0_TESTDATAIN_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_TEST0_TESTDATAIN_SHFT);

  // This sets USB2_SUSPEND_N_SEL = 1.  Set suspendm = 1; until PHYCLOCK is available by setting USB2_SUSPEND_N_SEL and USB2_SUSPEND_N  
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_USB2_SUSPEND_N_SEL_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_USB2_SUSPEND_N_SEL_SHFT);

  // Set USB2_SUSPEND_N = 1
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_USB2_SUSPEND_N_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_USB2_SUSPEND_N_SHFT);

  // Set sleepm = 1; until PHY CLOCK is available
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_SLEEPM_BMSK, 0x1 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL0_SLEEPM_SHFT);

  // Set POR = 0; release the POR from high to low
  // >> USB_PHY_UTMI_CTRL5[1] = 0; POR 
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_POR_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_UTMI_CTRL5_POR_SHFT);

  // This sets USB2_SUSPEND_N_SEL = 0.  This de-selects from sw override   
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_USB2_SUSPEND_N_SEL_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_HS_PHY_CTRL2_USB2_SUSPEND_N_SEL_SHFT);

  usb_shared_delay_us(20);

  // Set UTMI_PHY_CMN_CNTRL_OVERRIDE_EN
  // >> USB_PHY_CFG0[1] = 0; UTMI_PHY_CMN_CNTRL_OVERRIDE_EN
  HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_OUTM(HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_CMN_CTRL_OVERRIDE_EN_BMSK, 0x0 << HWIO_AHB2PHY_USBUSB2PHY_PRIM_USB_PHY_CFG0_UTMI_PHY_CMN_CTRL_OVERRIDE_EN_SHFT);

  usb_shared_delay_us(20);
    
  return TRUE;
}


//============================================================================

/**
* @function USB_SHARED_HS_PHY_INIT_SEC
*
* @brief    API used to initialize the High Speed Secondary PHY 
*
*/
//============================================================================
boolean usb_shared_hs_phy_init_sec()
{
    usb_shared_uart_log_info("Should not come here, No Secondary core in Divar");
#if 0 // No Secondary core for Divar
    uint8 hstx_trim_val = 0x0;
    uint8 pll_status = 0;
    uint32 pll_status_cnt = 0;
    const char *hs_phy_cfg_addr_prop_name = "hs_phy_sec_cfg_addr";
    const char *hs_phy_cfg_val_prop_name = "hs_phy_sec_cfg_val";
    DALSYSPropertyVar dal_hs_phy_addr;
    DALSYSPropertyVar dal_hs_phy_val;
    DALResult result;
    DALSYS_PROPERTY_HANDLE_DECLARE(hs_phy_sec_cfg_h);

    usb_shared_uart_log_info("usb_shared_hs_phy_init_sec: ++");
    
    /* get handle to hs phy settings */
    result = DALSYS_GetDALPropertyHandleStr("QUSB_PORT_SEC", hs_phy_sec_cfg_h);
    if (result != DAL_SUCCESS)
    {
       usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
       usb_shared_uart_log_error("usb_shared_hs_phy_init_sec: DALSYS_GetDALPropertyHandleStr Failed", result);
       return FALSE;
    }
    
    /* get hs phy address */
    result = DALSYS_GetPropertyValue(hs_phy_sec_cfg_h, hs_phy_cfg_addr_prop_name, 0, &dal_hs_phy_addr);
    if (result != DAL_SUCCESS)
    {
       usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
       usb_shared_uart_log_error("usb_shared_hs_phy_init_sec: get hs phy address Failed", result);
       return FALSE;
    }
    
    /* get hs phy values */
    result = DALSYS_GetPropertyValue(hs_phy_sec_cfg_h, hs_phy_cfg_val_prop_name, 0, &dal_hs_phy_val);
    if (result != DAL_SUCCESS)
    {
       usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
       usb_shared_uart_log_error("usb_shared_hs_phy_init_sec: get hs phy value Failed", result);
       return FALSE;
    }

    HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_OUTM(
      HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_POWER_DOWN_BMSK,
      (0x1 << HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_POWER_DOWN_SHFT));

    usb_shared_lib_process_phy_reg_array(
      (const uint32*) dal_hs_phy_addr.Val.pStruct,
      (const uint8*) dal_hs_phy_val.Val.pStruct,
      0,
      QUSB_DCI_HS_PHY_SEC_CFG_ARRAY_ENTRY_CNT);

    // Update non-zero HSTX_TRIM value read from QPFROM fuse.
    hstx_trim_val = 
        HWIO_QFPROM_CORR_CALIB_ROW0_LSB_INM(HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HSTX_TRIM_LSB_BMSK) 
        >> HWIO_QFPROM_CORR_CALIB_ROW0_LSB_QUSB_PORT0_HSTX_TRIM_LSB_SHFT;

    if(hstx_trim_val)
    {
        HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_TUNE2_OUTM(
            HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_TUNE2_UTM_HSTX_TRIM_BMSK, 
            (hstx_trim_val - QUSB_HSTX_TRIM_OFFSET) << HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_TUNE2_UTM_HSTX_TRIM_SHFT);
    }

    HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_OUTM(
      HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_POWER_DOWN_BMSK,
      (0x0 << HWIO_QUSB2PHY_SEC_QUSB2PHY_PORT_POWERDOWN_POWER_DOWN_SHFT));

    /* Recommended 88us PLL lock delay in sequence document */
    usb_shared_delay_us(100);

    //HWIO_QUSB2PHY_SEC_QUSB2PHY_DEBUG_CTRL2_OUTM(
    //  HWIO_QUSB2PHY_SEC_QUSB2PHY_DEBUG_CTRL2_VSTATUS_SEL_BMSK,
    //  (0x4) << HWIO_QUSB2PHY_SEC_QUSB2PHY_DEBUG_CTRL2_VSTATUS_SEL_SHFT);

    /* Wait maximum of ~1ms for PLL to lock */
    for(pll_status_cnt = 0; (FALSE == pll_status) && (pll_status_cnt < QUSB_HS_PHY_PLL_MAX_CNT); pll_status_cnt++)
    {
      usb_shared_delay_us(5);

      pll_status = (HWIO_QUSB2PHY_SEC_QUSB2PHY_PLL_STATUS_INM
                    (HWIO_QUSB2PHY_SEC_QUSB2PHY_PLL_STATUS_PLL_STATUS_BMSK)
                    >> HWIO_QUSB2PHY_SEC_QUSB2PHY_PLL_STATUS_PLL_STATUS_SHFT);

      pll_status &= QUSB_HS_PHY_PLL_BMSK;
    }

    if(FALSE == pll_status)
    {
      usb_shared_error_log(DCI_HS_PHY_PLL_FAILURE_LOG, 0, pll_status_cnt);
      usb_shared_uart_log_error("PLL lock failed", pll_status_cnt);
      return FALSE;
    }

    usb_shared_uart_log_info("usb_shared_hs_phy_init_sec: --");
#endif
    return TRUE;
}

//============================================================================
/**
* @function USB_SHARED_HS_PHY_INIT
*
* @brief API used to initialize the High Speed RUMI PHY
*
* @Note : 
*
* @param    core_num
*               1st core (primary) = 0, 2nd = 1, etc
*           port_num
*               If core supports multiple ports, 0..4. (0 default)
*
* @return   None
*
*/
//============================================================================
boolean usb_shared_hs_phy_rumi_init(uint32 core_num, uint32 phy_num)
{
// RUMI Phy Base Address for primary, sec and MP controllers
// Subject to change per RUMI release
#define RUMI_PHY_PRIM                            (USB3_PRI_USB30_PRIM_BASE + 0x00120000)  // 0x0A720000
      
#define HWIO_HS2_EMU_VERSION_OFFS                (0x00000000)
#define HWIO_HS2_LOCAL_RESET_REG_OFFS            (0x00000004)
#define HWIO_HS2_CLK_STATUS_OFFS                 (0x00000010)
#define HWIO_HS2_CLK_STATUS_SEL_OFFS             (0x00000014)
#define HWIO_HS2_IMEM_DELAY_CTRL_OFFS            (0x00000100)
#define HWIO_HS2_IMEM_DELAY_MIN_DELAY_OFFS       (0x00000104)
#define HWIO_HS2_USB_CLK_CTRL_OFFS               (0x00000020)
#define HWIO_HS2_USB_CLK_STATUS_OFFS             (0x00000024)
#define HWIO_HS2_QRBTC_CONTROL_OFFS              (0x00000028)
#define HWIO_HS2_QRBTC_CONTROL_OE_OFFS           (0x0000002c)
#define HWIO_HS2_USB30_CTRL_OFFS                 (0x00000034)
#define HWIO_HS2_USB30_STATUS_OFFS               (0x00000038)
#define HWIO_HS2_USB_PIPE3_CLK_CTRL_OFFS         (0x0000003c)
#define HWIO_HS2_USB30_IRQ0_DELAY_FROM_RISE_OFFS (0x00000040)
#define HWIO_HS2_USB30_IRQ1_DELAY_FROM_RISE_OFFS (0x00000044)
#define HWIO_HS2_USB30_IRQ_DELAY_CTRL_OFFS       (0x00000048)
#define HWIO_HS2_USB30_IRQ0_DELAY_FROM_FALL_OFFS (0x00000060)
#define HWIO_HS2_USB30_IRQ1_DELAY_FROM_FALL_OFFS (0x00000064)
#define HWIO_HS2_SETUP_VERSION_OFFS              (0x00000050)
#define HWIO_HS2_USB_UNIPHY_CLK_CTRL_OFFS        (0x00000054)
#define HWIO_HS2_ROM_STRING_SIZE_OFFS            (0x00010004)

  uint32       phy_base         = RUMI_PHY_PRIM;
  const uint32 UTMI_MMCM_SHIFT  = 0x000001E0;

  // PHY number is not used since target does not support multi-port
  (void)phy_num;

  switch (core_num)
  {
    case 0:   phy_base = RUMI_PHY_PRIM;   break;
    default:
    {
      usb_shared_uart_log_error("RUMI USB PHY invalid core", core_num);
    }
    break;
  }

  // Put everything in Reset except the PHY
  usb_shared_uart_log_error("RUMI PHY INIT", 0);
  out_dword(phy_base + HWIO_HS2_LOCAL_RESET_REG_OFFS, 0xFFF0);
  usb_shared_delay_us(100);
  out_dword(phy_base + HWIO_HS2_LOCAL_RESET_REG_OFFS, 0xFFF3);
  usb_shared_delay_us(100); 
  out_dword(phy_base + HWIO_HS2_LOCAL_RESET_REG_OFFS, 0xFFF0);

  // Shifting ULPI/UTMI clock MMCM
  out_dword(phy_base + HWIO_HS2_USB_CLK_CTRL_OFFS, 0x00100000);
  usb_shared_delay_us(100);
  out_dword(phy_base + HWIO_HS2_USB_CLK_CTRL_OFFS, 0x00000000);
  usb_shared_delay_us(100);
  out_dword(phy_base + HWIO_HS2_USB_CLK_CTRL_OFFS, UTMI_MMCM_SHIFT);
  usb_shared_delay_us(100);

  usb_shared_uart_log_error("UTMI MMCM clock shift value set", UTMI_MMCM_SHIFT);

  // Shifting PIPE3 clock MMCM - Not used since only USB2 supported on RUMI
  out_dword(phy_base + HWIO_HS2_USB_PIPE3_CLK_CTRL_OFFS, 0x00100000);
  usb_shared_delay_us(100);
  out_dword(phy_base + HWIO_HS2_USB_PIPE3_CLK_CTRL_OFFS, 0x00000000);
  usb_shared_delay_us(100);
  out_dword(phy_base + HWIO_HS2_USB_PIPE3_CLK_CTRL_OFFS, 0x00000004);
  usb_shared_delay_us(100);

  // Clear the other Resets */
  out_dword(phy_base + HWIO_HS2_LOCAL_RESET_REG_OFFS, 0x0);
  usb_shared_delay_us(100);

  // Put clock selector to read UTMI clock */
  out_dword(phy_base + HWIO_HS2_CLK_STATUS_SEL_OFFS, 0x00000009);
  usb_shared_delay_us(100);
  usb_shared_uart_log_error("UTMI CLK @ PAD (KHz):", in_dword(phy_base + HWIO_HS2_CLK_STATUS_OFFS));

  return TRUE;
}

//============================================================================

/**
* @function USB_SHARED_SS_PHY_INIT
*
* @brief    API used to initialize the Super Speed Primary PHY 
*
*/
//============================================================================
boolean usb_shared_ss_phy_init(uint32 usb_ss_phy_lane)
{
  uint32 qusb_timeout=0x0;
  const char *ss_phy_cfg_prop_name = "ss_phy_cfg";
  const char *ss_phy_cfg_size_prop_name = "ss_phy_cfg_size";
  DALSYSPropertyVar dal_ss_phy;
  DALSYSPropertyVar dal_ss_phy_size;

  DALResult result;
  DALSYS_PROPERTY_HANDLE_DECLARE(ss_phy_cfg_h);

  usb_shared_error_log(QUSB_SS_PHY_INIT_LOG, 0, 0);
  usb_shared_uart_log_info("usb_shared_ss_phy_init: ++");

  /* get handle to ss phy settings */
  result = DALSYS_GetDALPropertyHandleStr("QUSB_PORT_PRIM", ss_phy_cfg_h);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_ss_phy_init: DALSYS_GetDALPropertyHandleStr Failed", result);
     return FALSE;
  }

  /* get ss phy cfg */
  result = DALSYS_GetPropertyValue(ss_phy_cfg_h, ss_phy_cfg_prop_name, 0, &dal_ss_phy);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_ss_phy_init: get ss phy cfg Failed", result);
     return FALSE;
  }
  /* get ss phy cfg size */
  result = DALSYS_GetPropertyValue(ss_phy_cfg_h, ss_phy_cfg_size_prop_name, 0, &dal_ss_phy_size);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_ss_phy_init: get ss phy cfg size Failed", result);
     return FALSE;
  }
  
    /* Put PHY into power down mode */
  //HWIO_USB3_DP_PHY_USB3_PCS_POWER_DOWN_CONTROL_OUT(0x1);

  usb_shared_lib_process_phy_reg_array(
    (const qusb_phy_cfg_type*) dal_ss_phy.Val.pStruct,
    0,
    (const uint32) dal_ss_phy_size.Val.dwVal);

  // Override Type-C lane detection  override
  HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_DP_COM_TYPEC_CTRL_OUTM(
    HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_DP_COM_TYPEC_CTRL_SW_PORTSELECT_BMSK, 
    usb_ss_phy_lane << HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_DP_COM_TYPEC_CTRL_SW_PORTSELECT_SHFT);
  
  HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_DP_COM_TYPEC_CTRL_OUTM(
    HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_DP_COM_TYPEC_CTRL_SW_PORTSELECT_MUX_BMSK,
    0x1 << HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_DP_COM_TYPEC_CTRL_SW_PORTSELECT_MUX_SHFT);

  usb_shared_delay_us(100);

  HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_DP_COM_SW_RESET_OUT(0x00);
  HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_PCS_SW_RESET_OUT(0x0);
  HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_PCS_START_CONTROL_OUT(0x3);

  usb_shared_delay_us(100);

  /* Poll PHYSTATUS field of Register USB3_PHY_PCS_STATUS to Go LOW after reset*/
  while(HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_PCS_PCS_STATUS1_INM(
        HWIO_AHB2PHY_USBUSB3_DP_PHY_USB3_PCS_PCS_STATUS1_PHYSTATUS_BMSK))
  {
    usb_shared_delay_us(100);
    if (qusb_timeout++ > 100)
    {
        USB_SHARED_ASSERT(DCI_SS_PHY_RESET_ERROR_LOG);
        usb_shared_uart_log_error("ssusb_phy_init_timeout", 0);
        return FALSE;
    }
  }
  
  usb_shared_uart_log_info("usb_shared_ss_phy_init: --");
  return TRUE;
}


//============================================================================

/**
* @function USB_SHARED_SS_PHY_INIT_SEC
*
* @brief    API used to initialize the Super Speed Secondary PHY 
*
*/
//============================================================================
boolean usb_shared_ss_phy_init_sec()
{
  usb_shared_uart_log_info("Should not come here, No Secondary core in Divar");
#if 0 // No Secondary core for Divar
  uint32 qusb_timeout=0x0;
  const char *ss_phy_cfg_addr_prop_name = "ss_phy_sec_cfg_addr";
  const char *ss_phy_cfg_val_prop_name = "ss_phy_sec_cfg_val";
  DALSYSPropertyVar dal_ss_phy_addr;
  DALSYSPropertyVar dal_ss_phy_val;
  DALResult result;
  DALSYS_PROPERTY_HANDLE_DECLARE(ss_phy_sec_cfg_h);

  usb_shared_error_log(QUSB_SS_PHY_INIT_LOG, 0, 0);
  usb_shared_uart_log_info("usb_shared_ss_phy_init_sec: ++");

  /* get handle to ss phy settings */
  result = DALSYS_GetDALPropertyHandleStr("QUSB_PORT_SEC", ss_phy_sec_cfg_h);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_ss_phy_init_sec: DALSYS_GetDALPropertyHandleStr Failed", result);
     return FALSE;
  }

  /* get ss phy address */
  result = DALSYS_GetPropertyValue(ss_phy_sec_cfg_h, ss_phy_cfg_addr_prop_name, 0, &dal_ss_phy_addr);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_ss_phy_init_sec: get hs phy address Failed", result);
     return FALSE;
  }

  /* get ss phy values */
  result = DALSYS_GetPropertyValue(ss_phy_sec_cfg_h, ss_phy_cfg_val_prop_name, 0, &dal_ss_phy_val);
  if (result != DAL_SUCCESS)
  {
     usb_shared_error_log(DCI_DAL_ERROR_LOG, 0, __LINE__);
     usb_shared_uart_log_error("usb_shared_ss_phy_init_sec: get hs phy value Failed", result);
     return FALSE;
  }
  
    /* Put PHY into power down mode */
  HWIO_USB1_USB3PHY_PCS_POWER_DOWN_CONTROL_OUT(0x1);

  usb_shared_lib_process_phy_reg_array(
    (const uint32*) dal_ss_phy_addr.Val.pStruct,
    (const uint8*) dal_ss_phy_val.Val.pStruct,
    0,
    QUSB_DCI_SS_PHY_SEC_COMMON_CFG_ARRAY_ENTRY_CNT);

#if 0 // Should we do it for secondary core? It was not being done in 855 hence i am commenting it out (Akash).
  // Override Type-C lane detection  override
  HWIO_USB1_USB3PHY_PCS_MISC_TYPEC_CTRL_OUTM(
    HWIO_USB0_USB3PHY_PCS_MISC_TYPEC_CTRL_SW_PORTSELECT_BMSK, 
    usb_ss_phy_lane << HWIO_USB0_USB3PHY_PCS_MISC_TYPEC_CTRL_SW_PORTSELECT_SHFT);

  HWIO_USB1_USB3PHY_PCS_MISC_TYPEC_CTRL_OUTM(
    HWIO_USB1_USB3PHY_PCS_MISC_TYPEC_CTRL_SW_PORTSELECT_MX_BMSK,
    0x1 << HWIO_USB1_USB3PHY_PCS_MISC_TYPEC_CTRL_SW_PORTSELECT_MX_SHFT);
#endif

  usb_shared_delay_us(100);
  
  HWIO_USB1_USB3PHY_PCS_SW_RESET_OUT(0x0);
  HWIO_USB1_USB3PHY_PCS_START_CONTROL_OUT(0x3);

  usb_shared_delay_us(100);

  /* Poll PHYSTATUS field of Register USB3_PHY_PCS_STATUS to Go LOW after reset*/
  while(HWIO_USB1_USB3PHY_PCS_PCS_STATUS_INM(
        HWIO_USB1_USB3PHY_PCS_PCS_STATUS_PHYSTATUS_BMSK))
  {
    usb_shared_delay_us(100);
    if (qusb_timeout++ > 100)
    {
        USB_SHARED_ASSERT(DCI_SS_PHY_RESET_ERROR_LOG);
        usb_shared_uart_log_error("p2_ssusb_phy_init_timeout", 0);
        return FALSE;
    }
  }
  
  usb_shared_uart_log_info("usb_shared_ss_phy_init_sec: --");
#endif
  return TRUE;
}


//============================================================================
/**
* @function  usb_dci_get_chip_serial_number
*
* @brief Call API to uint32 unique MSM serial string
*
* @Note : None
*
* @param  None 
*
* @return uint32: Chip serial number
*
*/
//============================================================================
uint32 usb_dci_get_chip_serial_number(void)
{
  return HWIO_SERIAL_NUM_IN;
}

//============================================================================
/** 
 * API is used to add chip serial number to the string and return 
 * Product String Descriptor
 * 
 * @param pointer to product string
 *              Pointer to the buffer to be updated with Product string desc
 *              Length of the buffer
 *
 * @return Appended string length
 */ 
 //============================================================================
uint32 usb_get_product_str_desc_with_chip_serial(char* product_str, char* prod_str_desc, uint32 desc_len)
{
  char    chip_serial_str[QUSB_FD_PRODUCT_STRING_LENGTH_MAX];
  uint32  chip_serial;
  uint32  str_desc_index;
  uint32  str_desc_size;
  uint32  chip_str_len;
  uint32  chip_str_index;

  if ((NULL == product_str)||(NULL == prod_str_desc) )
  {
    // String is NULL;
    return 0;
  }

  chip_serial = usb_dci_get_chip_serial_number();
  
  chip_str_len = snprintf(chip_serial_str, sizeof(chip_serial_str), "%s_SN:%08X", product_str, chip_serial);

  if (chip_str_len >= sizeof(chip_serial_str))
  {
    // Chip Seiral is too long to fit
    return 0;
  }

  // "ASCII string size" X 2 (UNICODE) 
  //   + 2 (1 byte SIZE and 1 byte STRING DESC TYPE ENUM)
  str_desc_size = (chip_str_len * 2) + 2;

  if (str_desc_size >= desc_len)
  {
    // Destination buffer over flow
    return 0;    
  }

  str_desc_index = 0;
  prod_str_desc[str_desc_index++] = (char)str_desc_size;
  prod_str_desc[str_desc_index++] = USB_DESCTYPE_STRING;

  for (chip_str_index = 0; chip_str_index < chip_str_len; chip_str_index++)
  {
    prod_str_desc[str_desc_index++] = chip_serial_str[chip_str_index];
    prod_str_desc[str_desc_index++] = 0x0;  
  }

  return str_desc_size;
}


//============================================================================
/**
* @function  usb_shared_is_eud_active
*
* @brief Returns status whether EUD is active 
*        and has already initialized High Speed PHY
*
* @Note : None
*
* @param  None 
*
* @return boolean: TRUE is EUD is active, FALSE otherwise
*
*/
//============================================================================
boolean usb_shared_is_eud_active(void)
{

  boolean is_eud_active = HWIO_AHB2PHY_USBEUD_EUD_EN2_INM(
    HWIO_AHB2PHY_USBEUD_EUD_EN2_EUD_EN2_BMSK) 
    >> HWIO_AHB2PHY_USBEUD_EUD_EN2_EUD_EN2_SHFT;

  if (is_eud_active)
  {
    usb_shared_uart_log_error("usb_eud_is_active", 1);
  }
  
  return is_eud_active;
}


//============================================================================
/**
* @function  usb_shared_is_eud_bulk_out_ep_limit_required
*
* @brief Used to check if EP MaxPaxketSize has to be limited in Fastboot
*
* @Note : Called only in HS mode
*
* @param Endpoint Address
*                Endpoint Attribute
*                Endpoint MaxPacketSize
*
* @return TRUE if EUD is active and the EP is BULK type OUT EP
*                 Otherwise FALSE
*/
//============================================================================
boolean usb_shared_is_eud_bulk_out_ep_limit_required(uint8 ep_addr, uint8 ep_attr, uint16 mps)
{
  /*return FALSE as SW WA to limit Bulk Out EP MaxPacketSize to fix the EUD HW Bug is no longer required*/  
  return FALSE;
}

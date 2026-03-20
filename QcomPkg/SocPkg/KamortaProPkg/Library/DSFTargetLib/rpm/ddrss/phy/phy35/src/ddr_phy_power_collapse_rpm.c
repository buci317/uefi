/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/phy/phy35/src/ddr_phy_power_collapse_rpm.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
03/31/15   jeasley      First edit history header. Add new entries at top.
================================================================================*/
#include "ddrss_rpm.h"

//==============================================================================//
// DDR PHY and CC Power Collapse Sequences
//==============================================================================//
// Main entry point (DDR_PHY_rtn_pcc)
//==============================================================================//

void DDR_PHY_rtn_pcc_pre_collapse (DDR_STRUCT *ddr)
{
  // Local variables
  uint8  pc_ack = 0;
  //uint32 platform_id           = 8998;
  
    
  // Start the DDR PHY power collapse sequence
  DDR_PHY_hal_rtn_pcc_enter(ddr);
 
  // Aggregate poll for PC ACK assertion

  while (pc_ack == 0x0) 
  {
   pc_ack = (
   //(HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + CA0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + CA1_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DQ0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DQ1_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DQ2_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DQ3_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) &
             (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DDR_CC_OFFSET,      DDR_CC_DDRCC_PCC_PC_STA  ,PC_ACK))) ;
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + CA0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + CA1_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DQ0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DQ1_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DQ2_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) & 
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DQ3_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) &
   //ryeluree          (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DDR_CC_OFFSET,      DDR_CC_DDRCC_PCC_PC_STA  ,PC_ACK)));  
  }                

  
  // Enable DDRCC freeze IO
  HWIO_OUTXF2(REG_OFFSET_DDR_PHY_CH(0) + DDR_CC_OFFSET, DDR_CC_DDRCC_PCC_PC_CFG, SW_PC_FREEZE_IO_0_EN, SW_PC_FREEZE_IO_0, 1, 1);
  HWIO_OUTXF2(REG_OFFSET_DDR_PHY_CH(0) + DDR_CC_OFFSET, DDR_CC_DDRCC_PCC_PC_CFG, SW_PC_FREEZE_IO_1_EN, SW_PC_FREEZE_IO_1, 1, 1);
  // HWIO_OUTXF2(REG_OFFSET_DDR_PHY_CH(1) + DDR_CC_OFFSET, DDR_CC_DDRCC_PCC_PC_CFG, SW_PC_FREEZE_IO_EN, SW_PC_FREEZE_IO, 1, 1);
}//DDR_PHY_rtn_pcc_pre_collapse 

void DDR_PHY_rtn_pcc_post_collapse (DDR_STRUCT *ddr)
    
{
  // Local variables
  uint8  pc_ack = 1;
  //uint32 platform_id           = 8998;
  
  
  // Disable DDRCC freeze IO
  HWIO_OUTXF2(REG_OFFSET_DDR_PHY_CH(0) + DDR_CC_OFFSET, DDR_CC_DDRCC_PCC_PC_CFG, SW_PC_FREEZE_IO_0_EN, SW_PC_FREEZE_IO_0, 0, 0);//ryelure 
  HWIO_OUTXF2(REG_OFFSET_DDR_PHY_CH(0) + DDR_CC_OFFSET, DDR_CC_DDRCC_PCC_PC_CFG, SW_PC_FREEZE_IO_1_EN, SW_PC_FREEZE_IO_1, 0, 0);//ryelure 
  //ryelure HWIO_OUTXF2(REG_OFFSET_DDR_PHY_CH(1) + DDR_CC_OFFSET, DDR_CC_DDRCC_PCC_PC_CFG, SW_PC_FREEZE_IO_EN, SW_PC_FREEZE_IO, 0, 0);
   
  // Stop the DDR PHY power collapse sequence
  DDR_PHY_hal_rtn_pcc_restore(ddr);
  // Poll for PC ACK deassertion

  while (pc_ack == 0x1) 
  {
           pc_ack = (
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + CA0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + CA1_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DQ0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DQ1_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DQ2_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DQ3_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) |
            (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(0) + DDR_CC_OFFSET     , DDR_CC_DDRCC_PCC_PC_STA,  PC_ACK))) ;
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + CA0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + CA1_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DQ0_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DQ1_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DQ2_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) | 
  //ryelure           (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DQ3_DDR_PHY_OFFSET, DDR_PHY_DDRPHY_PCC_PC_STA,PC_ACK)) |
   //         (HWIO_INXF(REG_OFFSET_DDR_PHY_CH(1) + DDR_CC_OFFSET     , DDR_CC_DDRCC_PCC_PC_STA,  PC_ACK)));  
  }                

  // Complete DDR PHY the power collapse exit sequence
  DDR_PHY_hal_rtn_pcc_exit (ddr);
    //stop_tick = VVDRV_clk_getTick();
    //delta_tick_us = (((stop_tick - start_tick) * 1000000)/19200000);
    //ddr_printf(DDR_NORMAL, "PC Restore Post %d usec\n\n", delta_tick_us);
    //start_tick = VVDRV_clk_getTick();
    
    //Reset DDR PHY DCC
/*    if ((ddr->misc.chip_version >= 0x0200) && (ddr->misc.chip_version <= 0x0210))
    {
      DDR_PHY_DCC_Reset (0); // Channel 0
      DDR_PHY_DCC_Reset (1); // Channel 1
    }
*/
    //stop_tick = VVDRV_clk_getTick();
    //delta_tick_us = (((stop_tick - start_tick) * 1000000)/19200000);
    //ddr_printf(DDR_NORMAL, "DCC Reset both channels %d usec\n\n", delta_tick_us);
    //start_tick = VVDRV_clk_getTick();

    DDRSS_ddr_phy_sw_freq_switch_PC(ddr); 

    //stop_tick = VVDRV_clk_getTick();
    //delta_tick_us = (((stop_tick - start_tick) * 1000000)/19200000);
    //ddr_printf(DDR_NORMAL, "SW Freq Switch both channels %d usec\n\n", delta_tick_us);
    //start_tick = VVDRV_clk_getTick();

    //stop_tick = VVDRV_clk_getTick();
    //delta_tick_us = (((stop_tick - start_tick) * 1000000)/19200000);
    //ddr_printf(DDR_NORMAL, "IO CAL both channels %d usec\n\n", delta_tick_us);
} // End of DDR_PHY_rtn_pcc_post_collapse 

//===============================================================================
//This API Saves the DDR PHY and DDRCC CSRs before VDDA power collapse into the 
//balloon retention flops in VDDCX domain.

//===============================================================================

void DDR_PHY_hal_rtn_pcc_enter (DDR_STRUCT *ddr)

{
  
  
  
  // Enable broadcast mode CA and DQ PHYs
  HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
             AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, 
             RPM_ALL_CAsDQs
           );
    //Initialize the sequence to configure DDR PHY in retention mode
     // Set DDRPHY into PCC retention mode // SW_PCC_RET_MODE =0X1 
     // Set the PCC to perform SAVE_RESTORE // SW_PC_REQ_TYPE =0X0  
     // Enable SW overide for PC request// SW_PC_REQ_EN = 0X1   
     //
  //ryelure   HWIO_OUTX(BROADCAST_BASE, DDR_PHY_DDRPHY_PCC_PC_CFG, 0x60061);
  //
    // Bypass power collapsed CSRs to allow access to the PCC CSR's during power collapse // PHY_CSR_CHAIN_BYPASS = 0x1

  //ryelure   HWIO_OUTX(BROADCAST_BASE,DDR_PHY_DDRPHY_PCC_PC_CFG, 0x64061);

    // Bypass CPR sensor in power collapsed DDRPHY instances //CPR_SENSOR_BYPASS = 0x1
    //
//ryelure     HWIO_OUTX(BROADCAST_BASE,DDR_PHY_DDRPHY_PCC_PC_CFG, 0x6C061);

    //Initiate SAVE by  asserting  SW_REQ for power collapse // SW_PC_REQ = 0x1

//ryelure   HWIO_OUTX(BROADCAST_BASE,DDR_PHY_DDRPHY_PCC_PC_CFG, 0x6C063);
//
  //-----------------------------------------
  // Repeat the sequence for the DDR CCs
  //-----------------------------------------
  // Enable broadcast mode DDR CCs
  HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
             AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, 
             RPM_ALL_CCs
           );
      //Initialize the sequence to configure DDRCC in retention mode
     // Set DDRCC into PCC retention mode // SW_PCC_RET_MODE =0X1 
     // Set the PCC to perform SAVE_RESTORE // SW_PC_REQ_TYPE =0X0  
     // Enable SW overide for PC request// SW_PC_REQ_EN = 0X1     
 
    HWIO_OUTX(BROADCAST_BASE, DDR_CC_DDRCC_PCC_PC_CFG, 0x60021);
//
    // Bypass power collapsed CSRs to allow access to the PCC CSR's during power collapse // PHY_CSR_CHAIN_BYPASS = 0x1


     HWIO_OUTX(BROADCAST_BASE, DDR_CC_DDRCC_PCC_PC_CFG, 0x64021);

    //Initiate SAVE by  asserting  SW_REQ for power collapse // SW_PC_REQ = 0x1
    
   
   HWIO_OUTX(BROADCAST_BASE, DDR_CC_DDRCC_PCC_PC_CFG, 0x64023);
 

} // End of ddr_phy_hal_pcc_start 


void DDR_PHY_hal_rtn_pcc_restore (DDR_STRUCT *ddr )
{

  
  // Enable broadcast mode CA and DQ PHYs
  HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
             AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, 
             RPM_ALL_CAsDQs
           );

  /// Deassert the PCC request, restore CSR contents// SW_PC_REQ =0x0
  //ryelure  HWIO_OUTX(BROADCAST_BASE,DDR_PHY_DDRPHY_PCC_PC_CFG, 0x6C061);
  //----------------------------------------
  // Repeat the sequence for the DDR CC
  //----------------------------------------

  // Enable broadcast mode DDR CCs
  HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
             AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, 
             RPM_ALL_CCs
           );
  /// Deassert the PCC request, restore CSR contents// SW_PC_PC_REQ = 0x0
 
  HWIO_OUTX(BROADCAST_BASE, DDR_CC_DDRCC_PCC_PC_CFG, 0x64021);

}

void DDR_PHY_hal_rtn_pcc_exit  (DDR_STRUCT *ddr)
{

  
  // Enable broadcast mode CA and DQ PHYs
  HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
             AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, 
             RPM_ALL_CAsDQs
           );

  /// Deassert CSR chain bypass  PHY_CSR_CHAIN_BYPASS = 0x0
 
//ryelure  HWIO_OUTX(BROADCAST_BASE,DDR_PHY_DDRPHY_PCC_PC_CFG, 0x68061);

// Deassert the CPR sensor bypass  // CPR_SENSOR_BYPASS = 0x0

//ryelure  HWIO_OUTX(BROADCAST_BASE, DDR_PHY_DDRPHY_PCC_PC_CFG, 0x60061); // Back to init value
  
    /// Deassert the SW request enable  // SW_PC_REQ_EN

//
  
//ryelure  HWIO_OUTX(BROADCAST_BASE,DDR_PHY_DDRPHY_PCC_PC_CFG, 0x60068);

  //----------------------------------------
  // Repeat the sequence for the DDR CC
  //----------------------------------------
  // Enable broadcast mode DDR CCs
  HWIO_OUTX((DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_SWMAN_OFFSET),
             AHB2PHY_SWMAN_AHB2PHY_BROADCAST_EN_CFG_LOWER, 
             RPM_ALL_CCs
           );

   /// Deassert CSR chain bypass  PHY_CSR_CHAIN_BYPASS = 0x0
    
   HWIO_OUTX(BROADCAST_BASE, DDR_CC_DDRCC_PCC_PC_CFG, 0x60021); // Back to init value
  //
    /// Deassert the SW request enable // SW_PC_REQ_EN
//
   
  HWIO_OUTX(BROADCAST_BASE, DDR_CC_DDRCC_PCC_PC_CFG, 0x60028);

} // End of ddr_phy_hal_pcc_complete 

void DDR_PHY_hal_rtn_pcc_iocal  (DDR_STRUCT *ddr)
{
    // Perform manual IO calibration
    if(ddr->misc.platform_id == (DDR_SOC_MSM8997_V1 >> 16))
    {
        DDR_PHY_hal_cfg_sw_iocal(REG_OFFSET_DDR_PHY_CH(0) + CA0_DDR_PHY_OFFSET);
        DDR_PHY_hal_cfg_sw_iocal(REG_OFFSET_DDR_PHY_CH(1) + CA0_DDR_PHY_OFFSET);
    }
    else
    {
        DDR_PHY_hal_cfg_sw_iocal(REG_OFFSET_DDR_PHY_CH(0) + CA1_DDR_PHY_OFFSET);
        DDR_PHY_hal_cfg_sw_iocal(REG_OFFSET_DDR_PHY_CH(1) + CA1_DDR_PHY_OFFSET);
    }
} // End of ddr_phy_hal_pcc_iocal

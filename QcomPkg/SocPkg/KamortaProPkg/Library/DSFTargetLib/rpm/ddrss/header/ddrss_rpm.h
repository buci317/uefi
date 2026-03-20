/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/header/ddrss_rpm.h#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#ifndef __DDRSS_RPM_H__
#define __DDRSS_RPM_H__

#include "HAL_SNS_DDR.h"
#include "ddr_ss_seq_hwioreg.h"
#include "ddr_ss_seq_hwiobase.h"

#define NUM_CH                    1 // Number of DDR channels
#define NUM_CS                    2 // Number of ranks (chip selects)
#define NUM_DQ_PCH                4 // Number of DQ PHYs
#define NUM_CA_PCH                2 // Number of CA PHYs Per Channel
#define NUM_PLL                   2 // Number of PLLs in DDRCC
#define NUM_DIE_PCH               4 // Number of DRAM Die per Channel
#define NUM_FSP      		  2

#include "ddrss_training_rpm.h"
#include "bimc_rpm.h"
#include "dtts_load_ram_rpm.h"

#include "ddr_phy_rpm.h"

#include "mccc_rpm.h"

#define CONVERT_CYC_TO_PS        1000000000

#define DDR_PHY_OFFSET           0x1000     // DDR PHY Address offset (4k Bytes)
#define CA0_DDR_PHY_OFFSET       0x0000
#define CA1_DDR_PHY_OFFSET       0x1000
#define DQ0_DDR_PHY_OFFSET       0x2000
#define DQ1_DDR_PHY_OFFSET       0x3000
#define DQ2_DDR_PHY_OFFSET       0x4000
#define DQ3_DDR_PHY_OFFSET       0x5000
#define DDR_CC_OFFSET            0x6000

#define REG_OFFSET_DDR_PHY_CH(ch) ((ch == 0)  ? \
                                  DDR_PHY_SS_BASE : \
                                  DDR_PHY_SS_BASE)

#define BROADCAST_BASE DDR_PHY_SS_BASE + SEQ_DDR_SS_DDRSS_AHB2PHY_BROADCAST_SWMAN1_OFFSET

extern uint64 training_address[2][2];

  
void DDRSS_ddr_phy_sw_freq_switch    (DDR_STRUCT *ddr, uint8 ch);
void DDRSS_ddr_phy_sw_freq_switch_PC (DDR_STRUCT *ddr);


void DDRSS_device_reset_cmd(void);

/***************************************************************************************************
 PHY Power Collapse
 ***************************************************************************************************/
void DDR_PHY_DCC_Reset (uint8 ch);

#endif /* __DDRSS_RPM_H__ */
 

 /****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2016, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/ddrss/mccc/mccc10/header/mccc.h#1 $
$DateTime: 2019/05/02 05:29:44 $
$Author: pwbldsvc $
================================================================================*/

#ifndef __MCCC_H__
#define __MCCC_H__

#include "HAL_SNS_DDR.h"
#include "mccc_seq_hwiobase.h"
#include "mccc_seq_hwioreg.h"
#include "target_config_rpm.h"
#include "ddrss.h"
#include "mccc_config.h"
#include "mccc_rpm.h"


// MCCC_Config. One time settings through MCCC calculator
void MCCC_Config(DDR_STRUCT *ddr);
 
// Cold Boot Initialization
boolean MCCC_Init(DDR_STRUCT *ddr, DDR_CHANNEL channel);
boolean MCCC_Init_Cleanup(DDR_STRUCT *ddr, DDR_CHANNEL channel);
boolean MCCC_Init_GHS(DDR_STRUCT *ddr, DDR_CHANNEL channel);
void MCCC_Clk_CBCR_Enable(DDR_STRUCT *ddr, DDR_CHANNEL channel);

#endif // #ifdef _MCCC_H_

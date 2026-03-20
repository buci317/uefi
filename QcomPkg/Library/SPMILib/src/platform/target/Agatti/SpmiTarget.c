/**
 * @file:  SpmiTarget.c
 * 
 * Copyright (c) 2013-2016,2018 by Qualcomm Technologies Incorporated. All Rights Reserved.
 * 
 * $DateTime: 2020/07/30 02:04:31 $
 * $Header: //components/rel/boot.xf/4.1/QcomPkg/Library/SPMILib/src/platform/target/Agatti/SpmiTarget.c#2 $
 * $Change: 25195090 $ 
 * 
 *                              Edit History
 * Date     Description
 * -------  -------------------------------------------------------------------
 * 01/25/18 Remove TimerLib dependency
 * 11/30/16 Remove QcomBaseLib dependency
 * 01/20/15 Multiple bus support
 * 11/3/14  Automatic channel assignment
 * 10/1/13  Initial Version
 */
#include "SpmiHal.h"



//******************************************************************************
// Macros / Definitions / Constants
//******************************************************************************


#define HWIO_MAPSS_CC_SPARE2_REG_ADDR          0x0440E000  
#define HWIO_MAPSS_CC_SPARE2_REG_DATA_MASK     0x00000001
#define HWIO_MAPSS_CC_SPARE2_REG_DATA	       0x00000001

#define HWIO_TLMM_PMIC_HDRV_PULL_CTL_0_ADDR    0x00589000
#define HWIO_TLMM_PMIC_HDRV_PULL_CTL_0_DATA    0x00000800
/**
 * Static Function Declarations and Definitions
 */


//******************************************************************************
// Global Data
//******************************************************************************




//******************************************************************************
// Implemented API Functions
//******************************************************************************


void SpmiTarget_PreInit(void)
{
    /* Set MAPSS_CC_SPARE2_REG[0]  */
    SPMI_HWIO_OUT_MASK(HWIO_MAPSS_CC_SPARE2_REG_ADDR, HWIO_MAPSS_CC_SPARE2_REG_DATA_MASK, HWIO_MAPSS_CC_SPARE2_REG_DATA);
    SPMI_HWIO_OUT(HWIO_TLMM_PMIC_HDRV_PULL_CTL_0_ADDR, HWIO_TLMM_PMIC_HDRV_PULL_CTL_0_DATA);
    return;
}


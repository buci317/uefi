/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                              EDIT HISTORY
$Header: //components/dev/boot.xf/4.1/sacharyy.boot.xf.4.1.boot_kamorta_tip_test_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/boot/target/Kamorta/header/ddr_phy_technology.h#2 $
$DateTime: 2024/04/24 04:24:25 $
$Author: sacharyy $

==============================================================================*/

#define CA_PATTERN_NUM                                               4 
#define PRECS_RISE                                                   0
#define PRECS_FALL                                                   1
#define CS_RISE                                                      2
#define CS_FALL                                                      3
#define POSTCS_RISE                                                  4
#define POSTCS_FALL                                                  5

#define COARSE_VREF_MAX_VALUE       0x37
#define COARSE_VREF_MAX_VALUE_WRITE 0x32 //Limit VREF to max number of possible steps.
#define COARSE_CDC_MAX_VALUE        0x16
#define COARSE_VREF                 (COARSE_VREF_MAX_VALUE + 1)
#define COARSE_CDC                  (COARSE_CDC_MAX_VALUE + 1)

#define FINE_VREF_MAX_VALUE         0x8 
#define FINE_CDC_MAX_VALUE          0x8 
#define FINE_VREF                   (FINE_VREF_MAX_VALUE + 1)
#define FINE_CDC                    (FINE_CDC_MAX_VALUE + 1)
#define FINE_RD_CDC                 0x10
#define PERBIT_CDC_MAX_VALUE        0xF 
#define DBI_WR_PBIT_OFFSET          0

#define COARSE_STEP_IN_PS           60 // 58ps at high voltage
#define FINE_STEP_IN_PS             8  // 9.5ps at high voltage
#define FINE_STEPS_PER_COARSE       8  // changed for periodic training purposes, was 7

#define WRITE_FINE_CDC_MIN          5
#define WRITE_FINE_CDC_MAX          10
#define WRITE_TERMINATED_MR14_VREF  0x19
#define WRITE_UNTERMINATED_MR14_VREF 0x4B
#define MAX_TDQS2DQ_IN_PS           800

#define DQS_VREF                    0x4 //0xF
#define MIN_DTTS_TRACKING_PRFS      0x6

#define LOW_SPEED_HALF_CYC_CONV_THRESHOLD       400  //((COARSE_CDC_MAX_VALUE * COARSE_STEP_IN_PS)/2) //=600ps.
#define LOW_SPEED_NO_HALF_CYC_COARSE_CDC_VALUE  21
#define LOW_SPEED_NO_HALF_CYC_FINE_CDC_VALUE    0
#define LOW_SPEED_NO_HALF_CYC_RETIMER_VALUE     1
#define LOW_SPEED_HALF_CYC_RETIMER_VALUE        0
#define LOW_SPEED_RD_COARSE_CDC_VALUE           10


#define F_RANGE_0                   250000
#define F_RANGE_1                   600000
#define F_RANGE_2                   934000
#define F_RANGE_3                   1150000
#define F_RANGE_4                   1500000
#define F_RANGE_5                   1700000 //1600000
#define F_RANGE_6                   2000000 //1806000
#define F_RANGE_7                   2200000


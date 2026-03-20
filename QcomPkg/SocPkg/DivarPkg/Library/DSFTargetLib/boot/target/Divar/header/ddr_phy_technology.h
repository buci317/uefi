/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                              EDIT HISTORY
$Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/DSFTargetLib/boot/target/Divar/header/ddr_phy_technology.h#3 $
$DateTime: 2021/07/06 07:58:40 $
$Author: pwbldsvc $

==============================================================================*/

#define CA_PATTERN_NUM                                               4 
#define PRECS_RISE                                                   0
#define PRECS_FALL                                                   1
#define CS_RISE                                                      2
#define CS_FALL                                                      3
#define POSTCS_RISE                                                  4
#define POSTCS_FALL                                                  5

#define COARSE_VREF_MAX_VALUE       0x16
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
#define VREF_WR_LP4x_STEP_IN_MV (3.6) // LP4x DRAM side: (0.6% * VDDQ) 
#define DIR_WR                      1
#define DIR_RD                      0
#define COARSE_STEP_IN_PS           45 // 58ps at high voltage
#define FINE_STEP_IN_PS             5  //As per Divar
#define FINE_STEPS_PER_COARSE       9  //As per Divar // As per Bitra //changed for periodic training purposes, was 7
#define VREF_RD_MP_OFFSET_IN_MV     0
#define VREF_RD_HP_OFFSET_IN_MV     36
#define VREF_RD_MP_STEP_IN_MV       9 
#define VREF_RD_HP_STEP_IN_MV       21
#define WR_RANGE0_OFFSET_MV         90 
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
#define F_RANGE_2                   900000
#define F_RANGE_3                   1100000
#define F_RANGE_4                   1500000
#define F_RANGE_5                   1700000 //1600000
#define F_RANGE_6                   2000000 //1806000
#define F_RANGE_7                   2200000


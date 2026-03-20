/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/sacharyy.boot.xf.4.1.boot_kamorta_tip_test_1/QcomPkg/SocPkg/KamortaPkg/Settings/DSF/boot/lpddr4/switchboard_config_lpddr4.c#2 $
$DateTime: 2024/04/24 04:24:25 $
$Author: sacharyy $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/11/14   arindamm     Initial creation for 8994 V1-only code.
================================================================================*/
#if !defined(DSF_LPDDR3)

#include "ddrss.h"
#include "target_config.h"

//_DCC_Mon  : DCC Monitor
uint8 DCC_Training_Switchboard[8][1]=  
                                        {   //_DCC_Mon
                                           {     0 }, // F_RANGE_0  200
                                           {     1 }, // F_RANGE_1  547
                                           {     0 }, // F_RANGE_2  681
                                           {     0 }, // F_RANGE_3  768
                                           {     0 }, // F_RANGE_4  1017
                                           {     0 }, // F_RANGE_5  1353
                                           {     1 }, // F_RANGE_6  1804
                                           {     1 }  // F_RANGE_7  1804
                                        };

//_WRLVL_CF  : CDC sweep coorse and fine
uint8 WRLVL_Training_Switchboard[8][1]=  
                                        {   //_WRLVL_CF
                                           {     0 }, // F_RANGE_0  200
                                           {     0 }, // F_RANGE_1  547
                                           {     0 }, // F_RANGE_2  768
                                           {     0 }, // F_RANGE_3  1017
                                           {     0 }, // F_RANGE_4  1353
                                           {     0 }, // F_RANGE_5  1555
                                           {     0 }, // F_RANGE_6  1804
                                           {     0 }  // F_RANGE_7  2092
                                        };


//_C_CF  : CDC sweep coorse and fine only center
//_C_PB  : CDC sweep coorse, fine and perbit center
//_DCC   : not used yet (reserved)
//_V_FSP1: Vref sweep FSP1  for terminated
//_V_FSB0: Vref sweep FSP0  for non-terminated

uint8 WR_Training_Switchboard[8][5]=  
                                      {//_C_CF,_C_PB,_DCC,_V_FSP1,_V_FSP0
                                       {     0,    0,   0,      0,     0 }, // F_RANGE_0  200
                                       {     0,    0,   0,      0,     0 }, // F_RANGE_1  547
                                       {     1,    0,   0,      0,     1 }, // F_RANGE_2  768
                                       {     1,    0,   0,      0,     0 }, // F_RANGE_3  1017
                                       {     1,    0,   0,      0,     0 }, // F_RANGE_4  1353
                                       {     1,    0,   0,      0,     0 }, // F_RANGE_5  1555
                                       {     1,    1,   0,      1,     0 }, // F_RANGE_6  1804
                                       {     1,    1,   0,      1,     0 }  // F_RANGE_7  2092
                                      };
						 
// _C_CF   : CDC sweep coorse and fine only center
// _C_PB   : CDC sweep coorse, fine and perbit center
// _DCC    : not used yet (reserved)
// _V_FSP1 : Vref sweep HP VRef  for terminated
// _V_FSP0 : Vref sweep MP Vref  for non-terminated

uint8 RD_Training_Switchboard[8][5]=  
                                      {// _C_CF,_C_PB,_DCC, _V_HP , _V_MP
                                       {      0,    0,   0,      0,     0 },// F_RANGE_0   200
                                       {      0,    0,   0,      0,     0 },// F_RANGE_1   547
                                       {      1,    0,   0,      0,     1 },// F_RANGE_2   768
                                       {      1,    0,   0,      0,     0 },// F_RANGE_3   1017
                                       {      1,    0,   0,      0,     0 },// F_RANGE_4   1353
                                       {      1,    0,   0,      0,     0 },// F_RANGE_5   1555
                                       {      1,    1,   1,      1,     0 },// F_RANGE_6   1804
                                       {      1,    1,   1,      1,     0 } // F_RANGE_7   2092
                                      };
uint8 CA_in_PRFS[8][5]=  
                                      {//_C_CCF,_C_PB,_DCC,_V_FSP1,_V_FSP0
                                       {      0,    0,   0,      0,     0 },// F_RANGE_0    200
                                       {      0,    0,   0,      0,     0 },// F_RANGE_1    547
                                       {      0,    0,   0,      0,     0 },// F_RANGE_2    681
                                       {      0,    0,   0,      0,     0 },// F_RANGE_3    768
                                       {      0,    0,   0,      0,     0 },// F_RANGE_4    1017
                                       {      0,    0,   0,      0,     0 },// F_RANGE_5    1353
                                       {      0,    0,   0,      0,     0 },// F_RANGE_6    1550
                                       {      0,    0,   0,      0,     0 } // F_RANGE_7    1804
                                      };



#endif

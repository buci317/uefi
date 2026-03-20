/****************************************************************************
 QUALCOMM Proprietary Design Data
 Copyright (c) 2015, Qualcomm Technologies Incorporated. All rights reserved.
 ****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/bimc/mc230/src/lpddr4/bimc_data_lpddr4_rpm.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "bimc_rpm.h"

#if !defined(DSF_LPDDR3)
//================================================================================================//
// Read and Write Latency Tables
// RL, WL and corresponding MR2 values
//================================================================================================//

struct ecdt_dram_latency_runtime_struct RL_WL_lpddr_struct_lpddr4[] =
{
    /*RL,      RL         RL         RL 
   DBI_OFF_x16 DBI_ON_x16 DBI_OFF_x8 DBI_ON_x8  WL,  MR2,  freq */
   { 6 ,        6 ,         6 ,         6 ,     4 ,  0x00, 266000},  /*   10 < F <= 266MHz  */
   { 10,        12,         10,         12,     6 ,  0x09, 533000},  /*  266 < F <= 533MHz  */
   { 14,        16,         16,         18,     8 ,  0x12, 800000},  /*  533 < F <= 800MHz  */
   { 20,        22,         22,         24,     10,  0x1B, 1066000}, /*  800 < F <= 1066MHz */
   { 24,        28,         26,         30,     12,  0x24, 1333000}, /* 1066 < F <= 1333MHz */
   { 28,        32,         32,         36,     14,  0x2D, 1600000}, /* 1333 < F <= 1600MHz */
   { 32,        36,         36,         40,     16,  0x36, 1866000}, /* 1600 < F <= 1866MHz */
   { 36,        40,         40,         44,     18,  0x3F, 2133000}, /* 1866 < F <= 2133MHz */
};

uint8 RL_WL_freq_range_table_size = sizeof(RL_WL_lpddr_struct_lpddr4)/sizeof(struct ecdt_dram_latency_runtime_struct);


//================================================================================================//
// Frequency tables for other LPDDR4 specific timing parameters
// ODTLon:  ODTLon values.
// MR13_wrdata: MR13 write data used during frequency switch across 2 FSP sets.
//================================================================================================//
uint8 ODTLon[][2]= {
   /*WPRE_1, WPRE_2*/
   { 0x4,    0x4 },     /*   10 < F <= 266MHz  */
   { 0x4,    0x4 },     /*  266 < F <= 533MHz  */
   { 0x4,    0x4 },     /*  533 < F <= 800MHz  */
   { 0x4,    0x4 },     /*  800 < F <= 1066MHz */
   { 0x6,    0x4 },     /* 1066 < F <= 1333MHz */
   { 0x6,    0x6 },     /* 1333 < F <= 1600MHz */
   { 0x8,    0x6 },     /* 1600 < F <= 1866MHz */
   { 0x8,    0x8 }      /* 1866 < F <= 2133MHz */
};

struct ecdt_bimc_freq_switch_params_runtime_struct bimc_freq_switch_params_struct_lpddr4[] =
{
   /* RD-DBI, ODT, FSP, MR1,  MR3,  MR11, freq_switch_params_freq_range */
#if DSF_WR_DBI_EN
   { 0,   0,   0,   0x06,   0xB0,   0x00}, /*   10 < F <= 266MHz  */
   { 0,   0,   0,   0x16,   0xB0,   0x00}, /*  266 < F <= 533MHz  */
   { 0,   0,   0,   0x26,   0xB0,   0x00}, /*  533 < F <= 800MHz  */
   { 0,   1,   1,   0x36,   0xB0,   0x34}, /*  800 < F <= 1066MHz */
   { 0,   1,   1,   0x4E,   0xB0,   0x34}, /* 1066 < F <= 1333MHz */
   { 0,   1,   1,   0x5E,   0xB0,   0x34}, /* 1333 < F <= 1600MHz */
   { 0,   1,   1,   0x6E,   0xB2,   0x34}, /* 1600 < F <= 1866MHz */
   { 0,   1,   1,   0x7E,   0xB2,   0x34}, /* 1866 < F <= 2133MHz */
#else
   { 0,   0,   0,   0x06,   0x30,   0x00}, /*   10 < F <= 266MHz  */
   { 0,   0,   0,   0x16,   0x30,   0x00}, /*  266 < F <= 533MHz  */
   { 0,   0,   0,   0x26,   0x30,   0x00}, /*  533 < F <= 800MHz  */
   { 0,   1,   1,   0x36,   0x30,   0x34}, /*  800 < F <= 1066MHz */
   { 0,   1,   1,   0x4E,   0x30,   0x34}, /* 1066 < F <= 1333MHz */
   { 0,   1,   1,   0x5E,   0x30,   0x34}, /* 1333 < F <= 1600MHz */
   { 0,   1,   1,   0x6E,   0x32,   0x34}, /* 1600 < F <= 1866MHz */
   { 0,   1,   1,   0x7E,   0x32,   0x34}, /* 1866 < F <= 2133MHz */
#endif
};

struct ecdt_bimc_freq_switch_params_runtime_struct bimc_freq_switch_params_struct_lp4x[] =
{
   /* RD-DBI, ODT, FSP, MR1,  MR3,  MR11, freq_switch_params_freq_range */
#if DSF_WR_DBI_EN
   { 0,   0,   0,   0x06,   0xB0,   0x00}, /*   10 < F <= 266MHz  */
   { 0,   0,   0,   0x16,   0xB0,   0x00}, /*  266 < F <= 533MHz  */
   { 0,   0,   0,   0x26,   0xB0,   0x00}, /*  533 < F <= 800MHz  */
   { 0,   1,   1,   0x36,   0xB0,   0x33}, /*  800 < F <= 1066MHz */
   { 0,   1,   1,   0x4E,   0xB0,   0x33}, /* 1066 < F <= 1333MHz */
   { 0,   1,   1,   0x5E,   0xB0,   0x33}, /* 1333 < F <= 1600MHz */
   { 0,   1,   1,   0x6E,   0xB2,   0x33}, /* 1600 < F <= 1866MHz */
   { 0,   1,   1,   0x7E,   0xB2,   0x33}, /* 1866 < F <= 2133MHz */
#else                                  
   { 0,   0,   0,   0x06,   0x30,   0x00}, /*   10 < F <= 266MHz  */
   { 0,   0,   0,   0x16,   0x30,   0x00}, /*  266 < F <= 533MHz  */
   { 0,   0,   0,   0x26,   0x30,   0x00}, /*  533 < F <= 800MHz  */
   { 0,   1,   1,   0x36,   0x30,   0x33}, /*  800 < F <= 1066MHz */
   { 0,   1,   1,   0x4E,   0x30,   0x33}, /* 1066 < F <= 1333MHz */
   { 0,   1,   1,   0x5E,   0x30,   0x33}, /* 1333 < F <= 1600MHz */
   { 0,   1,   1,   0x6E,   0x32,   0x33}, /* 1600 < F <= 1866MHz */
   { 0,   1,   1,   0x7E,   0x32,   0x33}, /* 1866 < F <= 2133MHz */
#endif
};

uint8 bimc_freq_switch_params_table_size = sizeof(bimc_freq_switch_params_struct_lpddr4)/sizeof(struct ecdt_bimc_freq_switch_params_runtime_struct);


uint8 MR13_wrdata[][2] = {

   /*MR13_1, MR13_2*/
   { 0x58,   0x10},    /*  Next clock FSP Set 0  */
   { 0x98,   0xD0}     /*  Next clock FSP Set 1  */
   /*   FSP Set 0
        MR13_1 = 0x58; //FSP-OP=0, FSP-WR=1, VRCG=1, RRO=1
        MR13_2 = 0x10; //FSP-OP=0, FSP-WR=0, VRCG=0, RR0=1

        FSP Set 1
        MR13_1 = 0x98; //FSP-OP=1, FSP-WR=0, VRCG=1, RR0=1
        MR13_2 = 0xD0; //FSP-OP=1, FSP-WR=1, VRCG=0, RR0=1
   */
};

#endif



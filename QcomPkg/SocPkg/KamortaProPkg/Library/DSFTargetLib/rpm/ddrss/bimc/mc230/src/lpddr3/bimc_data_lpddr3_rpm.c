/****************************************************************************/
/*==============================================================================
                                EDIT HISTORY

$Header: //components/dev/boot.xf/4.1/skavati.boot.xf.4.1.km_1/QcomPkg/SocPkg/KamortaPkg/Library/DSFTargetLib/rpm/ddrss/bimc/mc230/src/lpddr3/bimc_data_lpddr3_rpm.c#1 $
$DateTime: 2024/04/15 11:49:10 $
$Author: skavati $
================================================================================
when       who          what, where, why
--------   ---          --------------------------------------------------------
05/04/14   arindamm     First edit history header. Add new entries at top.
================================================================================*/

#include "bimc_rpm.h"

#if defined(DSF_LPDDR3)
//================================================================================================//
// Read and Write Latency Tables
// RL, WL and corresponding MR2 values
//================================================================================================//
struct ecdt_dram_latency_runtime_struct RL_WL_lpddr_struct_lpddr3[] =
{
   /*RL,  WL, MR2  ,  freq*/
   { 6 ,  3,  0x04 , 400000 },  /* 0   < F <= 400MHz */
   { 8 ,  4,  0x06 , 533000 },  /* 400 < F <= 533MHz */
   { 9 ,  5,  0x07 , 600000 },  /* 533 < F <= 600MHz */
   { 10,  6,  0x08 , 667000 },  /* 600 < F <= 667MHz */
   { 11,  6,  0x09 , 733000 },  /* 667 < F <= 733MHz */
   { 12,  6,  0xa  , 800000 },  /* 733 < F <= 800MHz */
   { 14,  8,  0xc  , 933000 },  /* 800 < F <= 933MHz */
   { 16,  8,  0xe  , 1066000},  /* 933 < F <= 1066MHz */
   {  0,  0,    0  ,       0},  /* reserved */
   {  0,  0,    0  ,       0},  /* reserved */
   {  0,  0,    0  ,       0},  /* reserved */
   {  0,  0,    0  ,       0},  /* reserved */
   {  0,  0,    0  ,       0},  /* reserved */
   {  0,  0,    0  ,       0},  /* reserved */
   {  0,  0,    0  ,       0},  /* reserved */
   {  0,  0,    0  ,       0}   /* reserved */
};

uint8 RL_WL_freq_range_table_size = sizeof(RL_WL_lpddr_struct_lpddr3)/sizeof(struct ecdt_dram_latency_runtime_struct);

struct ecdt_bimc_freq_switch_params_runtime_struct bimc_freq_switch_params_struct_lpddr3[] =
{
   /* MR3,  freq_switch_params_freq_range */
   // {0x03,    211200}, /*  10  < F <= 400MHz, WR-pre =1, DBI_WR=1          */
   // {0x01,    422400}, /* 400  < F <= 750MHz, PU-CAL=Vddq/2.5              */
   // {0x01,    844800}, /* 750  < F <= 1000MHz,                             */
   // {0x02,    931200}, /* 1000 < F <= 1295MHz CA-ODT=Rzq/2, DQ-ODT=Rzq/3   */
   // {   0,         0}, /* 1295 < F <= 1570MHz RD-PRE=1,  DQ ODT = 80ohm    */
   // {   0,         0}, /* 1570 < F <= 1890MHz WR-PST =1, DQ ODT = 60ohm    */
   // {   0,         0}, /* reserved                                         */
   // {   0,         0}  /* reserved                                         */
   
   /* MR3,  freq_switch_params_freq_range */
   {0x01,    211200}, /*  10  < F <= 400MHz, WR-pre =1, DBI_WR=1          */
   {0x01,    422400}, /* 400  < F <= 750MHz, PU-CAL=Vddq/2.5              */
   {0x01,    844800}, /* 750  < F <= 1000MHz,                             */
   {0x01,    931200}, /* 1000 < F <= 1295MHz CA-ODT=Rzq/2, DQ-ODT=Rzq/3   */
   {   0,         0}, /* 1295 < F <= 1570MHz RD-PRE=1,  DQ ODT = 80ohm    */
   {   0,         0}, /* 1570 < F <= 1890MHz WR-PST =1, DQ ODT = 60ohm    */
   {   0,         0}, /* reserved                                         */
   {   0,         0}  /* reserved                                         */
};

/* 2D array to place vendor generic MR3 settings - selection is based on Manf.ID read from DRAM */
struct ecdt_bimc_freq_switch_params_runtime_struct bimc_freq_switch_params_struct_lpddr3_vendor_spec[] =
{
	//Vendor Specific TMRS - TO BE MODIFIED/ADDED as per Vendor specific needs
		/* MR3,  freq_switch_params_freq_range */
		{0x01,    211200}, /*  10  < F <= 400MHz, WR-pre =1, DBI_WR=1          */
		{0x01,    422400}, /* 400  < F <= 750MHz, PU-CAL=Vddq/2.5              */
		{0x01,    844800}, /* 750  < F <= 1000MHz,                             */
		{0x01,    931200}, /* 1000 < F <= 1295MHz CA-ODT=Rzq/2, DQ-ODT=Rzq/3   */
		{   0,         0}, /* 1295 < F <= 1570MHz RD-PRE=1,  DQ ODT = 80ohm    */
		{   0,         0}, /* 1570 < F <= 1890MHz WR-PST =1, DQ ODT = 60ohm    */
		{   0,         0}, /* reserved                                         */
		{   0,         0}  /* reserved                                         */
	
};

uint8 bimc_freq_switch_params_table_size = sizeof(bimc_freq_switch_params_struct_lpddr3)/sizeof(struct ecdt_bimc_freq_switch_params_runtime_struct);

#endif


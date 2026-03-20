/*******************************************************************************
 *
 * Copyright (c) 2024 Qualcomm Technologies, Inc.
 * All Rights Reserved.
 * QUALCOMM Proprietary and Confidential.
 *
 * THIS IS AUTO-GENERATED CPR CONFIG FILE FOR Kamorta.
 *
 * DateTime: 2024/05/31 05:42:05
 *
 *******************************************************************************/

#include "cpr_data.h"
#include "cpr_image_target_init.h"
#include "cpr_target_hwio.h"


//hash value of Voltage Plan file (extracted all cell values)
static char voltage_plan_hash_value[] = "A4602BF8D4E870B3A088390987C0C6D3";


/*******************************************************************************
********************************************************************************
**
** Voltage Plan Data
**
********************************************************************************
********************************************************************************/

static cpr_margin_cfg margins_5012 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 3, .openLoop =    5000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_fuse_data  fuses_4284939499 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR6_TARG_VOLT_SVS2) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_margin_cfg margins_12 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 3, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_fuse_data  fuses_2821595008 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR6_TARG_VOLT_SVS) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_margin_cfg margins_9988 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 3, .openLoop =  -10000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_fuse_data  fuses_0 =
{
    .volt       = NULL,
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_fuse_data  fuses_234658588 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR6_TARG_VOLT_NOM) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_margin_cfg margins_19988 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 3, .openLoop =  -20000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_fuse_data  fuses_1248383429 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR6_TARG_VOLT_TUR) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


/*
 * LPI_CX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_9470596171 =
{
    .modesCount      = 5,
    .tempAdjCfg      = NULL,
    .kvCfg           = NULL,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_LOW_SVS,
                                                    CPR_VOLTAGE_MODE_SVS,
                                                    CPR_VOLTAGE_MODE_SVS_L1,
                                                    CPR_VOLTAGE_MODE_NOMINAL,
                                                    CPR_VOLTAGE_MODE_TURBO },
    .modes           = (struct cpr_voltage_data[]) {
        // LOW_SVS
        {.fref = 592000, .freqDelta =       0, .fuses = &fuses_4284939499, .quotients = NULL, .margins = &margins_5012,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  648000, .floor =  504000, .freq =       0, .interplEnabled = 0} } },

        // SVS
        {.fref = 664000, .freqDelta =       0, .fuses = &fuses_2821595008, .quotients = NULL, .margins = &margins_12,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  592000, .freq =       0, .interplEnabled = 0} } },

        // SVS_L1
        {.fref = 736000, .freqDelta =       0, .fuses = &fuses_0, .quotients = NULL, .margins = &margins_9988,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  800000, .floor =  648000, .freq =       0, .interplEnabled = 53} } },

        // NOMINAL
        {.fref = 800000, .freqDelta =       0, .fuses = &fuses_234658588, .quotients = NULL, .margins = &margins_9988,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  872000, .floor =  704000, .freq =       0, .interplEnabled = 0} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_1248383429, .quotients = NULL, .margins = &margins_19988,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  792000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_version  ver_SS_1_0_1_255 = { .foundry = CPR_FOUNDRY_SS, .min = CPR_CHIPINFO_VERSION(1,0), .max = CPR_CHIPINFO_VERSION(1,255) };


static cpr_fuse_data  fuses_177287926 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_MSB, CPR2_TARG_VOLT_NOM) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


/*
 * WLAN Voltage Plan
 */
static cpr_voltage_plan voltage_plan_1328374280 =
{
    .modesCount      = 1,
    .tempAdjCfg      = NULL,
    .kvCfg           = NULL,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_NOMINAL },
    .modes           = (struct cpr_voltage_data[]) {
        // NOMINAL
        {.fref = 664000, .freqDelta =       0, .fuses = &fuses_177287926, .quotients = NULL, .margins = &margins_12,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  592000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_version  ver_GF_1_0_1_255 = { .foundry = CPR_FOUNDRY_GF, .min = CPR_CHIPINFO_VERSION(1,0), .max = CPR_CHIPINFO_VERSION(1,255) };


static cpr_fuse_data  fuses_3152206895 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR7_TARG_VOLT_NOM) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_fuse_data  fuses_3872065414 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR7_TARG_VOLT_TUR) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


/*
 * LPI_MX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_7083254293 =
{
    .modesCount      = 2,
    .tempAdjCfg      = NULL,
    .kvCfg           = NULL,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_NOMINAL,
                                                    CPR_VOLTAGE_MODE_TURBO },
    .modes           = (struct cpr_voltage_data[]) {
        // NOMINAL
        {.fref = 848000, .freqDelta =       0, .fuses = &fuses_3152206895, .quotients = NULL, .margins = &margins_12,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  848000, .freq =       0, .interplEnabled = 0} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_3872065414, .quotients = NULL, .margins = &margins_12,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  848000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_7988 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 3, .openLoop =   -8000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


/*
 * LPI_CX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_11781097913 =
{
    .modesCount      = 5,
    .tempAdjCfg      = NULL,
    .kvCfg           = NULL,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_LOW_SVS,
                                                    CPR_VOLTAGE_MODE_SVS,
                                                    CPR_VOLTAGE_MODE_SVS_L1,
                                                    CPR_VOLTAGE_MODE_NOMINAL,
                                                    CPR_VOLTAGE_MODE_TURBO },
    .modes           = (struct cpr_voltage_data[]) {
        // LOW_SVS
        {.fref = 592000, .freqDelta =       0, .fuses = &fuses_4284939499, .quotients = NULL, .margins = &margins_9988,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  648000, .floor =  504000, .freq =       0, .interplEnabled = 0} } },

        // SVS
        {.fref = 664000, .freqDelta =       0, .fuses = &fuses_2821595008, .quotients = NULL, .margins = &margins_12,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  592000, .freq =       0, .interplEnabled = 0} } },

        // SVS_L1
        {.fref = 736000, .freqDelta =       0, .fuses = &fuses_0, .quotients = NULL, .margins = &margins_7988,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  800000, .floor =  648000, .freq =       0, .interplEnabled = 53} } },

        // NOMINAL
        {.fref = 800000, .freqDelta =       0, .fuses = &fuses_234658588, .quotients = NULL, .margins = &margins_12,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  872000, .floor =  704000, .freq =       0, .interplEnabled = 0} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_1248383429, .quotients = NULL, .margins = &margins_19988,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  792000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_640018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =    8000, .closedLoop =   80000, .maxFloorToCeil =  56000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_28596251130 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro = 10, .quotient =  779, .thread_id =  0 },
                                      { .ro = 15, .quotient =  603, .thread_id =  0 },
                                      { .ro =  4, .quotient =  672, .thread_id =  1 },
                                      { .ro =  6, .quotient =  740, .thread_id =  1 } }  } ,
                                      
	{ .count = 7, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  8, .quotient =  418, .thread_id =  0 },
                                      { .ro =  9, .quotient =  569, .thread_id =  0 },
                                      { .ro = 10, .quotient =  780, .thread_id =  0 },
                                      { .ro = 13, .quotient =  560, .thread_id =  0 },
                                      { .ro = 15, .quotient =  603, .thread_id =  0 },
                                      { .ro =  4, .quotient =  672, .thread_id =  1 },
                                      { .ro =  6, .quotient =  740, .thread_id =  1 } }  }  },
};


static cpr_fuse_data  fuses_5682902217 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_MSB, CPR1_TARG_VOLT_NOM) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_LSB, CPR1_TARG_VOLT_OFFSET_NOM) } } },
};


static cpr_margin_cfg margins_652018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =       0, .closedLoop =   68000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_21036028106 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro = 10, .quotient =  867, .thread_id =  0 },
                                      { .ro = 15, .quotient =  678, .thread_id =  0 },
                                      { .ro =  4, .quotient =  738, .thread_id =  1 },
                                      { .ro =  6, .quotient =  814, .thread_id =  1 } }  } ,
                                      
	{ .count = 7, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  8, .quotient =  469, .thread_id =  0 },
                                      { .ro =  9, .quotient =  616, .thread_id =  0 },
                                      { .ro = 10, .quotient =  868, .thread_id =  0 },
                                      { .ro = 13, .quotient =  605, .thread_id =  0 },
                                      { .ro = 15, .quotient =  678, .thread_id =  0 },
                                      { .ro =  4, .quotient =  738, .thread_id =  1 },
                                      { .ro =  6, .quotient =  814, .thread_id =  1 } }  }  },
};


static cpr_fuse_data  fuses_4806965601 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_MSB, CPR1_TARG_VOLT_TUR) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_LSB, CPR1_TARG_VOLT_OFFSET_TUR) } } },
};


static cpr_margin_cfg margins_752012 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 3, .openLoop =   25000, .closedLoop =   93000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


static cpr_kv_cfg_rev  kvs_74933535615 =
{
    .count = 1,
    .data = ( struct cpr_kv_cfg[]) { 
	{ .count = 32, .cprRevMin = 0, .cprRevMax = 255,  .kvs = ( cpr_kv[]) {
 									  { .ro =  0, .kv =  240, .thread_id =  0 },
                                      { .ro =  1, .kv =  286, .thread_id =  0 },
                                      { .ro =  2, .kv =  214, .thread_id =  0 },
                                      { .ro =  3, .kv =  239, .thread_id =  0 },
                                      { .ro =  4, .kv =  248, .thread_id =  0 },
                                      { .ro =  5, .kv =  282, .thread_id =  0 },
                                      { .ro =  6, .kv =  243, .thread_id =  0 },
                                      { .ro =  7, .kv =  258, .thread_id =  0 },
                                      { .ro =  8, .kv =  112, .thread_id =  0 },
                                      { .ro =  9, .kv =  108, .thread_id =  0 },
                                      { .ro = 10, .kv =  223, .thread_id =  0 },
                                      { .ro = 11, .kv =  224, .thread_id =  0 },
                                      { .ro = 12, .kv =   91, .thread_id =  0 },
                                      { .ro = 13, .kv =  108, .thread_id =  0 },
                                      { .ro = 14, .kv =  204, .thread_id =  0 },
                                      { .ro = 15, .kv =  180, .thread_id =  0 },
                                      { .ro =  0, .kv =  147, .thread_id =  1 },
                                      { .ro =  1, .kv =  168, .thread_id =  1 },
                                      { .ro =  2, .kv =  165, .thread_id =  1 },
                                      { .ro =  3, .kv =  160, .thread_id =  1 },
                                      { .ro =  4, .kv =  159, .thread_id =  1 },
                                      { .ro =  5, .kv =  161, .thread_id =  1 },
                                      { .ro =  6, .kv =  171, .thread_id =  1 },
                                      { .ro =  7, .kv =  154, .thread_id =  1 },
                                      { .ro =  8, .kv =  168, .thread_id =  1 },
                                      { .ro =  9, .kv =  172, .thread_id =  1 },
                                      { .ro = 10, .kv =  180, .thread_id =  1 },
                                      { .ro = 11, .kv =  164, .thread_id =  1 },
                                      { .ro = 12, .kv =  286, .thread_id =  1 },
                                      { .ro = 13, .kv =  276, .thread_id =  1 },
                                      { .ro = 14, .kv =  212, .thread_id =  1 },
                                      { .ro = 15, .kv =  271, .thread_id =  1 } }  }  },
};


/*
 * MX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_7303848973 =
{
    .modesCount      = 3,
    .tempAdjCfg      = NULL,
    .kvCfg           = &kvs_74933535615,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_NOMINAL_L1,
                                                    CPR_VOLTAGE_MODE_TURBO_L1,
                                                    CPR_VOLTAGE_MODE_SUPER_TURBO },
    .modes           = (struct cpr_voltage_data[]) {
        // NOMINAL_L1
        {.fref = 848000, .freqDelta =       0, .fuses = &fuses_5682902217, .quotients = &quotients_28596251130, .margins = &margins_640018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  848000, .freq =       0, .interplEnabled = 0} } },

        // TURBO_L1
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_4806965601, .quotients = &quotients_21036028106, .margins = &margins_652018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  848000, .freq =       0, .interplEnabled = 0} } },

        // SUPER_TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_4806965601, .quotients = &quotients_21036028106, .margins = &margins_752012,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling = 1016000, .floor =  848000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_631018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =   20000, .closedLoop =   73000, .maxFloorToCeil =  56000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_622018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =       0, .closedLoop =   58000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_1580018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =   25000, .closedLoop =   83000, .maxFloorToCeil =  64000, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =   50000, .closedLoop =  120000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


/*
 * MX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_6538468788 =
{
    .modesCount      = 3,
    .tempAdjCfg      = NULL,
    .kvCfg           = &kvs_74933535615,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_NOMINAL_L1,
                                                    CPR_VOLTAGE_MODE_TURBO_L1,
                                                    CPR_VOLTAGE_MODE_SUPER_TURBO },
    .modes           = (struct cpr_voltage_data[]) {
        // NOMINAL_L1
        {.fref = 848000, .freqDelta =       0, .fuses = &fuses_5682902217, .quotients = &quotients_28596251130, .margins = &margins_631018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  848000, .freq =       0, .interplEnabled = 0} } },

        // TURBO_L1
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_4806965601, .quotients = &quotients_21036028106, .margins = &margins_622018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  848000, .freq =       0, .interplEnabled = 0} } },

        // SUPER_TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_4806965601, .quotients = &quotients_21036028106, .margins = &margins_1580018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling = 1016000, .floor =  848000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_415018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -20000, .closedLoop =   33000, .maxFloorToCeil =  48000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_14883307281 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 3, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro =  1, .quotient =  246, .thread_id =  0 },
                                      { .ro =  2, .quotient =  180, .thread_id =  0 },
                                      { .ro = 14, .quotient =  194, .thread_id =  0 } }  } ,
                                      
	{ .count = 4, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  1, .quotient =  246, .thread_id =  0 },
                                      { .ro =  2, .quotient =  180, .thread_id =  0 },
                                      { .ro =  8, .quotient =  288, .thread_id =  0 },
                                      { .ro = 14, .quotient =  194, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_2188967500 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_SVS2) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_MSB, CPR0_TARG_VOLT_OFFSET_SVS2) } } },
};


static cpr_margin_cfg margins_523018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =       0, .closedLoop =   53000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_16714225881 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 5, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro =  1, .quotient =  378, .thread_id =  0 },
                                      { .ro =  2, .quotient =  287, .thread_id =  0 },
                                      { .ro =  4, .quotient =  393, .thread_id =  0 },
                                      { .ro =  7, .quotient =  533, .thread_id =  0 },
                                      { .ro = 14, .quotient =  315, .thread_id =  0 } }  } ,
                                      
	{ .count = 5, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  1, .quotient =  378, .thread_id =  0 },
                                      { .ro =  4, .quotient =  393, .thread_id =  0 },
                                      { .ro =  7, .quotient =  533, .thread_id =  0 },
                                      { .ro =  8, .quotient =  412, .thread_id =  0 },
                                      { .ro = 14, .quotient =  315, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_3586501535 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_SVS) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_OFFSET_SVS) } } },
};


static cpr_margin_cfg margins_535018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =       0, .closedLoop =   57000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_19125781341 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 5, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro =  1, .quotient =  487, .thread_id =  0 },
                                      { .ro =  2, .quotient =  381, .thread_id =  0 },
                                      { .ro =  4, .quotient =  496, .thread_id =  0 },
                                      { .ro =  7, .quotient =  646, .thread_id =  0 },
                                      { .ro = 14, .quotient =  419, .thread_id =  0 } }  } ,
                                      
	{ .count = 5, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  1, .quotient =  487, .thread_id =  0 },
                                      { .ro =  4, .quotient =  496, .thread_id =  0 },
                                      { .ro =  7, .quotient =  646, .thread_id =  0 },
                                      { .ro =  8, .quotient =  516, .thread_id =  0 },
                                      { .ro = 14, .quotient =  419, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_690679006 =
{
    .volt       = NULL,
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_LSB, CPR0_TARG_VOLT_OFFSET_SVSL1) } } },
};


static cpr_margin_cfg margins_419018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -20000, .closedLoop =   25000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_20760720470 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  610, .thread_id =  0 },
                                      { .ro =  7, .quotient =  752, .thread_id =  0 },
                                      { .ro =  8, .quotient =  642, .thread_id =  0 },
                                      { .ro = 11, .quotient =  793, .thread_id =  0 } }  } ,
                                      
	{ .count = 4, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  610, .thread_id =  0 },
                                      { .ro =  7, .quotient =  752, .thread_id =  0 },
                                      { .ro =  8, .quotient =  642, .thread_id =  0 },
                                      { .ro = 11, .quotient =  793, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_5047327515 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_NOM) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_OFFSET_NOM) } } },
};


static cpr_margin_cfg margins_511018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -10000, .closedLoop =   43000, .maxFloorToCeil =  56000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_18430132328 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  672, .thread_id =  0 },
                                      { .ro =  7, .quotient =  816, .thread_id =  0 },
                                      { .ro =  8, .quotient =  712, .thread_id =  0 },
                                      { .ro = 11, .quotient =  859, .thread_id =  0 } }  } ,
                                      
	{ .count = 4, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  672, .thread_id =  0 },
                                      { .ro =  7, .quotient =  816, .thread_id =  0 },
                                      { .ro =  8, .quotient =  712, .thread_id =  0 },
                                      { .ro = 11, .quotient =  859, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_1529366282 =
{
    .volt       = NULL,
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_LSB, CPR0_TARG_VOLT_OFFSET_NOML1) } } },
};


static cpr_margin_cfg margins_515018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -10000, .closedLoop =   35000, .maxFloorToCeil =  60000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_18704405540 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  738, .thread_id =  0 },
                                      { .ro =  7, .quotient =  883, .thread_id =  0 },
                                      { .ro =  8, .quotient =  781, .thread_id =  0 },
                                      { .ro = 11, .quotient =  928, .thread_id =  0 } }  } ,
                                      
	{ .count = 4, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  738, .thread_id =  0 },
                                      { .ro =  7, .quotient =  883, .thread_id =  0 },
                                      { .ro =  8, .quotient =  781, .thread_id =  0 },
                                      { .ro = 11, .quotient =  928, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_3504360139 =
{
    .volt       = NULL,
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_OFFSET_TUR) } } },
};


static cpr_margin_cfg margins_567018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -10000, .closedLoop =   43000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_16062279955 =
{
    .count = 2,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 1,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  831, .thread_id =  0 },
                                      { .ro =  7, .quotient =  972, .thread_id =  0 },
                                      { .ro =  8, .quotient =  878, .thread_id =  0 },
                                      { .ro = 11, .quotient = 1020, .thread_id =  0 } }  } ,
                                      
	{ .count = 4, .cprRevMin = 2, .cprRevMax = 3,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  831, .thread_id =  0 },
                                      { .ro =  7, .quotient =  972, .thread_id =  0 },
                                      { .ro =  8, .quotient =  878, .thread_id =  0 },
                                      { .ro = 11, .quotient = 1020, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_4297722607 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_TURL1) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_MSB, CPR0_TARG_VOLT_OFFSET_TURL1) } } },
};


static cpr_margin_cfg margins_633018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =    5000, .closedLoop =   60000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


static cpr_kv_cfg_rev  kvs_33754206728 =
{
    .count = 1,
    .data = ( struct cpr_kv_cfg[]) { 
	{ .count = 16, .cprRevMin = 0, .cprRevMax = 255,  .kvs = ( cpr_kv[]) {
 									  { .ro =  0, .kv =  149, .thread_id =  0 },
                                      { .ro =  1, .kv =  185, .thread_id =  0 },
                                      { .ro =  2, .kv =  167, .thread_id =  0 },
                                      { .ro =  3, .kv =  174, .thread_id =  0 },
                                      { .ro =  4, .kv =  167, .thread_id =  0 },
                                      { .ro =  5, .kv =  185, .thread_id =  0 },
                                      { .ro =  6, .kv =  181, .thread_id =  0 },
                                      { .ro =  7, .kv =  175, .thread_id =  0 },
                                      { .ro =  8, .kv =  177, .thread_id =  0 },
                                      { .ro =  9, .kv =  197, .thread_id =  0 },
                                      { .ro = 10, .kv =  190, .thread_id =  0 },
                                      { .ro = 11, .kv =  185, .thread_id =  0 },
                                      { .ro = 12, .kv =  308, .thread_id =  0 },
                                      { .ro = 13, .kv =  312, .thread_id =  0 },
                                      { .ro = 14, .kv =  214, .thread_id =  0 },
                                      { .ro = 15, .kv =  296, .thread_id =  0 } }  }  },
};


/*
 * CX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_22063146813 =
{
    .modesCount      = 8,
    .tempAdjCfg      = NULL,
    .kvCfg           = &kvs_33754206728,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_LOW_SVS,
                                                    CPR_VOLTAGE_MODE_SVS,
                                                    CPR_VOLTAGE_MODE_SVS_L1,
                                                    CPR_VOLTAGE_MODE_NOMINAL,
                                                    CPR_VOLTAGE_MODE_NOMINAL_L1,
                                                    CPR_VOLTAGE_MODE_TURBO,
                                                    CPR_VOLTAGE_MODE_TURBO_L1,
                                                    CPR_VOLTAGE_MODE_SUPER_TURBO },
    .modes           = (struct cpr_voltage_data[]) {
        // LOW_SVS
        {.fref = 588000, .freqDelta =       0, .fuses = &fuses_2188967500, .quotients = &quotients_14883307281, .margins = &margins_415018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  644000, .floor =  504000, .freq =       0, .interplEnabled = 0} } },

        // SVS
        {.fref = 668000, .freqDelta =       0, .fuses = &fuses_3586501535, .quotients = &quotients_16714225881, .margins = &margins_523018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  588000, .freq =       0, .interplEnabled = 0} } },

        // SVS_L1
        {.fref = 732000, .freqDelta =       0, .fuses = &fuses_690679006, .quotients = &quotients_19125781341, .margins = &margins_535018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  800000, .floor =  644000, .freq =       0, .interplEnabled = 48} } },

        // NOMINAL
        {.fref = 800000, .freqDelta =       0, .fuses = &fuses_5047327515, .quotients = &quotients_20760720470, .margins = &margins_419018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  872000, .floor =  704000, .freq =       0, .interplEnabled = 0} } },

        // NOMINAL_L1
        {.fref = 852000, .freqDelta =       0, .fuses = &fuses_1529366282, .quotients = &quotients_18430132328, .margins = &margins_511018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  744000, .freq =       0, .interplEnabled = 28} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_3504360139, .quotients = &quotients_18704405540, .margins = &margins_515018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  988000, .floor =  788000, .freq =       0, .interplEnabled = 55} } },

        // TURBO_L1
        {.fref = 988000, .freqDelta =       0, .fuses = &fuses_4297722607, .quotients = &quotients_16062279955, .margins = &margins_567018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling = 1076000, .floor =  856000, .freq =  950000, .interplEnabled = 0} } },

        // SUPER_TURBO
        {.fref = 988000, .freqDelta =  100000, .fuses = &fuses_4297722607, .quotients = &quotients_16062279955, .margins = &margins_633018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling = 1112000, .floor =  856000, .freq = 1050000, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_460018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =   -5000, .closedLoop =   43000, .maxFloorToCeil =  48000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_540018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =    5000, .closedLoop =   57000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_524018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =   -5000, .closedLoop =   55000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_474018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -10000, .closedLoop =   40000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_494018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -15000, .closedLoop =   39000, .maxFloorToCeil =  56000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_522018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -15000, .closedLoop =   39000, .maxFloorToCeil =  60000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_568018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =  -15000, .closedLoop =   45000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_668018 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 3, .openLoop =   10000, .closedLoop =   70000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


/*
 * CX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_14722579857 =
{
    .modesCount      = 8,
    .tempAdjCfg      = NULL,
    .kvCfg           = &kvs_33754206728,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_LOW_SVS,
                                                    CPR_VOLTAGE_MODE_SVS,
                                                    CPR_VOLTAGE_MODE_SVS_L1,
                                                    CPR_VOLTAGE_MODE_NOMINAL,
                                                    CPR_VOLTAGE_MODE_NOMINAL_L1,
                                                    CPR_VOLTAGE_MODE_TURBO,
                                                    CPR_VOLTAGE_MODE_TURBO_L1,
                                                    CPR_VOLTAGE_MODE_SUPER_TURBO },
    .modes           = (struct cpr_voltage_data[]) {
        // LOW_SVS
        {.fref = 588000, .freqDelta =       0, .fuses = &fuses_2188967500, .quotients = &quotients_14883307281, .margins = &margins_460018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  644000, .floor =  504000, .freq =       0, .interplEnabled = 0} } },

        // SVS
        {.fref = 668000, .freqDelta =       0, .fuses = &fuses_3586501535, .quotients = &quotients_16714225881, .margins = &margins_540018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  588000, .freq =       0, .interplEnabled = 0} } },

        // SVS_L1
        {.fref = 732000, .freqDelta =       0, .fuses = &fuses_690679006, .quotients = &quotients_19125781341, .margins = &margins_524018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  800000, .floor =  644000, .freq =       0, .interplEnabled = 48} } },

        // NOMINAL
        {.fref = 800000, .freqDelta =       0, .fuses = &fuses_5047327515, .quotients = &quotients_20760720470, .margins = &margins_474018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  872000, .floor =  704000, .freq =       0, .interplEnabled = 0} } },

        // NOMINAL_L1
        {.fref = 852000, .freqDelta =       0, .fuses = &fuses_1529366282, .quotients = &quotients_18430132328, .margins = &margins_494018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  744000, .freq =       0, .interplEnabled = 28} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_3504360139, .quotients = &quotients_18704405540, .margins = &margins_522018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  988000, .floor =  788000, .freq =       0, .interplEnabled = 55} } },

        // TURBO_L1
        {.fref = 988000, .freqDelta =       0, .fuses = &fuses_4297722607, .quotients = &quotients_16062279955, .margins = &margins_568018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling = 1076000, .floor =  856000, .freq =  950000, .interplEnabled = 0} } },

        // SUPER_TURBO
        {.fref = 988000, .freqDelta =  100000, .fuses = &fuses_4297722607, .quotients = &quotients_16062279955, .margins = &margins_668018,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling = 1112000, .floor =  856000, .freq = 1050000, .interplEnabled = 0} } }},
};


/*
 * Aging configs
 */

static cpr_aging_cfg  aging_cfg_cx =
{
    .cprRevMinToRun       = 1,
    .modeToRun            = CPR_VOLTAGE_MODE_TURBO_L1,
    .sensorID             = 18,
    .kv                   = 260,
    .scalingFactor        = 10,
    .marginLimit          = 20000,
    .bypassSensorIDs      = NULL,
    .bypassSensorIDsCount = 0,
    .fusePackingFactor    = 1,
    .fuse                 = {.count = 1, .data = (struct raw_fuse_data[]) {
                                 {SECURITY_CONTROL_BASE | (0x1B4426C & (SECURITY_CONTROL_BASE_SIZE - 1)), 4, (1<<11) | (1<<10) | (1<<9) | (1<<8) | (1<<7) | (1<<6) | (1<<5) | (1<<4)} } }
};


static cpr_aging_cfg  aging_cfg_mx =
{
    .cprRevMinToRun       = 1,
    .modeToRun            = CPR_VOLTAGE_MODE_TURBO_L1,
    .sensorID             = 26,
    .kv                   = 290,
    .scalingFactor        = 10,
    .marginLimit          = 15000,
    .bypassSensorIDs      = (uint8[]) {23, 24},
    .bypassSensorIDsCount = 2,
    .fusePackingFactor    = 1,
    .fuse                 = {.count = 1, .data = (struct raw_fuse_data[]) {
                                 {SECURITY_CONTROL_BASE | (0x1B44298 & (SECURITY_CONTROL_BASE_SIZE - 1)), 18, (1<<25) | (1<<24) | (1<<23) | (1<<22) | (1<<21) | (1<<20) | (1<<19) | (1<<18)} } }
};


/*
 * Versioned Voltage Plans
 */

static cpr_versioned_voltage_plan lpi_cx_vvp = {
    .rail     = CPR_RAIL_LPI_CX,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_9470596171 },

        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_11781097913 },
     },
    .count    = 2,
    .agingCfg = NULL
};


static cpr_versioned_voltage_plan wlan_vvp = {
    .rail     = CPR_RAIL_WLAN,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_1328374280 },

        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_1328374280 },
     },
    .count    = 2,
    .agingCfg = NULL
};


static cpr_versioned_voltage_plan lpi_mx_vvp = {
    .rail     = CPR_RAIL_LPI_MX,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_7083254293 },

        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_7083254293 },
     },
    .count    = 2,
    .agingCfg = NULL
};


static cpr_versioned_voltage_plan cx_vvp = {
    .rail     = CPR_RAIL_CX,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_22063146813 },

        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_14722579857 },
     },
    .count    = 2,
    .agingCfg = &aging_cfg_cx
};


static cpr_versioned_voltage_plan mx_vvp = {
    .rail     = CPR_RAIL_MX,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_7303848973 },

        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_6538468788 },
     },
    .count    = 2,
    .agingCfg = &aging_cfg_mx
};

/*******************************************************************************
********************************************************************************
**
** Enablement Config Data
**
********************************************************************************
********************************************************************************/

/*
 * CPR Controller Thread Config
 */

static cpr_hal_thread_cfg cx_thread_cfg = {
    .upThresh     = 2,
    .dnThresh     = 2,
    .consecUp     = 0,
    .consecDn     = 0,
    .sensors      = (uint8[]){ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48 },
    .sensorsCount = 49,
};


static cpr_hal_thread  cx_thread = {
    .id   = 0,
    .cfg  = &cx_thread_cfg,
};


static cpr_hal_thread_cfg lpi_mx_thread_cfg = {
    .upThresh     = 0,
    .dnThresh     = 0,
    .consecUp     = 0,
    .consecDn     = 0,
    .sensors      = (uint8[]){ 0,1,2,3,4,14,15,16,17,18,19,20,25,28,29 },
    .sensorsCount = 15,
};


static cpr_hal_thread  lpi_mx_thread = {
    .id   = 0,
    .cfg  = &lpi_mx_thread_cfg,
};


static cpr_hal_thread_cfg wlan_thread_cfg = {
    .upThresh     = 0,
    .dnThresh     = 0,
    .consecUp     = 0,
    .consecDn     = 0,
    .sensors      = (uint8[]){ 0,1,2,3,4,14,15,16,17,18,19,20,25,28,29 },
    .sensorsCount = 15,
};


static cpr_hal_thread  wlan_thread = {
    .id   = 0,
    .cfg  = &wlan_thread_cfg,
};


static cpr_hal_thread_cfg mx_thread_cfg = {
    .upThresh     = 2,
    .dnThresh     = 2,
    .consecUp     = 0,
    .consecDn     = 0,
    .sensors      = (uint8[]){ 0,1,2,3,4,14,15,16,17,18,19,20,25,28,29 },
    .sensorsCount = 15,
};


static cpr_hal_thread  mx_thread = {
    .id   = 0,
    .cfg  = &mx_thread_cfg,
};


static cpr_hal_thread_cfg lpi_cx_thread_cfg = {
    .upThresh     = 0,
    .dnThresh     = 0,
    .consecUp     = 0,
    .consecDn     = 0,
    .sensors      = (uint8[]){ 0,1,2,3,4,14,15,16,17,18,19,20,25,28,29 },
    .sensorsCount = 15,
};


static cpr_hal_thread  lpi_cx_thread = {
    .id   = 0,
    .cfg  = &lpi_cx_thread_cfg,
};


static cpr_hal_thread_cfg mx_1_thread_cfg = {
    .upThresh     = 2,
    .dnThresh     = 2,
    .consecUp     = 0,
    .consecDn     = 0,
    .sensors      = (uint8[]){ 5,6,7,8,9,10,26,27,11,12,13,21,22,23,24 },
    .sensorsCount = 15,
};


static cpr_hal_thread  mx_1_thread = {
    .id   = 1,
    .cfg  = &mx_1_thread_cfg,
};


/*
 * CPR Controller Config
 */

static cpr_hal_controller_cfg cx_cpr3_controller_cfg = {
    .stepQuotMin         = 8,
    .stepQuotMax         = 12,
    .sensorsTotal        = 49,
    .bypassSensors       = NULL,
    .bypassSensorsCount  = 0,
    .disableSensors      = (uint8[]){ 4,16,17,22,23,39,46,47 },
    .disableSensorsCount = 8,
    .refClk              = NULL,
    .ahbClk              = NULL,
};


static cpr_hal_controller  cx_cpr3_controller = {
    .base                = 0x1648000,
    .type                = CPR_CONTROLLER_TYPE_SW_CL_ONLY,
    .cfg                 = &cx_cpr3_controller_cfg,
    .threads             = (cpr_hal_thread*[]){ &cx_thread },
    .threadsCount        = 1,
};


static cpr_hal_controller_cfg mx_cpr3_controller_cfg = {
    .stepQuotMin         = 8,
    .stepQuotMax         = 12,
    .sensorsTotal        = 30,
    .bypassSensors       = (uint8[]){ 11,12,13,21,22,23,24 },
    .bypassSensorsCount  = 7,
    .disableSensors      = (uint8[]){ 11,12,13,21,22,23,24 },
    .disableSensorsCount = 7,
    .refClk              = NULL,
    .ahbClk              = NULL,
};


static cpr_hal_controller  mx_cpr3_controller = {
    .base                = 0x164c000,
    .type                = CPR_CONTROLLER_TYPE_SW_CL_ONLY,
    .cfg                 = &mx_cpr3_controller_cfg,
    .threads             = (cpr_hal_thread*[]){ &lpi_mx_thread, &wlan_thread, &mx_thread, &lpi_cx_thread, &mx_1_thread },
    .threadsCount        = 5,
};


/*
 * HAL Rail Config
 */

static cpr_rail cpr_rail_cx_cfg = {
    .id               = CPR_RAIL_CX,
    .name             = "CX",
    .hal              = { .controller = &cx_cpr3_controller, .thread = &cx_thread },
    .interruptId      = 54,
    .settleModes      = NULL,
    .settleModesCount = 0,
};


static cpr_rail cpr_rail_lpi_cx_cfg = {
    .id               = CPR_RAIL_LPI_CX,
    .name             = "LPI_CX",
    .hal              = { .controller = NULL, .thread = NULL },
    .interruptId      = 0,
    .settleModes      = NULL,
    .settleModesCount = 0,
};


static cpr_rail cpr_rail_lpi_mx_cfg = {
    .id               = CPR_RAIL_LPI_MX,
    .name             = "LPI_MX",
    .hal              = { .controller = NULL, .thread = NULL },
    .interruptId      = 0,
    .settleModes      = NULL,
    .settleModesCount = 0,
};


static cpr_rail cpr_rail_mx_cfg = {
    .id               = CPR_RAIL_MX,
    .name             = "MX",
    .hal              = { .controller = &mx_cpr3_controller, .thread = &wlan_thread },
    .interruptId      = 17,
    .settleModes      = NULL,
    .settleModesCount = 0,
};


static cpr_rail cpr_rail_wlan_cfg = {
    .id               = CPR_RAIL_WLAN,
    .name             = "WLAN",
    .hal              = { .controller = &mx_cpr3_controller, .thread = &lpi_mx_thread },
    .interruptId      = 0,
    .settleModes      = NULL,
    .settleModesCount = 0,
};


/*
 * Rail Enablement Config
 */

static cpr_version  ver_SS_0_0_255_255 = { .foundry = CPR_FOUNDRY_SS, .min = CPR_CHIPINFO_VERSION(0,0), .max = CPR_CHIPINFO_VERSION(255,255) };


static cpr_enablement cpr_rail_cx_enablement_SS_0_0_255_255 =
{
    .id                = CPR_RAIL_CX,
    .version           = &ver_SS_0_0_255_255,
    .funcId            = CPR_INIT_SW_CLOSED_LOOP,
    .fuseMultiplier    = 10000,
    .stepSize          = 4000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_version  ver_GF_0_0_255_255 = { .foundry = CPR_FOUNDRY_GF, .min = CPR_CHIPINFO_VERSION(0,0), .max = CPR_CHIPINFO_VERSION(255,255) };


static cpr_enablement cpr_rail_cx_enablement_GF_0_0_255_255 =
{
    .id                = CPR_RAIL_CX,
    .version           = &ver_GF_0_0_255_255,
    .funcId            = CPR_INIT_SW_CLOSED_LOOP,
    .fuseMultiplier    = 10000,
    .stepSize          = 4000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_lpi_cx_enablement_SS_0_0_255_255 =
{
    .id                = CPR_RAIL_LPI_CX,
    .version           = &ver_SS_0_0_255_255,
    .funcId            = CPR_INIT_NONE,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_lpi_cx_enablement_GF_0_0_255_255 =
{
    .id                = CPR_RAIL_LPI_CX,
    .version           = &ver_GF_0_0_255_255,
    .funcId            = CPR_INIT_NONE,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_lpi_mx_enablement_SS_0_0_255_255 =
{
    .id                = CPR_RAIL_LPI_MX,
    .version           = &ver_SS_0_0_255_255,
    .funcId            = CPR_INIT_NONE,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_lpi_mx_enablement_GF_0_0_255_255 =
{
    .id                = CPR_RAIL_LPI_MX,
    .version           = &ver_GF_0_0_255_255,
    .funcId            = CPR_INIT_NONE,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_mx_enablement_SS_0_0_255_255 =
{
    .id                = CPR_RAIL_MX,
    .version           = &ver_SS_0_0_255_255,
    .funcId            = CPR_INIT_SW_CLOSED_LOOP,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_mx_enablement_GF_0_0_255_255 =
{
    .id                = CPR_RAIL_MX,
    .version           = &ver_GF_0_0_255_255,
    .funcId            = CPR_INIT_SW_CLOSED_LOOP,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_wlan_enablement_SS_0_0_255_255 =
{
    .id                = CPR_RAIL_WLAN,
    .version           = &ver_SS_0_0_255_255,
    .funcId            = CPR_INIT_OPEN_LOOP,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_wlan_enablement_GF_0_0_255_255 =
{
    .id                = CPR_RAIL_WLAN,
    .version           = &ver_GF_0_0_255_255,
    .funcId            = CPR_INIT_OPEN_LOOP,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_misc_cfg misc_cfg = {
    .cprRev = {.count = 1, .data = (struct raw_fuse_data[]) { {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } }
};


cpr_settings cpr_settings_Kamorta =
{
    .hashValue        = voltage_plan_hash_value,

    .railVVPs         = (cpr_versioned_voltage_plan*[]) { &cx_vvp, &lpi_cx_vvp, &lpi_mx_vvp, &mx_vvp, &wlan_vvp },
    .rails            = (cpr_rail*[]) { &cpr_rail_cx_cfg, &cpr_rail_lpi_cx_cfg, &cpr_rail_lpi_mx_cfg, &cpr_rail_mx_cfg, &cpr_rail_wlan_cfg },
    .railsCount       = 5,

    .controllers      = (cpr_hal_controller*[]) { &cx_cpr3_controller, &mx_cpr3_controller },
    .controllersCount = 2,

    .enablements      = (cpr_enablement*[]) { &cpr_rail_cx_enablement_SS_0_0_255_255, &cpr_rail_cx_enablement_GF_0_0_255_255, &cpr_rail_lpi_cx_enablement_SS_0_0_255_255, &cpr_rail_lpi_cx_enablement_GF_0_0_255_255, &cpr_rail_lpi_mx_enablement_SS_0_0_255_255, &cpr_rail_lpi_mx_enablement_GF_0_0_255_255, &cpr_rail_mx_enablement_SS_0_0_255_255, &cpr_rail_mx_enablement_GF_0_0_255_255, &cpr_rail_wlan_enablement_SS_0_0_255_255, &cpr_rail_wlan_enablement_GF_0_0_255_255 },
    .enablementsCount = 10,

    .miscCfg          = &misc_cfg,
};


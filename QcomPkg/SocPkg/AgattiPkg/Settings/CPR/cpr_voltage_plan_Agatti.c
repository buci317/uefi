/*******************************************************************************
 *
 * Copyright (c) 2024 Qualcomm Technologies, Inc.
 * All Rights Reserved.
 * QUALCOMM Proprietary and Confidential.
 *
 * THIS IS AUTO-GENERATED CPR CONFIG FILE FOR Agatti.
 *
 * DateTime: 2024/05/31 05:54:10
 *
 *******************************************************************************/

#include "cpr_data.h"
#include "cpr_image_target_init.h"
#include "cpr_target_hwio.h"


//hash value of Voltage Plan file (extracted all cell values)
static char voltage_plan_hash_value[] = "78A2A6C5D23A8AB6ED6728878A0C3CB6";


/*******************************************************************************
********************************************************************************
**
** Voltage Plan Data
**
********************************************************************************
********************************************************************************/

static cpr_margin_cfg margins_37014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =   37000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_fuse_data  fuses_4284939499 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR6_TARG_VOLT_SVS2) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_margin_cfg margins_22014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =   22000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_fuse_data  fuses_2821595008 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR6_TARG_VOLT_SVS) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_margin_cfg margins_7014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =    7000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_fuse_data  fuses_0 =
{
    .volt       = NULL,
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_margin_cfg margins_2014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =    2000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_fuse_data  fuses_234658588 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW8_MSB, CPR6_TARG_VOLT_NOM) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = NULL,
};


static cpr_margin_cfg margins_12986 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -13000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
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
static cpr_voltage_plan voltage_plan_10356300897 =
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
        {.fref = 592000, .freqDelta =       0, .fuses = &fuses_4284939499, .quotients = NULL, .margins = &margins_37014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  648000, .floor =  504000, .freq =       0, .interplEnabled = 0} } },

        // SVS
        {.fref = 664000, .freqDelta =       0, .fuses = &fuses_2821595008, .quotients = NULL, .margins = &margins_22014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  592000, .freq =       0, .interplEnabled = 0} } },

        // SVS_L1
        {.fref = 736000, .freqDelta =       0, .fuses = &fuses_0, .quotients = NULL, .margins = &margins_7014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  800000, .floor =  648000, .freq =       0, .interplEnabled = 53} } },

        // NOMINAL
        {.fref = 800000, .freqDelta =       0, .fuses = &fuses_234658588, .quotients = NULL, .margins = &margins_2014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  872000, .floor =  704000, .freq =       0, .interplEnabled = 0} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_1248383429, .quotients = NULL, .margins = &margins_12986,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  792000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_version  ver_SS_1_0_1_255 = { .foundry = CPR_FOUNDRY_SS, .min = CPR_CHIPINFO_VERSION(1,0), .max = CPR_CHIPINFO_VERSION(1,255) };


static cpr_margin_cfg margins_13980 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 255, .openLoop =  -15000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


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
static cpr_voltage_plan voltage_plan_2247792353 =
{
    .modesCount      = 1,
    .tempAdjCfg      = NULL,
    .kvCfg           = NULL,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_NOMINAL },
    .modes           = (struct cpr_voltage_data[]) {
        // NOMINAL
        {.fref = 664000, .freqDelta =       0, .fuses = &fuses_177287926, .quotients = NULL, .margins = &margins_13980,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  592000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_version  ver_GF_1_0_1_255 = { .foundry = CPR_FOUNDRY_GF, .min = CPR_CHIPINFO_VERSION(1,0), .max = CPR_CHIPINFO_VERSION(1,255) };


static cpr_margin_cfg margins_1020 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 255, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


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
static cpr_voltage_plan voltage_plan_7380502875 =
{
    .modesCount      = 2,
    .tempAdjCfg      = NULL,
    .kvCfg           = NULL,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_NOMINAL,
                                                    CPR_VOLTAGE_MODE_TURBO },
    .modes           = (struct cpr_voltage_data[]) {
        // NOMINAL
        {.fref = 848000, .freqDelta =       0, .fuses = &fuses_3152206895, .quotients = NULL, .margins = &margins_1020,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  848000, .freq =       0, .interplEnabled = 0} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_3872065414, .quotients = NULL, .margins = &margins_1020,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  848000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_17014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =   17000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_margin_cfg margins_17986 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -18000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


static cpr_margin_cfg margins_27986 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -28000, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 } }
};


/*
 * LPI_CX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_6556366903 =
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
        {.fref = 592000, .freqDelta =       0, .fuses = &fuses_4284939499, .quotients = NULL, .margins = &margins_17014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  648000, .floor =  504000, .freq =       0, .interplEnabled = 0} } },

        // SVS
        {.fref = 664000, .freqDelta =       0, .fuses = &fuses_2821595008, .quotients = NULL, .margins = &margins_2014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  592000, .freq =       0, .interplEnabled = 0} } },

        // SVS_L1
        {.fref = 736000, .freqDelta =       0, .fuses = &fuses_0, .quotients = NULL, .margins = &margins_17986,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  800000, .floor =  648000, .freq =       0, .interplEnabled = 53} } },

        // NOMINAL
        {.fref = 800000, .freqDelta =       0, .fuses = &fuses_234658588, .quotients = NULL, .margins = &margins_27986,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  872000, .floor =  704000, .freq =       0, .interplEnabled = 0} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_1248383429, .quotients = NULL, .margins = &margins_17986,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  792000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_712014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =   32000, .closedLoop =   96000, .maxFloorToCeil =  56000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_9299474396 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 5, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  8, .quotient =  418, .thread_id =  0 },
                                      { .ro = 10, .quotient =  780, .thread_id =  0 },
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


static cpr_margin_cfg margins_765014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =   32000, .closedLoop =   95000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_10795925382 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 5, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  8, .quotient =  468, .thread_id =  0 },
                                      { .ro = 10, .quotient =  867, .thread_id =  0 },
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
static cpr_voltage_plan voltage_plan_6072530072 =
{
    .modesCount      = 2,
    .tempAdjCfg      = NULL,
    .kvCfg           = &kvs_74933535615,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_NOMINAL_L1,
                                                    CPR_VOLTAGE_MODE_TURBO_L1 },
    .modes           = (struct cpr_voltage_data[]) {
        // NOMINAL_L1
        {.fref = 848000, .freqDelta =       0, .fuses = &fuses_5682902217, .quotients = &quotients_9299474396, .margins = &margins_712014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  848000, .freq =       0, .interplEnabled = 0} } },

        // TURBO_L1
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_4806965601, .quotients = &quotients_10795925382, .margins = &margins_765014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  848000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_742014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =   32000, .closedLoop =  106000, .maxFloorToCeil =  56000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_786014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =   32000, .closedLoop =  102000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


/*
 * MX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_3747922288 =
{
    .modesCount      = 2,
    .tempAdjCfg      = NULL,
    .kvCfg           = &kvs_74933535615,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_NOMINAL_L1,
                                                    CPR_VOLTAGE_MODE_TURBO_L1 },
    .modes           = (struct cpr_voltage_data[]) {
        // NOMINAL_L1
        {.fref = 848000, .freqDelta =       0, .fuses = &fuses_5682902217, .quotients = &quotients_9299474396, .margins = &margins_742014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  848000, .freq =       0, .interplEnabled = 0} } },

        // TURBO_L1
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_4806965601, .quotients = &quotients_10795925382, .margins = &margins_786014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  992000, .floor =  848000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_435014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -15000, .closedLoop =   38000, .maxFloorToCeil =  48000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_11834806664 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  1, .quotient =  247, .thread_id =  0 },
                                      { .ro =  3, .quotient =  228, .thread_id =  0 },
                                      { .ro =  8, .quotient =  288, .thread_id =  0 },
                                      { .ro = 14, .quotient =  195, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_2188967500 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_SVS2) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_MSB, CPR0_TARG_VOLT_OFFSET_SVS2) } } },
};


static cpr_margin_cfg margins_441014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -25000, .closedLoop =   34000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_10023140008 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  394, .thread_id =  0 },
                                      { .ro =  7, .quotient =  534, .thread_id =  0 },
                                      { .ro =  8, .quotient =  413, .thread_id =  0 },
                                      { .ro = 14, .quotient =  316, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_3586501535 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_SVS) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_OFFSET_SVS) } } },
};


static cpr_margin_cfg margins_365014 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -50000, .closedLoop =   17000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_9076858796 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  497, .thread_id =  0 },
                                      { .ro =  7, .quotient =  647, .thread_id =  0 },
                                      { .ro =  8, .quotient =  516, .thread_id =  0 },
                                      { .ro = 14, .quotient =  420, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_690679006 =
{
    .volt       = NULL,
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_LSB, CPR0_TARG_VOLT_OFFSET_SVSL1) } } },
};


static cpr_margin_cfg margins_292014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -60000, .closedLoop =   -4000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_13861781173 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 5, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  611, .thread_id =  0 },
                                      { .ro =  7, .quotient =  753, .thread_id =  0 },
                                      { .ro =  8, .quotient =  643, .thread_id =  0 },
                                      { .ro = 10, .quotient =  711, .thread_id =  0 },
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


static cpr_margin_cfg margins_274014 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -70000, .closedLoop =  -16000, .maxFloorToCeil =  56000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_10867394634 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 5, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  673, .thread_id =  0 },
                                      { .ro =  7, .quotient =  817, .thread_id =  0 },
                                      { .ro =  8, .quotient =  712, .thread_id =  0 },
                                      { .ro = 10, .quotient =  782, .thread_id =  0 },
                                      { .ro = 11, .quotient =  860, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_1529366282 =
{
    .volt       = NULL,
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_LSB, CPR0_TARG_VOLT_OFFSET_NOML1) } } },
};


static cpr_margin_cfg margins_386014 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -70000, .closedLoop =   12000, .maxFloorToCeil =  60000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_8935162096 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  739, .thread_id =  0 },
                                      { .ro =  7, .quotient =  883, .thread_id =  0 },
                                      { .ro =  8, .quotient =  782, .thread_id =  0 },
                                      { .ro = 11, .quotient =  929, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_3504360139 =
{
    .volt       = NULL,
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_OFFSET_TUR) } } },
};


static cpr_margin_cfg margins_399014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -70000, .closedLoop =    7000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


static cpr_quotient_cfg_rev  quotients_3041640944 =
{
    .count = 1,
    .data = ( struct cpr_quotient_cfg[]) { 
	{ .count = 4, .cprRevMin = 0, .cprRevMax = 255,  .quots = ( cpr_quotient[]) {
 									  { .ro =  4, .quotient =  832, .thread_id =  0 },
                                      { .ro =  7, .quotient =  973, .thread_id =  0 },
                                      { .ro =  8, .quotient =  879, .thread_id =  0 },
                                      { .ro = 11, .quotient = 1021, .thread_id =  0 } }  }  },
};


static cpr_fuse_data  fuses_4297722607 =
{
    .volt       = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW2_LSB, CPR0_TARG_VOLT_TURL1) } } },
    .quot       = NULL,
    .rosel      = NULL,
    .quotOffset = NULL,
    .voltOffset = (cpr_fuse[]) { {.count = 1, .data = (struct raw_fuse_data[]) { CPR_FUSE_MAPPING(QFPROM_CORR_CALIB_ROW3_MSB, CPR0_TARG_VOLT_OFFSET_TURL1) } } },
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
static cpr_voltage_plan voltage_plan_17472529677 =
{
    .modesCount      = 7,
    .tempAdjCfg      = NULL,
    .kvCfg           = &kvs_33754206728,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_LOW_SVS,
                                                    CPR_VOLTAGE_MODE_SVS,
                                                    CPR_VOLTAGE_MODE_SVS_L1,
                                                    CPR_VOLTAGE_MODE_NOMINAL,
                                                    CPR_VOLTAGE_MODE_NOMINAL_L1,
                                                    CPR_VOLTAGE_MODE_TURBO,
                                                    CPR_VOLTAGE_MODE_TURBO_L1 },
    .modes           = (struct cpr_voltage_data[]) {
        // LOW_SVS
        {.fref = 588000, .freqDelta =       0, .fuses = &fuses_2188967500, .quotients = &quotients_11834806664, .margins = &margins_435014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  644000, .floor =  504000, .freq =       0, .interplEnabled = 0} } },

        // SVS
        {.fref = 668000, .freqDelta =       0, .fuses = &fuses_3586501535, .quotients = &quotients_10023140008, .margins = &margins_441014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  588000, .freq =       0, .interplEnabled = 0} } },

        // SVS_L1
        {.fref = 732000, .freqDelta =       0, .fuses = &fuses_690679006, .quotients = &quotients_9076858796, .margins = &margins_365014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  800000, .floor =  644000, .freq =       0, .interplEnabled = 48} } },

        // NOMINAL
        {.fref = 800000, .freqDelta =       0, .fuses = &fuses_5047327515, .quotients = &quotients_13861781173, .margins = &margins_292014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  872000, .floor =  704000, .freq =       0, .interplEnabled = 0} } },

        // NOMINAL_L1
        {.fref = 852000, .freqDelta =       0, .fuses = &fuses_1529366282, .quotients = &quotients_10867394634, .margins = &margins_274014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  744000, .freq =       0, .interplEnabled = 28} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_3504360139, .quotients = &quotients_8935162096, .margins = &margins_386014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  988000, .floor =  788000, .freq =       0, .interplEnabled = 55} } },

        // TURBO_L1
        {.fref = 988000, .freqDelta =       0, .fuses = &fuses_4297722607, .quotients = &quotients_3041640944, .margins = &margins_399014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling = 1076000, .floor =  856000, .freq =       0, .interplEnabled = 0} } }},
};


static cpr_margin_cfg margins_489014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =       0, .closedLoop =   51000, .maxFloorToCeil =  48000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_518014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =   -5000, .closedLoop =   53000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_441015 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -25000, .closedLoop =   34000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_429014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -25000, .closedLoop =   30000, .maxFloorToCeil =  52000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_432014 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -35000, .closedLoop =   25000, .maxFloorToCeil =  56000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_487014 = {
    .count = 1,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -35000, .closedLoop =   34000, .maxFloorToCeil =  60000, .vdelta =      0 } }
};


static cpr_margin_cfg margins_478014 = {
    .count = 2,
    .data = (cpr_margin_data[]) { { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 0, .cprRevMax = 0, .openLoop =       0, .closedLoop =       0, .maxFloorToCeil =      0, .vdelta =      0 },
                                  { .vpIdMin = 0, .vpIdMax = 0, .cprRevMin = 1, .cprRevMax = 2, .openLoop =  -45000, .closedLoop =   25000, .maxFloorToCeil =  64000, .vdelta =      0 } }
};


/*
 * CX Voltage Plan
 */
static cpr_voltage_plan voltage_plan_16620440199 =
{
    .modesCount      = 7,
    .tempAdjCfg      = NULL,
    .kvCfg           = &kvs_33754206728,
    .supportedModes  = (cpr_voltage_mode[]) { CPR_VOLTAGE_MODE_LOW_SVS,
                                                    CPR_VOLTAGE_MODE_SVS,
                                                    CPR_VOLTAGE_MODE_SVS_L1,
                                                    CPR_VOLTAGE_MODE_NOMINAL,
                                                    CPR_VOLTAGE_MODE_NOMINAL_L1,
                                                    CPR_VOLTAGE_MODE_TURBO,
                                                    CPR_VOLTAGE_MODE_TURBO_L1 },
    .modes           = (struct cpr_voltage_data[]) {
        // LOW_SVS
        {.fref = 588000, .freqDelta =       0, .fuses = &fuses_2188967500, .quotients = &quotients_11834806664, .margins = &margins_489014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  644000, .floor =  504000, .freq =       0, .interplEnabled = 0} } },

        // SVS
        {.fref = 668000, .freqDelta =       0, .fuses = &fuses_3586501535, .quotients = &quotients_10023140008, .margins = &margins_518014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  728000, .floor =  588000, .freq =       0, .interplEnabled = 0} } },

        // SVS_L1
        {.fref = 732000, .freqDelta =       0, .fuses = &fuses_690679006, .quotients = &quotients_9076858796, .margins = &margins_441015,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  800000, .floor =  644000, .freq =       0, .interplEnabled = 48} } },

        // NOMINAL
        {.fref = 800000, .freqDelta =       0, .fuses = &fuses_5047327515, .quotients = &quotients_13861781173, .margins = &margins_429014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  872000, .floor =  704000, .freq =       0, .interplEnabled = 0} } },

        // NOMINAL_L1
        {.fref = 852000, .freqDelta =       0, .fuses = &fuses_1529366282, .quotients = &quotients_10867394634, .margins = &margins_432014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  928000, .floor =  744000, .freq =       0, .interplEnabled = 28} } },

        // TURBO
        {.fref = 904000, .freqDelta =       0, .fuses = &fuses_3504360139, .quotients = &quotients_8935162096, .margins = &margins_487014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling =  988000, .floor =  788000, .freq =       0, .interplEnabled = 55} } },

        // TURBO_L1
        {.fref = 988000, .freqDelta =       0, .fuses = &fuses_4297722607, .quotients = &quotients_3041640944, .margins = &margins_478014,
         .marginTempBands = {0},
         .subModesCount   = 1,
         .subModes        = (cpr_freq_data[]){ {.ceiling = 1076000, .floor =  856000, .freq =       0, .interplEnabled = 0} } }},
};


/*
 * Aging configs
 */

static cpr_aging_cfg  aging_cfg_wlan =
{
    .cprRevMinToRun       = 0,
    .modeToRun            = CPR_VOLTAGE_MODE_NOMINAL,
    .sensorID             = 12,
    .kv                   = 290,
    .scalingFactor        = 40,
    .marginLimit          = 15000,
    .bypassSensorIDs      = NULL,
    .bypassSensorIDsCount = 0,
    .fusePackingFactor    = 1,
    .fuse                 = {.count = 1, .data = (struct raw_fuse_data[]) {
                                 {SECURITY_CONTROL_BASE | (0x1B402A0 & (SECURITY_CONTROL_BASE_SIZE - 1)), 8, (1<<15) | (1<<14) | (1<<13) | (1<<12) | (1<<11) | (1<<10) | (1<<9) | (1<<8)} } }
};


static cpr_aging_cfg  aging_cfg_cx =
{
    .cprRevMinToRun       = 0,
    .modeToRun            = CPR_VOLTAGE_MODE_TURBO_L1,
    .sensorID             = 43,
    .kv                   = 270,
    .scalingFactor        = 10,
    .marginLimit          = 15000,
    .bypassSensorIDs      = NULL,
    .bypassSensorIDsCount = 0,
    .fusePackingFactor    = 1,
    .fuse                 = {.count = 1, .data = (struct raw_fuse_data[]) {
                                 {SECURITY_CONTROL_BASE | (0x1B4026C & (SECURITY_CONTROL_BASE_SIZE - 1)), 4, (1<<11) | (1<<10) | (1<<9) | (1<<8) | (1<<7) | (1<<6) | (1<<5) | (1<<4)} } }
};


static cpr_aging_cfg  aging_cfg_mx =
{
    .cprRevMinToRun       = 0,
    .modeToRun            = CPR_VOLTAGE_MODE_TURBO_L1,
    .sensorID             = 26,
    .kv                   = 290,
    .scalingFactor        = 10,
    .marginLimit          = 15000,
    .bypassSensorIDs      = (uint8[]) {12, 13, 14, 21, 22, 23, 24},
    .bypassSensorIDsCount = 7,
    .fusePackingFactor    = 1,
    .fuse                 = {.count = 1, .data = (struct raw_fuse_data[]) {
                                 {SECURITY_CONTROL_BASE | (0x1B40298 & (SECURITY_CONTROL_BASE_SIZE - 1)), 18, (1<<25) | (1<<24) | (1<<23) | (1<<22) | (1<<21) | (1<<20) | (1<<19) | (1<<18)} } }
};


/*
 * Versioned Voltage Plans
 */

static cpr_versioned_voltage_plan lpi_cx_vvp = {
    .rail     = CPR_RAIL_LPI_CX,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_10356300897 },

        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_6556366903 },
     },
    .count    = 2,
    .agingCfg = NULL
};


static cpr_versioned_voltage_plan wlan_vvp = {
    .rail     = CPR_RAIL_WLAN,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_2247792353 },

        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_2247792353 },
     },
    .count    = 2,
    .agingCfg = &aging_cfg_wlan
};


static cpr_versioned_voltage_plan lpi_mx_vvp = {
    .rail     = CPR_RAIL_LPI_MX,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_7380502875 },

        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_7380502875 },
     },
    .count    = 2,
    .agingCfg = NULL
};


static cpr_versioned_voltage_plan cx_vvp = {
    .rail     = CPR_RAIL_CX,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_17472529677 },

        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_16620440199 },
     },
    .count    = 2,
    .agingCfg = &aging_cfg_cx
};


static cpr_versioned_voltage_plan mx_vvp = {
    .rail     = CPR_RAIL_MX,
    .list     = (struct voltage_plan_list[]) {
        { .version = &ver_SS_1_0_1_255, .cfg = &voltage_plan_6072530072 },

        { .version = &ver_GF_1_0_1_255, .cfg = &voltage_plan_3747922288 },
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
    .sensors      = (uint8[]){ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43 },
    .sensorsCount = 44,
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
    .sensors      = (uint8[]){ 0,1,2,3,4,5,15,16,17,18,19,20,25,28,29 },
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
    .sensors      = (uint8[]){ 0,1,2,3,4,5,15,16,17,18,19,20,25,28,29 },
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
    .sensors      = (uint8[]){ 0,1,2,3,4,5,15,16,17,18,19,20,25,28,29 },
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
    .sensors      = (uint8[]){ 0,1,2,3,4,5,15,16,17,18,19,20,25,28,29 },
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
    .sensors      = (uint8[]){ 6,7,8,9,10,11,12,13,14,21,22,23,24,26,27 },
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
    .sensorsTotal        = 44,
    .bypassSensors       = NULL,
    .bypassSensorsCount  = 0,
    .disableSensors      = (uint8[]){ 1,13,14,18,19,31,34,35 },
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
    .bypassSensors       = (uint8[]){ 12,13,14,21,22,23,24 },
    .bypassSensorsCount  = 7,
    .disableSensors      = (uint8[]){ 12,13,14,21,22,23,24 },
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


static cpr_enablement cpr_rail_lpi_cx_enablement_GF_0_0_255_255 =
{
    .id                = CPR_RAIL_LPI_CX,
    .version           = &ver_GF_0_0_255_255,
    .funcId            = CPR_INIT_OPEN_LOOP,
    .fuseMultiplier    = 10000,
    .stepSize          = 8000,
    .railCPRRevFuse    = {.count = 1, .data = (struct raw_fuse_data[]) {
                   {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } },
    .enable            = 1,
};


static cpr_enablement cpr_rail_lpi_cx_enablement_SS_0_0_255_255 =
{
    .id                = CPR_RAIL_LPI_CX,
    .version           = &ver_SS_0_0_255_255,
    .funcId            = CPR_INIT_OPEN_LOOP,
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
    .funcId            = CPR_INIT_OPEN_LOOP,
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
    .funcId            = CPR_INIT_OPEN_LOOP,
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


static cpr_misc_cfg misc_cfg = {
    .cprRev = {.count = 1, .data = (struct raw_fuse_data[]) { {SECURITY_CONTROL_BASE | (0x01B44274 & (SECURITY_CONTROL_BASE_SIZE - 1)), 1, (1<<3) | (1<<2) | (1<<1)} } }
};


cpr_settings cpr_settings_Agatti =
{
    .hashValue        = voltage_plan_hash_value,

    .railVVPs         = (cpr_versioned_voltage_plan*[]) { &cx_vvp, &lpi_cx_vvp, &lpi_mx_vvp, &mx_vvp, &wlan_vvp },
    .rails            = (cpr_rail*[]) { &cpr_rail_cx_cfg, &cpr_rail_lpi_cx_cfg, &cpr_rail_lpi_mx_cfg, &cpr_rail_mx_cfg, &cpr_rail_wlan_cfg },
    .railsCount       = 5,

    .controllers      = (cpr_hal_controller*[]) { &cx_cpr3_controller, &mx_cpr3_controller },
    .controllersCount = 2,

    .enablements      = (cpr_enablement*[]) { &cpr_rail_cx_enablement_GF_0_0_255_255, &cpr_rail_cx_enablement_SS_0_0_255_255, &cpr_rail_lpi_cx_enablement_GF_0_0_255_255, &cpr_rail_lpi_cx_enablement_SS_0_0_255_255, &cpr_rail_lpi_mx_enablement_GF_0_0_255_255, &cpr_rail_lpi_mx_enablement_SS_0_0_255_255, &cpr_rail_mx_enablement_GF_0_0_255_255, &cpr_rail_mx_enablement_SS_0_0_255_255, &cpr_rail_wlan_enablement_GF_0_0_255_255, &cpr_rail_wlan_enablement_SS_0_0_255_255 },
    .enablementsCount = 10,

    .miscCfg          = &misc_cfg,
};


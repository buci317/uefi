/**
 * @file:  railway_target.c
 * @brief: Railway target specific config and initialization.
 *
 * Copyright (c) 2015-2017 Qualcomm Technologies, Inc.
 * All Rights Reserved.
 * Qualcomm Confidential and Proprietary
 *
 * $DateTime: 2021/08/02 03:32:04 $
 * $Header: //components/rel/boot.xf/4.1/QcomPkg/SocPkg/DivarPkg/Library/RailwayTargetLib/railway_target.c#3 $
 * $Change: 32146438 $
 */
#include "railway_config.h"
#include "CoreVerify.h"
#include "railway.h"
#include "cpr_fuses_hwio.h"
#include "msmhwio.h"

/* -----------------------------------------------------------------------
**                           FUNCTIONS
** ----------------------------------------------------------------------- */

extern int wlan_rail_id;
volatile uint32 wlan_fuse_value;

typedef struct
{
    uint32 address;
    uint8 offset;
    uint8 mask;
} fuse_t;

typedef struct
{
    const uint32 *retention_table;
    const fuse_t  fuse;
} pvs_data_t;

// WLAN uses the same table as the cx rail
static const uint32 vddwlan_pvs_retention_data[8] =
{
  /* 000 */ 480000,
  /* 001 */ 352000,
  /* 010 */ 384000,
  /* 011 */ 416000,
  /* 100 */ 448000,
  /* 101 */ 480000,
  /* 110 */ 480000,
  /* 111 */ 480000
};

// WLAN uses the same fuse as the mx rail
static pvs_data_t vddwlan_pvs_data =
{
    /* .retention_table */ vddwlan_pvs_retention_data,
    /* .fuse            */ { HWIO_ADDR(QFPROM_RAW_PTE_ROW0_MSB), HWIO_QFPROM_RAW_PTE_ROW0_MSB_LOGIC_RETENTION_SHFT, 0x7 }
};

//TODO: need to update wlan retention fuse
static uint32 read_fuse_value(const fuse_t *fuse)
{
    return  ( __inpdw(fuse->address) >> fuse->offset ) & (uint32)fuse->mask;
}

static uint32 set_sleep_voltage(int rail_id, pvs_data_t *pvs_data_ptr)
{
    uint32 lookup_val = read_fuse_value( &pvs_data_ptr->fuse );
    CORE_VERIFY(lookup_val < 8);

    railway_set_retention_voltage(rail_id, pvs_data_ptr->retention_table[lookup_val]);

    return lookup_val;
}

void railway_target_init(void)
{
    wlan_rail_id = rail_id("vdda_wlan");
    CORE_VERIFY(RAIL_NOT_SUPPORTED_BY_RAILWAY!=wlan_rail_id);

    wlan_fuse_value = set_sleep_voltage(wlan_rail_id, &vddwlan_pvs_data);
}

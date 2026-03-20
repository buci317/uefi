#ifndef __DTTS_LOAD_RAM_RPM_H__
#define __DTTS_LOAD_RAM_RPM_H__


/*==============================================================================
                      Warning: This file is auto-generated
================================================================================
                   Copyright (c) 2015 Qualcomm Technologies Incorporated
                              All Rights Reserved
                     Qualcomm Confidential and Proprietary
==============================================================================*/
/*==============================================================================
                                  INCLUDES
==============================================================================*/
#include "ddr_common.h"
#define NUM_SLAB	0x1748
#define CURR_OSC	0x174C
#define CURR_OSC_MIN	0x1750
#define CURR_OSC_MAX	0x1754
#define OSC_SLAB_NDX	0x1758
#define OSC_SLAB	0x175C
#define PHYBISCREG	0x1B5C
#define PHYUPDREG	0x1B6C
#define FPMBASEREG	0x1B7C
#define FUNCCDCREG	0x1B8C
#define OSC_THRESHOLD	0x1B9C
#define BYTE_MODE_SEL	0x1BAC
#define BYTE_MODE	0x1BB0
#define FREQ_SWITCH_REQ	0x1BB4
#define SAMPLED_ENOUGH	0x1BB8
#define ALGO_DEBUG	0x1BBC
#define HANG_EN	0x1BC0
#define CDC_UPDATE_NEEDED	0x1BC4
#define OSC_AVG_CHB	0x1BC8
#define OSC_AVG_CHA	0x1BE8
#define UPDCDC	0x1C08
#define CHA_SUM	0x1C10
#define CHB_SUM	0x1C20
#define CHA_OSC_ARR	0x1C30
#define CHB_OSC_ARR	0x1D70
#define NUM_VALID_SAMPLES	0x1EB0
#define FLAG_SAMPLES	0x1EB4
#define OSC_CNT_PTR	0x1ED4
#define ACQ_DONE	0x1EF4
#define ACQ_TRAC_MODE_LAST	0x1EF8
#define ACQ_TRAC_MODE	0x1EFC
#define CH_INDX	0x1F00
#define DQ_INDX	0x1F04
#define RANK_INDX	0x1F08
#define FREQ_INDX	0x1F0C
#define CURR_OSC_CNT_CHA	0x1F10
#define CURR_OSC_CNT_CHB	0x1F14
#define CURR_RANK	0x1F18
#define WAKEUP_REASON	0x1F1C
#define CDC_DELTA_FINE_STEPS	0x1F20
#define PREV_CDC_FINE_STEP	0x1F24
#define BOOT_CDC_FINE	0x1F64
#define BOOT_CDC_COARSE	0x1F84
#define BOOT_CDC	0x1FA4
#define MAX_FINE_STEPS_FROM_BOOT	0x1FE4
#define CURR_SAMPLES	0x1FE8
#define TOT_SAMPLES	0x1FEC
#define NUM_RANK	0x1FF0
#define CDC_ERROR	0x1FF4
#define PT_ENABLE	0x1FF8
#define SUM	0x1FFC

/*==============================================================================
                                  DATA
==============================================================================*/
extern uint32 *dtts_isram_base_data;
extern uint32 *dtts_dsram_base_data;


/*==============================================================================
                                  FUNCTIONS
==============================================================================*/

void dtts_load_sram
(
  uint32 dtts_sram_base_addr,
  uint32 *dtts_sram_base_data,
  uint16 load_dram,
  uint16 data_length
);

void dtts_load_sram_constant
(
  uint32 dtts_sram_base_addr,
  uint32 dtts_sram_data,
  uint16 data_length
);

void dtts_load_pc_sel
(
  uint32 dtts_pc_sel_base_addr,
  uint32 *dtts_pc_sel_base_data
);


void dtts_load_isram
(
    uint32 base_addr,
    uint16 channel
);

void dtts_load_dsram
(
    uint32 base_addr,
    uint16 channel
);

#endif

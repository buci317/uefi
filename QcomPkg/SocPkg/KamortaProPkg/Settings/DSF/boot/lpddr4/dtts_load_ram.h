#ifndef __DTTS_LOAD_RAM_H__
#define __DTTS_LOAD_RAM_H__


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
#define NUM_SLAB	0x0FF4
#define CURR_OSC	0x0FF8
#define CURR_OSC_MIN	0x0FFC
#define CURR_OSC_MAX	0x1000
#define OSC_SLAB_NDX	0x1004
#define OSC_SLAB	0x1008
#define PHYBISCREG	0x13C8
#define PHYUPDREG	0x13D8
#define FPMBASEREG	0x13E8
#define FUNCCDCREG	0x1418
#define OSC_THRESHOLD	0x1428
#define RANK_CDC_UPD_NEEDED	0x1440
#define TRAC2_TO_TRAC1	0x1448
#define TRAC1_TO_TRAC2	0x144C
#define ACQ_TO_TRAC2	0x1450
#define ACQ_TO_TRAC1	0x1454
#define SWITCH_TO	0x1458
#define SWITCH_FROM	0x145C
#define FINE_CDC_UPD_VAL	0x1460
#define NEXT_FREQUENCY_IDX	0x1464
#define CURR_FREQUENCY	0x1468
#define LAST_TRAC_BAND	0x146C
#define TRAC_BAND	0x1470
#define BYTE_MODE_SEL	0x1474
#define BYTE_MODE	0x1478
#define FREQ_SWITCH_REQ	0x147C
#define SAMPLED_ENOUGH	0x1480
#define HANG_EN	0x1484
#define OSC_MAX	0x1488
#define OSC_MIN	0x14B8
#define RESET_MIN_MAX_LOG	0x14E8
#define CDC_UPDATE_NEEDED	0x14EC
#define OSC_AVG_CHB	0x14F0
#define OSC_AVG_CHA	0x1550
#define FINE_STEPS_FROM_BOOT	0x15B0
#define UPDCDC	0x15B4
#define CHA_SUM	0x15BC
#define CHB_SUM	0x15D4
#define CHA_OSC_ARR	0x15EC
#define CHB_OSC_ARR	0x19AC
#define NUM_VALID_SAMPLES	0x1D6C
#define FLAG_SAMPLES	0x1D78
#define OSC_CNT_PTR	0x1DD8
#define ACQ_DONE	0x1E38
#define ACQ_TRAC_MODE_LAST	0x1E3C
#define ACQ_TRAC_MODE	0x1E40
#define CH_INDX	0x1E44
#define DQ_INDX	0x1E48
#define RANK_INDX	0x1E4C
#define FREQ_INDX	0x1E50
#define CURR_OSC_CNT_CHA	0x1E54
#define CURR_OSC_CNT_CHB	0x1E58
#define CURR_RANK	0x1E5C
#define WAKEUP_REASON	0x1E60
#define CDC_DELTA_FINE_STEPS	0x1E64
#define PREV_CDC_FINE_STEP	0x1E68
#define BOOT_CDC_FINE	0x1EC8
#define BOOT_CDC_COARSE	0x1F28
#define BOOT_CDC	0x1F88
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

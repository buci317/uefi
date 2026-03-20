#ifndef __DTTS_LOAD_RAM_H__
#define __DTTS_LOAD_RAM_H__


/*==============================================================================
                      Warning: This file is auto-generated
================================================================================
                   Copyright 2014 Qualcomm Technologies Incorporated
                              All Rights Reserved
                     Qualcomm Confidential and Proprietary
==============================================================================*/
/*==============================================================================
                                  INCLUDES
==============================================================================*/
#include "ddr_common.h"
#define NUM_SLAB	0x0A8C
#define CURR_OSC	0x0A90
#define CURR_OSC_MIN	0x0A94
#define CURR_OSC_MAX	0x0A98
#define OSC_SLAB_NDX	0x0A9C
#define OSC_SLAB	0x0AA0
#define PHYBISCREG	0x1160
#define PHYUPDREG	0x1170
#define FPMBASEREG	0x1180
#define FUNCCDCREG	0x11B0
#define OSC_THRESHOLD	0x11C0
#define DEBUG4	0x11D8
#define DEBUG3	0x11DC
#define DEBUG_OSC_ERR_DIE_NDX	0x11E0
#define DEBUG_OSC_ERR_RANK_NDX	0x11E4
#define DEBUG_OSC_ERR_FREQ_NDX	0x11E8
#define DEBUG_OSC_NDX_ERR	0x11EC
#define DEBUG_OSC_ERR	0x11F0
#define DEBUG_OSC_NDX	0x11F4
#define DEBUG_OSC	0x11F8
#define OSC_LOG_DEBUG	0x11FC
#define DEBUG_ACQ_CDC	0x1200
#define DEBUG_ACQ_CDCF	0x1204
#define DEBUG_UPD_CDC2	0x1208
#define DEBUG_UPD_CDC1	0x120C
#define DEBUG_ADDR	0x1210
#define DEBUG_DATA	0x1214
#define CSR_VAL1	0x1218
#define CSR_VAL	0x121C
#define SEQ_DEBUG	0x1220
#define DEBUG_DAT	0x1224
#define ENTER_LOOP	0x1228
#define DEBUG_OSC_ARR	0x122C
#define DEBUG_MIN	0x12BC
#define DEBUG_MAX	0x12C0
#define DEBUG_SUM	0x12C4
#define DEBUG2	0x12C8
#define RANK_CDC_UPD_NEEDED	0x12CC
#define CDC_UPDATE_LOG	0x12D4
#define SAMPLE_CNT	0x1414
#define TRAC2_TO_TRAC1	0x1418
#define TRAC1_TO_TRAC2	0x141C
#define ACQ_TO_TRAC2	0x1420
#define ACQ_TO_TRAC1	0x1424
#define SWITCH_TO	0x1428
#define SWITCH_FROM	0x142C
#define FINE_CDC_UPD_VAL	0x1430
#define NEXT_FREQUENCY_IDX	0x1434
#define CURR_FREQUENCY	0x1438
#define LAST_TRAC_BAND	0x143C
#define TRAC_BAND	0x1440
#define BYTE_MODE_SEL	0x1444
#define DEBUG	0x1448
#define RANK0_INT1	0x144C
#define RANK0_INT0	0x1450
#define BYTE_MODE	0x1454
#define FREQ_SWITCH_REQ	0x1458
#define SAMPLED_ENOUGH	0x145C
#define ALGO_DEBUG	0x1460
#define HANG_EN	0x1464
#define RESET_MIN_MAX_LOG	0x1468
#define FINE_CDC_MIN_LOG	0x146C
#define FINE_CDC_MAX_LOG	0x14AC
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

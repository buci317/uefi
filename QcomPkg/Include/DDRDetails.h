/** 
  @file  DDRDetails.h
  @brief DDR device details shared structure interface.
*/
/*=============================================================================
  Copyright (c) 2017 Qualcomm Technologies, Incorporated.
  All rights reserved.
  Qualcomm Technologies, Confidential and Proprietary.
=============================================================================*/

/*=============================================================================
                              EDIT HISTORY


 when       who       what, where, why
 --------   ---       -----------------------------------------------------------
 01/21/20   dsudani   Added rank and HBB info to expose this to kernel
 01/21/20   dsudani   Updated DDR_DETAIL_STRUCT version
 09/26/17   daisond   changed maximum size required for ddr params for all channels
 05/26/17   daisond   Initial Revision
=============================================================================*/

#ifndef DDRDETAILS_H
#define DDRDETAILS_H

#include <api/boot/ddr_common.h>

#if !defined(MAX_NUM_CLOCK_PLAN)
#define MAX_NUM_CLOCK_PLAN  14
#endif

#if !defined(NUM_CH)
#define NUM_CH 1
#endif

#define DDR_DETAILS_STRUCT_VERSION 0x0000000000040000


struct ddr_freq_table{
   UINT32 freq_khz;
   UINT8  enable;
};

typedef struct ddr_freq_plan_entry_info 
{
  struct ddr_freq_table ddr_freq[MAX_NUM_CLOCK_PLAN];
  UINT8  num_ddr_freqs;
  UINT32* clk_period_address;
}ddr_freq_plan_entry;

struct ddr_part_details
{
  UINT8 revision_id1[2];
  UINT8 revision_id2[2];
  UINT8 width[2];
  UINT8 density[2];
};

typedef struct ddr_details_entry_info 
{

  UINT8   manufacturer_id;
  UINT8   device_type; 
  struct  ddr_part_details ddr_params[MAX_IDX];
  ddr_freq_plan_entry     ddr_freq_tbl;
  UINT8   num_channels;
  UINT8 num_ranks[2]; /* number of ranks per channel */
  UINT8 hbb[2][2]; /* Highest Bank Bit per rank per channel */

}ddr_details_entry;


#endif /* DDRDETAILS_H */



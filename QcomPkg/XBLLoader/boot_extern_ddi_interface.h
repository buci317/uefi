#ifndef DDI_H
#define DDI_H

/**
  @file boot_extern_ddi_interface.h
  @brief
  Common definitions used by DDI.
*/

/*=============================================================================
  Copyright (c) 2017 Qualcomm Technologies,  Inc.
  All rights reserved.
  Qualcomm Confidential and Proprietary.
=============================================================================*/

/*=============================================================================
when       who        what, where, why
--------   ---        ------------------------------------------------------------
07/14/17   daison     Initial revision.
=============================================================================*/

/*==========================================================================

                               INCLUDE FILES

===========================================================================*/

#include "ddr_drivers.h"

/*===========================================================================
                      FUNCTION DECLARATIONS
===========================================================================*/

/*=============================================================================

**  Function :  boot_ddi_entry

** ==========================================================================
*/
/*!
* 
* @brief
*   This function is the entry point to DDI
* 
* @par Dependencies
*   None
*   
* @retval
*   None
* 
* 
*/

void boot_ddi_entry();

void boot_hand_control_to_DDR_Debug_Image_main(bl_shared_data_type *bl_shared_data);

void sbl1_read_from_ddr_partition
(
  uint32 data_offset,
  uint8* data_buf,
  uint32 data_buf_size
);

#endif /* DDI_H */

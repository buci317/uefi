/*=============================================================================

                               SBL1 Target

GENERAL DESCRIPTION
  Target-specific initialization and interface implementation.
  
Copyright 2011-2017,2019 by QUALCOMM Technologies Inc.  All Rights Reserved.
=============================================================================*/


/*=============================================================================

                            EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.


when       who      what, where, why
--------   ---      ------------------------------------------------------------
04/01/19   aus      Disable i-cache for DDR training and re-enable once done
05/15/17   c_vkuppa Remove rollback protection from ddr_training_config_entry
03/03/17   ds		remove clobber prot
02/14/17   ds		whitelist for ddr training
05/03/16   rp		Call DDR training based on conditional loading check
10/22/15   plc      Replaced tlb invalidate with generic EL-agnostic call
07/14/15   rp       Initial revision
=============================================================================*/


/*=============================================================================

                            INCLUDE FILES FOR MODULE

=============================================================================*/
#include "boot_comdef.h"
#include "boot_dload.h"
#include "boot_cache_mmu.h"
#include "boot_mc.h"
#include "boot_sbl_shared.h"
#include "boot_config.h"
#include "boot_page_table_armv8.h"
#include "boot_sbl_if.h"
#include "boot_hash_buffer.h"
#include "boot_flash_dev_if.h"
#include "boot_loader.h"
#include "sbl1_ddr_training.h"
#include "boot_extern_ddr_interface.h"

/*=============================================================================

            LOCAL DEFINITIONS AND DECLARATIONS FOR MODULE

This section contains local definitions for constants, macros, types,
variables and other items needed by this module.

=============================================================================*/


/*===========================================================================

**  Function :  ddr_training_entry

** ==========================================================================
*/
/*!
* 
* @brief
*   This function is defined in each SBL Bootloader to handle SBL-specific
*   requirements to enter a download routine
*  
* @par Dependencies
*   None
*   
* @retval
*   None
* 
* @par Side Effects
*   None
* 
*/
void ddr_training_entry ()
{
	//mmu_disable_instruction_cache();
	boot_ddr_do_phy_training_init();
	//mmu_enable_instruction_cache();
}



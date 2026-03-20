/**************************************************************************
 * FILE: devprg_utils.c
 *
 * Provides utility functions for devprg.
 * For now we just have the sleep and time
 *
 * Copyright (c) 2017 Qualcomm Technologies, Inc.
 * All Rights Reserved.
 * Qualcomm Proprietary
 *
 *************************************************************************/

/*===========================================================================

                        EDIT HISTORY FOR MODULE

  This section contains comments describing changes made to the module.
  Notice that changes are listed in reverse chronological order.

  $Header: //components/rel/boot.xf/4.1/QcomPkg/Library/DevPrgLib/devprg_utils.c#1 $
  $DateTime: 2019/04/30 02:48:07 $
  $Author: pwbldsvc $

when         who   what, where, why
----------   ---   ---------------------------------------------------------
2017-13-07   svl   Create.

===========================================================================*/

#include "boothw_target.h"
#include "boot_dload.h"
#include "boot_target.h"

#include "devprg_utils.h"

static uint64 devprg_timetick(void)
{
  uint32 curr_count;

  // Grab current time count
  curr_count = HWIO_IN(TIMETICK_QTIMER_CLK);

  return curr_count;
}

uint64 devprg_time_usec(void)
{
  uint64 curr_time_count = devprg_timetick();
  curr_time_count = CALCULATE_TIMESTAMP(curr_time_count);
  return curr_time_count;
}

int devprg_usleep(uint64 microsecs)
{
  uint64 end_time = devprg_time_usec() + microsecs;
  while (devprg_time_usec() < end_time)
  {/* do nothing. */}
  return 0;
}

/*
===========================================================================

FILE:         gpi_cfg.c

DESCRIPTION:  This file implements the GPI Config Data.

===========================================================================

                             Edit History


when       who     what, where, why
--------   ---     --------------------------------------------------------
08/22/19   ag      Modified for Kamorta
10/16/18   pc      Modified for Moorea
02/22/17   ah      Modified GSI base definitions.
10/13/16   ah      Initial revision for Napali SSC.

===========================================================================
             Copyright (c) 2018 - 2019 QUALCOMM Technologies, Incorporated.
                    All Rights Reserved
                   QUALCOMM Proprietary
===========================================================================
*/

#include "gpitgtcfgdata.h"
#include "msmhwiobase.h"

#define GSI_0_BASE       (QUPV3_0_QUPV3_ID_3_BASE + 0x00004000)
#define GSI_SSC_BASE     (LPASS_BASE + 0x00B04000)

const tgt_gpi_config_type  tgt_gpi_config[] =
{
   { TRUE, 0, GSI_0_BASE,   0, { 367, 368, 369, 370, 371, 372, 373, 374, 375, 376 } },  /* QUP_0 */
   { TRUE, 2, GSI_SSC_BASE, 0, { 462, 463, 464, 465, 466, 467, 468, 469, 470, 471, 472, 473, 474, 475, 476, 477 } }   /* QUP_SSC */
};


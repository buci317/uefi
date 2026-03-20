/*===========================================================================
                             rpm_minidump.c

DESCRIPTION:
  

Copyright (c) 2019 QUALCOMM Technologies, Inc. (QTI). All Rights Reserved.  
QUALCOMM Proprietary.  Export of this technology or software is regulated 
by the U.S. Government. Diversion contrary to U.S. law prohibited.
===========================================================================*/

//===========================================================================
//                      Includes and Variable Definitions
//===========================================================================

//---------------------------------------------------------------------------
//  Include Files
//---------------------------------------------------------------------------

#include <string.h>
#include <stdlib.h>
#include "CoreVerify.h"
#include "boot_minidump.h"
#include "stringl/stringl.h"
#include "LoaderUtils.h"
#include "smem.h"
#include "CoreVerify.h"

#define RPM_MD_SS_TOC_MAGIC               (0xDEEDDEED)
#define NUM_OF_REGIONS_COUNT 			  3
#define RPM_MINIDUMP_SMEM_ID 			  614
#define RPM_SUBSYS						  6  // USING 6 for RPM SS

//---------------------------------------------------------------------------
//  Internal Type Definitions
//---------------------------------------------------------------------------

const md_ss_region rpm_md_ss_regions[NUM_OF_REGIONS_COUNT] =
{

  {
    /* MSG_RAM */
      "rpm_msgram",
      0,                    
      MD_REGION_VALID,      
      0x045F0000,                
      0x6000,
  },
  {
    /* CODERAM */
      "rpm_coderam",
      0,                    
      MD_REGION_VALID,      
      0x04600000,                
      0x28000,
  },
  {
    /* DATARAM */
      "rpm_dataram",
      0,                    
      MD_REGION_VALID,      
      0x04690000,                
      0x14000,
  }

};

void rpm_mini_dump_init(void)
{

   md_global_toc *md_gtoc = NULL;
   md_ss_toc *ss_toc =  NULL;
   uint64 smem_global_addr;
   uint64 *rpm_smem_base = NULL;
   smem_global_addr = (*((uint32* )MD_SHARED_IMEM_BASE));
   rpm_smem_base = (uint64 *)smem_alloc( RPM_MINIDUMP_SMEM_ID, sizeof(md_ss_region)* NUM_OF_REGIONS_COUNT);
   CORE_VERIFY(rpm_smem_base != NULL);
   memscpy(rpm_smem_base, sizeof(md_ss_region)*NUM_OF_REGIONS_COUNT, &rpm_md_ss_regions, sizeof(md_ss_region)*NUM_OF_REGIONS_COUNT);
    
   md_gtoc = (md_global_toc*)smem_global_addr;
   
   if (md_gtoc->md_toc_init != TRUE)
		CORE_VERIFY(0);
	
   ss_toc = &md_gtoc->md_ss_toc[RPM_SUBSYS];
   ss_toc->md_ss_toc_init             = RPM_MD_SS_TOC_MAGIC;
   ss_toc->md_ss_enable_status        = MD_SS_ENABLED;
   /*qsee md blobs will be encrypted in SDI pass#1.*/
   ss_toc->encryption_required        = MD_SS_ENCR_REQ;
   ss_toc->encryption_status          = MD_SS_ENCR_START;
   ss_toc->ss_region_count            = NUM_OF_REGIONS_COUNT;
   ss_toc->md_ss_smem_regions_baseptr = (uint64)rpm_smem_base;
   return;
 
}

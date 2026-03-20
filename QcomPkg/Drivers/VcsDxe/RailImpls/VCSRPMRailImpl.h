#ifndef __VCSRPMRAILIMPL_H__
#define __VCSRPMRAILIMPL_H__
/*
===========================================================================
*/
/**
  @file VCSRPMRailImpl.h

  Interface definitions for the RPM rail impl type.
*/
/*
  ====================================================================

  Copyright (c) 2017 Qualcomm Technologies Incorporated.  All Rights Reserved.
  QUALCOMM Proprietary and Confidential.

  ====================================================================

  $Header: //components/rel/boot.xf/4.1/QcomPkg/Drivers/VcsDxe/RailImpls/VCSRPMRailImpl.h#1 $
  $DateTime: 2019/06/28 05:17:31 $
  $Author: pwbldsvc $
*/


/*=========================================================================
      Include Files
==========================================================================*/

#include "../VCSBSP.h"


/*=========================================================================
      Extern data
==========================================================================*/

extern VCSRailControlType VCSRPMRailImplControl;

/*=========================================================================
      Type Definitions
==========================================================================*/

/*
 * VCSRPMRailImplType
 *
 * 
 */
typedef struct VCSRPMRailImplType
{
  const char* szLocalName;
  const char* szRemoteName;
  const char* szUnits;
} VCSRPMRailImplType;


#endif  /* __VCSRPMAILIMPL_H__ */ 


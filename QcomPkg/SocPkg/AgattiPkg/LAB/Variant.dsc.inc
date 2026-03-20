#==============================================================================
# @file Common_AgattiPkg.dscinc
# SDMAgattiPkg Loader package.
#
# Copyright (c) 2017 Qualcomm Technologies, Inc. All rights reserved.
# Portions Copyright (c) 2009 - 2010, Apple Inc. All rights reserved.
# This program and the accompanying materials
# are licensed and made available under the terms and conditions of the BSD License
# which accompanies this distribution.  The full text of the license may be found at
# http://opensource.org/licenses/bsd-license.php
#
# THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
# WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.
#==============================================================================


[LibraryClasses.common]
  PmicLib|QcomPkg/SocPkg/AgattiPkg/Library/PmicLib/PmicLib.inf
  PmicLoaderLib|QcomPkg/SocPkg/AgattiPkg/Library/PmicLib/loader/PmicLoaderLib.inf
  DDRTargetLib|QcomPkg/SocPkg/AgattiPkg/Library/DDRTargetLib/DDRTargetLib_b.inf
  DSFTargetLib|QcomPkg/SocPkg/AgattiPkg/Library/DSFTargetLib/DSFTargetLib_b.inf
  CPRTargetLib|QcomPkg/SocPkg/AgattiPkg/Library/CPRTargetLib/Loader/CPRTargetLib.inf
  RailwayTargetLib|QcomPkg/SocPkg/AgattiPkg/Library/RailwayTargetLib/RailwayTargetLib.inf  
  XBLCdtLib|QcomPkg/SocPkg/Library/XBLLoaderLib/XBLCdtBLib.inf
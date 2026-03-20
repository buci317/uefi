#==============================================================================
# @file Common_KamortaPkg.dscinc
# SDMKamortaPkg Loader package.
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
  PmicLib|QcomPkg/SocPkg/KamortaPkg/Library/PmicLib/PmicLib.inf
  PmicLoaderLib|QcomPkg/SocPkg/KamortaPkg/Library/PmicLib/loader/PmicLoaderLib.inf
  DDRTargetLib|QcomPkg/SocPkg/KamortaProPkg/Library/DDRTargetLib/DDRTargetLib_a.inf
  DSFTargetLib|QcomPkg/SocPkg/KamortaProPkg/Library/DSFTargetLib/DSFTargetLib_a.inf
  CPRTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/CPRTargetLib/Loader/CPRTargetLib.inf
  RailwayTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/RailwayTargetLib/RailwayTargetLib.inf  
  XBLCdtLib|QcomPkg/SocPkg/Library/XBLLoaderLib/XBLCdtALib.inf
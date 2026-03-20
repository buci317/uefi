#==============================================================================
# @file Common_DivarPkg.dscinc
# SDMDivarPkg Loader package.
#
# Copyright (c) 2017 - 2019 Qualcomm Technologies, Inc. All rights reserved.
# Portions Copyright (c) 2009 - 2010, Apple Inc. All rights reserved.
# This program and the accompanying materials
# are licensed and made available under the terms and conditions of the BSD License
# which accompanies this distribution.  The full text of the license may be found at
# http://opensource.org/licenses/bsd-license.php
#
# THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
# WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.
#==============================================================================


!include QcomPkg/SocPkg/Common/Common.dsc.inc
!include QcomPkg/SocPkg/DivarPkg/$(VAR)/Variant.dsc.inc
[LibraryClasses.common]
  ClockLoaderLib|QcomPkg/SocPkg/DivarPkg/Library/ClockLoaderLib/ClockLoaderLib.inf
  UartSettingsLib|QcomPkg/SocPkg/DivarPkg/Settings/UART/UartSettingsLib.inf
  DALGenLibLoader|QcomPkg/SocPkg/DivarPkg/Settings/DALConfig/DALGenLibLoader.inf
  DALGenLibTools|QcomPkg/SocPkg/DivarPkg/Settings/DALConfig/DALGenLibTools.inf
  DALConfigLoaderLib|QcomPkg/SocPkg/DivarPkg/Settings/DALConfig/DALConfigLoaderLib.inf
  DALConfigToolsLib|QcomPkg/SocPkg/DivarPkg/Settings/DALConfig/DALConfigToolsLib.inf
  SdccClockLib|QcomPkg/SocPkg/DivarPkg/Library/SdccClockLib/SdccLoaderClockLib.inf
  SdccTargetLib|QcomPkg/SocPkg/DivarPkg/Library/SdccTargetLib/SdccLoaderTargetLib.inf
  UfsTargetBootLib|QcomPkg/SocPkg/DivarPkg/Library/UfsTargetLib/UfsTargetBootLib.inf
  UfsTargetJtagLib|QcomPkg/SocPkg/DivarPkg/Library/UfsTargetLib/UfsTargetJtagLib.inf
  SpiNorCommonLib|QcomPkg/Library/NullLibs/SpiNorCommonLibNull/SpiNorCommonNullLib.inf
  IcbTargetLib|QcomPkg/SocPkg/DivarPkg/Library/ICBTargetLib/ICBTargetLib.inf
  IcbCfgLib|QcomPkg/Library/ICBLib/ICBLib.inf
  ChipInfoTargetLib|QcomPkg/SocPkg/DivarPkg/Library/ChipInfoTargetLib/ChipInfoTargetLib.inf
  QusbDciCommonLib|QcomPkg/SocPkg/DivarPkg/Library/QusbDciCommonLib/QusbDciCommonLib.inf
  UsbSharedLib|QcomPkg/SocPkg/DivarPkg/Library/UsbSharedLib/UsbSharedLibLoader.inf
  TsensTargetLib|QcomPkg/SocPkg/DivarPkg/Library/TsensTargetLib/TsensTargetLib.inf
  #TsensTargetLib|QcomPkg/Library/NullLibs/TsensTargetLibNull/TsensTargetLibNull.inf
  #TsensLoaderLib|QcomPkg/Library/NullLibs/TsensLoaderLibNull/TsensLoaderLibNull.inf
  DDITargetLib|QcomPkg/Library/NullLibs/DDILibNull/DDILibNull.inf
  # SPMI Library
  SPMILib|QcomPkg/SocPkg/DivarPkg/Library/SPMILib/SPMILib.inf
  
  I2CFWImageLib|QcomPkg/SocPkg/DivarPkg/Settings/I2C/I2CFWImageLib.inf


[PcdsFixedAtBuild.common]

#
# Target Specific PCDs
#
  # Timers
  gArmTokenSpaceGuid.PcdArmArchTimerFreqInHz|19200000
  gArmTokenSpaceGuid.PcdArmArchTimerSecIntrNum|17
  gArmTokenSpaceGuid.PcdArmArchTimerIntrNum|18

  gArmTokenSpaceGuid.PcdGicDistributorBase|0x0F200000
  gArmTokenSpaceGuid.PcdGicRedistributorsBase|0x0F300000
  gArmTokenSpaceGuid.PcdGicInterruptInterfaceBase|0x0F300000
  gQcomTokenSpaceGuid.PcdQGICCBaseAddress|0x0F300000
  
  gQcomTokenSpaceGuid.PcdQTimerAC_BasePhys|0x0F120000
  gQcomTokenSpaceGuid.PcdQTimerV1BasePhys|0x0F121000
  gQcomTokenSpaceGuid.PcdQTimerV2BasePhys|0x0F122000
  gQcomTokenSpaceGuid.PcdQTimerFrame|0
  gQcomTokenSpaceGuid.PcdQTimerEnabled|1
  
  #################################
  ## PcdSmemBaseAddress is currently used by smem library
  #################################
  gQcomTokenSpaceGuid.PcdSmemBaseAddress|0x46000000  #64-bit smem addr
  gQcomTokenSpaceGuid.PcdSmemSize|0x00200000         # 2MB

[BuildOptions.AARCH64]
  GCC:*_*_AARCH64_ARCHCC_FLAGS  == -mllvm -inline-threshold-multicaller-size=20 -mtune=cortex-a53 -DMDEPKG_NDEBUG -DQCOM_EDK2_PATCH $(FEATURE_FLAGS) -I$(WORKSPACE)/QcomPkg/SocPkg/DivarPkg/Include -include $(WORKSPACE)/QcomPkg/SocPkg/DivarPkg/Include/Target_cust.h
  GCC:*_*_AARCH64_ARCHPP_FLAGS  == -DMDEPKG_NDEBUG -DQCOM_EDK2_PATCH $(FEATURE_FLAGS) -I$(WORKSPACE)/QcomPkg/SocPkg/DivarPkg/Include -include $(WORKSPACE)/QcomPkg/SocPkg/DivarPkg/Include/Target_cust.h

!if $(PRODMODE) == "PRODMODE"
  GCC:*_*_*_CC_FLAGS = -DPRODMODE
!endif
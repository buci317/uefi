#==============================================================================
# @file Common_AgattiPkg.dscinc
# SDMAgattiPkg Loader package.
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
!include QcomPkg/SocPkg/AgattiPkg/$(VAR)/Variant.dsc.inc
[LibraryClasses.common]
  ClockLoaderLib|QcomPkg/SocPkg/AgattiPkg/Library/ClockLoaderLib/ClockLoaderLib.inf
  UartSettingsLib|QcomPkg/SocPkg/AgattiPkg/Settings/UART/UartSettingsLib.inf
  DALGenLibLoader|QcomPkg/SocPkg/AgattiPkg/Settings/DALConfig/DALGenLibLoader.inf
  DALGenLibTools|QcomPkg/SocPkg/AgattiPkg/Settings/DALConfig/DALGenLibTools.inf
  DALConfigLoaderLib|QcomPkg/SocPkg/AgattiPkg/Settings/DALConfig/DALConfigLoaderLib.inf
  DALConfigToolsLib|QcomPkg/SocPkg/AgattiPkg/Settings/DALConfig/DALConfigToolsLib.inf
  SdccClockLib|QcomPkg/SocPkg/AgattiPkg/Library/SdccClockLib/SdccLoaderClockLib.inf
  SdccTargetLib|QcomPkg/SocPkg/AgattiPkg/Library/SdccTargetLib/SdccLoaderTargetLib.inf
  UfsTargetBootLib|QcomPkg/Library/NullLibs/UfsTargetLibNull/UfsLoaderLibNull.inf
  UfsTargetJtagLib|QcomPkg/Library/NullLibs/UfsTargetLibNull/UfsJtagLibNull.inf
  SpiNorCommonLib|QcomPkg/Library/NullLibs/SpiNorCommonLibNull/SpiNorCommonNullLib.inf
  IcbTargetLib|QcomPkg/SocPkg/AgattiPkg/Library/ICBTargetLib/ICBTargetLib.inf
  IcbCfgLib|QcomPkg/Library/ICBLib/ICBLib.inf
  ChipInfoTargetLib|QcomPkg/SocPkg/AgattiPkg/Library/ChipInfoTargetLib/ChipInfoTargetLib.inf
  QusbDciCommonLib|QcomPkg/SocPkg/AgattiPkg/Library/QusbDciCommonLib/QusbDciCommonLib.inf
  UsbSharedLib|QcomPkg/SocPkg/AgattiPkg/Library/UsbSharedLib/UsbSharedLibLoader.inf
  TsensTargetLib|QcomPkg/SocPkg/AgattiPkg/Library/TsensTargetLib/TsensTargetLib.inf
  DDITargetLib|QcomPkg/Library/NullLibs/DDILibNull/DDILibNull.inf
  # SPMI Library
  SPMILib|QcomPkg/SocPkg/AgattiPkg/Library/SPMILib/SPMILib.inf
  
  I2CFWImageLib|QcomPkg/SocPkg/AgattiPkg/Settings/I2C/I2CFWImageLib.inf

  PrngLib|QcomPkg/Library/NullLibs/RNGLibNull/RNGLibSwNull.inf
  RNGLib|QcomPkg/Library/NullLibs/RNGLibNull/RNGLibSwNull.inf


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
  GCC:*_*_AARCH64_ARCHCC_FLAGS  == -mllvm -inline-threshold-multicaller-size=20 -mtune=cortex-a53 -DMDEPKG_NDEBUG -DQCOM_EDK2_PATCH $(FEATURE_FLAGS) -I$(WORKSPACE)/QcomPkg/SocPkg/AgattiPkg/Include -include $(WORKSPACE)/QcomPkg/SocPkg/AgattiPkg/Include/Target_cust.h
  GCC:*_*_AARCH64_ARCHPP_FLAGS  == -DMDEPKG_NDEBUG -DQCOM_EDK2_PATCH $(FEATURE_FLAGS) -I$(WORKSPACE)/QcomPkg/SocPkg/AgattiPkg/Include -include $(WORKSPACE)/QcomPkg/SocPkg/AgattiPkg/Include/Target_cust.h

!if $(PRODMODE) == "PRODMODE"
  GCC:*_*_*_CC_FLAGS = -DPRODMODE
!endif
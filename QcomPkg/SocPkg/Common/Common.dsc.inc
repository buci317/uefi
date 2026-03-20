#==============================================================================
# @file SDM855Pkg_Loader.dsc
# SDM855 Loader package.
#
# Copyright (c) 2017 - 2021,2023 Qualcomm Technologies, Inc. All rights reserved.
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
  # EDK2 Libraries
  NULL|ArmPkg/Library/CompilerIntrinsicsLib/CompilerIntrinsicsLib.inf
  BaseLib|MdePkg/Library/BaseLib/BaseLib.inf
  BaseMemoryLib|ArmPkg/Library/BaseMemoryLibStm/BaseMemoryLibStm.inf
  DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
  PcdLib|MdePkg/Library/BasePcdLibNull/BasePcdLibNull.inf

  # Qcom Generic Libraries
  AdcLoaderLib|QcomPkg/Library/AdcLib/build/AdcLoaderLib.inf
  #Bam Lib
  BamLoaderLib|QcomPkg/Library/BamLib/BamLoaderLib.inf
  BamTargetLib|QcomPkg/SocPkg/Library/BamTargetLib/BamTargetLib.inf
  BootDisplayLib|QcomPkg/Library/BootDisplayLib/BootDisplayLib.inf
  BusyWaitLib|QcomPkg/Library/BusyWaitLib/BusyWaitLoaderLib.inf
  ChipInfoDalFwkLib|QcomPkg/Library/ChipInfoLib/ChipInfoDalFwk.inf
  ChipInfoCommonLib|QcomPkg/Library/ChipInfoLib/ChipInfoCommon.inf
  ChipInfoSKULib|QcomPkg/Library/NullLibs/ChipInfoSKULibNull/ChipInfoSKULibNull.inf
  ChipInfoLoaderLib|QcomPkg/Library/ChipInfoLib/ChipInfoLoader.inf
  CoreUtilsLib|QcomPkg/Library/CoreUtilsLib/CoreUtilsLib.inf
  DALCommonLoaderLib|QcomPkg/Library/DALCommonLib/DALCommonLoaderLib.inf
  DALFwkLib|QcomPkg/Library/DALFwkLib/DALFwkLib.inf
  FontLib|QcomPkg/Library/FontLib/FontLib.inf
  HFATLib|QcomPkg/Library/HFATLib/HFATLib.inf
  ColdplugEfsLib|QcomPkg/Library/ColdplugLib/ColdplugEfsLib.inf
  ColdplugLib|QcomPkg/Library/ColdplugLib/ColdplugSpiNorLib.inf

  ImageVersionLib|QcomPkg/Library/ImageVersionLib/ImageVersionLib.inf
  LoaderCacheLib|QcomPkg/XBLLoader/LoaderCacheLib.inf
  XBLConfigLib|QcomPkg/Library/XBLConfig/XBLConfigLib.inf
  XcfgLoaderElf|QcomPkg/Library/XBLConfig/XcfgLoaderElfLib.inf
  MuslLib|QcomPkg/Library/MuslLib/MuslLib.inf
  NULL|QcomPkg/Library/MuslLib/MuslLib.inf
  NULL|QcomPkg/Library/StackCanaryBaseLib/StackCanaryBaseLibLoader.inf
  PlatformInfoLoaderLib|QcomPkg/Library/PlatformInfoLib/PlatformInfoLoader.inf
  QusbLib|QcomPkg/Library/QusbLib/QusbLib.inf
  ROMFSLib|QcomPkg/Library/EfsLib/ROMFSLib.inf
  RailwayLib|QcomPkg/Library/RailwayLib/RailwayLib.inf
  SPILib|QcomPkg/Library/NullLibs/SPILibNull/SPILibNull.inf
  I2CLib|QcomPkg/Library/I2CLib/I2CLib.inf
  SPMIApiLib|QcomPkg/Library/SPMIApiLib/SPMIApiLib.inf
  SdccCommonLib|QcomPkg/Library/SdccCommonLib/SdccCommonLib.inf
  SdccHalLib|QcomPkg/Library/SdccCommonLib/SdccHalLib/SdccHalLib.inf
  StackCanaryBaseLib|QcomPkg/Library/StackCanaryBaseLib/StackCanaryBaseLibLoader.inf
  ClockLoaderLib|QcomPkg/Library/ClockLoaderLib/ClockLoaderLib.inf
  UartLib|QcomPkg/Library/UartQupv3Lib/UartLoaderLib.inf
  ServicesUtilsLib|QcomPkg/Library/ServicesLib/ServicesUtilsLib.inf
  SmemLib|QcomPkg/Library/SmemLib/build/SmemLibXBLLoader.inf
  SpiNorCommonLib|QcomPkg/Library/SpiNorCommonLib/SpiNorCommonLib.inf
  TimetickLib|QcomPkg/Library/TimetickLibB/TimetickLib.inf
  UfsJtagLib|QcomPkg/Library/UfsCommonLib/UfsJtagLib.inf
  UfsLoaderLib|QcomPkg/Library/UfsCommonLib/UfsLoaderLib.inf
  #PrngLib|QcomPkg/SocPkg/Library/RNGLoaderLib/RNGLibHw.inf
  HashLib|QcomPkg/Library/NullLibs/CryptoDriversLibNull/CeLibNull.inf
  
  DllPathSaveLib|QcomPkg/Library/DllPathSaveLib/DllPathSaveLib.inf


  # TSENS Libraries
  TsensLoaderLib|QcomPkg/Library/TsensLib/TsensLoaderLib.inf
  BootTempCheckLib|QcomPkg/Library/BootTempCheckLib/BootTempCheckLib.inf

  # Security Libs (TBD: To remove, no longer needed)
  UIELib|QcomPkg/Library/NullLibs/UIELibNull/UIELibNull.inf
  AptLib|QcomPkg/Library/NullLibs/AptLibNull/AptLibNull.inf
  #RNGLib|QcomPkg/SocPkg/Library/RNGLoaderLib/RNGLibHw.inf
  CryptoRDILib|QcomPkg/SocPkg/Library/CryptoInterfaceLib/CryptoRDILib.inf
  CryptoLoaderILib|QcomPkg/SocPkg/Library/CryptoInterfaceLib/CryptoLoaderILib.inf

  # Target Libraries
  XBLLoaderLib|QcomPkg/SocPkg/Library/XBLLoaderLib/XBLLoaderLib.inf
  XBLCommonLib|QcomPkg/SocPkg/Library/XBLLoaderLib/XBLCommonLib.inf
  DDRTargetLib|QcomPkg/Library/NullLibs/DDRTargetLibNull/DDRTargetLibNull.inf
  #DSFTargetLib|QcomPkg/SocPkg/Library/DSFTargetLib/DSFTargetLib.inf
  SpinorCoreTargetLib|QcomPkg/SocPkg/Library/SpinorTargetLib/SpinorCoreTargetLib.inf
#  UfsTargetBootLib|QcomPkg/SocPkg/Library/UfsTargetLib/UfsTargetBootLib.inf
#  UfsTargetJtagLib|QcomPkg/SocPkg/Library/UfsTargetLib/UfsTargetJtagLib.inf

  TlmmLib|QcomPkg/Library/TlmmLib/TlmmLib.inf
  SmemTargetLib|QcomPkg/SocPkg/Library/SmemTargetLib/SmemTargetLib.inf
  DisplayLib|QcomPkg/Library/NullLibs/DisplayLibNull/DisplayLibNull.inf
  UsbWrapperLayerLib|QcomPkg/SocPkg/Library/UsbWrapperLayerLib/UsbWrapperLayerLib.inf

  LockLib|QcomPkg/Library/LockLib/LockLibNull.inf

  # SDCC
#  SdccClockLib|QcomPkg/SocPkg/Library/SdccClockLib/SdccLoaderClockLib.inf
#  SdccTargetLib|QcomPkg/SocPkg/Library/SdccTargetLib/SdccLoaderTargetLib.inf
  #NULL Target Reset
  TargetResetLib|QcomPkg/Library/NullLibs/TargetResetLibNull/TargetResetLib.inf
  QcomBaseLib|QcomPkg/Library/NullLibs/QcomBaseLibNull/QcomBaseLib.inf
  IoLib|MdePkg/Library/BaseIoLibIntrinsic/BaseIoLibIntrinsic.inf

################################################################################
#
# Pcd Section - list of all EDK II PCD Entries defined by this Platform
#
################################################################################

[PcdsFeatureFlag.common]

[PcdsFixedAtBuild.common]

#
# Target Specific PCDs
#
  ## Generic SMEM information that SMEM lib might need
  ## LSB represents chip family, other bytes are unused for now.
  gQcomTokenSpaceGuid.PcdSmemInformation|0x00000007  # 7 = Bruin  

  # SDCC
  gQcomTokenSpaceGuid.SDCCExtSlotNumber|1
  gQcomTokenSpaceGuid.SDCCEmmcSlotNumber|0
  gQcomTokenSpaceGuid.SDCCRpmbKey|{0x20, 0xAA, 0x9C, 0xF4, 0x99, 0x4D, 0xD4, 0xFE, 0xA5, 0x85, 0xBE, 0x96, 0x6, 0x1, 0xD1, 0xA9, 0xC3, 0x3, 0x4F, 0x91, 0x62, 0x7C, 0x64, 0x53, 0x38, 0xC1, 0x1F, 0xF2, 0x76, 0x4D, 0x2E, 0xC4}
  gQcomTokenSpaceGuid.SDCCEventBasedSDDetectEnabled|FALSE
  gQcomTokenSpaceGuid.SDCCDmaEnabled|TRUE
  gQcomTokenSpaceGuid.SDCCEmmcHwResetEnabled|TRUE
  gQcomTokenSpaceGuid.SDCCMaxSlotNumber|2
  gQcomTokenSpaceGuid.SDCCSdhciEnable|TRUE
  ## SDCC eMMC speed mode - DDR50: 0, HS200: 1, HS400: 2 SDR: 3 ##
  gQcomTokenSpaceGuid.SDCCEmmcSpeedMode|2


#==============================================================================
# @file Loader.dsc
# KamortaPkg Loader package.
#
# Copyright (c) 2017 - 2019 Qualcomm Technologies, Inc. All rights reserved.
#==============================================================================

################################################################################
#
# Defines Section - statements that will be processed to create a Makefile.
#
################################################################################
[Defines]
  PLATFORM_NAME                  = KamortaPkg
  PLATFORM_GUID                  = AA99686E-4D75-3829-5220-F4874BA2F216
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = DEBUG|RELEASE
  SKUID_IDENTIFIER               = DEFAULT

  OUTPUT_DIRECTORY               = Build/Kamorta$(VAR)/Loader

!include QcomPkg/SocPkg/KamortaPkg/Common/TargetCommon.dsc.inc

################################################################################
#
# Components Section - list of all EDK II Modules needed by this Platform
#
################################################################################
[Components.common]
  QcomPkg/XBLLoader/XBLLoader.inf {
    <LibraryClasses>
      DevPrgLLib|QcomPkg/Library/NullLibs/DevPrgLLibNull/DevPrgLLibNull.inf
      DevPrgDLib|QcomPkg/Library/NullLibs/DevPrgDLibNull/DevPrgDLibNull.inf
      BootDdrTrainingLib|QcomPkg/XBLLoader/BootDdrTrainingLib.inf
      BootDebugLib|QcomPkg/XBLLoader/BootDebugLib.inf
      QusbLdrLib|QcomPkg/SocPkg/KamortaPkg/Library/QusbLdrLib/QusbLdrLib.inf
      VSenseTargetLib|QcomPkg/Library/NullLibs/VSenseTargetLibNull/VSenseTargetLibNull.inf
      LoaderAptLib|QcomPkg/Library/NullLibs/LoaderAptLibNull/LoaderAptLibNull.inf
      SdccCommonLib|QcomPkg/Library/SdccCommonLib/SdccCommonReducedLib.inf
      ProcLib|QcomPkg/Library/ProcLib/ProcLib.inf
      ClockTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/ClockTargetLib/ClockTargetLib.inf
      #ClockTargetLib|QcomPkg/Library/NullLibs/ClockLibNull/ClockLibNull.inf
      TLMMTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/TLMMTargetLib/TLMMTargetLib.inf
      IcbTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/ICBTargetLib/ICBTargetLib.inf
      # SPMI Library
      SPMILib|QcomPkg/SocPkg/KamortaPkg/Library/SPMILib/SPMILib.inf
      ChipInfoDalFwkLib|QcomPkg/Library/ChipInfoLib/ChipInfoDalFwk.inf

      # Only required for XBL loader
      #CPRTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/CPRTargetLib/Loader/CPRTargetLib.inf
      #CPRTargetLib|QcomPkg/Library/NullLibs/PowerLibNull/CprLibNull.inf
      #RailwayTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/RailwayTargetLib/RailwayTargetLib.inf
	  HashLib|QcomPkg/Library/NullLibs/CryptoDriversLibNull/CeLibNull.inf
      RNGLoaderLib|QcomPkg/SocPkg/KamortaPkg/Library/RNGLoaderLib/RNGLibHw.inf 
	  PrngLib|QcomPkg/SocPkg/KamortaPkg/Library/RNGLoaderLib/RNGLibHw.inf
      I2CLib|QcomPkg/Library/I2CLib/I2CLibLoader.inf
      I2CFWImageLib|QcomPkg/SocPkg/KamortaPkg/Settings/I2C/I2CFWImageLib.inf
      UefiBootServicesTableLib|MdePkg/Library/UefiBootServicesTableLib/UefiBootServicesTableLib.inf
      #This PCD values should match with the ones defined in boot_sbl_shared.h for sbl_build_type.
      <PcdsFixedAtBuild>
        gQcomTokenSpaceGuid.PcdBuildType|0x0
        gQcomTokenSpaceGuid.SDCCDmaEnabled|TRUE
        gQcomTokenSpaceGuid.SDCCSdhciEnable|TRUE
        gQcomTokenSpaceGuid.SDCCEmmcSpeedMode|2
  }


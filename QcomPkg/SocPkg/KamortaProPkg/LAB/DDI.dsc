#==============================================================================
# @file DDI.dsc
# KamortaPkg DDI package.
#
# Copyright (c) 2017 - 2018 Qualcomm Technologies, Inc. All rights reserved.
#==============================================================================

################################################################################
#
# Defines Section - statements that will be processed to create a Makefile.
#
################################################################################
[Defines]
  PLATFORM_NAME                  = KamortaProPkg
  PLATFORM_GUID                  = AA99686E-4D75-3829-5220-F4874BA2F216
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = DEBUG|RELEASE
  SKUID_IDENTIFIER               = DEFAULT

  OUTPUT_DIRECTORY               = Build/KamortaPro$(VAR)/DDI

!include QcomPkg/SocPkg/KamortaProPkg/Common/TargetCommon.dsc.inc

################################################################################
#
# Components Section - list of all EDK II Modules needed by this Platform
#
################################################################################
[Components.common]
  QcomPkg/XBLLoader/DDI.inf {
    <LibraryClasses>
      XBLLoaderLib|QcomPkg/SocPkg/Library/XBLLoaderLib/XBLLoaderDDILib.inf
      DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
      SmemLib|QcomPkg/Library/NullLibs/SmemLibNull/SmemLibNull.inf
      DevPrgLLib|QcomPkg/Library/NullLibs/DevPrgLLibNull/DevPrgLLibNull.inf
      DevPrgDLib|QcomPkg/Library/NullLibs/DevPrgDLibNull/DevPrgDLibNull.inf
      DDITargetLib|QcomPkg/SocPkg/KamortaPkg/Library/DDITargetLib/DDITargetLib_b.inf
      BootDdrTrainingLib|QcomPkg/XBLLoader/BootDdrTrainingLib.inf
      BootDebugLib|QcomPkg/XBLLoader/BootDebugLib.inf
      #BootDebugLib|QcomPkg/XBLLoader/BootDebugLibNull.inf
      LoaderAptLib|QcomPkg/Library/NullLibs/LoaderAptLibNull/LoaderAptLibNull.inf
      QusbTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/QusbTargetLib/QusbTargetLib.inf
      QusbLdrLib|QcomPkg/Library/NullLibs/QusbLdrLibNull/QusbLdrLibNull.inf
      CPRTargetLib|QcomPkg/Library/NullLibs/PowerLibNull/CprLibNull.inf
      VSenseTargetLib|QcomPkg/Library/NullLibs/VSenseTargetLibNull/VSenseTargetLibNull.inf
	  TlmmLib|QcomPkg/Library/TlmmLib/TlmmLib.inf
	  TLMMTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/TLMMTargetLib/TLMMTargetLib.inf
	  XcfgLoaderElf|QcomPkg/Library/XBLConfig/XcfgRamElfLib.inf
	  ProcLib|QcomPkg/Library/ProcLib/ProcLib.inf
	  ClockTargetLib|QcomPkg/SocPkg/KamortaProPkg/Library/ClockTargetLib/ClockTargetLib.inf
	  PrintLib|MdePkg/Library/BasePrintLib/BasePrintLib.inf
      HashLib|QcomPkg/Library/NullLibs/CryptoDriversLibNull/CeLibNull.inf
	  RNGLib|QcomPkg/SocPkg/KamortaPkg/Library/RNGLoaderLib/RNGLibHw.inf 
	  PrngLib|QcomPkg/SocPkg/KamortaPkg/Library/RNGLoaderLib/RNGLibHw.inf
      
      
      #This PCD values should match with the ones defined in boot_sbl_shared.h for sbl_build_type.
      <PcdsFixedAtBuild>
        gQcomTokenSpaceGuid.PcdBuildType|0x5
        
  }


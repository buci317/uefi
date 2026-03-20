#==============================================================================
# @file DevprogD.dsc
# KamortaProPkg Device Programmer
#
# Copyright (c) 2017-2018 Qualcomm Technologies, Inc. All rights reserved.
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

  OUTPUT_DIRECTORY               = Build/KamortaPro$(VAR)/DevprogD

!include QcomPkg/SocPkg/KamortaProPkg/Common/TargetCommon.dsc.inc

################################################################################
#
# Components Section - list of all EDK II Modules needed by this Platform
#
################################################################################
[Components.common]
  QcomPkg/XBLLoader/DevPrgD.inf {
     <LibraryClasses>
      XBLLoaderLib|QcomPkg/SocPkg/Library/XBLLoaderLib/XBLLoaderDevProgLib.inf
      DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
      SmemLib|QcomPkg/Library/NullLibs/SmemLibNull/SmemLibNull.inf
      DevPrgLLib|QcomPkg/Library/NullLibs/DevPrgLLibNull/DevPrgLLibNull.inf
      DevPrgDLib|QcomPkg/SocPkg/Library/DevPrgDLib/DevPrgDLib.inf
      BootDdrTrainingLib|QcomPkg/XBLLoader/BootDdrTrainingLibNull.inf
      BootDebugLib|QcomPkg/XBLLoader/BootDebugLibNull.inf
      VSenseTargetLib|QcomPkg/Library/NullLibs/VSenseTargetLibNull/VSenseTargetLibNull.inf
      ColdplugLib|QcomPkg/Library/NullLibs/ColdplugLibNull/ColdplugLibNull.inf
      LoaderAptLib|QcomPkg/Library/NullLibs/LoaderAptLibNull/LoaderAptLibNull.inf
      QusbTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/QusbTargetLib/QusbTargetLib.inf
      QusbLdrLib|QcomPkg/Library/NullLibs/QusbLdrLibNull/QusbLdrLibNull.inf
      CPRTargetLib|QcomPkg/Library/NullLibs/PowerLibNull/CprLibNull.inf
      RailwayTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/RailwayTargetLib/RailwayTargetLib.inf
      XcfgLoaderElf|QcomPkg/Library/XBLConfig/XcfgRamElfLib.inf
      ProcLib|QcomPkg/Library/ProcLib/ProcLib.inf
      ClockTargetLib|QcomPkg/SocPkg/KamortaProPkg/Library/ClockTargetLib/ClockTargetLib.inf
      #ClockTargetLib|QcomPkg/Library/NullLibs/ClockLibNull/ClockLibNull.inf
      TLMMTargetLib|QcomPkg/SocPkg/KamortaPkg/Library/TLMMTargetLib/TLMMTargetLib.inf
	  UCLib|QcomPkg/Library/UCLib_devprog/UCLib_devprog.inf
      HashLib|QcomPkg/Library/HashLib_loader/HashLibHw_loader.inf
	  RNGLoaderLib|QcomPkg/SocPkg/KamortaPkg/Library/RNGLoaderLib/RNGLibHw.inf 
	  PrngLib|QcomPkg/SocPkg/KamortaPkg/Library/RNGLoaderLib/RNGLibHw.inf

      <PcdsFixedAtBuild>
        gQcomTokenSpaceGuid.PcdBuildType|0x2
   }


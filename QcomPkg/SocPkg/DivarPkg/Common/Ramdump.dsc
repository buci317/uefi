#==============================================================================
# @file Loader.dsc 
# DivarPkg Loader package. 
#  
# Copyright (c) 2017 - 2019 Qualcomm Technologies, Inc. All rights reserved.
#==============================================================================

################################################################################
#
# Defines Section - statements that will be processed to create a Makefile.
#
################################################################################
[Defines]
  PLATFORM_NAME                  = DivarPkg
  PLATFORM_GUID                  = AA99686E-4D75-3829-5220-F4874BA2F216
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = DEBUG|RELEASE
  SKUID_IDENTIFIER               = DEFAULT

  OUTPUT_DIRECTORY               = Build/Divar$(VAR)/RamDump

!include QcomPkg/SocPkg/DivarPkg/Common/TargetCommon.dsc.inc

################################################################################
#
# Components Section - list of all EDK II Modules needed by this Platform
#
################################################################################
[Components.common]
#
# SEC
#
  QcomPkg/SocPkg/Library/XBLRamDumpLib/XBLRamDumpLib.inf {
    <LibraryClasses>
      QusbTargetLib|QcomPkg/SocPkg/DivarPkg/Library/QusbTargetLib/QusbTargetLib.inf
      UsbSharedLib|QcomPkg/SocPkg/DivarPkg/Library/UsbSharedLib/UsbSharedLibLoader.inf	  
      SdccCommonLib|QcomPkg/Library/SdccCommonLib/SdccCommonRamdumpLib.inf
      #ClockTargetLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
      ClockTargetLib|QcomPkg/SocPkg/DivarPkg/Library/ClockTargetLib/ClockTargetLib.inf
	  #ClockTargetLib|QcomPkg/Library/NullLibs/ClockLibNull/ClockLibNull.inf
      #ClockRamDumpLib|QcomPkg/Library/NullLibs/ClockLibNull/ClockRDLibNull.inf
      ClockRamDumpLib|QcomPkg/SocPkg/DivarPkg/Library/ClockTargetLib/ClockRamDumpLib/ClockRamDumpLib.inf
      ArmMmuLib|ArmPkg/Library/ArmMmuLib/ArmMmuBaseLib.inf
      CacheMaintenanceLib|ArmPkg/Library/ArmCacheMaintenanceLib/ArmCacheMaintenanceLib.inf
      MemoryAllocationLib|MdePkg/Library/UefiMemoryAllocationLib/UefiMemoryAllocationLib.inf

      UefiBootServicesTableLib|MdePkg/Library/UefiBootServicesTableLib/UefiBootServicesTableLib.inf

      ProcLib|QcomPkg/Library/ProcLib/ProcLib.inf
      TlmmLib|QcomPkg/Library/TlmmLib/TlmmLib.inf
      TLMMTargetLib|QcomPkg/SocPkg/DivarPkg/Library/TLMMTargetLib/TLMMTargetLib.inf
      IoLib|MdePkg/Library/BaseIoLibIntrinsic/BaseIoLibIntrinsic.inf

      HobLib|EmbeddedPkg/Library/PrePiHobLib/PrePiHobLib.inf
      PrePiHobListPointerLib|EmbeddedPkg/Library/PrePiHobListPointerLib/PrePiHobListPointerLib.inf
      ShLib|QcomPkg/Library/ShLib/ShLibMgr.inf
      TargetResetLib|QcomPkg/Library/NullLibs/TargetResetLibNull/TargetResetLib.inf
      ReportStatusCodeLib|QcomPkg/Library/NullLibs/PeiReportStatusCodeLibFrameworkNull/PeiReportStatusCodeLibNull.inf
      PrintLib|MdePkg/Library/BasePrintLib/BasePrintLib.inf
      SerialPortLib|QcomPkg/Library/SerialPortLib/SerialPortLib.inf
      DebugLib|QcomPkg/Library/DebugLib/DebugLib.inf
	  
	  RNGLoaderLib|QcomPkg/SocPkg/DivarPkg/Library/RNGLoaderLib/RNGLibHw.inf 
	  PrngLib|QcomPkg/SocPkg/DivarPkg/Library/RNGLoaderLib/RNGLibHw.inf
      UCLib|QcomPkg/Library/UCLib_loader/UCLib_loader.inf
      HashLib|QcomPkg/Library/HashLib_loader/HashLibHw_loader.inf 
      CryptoLib|QcomPkg/Library/CryptoLib/CryptoLib.inf


      DisplayLib|QcomPkg/Library/DisplayLib/DisplayLib.inf

      HALDSILib|QcomPkg/Library/HALDSILib/HALDSILib.inf
      HALDPLibStub|QcomPkg/Library/HALDPLib/HALDPLibStub.inf
      ExternalDisplayLib|QcomPkg/Library/ExternalDisplayLib/ExternalDisplayLibStub.inf
      HALMDSSLib|QcomPkg/Library/HALMDSSLib/HALMDSS6xx.inf
      MDPLibBoot|QcomPkg/Library/MDPLib/MDPLibBoot.inf
      MDPPlatformLibBoot|QcomPkg/SocPkg/DivarPkg/Library/MDPPlatformLibBoot/MDPPlatformLibBoot.inf

      <PcdsFixedAtBuild>
        gQcomTokenSpaceGuid.SDCCDmaEnabled|TRUE
        gQcomTokenSpaceGuid.SDCCSdhciEnable|TRUE
        gQcomTokenSpaceGuid.SDCCEmmcSpeedMode|0
  }


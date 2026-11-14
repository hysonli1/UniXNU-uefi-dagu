##
#  Copyright (c) 2011 - 2022, ARM Limited. All rights reserved.
#  Copyright (c) 2014, Linaro Limited. All rights reserved.
#  Copyright (c) 2015 - 2020, Intel Corporation. All rights reserved.
#  Copyright (c) 2018, Bingxing Wang. All rights reserved.
#  Copyright (c) Microsoft Corporation.
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

################################################################################
#
# Defines Section - statements that will be processed to create a Makefile.
#
################################################################################
[Defines]
  PLATFORM_NAME                  = dagu
  PLATFORM_GUID                  = 988A6083-0CFE-471E-8425-C89E84601D8F
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/daguPkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = RELEASE|DEBUG
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = daguPkg/dagu.fdf
  USE_CUSTOM_DISPLAY_DRIVER      = 0

  #
  # 0 = SM8250
  # 1 = SM8250-AB
  # 2 = SM8250-AC
  #
  SOC_TYPE                       = 2

!include KonaPkg/KonaPkg.dsc.inc

[PcdsFixedAtBuild]
  #
  # DDR Memory
  #
  gArmTokenSpaceGuid.PcdSystemMemoryBase|0x80000000

  #
  # UEFI Stack
  #
  gArmPlatformTokenSpaceGuid.PcdCPUCoresStackBase|0x9FF90000
  gArmPlatformTokenSpaceGuid.PcdCPUCorePrimaryStackSize|0x40000

  #
  # SMBIOS
  #
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemManufacturer|"Xiaomi"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemModel|"Pad 5 Pro 12.4"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailModel|"dagu"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailSku|"22081281AC"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemBoardModel|"dagu"

  #
  # Simple Frame Buffer
  #
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferWidth|1600
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferHeight|2560
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferColorDepth|32

  #
  # Platform PEI
  #
  gQcomPkgTokenSpaceGuid.PcdPlatformType|"LA"

  #
  # Dagu bring-up logging: 1 MiB reserved RAM buffer written by DaguDebugLib
  #
  gDaguPkgTokenSpaceGuid.PcdDaguLogBufferBase|0x9E400000
  gDaguPkgTokenSpaceGuid.PcdDaguLogBufferSize|0x00100000

  #
  # UniXNU
  #
  gUniXNUPkgTokenSpaceGuid.PcdUniXNUDeviceModel|"dagu"

[LibraryClasses]
  #
  # Memory Libraries
  #
  MemoryMapLib|daguPkg/Library/MemoryMapLib/MemoryMapLib.inf

  #
  # QCOM Libraries
  #
  ConfigurationMapLib|daguPkg/Library/ConfigurationMapLib/ConfigurationMapLib.inf

  #
  # Debug output goes to the console and to the reserved log buffer
  #
  # dagu: route DEBUG() into the Advanced Logger so Tools -> Advanced Logger can show it.
  # The FAT log from DaguDebugLib is dropped on purpose: after userdata is flashed there is
  # no Android and no adb, so a screen-scannable log is the only working channel.
  DebugLib|AdvLoggerPkg/Library/BaseDebugLibAdvancedLogger/BaseDebugLibAdvancedLogger.inf

  #
  # UniXNU
  #
  UniXNULib|UniXNUPkg/Library/UniXNULib/UniXNULib.inf

[Components]
  #
  # ACPI Tables
  #
  dagu/AcpiTables.inf

  #
  # Persist the debug log buffer to a FAT partition every two seconds
  #
  DaguPkg/Driver/DaguLogDxe/DaguLogDxe.inf

  #
  # UniXNU boot manager and XNU loader
  #
  UniXNUPkg/Driver/UniXNURamDiskDxe/UniXNURamDiskDxe.inf
  UniXNUPkg/Driver/UniXNUDxe/UniXNUDxe.inf
  UniXNUPkg/Application/UniXNU/UniXNU.inf
  DarwinBootPkg/Driver/DarwinBoot.inf

# Advanced Logger include path: AdvLoggerPkg is reached through PACKAGES_PATH but
# AutoGen emits the header directory with a $(WORKSPACE) prefix that does not resolve.
[BuildOptions]
  *_*_*_CC_FLAGS = -I$(WORKSPACE)/Common/Mu/AdvLoggerPkg/Include

[LibraryClasses.common.DXE_CORE]
  DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
  AdvancedLoggerLib|AdvLoggerPkg/Library/AdvancedLoggerLib/DxeCore/AdvancedLoggerLib.inf

[LibraryClasses.common.SEC]
  DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf

[LibraryClasses.common.PEI_CORE]
  DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf

[LibraryClasses.common.PEIM]
  DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf

[LibraryClasses.common.DXE_RUNTIME_DRIVER]
  DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf

[LibraryClasses]
  AdvancedLoggerLib|AdvLoggerPkg/Library/AdvancedLoggerLib/Dxe/AdvancedLoggerLib.inf
  AdvancedLoggerHdwPortLib|AdvLoggerPkg/Library/AdvancedLoggerHdwPortLibNull/AdvancedLoggerHdwPortLibNull.inf
  AdvancedLoggerAccessLib|AdvLoggerPkg/Library/AdvancedLoggerAccessLib/AdvancedLoggerAccessLib.inf
  QrEncoderLib|MsGraphicsPkg/Library/QrEncoderLib/QrEncoderLib.inf
  AssertLib|AdvLoggerPkg/Library/AssertLib/AssertLib.inf

[PcdsFixedAtBuild]
  gAdvLoggerPkgTokenSpaceGuid.PcdAdvancedLoggerPages|16
  gAdvLoggerPkgTokenSpaceGuid.PcdAdvancedLoggerHdwPortDebugPrintErrorLevel|0xFFFFFFFF

[Components]
  UniXNUPkg/Driver/AdvancedLogDxe/AdvancedLogDxe.inf

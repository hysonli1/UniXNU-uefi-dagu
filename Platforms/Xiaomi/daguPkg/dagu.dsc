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
  # Debug verbosity. TRUE routes every DEBUG() level into the Advanced Logger buffer,
  # which is what the Tools menu exports as QR codes. Set to FALSE once the open
  # issues settle: only DEBUG_ERROR is kept then, and the buffer stays short.
  #
  DEFINE DAGU_VERBOSE_LOG = TRUE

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
  #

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
  # DaguLogDxe prints the bootloader summary once (the repeat flooded the logger ring).

  #
  # UniXNU boot manager and XNU loader
  #
  DaguPkg/Driver/DaguLogDxe/DaguLogDxe.inf
  UniXNUPkg/Driver/UniXNURamDiskDxe/UniXNURamDiskDxe.inf
  UniXNUPkg/Driver/UniXNUDxe/UniXNUDxe.inf
  UniXNUPkg/Application/UniXNU/UniXNU.inf
  DarwinBootPkg/Driver/DarwinBoot.inf

# Advanced Logger include path: AdvLoggerPkg is reached through PACKAGES_PATH but
# AutoGen emits the header directory with a $(WORKSPACE) prefix that does not resolve.
[BuildOptions]
  *_*_*_CC_FLAGS = -I$(WORKSPACE)/Common/Mu/AdvLoggerPkg/Include
  #
  # RELEASE adds -D MDEPKG_NDEBUG, which turns DEBUG() into an empty statement at
  # compile time, so no amount of PcdDebugPrintErrorLevel brings the output back.
  # Undefine it while the bring-up diagnostics are needed; drop this line once the
  # open issues are closed, because it costs code size in every module.
  #
  *_*_*_CC_FLAGS = -UMDEPKG_NDEBUG

[LibraryClasses.common.DXE_CORE]
  # DxeCore must consume the DxeCore AdvancedLoggerLib, otherwise that library is
  # never linked, its constructor never runs and gAdvancedLoggerProtocolGuid is never
  # installed, so AdvancedLogDxe stays undispatched and the Tools menu stays empty.
  DebugLib|AdvLoggerPkg/Library/BaseDebugLibAdvancedLogger/BaseDebugLibAdvancedLogger.inf
  AdvancedLoggerLib|AdvLoggerPkg/Library/AdvancedLoggerLib/DxeCore/AdvancedLoggerLib.inf

[LibraryClasses.common.SEC]
  DebugLib|AdvLoggerPkg/Library/BaseDebugLibAdvancedLogger/BaseDebugLibAdvancedLogger.inf
  # Pei-less SEC (SiliciumPkg/Sec) must format the fixed buffer itself: the plain Sec
  # instance only writes an empty ADVANCED_LOGGER_PTR (LogBuffer = 0) and never creates
  # the info block, so with PcdAdvancedLoggerFixedInRAM = TRUE every later stage failed
  # ValidateInfoBlock and DXE silently allocated a private buffer at 0x9AABF000 -- the
  # QR log therefore never contained a single SEC/PrePi/PEI line.
  AdvancedLoggerLib|DaguPkg/Library/DaguSecLoggerLib/DaguSecLoggerLib.inf

[LibraryClasses.common.PEI_CORE]
  DebugLib|AdvLoggerPkg/Library/PeiDebugLibAdvancedLogger/PeiDebugLibAdvancedLogger.inf
  AdvancedLoggerLib|AdvLoggerPkg/Library/AdvancedLoggerLib/PeiCore/AdvancedLoggerLib.inf

[LibraryClasses.common.PEIM]
  DebugLib|AdvLoggerPkg/Library/PeiDebugLibAdvancedLogger/PeiDebugLibAdvancedLogger.inf
  AdvancedLoggerLib|AdvLoggerPkg/Library/AdvancedLoggerLib/Pei/AdvancedLoggerLib.inf

[LibraryClasses.common.DXE_RUNTIME_DRIVER]
  DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf

[LibraryClasses]
  AdvancedLoggerLib|AdvLoggerPkg/Library/AdvancedLoggerLib/Dxe/AdvancedLoggerLib.inf
  AdvancedLoggerHdwPortLib|AdvLoggerPkg/Library/AdvancedLoggerHdwPortLibNull/AdvancedLoggerHdwPortLibNull.inf
  AdvancedLoggerAccessLib|AdvLoggerPkg/Library/AdvancedLoggerAccessLib/AdvancedLoggerAccessLib.inf
  QrEncoderLib|MsGraphicsPkg/Library/QrEncoderLib/QrEncoderLib.inf
  AssertLib|AdvLoggerPkg/Library/AssertLib/AssertLib.inf

[PcdsFixedAtBuild]
  # dagu: SiliciumPkg disables all debug printing for RELEASE, which would leave the
  # Advanced Logger buffer empty. Enable the print bit so DEBUG() reaches it.
  gEfiMdePkgTokenSpaceGuid.PcdDebugPropertyMask|0x2F
# ERROR | WARN | INFO:1 | INFO:0
# DEBUG_ERROR 0x80000000, DEBUG_WARN 0x00000002, DEBUG_INFO 0x00000040.
# DebugLib.h indexes the INFO bit by PcdDebugPrintErrorLevel bit 0, so the plain
# 0xFFFFFFFF setting also enables LOAD/POOL/PAGE/DISPATCH and floods the 1 MiB ring
# with 1458 QR frames. Keep the three useful levels instead.
!if $(DAGU_VERBOSE_LOG) == TRUE
  gEfiMdePkgTokenSpaceGuid.PcdDebugPrintErrorLevel|0x80000042
!else
  gEfiMdePkgTokenSpaceGuid.PcdDebugPrintErrorLevel|0x80000000
!endif
  # dagu: one fixed 1 MiB buffer at 0x9E400000, the region MemoryMapLib already reserves
  # as "Dagu Log". Sharing it means SEC, PEI and DXE append to the same log instead
  # of each stage starting its own.
  gAdvLoggerPkgTokenSpaceGuid.PcdAdvancedLoggerBase|0x9E400000
  gAdvLoggerPkgTokenSpaceGuid.PcdAdvancedLoggerPages|2048
  gAdvLoggerPkgTokenSpaceGuid.PcdAdvancedLoggerPreMemPages|64
  gAdvLoggerPkgTokenSpaceGuid.PcdAdvancedLoggerHdwPortDebugPrintErrorLevel|0xFFFFFFFF

[Components]
  UniXNUPkg/Driver/AdvancedLogDxe/AdvancedLogDxe.inf

#
# PcdAdvancedLoggerFixedInRAM is a feature flag, not a fixed PCD.
#
[PcdsFeatureFlag]
  gAdvLoggerPkgTokenSpaceGuid.PcdAdvancedLoggerFixedInRAM|TRUE

/**
  Copyright (c) 2011-2017, ARM Limited. All rights reserved.
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/PcdLib.h>
#include <Library/DebugLib.h>
#include <Library/PrePiLib.h>
#include <Library/DebugAgentLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/SerialPortLib.h>
#include <Library/PlatformSecLib.h>
#include <Library/PrePiHobListPointerLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/TimerLib.h>
#include <Library/HobLib.h>

#include "Sec.h"

//
// The bootloader passes the device tree pointer in x0; ModuleEntryPoint.S stores it
// here before anything reuses x0. UniXNURamDiskDxe and DarwinBoot look it up through
// the entry-argument HOB, whose GUID is shared with the UniXNU package.
//

STATIC
UINT32
SecBe32 (
  IN CONST UINT8  *P
  )
{
  return ((UINT32)P[0] << 24) | ((UINT32)P[1] << 16) | ((UINT32)P[2] << 8) | (UINT32)P[3];
}

STATIC
VOID
SecLogInitrdFromFdt (
  IN UINT64  Dtb
  )
{
  CONST UINT8  *D = (CONST UINT8 *)(UINTN)Dtb;
  UINT32       Total;
  UINT32       OffStruct;
  UINT32       OffStrings;
  CONST UINT8  *P;
  CONST UINT8  *Strings;
  INT32        Depth;

  if (SecBe32 (D) != 0xD00DFEED) {
    DEBUG ((EFI_D_ERROR, "SEC: x0 0x%lx is not an FDT (first word 0x%x)\n", Dtb, SecBe32 (D)));
    return;
  }

  Total      = SecBe32 (D + 4);
  OffStruct  = SecBe32 (D + 8);
  OffStrings = SecBe32 (D + 12);
  DEBUG ((EFI_D_ERROR, "SEC: FDT at 0x%lx totalsize 0x%x struct 0x%x strings 0x%x\n", Dtb, Total, OffStruct, OffStrings));

  P       = D + OffStruct;
  Strings = D + OffStrings;
  Depth   = 0;
  for ( ; ; ) {
    UINT32 Token = SecBe32 (P);
    P += 4;

    if (Token == 1) {          // FDT_BEGIN_NODE
      CONST CHAR8 *Name = (CONST CHAR8 *)P;
      UINTN       Len   = AsciiStrLen (Name) + 1;
      if (Depth <= 1) {
        DEBUG ((EFI_D_ERROR, "SEC: fdt node depth %d %a\n", Depth, Name));
      }
      P += (Len + 3) & ~3U;
      Depth++;
    } else if (Token == 2) {   // FDT_END_NODE
      Depth--;
    } else if (Token == 3) {   // FDT_PROP
      UINT32      Len  = SecBe32 (P);
      UINT32      NameOff = SecBe32 (P + 4);
      CONST UINT8 *Value = P + 8;
      CONST CHAR8 *PropName = (CONST CHAR8 *)(Strings + NameOff);

      if (AsciiStrCmp (PropName, "linux,initrd-start") == 0 || AsciiStrCmp (PropName, "linux,initrd-end") == 0) {
        UINT64 V64 = 0;
        UINT32 V32 = 0;
        if (Len == 8) {
          V64 = ((UINT64)SecBe32 (Value) << 32) | SecBe32 (Value + 4);
        } else if (Len == 4) {
          V32 = SecBe32 (Value);
        }
        DEBUG ((EFI_D_ERROR, "SEC: /chosen %a len %d = 0x%lx / 0x%x\n", PropName, Len, V64, V32));
      }

      P = Value + ((Len + 3) & ~3U);
    } else if (Token == 4) {   // FDT_NOP
      continue;
    } else {                   // FDT_END
      break;
    }
  }
}

UINT64  mSecEntryArgument = 0;

STATIC CONST EFI_GUID  mSecEntryArgumentHobGuid = {
  0xDAEE82E6, 0x8090, 0x4E72, { 0xBF, 0xB9, 0x78, 0xC1, 0x3C, 0xD4, 0xE3, 0x59 }
};

#ifndef MDEPKG_NDEBUG
STATIC
VOID
ClearFrameBuffer (VOID)
{
  EFI_MEMORY_REGION_DESCRIPTOR FrameBufferRegion;

  // Locate "Display Reserved" Memory Region
  LocateMemoryRegionByName ("Display Reserved", &FrameBufferRegion);
  LocateMemoryRegionByName ("Display_Reserved", &FrameBufferRegion);

  // Clear Memory Region
  if (FrameBufferRegion.Address != 0 && FrameBufferRegion.Length != 0) {
    ZeroMem ((VOID *)FrameBufferRegion.Address, FrameBufferRegion.Length);
  }
}

STATIC
VOID
PrintFirmwareVersion (VOID)
{
  // Clear Frame Buffer
  ClearFrameBuffer ();

  // Print UEFI Version Message
  DEBUG ((EFI_D_WARN, "\n"));
  DEBUG ((EFI_D_WARN, "Project Silicium for %a %a\n",            FixedPcdGetPtr (PcdSmbiosSystemManufacturer), FixedPcdGetPtr (PcdSmbiosSystemModel)));
  DEBUG ((EFI_D_WARN, "Firmware Version %s Build at %a on %a\n", PcdGetPtr (PcdFirmwareVersionString), __TIME__, __DATE__));
  DEBUG ((EFI_D_WARN, "\n"));
}
#endif

STATIC
EFI_STATUS
InitializeMemory (VOID)
{
  EFI_STATUS                    Status;
  EFI_MEMORY_REGION_DESCRIPTOR  UefiMemoryRegion;
  EFI_HOB_HANDOFF_INFO_TABLE   *HobList;

  // Locate "DXE Heap" Memory Region
  LocateMemoryRegionByName ("DXE Heap", &UefiMemoryRegion);
  LocateMemoryRegionByName ("DXE_Heap", &UefiMemoryRegion);

  // Save UEFI Memory Details
  UINTN UefiMemoryBase = UefiMemoryRegion.Address;
  UINTN UefiMemorySize = UefiMemoryRegion.Length;

  // Verify UEFI Memory Base
  if (UefiMemoryBase == 0 && UefiMemorySize == 0) {
    DEBUG ((EFI_D_ERROR, "Failed to Locate \"DXE Heap\" Memory Region!\n"));
    return EFI_NOT_FOUND;
  }

  // Initialize HOB List
  HobList = HobConstructor ((VOID *)UefiMemoryBase, UefiMemorySize, (VOID *)UefiMemoryBase, (VOID *)(UefiMemoryBase + UefiMemorySize));
  PrePeiSetHobList (HobList);

  // Initialize MMU & Memory HOBs
  Status = MemoryPeim (UefiMemoryBase, UefiMemorySize);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  // Build Stack HOB
  BuildStackHob (FixedPcdGet64 (PcdCPUCoresStackBase), FixedPcdGet32 (PcdCPUCorePrimaryStackSize));

  return EFI_SUCCESS;
}

STATIC
VOID
SecMain (VOID)
{
  EFI_STATUS Status;

  // Do Platform Specific Initialization
  PlatformInitialize ();

#ifndef MDEPKG_NDEBUG
  // Initialize Serial Port
  Status = SerialPortInitialize ();
  if (EFI_ERROR (Status)) {
    return;
  }

  // Print Firmware Version
  PrintFirmwareVersion ();

  // Initialize Debug Agent
  InitializeDebugAgent (DEBUG_AGENT_INIT_POSTMEM_SEC, NULL, NULL);
  SaveAndSetDebugTimerInterrupt (TRUE);
#endif

  // Initialize Memory
  Status = InitializeMemory ();
  if (EFI_ERROR (Status)) {
    return;
  }

  // Build CPU HOB
  BuildCpuHob (ArmGetPhysicalAddressBits (), PcdGet8 (PcdPrePiCpuIoSize));

  // Set the Boot Mode
  SetBootMode (BOOT_WITH_DEFAULT_SETTINGS);

  // Initialize Platform HOBs
  Status = PlatformPeim ();
  if (EFI_ERROR (Status)) {
    return;
  }

  //
  // Diagnostic: log the bootloader's x0 without dereferencing it. A v1 boot image
  // may hand us an address outside the regions the firmware maps, and reading it
  // faults inside UniXNURamDiskDxe. Publish 0 until the address is understood.
  //
  {
    UINT64  EntryArg = mSecEntryArgument;
    UINT64  HobValue = 0;

    DEBUG ((
      EFI_D_ERROR,
      "SEC: bootloader x0 0x%lx %a\n",
      EntryArg,
      ((EntryArg >= 0x80000000ULL) && (EntryArg < 0xBBB00000ULL)) ? "inside DDR bank 0"
      : (((EntryArg >= 0xC0000000ULL) && (EntryArg < 0x280000000ULL)) ? "inside DDR bank 1" : "outside DDR")
      ));

    if (((EntryArg >= 0x80000000ULL) && (EntryArg < 0xBBB00000ULL)) ||
        ((EntryArg >= 0xC0000000ULL) && (EntryArg < 0x280000000ULL)))
    {
      SecLogInitrdFromFdt (EntryArg);
    }

    BuildGuidDataHob (&mSecEntryArgumentHobGuid, &HobValue, sizeof (HobValue));
  }

  // Run Library Cconstructors
  ProcessLibraryConstructorList ();

  // Decompress all FVs
  Status = DecompressFirstFv ();
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Decompress FV! Status = %r\n", Status));
    return;
  }

  // Load DXE Core
  Status = LoadDxeCoreFromFv (NULL, 0);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Load DXE Core! Status = %r\n", Status));
  }
}

VOID
SecEntry (VOID)
{
  // Disable Data Cache
  ArmDisableDataCache ();

  // Invalidate Instruction Cache
  ArmInvalidateInstructionCache ();

  // Enable Instruction Cache
  ArmEnableInstructionCache ();

  // Invalidate Stack & UEFI FD D-Cache
  InvalidateDataCacheRange ((VOID *)FixedPcdGet64 (PcdCPUCoresStackBase), FixedPcdGet32 (PcdCPUCorePrimaryStackSize));
  InvalidateDataCacheRange ((VOID *)FixedPcdGet64 (PcdFdBaseAddress),     FixedPcdGet32 (PcdFdSize));

  // Verify Exception Vector Table
  ASSERT (((UINTN)SecVectorTable & ARM_VECTOR_TABLE_ALIGNMENT) == 0);

  // Enable new Exception Vector Table
  ArmWriteVBar ((UINTN)SecVectorTable);

  // Enter Main SEC Function
  SecMain ();
}

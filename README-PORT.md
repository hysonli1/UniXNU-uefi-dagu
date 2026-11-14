# uefi-dagu

Mu-Silicium firmware port for the Xiaomi Pad 5 Pro 12.4 (dagu, 22081281AC, SM8250-AC).

## Provenance

- Upstream: https://github.com/Project-Silicium/Mu-Silicium, commit fb4efb37b4ac289ce83ad94c7acb73defb87955c (shallow clone at that commit).
- Board package: Platforms/Xiaomi/daguPkg, derived from Platforms/Xiaomi/pipaPkg (pipa = Xiaomi Pad 6, also SM8250-AC, same KonaPkg).
- Changes against pipaPkg: package and GUID names (PLATFORM_GUID 988A6083-0CFE-471E-8425-C89E84601D8F), SMBIOS (Pad 5 Pro 12.4 / dagu / 22081281AC / dagu), frame buffer 1600x2560 (measured on the tablet), and every INF path under Binaries/dagu.
- Device config: Resources/Configs/dagu.toml, FD base 0x9FC00000 size 0x300000 (same layout as pipa; verified free in the tablet's stock device tree).
- Firmware device tree: Resources/DTBs/dagu.dtb is the tablet's own /sys/firmware/fdt, 939166 bytes, sha256 11debe3bfdbd6b3fde6ada8a70099736fd3795621a94eafdd225e2479b929784.

## Qualcomm binaries

Project-Silicium/Device-Binaries has no dagu directory. The QcomPkg DXE drivers used here are the SM8250 set published for pipa. The device repository's scripts/prepare-dagu-firmware.py copies Binaries/pipa to Binaries/dagu before the EDK II build, so the INF paths in Include/*.inc resolve. This is the known deviation of the port: replace it with dagu-extracted drivers when they exist.

## Memory map

Platforms/Xiaomi/daguPkg/Library/MemoryMapLib/MemoryMapLib.c is still pipa's table. Every DDR region was checked against the tablet's own reserved-memory nodes (device repository docs/STOCK-FDT-ANALYSIS.md): PIL reserved 0x86200000+0xC500000 ends at 0x92700000, exactly where dagu's last PIL region ends; Display Reserved 0x9C000000+0x2400000 covers cont_splash_region 0x9C000000+0x2300000 and dfps_data_region 0x9E300000+0x100000; UEFI FD, stack and info block at 0x9FC00000..0x9FFFF000 are free in dagu's tree.

## Build

From the UniXNU checkout:

    ./unixnu build firmware -D ../UniXNU-dagu --uefi ../uefi-dagu

Submodules are initialized by the firmware step from the device repository's [firmware] submodules list.

## BootShim image size

Upstream BootShim.S writes FD_SIZE into the ARM64 image header's image_size field. UniXNU's
bootimg step requires that field to describe the whole image, shim plus firmware volume, so this
tree writes (_Payload - _Head) + FD_SIZE instead. Without it bootimg stops with "the ARM64 image
header does not describe the shim plus the firmware volume".


## SEC entry-argument handoff (dagu fork change)

Upstream Mu-Silicium at fb4efb37 does not preserve the bootloader's x0 (device tree pointer),
and nothing in the tree produces the entry-argument HOB that UniXNURamDiskDxe and DarwinBoot
look for (GUID DAEE82E6-8090-4E72-BFB9-78C13CD4E359). Without it the payload volume is never
published, so the UniXNU menu has no entries.

This fork adds the handoff in Silicon/Silicium/SiliciumPkg/Sec:
- AArch64/ModuleEntryPoint.S stores the incoming x0 in mSecEntryArgument before the stack setup.
- Sec.c publishes mSecEntryArgument as the entry-argument HOB right after PlatformPeim().

The value is the device tree the Android bootloader passes, which carries
/chosen/linux,initrd-start and linux,initrd-end for the payload volume.

  INF MdeModulePkg/Core/Dxe/DxeMain.inf
  INF MdeModulePkg/Universal/PCD/Dxe/Pcd.inf
  INF ArmPkg/Drivers/CpuDxe/CpuDxe.inf
  INF MdeModulePkg/Core/RuntimeDxe/RuntimeDxe.inf
  INF MdeModulePkg/Universal/SecurityStubDxe/SecurityStubDxe.inf

  INF Binaries/dagu/QcomPkg/Drivers/TzDxe/ScmDxeLA.inf
  INF Binaries/dagu/QcomPkg/Drivers/TzDxe/TzDxeLA.inf

  INF MdeModulePkg/Universal/WatchdogTimerDxe/WatchdogTimer.inf
  INF MdeModulePkg/Universal/CapsuleRuntimeDxe/CapsuleRuntimeDxe.inf
  INF MdeModulePkg/Universal/ReportStatusCodeRouter/RuntimeDxe/ReportStatusCodeRouterRuntimeDxe.inf
  INF MdeModulePkg/Universal/StatusCodeHandler/RuntimeDxe/StatusCodeHandlerRuntimeDxe.inf
  INF MdeModulePkg/Universal/Variable/RuntimeDxe/VariableRuntimeDxe.inf
  INF EmbeddedPkg/EmbeddedMonotonicCounter/EmbeddedMonotonicCounter.inf
  INF EmbeddedPkg/SimpleTextInOutSerial/SimpleTextInOutSerial.inf
  INF MdeModulePkg/Universal/ResetSystemRuntimeDxe/ResetSystemRuntimeDxe.inf
  INF EmbeddedPkg/RealTimeClockRuntimeDxe/RealTimeClockRuntimeDxe.inf
  INF EmbeddedPkg/MetronomeDxe/MetronomeDxe.inf
  INF MdeModulePkg/Universal/PrintDxe/PrintDxe.inf
  INF MdeModulePkg/Universal/DevicePathDxe/DevicePathDxe.inf
  INF MdeModulePkg/Universal/Console/ConPlatformDxe/ConPlatformDxe.inf
  INF MdeModulePkg/Universal/Console/ConSplitterDxe/ConSplitterDxe.inf
  INF MdeModulePkg/Universal/Console/GraphicsConsoleDxe/GraphicsConsoleDxe.inf
  INF MdeModulePkg/Universal/HiiDatabaseDxe/HiiDatabaseDxe.inf

  INF Binaries/dagu/QcomPkg/Drivers/EnvDxe/EnvDxe.inf

  INF ArmPkg/Drivers/ArmGicDxe/ArmGicDxe.inf
  INF ArmPkg/Drivers/TimerDxe/TimerDxe.inf

  INF Binaries/dagu/QcomPkg/Drivers/ChipInfoDxe/ChipInfoDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/SmemDxe/SmemDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/ULogDxe/ULogDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/NpaDxe/NpaDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/CmdDbDxe/CmdDbDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/PwrUtilsDxe/PwrUtilsDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/RpmhDxe/RpmhDxe.inf
!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
	INF Binaries/dagu/QcomPkg/Drivers/CPRDxe/CPRDxe.inf
!endif
  INF Binaries/dagu/QcomPkg/Drivers/PdcDxe/PdcDxe.inf

  INF MdeModulePkg/Universal/Disk/DiskIoDxe/DiskIoDxe.inf
  INF MdeModulePkg/Universal/Disk/PartitionDxe/PartitionDxe.inf
  INF FatPkg/EnhancedFatDxe/Fat.inf
  INF MdeModulePkg/Universal/Disk/UnicodeCollation/EnglishDxe/EnglishDxe.inf

  INF Binaries/dagu/QcomPkg/Drivers/DALSYSDxe/DALSYSDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/ClockDxe/ClockDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/VcsDxe/VcsDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/HALIOMMUDxe/HALIOMMUDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/HWIODxe/HWIODxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/GpiDxe/GpiDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/I2CDxe/I2CDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/SPIDxe/SPIDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/SPMIDxe/SPMIDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/SdccDxe/SdccDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/UFSDxe/UFSDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/TLMMDxe/TLMMDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/FeatureEnablerDxe/FeatureEnablerDxe.inf

!if $(USE_CUSTOM_DISPLAY_DRIVER) == 1
	INF Binaries/dagu/QcomPkg/Drivers/DisplayDxe/DisplayDxe.inf
!else
	INF SiliciumPkg/Drivers/SimpleFbDxe/SimpleFbDxe.inf
!endif

  INF Binaries/dagu/QcomPkg/Drivers/PlatformInfoDxe/PlatformInfoDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/ButtonsDxe/ButtonsDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/PmicDxe/PmicDxeLa.inf
  INF Binaries/dagu/QcomPkg/Drivers/ChargerExDxe/ChargerExDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/QcomChargerDxe/QcomChargerDxeLA.inf
  INF Binaries/dagu/QcomPkg/Drivers/UsbPwrCtrlDxe/UsbPwrCtrlDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/AdcDxe/AdcDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/TsensDxe/TsensDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/LimitsDxe/LimitsDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/DDRInfoDxe/DDRInfoDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/UsbfnDwc3Dxe/UsbfnDwc3Dxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/XhciPciEmulationDxe/XhciPciEmulationDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/XhciDxe/XhciDxe.inf

  INF MdeModulePkg/Bus/Usb/UsbBusDxe/UsbBusDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbKbDxe/UsbKbDxe.inf
  INF MdeModulePkg/Bus/Usb/UsbMassStorageDxe/UsbMassStorageDxe.inf

  INF Binaries/dagu/QcomPkg/Drivers/UsbMsdDxe/UsbMsdDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/UsbDeviceDxe/UsbDeviceDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/UsbConfigDxe/UsbConfigDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/UsbInitDxe/UsbInitDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/HashDxe/HashDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/CipherDxe/CipherDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/MacDxe/MacDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/RNGDxe/RngDxe.inf

  # UniXNU: payload volume, firmware registrar, boot menu and XNU loader
  INF DaguPkg/Driver/DaguLogDxe/DaguLogDxe.inf
  INF DaguPkg/Driver/DaguSmmuProbeDxe/DaguSmmuProbeDxe.inf
  INF UniXNUPkg/Driver/UniXNURamDiskDxe/UniXNURamDiskDxe.inf
  INF UniXNUPkg/Driver/UniXNUDxe/UniXNUDxe.inf
  INF UniXNUPkg/Application/UniXNU/UniXNU.inf
  INF DarwinBootPkg/Driver/DarwinBoot.inf

  INF MdeModulePkg/Universal/BdsDxe/BdsDxe.inf

  INF Binaries/dagu/QcomPkg/Drivers/PILDxe/PILDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/PILProxyDxe/PILProxyDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/SPSSDxe/SPSSDxe.inf
  INF Binaries/dagu/QcomPkg/Drivers/ShmBridgeDxe/ShmBridgeDxeLA.inf

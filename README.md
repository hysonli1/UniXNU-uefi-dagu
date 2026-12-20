<div align="center">

# UniXNU-uefi-dagu

**小米平板 5 Pro 12.4（`dagu` / Qualcomm SM8250-AC）专用的 Mu-Silicium UEFI 引导固件**

![Device](https://img.shields.io/badge/Device-Xiaomi%20Pad%205%20Pro%2012.4%20(dagu)-orange?style=flat-square)
![SoC](https://img.shields.io/badge/SoC-SM8250--AC%20(Kona)-blue?style=flat-square)
![Base](https://img.shields.io/badge/Base-Project%20Silicium%20Mu--Silicium-lightgrey?style=flat-square)
![Target](https://img.shields.io/badge/Target-UniXNU%20%7C%20DarwinBoot-black?style=flat-square)
![Updated](https://img.shields.io/badge/Updated-2026--12--21-brightgreen?style=flat-square)

配合 [UniXNU](https://github.com/UniXNU/UniXNU) 与设备仓 [hysonli1/UniXNU-dagu](https://github.com/hysonli1/UniXNU-dagu) 使用，为裸机引导原生 iPadOS 17.7.11 提供 UEFI / `DarwinBoot` 运行环境。

</div>

---

## 📱 目标硬件与基线

| 项目 | 规格 / 说明 |
|---|---|
| **设备型号** | 小米平板 5 Pro 12.4（`dagu`，`22081281AC`） |
| **SoC 平台** | Qualcomm SM8250-AC（`KonaPkg`） |
| **帧缓冲分辨率** | `1600 × 2560`（原生竖屏物理扫描，`0x9C000000`） |
| **UEFI FD 布局** | Base `0x9FC00000`，Size `0x300000`（`Resources/Configs/dagu.toml`，与本机 stock FDT 保留区对齐） |
| **固件设备树** | `Resources/DTBs/dagu.dtb`（本机 `/sys/firmware/fdt`，`939,166 B`，SHA-256 `11debe3b…`） |
| **板级包路径** | `Platforms/Xiaomi/daguPkg`（基于 `pipaPkg` 移植，GUID `988A6083-0CFE-471E-8425-C89E84601D8F`） |
| **上游基线** | [Project-Silicium/Mu-Silicium](https://github.com/Project-Silicium/Mu-Silicium) `@ fb4efb37` |

---

## 🔧 相对上游 Mu-Silicium 的核心适配

1. **`daguPkg` 板级包与内存表对齐**（`Platforms/Xiaomi/daguPkg/`）
   - 适配 `dagu` SMBIOS（`Pad 5 Pro 12.4` / `22081281AC`）、`1600×2560` GOP 帧缓冲与设备专属 DTB（`Resources/DTBs/dagu.dtb`）。
   - `MemoryMapLib` 依据本机 stock FDT 精确对齐 DDR 保留区（PIL `0x86200000+0xC500000`、`cont_splash` / `dfps` `0x9C000000+0x2400000`、UEFI FD/栈 `0x9FC00000..0x9FFFF000`）。
2. **SEC 入口参数 `x0` 透传（供 `UniXNURamDiskDxe` / `DarwinBoot` 发现 Payload）**
   - 在 `Silicon/Silicium/SiliciumPkg/Sec`（`AArch64/ModuleEntryPoint.S` + `Sec.c`）保存 Android ABL 传入的设备树指针 `x0`（含 `/chosen/linux,initrd-start` 与 `linux,initrd-end`），并在 `PlatformPeim()` 后发布为 Entry-Argument HOB（GUID `DAEE82E6-8090-4E72-BFB9-78C13CD4E359`），使 `DarwinBoot` 能够挂载并引导 `boot.img` 内的 Payload 卷。
3. **`BootShim` ARM64 镜像头尺寸修正**
   - `BootShim.S` 将 ARM64 Image Header 的 `image_size` 写入为 `(_Payload - _Head) + FD_SIZE`（包含 BootShim 本体与 Firmware Volume），满足 UniXNU `bootimg` 打包校验。
4. **Bring-up 诊断与日志持久化**
   - 集成 `DaguLogDxe`（`Platforms/Xiaomi/daguPkg/Driver/DaguLogDxe`）与 `AdvancedLogDxe` / QR 导出插件，可在启动阶段将内存日志定期落盘至可写 FAT 分区（`DAGU.LOG`），便于离线排障。
5. **高通 DXE 二进制预处理**
   - 上游 `Project-Silicium/Device-Binaries` 暂无独立 `dagu` 目录；构建前由设备仓脚本 `scripts/dagu/prepare-dagu-firmware.py` 自动从同平台 `Binaries/pipa` 准备 `Binaries/dagu`（已加入 `.gitignore`，不污染本仓）。

---

## 🗂️ 关键目录结构

```text
UniXNU-uefi-dagu/
├── BootShim/                          # ARM64 Linux Image 头垫片（修正总 image_size）
├── Platforms/Xiaomi/daguPkg/          # dagu 板级包（dagu.dsc / dagu.fdf / dagu.dec）
│   ├── Driver/DaguLogDxe/             # UEFI 启动日志周期落盘驱动
│   ├── Include/                       # APRIORI / DXE / RAW 固件卷清单
│   └── Library/                       # MemoryMapLib / ConfigurationMapLib
├── Resources/
│   ├── Configs/dagu.toml              # FD 基址与设备构建配置
│   └── DTBs/dagu.dtb                  # 本机 stock FDT
├── Silicon/Silicium/SiliciumPkg/Sec/  # SEC 阶段 x0 设备树指针捕获与 HOB 发布
├── Binaries/                          # submodule: Project-Silicium/Device-Binaries
├── Silicium-ACPI/                     # submodule: Project-Silicium/Silicium-ACPI
└── Common/{Mu,Mu_OEM_Sample}/         # submodule: Microsoft Project Mu
```

---

## 🛠️ 构建方式

本仓库作为 UniXNU 构建流程中的 `--uefi` 输入仓使用，无需手动单独拉起 EDK II：

```bash
# 推荐目录布局：
#   work/
#   ├── UniXNU/            # 官方框架仓（保持零修改）
#   ├── UniXNU-dagu/       # 设备仓 (https://github.com/hysonli1/UniXNU-dagu)
#   └── uefi-dagu/         # 本仓   (https://github.com/hysonli1/UniXNU-uefi-dagu)

cd UniXNU
./unixnu build firmware -D ../UniXNU-dagu --uefi ../uefi-dagu
```

- 构建步骤会自动根据 `UniXNU-dagu/board.toml` 初始化所需 submodules，并执行 `scripts/dagu/prepare-dagu-firmware.py` 准备 `Binaries/dagu`。
- 产物路径：`Build/daguPkg/<TARGET>_CLANGPDB/FV/SILICIUM_UEFI.fd`，随后由 `UniXNU-dagu` 打包进可 `fastboot boot` 的 `boot.img`。

---

## 🔗 相关仓库

- **设备驱动与配置仓**：[hysonli1/UniXNU-dagu](https://github.com/hysonli1/UniXNU-dagu)
- **官方框架**：[UniXNU/UniXNU](https://github.com/UniXNU/UniXNU) ｜ 官方文档：<https://unixnu.com>
- **上游 UEFI 固件**：[Project-Silicium/Mu-Silicium](https://github.com/Project-Silicium/Mu-Silicium)

---

## 🙏 致谢与协议

- 致谢 [Project Silicium](https://github.com/Project-Silicium/)、[Microsoft Project Mu](https://microsoft.github.io/mu/)、[WOA-Project](https://github.com/WOA-Project/) 与 [Project Aloha](https://github.com/Project-Aloha/) 提供的基础 UEFI 平台与 SM8250 支持。
- 除 `GPLDrivers` / `GPLApplications` / `GPLLibrary` 目录下的组件采用 `GPLv2` 或更新版本外，其余代码均遵循 [`BSD-2-Clause`](LICENSE) 协议。

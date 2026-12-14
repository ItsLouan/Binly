<p align="center">
  <img src="./assets/app.svg" alt="Binly" width="96" height="96" />
</p>

<h1 align="center">Binly</h1>

<p align="center">
  <strong>基于 C++20 编写的极简原生 Windows 10 &amp; 11 系统托盘回收站管理器</strong><br />
  零依赖 Win32 API · 事件驱动外壳通知 · Per-Monitor V2 DPI · 深浅色主题自适应 · 仅 ~175 KB
</p>

<p align="center">
  <a href="./README.md"><strong>English</strong></a> ·
  <a href="./README.ru.md"><strong>Русский</strong></a> ·
  <strong>中文</strong>
</p>

<p align="center">
  <a href="#核心特性"><strong>核心特性</strong></a> ·
  <a href="#快速开始"><strong>快速开始</strong></a> ·
  <a href="#项目结构"><strong>项目结构</strong></a> ·
  <a href="./CHANGELOG.md"><strong>更新日志</strong></a> ·
  <a href="./LICENSE"><strong>许可证</strong></a>
</p>

<p align="center">
  <img alt="Language" src="https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square" />
  <img alt="Platform" src="https://img.shields.io/badge/Windows-10%20%7C%2011%20x64-0078D6?style=flat-square" />
  <img alt="Dependencies" src="https://img.shields.io/badge/runtime-Zero%20Deps%20(175%20KB)-1b8a5a?style=flat-square" />
  <img alt="Docs" src="https://img.shields.io/badge/docs-EN%20%7C%20RU%20%7C%20CN-8b7ae8?style=flat-square" />
  <img alt="Build" src="https://img.shields.io/badge/MSVC-%2FW4%20%2FWX%20%2Fguard%3Acf-6d5bd0?style=flat-square" />
  <img alt="License" src="https://img.shields.io/badge/license-MIT-5a5d59?style=flat-square" />
</p>

---

**Binly**（原名 *Louan Bin*）是一款专为 **Windows 10 & 11 (x64)** 打造的超轻量级系统托盘工具，完全使用原生 **C++20 / Win32 API** 开发。无需 Visual C++ 运行库，无需 .NET 运行时，也无需后台轮询——通过 `SHChangeNotifyRegister` 实时响应回收站状态变化。

---

## 核心特性

- **事件驱动回收站监控** — 通过 `SHChangeNotifyRegister` (`SHCNRF_NewDelivery`) 订阅 `FOLDERID_RecycleBinFolder`，辅以 60 秒兜底同步及资源管理器重启自动恢复 (`TaskbarCreated`)。
- **主题自适应与 Per-Monitor V2 DPI** — 根据系统设置自动切换深色、浅色及高对比度托盘图标 (`SystemUsesLightTheme`、`SPI_GETHIGHCONTRAST`)，并按屏幕 DPI 精确缩放 (`GetDpiForWindow`)。
- **原生 Windows 资源管理器交互**：
  - **左键点击：** 直接在资源管理器中打开 `shell:RecycleBinFolder`。
  - **右键点击：** 原生上下文菜单，包含 *打开回收站*、*清空回收站*（保留系统原生确认与进度对话框，空回收站时自动禁用）、*开机自启* (`HKCU\...\Run\Binly`) 及 *隐藏托盘图标*。
- **多语言与精确提示** — 自动跟随 Windows 界面语言（支持俄语与英语），悬停提示精确显示项目数量与体积（MB）。
- **加固且极小的单文件** — 静态链接 (`/MT`)，开启 `/W4 /WX`、Control Flow Guard (`/guard:cf`)、ASLR (`/DYNAMICBASE /HIGHENTROPYVA`)、DEP (`/NXCOMPAT`) 与可重现构建 (`/Brepro`)，单可执行文件仅 **~175 KB**。

---

## 项目结构

```text
Binly/
├── src/
│   ├── Binly.cpp        # 单文件 Win32 托盘引擎、外壳通知与菜单逻辑
│   ├── Binly.manifest   # PerMonitorV2 DPI 感知与 Common Controls v6
│   ├── Binly.rc         # 内嵌应用图标及深浅色空/满回收站图标
│   └── resource.h       # 资源标识符
├── assets/              # 矢量源文件 (.svg) 与多尺寸 .ico 图标
├── build-release.cmd    # 零配置 MSVC x64 加固发布构建脚本
├── install.ps1          # 当前用户安装脚本（开始菜单、已安装应用、开机自启）
├── uninstall.ps1        # 干净卸载脚本
└── .github/             # CI 构建工作流、Issue 与 PR 模板
```

---

## 快速开始

### 1. 从源码构建

需要安装包含 **MSVC x64** 与 **Windows SDK** 的 **Visual Studio 2022**（或 Build Tools）：

```cmd
build-release.cmd
```

输出文件：`build\Release\Binly.exe`。

### 2. 当前用户安装

无需管理员权限，安装至 `%LOCALAPPDATA%\Programs\Binly\Binly.exe`，并自动注册开始菜单快捷方式、`App Paths`、Windows **已安装的应用**及开机自启：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\install.ps1
```

从系统中完全卸载：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\uninstall.ps1
```

---

## 贡献与安全

- 欢迎提交 Issue 与 PR — 请参阅 [CONTRIBUTING.md](./CONTRIBUTING.md)。
- 安全问题反馈请参阅 [SECURITY.md](./SECURITY.md)。

## 许可证

基于 [MIT 许可证](./LICENSE) 开源。

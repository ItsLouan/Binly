<p align="center">
  <img src="./assets/app.svg" alt="Binly" width="96" height="96" />
</p>

<h1 align="center">Binly</h1>

<p align="center">
  <strong>Minimal native Windows 10 &amp; 11 Recycle Bin tray manager in C++20</strong><br />
  Zero-dependency Win32 API · Event-driven shell notifications · Per-Monitor V2 DPI · Dark/Light theme aware · ~175 KB
</p>

<p align="center">
  <a href="#english"><strong>English</strong></a> ·
  <a href="#russian"><strong>Русский</strong></a> ·
  <a href="#chinese"><strong>中文</strong></a>
</p>

<p align="center">
  <a href="#key-capabilities"><strong>Capabilities</strong></a> ·
  <a href="#quick-start"><strong>Quick Start</strong></a> ·
  <a href="#project-structure"><strong>Structure</strong></a> ·
  <a href="./CHANGELOG.md"><strong>Changelog</strong></a> ·
  <a href="./LICENSE"><strong>License</strong></a>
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

<a id="english"></a>

**Binly** (formerly *Louan Bin*) is an ultra-lightweight, standalone system tray utility for **Windows 10 & 11 (x64)** written in pure **C++20 / Win32 API**. It requires no Visual C++ Redistributable, no .NET runtime, and no background polling loops — reacting to Recycle Bin changes instantaneously via `SHChangeNotifyRegister`.

## Key Capabilities

- **Event-driven Recycle Bin tracking** — Subscribes to `FOLDERID_RecycleBinFolder` via `SHChangeNotifyRegister` (`SHCNRF_NewDelivery`), with a 60-second fallback sync and Explorer restart recovery (`TaskbarCreated`).
- **Adaptive theme & Per-Monitor V2 DPI** — Automatically switches between dark/light/high-contrast tray icons (`SystemUsesLightTheme`, `SPI_GETHIGHCONTRAST`) and crisp DPI-scaled icons (`GetDpiForWindow`).
- **Native Windows Explorer UX**:
  - **Left-click:** Opens `shell:RecycleBinFolder` directly in Explorer.
  - **Right-click:** Native context menu with *Open Recycle Bin*, *Empty Recycle Bin* (preserves Explorer's native confirmation & progress dialogs, disabled when empty), *Start with Windows* (`HKCU\...\Run\Binly`), and *Hide tray icon*.
- **Localized UI & tooltips** — Automatically adapts to Windows UI language (Russian and English) with proper pluralization (`1 объект / 2 объекта / 5 объектов`) and rounded MiB size formatting.
- **Hardened & tiny binary** — Compiled statically (`/MT`) with `/W4 /WX`, Control Flow Guard (`/guard:cf`), ASLR (`/DYNAMICBASE /HIGHENTROPYVA`), DEP (`/NXCOMPAT`), and reproducible builds (`/Brepro`) — **~175 KB** single `.exe`.

## Project Structure

```text
Binly/
├── src/
│   ├── Binly.cpp        # Single-file Win32 tray engine, shell notifications & menu
│   ├── Binly.manifest   # PerMonitorV2 DPI awareness & Common Controls v6
│   ├── Binly.rc         # Embedded app & theme-aware empty/full tray icons
│   └── resource.h       # Resource identifiers
├── assets/              # Vector sources (.svg) and multi-size .ico assets
├── build-release.cmd    # Zero-config MSVC x64 hardened release build script
├── install.ps1          # Per-user Windows installation (Start Menu, Apps & Features, Run)
├── uninstall.ps1        # Clean uninstaller
└── .github/             # CI build workflow, issue templates & PR template
```

## Quick Start

### 1. Build from Source

Requires **Visual Studio 2022** (or Build Tools) with **MSVC x64** and **Windows SDK**:

```cmd
build-release.cmd
```

Output binary: `build\Release\Binly.exe`.

### 2. Per-User Windows Installation

Installs cleanly into `%LOCALAPPDATA%\Programs\Binly\Binly.exe` with no Administrator privileges required, registers Start Menu shortcut, `App Paths`, Windows **Installed Apps**, and autostart:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\install.ps1
```

To remove completely from Windows:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\uninstall.ps1
```

---

<a id="russian"></a>
<details>
<summary><strong>🇷🇺 Русская версия (нажмите, чтобы раскрыть)</strong></summary>

<br />

**Binly** (ранее *Louan Bin*) — сверхлёгкая автономная утилита для области уведомлений **Windows 10 и 11 (x64)**, написанная на чистом **C++20 / Win32 API**. Не требует Visual C++ Redistributable, .NET и фонового опроса — мгновенно реагирует на изменения корзины через `SHChangeNotifyRegister`.

### Ключевые возможности

- **Событийное отслеживание корзины** — подписка на `FOLDERID_RecycleBinFolder` через `SHChangeNotifyRegister` (`SHCNRF_NewDelivery`), резервная синхронизация раз в 60 секунд и восстановление значка при перезапуске Проводника (`TaskbarCreated`).
- **Адаптивная тема и Per-Monitor V2 DPI** — автоматическое переключение между тёмными, светлыми и высококонтрастными иконками (`SystemUsesLightTheme`, `SPI_GETHIGHCONTRAST`) и чёткое масштабирование под любой DPI (`GetDpiForWindow`).
- **Нативное поведение Проводника Windows**:
  - **Левый клик:** открывает `shell:RecycleBinFolder` в Проводнике.
  - **Правый клик:** нативное меню с пунктами *Открыть корзину*, *Очистить корзину* (со стандартным окном подтверждения и прогрессом Windows, неактивно для пустой корзины), *Запускать вместе с Windows* (`HKCU\...\Run\Binly`) и *Отключить значок*.
- **Локализация интерфейса и подсказок** — автоматический выбор русского или английского языка из настроек Windows с корректным склонением (`1 объект / 2 объекта / 5 объектов`) и отображением размера в МБ.
- **Защищённый и компактный бинарник** — статическая линковка (`/MT`) с флагами `/W4 /WX`, Control Flow Guard (`/guard:cf`), ASLR (`/DYNAMICBASE /HIGHENTROPYVA`), DEP (`/NXCOMPAT`) и воспроизводимой сборкой (`/Brepro`) — один `.exe` размером **~175 КБ**.

### Быстрый старт

**Сборка из исходников** (требуется Visual Studio 2022 / Build Tools с MSVC x64 и Windows SDK):

```cmd
build-release.cmd
```

**Установка для текущего пользователя** (в `%LOCALAPPDATA%\Programs\Binly\Binly.exe` без прав администратора):

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\install.ps1
```

**Удаление из системы:**

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\uninstall.ps1
```

</details>

---

<a id="chinese"></a>
<details>
<summary><strong>🇨🇳 中文版本（点击展开）</strong></summary>

<br />

**Binly**（原名 *Louan Bin*）是一款专为 **Windows 10 & 11 (x64)** 打造的超轻量级系统托盘工具，完全使用原生 **C++20 / Win32 API** 开发。无需 Visual C++ 运行库，无需 .NET 运行时，也无需后台轮询——通过 `SHChangeNotifyRegister` 实时响应回收站状态变化。

### 核心特性

- **事件驱动回收站监控** — 通过 `SHChangeNotifyRegister` (`SHCNRF_NewDelivery`) 订阅 `FOLDERID_RecycleBinFolder`，辅以 60 秒兜底同步及资源管理器重启自动恢复 (`TaskbarCreated`)。
- **主题自适应与 Per-Monitor V2 DPI** — 根据系统设置自动切换深色、浅色及高对比度托盘图标 (`SystemUsesLightTheme`、`SPI_GETHIGHCONTRAST`)，并按屏幕 DPI 精确缩放 (`GetDpiForWindow`)。
- **原生 Windows 资源管理器交互**：
  - **左键点击：** 直接在资源管理器中打开 `shell:RecycleBinFolder`。
  - **右键点击：** 原生上下文菜单，包含 *打开回收站*、*清空回收站*（保留系统原生确认与进度对话框，空回收站时自动禁用）、*开机自启* (`HKCU\...\Run\Binly`) 及 *隐藏托盘图标*。
- **多语言与精确提示** — 自动跟随 Windows 界面语言（支持俄语与英语），悬停提示精确显示项目数量与体积（MB）。
- **加固且极小的单文件** — 静态链接 (`/MT`)，开启 `/W4 /WX`、Control Flow Guard (`/guard:cf`)、ASLR (`/DYNAMICBASE /HIGHENTROPYVA`)、DEP (`/NXCOMPAT`) 与可重现构建 (`/Brepro`)，单可执行文件仅 **~175 KB**。

### 快速开始

**从源码构建**（需要包含 MSVC x64 与 Windows SDK 的 Visual Studio 2022 / Build Tools）：

```cmd
build-release.cmd
```

**当前用户安装**（安装至 `%LOCALAPPDATA%\Programs\Binly\Binly.exe`，无需管理员权限）：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\install.ps1
```

**完全卸载：**

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\uninstall.ps1
```

</details>

---

## Contributing & Security

- Contributions are welcome — see [CONTRIBUTING.md](./CONTRIBUTING.md).
- For security issues, see [SECURITY.md](./SECURITY.md).

## License

Licensed under the [MIT License](./LICENSE).

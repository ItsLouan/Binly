<p align="center">
  <img src="./assets/app.svg" alt="Binly" width="96" height="96" />
</p>

<h1 align="center">Binly</h1>

<p align="center">
  <strong>Minimal native Windows 10 &amp; 11 Recycle Bin tray manager in C++20</strong><br />
  Zero-dependency Win32 API · Event-driven shell notifications · Per-Monitor V2 DPI · Dark/Light theme aware · ~175 KB
</p>

<p align="center">
  <strong>English</strong> ·
  <a href="./README.ru.md"><strong>Русский</strong></a> ·
  <a href="./README.zh-CN.md"><strong>中文</strong></a>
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

**Binly** (formerly *Louan Bin*) is an ultra-lightweight, standalone system tray utility for **Windows 10 & 11 (x64)** written in pure **C++20 / Win32 API**. It requires no Visual C++ Redistributable, no .NET runtime, and no background polling loops — reacting to Recycle Bin changes instantaneously via `SHChangeNotifyRegister`.

---

## Key Capabilities

- **Event-driven Recycle Bin tracking** — Subscribes to `FOLDERID_RecycleBinFolder` via `SHChangeNotifyRegister` (`SHCNRF_NewDelivery`), with a 60-second fallback sync and Explorer restart recovery (`TaskbarCreated`).
- **Adaptive theme & Per-Monitor V2 DPI** — Automatically switches between dark/light/high-contrast tray icons (`SystemUsesLightTheme`, `SPI_GETHIGHCONTRAST`) and crisp DPI-scaled icons (`GetDpiForWindow`).
- **Native Windows Explorer UX**:
  - **Left-click:** Opens `shell:RecycleBinFolder` directly in Explorer.
  - **Right-click:** Native context menu with *Open Recycle Bin*, *Empty Recycle Bin* (preserves Explorer's native confirmation & progress dialogs, disabled when empty), *Start with Windows* (`HKCU\...\Run\Binly`), and *Hide tray icon*.
- **Localized UI & tooltips** — Automatically adapts to Windows UI language (Russian and English) with proper pluralization (`1 объект / 2 объекта / 5 объектов`) and rounded MiB size formatting.
- **Hardened & tiny binary** — Compiled statically (`/MT`) with `/W4 /WX`, Control Flow Guard (`/guard:cf`), ASLR (`/DYNAMICBASE /HIGHENTROPYVA`), DEP (`/NXCOMPAT`), and reproducible builds (`/Brepro`) — **~175 KB** single `.exe`.

---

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

---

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

## Contributing & Security

- Contributions are welcome — see [CONTRIBUTING.md](./CONTRIBUTING.md).
- For security issues, see [SECURITY.md](./SECURITY.md).

## License

Licensed under the [MIT License](./LICENSE).

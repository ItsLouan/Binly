# Changelog

All notable changes to **Binly** are documented in this file.

## [1.0.0] - 2026-12-14

### Added
- Native C++20 Win32 tray utility for Windows 10 & 11 (x64) with zero runtime dependencies (~175 KB).
- Event-driven Recycle Bin monitoring via `SHChangeNotifyRegister` + `TaskbarCreated` recovery.
- Theme-aware (dark, light, high contrast) and Per-Monitor V2 DPI-scaled tray icons.
- Russian and English UI localization with proper pluralization.
- Per-user `install.ps1` / `uninstall.ps1` scripts and GitHub Actions CI workflow.

# Contributing to Binly

Thank you for your interest in **Binly**!

## Guidelines

1. Keep the project **zero-dependency** (pure Win32 API + C++20 STL, static CRT `/MT`).
2. Maintain zero compiler/linker warnings under `/W4 /WX` and `/permissive-`.
3. Do not introduce background polling loops where event-driven Win32/Shell notifications work.
4. Test both dark and light Windows taskbar themes before opening a PR.

## Local Build

```cmd
build-release.cmd
```

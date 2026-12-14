<p align="center">
  <img src="./assets/app.svg" alt="Binly" width="96" height="96" />
</p>

<h1 align="center">Binly</h1>

<p align="center">
  <strong>Минималистичный нативный менеджер корзины для трея Windows 10 и 11 на C++20</strong><br />
  Чистый Win32 API без зависимостей · Событийные уведомления оболочки · Per-Monitor V2 DPI · Тёмная и светлая тема · ~175 КБ
</p>

<p align="center">
  <a href="./README.md"><strong>English</strong></a> ·
  <strong>Русский</strong> ·
  <a href="./README.zh-CN.md"><strong>中文</strong></a>
</p>

<p align="center">
  <a href="#ключевые-возможности"><strong>Возможности</strong></a> ·
  <a href="#быстрый-старт"><strong>Быстрый старт</strong></a> ·
  <a href="#структура-проекта"><strong>Структура</strong></a> ·
  <a href="./CHANGELOG.md"><strong>История изменений</strong></a> ·
  <a href="./LICENSE"><strong>Лицензия</strong></a>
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

**Binly** (ранее *Louan Bin*) — сверхлёгкая автономная утилита для области уведомлений **Windows 10 и 11 (x64)**, написанная на чистом **C++20 / Win32 API**. Не требует Visual C++ Redistributable, .NET и фонового опроса — мгновенно реагирует на изменения корзины через `SHChangeNotifyRegister`.

---

## Ключевые возможности

- **Событийное отслеживание корзины** — подписка на `FOLDERID_RecycleBinFolder` через `SHChangeNotifyRegister` (`SHCNRF_NewDelivery`), резервная синхронизация раз в 60 секунд и восстановление значка при перезапуске Проводника (`TaskbarCreated`).
- **Адаптивная тема и Per-Monitor V2 DPI** — автоматическое переключение между тёмными, светлыми и высококонтрастными иконками (`SystemUsesLightTheme`, `SPI_GETHIGHCONTRAST`) и чёткое масштабирование под любой DPI (`GetDpiForWindow`).
- **Нативное поведение Проводника Windows**:
  - **Левый клик:** открывает `shell:RecycleBinFolder` в Проводнике.
  - **Правый клик:** нативное меню с пунктами *Открыть корзину*, *Очистить корзину* (со стандартным окном подтверждения и прогрессом Windows, неактивно для пустой корзины), *Запускать вместе с Windows* (`HKCU\...\Run\Binly`) и *Отключить значок*.
- **Локализация интерфейса и подсказок** — автоматический выбор русского или английского языка из настроек Windows с корректным склонением (`1 объект / 2 объекта / 5 объектов`) и отображением размера в МБ.
- **Защищённый и компактный бинарник** — статическая линковка (`/MT`) с флагами `/W4 /WX`, Control Flow Guard (`/guard:cf`), ASLR (`/DYNAMICBASE /HIGHENTROPYVA`), DEP (`/NXCOMPAT`) и воспроизводимой сборкой (`/Brepro`) — один `.exe` размером **~175 КБ**.

---

## Структура проекта

```text
Binly/
├── src/
│   ├── Binly.cpp        # Единый Win32-модуль трея, уведомлений оболочки и меню
│   ├── Binly.manifest   # PerMonitorV2 DPI и Common Controls v6
│   ├── Binly.rc         # Встроенные иконки приложения и пустой/полной корзины
│   └── resource.h       # Идентификаторы ресурсов
├── assets/              # Векторные исходники (.svg) и мультиразмерные .ico
├── build-release.cmd    # Скрипт релизной сборки MSVC x64 без лишних настроек
├── install.ps1          # Установка для текущего пользователя (Пуск, Установленные приложения, Run)
├── uninstall.ps1        # Чистое удаление из системы
└── .github/             # CI workflow, шаблоны Issue и PR
```

---

## Быстрый старт

### 1. Сборка из исходников

Требуется **Visual Studio 2022** (или Build Tools) с компонентами **MSVC x64** и **Windows SDK**:

```cmd
build-release.cmd
```

Готовый файл: `build\Release\Binly.exe`.

### 2. Установка для текущего пользователя

Устанавливается в `%LOCALAPPDATA%\Programs\Binly\Binly.exe` без прав администратора, создаёт ярлык в Меню «Пуск», регистрируется в `App Paths`, **Установленных приложениях** Windows и автозапуске:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\install.ps1
```

Полное удаление из системы:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\uninstall.ps1
```

---

## Участие и безопасность

- Предложения и PR приветствуются — см. [CONTRIBUTING.md](./CONTRIBUTING.md).
- По вопросам безопасности см. [SECURITY.md](./SECURITY.md).

## Лицензия

Распространяется под лицензией [MIT](./LICENSE).

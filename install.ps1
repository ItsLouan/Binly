# Установка Binly в штатные пользовательские каталоги Windows 10/11 (per-user, без прав администратора)
[CmdletBinding()]
param(
    [switch]$SkipStartup,
    [switch]$NoLaunch
)

$ErrorActionPreference = 'Stop'

$sourceDir = Split-Path -Parent $PSCommandPath
$sourceExe = Join-Path $sourceDir 'build\Release\Binly.exe'
if (-not (Test-Path -LiteralPath $sourceExe)) {
    throw "Не найден собранный файл $sourceExe. Сначала выполните build-release.cmd."
}

$installDir = Join-Path $env:LOCALAPPDATA 'Programs\Binly'
$installedExe = Join-Path $installDir 'Binly.exe'
$startMenuDir = Join-Path $env:APPDATA 'Microsoft\Windows\Start Menu\Programs'
$startMenuLnk = Join-Path $startMenuDir 'Binly.lnk'

$runKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Run'
$appPathsKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\App Paths\Binly.exe'
$uninstallKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\Binly'

# 1. Корректно завершаем работающие экземпляры Binly и legacy LouanBin
foreach ($procName in @('Binly', 'LouanBin')) {
    Get-Process -Name $procName -ErrorAction SilentlyContinue | Stop-Process -Force
}
Start-Sleep -Milliseconds 300

# 2. Копируем файлы в %LOCALAPPDATA%\Programs\Binly
New-Item -ItemType Directory -Path $installDir -Force | Out-Null
Copy-Item -LiteralPath $sourceExe -Destination $installedExe -Force
foreach ($extra in @('LICENSE', 'uninstall.ps1')) {
    $src = Join-Path $sourceDir $extra
    if (Test-Path -LiteralPath $src) {
        Copy-Item -LiteralPath $src -Destination (Join-Path $installDir $extra) -Force
    }
}

# 3. Ярлык в Меню «Пуск»
New-Item -ItemType Directory -Path $startMenuDir -Force | Out-Null
$shell = New-Object -ComObject WScript.Shell
$shortcut = $shell.CreateShortcut($startMenuLnk)
$shortcut.TargetPath = $installedExe
$shortcut.WorkingDirectory = $installDir
$shortcut.IconLocation = "$installedExe,0"
$shortcut.Description = 'Binly — управление системной корзиной из области уведомлений'
$shortcut.Save()

# 4. Регистрация в App Paths и Uninstall (Параметры -> Установленные приложения)
New-Item -Path $appPathsKey -Force | Out-Null
Set-ItemProperty -Path $appPathsKey -Name '(Default)' -Value $installedExe
Set-ItemProperty -Path $appPathsKey -Name 'Path' -Value $installDir

$exeSizeKB = [int][Math]::Ceiling((Get-Item -LiteralPath $installedExe).Length / 1KB)
New-Item -Path $uninstallKey -Force | Out-Null
Set-ItemProperty -Path $uninstallKey -Name 'DisplayName' -Value 'Binly'
Set-ItemProperty -Path $uninstallKey -Name 'Publisher' -Value 'ItsLouan'
Set-ItemProperty -Path $uninstallKey -Name 'DisplayVersion' -Value '1.0.0'
Set-ItemProperty -Path $uninstallKey -Name 'InstallLocation' -Value $installDir
Set-ItemProperty -Path $uninstallKey -Name 'DisplayIcon' -Value "$installedExe,0"
Set-ItemProperty -Path $uninstallKey -Name 'UninstallString' -Value "powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File `"$installDir\uninstall.ps1`""
Set-ItemProperty -Path $uninstallKey -Name 'EstimatedSize' -Value $exeSizeKB -Type DWord
Set-ItemProperty -Path $uninstallKey -Name 'NoModify' -Value 1 -Type DWord
Set-ItemProperty -Path $uninstallKey -Name 'NoRepair' -Value 1 -Type DWord

# 5. Автозапуск: удаляем устаревшее имя LouanBin, записываем Binly (если не передан -SkipStartup)
if (Test-Path -Path $runKey) {
    Remove-ItemProperty -Path $runKey -Name 'LouanBin' -ErrorAction SilentlyContinue
}
if (-not $SkipStartup) {
    if (-not (Test-Path -Path $runKey)) {
        New-Item -Path $runKey -Force | Out-Null
    }
    Set-ItemProperty -Path $runKey -Name 'Binly' -Value "`"$installedExe`""
}

# 6. Запуск установленного Binly.exe
if (-not $NoLaunch) {
    & explorer.exe $installedExe
}

Write-Output "Binly installed to: $installedExe"
Write-Output "Start Menu shortcut: $startMenuLnk"

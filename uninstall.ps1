# Полное удаление установленного Binly из пользовательских каталогов и реестра Windows
$ErrorActionPreference = 'Continue'

$installDir = Join-Path $env:LOCALAPPDATA 'Programs\Binly'
$startMenuLnk = Join-Path $env:APPDATA 'Microsoft\Windows\Start Menu\Programs\Binly.lnk'
$runKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Run'
$appPathsKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\App Paths\Binly.exe'
$uninstallKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\Binly'

foreach ($procName in @('Binly', 'LouanBin')) {
    Get-Process -Name $procName -ErrorAction SilentlyContinue | Stop-Process -Force
}
Start-Sleep -Milliseconds 300

if (Test-Path -Path $runKey) {
    Remove-ItemProperty -Path $runKey -Name 'Binly' -ErrorAction SilentlyContinue
    Remove-ItemProperty -Path $runKey -Name 'LouanBin' -ErrorAction SilentlyContinue
}
Remove-Item -Path $appPathsKey -Force -ErrorAction SilentlyContinue
Remove-Item -Path $uninstallKey -Force -ErrorAction SilentlyContinue
Remove-Item -LiteralPath $startMenuLnk -Force -ErrorAction SilentlyContinue

if (Test-Path -LiteralPath $installDir) {
    # Удаляем каталог отложенно через cmd, если скрипт запущен прямо из %LOCALAPPDATA%\Programs\Binly
    Start-Process -FilePath 'cmd.exe' -WindowStyle Hidden -ArgumentList "/c timeout /t 1 /nobreak >nul & rmdir /s /q `"$installDir`""
}

Write-Output 'Binly uninstalled.'

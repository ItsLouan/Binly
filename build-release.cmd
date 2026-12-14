@echo off
setlocal
set "VSCMD_SKIP_SENDTELEMETRY=1"
pushd "%~dp0" || exit /b 1

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VSINSTALL="
if exist "%VSWHERE%" for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALL=%%I"
if not defined VSINSTALL goto no_toolchain
call "%VSINSTALL%\VC\Auxiliary\Build\vcvarsall.bat" x64
if errorlevel 1 goto failed
where /q rc.exe || goto no_toolchain

set "BUILD=build\Release"
if not exist "%BUILD%\" mkdir "%BUILD%" || goto failed
set "CL="
set "_CL_="
set "LINK="
set "_LINK_="
rc.exe /nologo /fo "%BUILD%\Binly.res" src\Binly.rc || goto failed
cl.exe /nologo /c /std:c++20 /utf-8 /permissive- /W4 /WX /O1 /Gw /MT /GS /guard:cf /Brepro /DUNICODE /D_UNICODE /DWIN32_LEAN_AND_MEAN /DNOMINMAX /D_WIN32_WINNT=0x0A00 /Fo"%BUILD%\Binly.obj" src\Binly.cpp || goto failed
link.exe /nologo /WX /MACHINE:X64 /SUBSYSTEM:WINDOWS /INCREMENTAL:NO /OPT:REF,ICF /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT /GUARD:CF /Brepro /MANIFEST:NO /OUT:"%BUILD%\Binly.exe" "%BUILD%\Binly.obj" "%BUILD%\Binly.res" user32.lib shell32.lib shcore.lib ole32.lib advapi32.lib || goto failed
for %%F in ("%BUILD%\Binly.exe") do echo Release: %%~fF ^(%%~zF bytes^)
popd
exit /b 0

:no_toolchain
1>&2 echo Visual Studio C++ x64 Build Tools and Windows SDK are required.
:failed
popd
exit /b 1

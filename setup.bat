@echo off
setlocal EnableExtensions

rem ===========================================================================
rem  setup.bat
rem    1. Finds premake5 on PATH or in vendor\premake
rem    2. Downloads the raylib source into vendor\raylib on the first run
rem    3. Detects your Visual Studio version
rem    4. Generates the solution into build\ and opens it
rem
rem  Usage
rem    setup.bat           auto detect Visual Studio
rem    setup.bat vs2022    force a specific premake action
rem ===========================================================================

cd /d "%~dp0"

set "RAYLIB_VERSION=5.5"
set "RAYLIB_URL=https://github.com/raysan5/raylib/archive/refs/tags/%RAYLIB_VERSION%.zip"
set "RAYLIB_DIR=vendor\raylib"

call :find_premake  || goto :fail
call :ensure_raylib || goto :fail

set "ACTION=%~1"
if not defined ACTION call :detect_action

call :generate      || goto :fail
call :open_solution

echo.
echo [setup] Done. Press F5 in Visual Studio to build and run.
exit /b 0


:find_premake
set "PREMAKE="
if exist "vendor\premake\premake5.exe" set "PREMAKE=%CD%\vendor\premake\premake5.exe"
if not defined PREMAKE for /f "delims=" %%P in ('where premake5 2^>nul') do if not defined PREMAKE set "PREMAKE=%%P"
if not defined PREMAKE goto :premake_missing
echo [setup] Using premake5: %PREMAKE%
exit /b 0

:premake_missing
echo [setup] premake5 was not found.
echo         Add the folder that contains premake5.exe to your PATH,
echo         or copy premake5.exe into vendor\premake\ and run setup.bat again.
exit /b 1


:ensure_raylib
if exist "%RAYLIB_DIR%\src\raylib.h" (
    echo [setup] raylib found in %RAYLIB_DIR%, skipping download.
    exit /b 0
)

echo [setup] Downloading raylib %RAYLIB_VERSION% source...
if not exist vendor mkdir vendor
if exist "vendor\raylib.zip" del /q "vendor\raylib.zip"
if exist "vendor\raylib_extract" rmdir /s /q "vendor\raylib_extract"
if exist "%RAYLIB_DIR%" rmdir /s /q "%RAYLIB_DIR%"

powershell -NoProfile -ExecutionPolicy Bypass -Command "$ErrorActionPreference='Stop'; $ProgressPreference='SilentlyContinue'; [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -Uri '%RAYLIB_URL%' -OutFile 'vendor\raylib.zip'; Expand-Archive -Path 'vendor\raylib.zip' -DestinationPath 'vendor\raylib_extract' -Force"
if errorlevel 1 goto :raylib_failed

move "vendor\raylib_extract\raylib-%RAYLIB_VERSION%" "%RAYLIB_DIR%" >nul
if errorlevel 1 goto :raylib_failed

rmdir /s /q "vendor\raylib_extract"
del /q "vendor\raylib.zip"
echo [setup] raylib %RAYLIB_VERSION% is ready.
exit /b 0

:raylib_failed
echo [setup] Could not download or unpack raylib. Check your internet connection and try again.
exit /b 1


:detect_action
set "ACTION=vs2022"
set "VS_MAJOR="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" exit /b 0
for /f "usebackq tokens=1 delims=." %%V in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationVersion`) do set "VS_MAJOR=%%V"
if "%VS_MAJOR%"=="18" set "ACTION=vs2026"
if "%VS_MAJOR%"=="17" set "ACTION=vs2022"
if "%VS_MAJOR%"=="16" set "ACTION=vs2019"
if defined VS_MAJOR echo [setup] Found Visual Studio version %VS_MAJOR%, using %ACTION%.
exit /b 0


:generate
echo [setup] Generating project files with premake5 %ACTION%
"%PREMAKE%" %ACTION%
if not errorlevel 1 exit /b 0
if /i not "%ACTION%"=="vs2026" exit /b 1
echo [setup] This premake5 does not support vs2026, generating vs2022 files instead.
echo [setup] Visual Studio 2026 can open them, accept the retarget prompt if it appears.
set "ACTION=vs2022"
"%PREMAKE%" vs2022
exit /b %errorlevel%


:open_solution
set "SOLUTION=build\Memory.sln"
if /i "%ACTION%"=="vs2026" if exist "build\Memory.slnx" set "SOLUTION=build\Memory.slnx"
if not exist "%SOLUTION%" exit /b 0
echo [setup] Opening %SOLUTION%
start "" "%SOLUTION%"
exit /b 0


:fail
echo.
echo [setup] Setup stopped. Read the message above, fix it, then run setup.bat again.
pause
exit /b 1

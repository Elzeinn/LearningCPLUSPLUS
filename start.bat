@echo off
setlocal
cd /d "%~dp0"

where cmake >nul 2>nul
if errorlevel 1 (
    echo [ERROR] CMake tidak ditemukan di PATH.
    pause
    exit /b 1
)

if not exist "build\CMakeCache.txt" (
    echo [1/2] Konfigurasi CMake...
    cmake -S . -B build -G "Visual Studio 17 2022" -A x64
    if errorlevel 1 (
        echo [ERROR] Konfigurasi CMake gagal.
        pause
        exit /b 1
    )
)

echo [2/2] Build AetherSandbox ^(Debug^)...
cmake --build build --config Debug --target AetherSandbox
if errorlevel 1 (
    echo [ERROR] Build gagal.
    pause
    exit /b 1
)

if not exist "build\Debug\AetherSandbox.exe" (
    echo [ERROR] AetherSandbox.exe tidak ditemukan setelah build.
    pause
    exit /b 1
)

echo Menjalankan AetherSandbox...
start "" "build\Debug\AetherSandbox.exe"
exit /b 0

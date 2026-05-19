@echo off
cd /d "%~dp0"

if not exist PharmacySystem.exe (
    echo PharmacySystem.exe not found. Run compile.bat first.
    pause
    exit /b 1
)

PharmacySystem.exe

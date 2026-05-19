@echo off
cd /d "%~dp0"

echo ========================================
echo    Compiling Pharmacy System
echo ========================================

gcc -Iheaders src\*.c -o PharmacySystem.exe

if %errorlevel%==0 (
    echo.
    echo ========================================
    echo    COMPILATION SUCCESSFUL!
    echo ========================================
    echo.
    echo PharmacySystem.exe built successfully.
    echo Run "PharmacySystem.exe" or use run.bat to start the program.
    echo.
    pause
) else (
    echo.
    echo ========================================
    echo    COMPILATION FAILED!
    echo ========================================
    echo.
    pause
)
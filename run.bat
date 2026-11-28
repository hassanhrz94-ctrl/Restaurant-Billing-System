@echo off
title FOOD CORNER - RESTAURANT BILLING SYSTEM
cls
echo ==============================================================
echo    FOOD CORNER - RESTAURANT BILLING SYSTEM
echo    Launching Live Console POS Application...
echo ==============================================================
echo.

if not exist "food_corner.exe" (
    echo [INFO] food_corner.exe not found. Compiling source code...
    gcc -std=c11 -Wall -Wextra -pedantic src\*.c -Iinclude -o food_corner.exe
    if errorlevel 1 (
        echo.
        echo [ERROR] Compilation failed!
        echo Please ensure GCC / MinGW is installed and added to your PATH environment variable.
        pause
        exit /b 1
    )
    echo [SUCCESS] Compilation completed successfully!
    echo.
)

:: Run the application
food_corner.exe

echo.
echo ==============================================================
echo Food Corner session ended.
echo Press any key to close this terminal...
echo ==============================================================
pause >nul

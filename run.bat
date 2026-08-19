@echo off
chcp 65001 > nul

:: UTF-8 Console


echo =================================
echo       Running Wicked Language
echo =================================

if not exist wicked.exe (
    echo.
    echo Error: wicked.exe not found!
    echo Please run build.bat first.
    pause
    exit /b
)

if "%~1"=="" (
    echo.
    echo Usage:
    echo run.bat filename.wkd

    echo.
    echo Example:
    echo run.bat examples\hello.wkd

    pause
    exit /b
)

echo.
echo Executing: %~1
echo.

wicked.exe %~1

echo.
pause


@echo off
title Ronin Engine Builder

echo ============================
echo       RONIN ENGINE
echo ============================

echo.
echo Building project...

make

if %errorlevel% neq 0 (
    echo.
    echo Build failed!
    pause
    exit /b %errorlevel%
)

echo.
echo Build successful!

pause

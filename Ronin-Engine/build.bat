
@echo off
title Ronin Engine Build System

echo ============================
echo       RONIN ENGINE
echo ============================
echo.

:: Configure CMake
echo [1/3] Configuring project...

cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++

if errorlevel 1 goto error

:: Compile project
echo.
echo [2/3] Building project...

cmake --build build

if errorlevel 1 goto error

:: Run project
echo.
echo [3/3] Launching Ronin Engine...

cmake --build build --target run

if errorlevel 1 goto error

echo.
echo ============================
echo       BUILD COMPLETE
echo ============================

pause
exit /b 0

:error
echo.
echo ============================
echo        BUILD FAILED
echo ============================

pause
exit /b 1

@echo off
echo === GigaLearnBot Build Script ===
echo.

REM Check if build directory exists, create if not
if not exist "build" (
    echo Creating build directory...
    mkdir build
)

cd build

echo Configuring CMake...
cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release

if %ERRORLEVEL% neq 0 (
    echo CMake configuration failed!
    pause
    exit /b 1
)

echo.
echo Building project...
cmake --build . --config Release --parallel

if %ERRORLEVEL% neq 0 (
    echo Build failed!
    pause
    exit /b 1
)

echo.
echo === Build Completed Successfully ===
echo Executable location: build\Release\GigaLearnBot.exe
echo.
echo To run with existing checkpoint:
echo   Release\GigaLearnBot.exe "path\to\your\checkpoint.pt"
echo.
echo To run from scratch:
echo   Release\GigaLearnBot.exe
echo.
pause
@echo off
echo === GigaLearnBot Build Script ===
echo.
echo IMPORTANT: Make sure you have the following dependencies installed:
echo - GigaLearnCPP library in GigaLearnCPP/ subdirectory
echo - RLBotCPP library in RLBotCPP/ subdirectory  
echo - RocketSim collision meshes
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
    echo.
    echo CMake configuration failed!
    echo.
    echo Please make sure you have:
    echo 1. GigaLearnCPP/ subdirectory with the GigaLearnCPP library
    echo 2. RLBotCPP/ subdirectory with the RLBotCPP library
    echo 3. All dependencies properly installed
    echo.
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
echo BEFORE RUNNING:
echo 1. Make sure RocketSim collision meshes are available
echo 2. Update collision mesh path in the code or pass as argument
echo.
echo To run with existing checkpoint and custom mesh path:
echo   Release\GigaLearnBot.exe "path\to\your\checkpoint.pt" "C:\path\to\collision_meshes"
echo.
echo To run from scratch with custom mesh path:
echo   Release\GigaLearnBot.exe "" "C:\path\to\collision_meshes"
echo.
echo To run with default paths:  
echo   Release\GigaLearnBot.exe
echo.
pause
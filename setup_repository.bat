@echo off
echo === GigaLearnCPP Repository Setup Script ===
echo.

REM Check if git is available
git --version >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ERROR: Git is not installed or not in PATH
    echo.
    echo Please install Git for Windows from: https://git-scm.com/download/win
    echo Or use the manual method described in CLONE_INSTRUCTIONS.md
    pause
    exit /b 1
)

echo Step 1: Cloning GigaLearnCPP-Leak repository...
if exist "temp_gigalearn" (
    echo Removing existing temp directory...
    rmdir /S /Q temp_gigalearn
)

git clone https://github.com/G1ggy10/GigaLearnCPP-Leak.git temp_gigalearn

if %ERRORLEVEL% neq 0 (
    echo Failed to clone repository!
    echo Please check your internet connection and try again.
    pause
    exit /b 1
)

echo.
echo Step 2: Copying GigaLearnCPP source code...
if exist "GigaLearnCPP" (
    echo Removing existing GigaLearnCPP directory...
    rmdir /S /Q GigaLearnCPP
)
xcopy /E /I temp_gigalearn\GigaLearnCPP GigaLearnCPP

echo.
echo Step 3: Copying RLBotCPP source code...
if exist "RLBotCPP" (
    echo Removing existing RLBotCPP directory...
    rmdir /S /Q RLBotCPP
)
xcopy /E /I temp_gigalearn\RLBotCPP RLBotCPP

echo.
echo Step 4: Copying additional files...
if exist "rlbot" (
    echo Removing existing rlbot directory...
    rmdir /S /Q rlbot
)
xcopy /E /I temp_gigalearn\rlbot rlbot

if exist "tools" (
    echo Removing existing tools directory...
    rmdir /S /Q tools
)
xcopy /E /I temp_gigalearn\tools tools

echo.
echo Step 5: Cleaning up temporary files...
rmdir /S /Q temp_gigalearn

echo.
echo === Repository Setup Complete! ===
echo.
echo Your project now has the complete GigaLearnCPP source code:
echo - GigaLearnCPP/     (Core library)
echo - RLBotCPP/         (RLBot integration)
echo - rlbot/            (Python RLBot files)
echo - tools/            (Additional tools)
echo.
echo Next steps:
echo 1. Run build.bat to compile the project
echo 2. Run run_training.bat to start training
echo.
pause
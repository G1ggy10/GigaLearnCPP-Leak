@echo off
echo === GigaLearnBot Training Launcher ===
echo.

REM Check if executable exists
if not exist "build\Release\GigaLearnBot.exe" (
    echo Error: GigaLearnBot.exe not found!
    echo Please run build.bat first to compile the project.
    pause
    exit /b 1
)

cd build\Release

echo Available options:
echo 1. Start new training (from scratch)
echo 2. Resume from checkpoint
echo.

set /p choice="Enter your choice (1 or 2): "

if "%choice%"=="1" (
    echo Starting new training...
    echo.
    GigaLearnBot.exe
) else if "%choice%"=="2" (
    set /p checkpoint_path="Enter path to checkpoint file: "
    echo Starting training with checkpoint: %checkpoint_path%
    echo.
    GigaLearnBot.exe "%checkpoint_path%"
) else (
    echo Invalid choice!
    pause
    exit /b 1
)

pause
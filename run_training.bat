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

echo Training Options:
echo 1. Start new training (from scratch)
echo 2. Resume from checkpoint
echo 3. Resume from checkpoint with custom collision mesh path
echo.

set /p choice="Enter your choice (1, 2, or 3): "

if "%choice%"=="1" (
    echo Starting new training...
    echo.
    echo Note: Using default collision mesh path C:\collision_meshes
    echo If this path is incorrect, the training will fail.
    echo.
    GigaLearnBot.exe
) else if "%choice%"=="2" (
    set /p checkpoint_path="Enter path to checkpoint file: "
    echo Starting training with checkpoint: %checkpoint_path%
    echo Note: Using default collision mesh path C:\collision_meshes
    echo.
    GigaLearnBot.exe "%checkpoint_path%"
) else if "%choice%"=="3" (
    set /p checkpoint_path="Enter path to checkpoint file (or leave empty for new training): "
    set /p mesh_path="Enter path to collision meshes directory: "
    echo Starting training with checkpoint: %checkpoint_path%
    echo Using collision meshes from: %mesh_path%
    echo.
    GigaLearnBot.exe "%checkpoint_path%" "%mesh_path%"
) else (
    echo Invalid choice!
    pause
    exit /b 1
)

pause
# GigaLearnBot Setup Instructions

## Quick Start Guide

Your training environment is now configured with the correct API structure from the official GigaLearnCPP-Leak repository. Follow these steps to get your training started:

## Prerequisites Check

✅ **Dependencies Already Installed** (as confirmed):
- LibTorch (C:/libtorch)
- RocketSim (C:/RocketSim) 
- RLGymCPP (C:/RLGymCPP)
- GigaLearnCPP (C:/GigaLearnCPP)
- Visual Studio 2022 with C++ support
- 6.5B step checkpoints ready

## Critical Setup Steps

### 1. Get the Complete GigaLearnCPP Source Code

Since your project now uses the official GigaLearnCPP API, you need the complete source code:

```batch
# In your project directory, clone or copy the GigaLearnCPP source:
git clone https://github.com/G1ggy10/GigaLearnCPP-Leak.git temp_gigalearn
xcopy /E /I temp_gigalearn\GigaLearnCPP GigaLearnCPP
xcopy /E /I temp_gigalearn\RLBotCPP RLBotCPP
rmdir /S /Q temp_gigalearn
```

### 2. Directory Structure Required

Your project directory should look like this:
```
YourProject/
├── CMakeLists.txt          # Updated to use official API
├── src/
│   └── ExampleMain.cpp     # Updated with official API calls
├── GigaLearnCPP/           # Complete GigaLearnCPP source (REQUIRED)
├── RLBotCPP/               # RLBotCPP source (REQUIRED)
├── build.bat               # Build script
├── run_training.bat        # Training launcher
└── README.md               # Documentation
```

### 3. Collision Meshes Setup

RocketSim requires collision meshes to work:

**Option A: Download from official source**
- Get collision meshes from RLArenaCollisionDumper or similar tool
- Place them in `C:\collision_meshes\` (default path)

**Option B: Use custom path**
- Place meshes anywhere on your system
- Pass the path as second argument when running

### 4. Build the Project

```batch
# Run the build script
build.bat
```

This will:
- Configure CMake with Visual Studio 2022
- Build the complete project including dependencies
- Create the executable in `build/Release/GigaLearnBot.exe`

### 5. Start Training

**Option 1: Use the training launcher (Recommended)**
```batch
run_training.bat
```
Then select:
- Option 1: New training
- Option 2: Resume from your 6.5B checkpoint
- Option 3: Resume with custom collision mesh path

**Option 2: Direct command line**
```batch
cd build\Release

# Resume from your checkpoint
GigaLearnBot.exe "C:\path\to\your\6.5B_checkpoint.pt"

# With custom collision mesh path
GigaLearnBot.exe "C:\path\to\your\6.5B_checkpoint.pt" "C:\your\collision_meshes"
```

## What Changed from Your Original Code

✅ **Fixed API calls** - Updated to use official GigaLearnCPP API structure
✅ **Proper includes** - Using CommonRewards and official reward classes  
✅ **Correct initialization** - RocketSim::Init() with collision meshes
✅ **Official configuration** - Matching the working example from the repo
✅ **Checkpoint loading** - Proper error handling and fallback
✅ **Build system** - Simplified CMake matching official structure

## Expected Training Performance

Based on the official repository:
- **Collection Speed**: ~2x faster than RLGymPPO-CPP, ~10x faster than RLGym-PPO
- **Memory Usage**: 256 games should work on most modern GPUs
- **Checkpoint Compatibility**: Your 6.5B checkpoints should load correctly

## Troubleshooting

### Build Issues
```
CMake Error: Could not find GigaLearnCPP
```
**Solution**: Make sure `GigaLearnCPP/` directory exists with complete source code

### Runtime Issues  
```
Failed to initialize RocketSim
```
**Solution**: Verify collision meshes path exists and contains .col files

### Memory Issues
```
CUDA out of memory
```
**Solution**: Reduce `cfg.numGames` from 256 to 128 or lower in ExampleMain.cpp

## Next Steps

1. **Build first** - Run `build.bat` to compile everything
2. **Test basic run** - Try running without checkpoint first  
3. **Load your checkpoint** - Resume from your 6.5B training
4. **Monitor performance** - Check GPU/CPU usage and training metrics
5. **Adjust settings** - Tune numGames, batch sizes for your hardware

## Advanced Configuration

Edit `src/ExampleMain.cpp` to customize:
- **Number of games**: `cfg.numGames = 256`
- **Learning rates**: `cfg.ppo.policyLR = 1.5e-4`
- **Network architecture**: `cfg.ppo.policy.layerSizes = { 256, 256, 256 }`
- **Batch size**: `cfg.ppo.miniBatchSize = 50'000`

Your training setup is now ready to continue from where you left off with your 6.5B step checkpoints! 🚀
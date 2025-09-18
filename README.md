# GigaLearnBot - Rocket League RL Training

This project implements a reinforcement learning agent for Rocket League using RLGymCPP and GigaLearnCPP.

## Features

### Custom Reward Functions
- **VelocityBallReward**: Rewards agent for moving towards the ball
- **TouchReward**: Rewards ball touches
- **AerialReward**: Extra reward for aerial ball touches

### Environment Configuration
- 2v2 Soccar gameplay
- Advanced observation builder
- Random state initialization
- Terminal conditions: No touch (5s), Goal scored

### Training Configuration
- PPO algorithm with configurable parameters
- Parallel environments for faster training
- Checkpoint saving and loading
- Real-time training reports

## Prerequisites

Ensure you have these libraries installed on your system:
- **LibTorch** (C:/libtorch)
- **RocketSim** (C:/RocketSim)
- **RLGymCPP** (C:/RLGymCPP)
- **GigaLearnCPP** (C:/GigaLearnCPP)
- **Visual Studio 2022** with C++ support
- **CMake 3.21+**

## Build Instructions

### Method 1: Using Build Script (Recommended)
```batch
# Run the automated build script
build.bat
```

### Method 2: Manual Build
```batch
# Create build directory
mkdir build
cd build

# Configure CMake
cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release

# Build project
cmake --build . --config Release --parallel
```

## Usage

### Method 1: Using Run Script (Recommended)
```batch
# Launch training with options menu
run_training.bat
```

### Method 2: Manual Execution
```batch
# Navigate to executable directory
cd build/Release

# Start new training
GigaLearnBot.exe

# Resume from checkpoint (replace with your checkpoint path)
GigaLearnBot.exe "C:\path\to\your\checkpoint.pt"
```

## Training Parameters

| Parameter | Default | Description |
|-----------|---------|-------------|
| numEnvs | 4 | Parallel environments |
| maxSteps | 10,000,000 | Maximum training steps |
| timestepsPerIteration | 2048 | Steps per iteration |
| learningRate | 3e-4 | Learning rate |
| gamma | 0.99 | Discount factor |
| clipRange | 0.2 | PPO clip range |
| saveInterval | 100,000 | Checkpoint save frequency |
| logInterval | 1,000 | Logging frequency |

## Checkpoint Management

With your existing 6.5B step checkpoints, you can:

1. **Resume Training**: Pass checkpoint path as command line argument
2. **Fine-tune**: Load checkpoint and continue with modified rewards
3. **Evaluate**: Load checkpoint for testing (modify main function)

## Training Output

The training will output:
- Real-time step and episode counts
- Mean reward per episode
- Episode length statistics
- Automatic checkpoint saves

## Troubleshooting

### Build Issues
- Verify all dependency paths in CMakeLists.txt
- Ensure Visual Studio 2022 is installed with C++ tools
- Check CMake version (3.21+ required)

### Runtime Issues
- Verify all DLLs are in the executable directory
- Check that RocketSim and other dependencies are properly installed
- Ensure checkpoint file exists and is readable

### Performance Issues
- Reduce numEnvs if running out of memory
- Adjust timestepsPerIteration for your hardware
- Monitor GPU/CPU usage during training

## File Structure

```
GigaLearnBot/
├── CMakeLists.txt          # Build configuration
├── src/
│   └── ExampleMain.cpp     # Main training code
├── build/                  # Build output (generated)
├── build.bat              # Build script
├── run_training.bat       # Training launcher
└── README.md              # This file
```

## Next Steps

1. **Build the project** using `build.bat`
2. **Test compilation** to ensure all dependencies are working
3. **Run initial training** to verify environment setup
4. **Load your 6.5B checkpoint** to resume training
5. **Monitor performance** and adjust parameters as needed

## Support

If you encounter issues:
1. Check that all paths in CMakeLists.txt match your installations
2. Verify CMake can find all packages
3. Ensure your checkpoint files are compatible with the current model architecture

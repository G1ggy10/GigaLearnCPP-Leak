# How to Clone the Official GigaLearnCPP Repository

## Method 1: Automated Script (Recommended)

I've created a script to do this automatically:

```batch
# Simply run this script from your project directory:
setup_repository.bat
```

This script will:
- Clone the official repository
- Copy the required directories (GigaLearnCPP, RLBotCPP, etc.)
- Clean up temporary files
- Set up your project structure correctly

## Method 2: Manual Git Commands

If you prefer to do it manually or the script doesn't work:

```batch
# 1. Clone the repository temporarily
git clone https://github.com/G1ggy10/GigaLearnCPP-Leak.git temp_gigalearn

# 2. Copy the required directories
xcopy /E /I temp_gigalearn\GigaLearnCPP GigaLearnCPP
xcopy /E /I temp_gigalearn\RLBotCPP RLBotCPP
xcopy /E /I temp_gigalearn\rlbot rlbot
xcopy /E /I temp_gigalearn\tools tools

# 3. Clean up
rmdir /S /Q temp_gigalearn
```

## Method 3: Download Without Git

If you don't have Git installed:

1. **Go to the repository**: https://github.com/G1ggy10/GigaLearnCPP-Leak
2. **Click "Code" → "Download ZIP"**
3. **Extract the ZIP file** to a temporary location
4. **Copy these folders** to your project directory:
   - `GigaLearnCPP-Leak-main\GigaLearnCPP\` → `YourProject\GigaLearnCPP\`
   - `GigaLearnCPP-Leak-main\RLBotCPP\` → `YourProject\RLBotCPP\`
   - `GigaLearnCPP-Leak-main\rlbot\` → `YourProject\rlbot\`
   - `GigaLearnCPP-Leak-main\tools\` → `YourProject\tools\`

## Prerequisites

### For Git Methods (Method 1 & 2):
- **Git for Windows**: Download from https://git-scm.com/download/win
- **Internet connection** to clone the repository

### For All Methods:
- **Windows 11** (which you have ✅)
- **Project directory** where your CMakeLists.txt and src/ files are located

## Verification

After completing any method, your project directory should look like this:

```
YourProject/
├── CMakeLists.txt              # Your build file
├── src/
│   └── ExampleMain.cpp         # Your main training file
├── GigaLearnCPP/              # ← NEW: Core library source
├── RLBotCPP/                  # ← NEW: RLBot integration
├── rlbot/                     # ← NEW: Python RLBot files
├── tools/                     # ← NEW: Additional tools
├── build/                     # Will be created during build
├── build.bat
├── run_training.bat
└── README.md
```

## What These Directories Contain

- **GigaLearnCPP/**: The main reinforcement learning library source code
- **RLBotCPP/**: C++ wrapper for RLBot integration  
- **rlbot/**: Python RLBot framework files
- **tools/**: Additional utilities and helper scripts

## Next Steps After Cloning

1. **Verify the setup**: Check that `GigaLearnCPP/` and `RLBotCPP/` directories exist
2. **Build the project**: Run `build.bat`
3. **Start training**: Run `run_training.bat` with your 6.5B checkpoint

## Troubleshooting

### "Git is not recognized"
- Install Git for Windows from https://git-scm.com/download/win
- Restart your command prompt after installation

### "Access denied" or "Permission error"
- Run Command Prompt as Administrator
- Make sure no files are open in the project directory

### "Repository not found" 
- Check your internet connection
- Try the ZIP download method instead

### "Directory already exists"
- The script will automatically remove existing directories
- Or manually delete them before running the setup

Choose the method that works best for your setup! The automated script (Method 1) is the easiest if you have Git installed.
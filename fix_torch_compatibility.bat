@echo off
echo === Correctif de compatibilité LibTorch ===
echo.

echo Correction du fichier checkpoint_reader.cpp pour LibTorch moderne...

REM Vérifier si le fichier existe
if not exist "src\checkpoint_reader.cpp" (
    echo ERREUR: Le fichier src\checkpoint_reader.cpp n'existe pas!
    echo Veuillez vous assurer d'être dans le bon répertoire.
    pause
    exit /b 1
)

REM Sauvegarder le fichier original
copy "src\checkpoint_reader.cpp" "src\checkpoint_reader.cpp.backup"

REM Appliquer les corrections avec PowerShell
powershell -Command "(Get-Content 'src\checkpoint_reader.cpp') -replace 'torch::jit::load', 'torch::jit::script::load' | Set-Content 'src\checkpoint_reader.cpp'"

echo.
echo ✓ Corrections appliquées avec succès!
echo ✓ Fichier original sauvegardé en: src\checkpoint_reader.cpp.backup
echo.
echo Vous pouvez maintenant relancer la compilation avec build.bat
echo.
pause
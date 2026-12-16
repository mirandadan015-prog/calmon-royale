@echo off
setlocal
set "EDITOR=C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe"
set "PROJETO=E:\UnrealProjetos\LyraStarterGame.uproject"
if not exist "%EDITOR%" goto ausente
if not exist "%PROJETO%" goto ausente
if not exist "E:\UnrealProjetos\Plugins\GameFeatures\CalmonRoyale\Content\Maps\L_Calmon_Pontos.umap" goto ausente
if /i "%~1"=="--verificar" (echo OK Calmon Royale & exit /b 0)
set "NIVEL=1"
if "%~1"=="0" set "NIVEL=0"
if "%~1"=="2" set "NIVEL=2"
if "%~1"=="3" set "NIVEL=3"
start "" "%EDITOR%" "%PROJETO%" -game -CRQuadros=120 -CRNivel=%NIVEL% -NoScreenMessages -ini:Engine:[/Script/Engine.Engine]:bEnableOnScreenDebugMessages=False -ExecCmds="DisableAllScreenMessages" -NoP4 -NoLiveCoding -NoSplash -windowed -ResX=1920 -ResY=1080
exit /b 0
:ausente
echo Verifique a pasta do Unreal 5.9 e os arquivos de Calmon Royale.
pause
exit /b 1

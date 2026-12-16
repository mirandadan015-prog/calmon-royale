$ErrorActionPreference='Stop'
$p='E:\UnrealProjetos'; $c="$p\Plugins\GameFeatures\CalmonRoyale"; $u='C:\Program Files\Epic Games\UE_5.9\Engine'; $s="$p\Source\LyraGame"; $sc="$p\Plugins\GameFeatures\ShooterCore"; $pr="$p\LyraStarterGame.uproject"; $g=$PSScriptRoot
if(Get-Process -Name UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Editor aberto'}
& "$u\Build\BatchFiles\Build.bat" LyraEditor Win64 Development "-Project=$pr" -WaitMutex -NoHotReload -NoUBA -ForceUnity -DisableAdaptiveUnity -MaxParallelActions=1 -UBANoDetour 2>&1 | Tee-Object -FilePath "$g\Build-$(Get-Date -Format yyyyMMdd-HHmmss).txt" | Select-Object -Last 32
if($LASTEXITCODE){throw "Build $LASTEXITCODE"}

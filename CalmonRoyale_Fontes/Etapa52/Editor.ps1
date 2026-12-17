param([string]$Nome)
$ErrorActionPreference='Stop'
if(Get-Process UnrealEditor* -ErrorAction SilentlyContinue){throw 'Editor aberto'}
$p='E:\UnrealProjetos';$log="$p\CalmonRoyale_Fontes\Realismo\PIE-E52_$Nome-$(Get-Date -Format yyyyMMdd-HHmmss).log"
$opt=@("$p\LyraStarterGame.uproject",'/CalmonRoyale/Maps/L_Calmon_Pontos',"-ExecutePythonScript=$PSScriptRoot\$Nome.py",'-DisablePlugins=SemanticSearch','-NoSound','-NoSplash','-NoP4','-NoLiveCoding','-Unattended','-NoAutoSave','-RenderOffscreen','-NoRestoreOpenAssetTabs',"-abslog=$log")
$t=Start-Process -FilePath 'C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe' -ArgumentList $opt -WindowStyle Hidden -PassThru
$t.WaitForExit()
Select-String -Path $log -Pattern 'E5 |LogPython: Error|: Error: (?!Condition)|Failed to compile Material'|Select-Object -Last 9|ForEach-Object Line
if($t.ExitCode -ne 0 -or !(Select-String -Path $log -SimpleMatch 'E5 PASS' -Quiet) -or (Select-String -Path $log -Pattern 'Failed to compile Material.*CalmonRoyale/Visual' -Quiet)){throw 'Importacao'}

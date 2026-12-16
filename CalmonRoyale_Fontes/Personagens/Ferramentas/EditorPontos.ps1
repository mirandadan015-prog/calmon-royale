param([ValidateSet('Importar','Superficies','Lugares','Revisar')][string]$Nome)
$ErrorActionPreference='Stop'
if(Get-Process -Name UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal aberto'}
$p='E:\UnrealProjetos'
$log="$PSScriptRoot\..\Etapa3\$Nome-$(Get-Date -Format yyyyMMdd-HHmmss).log"
$opcoes=@("$p\LyraStarterGame.uproject",'/CalmonRoyale/Maps/L_MiguelCalmon',"-ExecutePythonScript=$PSScriptRoot\$Nome.py",'-DisablePlugins=SemanticSearch','-NoSound','-NoSplash','-NoP4','-NoLiveCoding','-Unattended','-NoAutoSave','-RenderOffscreen','-NoRestoreOpenAssetTabs','-ExecCmds="Interchange.FeatureFlags.Import.FBX 0"',"-abslog=$log")
$proc=Start-Process -FilePath 'C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe' -ArgumentList $opcoes -PassThru -WindowStyle Hidden
$proc.WaitForExit()
Select-String -LiteralPath $log -Pattern 'E3_|E4_|LogPython: Error:|Fatal error|Ensure condition|: Error: (?!Condition)' | Select-Object -Last 15 | ForEach-Object Line
if($proc.ExitCode -ne 0 -or !(Select-String -LiteralPath $log -Pattern 'E[34]_\w+ PASS' -Quiet)){throw 'Teste do editor falhou'}

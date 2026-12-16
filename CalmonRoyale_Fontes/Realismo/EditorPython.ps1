param([ValidateSet('Solo','Arte','Roupas','Usos','Modelo')][string]$Nome)
$ErrorActionPreference='Stop'
if(Get-Process -Name UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal aberto'}
$log="$PSScriptRoot\$Nome-$(Get-Date -Format yyyyMMdd-HHmmss).log"
$opcoes=@('E:\UnrealProjetos\LyraStarterGame.uproject','/CalmonRoyale/Maps/L_MiguelCalmon',"-ExecutePythonScript=$PSScriptRoot\$Nome.py",'-NoSound','-NoSplash','-NoP4','-NoLiveCoding','-Unattended','-NoAutoSave','-RenderOffscreen','-NoRestoreOpenAssetTabs',"-abslog=$log")
$proc=Start-Process -FilePath 'C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe' -ArgumentList $opcoes -PassThru -WindowStyle Hidden
$proc.WaitForExit()
Select-String -LiteralPath $log -Pattern 'CR_BIOMA|CR_ARTE|CR_ROUPA|LogPython: Error:|Fatal error|Ensure condition' | Select-Object -Last 12 | ForEach-Object Line
if($proc.ExitCode -ne 0 -or !(Select-String -LiteralPath $log -Pattern 'CR_(BIOMA|ARTE|ROUPA) PASS' -Quiet)){throw 'Teste de importação pendente'}

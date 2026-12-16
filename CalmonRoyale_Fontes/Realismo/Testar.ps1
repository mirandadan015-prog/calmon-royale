param([ValidateSet('Antes','Grade','A','B','C','D','Pacote')][string]$Parte='Antes')
$ErrorActionPreference='Stop'
$raiz='E:\UnrealProjetos'
$g=$PSScriptRoot
$ue='C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe'
if(Get-Process -Name UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Editor aberto'}
$log="$g\PIE-$Parte-$(Get-Date -Format yyyyMMdd-HHmmss).log"
$opcoes=@("$raiz\LyraStarterGame.uproject",'/CalmonRoyale/Maps/L_MiguelCalmon',"-CRRealismo=$Parte",'-NoSound','-NoSplash','-NoP4','-NoLiveCoding','-Unattended','-NoAutoSave','-RenderOffscreen','-windowed','-ResX=1920','-ResY=1080','-AutoStreamPlayInEditor=false','-ExecCmds="PixelStreaming2.Editor.AutoStreamPIE 0,t.MaxFPS 0"','-NoRestoreOpenAssetTabs',"-abslog=$log")
$proc=Start-Process -FilePath $ue -ArgumentList $opcoes -PassThru -WindowStyle Hidden
"PID $($proc.Id) LOG $log"
$proc.WaitForExit()
"UE $($proc.ExitCode)"
Select-String -LiteralPath $log -Pattern 'CR_R2|CR_FLUXO|: Error:|Fatal error|Assertion failed|Ensure condition failed' | Select-Object -Last 35 | ForEach-Object Line
if($proc.ExitCode -ne 0 -or !(Select-String -LiteralPath $log -SimpleMatch 'CR_R2 PASS' -Quiet)){throw 'Não confirmou o teste'}

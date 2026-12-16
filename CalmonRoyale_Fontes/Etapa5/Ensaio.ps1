param([string]$Nome,[string]$Modo='E4_Jogo',[int]$Nivel=1,[switch]$Perfil)
$ErrorActionPreference='Stop'
$raiz='E:\UnrealProjetos';$dir=$PSScriptRoot;$g="$raiz\CalmonRoyale_Fontes\Realismo"
if(Get-Process UnrealEditor* -ErrorAction SilentlyContinue){throw 'Feche o editor'}
$stamp=Get-Date -Format yyyyMMdd-HHmmss
$log="$g\PIE-$Nome-$stamp.log"
$exe='C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe'
$flag=if($Modo -eq 'E4_Jogo'){'-game'}else{'/CalmonRoyale/Maps/L_Calmon_Pontos'}
$opts=@("$raiz\LyraStarterGame.uproject",$flag,"-CRRealismo=$Modo","-E5Rotulo=$Nome","-CRNivel=$Nivel",'-NoSound','-NoSplash','-NoP4','-NoLiveCoding','-Unattended','-NoAutoSave','-RenderOffscreen','-windowed','-ResX=1920','-ResY=1080','-NoRestoreOpenAssetTabs','-DisablePlugins=SemanticSearch','-NoScreenMessages','-ini:Engine:[/Script/Engine.Engine]:bEnableOnScreenDebugMessages=False','-ExecCmds="PixelStreaming2.Editor.AutoStreamPIE 0,t.MaxFPS 0,DisableAllScreenMessages"',"-abslog=$log")
if($Perfil){$opts+=@('-trace=cpu,gpu,frame,bookmark',"-tracefile=$dir\Caches\$Nome-$stamp.utrace",'-CRPerfil5')}
$proc=Start-Process $exe -ArgumentList $opts -WindowStyle Hidden -PassThru
"PID $($proc.Id) $log"
if($Modo -eq 'E4_Jogo'){
while(!$proc.WaitForExit(1000)){
 $mem=nvidia-smi.exe --query-gpu=timestamp,memory.used,utilization.gpu --format=csv,noheader,nounits
 if($mem){Add-Content ([IO.Path]::ChangeExtension($log,'.csv')) $mem}
}
}else{$proc.WaitForExit()}
Select-String -LiteralPath $log -Pattern 'E5 |CR_R2 (PASS|FAIL|MEDIDA)|Fatal error|Ensure condition|: Error: (?!Condition)'|Select-Object -Last 7|ForEach-Object Line
if($proc.ExitCode -ne 0 -or !(Select-String -LiteralPath $log -SimpleMatch 'CR_R2 PASS' -Quiet)){throw 'Teste falhou'}

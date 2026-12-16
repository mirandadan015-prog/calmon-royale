param([ValidateSet('Antes','Grade','A','B','C','D','Pacote','MontarB','MontarC','MontarD','RedeD','Final','IA2','IA3','IA4','E3_02','E3_03','E3_04','E3_05','E3_Rede','E4_Gerar','E4_05','E4_Vistas','E4_Rede','E4_Final','E4_Nav','E4_Arte','E4_Tempo','E4_Jogo')][string]$Parte='Antes')
$ErrorActionPreference='Stop'
$raiz='E:\UnrealProjetos'
$g=$PSScriptRoot
$ue='C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe'
if(Get-Process -Name UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Editor aberto'}
$log="$g\PIE-$Parte-$(Get-Date -Format yyyyMMdd-HHmmss).log"
$opcoes=@("$raiz\LyraStarterGame.uproject",'/CalmonRoyale/Maps/L_MiguelCalmon',"-CRRealismo=$Parte",'-NoSound','-NoSplash','-NoP4','-NoLiveCoding','-Unattended','-NoAutoSave','-RenderOffscreen','-windowed','-ResX=1920','-ResY=1080','-AutoStreamPlayInEditor=false','-ExecCmds="PixelStreaming2.Editor.AutoStreamPIE 0,t.MaxFPS 0"','-NoRestoreOpenAssetTabs',"-abslog=$log")
if($Parte -like 'E4_*'){
    $opcoes+='-DisablePlugins=SemanticSearch'
    if($Parte -ne 'E4_Gerar'){$opcoes[1]='/CalmonRoyale/Maps/L_Calmon_Pontos'}
    if($Parte -eq 'E4_Jogo'){$opcoes[1]='-game';$opcoes+='-NoScreenMessages';$opcoes+='-ini:Engine:[/Script/Engine.Engine]:bEnableOnScreenDebugMessages=False';$opcoes=$opcoes -replace 't.MaxFPS 0','t.MaxFPS 0,DisableAllScreenMessages'}
    if($Parte -in 'E4_Final','E4_Tempo'){$opcoes=@($opcoes|Where-Object {$_ -ne '/CalmonRoyale/Maps/L_Calmon_Pontos'})}
}
$previas=Get-ChildItem -LiteralPath "$raiz\CalmonRoyale_Fontes\Prints" -Filter "$($Parte)_*.png"
if($previas){
  $bak="E:\CalmonRoyale_Backups\Capturas-$Parte-$(Get-Date -Format yyyyMMdd-HHmmss)"
  New-Item -ItemType Directory -Path $bak|Out-Null
  foreach($foto in $previas){Copy-Item -LiteralPath $foto.FullName -Destination $bak}
}
$proc=Start-Process -FilePath $ue -ArgumentList $opcoes -PassThru -WindowStyle Hidden
"PID $($proc.Id) LOG $log"
if($Parte -in 'Antes','A','B','C','D','Final','E3_04','E3_05','E4_05','E4_Final','E4_Jogo'){
  $csv=[IO.Path]::ChangeExtension($log,'.csv')
  while(!$proc.WaitForExit(1000)){
      $vram=nvidia-smi.exe --query-gpu=timestamp,memory.used,utilization.gpu --format=csv,noheader,nounits
      if($vram){Add-Content -LiteralPath $csv -Value $vram}
  }
}else{$proc.WaitForExit()}
"UE $($proc.ExitCode)"
Select-String -LiteralPath $log -Pattern 'CR_R2|CR_FLUXO|: Error:|Fatal error|Assertion failed|Ensure condition failed' | Select-Object -Last 35 | ForEach-Object Line
if($proc.ExitCode -ne 0 -or !(Select-String -LiteralPath $log -SimpleMatch 'CR_R2 PASS' -Quiet)){throw 'Não confirmou o teste'}

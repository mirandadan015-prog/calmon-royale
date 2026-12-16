param([ValidateSet('Antes','Grade','A','B','C','D','Pacote','MontarB','MontarC','MontarD','RedeD','Final')][string]$Parte='Antes')
$ErrorActionPreference='Stop'
$raiz='E:\UnrealProjetos'
$g=$PSScriptRoot
$ue='C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe'
if(Get-Process -Name UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Editor aberto'}
$log="$g\PIE-$Parte-$(Get-Date -Format yyyyMMdd-HHmmss).log"
$opcoes=@("$raiz\LyraStarterGame.uproject",'/CalmonRoyale/Maps/L_MiguelCalmon',"-CRRealismo=$Parte",'-NoSound','-NoSplash','-NoP4','-NoLiveCoding','-Unattended','-NoAutoSave','-RenderOffscreen','-windowed','-ResX=1920','-ResY=1080','-AutoStreamPlayInEditor=false','-ExecCmds="PixelStreaming2.Editor.AutoStreamPIE 0,t.MaxFPS 0"','-NoRestoreOpenAssetTabs',"-abslog=$log")
$previas=Get-ChildItem -LiteralPath "$raiz\CalmonRoyale_Fontes\Prints" -Filter "$($Parte)_*.png"
if($previas){
  $bak="E:\CalmonRoyale_Backups\Capturas-$Parte-$(Get-Date -Format yyyyMMdd-HHmmss)"
  New-Item -ItemType Directory -Path $bak|Out-Null
  foreach($foto in $previas){Copy-Item -LiteralPath $foto.FullName -Destination $bak}
}
$proc=Start-Process -FilePath $ue -ArgumentList $opcoes -PassThru -WindowStyle Hidden
"PID $($proc.Id) LOG $log"
if($Parte -in 'Antes','A','B','C','D','Final'){
  $csv=[IO.Path]::ChangeExtension($log,'.csv')
  while(!$proc.WaitForExit(1000)){
      $vram=nvidia-smi.exe --query-gpu=timestamp,memory.used,utilization.gpu --format=csv,noheader,nounits
      if($vram){Add-Content -LiteralPath $csv -Value $vram}
  }
}else{$proc.WaitForExit()}
"UE $($proc.ExitCode)"
Select-String -LiteralPath $log -Pattern 'CR_R2|CR_FLUXO|: Error:|Fatal error|Assertion failed|Ensure condition failed' | Select-Object -Last 35 | ForEach-Object Line
if($proc.ExitCode -ne 0 -or !(Select-String -LiteralPath $log -SimpleMatch 'CR_R2 PASS' -Quiet)){throw 'Não confirmou o teste'}

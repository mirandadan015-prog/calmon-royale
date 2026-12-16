param([ValidateSet('A','B','C','D')][string]$Parte='A')
$ErrorActionPreference='Stop'
$ue='C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe'
$p='E:\UnrealProjetos'
$c="$p\Plugins\GameFeatures\CalmonRoyale"
if(Get-Process -Name UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Feche o editor para gerar os HLODs.'}
$stamp=Get-Date -Format yyyyMMdd-HHmmss
$copias="E:\CalmonRoyale_Backups\HLOD-$Parte-$stamp"
New-Item -ItemType Directory -Path $copias | Out-Null
foreach($nome in 'Maps','__ExternalActors__','__ExternalObjects__','Cidade'){
    if(Test-Path -LiteralPath "$c\Content\$nome"){
        Copy-Item -LiteralPath "$c\Content\$nome" -Destination $copias -Recurse
    }
}
$log="$PSScriptRoot\HLOD-$Parte-$stamp.log"
$argsUE=@("$p\LyraStarterGame.uproject",'/CalmonRoyale/Maps/L_MiguelCalmon','-run=WorldPartitionBuilderCommandlet','-Builder=WorldPartitionHLODsBuilder','-SetupHLODs','-BuildHLODs','-AllowCommandletRendering','-Unattended','-NoSplash','-NoLiveCoding','-NoP4','-SCCProvider=None','-RenderOffscreen','-NoSound',"-abslog=$log")
$proc=Start-Process -FilePath $ue -ArgumentList $argsUE -WindowStyle Hidden -PassThru
$proc.WaitForExit()
"Gerador UE $($proc.ExitCode)"
Select-String -LiteralPath $log -Pattern 'HLODsBuilder|Error:|Fatal error|Failure|Success -' | Select-Object -Last 12 | ForEach-Object Line
if($proc.ExitCode -ne 0 -or (Select-String -LiteralPath $log -Pattern 'Fatal error|: Error:' -Quiet)){throw 'Falha na geração dos HLODs'}

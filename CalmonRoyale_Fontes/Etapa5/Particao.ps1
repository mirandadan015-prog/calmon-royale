param([switch]$Principal)
$ErrorActionPreference='Stop'
$p='E:\UnrealProjetos';$plugin="$p\Plugins\GameFeatures\CalmonRoyale\Content"
$ue='C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe'
if(Get-Process UnrealEditor* -ErrorAction SilentlyContinue){throw 'Editor aberto'}
$map='/CalmonRoyale/Maps/L_Calmon_Pontos'
$bk="E:\CalmonRoyale_Backups\WPVisual-$(Get-Date -Format yyyyMMdd-HHmmss)"
New-Item -ItemType Directory -Path $bk |Out-Null
Copy-Item "$plugin\Maps\L_Calmon_Pontos.umap" -Destination $bk
function ExecutarConstrutor([string]$etapa,[string[]]$opt){
 $log="$p\CalmonRoyale_Fontes\Realismo\PIE-E5_$etapa-$(Get-Date -Format yyyyMMdd-HHmmss).log"
 $op=@("$p\LyraStarterGame.uproject")+$opt+@('-AllowCommandletRendering','-Unattended','-NoSplash','-NoLiveCoding','-NoP4','-SCCProvider=None','-RenderOffscreen','-NoSound','-DisablePlugins=SemanticSearch',"-abslog=$log")
 $t=Start-Process -FilePath $ue -ArgumentList $op -PassThru -WindowStyle Hidden
 $t.WaitForExit()
 Select-String -Path $log -Pattern 'WorldPartitionConvertCommandlet:|HLODsBuilder|: Error: (?!Condition)|Success -|Fatal error'|Select-Object -Last 6|ForEach-Object Line
 if($t.ExitCode -ne 0){throw "Erro em $etapa"}
}
if(!$Principal -and (Test-Path "$plugin\Maps\L_Calmon_Pontos_WP.umap")){throw 'Cópia existente'}
$opts=@('-run=WorldPartitionConvertCommandlet',$map)
if(!$Principal){$opts+='-ConversionSuffix'}
ExecutarConstrutor 'Conversao' $opts
if(!$Principal){$map+='_WP'}
ExecutarConstrutor 'HLOD' @($map,'-run=WorldPartitionBuilderCommandlet','-Builder=WorldPartitionHLODsBuilder','-SetupHLODs','-BuildHLODs')

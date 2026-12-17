param([string]$Nome,[string]$Modo='E4_Jogo',[int]$Nivel=1,[switch]$Perfil,[switch]$Anterior,[int]$Altura=1080)
$ErrorActionPreference='Stop'
$raiz='E:\UnrealProjetos';$dir=$PSScriptRoot;$g="$raiz\CalmonRoyale_Fontes\Realismo"
if(Get-Process UnrealEditor* -ErrorAction SilentlyContinue){throw 'Feche o editor'}
$stamp=Get-Date -Format yyyyMMdd-HHmmss
$log="$g\PIE-$Nome-$stamp.log"
$exe='C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe'
$flag=if($Modo -in 'E4_Jogo','E4_Tempo'){'-game'}else{'/CalmonRoyale/Maps/L_Calmon_Pontos'}
$largura=[int]($Altura*16/9)
$opts=@("$raiz\LyraStarterGame.uproject",$flag,"-CRRealismo=$Modo","-E5Rotulo=$Nome","-CRNivel=$Nivel",'-CRQuadros=120','-NoSound','-NoSplash','-NoP4','-NoLiveCoding','-Unattended','-NoAutoSave','-RenderOffscreen','-windowed',"-ResX=$largura","-ResY=$Altura","-CRAlturaHUD=$Altura",'-NoRestoreOpenAssetTabs','-DisablePlugins=SemanticSearch','-NoScreenMessages','-ini:Engine:[/Script/Engine.Engine]:bEnableOnScreenDebugMessages=False','-ExecCmds="PixelStreaming2.Editor.AutoStreamPIE 0,t.MaxFPS 0,DisableAllScreenMessages"',"-abslog=$log")
if($Nome -like 'E6_*'){$opts+='-E6Teste'}
if($Nome -like "*Ocaso*"){$opts+="-E5Entardecer"}
if($Anterior){$opts+='-CRHUDAnterior'}
if($Perfil){$null=New-Item -ItemType Directory -Force -Path "$dir\Caches";$opts+=@('-trace=cpu,gpu,frame,bookmark',"-tracefile=$dir\Caches\$Nome-$stamp.utrace",'-CRPerfil5')}
$proc=Start-Process $exe -ArgumentList $opts -WindowStyle Hidden -PassThru
"PID $($proc.Id) $log"
if($Modo -in 'E4_Jogo','E4_Tempo'){
if(!("TelemetriaCalmon" -as [type])){Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public static class TelemetriaCalmon {
    [StructLayout(LayoutKind.Sequential)] public struct Mem {public ulong total,livre,usada;}
    [StructLayout(LayoutKind.Sequential)] public struct Util {public uint gpu,mem;}
    [DllImport("nvml.dll")] static extern int nvmlInit_v2();
    [DllImport("nvml.dll")] static extern int nvmlDeviceGetHandleByIndex_v2(uint i,out IntPtr d);
    [DllImport("nvml.dll")] static extern int nvmlDeviceGetMemoryInfo(IntPtr d,out Mem m);
    [DllImport("nvml.dll")] static extern int nvmlDeviceGetUtilizationRates(IntPtr d,out Util u);
    [DllImport("nvml.dll")] public static extern int nvmlShutdown();
    static IntPtr device;
    public static bool Begin(){return nvmlInit_v2()==0 && nvmlDeviceGetHandleByIndex_v2(0,out device)==0;}
    public static string Read(){
        Mem m;Util u;
        if(nvmlDeviceGetMemoryInfo(device,out m)!=0 || nvmlDeviceGetUtilizationRates(device,out u)!=0)throw new InvalidOperationException();
        return DateTime.Now.ToString("yyyy'/'MM'/'dd HH:mm:ss.fff")+", "+(m.usada/1048576)+", "+u.gpu;
    }
}
"@
}
if(![TelemetriaCalmon]::Begin()){throw "NVML"}
try{
while(!$proc.WaitForExit(500)){
 Add-Content ([IO.Path]::ChangeExtension($log,'.csv')) ([TelemetriaCalmon]::Read())
}
}finally{[void][TelemetriaCalmon]::nvmlShutdown()}
}else{$proc.WaitForExit()}
Select-String -LiteralPath $log -Pattern 'E6 |CR_R2 (PASS|FAIL|MEDIDA)|Fatal error|Ensure condition|: Error: (?!Condition)'|Select-Object -Last 7|ForEach-Object Line
if($proc.ExitCode -ne 0 -or !(Select-String -LiteralPath $log -SimpleMatch 'CR_R2 PASS' -Quiet)){throw 'Teste falhou'}

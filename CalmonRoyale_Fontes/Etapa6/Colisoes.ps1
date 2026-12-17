$ErrorActionPreference="Stop"
$log=Get-ChildItem "$PSScriptRoot\..\Realismo\PIE-E6_F3-*.log"|Sort-Object LastWriteTime|Select-Object -Last 1
$rows=foreach($line in Get-Content $log.FullName){
 if($line -match 'E6 COL (\S+) (\d+) nativa=(\d+) adicional=(\d+)'){
 [pscustomobject]@{Tipo=$Matches[1];Instancias=$Matches[2];Nativa=$Matches[3];Adicional=$Matches[4];SemBloqueio=[int]$Matches[2]-[int]$Matches[3]-[int]$Matches[4]}
 }}
if(!$rows){throw "Nenhum registro"}
$rows|Export-Csv "$PSScriptRoot\Colisoes.csv" -Delimiter ';' -NoTypeInformation -Encoding utf8

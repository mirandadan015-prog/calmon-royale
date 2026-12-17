$linhas=foreach($log in Get-ChildItem "$g\PIE-E6*.log" -File |Sort-Object LastWriteTime){
 $t=Get-Content -LiteralPath $log.FullName -Raw
 if($t -notmatch 'CR_R2 PASS'){continue}
 $fps=[regex]::Match($t,'CR_R2 MEDIDA .*? (\d+x\d+) frames=(\d+) segundos=([\d.]+) fps=([\d.]+) picoMiB=([\d.]+).*?tela=([\d.]+) vivos=(\d+)')
 $low=[regex]::Match($t,'E5 quadros=\d+ minimo=([\d.]+) p1=([\d.]+)')
 if($fps.Success -and $low.Success){
   $v=$fps.Groups
   [pscustomobject]@{Teste=$log.BaseName;Nivel=[regex]::Match($t,'-CRNivel=(\d)').Groups[1].Value;PlacaMiB=(Get-Content ([IO.Path]::ChangeExtension($log.FullName,'.csv'))|ForEach-Object {[int]($_.Split(',')[1])}|Measure-Object -Maximum).Maximum;Saida=$v[1].Value;Quadros=$v[2].Value;Segundos=$v[3].Value;MediaFPS=$v[4].Value;PiorFPS=$low.Groups[1].Value;Percentil1=$low.Groups[2].Value;PicoMiB=$v[5].Value;Escala=$v[6].Value;Vivos=$v[7].Value}
 }
}
$linhas|Export-Csv "$e6\Medidas.csv" -NoTypeInformation -Delimiter ';' -Encoding UTF8BOM
$linhas|Format-Table Teste,Nivel,PlacaMiB,MediaFPS,PiorFPS,Percentil1,Vivos

$ErrorActionPreference='Stop'
$out="$PSScriptRoot\osm_extensao.xml"
if(Test-Path $out){throw "Dados existentes"}
$q='[out:xml][timeout:65];(way["highway"](-11.43630,-40.60151,-11.41810,-40.58308);way["building"](-11.43630,-40.60151,-11.41810,-40.58308);nwr["amenity"](-11.43630,-40.60151,-11.41810,-40.58308);way["landuse"](-11.43630,-40.60151,-11.41810,-40.58308);way["natural"="water"](-11.43630,-40.60151,-11.41810,-40.58308);way["leisure"](-11.43630,-40.60151,-11.41810,-40.58308););(._;>;);out body;'
$uri='https://overpass-api.de/api/interpreter'
$doc=Invoke-WebRequest -Uri $uri -Method Post -Body @{data=$q} -UserAgent "CalmonRoyale-Map/5.2" -TimeoutSec 90
$xml=[xml]$(if($doc.Content -is [byte[]]){[Text.Encoding]::UTF8.GetString($doc.Content)}else{$doc.Content})
if($xml.osm.way.Count -lt 50 -or $xml.osm.remark){throw 'Sem dados suficientes'}
$xml.Save($out)
$xml.osm.way.Count

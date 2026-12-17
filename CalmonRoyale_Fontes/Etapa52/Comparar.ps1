$ErrorActionPreference='Stop'
Add-Type -AssemblyName PresentationCore
$f=Split-Path $PSScriptRoot
$dir="$f\Prints"
function LerTelaCalmon([string]$nome){
    return [Windows.Media.Imaging.BitmapFrame]::Create([uri]$nome,[Windows.Media.Imaging.BitmapCreateOptions]::IgnoreColorProfile,[Windows.Media.Imaging.BitmapCacheOption]::OnLoad)
}
$v=[Windows.Media.DrawingVisual]::new();$dc=$v.RenderOpen()
$dc.DrawRectangle([Windows.Media.SolidColorBrush]::new([Windows.Media.Color]::FromRgb(12,24,28)),$null,[Windows.Rect]::new(0,0,1976,2474))
function EscreverCalmon([string]$nome,$x,$y,$tam,$cor){
  $texto=[Windows.Media.FormattedText]::new($nome,[Globalization.CultureInfo]::GetCultureInfo('pt-BR'),[Windows.FlowDirection]::LeftToRight,[Windows.Media.Typeface]::new('Segoe UI Semibold'),$tam,$cor,1)
  $dc.DrawText($texto,[Windows.Point]::new($x,$y))
}
$ouro=[Windows.Media.SolidColorBrush]::new([Windows.Media.Color]::FromRgb(232,187,100))
EscreverCalmon 'CALMON ROYALE    /    MIGUEL CALMON, BA' 22 13 25 $ouro
EscreverCalmon '5.2     •     MAPA DE 2 × 2 KM' 1580 14 23 $ouro
EscreverCalmon 'Antes' 22 48 33 ([Windows.Media.Brushes]::White)
EscreverCalmon 'Depois' 995 48 33 ([Windows.Media.Brushes]::White)
$k='Sitio','Roca','Acude','Leste'
$nomes='01    Sítio','02    Roça de milho','03    Açude','04    Leste do Casarão'
for($i=0;$i -lt 4;$i++){
    $y=94+590*$i
    EscreverCalmon $nomes[$i] 22 $y 24 $ouro
    $orig=LerTelaCalmon "$dir\E52_Antes_$($k[$i]).png"
    $nova=LerTelaCalmon "$dir\E52_$($k[$i]).png"
    if($orig.PixelWidth -ne 1920 -or $nova.PixelWidth -ne 1920 -or $orig.PixelHeight -ne 1080 -or $nova.PixelHeight -ne 1080){throw 'Resolução'}
    $dc.DrawImage($orig,[Windows.Rect]::new(20,($y+37),960,540))
    $dc.DrawImage($nova,[Windows.Rect]::new(996,($y+37),960,540))
}
$dc.Close()
$bm=[Windows.Media.Imaging.RenderTargetBitmap]::new(1976,2474,96,96,[Windows.Media.PixelFormats]::Pbgra32)
$bm.Render($v)
$enc=[Windows.Media.Imaging.PngBitmapEncoder]::new()
$enc.Frames.Add([Windows.Media.Imaging.BitmapFrame]::Create($bm))
$file=[IO.File]::Create("$dir\E52_Antes_Depois.png")
try{$enc.Save($file)}finally{$file.Dispose()}

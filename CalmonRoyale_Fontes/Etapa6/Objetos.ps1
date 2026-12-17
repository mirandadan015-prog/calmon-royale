$ErrorActionPreference='Stop'
Add-Type -AssemblyName PresentationCore
$f=Split-Path $PSScriptRoot
$dir="$f\Prints"
function LerTelaCalmon([string]$nome){
    return [Windows.Media.Imaging.BitmapFrame]::Create([uri]$nome,[Windows.Media.Imaging.BitmapCreateOptions]::IgnoreColorProfile,[Windows.Media.Imaging.BitmapCacheOption]::OnLoad)
}
$v=[Windows.Media.DrawingVisual]::new();$dc=$v.RenderOpen()
$dc.DrawRectangle([Windows.Media.SolidColorBrush]::new([Windows.Media.Color]::FromRgb(12,24,28)),$null,[Windows.Rect]::new(0,0,1078,5888))
function EscreverCalmon([string]$nome,$x,$y,$tam,$cor){
  $texto=[Windows.Media.FormattedText]::new($nome,[Globalization.CultureInfo]::GetCultureInfo('pt-BR'),[Windows.FlowDirection]::LeftToRight,[Windows.Media.Typeface]::new('Segoe UI Semibold'),$tam,$cor,1)
  $dc.DrawText($texto,[Windows.Point]::new($x,$y))
}
$ouro=[Windows.Media.SolidColorBrush]::new([Windows.Media.Color]::FromRgb(232,187,100))
EscreverCalmon 'CALMON ROYALE    /    ETAPA 6' 22 14 23 $ouro
EscreverCalmon 'OBJETOS E MORADIAS' 545 14 22 $ouro
EscreverCalmon 'Antes' 22 49 29 ([Windows.Media.Brushes]::White)
EscreverCalmon 'Depois' 545 49 29 ([Windows.Media.Brushes]::White)
$lista='[["Basquete","Prints/E6_F5_00_Antes.png","Prints/E6_F5_00_Depois.png"],["Parquinho","Prints/E6_F5_01_Antes.png","Prints/E6_F5_01_Depois.png"],["Mandacaru","Prints/E6_F5_02_Antes.png","Prints/E6_F5_02_Depois.png"],["Xique-xique","Prints/E6_F5_03_Antes.png","Prints/E6_F5_03_Depois.png"],["Mourões e arame","Prints/E6_F5_04_Antes.png","Prints/E6_F5_04_Depois.png"],["Carro","Prints/E6_F5_05_Antes.png","Prints/E6_F5_05_Depois.png"],["Mototáxi","Prints/E6_F5_06_Antes.png","Prints/E6_F5_06_Depois.png"],["Bicicleta","Prints/E6_F5_07_Antes.png","Prints/E6_F5_07_Depois.png"],["Banco","Prints/E6_F5_08_Antes.png","Prints/E6_F5_08_Depois.png"],["Poste","Prints/E6_F5_09_Antes.png","Prints/E6_F5_09_Depois.png"],["Placa","Prints/E6_F5_10_Antes.png","Prints/E6_F5_10_Depois.png"],["Lixeira","Prints/E6_F5_11_Antes.png","Prints/E6_F5_11_Depois.png"],["Caixa de água","Prints/E6_F5_12_Antes.png","Prints/E6_F5_12_Depois.png"],["Cisterna","Prints/E6_F5_13_Antes.png","Prints/E6_F5_13_Depois.png"],["Feira livre","Prints/E6_F5_14_Antes.png","Prints/E6_F5_14_Depois.png"],["Fachadas distantes","Prints/E6_F5_15_Antes.png","Prints/E6_F5_15_Depois.png"],["Quintal","Prints/E6_F5_16_Antes.png","Prints/E6_F5_16_Depois.png"]]' | ConvertFrom-Json
for($i=0;$i -lt 17;$i++){
 $y=100+339*$i
 EscreverCalmon ('{0:00}    {1}' -f ($i+1),$lista[$i][0]) 22 $y 21 $ouro
 for($j=0;$j -lt 2;$j++){
  $foto=LerTelaCalmon (Join-Path $f $lista[$i][$j+1])
  $scale=[Math]::Min(512.0/$foto.PixelWidth,288.0/$foto.PixelHeight)
  $tw=$scale*$foto.PixelWidth
  $th=$scale*$foto.PixelHeight
  $dc.DrawImage($foto,[Windows.Rect]::new((20+525*$j+(512-$tw)*.5),($y+35+(288-$th)*.5),$tw,$th))
 }
}
$dc.Close()
$bm=[Windows.Media.Imaging.RenderTargetBitmap]::new(1078,5888,96,96,[Windows.Media.PixelFormats]::Pbgra32)
$bm.Render($v)
$enc=[Windows.Media.Imaging.PngBitmapEncoder]::new()
$enc.Frames.Add([Windows.Media.Imaging.BitmapFrame]::Create($bm))
$file=[IO.File]::Create("$dir\E6_Objetos_Antes_Depois.png")
try{$enc.Save($file)}finally{$file.Dispose()}

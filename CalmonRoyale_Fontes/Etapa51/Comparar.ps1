param([string]$Base='E51_HUD_Eliminacao')
$ErrorActionPreference='Stop'
Add-Type -AssemblyName PresentationCore
$f=Split-Path $PSScriptRoot
$dir="$f\Prints"
function LerTelaCalmon([string]$nome){
    return [Windows.Media.Imaging.BitmapFrame]::Create([uri]$nome,[Windows.Media.Imaging.BitmapCreateOptions]::IgnoreColorProfile,[Windows.Media.Imaging.BitmapCacheOption]::OnLoad)
}
$ref=LerTelaCalmon "$f\Etapa5\Referencia_HUD.png"
$game=LerTelaCalmon "$dir\$Base.png"
if($game.PixelWidth -ne 1920 -or $game.PixelHeight -ne 1080){throw 'Tamanho de partida'}
$h=[int][math]::Round(1920*$ref.PixelHeight/$ref.PixelWidth)
$v=[Windows.Media.DrawingVisual]::new();$dc=$v.RenderOpen()
$dc.DrawImage($ref,[Windows.Rect]::new(0,0,1920,$h))
$dc.DrawImage($game,[Windows.Rect]::new(0,$h,1920,1080))
$dc.Close()
$bm=[Windows.Media.Imaging.RenderTargetBitmap]::new(1920,($h+1080),96,96,[Windows.Media.PixelFormats]::Pbgra32)
$bm.Render($v)
$enc=[Windows.Media.Imaging.PngBitmapEncoder]::new()
$enc.Frames.Add([Windows.Media.Imaging.BitmapFrame]::Create($bm))
$file=[IO.File]::Create("$dir\E51_HUD_Comparacao.png")
try{$enc.Save($file)}finally{$file.Dispose()}
"Referência e captura completa, 1920 x $($h+1080)"

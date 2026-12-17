$ErrorActionPreference='Stop'
Add-Type -AssemblyName PresentationCore
$f=Split-Path $PSScriptRoot
$dir="$f\Prints"
function LerTelaCalmon([string]$nome){
    return [Windows.Media.Imaging.BitmapFrame]::Create([uri]$nome,[Windows.Media.Imaging.BitmapCreateOptions]::IgnoreColorProfile,[Windows.Media.Imaging.BitmapCacheOption]::OnLoad)
}
$v=[Windows.Media.DrawingVisual]::new();$dc=$v.RenderOpen()
$dc.DrawRectangle([Windows.Media.SolidColorBrush]::new([Windows.Media.Color]::FromRgb(12,24,28)),$null,[Windows.Rect]::new(0,0,1334,6701))
function EscreverCalmon([string]$nome,$x,$y,$tam,$cor){
  $texto=[Windows.Media.FormattedText]::new($nome,[Globalization.CultureInfo]::GetCultureInfo('pt-BR'),[Windows.FlowDirection]::LeftToRight,[Windows.Media.Typeface]::new('Segoe UI Semibold'),$tam,$cor,1)
  $dc.DrawText($texto,[Windows.Point]::new($x,$y))
}
$ouro=[Windows.Media.SolidColorBrush]::new([Windows.Media.Color]::FromRgb(232,187,100))
EscreverCalmon 'CALMON ROYALE    /    ETAPA 6' 22 14 23 $ouro
EscreverCalmon 'RELATOS DOS JOGADORES' 673 14 22 $ouro
EscreverCalmon 'Antes' 22 49 29 ([Windows.Media.Brushes]::White)
EscreverCalmon 'Depois' 673 49 29 ([Windows.Media.Brushes]::White)
$lista='[["Traçado até o destino","Etapa6/Feedback/img01.webp","Prints/E6_Mapa_Rota.png"],["Câmera sob o coreto","Etapa6/Feedback/img02.webp","Prints/E6_F3_Coreto.png"],["Tabela, aro e rede","Etapa6/Feedback/img03.webp","Prints/E6_F5_00_Depois.png"],["Postura com a pistola","Etapa6/Feedback/img04.png","Prints/E6_Anim_Mira_Pistola.png"],["Brinquedos da praça","Etapa6/Feedback/img05.webp","Prints/E6_F5_01_Depois.png"],["Queda sobre a cidade","Etapa6/Feedback/img06.webp","Prints/E6_Integrado_03_Paraquedas.png"],["Escolha de personagem","Etapa6/Feedback/img07.png","Prints/E6_Lobby_Personagens.png"],["Tiro sem dano no pátio","Etapa6/Feedback/img08.webp","Prints/E6_Espera_Tiro.png"],["Fila no guichê da rodoviária","Etapa6/Feedback/img09.webp","Prints/E6_Rodoviaria_Fila.png"],["Mandacaru com colisão","Etapa6/Feedback/img10.webp","Prints/E6_F5_02_Depois.png"],["Cerca com colisão","Etapa6/Feedback/img11.webp","Prints/E6_F5_04_Depois.png"],["Carro com carroceria e colisão","Etapa6/Feedback/img12.webp","Prints/E6_F5_05_Depois.png"],["Bicicleta","Etapa6/Feedback/img13.webp","Prints/E6_F5_07_Depois.png"],["Carro dirigível","Etapa6/Feedback/img14.webp","Prints/E6_Carro_Dirigindo.png"],["Mira com fuzil","Etapa6/Feedback/img15.webp","Prints/E6_Anim_Mira_Fuzil.png"],["Postura de descanso","Etapa6/Feedback/img16.webp","Prints/E6_Anim_Parado.png"]]' | ConvertFrom-Json
for($i=0;$i -lt 16;$i++){
 $y=100+411*$i
 EscreverCalmon ('{0:00}    {1}' -f ($i+1),$lista[$i][0]) 22 $y 21 $ouro
 for($j=0;$j -lt 2;$j++){
  $foto=LerTelaCalmon (Join-Path $f $lista[$i][$j+1])
  $scale=[Math]::Min(640.0/$foto.PixelWidth,360.0/$foto.PixelHeight)
  $tw=$scale*$foto.PixelWidth
  $th=$scale*$foto.PixelHeight
  $dc.DrawImage($foto,[Windows.Rect]::new((20+653*$j+(640-$tw)*.5),($y+35+(360-$th)*.5),$tw,$th))
 }
}
$dc.Close()
$bm=[Windows.Media.Imaging.RenderTargetBitmap]::new(1334,6701,96,96,[Windows.Media.PixelFormats]::Pbgra32)
$bm.Render($v)
$enc=[Windows.Media.Imaging.PngBitmapEncoder]::new()
$enc.Frames.Add([Windows.Media.Imaging.BitmapFrame]::Create($bm))
$file=[IO.File]::Create("$dir\E6_Antes_Depois.png")
try{$enc.Save($file)}finally{$file.Dispose()}

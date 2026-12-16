param([string]$Cenas='E5_Vistas',[string]$Partida='E5_Final3',[string]$Roupas='E5_Vestir')
$ErrorActionPreference='Stop'
Add-Type -AssemblyName PresentationCore,PresentationFramework
$dir=Join-Path (Split-Path $PSScriptRoot) 'Prints'
function CarregarTela([string]$nome){
 $fonte=if($nome -eq 'Conceito_Visual_Alvo'){"$PSScriptRoot\$nome.png"}else{"$dir\$nome.png"}
 if(!(Test-Path -LiteralPath $fonte)){throw $nome}
 return [Windows.Media.Imaging.BitmapFrame]::Create([uri]$fonte,[Windows.Media.Imaging.BitmapCreateOptions]::IgnoreColorProfile,[Windows.Media.Imaging.BitmapCacheOption]::OnLoad)
}
function CorTela([string]$s){return [Windows.Media.BrushConverter]::new().ConvertFromString($s)}
$ouro=CorTela '#F3BB59';$claro=CorTela '#F2F6EA';$verde=CorTela '#89ECD6';$fundo=CorTela '#081B25'
function EscreverTela($x,$y,[string]$frase,$tam,$cor){
 $txt=[Windows.Media.FormattedText]::new($frase,[Globalization.CultureInfo]::GetCultureInfo('pt-BR'),[Windows.FlowDirection]::LeftToRight,[Windows.Media.Typeface]::new('Segoe UI Semibold'),[double]$tam,$cor,1.0)
 $dc.DrawText($txt,[Windows.Point]::new($x,$y))
}
function MolduraTela($x,$y,$w,$h,[string]$nome,[string]$legenda,[string]$modo='inteiro'){
 $img=CarregarTela $nome
 $rec=[Windows.Rect]::new($x,$y,$w,$h)
 $dc.DrawRectangle((CorTela '#102C38'),[Windows.Media.Pen]::new((CorTela '#7C6945'),1),$rec)
 $dc.PushClip([Windows.Media.RectangleGeometry]::new($rec))
 $s=[Math]::Min($w/$img.PixelWidth,$h/$img.PixelHeight);$cx=.5;$cy=.5
 if($modo -eq 'mapa'){$s=$h/($img.PixelHeight*.873);$cx=.427;$cy=.507}
 if($modo -eq 'frente'){$s=[Math]::Max($w/$img.PixelWidth,$h/$img.PixelHeight)}
 $a=$s*$img.PixelWidth;$b=$s*$img.PixelHeight
 $dc.DrawImage($img,[Windows.Rect]::new($x+$w*.5-$cx*$a,$y+$h*.5-$cy*$b,$a,$b))
 $dc.Pop()
 EscreverTela $x ($y+$h+4) $legenda 17 $claro
}
function GravarTela($nome,$larg,$alt,[scriptblock]$conteudo){
 $v=[Windows.Media.DrawingVisual]::new();$dc=$v.RenderOpen()
 $dc.DrawRectangle($fundo,$null,[Windows.Rect]::new(0,0,$larg,$alt))
 & $conteudo
 $dc.Close()
 $bm=[Windows.Media.Imaging.RenderTargetBitmap]::new($larg,$alt,96,96,[Windows.Media.PixelFormats]::Pbgra32)
 $bm.Render($v)
 $enc=[Windows.Media.Imaging.PngBitmapEncoder]::new();$enc.Frames.Add([Windows.Media.Imaging.BitmapFrame]::Create($bm))
 $dest="$dir\$nome.png"
 if(Test-Path $dest){$cache=New-Item -ItemType Directory -Force -Path "$PSScriptRoot\Caches";Copy-Item $dest "$cache\$nome-$(Get-Date -Format yyyyMMdd-HHmmss).png"}
 $file=[IO.File]::Create($dest);try{$enc.Save($file)}finally{$file.Dispose()}
 "$nome $larg x $alt"
}
GravarTela 'E5_Painel_Jogo' 1536 1024 {
 EscreverTela 20 14 'CALMON ROYALE' 35 $ouro
 EscreverTela 352 24 'IMAGENS DA PARTIDA   /   ETAPA 5' 20 $claro
 EscreverTela 1240 25 'MIGUEL CALMON   •   BA' 18 $verde
 MolduraTela 16 84 438 398 'E5_Posicoes_Mapa' '01    Mapa de 2 × 2 km' 'mapa'
 MolduraTela 466 84 524 398 ($Cenas+'_14_Igreja') '02    Igreja Matriz' 'frente'
 MolduraTela 1002 84 518 398 ($Cenas+'_15_Casarao') '03    Casarão do Arroz' 'frente'
 MolduraTela 16 535 759 432 ($Partida+'_04_Minimapa') '04    Praça Lauro de Freitas'
 MolduraTela 787 535 733 432 ($Roupas+'_01_Pistolinha_Frente') '05    Guarda-Roupa'
}
if(Test-Path "$PSScriptRoot\Conceito_Visual_Alvo.png"){
 GravarTela 'E5_Comparacao_Conceito' 1536 2048 {
  $dc.DrawImage((CarregarTela 'Conceito_Visual_Alvo'),[Windows.Rect]::new(0,0,1536,1024))
  $dc.DrawImage((CarregarTela 'E5_Painel_Jogo'),[Windows.Rect]::new(0,1024,1536,1024))
 }
}
GravarTela 'E5_Baixo_Epico' 2560 836 {
 EscreverTela 24 10 'CALMON ROYALE    /    PRAÇA LAURO DE FREITAS' 30 $ouro
 MolduraTela 16 73 1253 705 'E5_Final0_05_Centro' 'BAIXO    /    Luz fixa'
 MolduraTela 1291 73 1253 705 'E5_Final3_05_Centro' 'ÉPICO    /    Luz dinâmica'
}

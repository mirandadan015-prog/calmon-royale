# Etapa 5 • Registro de produção
O backup Visual_20261216_01 contém 1.461 arquivos de conteúdo, 38 de código, 47 de configurações e 12 das etapas 3 e 4. No Git usei sincronização incremental para preservar o que já existia. A cópia exclui o valor de SecurityToken, fotos avulsas e cinco texturas fotográficas sem licença explícita de redistribuição, arquivos de trabalho e referências do Lyra. O script TRELLIS consulta a sessão, sem gravar a credencial. O primeiro envio foi d159f0b.

## Fase 0
A previsão de renovação da cota é para 17/12 às 13h. Em 16/12 a última tentativa já indicava falta de cota. Mantive seis personagens e prédios manuais. Separei o nome Vaqueiro do Sertão (IA), normalizei acentos em maiúsculas e substituí os painéis e o desenho desfocado por pedra, uma rosa dos ventos em mosaico e quatro canteiros.

O editor validou os seis nomes, e conferi o banner e o mosaico em imagem. As três rodadas controladas em 1080p chegaram à vitória com 30 participantes. As médias foram 42,62, 51,02 e 53,88 FPS, mínimos instantâneos de 16,09, 21,38 e 10,37. Escalonei o acompanhamento de trajetos, o corpo de referência e as decisões de bots distantes, com retorno do comportamento completo ao se aproximarem. A última média voltou ao intervalo da Etapa 4. A meta de 60/45 ainda não foi demonstrada. Os dados antigos não mediram mínimos. A tabela atualizada do usuário confirmou a Praça Redonda no OSM e a mudança do Casarão para sudeste. As alterações de mapa serão aplicadas nas Fases 8.5 e 8.6, depois da otimização.

## Fase 1
Defini escala, cores, superfícies e densidade no GuiaDeArte.md. As 15 imagens do quadro local foram verificadas. Na cópia do Git o guia usa JPG e remete às referências locais para as fotos.

## Fase 2
Gerei 43 mapas em 2K com campos periódicos de relevo. Fiz mestres para piso, paredes, vegetação rasteira e marcas de uso. Há 15 instâncias e um atlas de marcas aplicadas em superfícies finas. Misturei reboco e terra CC0 da biblioteca anterior com material procedural. Os 245 MB de fontes são reproduzíveis e ficam fora do Git por economia do LFS. O Unreal confirmou os materiais e a montagem das vias, Portal e Praça. O fluxo completo passou com média 52,15 e mínimo 26,21 FPS. As marcas de parede são aplicadas com os prédios na fase seguinte.

## Fase 3
Adicionei chanfros, grades, vitral, frisos, beirais, ripas e mobiliário. As paredes combinam marcas recortadas com tinta dos vértices. As vias receberam sarjetas, meio-fio, calçada, fiação, lixeiras, bancas e placas. Mantive os veículos já estacionados. A serra tem as camadas novas de solo e névoa anterior. Mantive oito variantes em vez de reduzir a seis para não trocar aberturas das 119 casas. O teste validou 18 malhas em 129 instâncias, acessos e fluxo até a vitória. Média 50,97 e mínimo 16,79 FPS. A inscrição CASARÃO DO ARROZ 1928 e quatro placas foram salvas posteriormente pelo teste Placas.

## Fase 4
Troquei oito malhas em 8.190 instâncias, com coroas de folhas recortadas, frondes, flores e troncos com caixa de colisão. O vento decai pela distância. O capim não colide e usa 36%, 64%, 82% e 100% de densidade, com cortes a 31, 64, 84 e 98 m. O limite de altura evita que seja cobertura de combate. A montagem e duas partidas passaram. Na segunda, o Unreal confirmou o nível Médio e a média foi 52,62 com mínimo de 17,92 FPS. A geometria é procedural local na mesma escala do Blender. O GitHub recusou o primeiro envio dos materiais por objetos LFS ausentes. O reenvio verificou os objetos dos dois commits e sincronizou até 9412876.

## Fase 5
O rebake em 2K no Blender reprojetou as faces nos UVs originais, com contraste localizado no rosto, faixa do boné regularizada e geração de normal, rugosidade e máscara de pele. A máscara controla a dispersão no material compartilhado. Não recuperei detalhes que não existem nas texturas originais e não redesenhei olhos e bocas por identidade. Mantive as quatro malhas já testadas na Etapa 3, de 6.192 a 9.952 triângulos no nível mais próximo, sem inflar a geometria para 20 mil. Usei tecido, couro e metal nas peças clássicas. Dois ensaios do catálogo validaram 14 nomes únicos, bots e salvamento. Corrigi a sobreposição do minimapa, a plataforma e a iluminação de prévia. O jogo direto passou com média de 51,89 e mínimo de 20,43 FPS.

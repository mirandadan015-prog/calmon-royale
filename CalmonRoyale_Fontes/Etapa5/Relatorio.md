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

## Fase 6
Baixo com TAA, luz fixa, AO simples, sombra convencional, limite de 1K por viés de mip. Médio, Alto e Épico com TSR, Lumen por software para iluminação indireta e reflexos, mapas de sombra virtuais, céu atmosférico, nuvens e névoa. Ajustei nitidez, ganho e contraste em vez de LUT externa. Sol progride de manhã até o fim da tarde em 510 segundos com altura mínima de 21°. Mantive escala interna de 60% no Médio. O atalho aceita 0, 1, 2 e 3, com padrão 1. Reduzi a intensidade da luz do provador. As quatro partidas completaram o fluxo de jogo e os logs registraram as opções solicitadas. Antes da otimização, médias de 52,52 / 51,89 / 50,78 / 53,57 FPS em ordem crescente de qualidade. O processamento da partida segue limitante.

## Fase 7
A nova referência chegou após a Fase 6. Substituí o percurso de manhã à tarde por 510 s de tarde dourada, com o sol de 31° a 21°, nuvens no Médio ou acima e um pouco menos de névoa. O provador usa uma luz de recorte quente, fundo escuro, plataforma circular com aro e botão dourado. A imagem original e o painel que a inclui ficam apenas no PC por falta de licença explícita para redistribuição da referência.

No mapa de seis pontos gerei uma cópia L_Calmon_Pontos_WP. A união das malhas dos grupos distantes parou no grupo 10 de 20 por falha do dispositivo gráfico D3D. O novo ensaio limitado à camada de instâncias gerou 10 de 10 com zero erros e 309 avisos. Mantive o mapa de jogo sem essa conversão, pois a versão parcial não acompanha os deslocamentos do novo mapa e poderia ficar incompleta. A cópia experimental fica no PC e o código de geração segue no Git.

No jogo direto em 1920 × 1080 usei stat unit, gpu e RHI e exportei os tempos do Unreal Insights. O arquivo bruto local em Caches tem 317 MB. Com as estatísticas na tela e 30 vivos, registrei 42,17 FPS no trecho de avião com o mapa, 52,06 no salto e pouso, 49,78 na praça, 51,24 no Casarão e 44,89 na simulação de zona de 25 m com imunidade. Não trouxe os 29 bots para dentro desse círculo. Os trechos incluem capturas. A janela contínua da praça deu média de 52,47 FPS, mínimo 16,95. A complexidade ficou em verde e a sobreposição em azul com detalhes verdes em folhas, contornos e roupas.

O Insights apontou 26,5 segundos acumulados nas consultas de apoio da animação ao solo entre várias tarefas. Limitei o ajuste dos pés a modelos próximos, mantive a animação paralela e controlei distâncias de corte, vento, sombra e instâncias por qualidade. A medição de memória da placa usa NVML em intervalos de cerca de meio segundo. Os dados brutos ficam locais. A tabela da Fase 8 apresenta a comparação final por nível.

Na primeira repetição a rodada terminou com um sobrevivente, mas o teste automático expirou na verificação de dano da zona. Separei o local dessa prova da disputa pelo item e o teste repetido completou as 22 etapas. Média de 54,95, mínimo de 16,29 FPS e pico da janela no motor de 2.265,4 MiB. O ganho em relação aos 51,89 FPS anteriores não atende às metas de 60 e 45. Mantive a versão jogável e continuei com os pedidos de mapa do usuário, preservando as medições e a pendência.

## Fase 8.5 • Praça Redonda
Usei o ponto confirmado L −297, N 287 para o marcador e o contorno das vias 407247759 e 916029274 para a rua e o parque. A via tem cerca de 58 m entre eixos opostos. A saída sudoeste segue a ligação da Rua Agnelo Matos com a Rua Secunda Rosa Santos. O nome oficial aparece menor no mapa M. Mantive o nome curto sem asterisco no minimapa e na chegada.

Modelei três coberturas octogonais com ripas, um mural de borboleta, cinco canteiros, agaves, brinquedo, tanque raso, postes, lixeiras e tampas. Distribuí 15 casas voltadas para a praça. Os veículos usam variações simplificadas do carro local. A foto orientou a composição, com alturas e detalhes estimados. Usei Nanite na praça e nas floreiras, três níveis de detalhe nas demais malhas novas, folhas com máscara, novas copas e flores nos pontos principais. Desenhei a carta de cima com as estradas e construções do jogo sobre vegetação e curvas de nível ilustrativas. Não é uma imagem de satélite nem um levantamento topográfico.

O teste de navegação passou nos sete pontos com 3.318 blocos navegáveis, 165 posições de coleta e 117 grupos de instâncias, incluindo o grupo global. A mesma ferramenta passou a carregar a carta e testar a navegação numa única sessão. A verificação de distribuição reserva uma primeira oportunidade de coleta por bairro antes de repetir os demais pontos.

As 15 vistas, os sete pousos controlados e a partida até a vitória passaram. O erro no alvo de teste da Praça Redonda foi de 28 cm. O Médio marcou 52,09 FPS de média e 14,37 de mínimo. A inspeção apontou um pilar na frente da borboleta e um poste em frente ao Casarão para corrigir na geração seguinte.

## Fase 8.6 • Posições confirmadas

O mapa agora mede 2 × 2 km e tem centro em L 350, N 200. A referência da câmera não foi usada como centro de prédio. Mantive as coordenadas já aprovadas da Rodoviária. Referências fornecidas pelo usuário e conversão aproximada em metros do roteiro.

| Local | Referência em latitude, longitude | Leste | Norte |
|---|---|---:|---:|
| Portal da Cidade | Posição anterior aproximada | 90 | 680 |
| Igreja Matriz | −11,4248 / −40,59432, câmera a 194° | 123 | 442 |
| Casarão do Arroz | −11,4340761 / −40,5863778 | 995 | −561 |
| Rodoviária | −11,42582 / −40,59292, câmera a 25° | 262 | 345 |
| Cruzeiro | −11,4203536 / −40,5980484 | −278 | 956 |
| Praça Lauro de Freitas | −11,42639 / −40,59554, câmera a 140° | 20 | 263 |
| Praça Redonda | −11,4264041 / −40,5982197 | −297 | 287 |

Mudei o grupo do Casarão com as 21 casas, itens, nome e placa. Retirei a indicação provisória. O endereço antigo ficou com vegetação e estrada rural sem rótulo. A ligação nova segue um caminho com 27 nós do OpenStreetMap simplificado até a entrada, com ajuste nos últimos metros e trecho rural inventado após o limite. São cerca de 1,37 km até a frente do prédio. Acrescentei cerca, casas esparsas e caatinga. No primeiro ensaio de dados identifiquei quatro itens da periferia antiga perto ou além do novo limite e dois das novas casas com coordenadas incorretas. Reposicionei os quatro e corrigi os depósitos das casas antes de salvar no Unreal.

Refiz o mapa, a previsão de pouso e os limites. A rota passa perto das bordas, o raio inicial cobre os cantos e os raios seguintes diminuem até zero. Mantive os tempos das seis zonas. Aproximei as cores da serra, suavizei as normais, incluí folhas ao fundo e afastei postes e pilares dos detalhes centrais. O editor registrou 4.810 blocos de navegação, sete pontos válidos, 121 grupos e 169 posições de coleta.

As duas partidas passaram. Os sete pousos de teste da primeira ficaram a até 34 cm do alvo. Corrigi a sobreposição da legenda de pouso com o nome da Praça Lauro e conferi o resultado em E5_Posicoes_Mapa. Depois de ajustar o filtro da iluminação indireta e a sincronização, o Médio deu 48,74 FPS de média e 26,70 de mínimo. O motor informou um teto de 60 FPS durante a sessão.

## Fase 8 • Teste final

### Desempenho em 1080p

| Nível | Média antes | Mínimo antes | Memória antes (GB) | Média final | Mínimo final | Memória final (GB) |
|---|---:|---:|---:|---:|---:|---:|
| Baixo | 52,52 | 20,88 | 2,14 | 105,20 | 69,41 | 2,31 |
| Médio | 51,89 | 14,83 | 2,70 | 89,30 | 56,55 | 2,90 |
| Alto | 50,78 | 10,52 | 2,80 | 73,78 | 50,47 | 2,97 |
| Épico | 53,57 | 16,68 | 2,93 | 60,45 | 48,40 | 3,24 |

As taxas estão em quadros por segundo. O “antes” corresponde ao fim da Fase 6 com seis locais. O “final” corresponde ao mapa de sete locais, com o horizonte revisado, no mesmo computador. Os pontos de vista foram definidos em relação à Praça Lauro de Freitas. As taxas vêm de uma amostra contínua de cerca de dez segundos após o pouso, com 30 participantes vivos, um personagem controlado pelo teste e 29 bots. O mínimo é o inverso do intervalo mais longo entre dois quadros consecutivos. O jogo foi aberto diretamente com saída 1920 × 1080, sem som, sem janela visível e com escala interna de 52%, 60%, 72% ou 83%. A memória é o pico de toda a placa na sessão de teste curto, em GB decimais, incluindo o uso de outros programas. Os valores exatos em MiB aparecem em [Desempenho.csv](Desempenho.csv).

No Médio, 895 quadros em 10,02 s, média de 89,30 e mínimo de 56,55. A placa atingiu 2.541 MiB durante a janela e 2.766 MiB no teste curto. As três metas foram atingidas nessa medição. Os números não representam um mínimo garantido durante uma partida inteira. Antes da revisão final da serra, o Médio já havia chegado a 87,62 de média, mas com um quadro a 29,36. A amostra final foi feita depois de retirar as folhas quadradas das encostas distantes e suavizar o fundo.

O maior ganho coincidiu com a mudança do limite de quadros. O motor aplicava o limite de bateria de 60 mesmo com a tomada conectada. Confirmei a alimentação pelo Windows e ajustei o atalho do jogo para solicitar até 120 depois do carregamento somente com energia externa. Não alterei o plano de energia, o limite de bateria do sistema nem o mapa antigo. Esse ajuste e a mudança de área influenciam a comparação. A melhoria inclui mais que a otimização gráfica.

### Verificações

As quatro partidas de teste percorreram saguão, voo, mapa, destino, salto, abertura automática, pouso, minimapa, coleta, kit, dano da zona, eliminação e vitória. Nessas partidas curtas houve imunidade temporária para manter os 30 vivos na medição e um fim controlado. A rota e o ponto de captura da praça foram padronizados. A partida longa usa sorteio normal, sem imunidade, tempo acelerado ou eliminações impostas.

A primeira abertura do teste longo não iniciou o acompanhamento por causa de uma condição do módulo. Encerrei somente o processo de teste sem janela, corrigi a condição e repeti. A primeira rodada acompanhada no Médio durou 8 min 31 s do início do voo até a vitória. Passou por seis zonas, com 30, 14, 10, 10, 7 e 6 vivos no início de cada etapa. O jogador automático ficou em 13º. Após a revisão final do fundo, repeti a rodada sem aceleração. Ela durou 8 min 28 s entre avião e resultado, com 30, 13, 10, 7, 6 e 4 vivos nas seis etapas e um sobrevivente no final. A placa atingiu 2.635 MiB, cerca de 2,76 GB, no acompanhamento da sessão longa.

Nas duas verificações em rede local, o cliente recebeu Homem de terno e o servidor recebeu Vaqueiro do Sertão (IA). O teste validou modelos ativos nas duas instâncias locais. Não testei sessão pública nem partida com trinta pessoas conectadas. No Guarda-Roupa confirmei 14 nomes únicos, as seis prévias de frente, costas e corrida, a seleção dos clássicos e o salvamento. O teste adicional abriu o menu de gestos, confirmou a comemoração e o forró e verificou o retorno à pose normal. Os testes acionaram as funções dos menus diretamente. Não houve validação manual de cada tecla.

Comparei 1.147 arquivos de L_MiguelCalmon com o backup, inclusive os atores externos. Todos coincidiram. O mapa inicial do editor e do jogo continua L_Calmon_Pontos.

### Referência e resultado

O painel reúne o conceito acima e capturas reais abaixo. Usei enquadramentos próximos do mapa, Igreja e Casarão, com cortes de margem para encaixar os quadros. A praça é do Épico e a prévia do personagem vem do Alto. Os arquivos individuais continuam inteiros. A iluminação dourada, sombras compridas, vitral, telhas, canteiros, quiosques, piso de pedra, placa de 1928, mapa pintado, azul escuro e detalhes dourados foram trazidos para o jogo. Na primeira revisão a exposição do provador clareava demais os rostos. Reduzi o brilho e conferi novamente as doze vistas. Mantive as posições confirmadas, o mosaico novo e um nome diferente para cada Vaqueiro.

A arte ainda tem copas mais naturais, mais volume de nuvens e flores, luz mais suave, pele, barba, tênis e tecidos mais definidos. Algumas superfícies e formas continuam simplificadas, principalmente à distância. Mantive os modelos, esqueletos e as referências de identidade existentes. As imagens dos rostos não continham detalhe suficiente para reproduzir o acabamento da referência. As três skins pendentes e os prédios por IA aguardam cota. O carregamento completo por regiões ficou pendente após a falha gráfica na camada combinada.

### Entrega e publicação

Veja a [galeria](../Galeria.html), a [comparação dos sete lugares](../Comparacao_Locais.html), o [guia de arte](GuiaDeArte.md) e os [créditos](../CREDITOS.md). Para abrir no PC de desenvolvimento, use Jogar-Calmon-Pontos.cmd. Sem argumento ele inicia no Médio. Os argumentos 0, 1, 2 e 3 selecionam Baixo, Médio, Alto e Épico.

Mantive o projeto fora do repositório e publiquei só na cópia privada. O histórico começa em d159f0b para as Etapas 3 e 4. As fases 0 a 7 ficaram em a8fee4f, 4753096, f476709, 9412876, d7b701b, bc6df98, d1d261c e 85d2452. Praça Redonda está em 50813ce e posições em 69ac17e. A Fase 8 reúne a verificação, as últimas correções, o relatório e a galeria. [Histórico e último envio](https://github.com/mirandadan015-prog/calmon-royale/commits/main/).

A cópia do GitHub usa JPG com qualidade 85. Mantive no computador as fotos, a referência original, a comparação que inclui essa referência, as fontes pesadas, as tentativas intermediárias de capturas da Fase 8, o rastreamento bruto e a conversão experimental. A galeria publicada aponta para o painel com o jogo. Nenhum novo login, compra ou aceite de termos foi feito.

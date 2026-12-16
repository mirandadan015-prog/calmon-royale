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

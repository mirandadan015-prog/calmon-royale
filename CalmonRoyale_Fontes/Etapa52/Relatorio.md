# Calmon Royale • Etapa 5.2

## Parte A • Campo e detalhes

O mapa de partida continua sendo L_Calmon_Pontos. Mantive L_MiguelCalmon e a cópia de World Partition. O backup anterior à edição está em E:\CalmonRoyale_Backups\Mapa_20261216_2100. Conferi os tamanhos e as contagens da cópia, inclusive os 1.648 arquivos de conteúdo do plugin.

- A caixa era o inventário de quem saía da partida. O novo baú tem tábuas, aros, fecho e rebites. A interação, o alcance e a ausência de colisão foram preservados.
- A chuva verde vinha do emissor NS_Heal do aviso de cura do Lyra. Desativei a lista de partículas na instância desse aviso apenas neste mundo. Apliquei o kit com a câmera da partida, conferi o consumo e comparei os pontos de vida. No primeiro ensaio, o estoque caiu de 3 para 2 e a vida subiu de 64,2 para 74,2. A captura de combate confirmou a visão livre.
- Reutilizei os mapas de cor, normal e oclusão/rugosidade das superfícies da Etapa 5. A primeira versão ainda saturava com a luz quente. A segunda combina terra, grama e cascalho em coordenadas de mundo, com variação de umidade, detalhe fino e redução de saturação. As trilhas entram na malha viária da Parte B.
- As touceiras têm lâminas em malha, com distância de exibição de 31, 64, 84 e 98 m e redução de densidade por nível. Há folhas individuais, pétalas, miolos e hastes nas jardineiras. A fachada recebe ocre mais frio e o desgaste do material de reboco. Variei a silhueta e as cores de três espécies, com maciços espaçados ao fundo.
- Os primeiros testes de montagem, enquadramentos e partida controlada com 29 bots passaram. A primeira medição no Médio a 1080p deu 88,88 FPS de média e 67,64 no pior quadro. As imagens do campo original foram registradas antes de aplicar as malhas. A imagem de detalhe do baú usa uma instância da mesma classe do jogo diante da câmera de teste.

O teste da versão refinada completou o fluxo com 30 participantes e 90,06 FPS de média. Houve um quadro de 32,20 FPS, abaixo dos 45 pedidos. O percentil de 1% foi 78,36, com pico da placa de 2.731 MiB na sessão. O kit passou de duas unidades para uma e a vida, de 97,2 para 100. Os logs do modo sem áudio incluem avisos do Lyra sobre TapIDs. Não alterei o áudio nem os assets do Lyra. Corrigi dois conflitos de nomes locais durante a compilação. Os arquivos de montagem e testes finais foram gerados com a compilação aprovada.

Na repetição, sem modificar o código ou a qualidade, obtive 90,18 FPS de média e 69,50 no pior quadro, com percentil de 1% de 80,69. A queda isolada não se repetiu e sua causa não foi determinada. As medições usam a mesma praça, câmera e saída 1920 × 1080, com escala interna de 60% do preset Médio.

## Parte B • Cidade e zona rural

### O que foi construído

A área jogável cobre 2 × 2 km. Há 259 vias do OpenStreetMap que cruzam o retângulo, incluindo segmentos sem nome. Conferi os identificadores depois de recortar e unir o XML local e a consulta da Overpass. São 42,38 km de linhas viárias e 61 ramais complementares ou acessos reaproveitados. Há 78 placas de ruas, calçadas, postes, fios, carros, 391 fachadas com toldo e 3.172 casas. A primeira montagem tinha 3.221 casas. A revisão dos acessos rurais mudou os lotes disponíveis. As 138 casas do mapa de partida anterior continuam no jogo, com 50 reposicionadas para liberar vias e áreas reservadas.

As ruas vêm do OSM. Há poucos contornos de edificações disponíveis. A maior parte dos lotes foi preenchida por geração procedural com as oito variantes da Etapa 5. Os edifícios não reproduzem imóveis individuais. Os 16 pontos secundários aparecem no mapa M, com nomes menores. O minimapa usa a mesma carta de 1.024 × 1.024. As sete referências principais, incluindo o nome oficial da Praça Redonda, foram mantidas.

| Referência | Como foi posicionada |
|---|---|
| Colégio Ação, Posto Falcão e Feira Livre | Áreas OSM 1152282098, 435647132 e 1152293174, com nomes do cadastro |
| Campo, quadra, cemitério e açudes | Geometrias OSM 916009066, 916034324, 407247793, 916048091 e 916048092 |
| Igreja evangélica | Próxima ao local de culto 916030189, com nome genérico e arquitetura ilustrativa |
| Saúde, oficina, torre de água, olaria e galpão | Lotes de jogo com nomes genéricos, sem atribuir endereços reais |
| Sítios e roças | Criação local em áreas livres, com dois sítios e uma roça identificados no mapa |

Os 17 sítios têm varanda, curral, cercado de arame, abrigo para criação, poço, cisterna, cata-vento, porteira e mata-burro. Reaproveitei um modelo de abrigo em duas escalas para o chiqueiro e o galinheiro. São 29 roças em fileiras de milho, mandioca e palma. As manchas de caatinga misturam árvores, cactos, macambiras e pedras. Nas áreas livres, o gerador tenta posicionar cobertura em uma malha de 31 m com deslocamento aleatório. Os limites dos lotes, ruas, água e pontos de pouso têm prioridade. Não há garantia de cobertura a cada 40 m em todos os trechos. Os açudes têm superfície e margem visual sobre o piso existente, sem natação ou simulação de profundidade.

### Montagem e jogo

O gerador registrou 58.054 instâncias. A montagem usa HISM, três níveis de detalhe e uma versão simplificada das casas para a vista distante. As casas completas saem a 122, 163, 209 e 256 m conforme a qualidade. As fileiras ganham cobertura de solo visível na vista aérea. Ajustei a abertura das janelas, os acessos das porteiras e a posição da câmera da escola após as primeiras fotos.

Preservei o mapa principal sem conversão para World Partition. A versão de teste separada não substituiu o mapa jogável. A tentativa anterior de HLOD automático nessa cópia teve falha gráfica. Nesta etapa usei representações de distância por instâncias, sem repetir a conversão ou apresentar o HLOD automático como validado.

DA_CR_Pontos recebeu 424 pontos de itens, com reservas nas sete áreas originais e distribuição adicional em lotes, sítios, plantações e locais menores. A quantidade efetiva varia por partida. Atualizei as três primeiras zonas para raios de 816, 512 e 285 m e mantive os tempos. As novas posições de itens elegíveis entram no cálculo de cobertura da zona. A rota do avião continua aleatória e, em 65% dos sorteios, usa um ponto menor para orientar o deslocamento lateral dentro dos limites da área.

### Testes do mapa

Conferi as sete áreas principais com o Recast. A malha de navegação final ficou com 7.017 blocos ativos. Nos cinco destinos adicionais, testei projeção ao chão e uma rota completa sem aceitar caminho parcial. No sítio também fiz uma varredura de colisão entre o quintal e o lado de fora da porteira. São testes de amostragem. Não validei a passagem individual de todas as cercas da região.

Num teste de partida com 29 bots, cinco paraquedas de bots foram orientados para destinos programados durante a descida. Não foram cinco rodadas manuais. A última partida controlada registrou as distâncias abaixo. Foram gerados 666 itens, distribuídos por 371 regiões.

| Destino | Distância ao alvo |
|---|---:|
| Sítio | 12 cm |
| Roça | 9 cm |
| Colégio Ação | 8 cm |
| Campo de terra | 7 cm |
| Leste do Casarão | 8 cm |

Na rodada completa separada, sem invulnerabilidade nem eliminações forçadas, a sequência de vivos no início de cada zona foi 30, 21, 15, 11, 10 e 8. A partida chegou a um sobrevivente e registrou 202 disputas. O jogador automatizado ficou em 13º. Foram cerca de 8 min e 20 s do salto até o fim. Pico da placa nessa rodada de 2.635 MiB. A rodada foi executada com o mapa final antes da otimização de pré-carga visual.

Os pares do painel usam as mesmas coordenadas de câmera, alvo e campo de visão guardados em Antes.txt e FinalB.txt. A primeira foto aérea escondia as roças, a primeira câmera da escola entrava em outra parede e a primeira versão do galpão exibia janelas fora da fachada. Corrigi as três situações e conferi as novas imagens.

### Desempenho a 1080p

A comparação usa o ensaio de 10 segundos na Praça Lauro de Freitas, com 30 participantes vivos. São um jogador local automatizado e 29 bots. A saída é 1920 × 1080 com a escala interna de cada nível. O mínimo é o pior quadro da amostra. P1 é o desempenho no percentil inferior de 1%. O pico de memória vem da leitura NVML da placa inteira a cada 0,5 s durante a sessão. O CSV também registra o pico do processo medido pelo Unreal. Essas amostras não garantem o mínimo em todos os instantes de uma partida.

A base dos quatro níveis vem de Etapa5/Desempenho.csv, ensaios E5_Final0 a E5_Final3. A Etapa 5.1 tinha medido o Médio em 90,24 FPS com mínimo de 40,47. No primeiro mapa expandido houve um quadro a 10,05 FPS. Após corrigir as fachadas e as plantações, o Médio chegou a 83,45 e 83,70 de média, mas os mínimos ficaram em 33,40 e 16,06. Os logs mostraram compilação de sistemas Niagara durante a amostra. Antecipei o pedido assíncrono de recursos visuais para o início da partida sem alterar as escalas de renderização ou retirar participantes. Todos os testes aprovados pelo roteiro, inclusive os com quedas de FPS, constam em Medidas.csv.

No jogo iniciado pelo editor, pedir os arquivos ainda permitia compilar alguns efeitos no primeiro uso. Acrescentei preparação assíncrona de nove sistemas Niagara no saguão. Mesmo sem essa compilação na janela de medição, o Médio teve quedas a 31,10 e 31,42 FPS. Por fim, só no Médio, aumentei a reserva para texturas de 365 para 440 MiB e limitei o envio a quatro texturas por quadro. Mantive a escala interna em 60%. As escalas de Baixo, Alto e Épico permaneceram em 52%, 72% e 83%.

| Nível | Média anterior | Mínimo anterior | Média final | Mínimo final | P1 final | Pico da placa (MiB) |
|---|---:|---:|---:|---:|---:|---:|
| Baixo | 105,20 | 69,41 | 118,30 | 71,45 | 92,93 | 2006 |
| Médio | 89,30 | 56,55 | 81,81 | 67,55 | 72,09 | 2542 |
| Alto | 73,78 | 50,47 | 66,70 | 54,25 | 56,34 | 2636 |
| Épico | 60,45 | 48,40 | 53,79 | 42,52 | 44,56 | 2894 |

A tabela usa E52_MedirVisual0, E52_MedirAjuste1, E52_MedirVisual2 e E52_MedirVisual3. No Médio, a outra execução final deu 83,30 de média, mínimo de 69,24 e pico de 2.735 MiB. Ambas superaram 60 FPS de média e 45 de mínimo. O maior pico da série final foi 2.894 MiB, aproximadamente 3,03 GB decimais. A compilação final do LyraEditor passou. Continuam avisos de conversão de precisão na interface anterior, avisos de áudio no modo sem som e mensagens de condição do sistema de automação na abertura do editor. Não foi testado um pacote de distribuição, rede com 30 pessoas ou aparelho celular.

### Arquivos e reprodução

A pasta Etapa52 contém os geradores e os roteiros das câmeras. A montagem usou as bases locais das etapas 4 e 5. As versões anteriores ficaram no backup de trabalho. O arquivo de consulta permite obter o recorte do OSM novamente, que pode mudar ao longo do tempo. A lista ViasOSM registra os identificadores utilizados. Atribuição dos dados a © colaboradores do [OpenStreetMap](https://www.openstreetmap.org/copyright), sob ODbL 1.0. As superfícies existentes têm os créditos da Etapa 5 em CREDITOS.md.

As imagens locais estão em PNG. O Git recebeu somente as capturas finais em JPG, os scripts e documentação, o código do plugin e os recursos do Unreal. Ficaram de fora os arquivos brutos de montagem, os XML locais, os mapas de textura auxiliares, os caches, os logs, os binários e os arquivos do Lyra. Não foi necessário novo login, compra ou aceite.

As revisões 521 e 522 correspondem à primeira montagem completa e ao ajuste de fachadas e solo. Os scripts da versão 521 foram preservados separadamente para permitir reconstruir a base da revisão. O repositório inclui os binários de conteúdo usados pelo mapa final. A primeira publicação da Etapa 5.2 foi confirmada em 2271b76, com 910.203.372 bytes no LFS. O teto adotado nos dois envios é de 950.000.000 bytes.

Antes do segundo envio, a auditoria mediu 940.870.017 bytes acumulados na pasta local do Git LFS, com 9.129.983 bytes de margem. Foram conferidos os arquivos de código, as referências diretas do mapa, os 23 JPGs e a integridade do mapa original. A revisão de credenciais não encontrou segredos.

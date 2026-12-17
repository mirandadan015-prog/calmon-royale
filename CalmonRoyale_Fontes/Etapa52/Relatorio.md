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

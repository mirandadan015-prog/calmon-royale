# Calmon Royale • Etapa 6
Backup conferido em E:\CalmonRoyale_Backups\Etapa6_20261217_0111. Jogo encerrado pelo fechamento normal da janela. Foram examinadas as 16 imagens, preservadas na pasta Feedback. O mapa original L_MiguelCalmon fica separado do mapa de partida L_Calmon_Pontos. Base Git 6473ef2 com 940.870.017 bytes no LFS. Só as fotos finais entram no Git, em JPG. Os PNG de prova ficam no PC.
## Fase 1 • postura, movimento e contato com o solo

Mantive os seis IK Retargeters já configurados para o Lyra. A correção é uma camada procedural de pose no jogo, sem sobrescrever os esqueletos ou refazer os pesos dos modelos. A camada ajusta as proporções da malha pelos ossos de referência, usa duas cadeias de IK por lado e faz traços nos pés. O movimento próximo usa respiração, passo, giro do tronco, corrida com Shift, inclinação, flexão, C ou Ctrl para agachar e Z para uma postura rasteira. A postura deitada usa a cápsula agachada, sem colisão horizontal própria. Os braços acompanham as mãos do guia do Lyra com compensação por arma. As poses de troca e recuo são visuais. Em personagens distantes, o jogo mantém o retarget de menor custo.

A primeira prova de corrida falhou no saguão imóvel. Repeti com movimento dirigido e salto impulsionado no teste. Examinei os seis corpos em quatro ângulos em velocidade reduzida. A primeira foto de mira mostrou punhos dobrados para baixo e motivou uma compensação adicional. Testei também as três armas nos seis corpos. Há limites de peso de pele e dedos unidos nas malhas de origem. Os testes não certificam contato perfeito de cada dedo ou de cada passo em todas as escadas.

## Fase 2 • queda controlada e abertura do paraquedas

Ajustei a inclinação do corpo e a abertura das pernas e braços. W aumenta o mergulho, S reduz a descida e prolonga a deriva. A e D controlam o rumo e Espaço permite abrir cedo. A queda livre limita o ganho radial a aproximadamente 600 m. Atualizei a previsão de pouso, a altura e os comandos no visor. Reutilizei o velame próprio com cordas. A escala de abertura, o balanço, a inclinação, a desaceleração e a flexão são procedurais. Não há simulação de tecido individual ou amarração física dos dedos às cordas.

Na prova dirigida com curva, a abertura automática ocorreu a 146,59 m e a deriva antes de abrir foi de 127,62 m. O teste confirmou a retirada do velame e o pouso sem perda de vida. Não medi um voo sustentado no limite de 600 m.

## Fase 3 • colisões simples e câmera sob coberturas

Colisoes.ps1 exporta Colisoes.csv a partir do registro de montagem da partida. Nas instâncias do bairro sem bloqueio próprio ou adicional ficaram Acude, Calcada, Capim, Fios, Florada, HlodAlto, HlodBaixo, Macambira, Mandioca, Milho, Moita, Palmal, Plantio, Serras e Vias. São superfícies, vegetação atravessável, elementos distantes e duplicatas visuais. A base Piso tem colisão nativa. Volumes simples adicionais para sólidos, com as folhagens livres. Não foi verificado cada centímetro da cidade.

Teste F3 com 30 participantes aprovado. Contato bloqueante em amostras de Carro, Moto, Cerca, Mandacaru, Banco, Poste, XiqueXique e Arame. Cobertura do coreto oculta localmente ao entrar. Separação das coberturas nas praças e no terminal, transição pela câmera e teste de obstrução nas paredes. Sem troca dos mapas em disco.

## Fase 4 • veículos e condução

Frota de 36 veículos com dois carros populares, uma picape e mototáxi. F entra e sai, WASD dirige e Espaço freia. Quatro vagas no carro, duas na moto. Marcador de proximidade no minimapa. O servidor controla assentos, direção, dano por disparos e destruição. Usei Chaos Vehicles com apoio por força e amortecimento para chassis rígidos e estabilização da moto. Combustível opcional omitido.

F4 falhou na primeira saída com 0,73 m. Repetição aprovada após o ajuste da suspensão. Em 3,2 s o carro avançou 7,11 m e a moto, 47,53 m. Houve saída dos dois veículos e destruição por dano injetado. O primeiro carro estava em direção à moto estacionada. A explosão é curta e o clarão predomina na captura. Teste sem áudio, sem ocupação simultânea de todos os bancos e sem validar todos os trajetos.

## Fase 5 • mobiliário, vegetação e fachadas

26 modelos gerados. A cesta ganhou aro e rede, o parquinho ganhou brinquedos e os objetos receberam materiais e detalhes próprios. O bairro usa oito representações distantes coloridas, com a geometria próxima preservada. O teste registrou 939 quintais em espaços disponíveis, 47 lixeiras e 24 bicicletas adicionais. Alguns objetos mantêm a silhueta antiga e a modelagem continua estilizada.

O aviso de mobilidade estática exigiu desregistrar e registrar de novo os componentes ao trocar suas malhas. F5 repetido após separar a vitrine da câmera. As 34 imagens finais passaram por verificação de renderização e inspeção do painel. Antes e depois mostram amostras isoladas da geometria, inclusive peças antigas sem as substituições de material da cidade. O painel é o único print desta fase que entra no Git.

## Fase 6 • lobby, identidade e preferências

Lobby Solo antes da partida, seis personagens, guarda-roupa ligado à escolha do G, prévia 3D na praça, edição do nome de 3 a 16 caracteres, filtro simples e perfil local. Configurações de qualidade, sensibilidade, volume do jogo e troca das teclas de agachar e deitar. A contagem normal aguarda Jogar. Ajustei o contraste das opções e a altura da prévia para o calçamento. A tela inicial pode mostrar o personagem com menos detalhe enquanto as texturas são carregadas.

F6 repetido em 1280 × 720, 1920 × 1080 e 2560 × 1440. Nome Calmon_06 e personagem 4 confirmados, perfil salvo e lido em slot separado, filtro e entrada aprovados. Foram exercitadas as seis páginas, sem aferir volume nem testar cada valor de sensibilidade.

## Fase 7 • pátio de aquecimento

Pátio cercado a leste da área jogável, com contagem de 36 s, alvos, três armas, munição reposta pelo servidor, proteção contra dano e gestos pelo J. A visão do pátio substitui o minimapa fora da cidade. O M continua disponível. Os bots se deslocam em torno de posições de treino e usam as habilidades de tiro do Lyra. Ao embarcar, o sistema remove a proteção e o inventário de treino.

F7 aprovado duas vezes. Após o ajuste da movimentação, 14 tiros do jogador e 98 dos bots registrados pela reposição de munição, 30 com vida cheia e inventário do jogador limpo no avião. Não houve verificação individual de todos os gestos no pátio.

## Fase 8 • rotina da rodoviária

Terminal com guichê, saída para a plataforma, bancos, malas, ciclo de ônibus de 142 s e 12 passageiros simulados com o relógio da partida. Atores visuais sem dano, inventário ou recompensa. Usam posições e trajetos predefinidos, por isso o embarque é simulado na porta e não há passageiros visíveis no interior do ônibus. Os disparos nas proximidades acionam a fuga. Rotina suspensa fora de 161 m e a partir do índice 2 da zona. O ônibus manobra sem empurrar jogadores, com bloqueio parado se a baia estiver livre.

F8 testou momentos do ciclo por avanço de relógio, inclusive 30 s, 65 s e 119 s. Corrigi a câmera, a verificação do temporizador de fuga e o alinhamento da baia. Verificados fila, embarque, saída, sinal de tiro e desativação ao afastar o jogador. Não foi cronometrado um ciclo inteiro em tempo real.

## Fase 9 • rotas, testes e comparação final

A linha dourada usa busca A* em 3.346 segmentos extraídos dos dois arquivos OSM e dos ramais da Etapa 5.2. O destino liga-se à rua mais próxima em até 68 m. Se não houver conexão, o trecho for muito curto ou o jogador estiver no ar, a indicação é direta. O trajeto leva em conta as vias do mapa. Não prevê obstáculos móveis, portões nem todas as condições de passagem a pé. O número ao lado de ROTA mede o caminho pelas ruas. A bússola conserva a distância direta. A seta azul indica a zona segura quando o jogador está fora. No avião, o mapa também exibe o caminho previsto do voo.

Na prova F9 final, a linha urbana de 612 m passou por 39 pontos. O ensaio usou um círculo de zona de teste para conferir a seta. A segunda marca, a cerca de 176 m da via mais próxima, produziu o trecho direto. Ajustei espessura, contorno e espaçamento conferindo o mapa e o minimapa ampliados.

### Validação da partida

- Unreal 5.9 em modo de jogo, sem som, no Médio a 1920 × 1080, com um jogador controlado pelo teste e 29 bots. Fluxo aprovado até o primeiro lugar. A automação escolheu o personagem 2 e o nome Calmon_06. O treino registrou 13 disparos do jogador, 102 dos bots e 30 participantes com vida cheia. Abertura a 149,32 m e pouso com 100 de vida.
- Caminhada desarmada de 5,67 m, agachamento, salto com Jump, arma e postura de mira. As primeiras tentativas detectaram movimento insuficiente. Separei o trajeto dos pousos e da coleta automática e corrigi o teste para manter a entrada a cada quadro. No ensaio anterior o comando era enviado apenas a cada 80 ms.
- Entrada, deslocamento e saída de carro (7,11 m) e moto (31,33 m). Foram detectados 12 passageiros e uma rota com 34 pontos no terminal. O ensaio seguiu a direção inicial da rota por pouco mais de um segundo. A sequência passou também por coleta, kit, dano da zona, eliminação e tela de vitória.
- A prova é guiada. Reposiciona o jogador entre cenários, mantém 30 participantes com imunidade para a amostra de carga e restaura o dano em seguida. O roteiro de testes elimina os bots restantes para validar o resultado de vitória. O teste com dois jogadores locais usou dois mundos do Unreal, servidor e cliente. Confirmou trajes diferentes, nomes e pátio replicados, com 30 participantes. Não foram duas pessoas jogando uma partida inteira.
- Os arquivos L_MiguelCalmon, L_Calmon_Pontos e L_Calmon_Pontos_WP foram conferidos por SHA-256 contra o backup. Os mapas continuam idênticos. Os novos objetos entram pelo plugin durante a partida. Não houve login, compra, aceite de termos nem exclusão de conteúdo anterior. Usei modelagem própria e os recursos locais disponíveis, sem recorrer ao TRELLIS.
- Rodada adicional no Médio com 30 participantes, sem imunidade de teste ou eliminações forçadas. Chegou à sexta zona e terminou com um sobrevivente aos 496,88 s do relógio do mundo. O jogador do teste ficou em 28º. Pico da placa de 2.638 MiB. Essa execução não mede a habilidade de uma pessoa jogando.

### Desempenho antes e depois

Saída a 1920 × 1080, 30 participantes vivos, amostras de aproximadamente 10 s no centro da cidade. Cada nível usa a escala de resolução interna já configurada. O pior FPS é o inverso do tempo do quadro mais lento nessa janela. Os números de VRAM são os picos do uso total da placa, medidos por NVML durante cada ensaio, em MiB.

| Nível | Escala | Média 5.2 | Pior 5.2 | VRAM 5.2 | Média 6 | Pior 6 | VRAM 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baixo | 52% | 118,30 | 71,45 | 2.006 | 114,04 | 72,69 | 2.006 |
| Médio | 60% | 81,81 | 67,55 | 2.542 | 84,32 | 60,32 | 2.540 |
| Alto | 72% | 66,70 | 54,25 | 2.636 | 68,78 | 55,30 | 2.636 |
| Épico | 83% | 53,79 | 42,52 | 2.894 | 54,85 | 43,64 | 2.894 |

A amostra do Médio superou 60 FPS de média e 45 FPS no pior quadro. O valor mínimo caiu 7,23 FPS em relação à medição anterior. A prova integrada no Médio marcou 83,60 FPS de média, 67,28 FPS no pior quadro e pico de 2.797 MiB. O maior pico entre os quatro níveis, 2.894 MiB, equivale a 3,03 GB decimais. Os resultados não garantem o mesmo desempenho durante carregamento, em todos os locais ou em outra máquina. A medição não foi feita em celular.

A base anterior está em Etapa52/Medidas.csv, linhas MedirVisual0, MedirAjuste1, MedirVisual2 e MedirVisual3. As novas amostras ficam em Etapa6/Medidas.csv.

### Como jogar

1. Escolha o personagem ou a roupa, salve o nome e clique em Jogar. O único modo disponível é Solo.
2. No treino, use WASD para se mover, Shift para correr, Espaço para pular, J para gestos e 1 a 3 para trocar de arma.
3. M abre o mapa. Clique para marcar e use o botão direito para limpar. Espaço salta do avião e permite abrir o paraquedas antes da abertura automática.
4. C ou Ctrl agacha e Z deita na configuração padrão. Aproxime-se de um veículo dirigível marcado no minimapa e use F para entrar ou sair. Dirija com WASD e freie com Espaço.

### Arquivos e publicação

Painel.ps1 monta os 16 pares do painel E6_Antes_Depois. Alguns pares mostram o mesmo problema em outro enquadramento. Os testes de colisão constam na auditoria. O painel de objetos traz outros 17 pares. A seleção de 26 capturas finais inclui os dois painéis. As imagens originais do jogador, medições visuais, provas, ajustes, versões individuais do antes e capturas intermediárias permanecem locais.

Um commit por fase em main. A última fase foi preparada com 948.951.438 bytes no LFS até a fase 8. A cópia do Git usa imagens JPG em tamanho reduzido, com o limite conferido novamente antes do envio. Não há alteração de histórico ou de visibilidade.

A medição do LFS com a fase 9 preparada foi de 949.886.081 bytes. Restaram 113.919 bytes até o teto escolhido de 950.000.000. A lista de imagens alteradas desde 6473ef2 contém exatamente as 26 permitidas. Não houve exclusão de arquivos rastreados. O push depende da última verificação do limite e da confirmação do GitHub.

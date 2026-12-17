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

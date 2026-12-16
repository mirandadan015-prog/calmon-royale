## Etapa 4 • Os seis lugares de Miguel Calmon

### Abrir o jogo

Para jogar, dê dois cliques em E:\UnrealProjetos\CalmonRoyale_Fontes\Jogar-Calmon-Pontos.cmd. O atalho usa o Unreal 5.9 já instalado neste PC no modo -game. Para editar, abra LyraStarterGame.uproject no Unreal 5.9 e use Jogar. O projeto abre o mapa /CalmonRoyale/Maps/L_Calmon_Pontos. A experiência gravada nas configurações do mundo é B_Calmon_BattleRoyale. O saguão tem 17 segundos. G abre o Guarda-Roupa e J abre os gestos. No avião, Espaço ou F inicia o salto. Espaço abre o paraquedas antes da abertura automática. Na descida aberta, A e D mudam a direção. A seta fica no centro do minimapa e a bússola usa o norte como zero.

M abre ou fecha a carta inteira. Clique para marcar o destino amarelo. Clique com o botão direito no mapa para limpar. O círculo verde-água indica a estimativa de pouso, calculada pelas velocidades do voo, altura do solo e comandos mantidos naquele instante. Uma mudança de direção, abertura antecipada ou colisão muda o destino. A linha tracejada indica a rota do avião. O círculo branco mostra a zona atual e o azul indica a próxima. No início a área branca abrange o mapa todo e a circunferência ainda fica fora do quadro. Cada nome aparece por dois segundos ao entrar no local. A experiência é solo, com todos em equipes distintas. Não há parceiros de equipe nesta modalidade.

Passe perto dos kits ou da munição para recolher. Para guardar munição é necessário ter um item compatível no espaço ativo. E interage com equipamento, colete e caixas. H usa um kit. A barra de vida já pertencia ao Lyra, assim como o painel de equipamentos e as notificações de eliminações. Acrescentei o estado do colete junto à vida. Mantive a câmera do Lyra, que já acompanha o personagem de perto por cima do ombro. Ajustei corrida, aceleração, frenagem, movimento agachado e salto apenas nesse nível. Os seis personagens novos e os oito clássicos continuam disponíveis.

### Posições e correções

| Local | Leste em m | Norte em m | Referência | Casas |
|---|---:|---:|---|---:|
| Portal da Cidade | 90 | 680 | Aproximação na rodovia | 23 |
| Igreja Matriz | 123 | 442 | OSM | 17 |
| Casarão do Arroz | −450 | 150 | A confirmar | 21 |
| Rodoviária | 262 | 345 | OSM | 20 |
| Cruzeiro | −278 | 978 | Monumento provável | 23 |
| Praça Lauro de Freitas | 20 | 263 | OSM | 15 |

Mantive a escala de 1 m para 100 unidades do Unreal e todas as distâncias relativas. A origem do novo quadrado de 1.500 m por lado corresponde a L −90 e N 550 do referencial anterior. A transformação é X = 100 × (L + 90) e Y = 100 × (550 − N). A parte jogável fica entre −750 e 750 m nos dois eixos. A serra fica além dessa borda. A elevação de 54 m do Cruzeiro é uma escolha de desenho do jogo.

1. Encerre a partida. Na gaveta de conteúdo, marque a opção para exibir conteúdo de plugins.
2. Procure DA_CR_Pontos na pasta CalmonRoyale → Pontos. Abra o ativo e expanda Lugares.
3. Selecione o local pelo nome. Edite Leste e Norte em metros em relação ao centro antigo, sem multiplicar por 100. No Casarão, substitua também o campo Confianca por “Confirmada” quando tiver a posição certa. Preserve a ordem dos seis registros.
4. Salve o ativo e reabra o nível. O grupo do bairro, os itens e o nome do mapa acompanham a nova coordenada. O fundo ilustrado e as ruas permanecem na posição fotografada. Para mudanças grandes também é preciso revisar as conexões de ruas e gerar de novo a imagem de fundo. Recalcule a navegação pelo menu Construir → Caminhos e salve o nível. Verifique se a nova posição evita sobrepor um bairro a outro, uma serra ou a borda.

### Como a cidade foi feita

Antes de alterar o projeto, criei E:\CalmonRoyale_Backups\MapaPontos_20261216_1333, incluindo os personagens da etapa anterior. Não fiz commit. O editor de teste trabalhou em sessões separadas, sem áudio. O nível foi criado em branco, sem gravar L_MiguelCalmon. A verificação SHA-256 comparou todos os 1.409 arquivos de conteúdo anteriores, inclusive os atores externos, com o backup. Os ajustes e capturas anteriores também foram copiados para backups antes das substituições.

A cota gratuita do TRELLIS já estava esgotada desde a Etapa 3. Não fiz outra solicitação, login, compra ou aceite de termos. Usei a alternativa de modelagem manual do roteiro em todos os locais. Descrevi volumes, telhados, curvas, detalhes, caixas de colisão e aberturas em código. Na frente dos edifícios e no piso apliquei partes das próprias fotos por coordenadas de textura. Não alterei as fotos originais. Não houve GLB novo de prédio. As laterais, os fundos, os interiores e as medidas ausentes das fotos são interpretações. A imagem de comparação aproxima o ângulo original numa tela horizontal de jogo. Não é uma reconstrução fotogramétrica.

- Portal da Cidade. Vão de 14 m, pilares de 9 m com pedra e painel turístico da foto, viga azul, pista lateral colorida, rodovia com pintura e iluminação curva.
- Igreja Matriz. Torres de cerca de 16 m com cruzes, rosácea, volume marrom, portas em arco abertas, bancos, degraus e corrimãos.
- Casarão do Arroz. Volumes amarelos, grades, brasão estilizado, muro, portão e varandas laterais. Só foi possível confirmar “1928” na inscrição. Adotei “Casarão do Arroz • 1928” para o restante. A posição no oeste, perto de um morro, é provisória.
- Rodoviária. Telhado de quatro águas, escotilhas, faixa azul, colunas, moto e ônibus atrás. Os arcos são simplificados, com segmentos visíveis.
- Cruzeiro. Modelado à mão com degraus, doze patamares com cobertura, cruz, capela, antena e vegetação. A densidade e as encostas diferem da foto.
- Praça Lauro de Freitas. Quatro quiosques octogonais, canteiros curvos, luminárias, pérgolas, flores, palmeiras, brinquedos, barco, mapa-múndi e dez painéis. O desenho no piso e as miniaturas de arte herdam a perspectiva e a resolução da foto.

Usei os pontos indicados no roteiro e comparei sete ligações com o caminho viário mais curto no extrato OSM local. Simplifiquei curvas e preservei saídas de prédios, alterando vias em torno dos lugares. A distância média das amostras de cada rota até a rua projetada ficou entre 0,5 e 9,8 m. Há 119 casas, 74 com acesso e itens, e 144 posições de distribuição de itens. O número de itens varia com a partida. Há 102 posições nos bairros e 42 no campo. Casarão e Rodoviária recebem conjuntos melhores. No Cruzeiro há uma variante de precisão chamada Serra feita a partir do equipamento digital do Lyra e identificada no painel, sem modelo 3D adicional. A chance de sorteio é de 58% por ponto do topo. As caixas laranja indicam pontos de coleta nas casas abertas.

O desenho da carta é uma projeção ortográfica do mesmo conjunto de geometria, ruas e instâncias do mapa. Simplifiquei as árvores e a paleta para que a carta continue legível quando gira. O relevo e as plantações têm menos detalhes ao longe. Os seis locais usam malhas estáticas com níveis de detalhe e colisão por caixas, sem colisão por triângulo. Reaproveitei o conjunto de objetos da cidade. Há pequenas diferenças de encaixe entre as caixas e a superfície visível das encostas. A vegetação mais distante pode aparecer de uma vez e o céu, o solo e os contornos das serras têm aparência estilizada.


### Testes, desempenho e decisões

O mapa passou na compilação do alvo LyraEditor Development e abriu sem fornecer o caminho do mapa ao editor no teste E4_Final. Verifiquei a experiência no World Settings pelo próprio C++. A primeira importação das fotos salvou os materiais e falhou durante o fechamento do módulo de busca SemanticSearch. A repetição passou com esse módulo desativado só no processo de teste. O primeiro cálculo de navegação foi pedido enquanto o editor ainda estava carregando, dando zero áreas. Refiz a construção depois da liberação e salvei 3.309 trechos navegáveis, com projeção de solo confirmada nos seis locais. As colisões de entrada foram verificadas num percurso de 6,9 m com uma cápsula de raio 37 cm e meia altura de 84 cm. Na Rodoviária a linha central coincide com uma coluna da varanda. Confirmei as passagens em ambos os lados da coluna, a 91 cm do eixo. A porta central da Igreja e uma varanda do Casarão também passaram. Não testei manualmente cada cômodo de cada casa.

Corrigi a câmera atrás de duas casas, o texto que aparecia duplicado, a cor da placa do Portal, a repetição da barra de vida e a textura em quadrados vista durante o voo. As primeiras imagens e os arquivos anteriores à revisão ficam no backup. M e os cliques agora são lidos a cada quadro. A prova automatizada chama as mesmas funções de abrir, marcar e fechar com uma coordenada fixa. Não usei um mouse físico. As imagens E4_Tempo_Zonas e E4_Jogo_01_Marcado mostram a mudança do círculo branco e azul, a posição e a marca. As capturas foram feitas sem áudio. Há avisos de áudio de TapIDs no modo sem som e de índice de cor no widget de eliminações do ShooterCore. As eliminações e as colocações apareceram. Mantive os arquivos do ShooterCore e os registros de diagnóstico. A opção -NoScreenMessages sozinha não retirou todos os avisos na primeira tentativa. O atalho usa também bEnableOnScreenDebugMessages=False e DisableAllScreenMessages somente no processo direto. Conferi as últimas capturas do voo, minimapa e vitória sem avisos na tela. Os avisos continuam nos logs e a origem deles no ShooterCore não foi corrigida. O comando de teste usou a mesma configuração visual, em sessão oculta e sem som. O atalho normal permite áudio. Não avaliei o som.

**Rodada em tempo real.** PIE-E4_Tempo-20261216-143225.log. A partida começou com 30 participantes. O teste só solicitou o salto e a exibição do mapa. Sem imunidade, sem acelerar o relógio, sem deslocar os participantes para os bairros e sem forçar eliminações. Houve 30 pousos e as seis fases da zona tiveram 30, 15, 10, 9, 9 e 9 vivos na primeira observação de cada fase. O personagem local ficou em 12º. Restou um vencedor em aproximadamente 8 min 34 s após começar o voo, ou 8 min 53 s com o saguão. A contagem inclui a rodada observada, não garante a mesma duração em todas as partidas.

**Ensaios controlados.** E4_Final e E4_Jogo usaram uma rota reproduzível. O personagem local saltou e abriu o paraquedas automaticamente, com 100 de vida no pouso. Para testar os seis destinos numa única partida, seis bots começaram a etapa final da descida alinhados 112 m ao sul e 70 m acima do alvo, com o paraquedas aberto. Os desvios desses pousos são medidos em relação aos alvos de teste e não indicam precisão garantida da previsão no mapa. Para medir a Praça com 30 vivos, mantive imunidade temporária, posicionei o jogador na mesma borda da Praça e restaurei o dano após a amostra. Usei deslocamentos controlados até os itens, conferi inventário, coleta de munição e kit, zona acelerada, dano, eliminação e vitória. Na validação do editor a abertura ocorreu a 119,64 m e a zona reduziu a vida de 100 para 96. O teste E4_Rede confirmou na mesma máquina que o cliente viu Homem de terno e o servidor viu Vaqueiro do Sertão. Não testei uma partida pela internet.

**Ajustes de custo.** Mantive 30 participantes em jogo e em PIE. O Médio usa saída a 1920 × 1080, escala de renderização de 60% com reconstrução temporal TAA, uma cascata de sombras e reserva de 370 MiB para texturas. Não se trata de renderização interna em 1080p nativo. Reduzi as atualizações de animação a distância, distribuí as buscas ao longo dos quadros e deixei os bots isolados em modo de exploração local com movimento, busca de itens e zona. Quando alguém se aproxima, volta o comportamento do Lyra para o encontro. Essa redução do trabalho da IA é específica de partida local. Os primeiros resultados no editor foram 25,93 e 32,78 FPS. O teste novo fora do editor funcionou sem o problema de Landscape observado antes no outro mapa. Não gerei um executável para distribuição.


### Resultados na GTX 1650

| Execução a 1080p no Médio | Vivos | Segundos | FPS médios | Pico RHI em MiB | Pico da placa em MiB na amostra |
|---|---:|---:|---:|---:|---:|
| Editor, E4_Final | 30 | 10,01 | 33,67 | 2.177,5 | 2.536 |
| Direto, 14h29 | 30 | 10,07 | 52,81 | 1.709,3 | 1.766 |
| Direto, 14h42 | 30 | 10,00 | 57,69 | 1.709,3 | 1.766 |
| Direto, 14h45 | 30 | 10,06 | 59,45 | 1.709,3 | 1.734 |

O modo direto superou o mínimo de 45 FPS nas três amostras. Não confirmou 60 FPS constantes. A medição no editor ficou abaixo do mínimo. Cada amostra mede a mesma vista da Praça com 30 vivos. A variação entre rodadas não pode ser atribuída só ao ajuste de exibição dos avisos. A memória RHI é a contagem do Unreal. A placa inteira foi medida com nvidia-smi, aproximadamente a cada segundo. Os picos considerando toda a execução direta, incluindo inicialização, foram 1.960, 1.895 e 1.960 MiB, abaixo de 3,3 GB. O carregamento do editor chegou a 3.465 MiB antes do saguão e excedeu esse limite. Na última rodada controlada em modo direto a abertura foi automática a 119,16 m, os seis pousos de teste desviaram no máximo 20 cm e o dano da zona passou de 100 para 96 de vida. As capturas correspondem à última execução de cada tipo.

### Onde conferir

- Comparacao_Locais.html tem seis pares de fotografias e capturas. Galeria.html reúne 152 imagens, entre elas 58 registros da Etapa 4 em Prints. Os ensaios anteriores têm identificação separada.
- Etapa4 contém os modelos em formato intermediário, scripts de construção, carta de cima, relatório, créditos e Validar.py. Os ativos para uso ficam na pasta Pontos do plugin. O mapa fica na pasta Maps. Os backups foram feitos antes das revisões e o projeto foi deixado fechado.
- Medidas-20261216-144750.csv inclui as medições anteriores para comparação. Os logs e as amostras da placa ficam em Realismo. O teste E4_Tempo é o que mede a duração normal. Os ensaios E4_Final e E4_Jogo são automatizados e protegidos somente durante a amostra de desempenho. Os roteiros de teste não são necessários para jogar.
- Os scripts de verificação comparam os originais e os registros na data da entrega. Executar python.exe -B -X utf8 Etapa4\Validar.py E4_Jogo completo a partir de CalmonRoyale_Fontes requer que as partidas de teste já estejam encerradas. Uma verificação ainda durante uma nova partida encontrou o registro em andamento. A conferência foi repetida após o fechamento.

### Como continuar quando houver cota

Nenhum dos comandos a seguir foi executado nesta etapa. Para um dia com cota disponível e sessão já autorizada, rode no PowerShell em E:\UnrealProjetos, uma linha de geração por vez. Interrompa no primeiro aviso de cota, login ou termos. Se o arquivo de saída já existir, use outra pasta para não sobrescrever.

```powershell
$base = 'E:\UnrealProjetos\CalmonRoyale_Fontes'
$tools = "$base\Personagens\Ferramentas"
$fotos = "$base\Locais_Fotos"
$saida = "$fotos\Modelos_IA"
python.exe "$tools\gerar_trellis.py" $saida "$fotos\Recortes_IA\03_Casarao_do_Arroz.png"
python.exe "$tools\gerar_trellis.py" $saida "$fotos\Recortes_IA\02_Igreja_Catolica.png"
python.exe "$tools\gerar_trellis.py" $saida "$fotos\Recortes_IA\04_Rodoviaria.png"
python.exe "$tools\gerar_trellis.py" $saida "$fotos\Recortes_IA\01_Portal_da_Cidade.png"
```

Para cada GLB novo, faça a prévia antes de importar. O exemplo usa o Casarão.

```powershell
& 'C:\Program Files\Blender Foundation\Blender 5.3\blender.exe' --background --factory-startup --python "$tools\previa_blender.py" -- "$saida\03_Casarao_do_Arroz.glb" "$saida\Previa_Casarao"
```

O gerador atual usa seed 0. Para uma nova tentativa, guarde o GLB da tentativa anterior em pasta própria e ajuste seed numa cópia do gerador, na ordem 1, 2 e 3. O comando produz o modelo, sem substituir automaticamente o prédio do jogo. Compare a altura, corrija aberturas, refaça a projeção da frente, preserve o interior, teste os acessos com caixas de colisão e troque somente a casca exterior depois de duplicar o ativo e criar o backup. Não use colisão por polígono.

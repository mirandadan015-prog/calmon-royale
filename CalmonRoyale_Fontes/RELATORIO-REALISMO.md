# Calmon Royale • Realismo e skins

Miguel Calmon, ciclo de testes de 15 e 16 de dezembro de 2026. Projeto E:\UnrealProjetos\LyraStarterGame.uproject, mapa L_MiguelCalmon, experiência B_Calmon_BattleRoyale. O projeto ficou fechado após os testes. O código utilizado fica em Plugins\GameFeatures\CalmonRoyale\Source, com as notas de cada parte em LEIA-ME-BR.md.

## Como jogar

Abra o projeto no Unreal Editor, abra L_MiguelCalmon e inicie o PIE. O saguão começa uma contagem quando entra o jogador. Pressione G para abrir o Guarda-Roupa, clique em uma opção ou use as setas e confirme em Equipar ou Enter. O botão Voltar e a tecla G fecham a prévia. A escolha é local e só pode mudar no saguão. Durante o voo, F salta. No chão, E coleta e H usa kit. No saguão ou no combate, pare o personagem, pressione J e escolha 1 para a comemoração ou 2 para o forró.

## Desempenho

A placa do teste foi uma GTX 1650 de 4 GB. O computador tem 19,9 GB de memória física utilizável. A coluna RHI informa o pico de memória local medido pelo Unreal e a coluna NVIDIA traz a maior amostra de uso da placa pelo sistema no mesmo intervalo. O pool é só o espaço reservado ao streaming de texturas.

| Amostra de 10 s no centro | Antes em FPS | Depois em FPS | Pico RHI em MiB | Pico NVIDIA em MiB | Vivos no fim |
|---|---:|---:|---:|---:|---:|
| Referência | — | 30,97 | 2.867,0 | 3.817 | 29 |
| A • Partida e memória | 30,97 | 27,44 | 2.182,4 | 2.765 | 26 |
| B • Cidade V2 | 27,44 | 29,57 | 2.208,1 | 2.818 | 24 |
| C • Arte e atmosfera | 29,57 | 30,77 | 2.240,2 | 2.638 | 30 |
| D • Guarda-Roupa | 30,77 | 30,99 | 2.321,0 | 3.012 | 30 |

O editor abriu em segundo plano com saída de 1920 × 1080, sem áudio. As fases A a D usaram o padrão Médio com TSR em 60% e pool de 576 MiB. O ponto de medição foi o centro em X 12,5 m e Y −17,5 m. Cada partida começou com 1 jogador e 29 bots. Na referência e nas partes A e B ocorreram eliminações durante a medição. O teste de carga final das partes C e D mantém os 30 vivos com imunidade exclusiva do teste de editor. A amostra inicial de 1920 × 1048 e as rodadas intermediárias estão no CSV e ficam fora da comparação principal. As capturas com a interface do editor podem ter dimensões diferentes da área de renderização registrada pelo RHI.

A meta de VRAM abaixo de 3,3 GB foi atendida no centro. A taxa de 40 FPS ainda não foi atingida. Na primeira prova de D, antes da revisão de encaixe, foram 34,45 FPS com 30 vivos. O perfil -CRAlto fica opcional e não foi usado como referência. A variação de FPS depende da posição dos bots e das células carregadas. Os números de uma rodada de PIE não garantem a mesma taxa em uma versão empacotada. Nunca use a soma das colunas de memória. Cada coluna mede o uso por uma perspectiva diferente.

## O que mudou

- A • Ajuste de escalabilidade, distâncias de descarte, streaming e HLOD. O erro de camada inválida passou de 558 ocorrências para zero no MapCheck. O teste do fluxo abriu o paraquedas a 119,15 m e confirmou 100 de vida no pouso. O log de A registra coleta, kit, dano de zona, eliminação e vitória. As imagens Final_07 a Final_11 mostram esses momentos na versão integrada. A automação reposiciona o jogador, acelera a zona e força eliminações no final para validar o resultado. O avião e o paraquedas são modelos originais com três níveis de detalhe. O teste silencioso não confirma a saída do som do motor.
- B • Consolidação de 7.355 polígonos. O encaixe de retângulos nas áreas compatíveis gerou 5.932 construções, entre elas 1.244 acessíveis, 481 comércios e 307 sobrados. A posição e a orientação usam dados geográficos. A altura e a forma das fachadas são aproximações. As sete máscaras do WorldCover orientam a cobertura da paisagem e a vegetação, com vias separadas. O plugin Water recebeu um reservatório e sete segmentos de córregos. A opção de afetar o terreno foi conferida. A continuidade das margens e a escavação efetiva ainda precisam de inspeção. As notas dos marcos e os pontos sem confirmação estão em referencias.md.
- C • Materiais de reboco, telha, piso e vias, atmosfera de tarde, 26 modelos gerados no Blender e 12.276 objetos de detalhe. Dos 2.119 pontos PCG iniciais, 1.814 receberam vegetação. Os novos modelos estáticos foram importados com Nanite. A estrutura das casas mantém peças simples instanciadas, com revestimentos e ornamentação modular. As portas de proximidade são locais e não bloqueiam a passagem. O teste mediu 88° de abertura. O último construtor processou 347 HLODs com 0 erros e 706 avisos.
- D • Oito conjuntos originais de roupa, oito definições editáveis DA_CR_Traje_00 a 07, menu de gestos e dois emotes por script. A aparência inclui os dois corpos do Lyra e cinco níveis de raridade. Os acessórios e a roupa de cada conjunto estão em uma malha esquelética única. O mapa de peças informa as cinco categorias. A escolha é do conjunto completo. As versões ajustadas usam o sufixo _B. A primeira versão foi preservada. Os pesos vieram dos vértices próximos dos corpos, com correções de rigidez na cabeça e distribuição na saia.
- O código de UCRTrajes usa as operações públicas de Character Parts por reflexão, no controlador e no peão do Lyra. A escolha é replicada no personagem e o servidor valida a fase e o índice. A gravação local se chama CR_GuardaRoupa. A automação usa CR_Teste_GuardaRoupa para não alterar a escolha do jogador. Em dois mundos do PIE conectados pelo endereço local, o cliente recebeu Mototaxista e o servidor recebeu Baiana de Saia. As duas instâncias confirmaram as escolhas remotas e os modelos correspondentes. Não houve publicação na internet.

## Verificação final com dano

A rodada Final em 16/12/2026, após a integração do Guarda-Roupa, confirmou os 30 pousos, o paraquedas a 119,27 m, vida 100 no pouso, os dois itens coletados, a zona reduzindo a vida de 100 para 96, a eliminação e a tela CALMON É SEU! em primeiro de 30. A automação de resultado usa reposicionamento, zona acelerada e eliminações controladas. As 12 imagens Final foram feitas diretamente da janela da partida em 1920 × 1080. A medição ficou em 35,27 FPS e 2.302,1 MiB, com 21 vivos ao final da amostra. A referência de carga contínua continua sendo D com os 30 vivos.

Para repetir no diretório CalmonRoyale_Fontes/Realismo, use .\Testar2.ps1 Final com o editor fechado. Veja a sequência em CalmonRoyale_Fontes/Galeria.html e o relatório em CalmonRoyale_Fontes/RELATORIO-REALISMO.md.

O pico de memória registrado pela NVIDIA nessa rodada foi 2.539 MiB. Em algumas capturas iniciais de A a D o editor registrou a vista de edição em vez da janela de jogo. Elas continuam arquivadas, e a galeria usa a sequência Final para o fluxo completo. A galeria é local e precisa ficar ao lado da pasta Prints.

## Conferências e limites

A comparação por SHA-256 confirmou que os 1.330 arquivos do conteúdo do plugin anteriores à parte D foram preservados. A auditoria identificou também os 292 pacotes com tags da cidade original. A experiência do mapa foi mantida. A parte B acrescentou camadas de dados e vinculou 101 pacotes da V1 à camada de casas antiga. Não houve exclusão da cidade. O resultado é uma representação estilizada. Não há comprovação fotográfica de cada fachada, da altura dos prédios ou da posição da caixa-d’água. A consulta ao Mapillary não forneceu fotos úteis. As referências locais de personagens eram imagens. Não foi usado login do Tripo ou do Fab.

As roupas podem mostrar interseções em algumas poses, especialmente na saia e nos ombros. Os rostos continuam com o visual do Lyra. O arquivo GUIA-METAHUMAN.md explica o procedimento opcional para criar dois rostos. O slot está preparado para LOD 3 ou superior e ainda não foi testado com uma cabeça real do MetaHuman. Nenhuma conta, compra ou aceite foi feito.

Os logs trazem avisos de mobilidade de vias, localização, precedência de variáveis de escalabilidade e, nas partidas com eliminações, o aviso de cores de equipe do widget de eliminações do Lyra. A inicialização do editor também emite mensagens anteriores ao carregamento do plugin. A validação aqui usa os marcadores CR_R2, as imagens e os dados de cada ensaio. Não houve teste de pacote distribuído ou servidor público.

## Arquivos e restauração

- Prints contém as capturas Antes, A, B, C e D. Comece por A_11_Vitoria, B_05_Centro, C_07_Entrada e D_08_GuardaRoupa. As medidas completas estão em Medidas-20261216-003429.csv.
- Blender contém os arquivos .blend, suas fontes e os dados para importar as malhas. Realismo contém os scripts de montagem e de teste, logs e os dados geográficos V2. A pasta Source do plugin é a referência para compilar.
- No PowerShell, com o editor fechado, entre em E:\UnrealProjetos\CalmonRoyale_Fontes\Realismo e execute .\Compilar.ps1. Para repetir os testes, execute .\Testar2.ps1 D ou .\Testar2.ps1 RedeD. A execução de A é o teste de fluxo com dano no mapa atualmente ativo. MontarB e MontarC são usados na geração inicial. Não os repita na cidade pronta.
- Para reconstruir as representações distantes depois de mudar a geometria, feche o editor e execute .\HLOD.ps1 D. O script copia os pacotes, usa o WorldPartitionBuilderCommandlet com SetupHLODs para preparar as células e BuildHLODs para gerar as malhas. A sintaxe completa está na parte A do LEIA-ME-BR.md.
- Para voltar à distribuição antiga das casas, use as propriedades das instâncias de Data Layer no editor. Mude o estado inicial de Cidade_V2 para Unloaded e Cidade_V1 para Activated. Salve em uma cópia e confira em PIE. O material de paisagem e os ajustes gerais de luz são independentes das casas. Para reverter toda a etapa, use uma cópia consistente dos arquivos do projeto.
- Backups anteriores a cada parte em E:\CalmonRoyale_Backups\Realismo_20261215_A, _B, _C e _D. Faça qualquer restauração com o editor fechado e em uma cópia preservando a versão atual. Os pacotes externos precisam acompanhar o mapa.

## Fontes e licenças



### Cartografia e cobertura

- © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Recorte de prédios, cursos d’água e marcos sob [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Dados derivados no diretório Realismo/V2. Alterações locais incluem projeção, recorte, consolidação e simplificação das formas.
- [Google Research, Open Buildings v3](https://sites.research.google/gr/open-buildings/), bloco S2 077, polígonos com confiança de 0,70 ou mais. A fonte fornece as opções [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) e ODbL. O recorte associado ao OSM usa a opção ODbL. As alturas e as entradas são estimativas do gerador.
- [Microsoft Global ML Building Footprints](https://github.com/microsoft/GlobalMLBuildingFootprints), Brasil, quadkey 211020110, edição de 13 de agosto de 2026. [CDLA Permissive 2.0](https://cdla.dev/permissive-2-0/). Comparação e complementação por polígonos. O arquivo de origem não é uma textura. Inclua a licença ao compartilhar os dados.
- © ESA WorldCover project 2021 / Contains modified Copernicus Sentinel data (2021) processed by ESA WorldCover consortium. Zanaga, D. et al. (2022), [ESA WorldCover 10 m 2021 v200](https://doi.org/10.5281/zenodo.7254221), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Recorte S12W042, classes reamostradas para a grade local. Consulte a [documentação](https://esa-worldcover.org/en/data-access).
- A base consolidada predios.geojson é disponibilizada sob ODbL 1.0, com as atribuições acima. Mantenha esta nota, as licenças e acesso à base derivada ao publicar.

### Modelagem

Avião da Feira, hélices e paraquedas foram produzidos para o projeto com scripts Blender. O som do motor é um efeito de ruído sintetizado. O projeto continua utilizando a base Lyra e a tecnologia Unreal Engine da Epic Games nas condições das licenças do projeto. Não foram importadas fotografias de rua ou imagens de satélite como texturas.


### Superfícies e paisagem

Mapas de cor, normais e rugosidade a 1K, com recorte, ajustes de tom e escala, misturados nos materiais de jogo.

- [Poly Haven, CC0](https://polyhaven.com/license) — [Clay Roof Tiles](https://polyhaven.com/a/clay_roof_tiles), [Cobblestone 02](https://polyhaven.com/a/cobblestone_02), [Gravel Ground 01](https://polyhaven.com/a/gravel_ground_01).
- [ambientCG, CC0](https://docs.ambientcg.com/license/) — [Plaster001](https://ambientcg.com/view?id=Plaster001), [Concrete033](https://ambientcg.com/view?id=Concrete033), [Ground037](https://ambientcg.com/view?id=Ground037), [Asphalt012](https://ambientcg.com/view?id=Asphalt012).

O kit urbano e as seis espécies vegetais estilizadas foram modelados por script no Blender. A atmosfera e o volume de nuvens usam recursos da instalação do Unreal. As cores, os comércios e as fachadas são representações artísticas.

### Guarda-roupa

Oito conjuntos desenhados e modelados para este projeto, com base no roteiro e nas referências locais. Os corpos, os esqueletos e os pesos usados na adaptação são do Lyra Starter Game da Epic Games. As exportações de referência do Blender são arquivos de trabalho do projeto e não devem ser anunciadas como recursos CC0. As duas animações de gesto usam transformações programadas dos ossos e não têm trilha musical. Nenhum modelo de pessoa real, rosto MetaHuman ou pacote externo de personagem foi importado.


## Etapa 3 • Personagens do usuário

O editor encerrou normalmente antes das alterações. A cópia E:\CalmonRoyale_Backups\Personagens_20261216_1214 inclui 1.354 arquivos de conteúdo, 33 de código, configurações, a documentação e as fontes dos personagens. O mapa e os seis GLBs originais foram conferidos. Cada correção do importador preserva a versão anterior do que foi alterado. Não foi feito commit.

### Modelos e animações

| Personagem | Altura | Triângulos próximos | Triângulos distantes |
|---|---:|---:|---:|
| Personagem base | 178 cm | 6.192 | 742 |
| Pistolinha | 150 cm | 9.952 | 1.194 |
| Homem de terno | 180 cm | 7.616 | 912 |
| Mulher de verde | 168 cm | 7.120 | 854 |
| Vaqueiro do Sertão | 178 cm | 7.496 | 898 |
| Guardião da Serra | 178 cm | 9.000 | 1.078 |

1. A limpeza removeu duplicações na malha, fechou bordas, corrigiu as normais, aplicou suavização a 40° e encostou as solas em Z zero. Reduzi a peça torta que atravessava a testa do Pistolinha sem pintar novamente a textura. Cada personagem manteve o mapa de cor de 1.024 × 1.024 e a proporção original. A frente em −Y no Blender passa para +Y no Unreal.
2. Os FBXs de Manny e Quinn exportados do Lyra na etapa anterior foram reaproveitados. Cada rig foi ajustado pelas seções transversais do corpo. Calculei pesos automáticos e transferi pesos dos vértices vizinhos da referência, com limite de quatro influências. A primeira corrida revelou ligações das mãos às coxas. Separei os membros pela conectividade da malha e corrigi a transição de quadril do Pistolinha. Usei um esqueleto próprio, IK Rig, IK Retargeter e um ABP_CR_PersonagemIA por corpo, com Retarget Pose From Mesh alimentado pelo componente invisível do Lyra. As animações originais foram preservadas.
3. O material mestre M_CR_PersonagemIA usa a cor de cada personagem, rugosidade 0,75 e especular 0,4. Reservei os parâmetros Neon e Dourado para as duas máscaras específicas de futuras skins. A dispersão de luz sob a pele foi deixada de fora para evitar custo na GTX 1650. A redução automática almeja 50%, 25% e 12% do total de triângulos. Cada modelo tem um ativo de física com 16 a 19 corpos. As imagens E3_02 documentam as formas antes do material. As E3_03 mostram os corpos texturizados.

As dez provas de pose usam os clipes do Lyra e os emotes do projeto. As vistas de queda e paraquedas usam os clipes de queda e ápice do salto para observar as articulações. A sequência de voo é verificada em partida. O teste lê o ponto de encaixe weapon_r na malha fonte. Ele não mede o contato exato dos dedos em todos os quadros nem o deslizamento de cada pé. Os modelos apresentam rosto pouco definido, dedos fundidos em algumas posições, pequenas interseções, deformações nas axilas e detalhe residual no boné. As costas foram estimadas pela IA.

### Seleção, prévia e gravação

No saguão, G abre o Guarda-Roupa. Clique ou use as setas, depois Equipar ou Enter. J abre os gestos para o personagem parado. A lista inclui Personagem base gratuito, Pistolinha, Homem de terno, Mulher de verde, Vaqueiro do Sertão raro e Guardião da Serra épico. Deixei as outras oito roupas em Clássicos, incluindo a versão anterior do Vaqueiro. As três opções pessoais sem raridade definida usam verde. Os bots têm peso 3 para a base e 1 para cada outro personagem novo. A prova E3_04 gerou 18 imagens, de frente, de costas e correndo. Mostrou seis escolhas entre os 29 bots, com nove usando o personagem base. A cápsula do Pistolinha tem 75 cm de meia altura e 32,5 cm de raio. A altura dos olhos passou de 80 cm para 66,7 cm, mantendo as regras de câmera e os controles originais.

Para evitar que uma nova skin mude a escolha gravada, o jogo salva o identificador estável do ativo. Ao ler um índice da Etapa 2 ele primeiro preserva uma cópia com o sufixo _Etapa2 e associa o índice ao Clássico correspondente. A gravação de teste conservou o Lampião de Prata no novo índice 13. As partidas automatizadas usam CR_Teste_GuardaRoupa, separado da escolha do jogador.

### Skins que aguardam cota

Não foi gerada nenhuma das três skins adicionais. O serviço TRELLIS retornou limite de ZeroGPU no primeiro pedido, para Corredor Noturno, e indicou 23 h 16 min de espera na ocasião. Parei no primeiro aviso. Piloto do Trilhão e Elite Dourada não foram enviados. Não houve novo login, assinatura ou aceite. Os seis GLBs existentes foram suficientes para concluir a integração.

Com cota disponível, execute os comandos abaixo separadamente no PowerShell. Pule modelos que já existirem e pare ao primeiro erro de cota.

```powershell
Set-Location -LiteralPath 'E:\UnrealProjetos\CalmonRoyale_Fontes'
python.exe -B -X utf8 .\Personagens\Ferramentas\gerar_trellis.py .\Personagens\Modelos_IA .\Personagens\Skins_PersonagemBase\03_Corredor_Noturno.png
python.exe -B -X utf8 .\Personagens\Ferramentas\gerar_trellis.py .\Personagens\Modelos_IA .\Personagens\Skins_PersonagemBase\04_Piloto_do_Trilhao.png
python.exe -B -X utf8 .\Personagens\Ferramentas\gerar_trellis.py .\Personagens\Modelos_IA .\Personagens\Skins_PersonagemBase\05_Elite_Dourada.png
```

O arquivo Personagens/Ferramentas/preparar.py reconhece os nove nomes e pula os já processados. Depois da geração, rode no Blender em segundo plano os scripts preparar.py e armar.py, nessa ordem. Os scripts gravam em Personagens/Etapa3. Com o editor fechado e um novo backup, use EditorIA.ps1 Importar, Testar2.ps1 IA2, EditorIA.ps1 Superficies, Testar2.ps1 E3_03 e Testar2.ps1 E3_04. EditorIA.ps1 fica em Personagens/Ferramentas. Testar2.ps1 e Compilar.ps1 ficam em Realismo. Verifique a pele, as mãos, o posicionamento do boné e as articulações das novas malhas antes de disponibilizá-las. A lista carrega somente definições disponíveis. A pasta do plugin para esses ativos é Content/IA.

### Resultado dos testes e decisões de desempenho

O primeiro percurso passou com 30,19 FPS e 2.173,2 MiB no RHI. A segunda tentativa chegou a 31,46 FPS e 2.399,7 MiB, mas o kit não foi confirmado no inventário. A busca do teste passou a verificar se há obstrução e a tentar outro ponto de coleta disponível, exigindo que o contador aumente. A regra de interação do jogador não foi alterada. Para reduzir o custo de desenhar os bots, usei os níveis de detalhe por distância, reduzi a atualização dos que estão longe e reservei animação completa para os próximos ou visíveis. O perfil Médio passou a usar uma cascata de sombra de até 896, menos amostras de nuvens, reserva para superfícies de renderização com mínimo de 205 MiB e 420 MiB para streaming de texturas. Isso pode diminuir a nitidez à distância. O modo Alto continua opcional.

| Ensaio no centro com 30 vivos | FPS | Pico RHI | Pico da placa no intervalo |
|---|---:|---:|---:|
| Etapa 2 | 30,99 | 2.321,0 MiB | 3.012 MiB |
| Etapa 3 final | 33,59 | 2.206,6 MiB | 3.189 MiB |

A medição no log PIE-E3_05-20261216-132558 durou 10,06 s, com 338 quadros a 1920 × 1080 e TSR a 60%. Durante todo o processo desse último teste, o máximo amostrado pela NVIDIA foi 3.283 MiB, incluindo o editor e os outros programas. Isso representa 3,21 GiB, ou 3,44 GB decimais. A coluna RHI é a referência usada pelo roteiro para o jogo. São amostras, sem garantia de uso máximo em todos os instantes. O CSV Medidas-20261216-133129.csv mantém inclusive a tentativa que falhou.

O último teste repetiu saguão, avião, salto, paraquedas automático a 119,97 m e 30 pousos. O jogador manteve 100 de vida. A automação manteve imunidade durante a medição para preservar os 30 vivos e a removeu dos 30 depois. O teste confirmou os dois itens no inventário, dano da zona de 100 para 96, eliminação e vitória. Os deslocamentos até pontos de teste e as eliminações finais são controlados. O teste de rede em duas instâncias locais confirmou que o cliente viu o Homem de terno e o servidor viu o Vaqueiro do Sertão. A conexão foi testada antes do último ajuste do perfil de gráficos. Não houve teste na internet. O teste do jogo foi feito no editor em PIE, sem som. O modo direto -game que apresentou erro de material do Landscape antes desta etapa não faz parte da validação.

O projeto compilou em todas as fases. O script Personagens/Ferramentas/validar_etapa3.py confirmou 1.354 arquivos de conteúdo anteriores intactos por SHA-256, 55 ativos novos e os testes. A galeria reúne as 62 imagens E3. O jogo abre com G no saguão para escolher o personagem. As fotos E3_05 são do fluxo final e a opção E3_Rede de Testar2.ps1 é o teste local com dois jogadores.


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

## Etapa 5 • Cidade e personagens ao entardecer

L_Calmon_Pontos passa a ter 2 × 2 km e sete locais, com Praça Redonda e Casarão do Arroz na posição confirmada. O mapa antigo foi verificado contra o backup. Há quatro níveis de qualidade e um novo provador. No teste controlado de 1080p com 30 participantes, o Médio marcou 89,30 FPS de média, 56,55 de mínimo e 2,90 GB de pico de memória da placa durante a sessão curta. A comparação anterior e os limites do teste ficam no [relatório da Etapa 5](Etapa5/Relatorio.md). A [galeria](Galeria.html) inclui o painel de referência e a [comparação por local](Comparacao_Locais.html) reúne os sete pares de imagens na instalação local. A conversão completa para carregamento por regiões segue pendente. Consulte o [histórico da publicação](https://github.com/mirandadan015-prog/calmon-royale/commits/main/).

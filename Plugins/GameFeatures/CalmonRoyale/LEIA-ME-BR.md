# Calmon Royale

O código da partida fica em `Source/CalmonRoyaleRuntime`. A experiência `B_Calmon_BattleRoyale` usa o personagem, a entrada e o HUD do ShooterCore. A cópia local `LAS_Calmon_Solo` mantém a QuickBar e evita as placas de aliados entre adversários. Cada participante recebe um identificador de equipe exclusivo para que a comparação do Lyra funcione em modo solo. A experiência não inclui `AbilitySet_Elimination` nem a habilidade de reaparecimento automático.

Os ativos `HeroData_CR` e `AbilitySet_CRHero` preservam o pawn `B_Hero_ShooterMannequin`. A animação de entrada `GA_SpawnEffect` foi retirada da cópia local para que o saguão controle o movimento também quando o controlador do cliente remoto ainda está sendo replicado. Durante a experiência, `UCRDanoVisual` encaminha a notificação de dano ao efeito visual original quando há personagem disponível. O adaptador é retirado ao fim da última sessão Calmon.

## Ativar no mapa

1. Com o projeto fechado, compile `LyraEditor` em Win64 Development sempre que mudar o C++.
2. Abra `C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe` com o argumento `"E:\UnrealProjetos\LyraStarterGame.uproject"`.
3. No Content Browser, habilite a exibição dos plugins e abra `/CalmonRoyale/Maps/L_MiguelCalmon`.
4. Acesse **Window → World Settings**. Pesquise por **Default Gameplay Experience** no painel de **Lyra World Settings**. Selecione **B_Calmon_BattleRoyale**, em `/CalmonRoyale/Experiences`. Salve apenas o nível. Para desfazer, escolha **B_ShooterGame_Elimination** no mesmo campo.
5. O teste automático usa a opção temporária `?Experience=B_Calmon_BattleRoyale` no PIE. Ele não altera a experiência padrão nem salva o mapa.

## Configuração

Abra `/CalmonRoyale/Experiences/DA_CRPartida`, uma instância de `UCRConfigPartida`. Edite as propriedades no painel Details, salve o ativo e reinicie o PIE. Os tempos estão em segundos. As distâncias do voo estão em metros e as velocidades em metros por segundo. O vetor do saguão usa centímetros do Unreal.

O limite padrão é de 50 participantes e de 30 no PIE. O servidor completa as vagas com bots. O saguão dura 20 segundos e o resultado fica visível por 10 segundos.

## Voo

A habilidade `UCRSaltoAbility` inicia a trajetória no servidor. O componente `UCRVooComponent` integra a queda com a gravidade e o controle lateral do personagem, limita a velocidade e verifica as colisões. O movimento padrão fica suspenso durante a descida e é restaurado no pouso. Essa escolha conserva o pawn e a classe de movimento que o Lyra já usa.

Use F, Espaço ou o botão inferior do controle para sair do Avião da Feira. Quem permanecer a bordo salta ao fim da rota. W permite mergulhar e A e D controlam o deslocamento lateral. Durante a queda, Espaço ou o botão inferior abre o paraquedas. A abertura padrão ocorre a 120 m do chão. Com o paraquedas aberto, A e D controlam o giro.

## Zona

O catálogo `DA_CRTerritorio` contém a posição de 5.886 casas e 883 pisos acessíveis lidos das instâncias de 101 atores com a etiqueta `CC_E30`. A leitura identifica os pisos pela correspondência entre a base e a laje de 18 cm da casa aberta. Os totais foram comparados com as etiquetas de contagem do gerador. Esse catálogo representa a cidade na data do teste. Se a cidade for regenerada, será necessário reindexá-la.

Em **Zona** no `DA_CRPartida`, edite o raio inicial em metros, as esperas, os tempos de fechamento, os raios de destino e o dano por segundo. A parede usa uma malha de 96 segmentos e o material aditivo de duas faces `M_CRBrilho`. A seta e os metros indicam o próximo círculo. O dano começa somente fora da parede atual e é aplicado pelo GameplayEffect de dano do Lyra.

| Fase | Espera (s) | Fechamento (s) | Raio final (m) | Dano por segundo |
|---|---:|---:|---:|---:|
| 1 | 90 | 60 | 700 | 2 |
| 2 | 60 | 45 | 400 | 4 |
| 3 | 45 | 40 | 200 | 6 |
| 4 | 30 | 30 | 80 | 9 |
| 5 | 20 | 20 | 0 | 15 |

## Itens e inventário

Em **Itens**, ajuste o limite de pontos, a quantidade máxima por casa, a quantidade por local especial e o alcance visual. O padrão reserva seis itens em cada um dos 17 pontos especiais lidos do JSON e distribui os demais entre as casas. O gerador coloca primeiro um item por casa e depois sorteia os extras até o teto de 1.500. A raridade é branca (60%), verde (25%), azul (12%) ou roxa (3%). Nos locais especiais vale o melhor de dois sorteios.

O servidor compartilha a semente e registra as coletas. Cada jogador materializa apenas os pontos próximos em um conjunto reutilizável de até 80 pares de malha e brilho. O catálogo armazena as alturas verificadas por colisão nos 2.751 pontos possíveis da configuração padrão. Posições adicionais usam consulta assíncrona para os visuais e conferência do servidor na coleta. O material `M_CRAura` desenha o brilho sem luzes pontuais. A aparência no chão usa uma paleta local porque os materiais originais do ShooterCore não habilitam instâncias.

Use **E** a até 2,45 m para coletar ou abrir uma caixa. A barra comporta três armas. A munição acrescenta 25 unidades à reserva do item ativo, por padrão. O pacote de cura comum é imediato. O **Colete de Couro** é equipado automaticamente e reduz o dano em 30%. Com vida faltando, use **H** para consumir um **Kit do Posto**, que cura 10 pontos por segundo por cinco segundos. A caixa mantém os itens que não couberem na barra.

## Bots e navegação

O servidor cria uma cópia em memória de `BT_Lyra_Shooter_Bot` e instala os serviços `IrParaZona` e `PegarLootPerto`. Os bots escolhem o momento de saltar, abrem o paraquedas, procuram itens por 30 a 60 segundos e dão prioridade ao deslocamento quando estão em risco. A aquisição de alvo usa linha de visão e a chave `TargetEnemy` da árvore original.

A cidade não tinha malha de navegação. Foram adicionados dois atores externos próprios com a etiqueta `CR_Navegacao`. O volume cobre 2.020 × 2.020 m. A construção dos 6.285 blocos Recast levou 53,29 s na máquina de teste e o pacote de dados ocupa cerca de 40 MiB. O modo **Dynamic Modifiers Only** conserva a geometria pré-calculada e atualiza as áreas atingidas por modificadores em tempo de execução. Mudanças estruturais na cidade exigem reconstruir a navegação. Os dois pacotes novos estão em `Content/__ExternalActors__/Maps/L_MiguelCalmon/`.

## Teste de aceitação manual

1. Escolha **Play → New Editor Window (PIE)**. Nas opções de multiplayer, use **Play As Listen Server**, dois jogadores e execução no mesmo processo. Clique em **Play**.
2. Verifique nos dois HUDs se o contador chega a 30, com dois jogadores e 28 bots. Tente andar no saguão. Espere terminar a contagem de 20 s.
3. Salte com **F** no cliente. Teste o mergulho e abra o paraquedas com **Espaço**. Na janela do servidor, permaneça a bordo até a ejeção e espere a abertura automática.
4. Confirme que o personagem volta a caminhar sem dano no pouso. Procure o brilho no mercado, na feira, nas praças ou no interior das casas acessíveis. Use **E** e confira a QuickBar.
5. Siga a seta do HUD. Observe a primeira espera de 90 s e o fechamento de 60 s. Fora da parede atual, confira a perda de vida. Volte à zona e, com um kit, use **H**.
6. Elimine um bot, confira a caixa e abra-a com **E**. Confira se o jogador eliminado recebe a colocação e permanece fora da rodada.
7. Termine como último sobrevivente. Verifique **CALMON É SEU!**, a colocação #1 e a volta ao saguão depois de 10 s.

## Repetir os testes automáticos

Feche o editor antes de compilar. Os comandos seguintes são para PowerShell. Cada teste cria duas instâncias de PIE e fecha a sessão de editor iniciada para o teste. Use uma sessão separada do trabalho de edição.

```powershell
$engine = 'C:\Program Files\Epic Games\UE_5.9\Engine'
$projeto = 'E:\UnrealProjetos\LyraStarterGame.uproject'
& "$engine\Build\BatchFiles\Build.bat" LyraEditor Win64 Development "-Project=$projeto" -WaitMutex -NoHotReload -NoUBA -ForceUnity -DisableAdaptiveUnity -MaxParallelActions=2
```

Depois da compilação, defina `$teste` entre 1 e 5 e execute uma vez por cenário.

```powershell
$teste = 1
$opcoes = @($projeto, '/CalmonRoyale/Maps/L_MiguelCalmon', '-Experience=B_Calmon_BattleRoyale',
    "-CRTeste=$teste", '-CRPerfil', '-NoP4', '-NoSound', '-NoLiveCoding', '-Unattended',
    '-NoAutoSave', '-RenderOffscreen', '-windowed', '-ResX=960', '-ResY=540',
    '-ExecCmds="PixelStreaming2.Editor.AutoStreamPIE 0,t.MaxFPS 45"')
Start-Process -FilePath "$engine\Binaries\Win64\UnrealEditor.exe" -ArgumentList $opcoes -WindowStyle Hidden -Wait
Select-String -Path 'E:\UnrealProjetos\Saved\Logs\LyraStarterGame.log' -Pattern 'CR_TEST|CR_LOOT|CR_BOT|CR_PIE'
```

Procure `CR_TEST PASS` no fim do cenário. O teste 1 exercita o fluxo e provoca eliminações controladas para verificar o fim da partida. O 2 acompanha o voo e cada pouso. O 3 acelera as fases da zona numa cópia da configuração. O 4 verifica o inventário, os efeitos, a caixa, a coleta e o custo do gerador. O 5 posiciona os bots em pontos de teste navegáveis e verifica as decisões da árvore. Os testes de geometria também estão registrados como `Calmon.Rotas` e `Calmon.Zona.Contencao`.

## Validação local em 15/12/2026

Ambiente confirmado no Windows com UE 5.9.0 (CL 61469031), Visual Studio Community 2022 17.14.47, MSVC 14.44.35230 e SDK 10.0.26100.0. O Lyra original compilou antes de receber o módulo. A compilação foi agrupada e limitada a duas ações simultâneas por causa da memória disponível. O teste usou duas janelas de 720 × 405 em PIE no mesmo processo, com DirectX 12, renderização fora da tela e áudio desligado.

| Cenário | Resultado observado |
|---|---|
| Fluxo integrado | Dois jogadores e 28 bots. As duas instâncias concordaram com a posição #23 do cliente. O último sobrevivente ficou com #1 e o próximo saguão começou após 10 s. |
| Voo | 360 rotas verificadas, 30 pousos distintos, 29 aberturas automáticas e uma abertura manual. A câmera local e a ejeção no fim da rota foram verificadas. |
| Zona | 5.000 círculos contidos. Cinco fases replicadas em tempo reduzido. O jogador dentro da área inicial não sofreu dano. Fora dela, a vida caiu de 100 para 39 na regressão. |
| Inventário | A QuickBar recebeu três itens e recusou o quarto. O colete reduziu 80 pontos de dano para 56. O kit recuperou 50 em cinco segundos. O cliente recebeu três itens, um kit e um colete da caixa. |
| Bots | 28 bots em posições navegáveis. O cenário registrou 31 coletas e 234 acertos de bots. O maior deslocamento observado durante a ida para a zona foi de 82,61 m. |

A última sequência de cinco testes foi aprovada sem erros de execução do PIE. O cenário de loot usou `stat game` e um contador de tempo no `Tick` do gerador. Em 334 amostras do servidor local, o percentil 95 foi de 0,0100 ms e o máximo foi de 0,4885 ms. Havia três pares visuais ativos no fim da execução. Na execução anterior, com 11 pares visíveis no fim, o máximo foi de 0,3995 ms em 331 amostras. O orçamento de 2 ms foi atendido nessas medições. A amostra não inclui os demais sistemas do jogo, a carga inicial dos ativos ou o processamento da GPU. Em versões anteriores houve picos ao criar objetos e consultar o piso, o que levou à adoção do catálogo de alturas e do reaproveitamento das instâncias.

## Integridade e backup

O backup anterior à implementação fica em `E:\CalmonRoyale_Backups\20261215-191132`. A comparação SHA-256 dos 742 arquivos originais acompanhados no plugin incluiu mapas, cidade, atores e objetos externos. O único ativo original do plugin atualizado foi o GameFeatureData `CalmonRoyale.uasset`. O descritor `CalmonRoyale.uplugin` também foi atualizado. A comparação com o backup incluiu o arquivo do projeto, 496 arquivos de código do projeto, 46 de configuração e 287 de código e conteúdo do ShooterCore.

## Limites e avisos conhecidos

- O mapa permanece com a experiência anterior até a troca manual. O teste selecionou a nova experiência apenas durante as sessões do editor.
- A validação cobriu o editor em modo Listen Server. Faltam a avaliação visual com as teclas físicas, o teste de áudio, o pacote distribuível, o servidor dedicado e a carga de 50 participantes. As confirmações de salto e abertura manual usaram as chamadas de rede dos controles. As eliminações finais no cenário 1 foram provocadas pela automação.
- Os registros anteriores do editor já mostravam avisos de HLOD e de mobilidade nas vias da cidade e 14 mensagens genéricas `LogAutomationTest: Error: Condition failed` na inicialização. A compilação do Lyra original também mostrou um aviso de dependência do Fab. Os avisos da cidade foram mantidos para preservar os atores existentes.
- O PIE pode usar bastante memória virtual. O C: tinha 24,53 GiB livres no diagnóstico e chegou a aproximadamente 8 GiB durante as sessões. Após o encerramento das sessões, havia 25,84 GiB livres no C:. A paginação e o carregamento de células podem reduzir o desempenho geral.
- A zona não inclui minimapa. A orientação usa a seta, o tempo e a distância até o próximo círculo. O visual do avião, do paraquedas, dos itens novos e das caixas usa malhas simples.

## Etapa 2 • Parte A

O perfil padrão do Calmon usa escalabilidade Média, TSR, sombras em cascata, duas cascatas e limite de 576 MiB para o streaming de texturas. A opção -CRAlto ativa o perfil mais pesado durante a partida. O tamanho do pool é uma parcela do uso de memória e não corresponde à VRAM total. A resolução da janela de medição é 1920 × 1080. A porcentagem de resolução do jogo é registrada no log. O editor pode redimensionar a área da interface ao tirar as capturas.

O teste percorre o mapa configurado em World Settings. Ele cria um jogador e 29 bots. A rota, o ponto de observação no centro e os deslocamentos até os itens são controlados somente no teste. A abertura automática usa a lógica da partida. O teste encurta o fechamento da zona, aplica um efeito de dano do jogador a um bot e encerra os demais bots para conferir o resultado. Essa etapa não mede a habilidade de combate dos bots nem simula uma rodada competitiva completa.

O protótipo do Avião da Feira e o velame vêm de CalmonRoyale_Fontes\Blender\voo.py. O arquivo Feira.blend contém as malhas em metros e Feira.json guarda o intercâmbio em centímetros. O código de importação cria três níveis de detalhe em malhas estáticas separadas. As hélices giram separadamente e o som é um efeito de motor por ruído filtrado e pulsos de escape. As medições com -NoSound não validam a saída de áudio.

### Repetir no PowerShell

Com o projeto fechado, a partir de E:\UnrealProjetos\CalmonRoyale_Fontes\Realismo, execute Compilar.ps1, depois Testar2.ps1 A. As imagens vão para a pasta Prints e os logs ficam ao lado dos scripts. Medir.py cria o CSV com as medições do RHI e da NVIDIA. Auditar.py confere a presença das tags dos atores originais. Os testes usam o editor em segundo plano.

O script HLOD.ps1 A salva uma cópia do mapa e dos pacotes externos, depois chama o comando abaixo. SetupHLODs identifica as células e os atores de representação à distância. BuildHLODs constrói as representações. Repita após mudar a geometria ou as camadas e com o projeto fechado.

    & "C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" "E:\UnrealProjetos\LyraStarterGame.uproject" /CalmonRoyale/Maps/L_MiguelCalmon -run=WorldPartitionBuilderCommandlet -Builder=WorldPartitionHLODsBuilder -SetupHLODs -BuildHLODs -AllowCommandletRendering -NoP4 -Unattended

[Documentação do World Partition e HLOD da Epic](https://dev.epicgames.com/documentation/unreal-engine/world-partition-hierarchical-level-of-detail-in-unreal-engine)

A medição de 10 s com 1 jogador e 29 bots começou com 30 participantes por partida. No fim da amostra de referência havia 29 vivos, com 30,97 FPS e 2.867 MiB no RHI. Após os ajustes havia 26 vivos, com 27,44 FPS e 2.182,4 MiB no RHI. O valor de 40 FPS não foi atingido. O ensaio registra um intervalo de jogo e pode variar com a distribuição dos bots e o carregamento das células. A amostra preliminar de 1920 × 1048 não entra nessa comparação.

Abertura automática observada a 119,15 m, pouso com 100 de vida, 30 pousos, duas coletas, dano fora da zona, eliminação e tela de vitória confirmados em PIE. O construtor processou 210 HLODs com 706 avisos e zero erros. Os avisos de camada inválida caíram de 558 ocorrências para zero. Há avisos de localização e de anexação de componentes em vias, além dos avisos anteriores de cor de equipe no HUD de eliminações do Lyra. Os 292 arquivos originais de atores com tags da cidade foram conferidos por SHA-256 sem divergências. A cópia do mapa que o usuário deixou marcada para salvamento está em E:\CalmonRoyale_Backups\Realismo_20261215_A\L_MiguelCalmon_usuario.umap.

## Etapa 2 • Parte B

As moradias ficam nas Data Layers Cidade_V1 e Cidade_V2 em /CalmonRoyale/Cidade/V2. A primeira contém os 101 pacotes residenciais procedurais. A segunda contém 57 setores de moradias gerados dos polígonos. No editor, ajuste a visibilidade das camadas no painel Data Layers. Para mudar o que aparece no jogo, ajuste também o estado inicial de execução, com Activated na escolhida e Unloaded na outra. Salve os dados de camada e recarregue o mapa. O catálogo da partida escolhe os pisos correspondentes à camada V2 quando ativa. A troca não desfaz o material de solo. A versão anterior do Landscape usava /CalmonRoyale/Cidade/Chao/M_Sertao_56874ac311883c78. O backup completo anterior à parte B fica em E:\CalmonRoyale_Backups\Realismo_20261215_B.

As formas foram projetadas em metros locais com X para leste e Y para sul. Os candidatos eram 5.675 do Google com confiança mínima de 0,70, 3.539 da Microsoft e 13 do OpenStreetMap. O processo rejeitou sobreposições acima de 50% da área da menor forma, em ordem de prioridade OSM, Google e Microsoft. O arquivo Realismo/V2/predios.geojson preserva 7.355 registros distintos. O loteamento usa retângulos orientados inscritos nos polígonos. Não reproduz todos os recortes de construções irregulares. As regras excluíram 767 formas irregulares, 411 por tamanho, 125 estreitas, 71 sobre vias, 25 próximas a marcos ou água e 24 de borda.

Foram montadas 5.932 casas. Há 1.244 entradas, 481 comércios e 307 sobrados. O piso usa a maior amostra de terreno entre as quinas e o centro, com fundação até abaixo da amostra mais baixa. O cadastro da V1 foi preservado. As alturas dos prédios e os tipos de fachada são estimados. Os marcos anteriores continuam no mapa. A comparação com o OSM está em CalmonRoyale_Fontes/referencias.md. Faltam confirmação de campo da torre e conferência visual dos degraus e de cada marco.

O recorte WorldCover gerou as máscaras árvore, arbusto, campo, cultivo, construído, solo e água. A máscara rural e duas escalas de ruído alimentam o material do Landscape. As vias continuam como geometria própria. A cobertura do solo também originou 2.119 amostras com elevação e densidade para a vegetação. O plugin Water recebeu um lago e sete eixos de córrego maiores que 50 m. A opção de afetar o Landscape foi verificada nos oito atores. A extensão efetiva da escavação e a continuidade das margens precisam de inspeção. Duas áreas do OSM sem confirmação no WorldCover ficaram fora do jogo para evitar inundar a cidade.

O construtor de HLODs processou 325 atores com zero erros e 706 avisos. O teste inicial da V2 registrou 27,69 FPS e pico de 2.176,8 MiB no RHI. A amostra A de referência ficou em 27,44 FPS e 2.182,4 MiB. Os scripts de geração e auditoria ficam em CalmonRoyale_Fontes/Realismo. Confira CREDITOS.md antes de distribuir o jogo ou os dados.

Após a integração do material e do ativo PCG_Caatinga, o ensaio em 1920 × 1080 confirmou o pouso e registrou 29,57 FPS e 2.208,1 MiB no RHI, com 24 vivos ao fim da amostra. O cálculo dos pontos parte das classes do WorldCover e exclui as edificações, os marcos, a água e a malha viária. O ativo é uma nuvem de pontos PCG gerada em editor, sem regeneração por quadro.

## Etapa 2 • Parte C

O padrão Médio usa TSR a 60%, céu atmosférico, volume de nuvens com amostragem reduzida, luz solar de 15h30, neblina, pós-processamento quente, sombras em cascata, SkyLight e o controle de oclusão por campos de distância ligado. O modo opcional -CRAlto solicita Lumen por software, mais amostras e 83% de resolução. Lumen no Médio e sombras virtuais ficaram desligados para poupar a GTX 1650. -CRHora=16.5 altera o sol para 16h30 e aceita hora decimal entre 6,2 e 17,8. O relógio é artístico.

Blender/sertao.py gera 26 modelos e o arquivo Sertao.blend. As fachadas preservam a estrutura de paredes, vãos, lajes, pisos e telhados da parte B. O kit acrescenta grades, toldos, platibandas, caixas e portas. Os novos modelos foram importados com Nanite e 3 LODs. O volume estrutural usa instâncias dos módulos simples, inclusive em casas que não têm interior. O sistema distribui os adornos conforme o tipo de imóvel. Não houve substituição individual de todas as paredes por modelos do Blender. O inventário de rua inclui os veículos genéricos, placas, entulho, postes, fiação, lombadas e mobiliário urbano. As portas de 1.244 entradas giram por proximidade local, sem bloquear a navegação ou replicar a posição.

A montagem usou 107.954 instâncias com dados de cor e 12.276 novos objetos, dos quais 1.814 são plantas distribuídas a partir dos pontos PCG. As seis espécies foram modeladas de forma estilizada, com movimento leve no material. O reboco usa variação por instância, faixa de desgaste e um tom mais escuro nas cotas baixas. As vias recebem os novos materiais em tempo de execução. Usos.py habilita os usos dos materiais para instâncias, vias e Nanite. O construtor de HLODs processou 347 atores com 0 erros e 706 avisos.

O ensaio anterior registrou 29,57 FPS e 2.208,1 MiB. A primeira medição C registrou 21,23 FPS e 2.351,9 MiB no RHI com 24 vivos. O perfil padrão reduz a frequência de atualização de movimento e animação de bots distantes no jogo local. Os testes de carga C e D em CRRealismo.cpp aplicam imunidade somente na automação de editor para manter 30 vivos durante toda a medição. O teste A continua com dano.

O segundo teste C passou com 30 vivos, 30,77 FPS, 2.240,2 MiB no RHI e pool de 576 MiB. A meta de 40 FPS ainda não foi atingida. O teste mediu 88° na abertura da porta e encontrou 708 superfícies de rua no conjunto carregado. Consulte C_05_Centro.png e C_07_Entrada.png.

## Etapa 2 • Parte D

G abre o Guarda-Roupa no saguão. Escolha um conjunto na lista ou com as setas. Use Equipar ou Enter para confirmar. A seleção é salva localmente em CR_GuardaRoupa. J mostra o menu de emotes no saguão e em combate. Com o personagem parado, escolha 1 para comemorar ou 2 para o forró. Os emotes duram 3,2 segundos e não têm música. O movimento normal continua usando as animações do Lyra.

Blender/trajes.py produziu oito conjuntos com os corpos de referência do projeto, pesos transferidos por proximidade e ajustes de cabeça e saia. O kit usa seis slots de material por conjunto. Os arquivos Trajes_Manny.blend e Trajes_Quinn.blend contêm as peças e as armaduras. Os ativos DA_CR_Traje_00 até 07 fornecem nome, raridade, corpo, descrição das peças, referências de materiais e cores. O campo CabecaMetaHuman é opcional, com LOD 3 ou superior. O guia está em CalmonRoyale_Fontes/GUIA-METAHUMAN.md. Não foram importados rostos externos.

As operações de Character Parts do controlador e do peão do Lyra instanciam ACRModelo. A escolha é replicada por UCRTrajes. Os bots recebem combinações sorteadas. O teste D confirmou oito aparências entre 30 personagens, conferiu a leitura do SaveGame separado CR_Teste_GuardaRoupa, os gestos, as oito prévias e a porta. O saguão da automação é prolongado para registrar as capturas, sem mudar o tempo da partida jogável. Em dois mundos do PIE conectados pelo endereço local, o cliente recebeu Mototaxista e o servidor recebeu Baiana de Saia. As duas instâncias confirmaram as escolhas remotas e os modelos correspondentes. Não houve publicação na internet.

A parte C registrou 30,77 FPS e 2.240,2 MiB no RHI. A primeira rodada D registrou 34,45 FPS e 2.262,9 MiB. A revisão final ficou em 30,99 FPS e 2.321 MiB com 30 vivos em 1920 × 1080. A taxa ainda está abaixo da meta de 40 FPS. A auditoria confirmou 1.330 arquivos de conteúdo da cópia anterior às skins sem mudança. Em algumas poses ainda há interseções nos tecidos, principalmente com os braços elevados e entre as pernas. Veja as 19 imagens D em Prints. Repita Testar2.ps1 D para o ensaio de carga e Testar2.ps1 RedeD para o teste local de replicação. O relatório consolidado é CalmonRoyale_Fontes/RELATORIO-REALISMO.md.

## Verificação final com dano

A rodada Final em 16/12/2026, após a integração do Guarda-Roupa, confirmou os 30 pousos, o paraquedas a 119,27 m, vida 100 no pouso, os dois itens coletados, a zona reduzindo a vida de 100 para 96, a eliminação e a tela CALMON É SEU! em primeiro de 30. A automação de resultado usa reposicionamento, zona acelerada e eliminações controladas. As 12 imagens Final foram feitas diretamente da janela da partida em 1920 × 1080. A medição ficou em 35,27 FPS e 2.302,1 MiB, com 21 vivos ao final da amostra. A referência de carga contínua continua sendo D com os 30 vivos.

Para repetir no diretório CalmonRoyale_Fontes/Realismo, use .\Testar2.ps1 Final com o editor fechado. Veja a sequência em CalmonRoyale_Fontes/Galeria.html e o relatório em CalmonRoyale_Fontes/RELATORIO-REALISMO.md.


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

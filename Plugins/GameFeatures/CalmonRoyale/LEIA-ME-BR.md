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

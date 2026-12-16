# Calmon Royale — Etapa 1: regras de battle royale (avião, paraquedas, zona, loot, vitória)

Você está rodando **localmente** no PC do usuário (Windows 11). Trabalhe direto no projeto, sem gerar ZIP.

## Onde está tudo
- Unreal Engine 5.9 fica em `C:\Program Files\Epic Games\UE_5.9`.
  - O Epic Launcher não registra essa instalação. Abra sempre pelo `UnrealEditor.exe`.
- O projeto é o Lyra Starter Game, em `E:\UnrealProjetos\LyraStarterGame.uproject`. Ele tem código C++, na pasta `Source\LyraGame`.
- O nosso Game Feature (já ativo) fica em `E:\UnrealProjetos\Plugins\GameFeatures\CalmonRoyale\`.
  - GameFeatureData: `/CalmonRoyale/CalmonRoyale`.
- O mapa é `/CalmonRoyale/Maps/L_MiguelCalmon`, com World Partition.
  - Terreno de cerca de 2 km × 2 km, centrado na origem: X e Y vão de −100800 a +100800 cm.
  - Altitude entre 521 e 683 m. O pixel 32768 do heightmap corresponde a Z=0 e equivale a 601,9 m.
- A cidade (ruas, 5.886 casas, igreja, praças e postes) foi gerada pelo pacote `E:\CalmonCidade`.
  - Os atores dela têm a tag `CalmonCidade` e tags que começam com `CC_`. **Nunca altere nem apague esses atores.** Só leia.
  - As casas em que dá para entrar estão nos lotes da etapa 30 (`CC_E30`), item `acessiveis`.
- Dados geográficos: `E:\UnrealProjetos\CalmonRoyale_Fontes\MiguelCalmon_dados.json`. Tem ruas, áreas e 45 pontos em metros (campo `xy_m`) relativos ao centro do mapa.
- O PC tem uma GTX 1650 de 4 GB e cerca de 20 GB de RAM. **Desempenho é requisito.**

## Lições aprendidas (não repita estes erros)
1. **Experiência que não é encontrada.** Uma `LyraExperienceDefinition` criada em `/CalmonRoyale/Experiences` deu "failed to resolve into an asset ID".
   - Para que o Asset Manager encontre, adicione em `/CalmonRoyale/CalmonRoyale` (GameFeatureData) um item em **Primary Asset Types to Scan**: tipo `LyraExperienceDefinition`, classe `LyraExperienceDefinition`, diretório `/CalmonRoyale/Experiences`.
   - Faça o mesmo para `LyraExperienceActionSet`, se usar.
   - Para referência, veja como o `ShooterCore.uasset` faz isso.
2. **World Settings por Python.** O campo `Default Gameplay Experience` do `LyraWorldSettings` não pode ser alterado por Python ("cannot be edited on instances"). Deixe o usuário trocar à mão e explique o passo exato.
   - Hoje o mapa usa `B_ShooterGame_Elimination`.
3. **HISM em Python.** Defina a malha e adicione as instâncias com o componente Movable. Só torne Static no final, porque o Unreal recria o componente a cada mudança.
4. **Compilação.** O executável do editor não pode estar aberto. Compile com:
   ```
   "C:\Program Files\Epic Games\UE_5.9\Engine\Build\BatchFiles\Build.bat" LyraEditor Win64 Development -Project="E:\UnrealProjetos\LyraStarterGame.uproject" -WaitMutex -NoHotReload
   ```
   - Se faltar Visual Studio ou MSVC, **pare e avise o usuário**. Ele precisa instalar o Visual Studio 2022 com a carga "Desenvolvimento de jogos com C++" e o Windows SDK. Não tente contornar.
5. Antes de mudar qualquer arquivo que já existe fora do plugin CalmonRoyale, faça backup em `E:\CalmonRoyale_Backups\<data-hora>\`. Prefira **não** mexer em `Source\LyraGame` nem no `ShooterCore`: tudo novo vai dentro do plugin CalmonRoyale.

## Arquitetura
- Crie um módulo C++ **dentro do plugin**: `Plugins\GameFeatures\CalmonRoyale\Source\CalmonRoyaleRuntime`.
  - Tipo Runtime, dependências `LyraGame`, `ModularGameplay`, `GameplayAbilities`, `GameplayTags`, `CommonUser` e o que mais for preciso.
  - Atualize o `.uplugin`.
- Toda a lógica de rede deve ser **replicada e com autoridade do servidor**: o jogo vai ser multiplayer. Teste em PIE com 2 jogadores (Listen Server) além dos bots.
- Os valores ficam expostos como `UPROPERTY(EditAnywhere)` e num **DataAsset** `UCRConfigPartida` (tempos, danos, raios, quantidade de loot). Assim o usuário ajusta sem programar.
- Crie a experiência **`B_Calmon_BattleRoyale`** em `/CalmonRoyale/Experiences/`, baseada na `B_ShooterGame_Elimination`:
  - mesmo pawn, HUD e armas do ShooterCore;
  - **sem respawn** (não incluir o ability de auto-respawn);
  - sem times fixos: modo solo, todos contra todos;
  - componentes de GameState novos, listados abaixo, adicionados por `GameFeatureAction_AddComponents`.

## O que construir, na ordem. Teste cada item antes de passar para o próximo.

### 1. `UCRFluxoPartidaComponent` (GameState)
- **Fases:** `Saguao`, `Aviao`, `Queda`, `Combate`, `Fim`.
- **Saguão:** 20 s de contagem com os jogadores parados num ponto fora do mapa. Completa com bots até **50 participantes** (configurável, padrão 30 no PIE por causa da GTX 1650).
- **Fim:** quando restar 1 vivo, mostra "BOOYAH" como texto de vitória. Use um texto **nosso**, por exemplo **"CALMON É SEU!"**. Não use marcas ou frases de outros jogos.
  - Mostre a colocação de cada jogador ("#12 de 50") e volte ao saguão depois de 10 s.
- Contador de vivos no HUD, num widget novo e simples (UMG feito em C++ ou um Widget Blueprint criado por script).

### 2. Avião e paraquedas
- **`ACRAviao`:**
  - A rota é uma reta aleatória que cruza o mapa a cerca de 900 m acima do terreno, passando a menos de 600 m do centro.
  - Velocidade de cerca de 60 m/s. Malha simples: um corpo de cilindro e asas de cubo, sem marca. Use `/Engine/BasicShapes`.
- **Embarque e salto:**
  - Os jogadores ficam "dentro" do avião com a câmera seguindo.
  - A tecla **F** (e o botão de pular) salta. No fim da rota, todos são ejetados.
  - Os bots saltam em pontos aleatórios ao longo da rota.
- **Queda livre:**
  - Velocidade terminal de 50 m/s, mergulho com W até 70 m/s e controle lateral.
  - Câmera um pouco mais afastada.
- **Paraquedas:**
  - Abre automático a 120 m do chão, ou antes com espaço.
  - Desce a 6 m/s, anda para frente a 12 m/s e vira suave.
  - Mostre um paraquedas simples: meia esfera colorida com as cores do jogador.
- **Pouso:** volta ao movimento normal do Lyra, sem dano de queda.
- Implemente com um `UCharacterMovementComponent` customizado **ou** um GameplayAbility que ajusta gravidade, `AirControl` e velocidade.
  - Escolha o que for mais estável com o pawn do Lyra e explique a escolha.

### 3. Zona (`ACRZona`)
- Cilindro visível com material translúcido azul-arroxeado e borda brilhante, nos dois lados da parede. Precisa ser barato para a GPU: sem translucência pesada e com uma malha só.
- **Fases (tempos em segundos):**

  | Fase | Espera | Fechamento | Raio final | Dano por segundo |
  |---|---|---|---|---|
  | 1 | 90 | 60 | 700 m | 2 |
  | 2 | 60 | 45 | 400 m | 4 |
  | 3 | 45 | 40 | 200 m | 6 |
  | 4 | 30 | 30 | 80 m | 9 |
  | 5 | 20 | 20 | 0 | 15 |

- **Raio e centro:**
  - O raio inicial cobre o mapa inteiro.
  - O círculo seguinte é sorteado **inteiro dentro do anterior**, com preferência para áreas com casas (use os atores `CC_E30` para medir a densidade).
- **Dano:** aplique por `GameplayEffect` de dano do Lyra, para manter a morte, o feed de eliminações e as câmeras funcionando. Não altere a vida diretamente.
- **HUD:**
  - Distância até a zona segura e tempo até o próximo fechamento.
  - O minimapa pode ficar para a etapa 2. Por enquanto, uma seta na tela já resolve.

### 4. Loot (`ACRGeradorLoot`)
- **Onde aparece:** ao começar a partida, espalha itens no chão:
  - dentro das casas acessíveis (`CC_E30`, `acessiveis`), em 1 a 3 pontos por casa, sobre o piso, com trace para baixo para encostar no chão;
  - nas praças, no mercado, na feira e no estádio (pontos do JSON), com raridade maior.
- **O que aparece:** use as **armas e pickups que já existem no ShooterCore**: pistola, rifle, escopeta, munição e cura.
  - Veja `ULyraPickupDefinition`, `WeaponPickupData` e o `B_WeaponSpawner`, e reaproveite as definições.
  - Itens novos: **colete** (reduz o dano em 30%, por GameplayEffect) e **kit médico** (+50 de vida em 5 s, por ability). Use malhas simples por enquanto.
- **Raridade:**

  | Cor | Chance |
  |---|---|
  | branco | 60% |
  | verde | 25% |
  | azul | 12% |
  | roxo | 3% |

  - Mostre um brilho colorido no chão, com uma luz barata ou um decal (**sem** point light por item).
- **Desempenho:** no máximo 1.500 itens no mapa.
  - Use pooling ou spawn por região, só perto dos jogadores, com World Partition ou distância.
  - Medida: menos de 2 ms de CPU por frame no `stat game`.
- **Inventário:** use o `ULyraInventoryManagerComponent` e a QuickBar do Lyra.
  - 3 armas mais itens. Ao morrer, o jogador solta tudo numa **caixa de loot** que os outros podem abrir com a tecla **E**.

### 5. Bots
- Os bots do Lyra precisam:
  - saltar do avião;
  - pousar;
  - procurar loot próximo por 30 a 60 s;
  - andar para dentro da zona quando estiverem fora ou ela estiver fechando;
  - atacar quem estiver em linha de visão.
- Reaproveite o Behavior Tree ou StateTree do ShooterCore e acrescente só o necessário: um serviço ou tarefa "IrParaZona" e um "PegarLootPerto".
- Se faltar NavMesh, gere um `NavMeshBoundsVolume` cobrindo a cidade, em modo Dynamic Modifiers Only, e explique o custo.

## Regras de originalidade
- Copie só a **sensação** das mecânicas do gênero, como avião, zona, loot e raridade.
- Não use nomes, ícones, sons, textos ou visuais de Free Fire, PUBG, Fortnite etc.
- Os nomes no jogo devem ser originais e baianos, por exemplo "Zona", "Avião da Feira", "Colete de Couro" e "Kit do Posto".

## Entrega
1. Antes de começar, rode um diagnóstico:
   - a versão do UE;
   - se o MSVC e o Windows SDK estão disponíveis;
   - se o projeto compila sem mudanças;
   - o espaço livre no C: (está em cerca de 15 GB; avise se algo for passar disso).
2. Implemente um item por vez:
   - compile;
   - abra o editor com `UnrealEditor.exe "E:\UnrealProjetos\LyraStarterGame.uproject"`;
   - rode os testes automáticos que fizer sentido (Automation Tests para a matemática da zona e a escolha de círculos, por exemplo);
   - **só passe ao próximo item quando o atual funcionar**.
3. No fim, escreva `E:\UnrealProjetos\Plugins\GameFeatures\CalmonRoyale\LEIA-ME-BR.md` com:
   - o que foi criado e onde;
   - como trocar a experiência do mapa (o passo manual no World Settings);
   - como ajustar o `UCRConfigPartida`;
   - um teste de aceitação passo a passo: apertar Play, esperar o saguão, saltar, abrir o paraquedas, pousar, pegar uma arma, ver a zona fechar, tomar dano fora dela, matar um bot e chegar à tela de vitória;
   - os problemas conhecidos.
4. Não faça commits em git nem apague nada fora do plugin.

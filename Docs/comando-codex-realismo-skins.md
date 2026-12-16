# Calmon Royale — Etapa 2: ajustes, cidade fiel à realidade, visual realista, personagens e skins

Você é o Codex **local** no Windows do usuário. Trabalhe direto em `E:\UnrealProjetos`, como na etapa 1.

## Estado atual (confirmado jogando em 15/12/2026)

**Funcionando:**
- Experiência `B_Calmon_BattleRoyale`, que já está no World Settings de `L_MiguelCalmon` (salvo).
- Avião da Feira, salto com F, queda livre e o HUD de zona e vivos.

**Ainda não validado jogando:** paraquedas, pouso, loot, a zona fechando com dano e a tela de vitória.

**Problemas vistos na tela:**
- A mensagem vermelha "memória de vídeo ultrapassada" aparece o tempo todo. O PC tem uma **GTX 1650 de 4 GB** e cerca de 20 GB de RAM.
- O avião e o paraquedas são formas básicas.
- As casas, árvores e postes são blocos lisos, com cara de maquete.
- `MapCheck` avisa que os atores `CC • ...` têm uma camada de HLOD inválida: `/CalmonRoyale/Cidade/V1/Lotes/HLOD_CC_Instancias`.

**O que existe:**
- Projeto Lyra com o plugin `Plugins\GameFeatures\CalmonRoyale` (módulo `CalmonRoyaleRuntime`).
- O Visual Studio 2022 está em `E:\VisualStudio2022`.
- A cidade foi gerada pelos scripts de `E:\CalmonCidade\CalmonCidade` (etapas 10 a 60). Veja como funcionam antes de mexer, porque eles marcam cada ator com as tags `CC_*`.
- Dados: `E:\UnrealProjetos\CalmonRoyale_Fontes\MiguelCalmon_dados.json`, com coordenadas em metros a partir do centro do mapa.
  - O centro fica em cerca de **-11,429 de latitude e -40,5955 de longitude**.
  - O terreno é 2017 × 2017 com 1 m por pixel e vai de −100800 a +100800 cm.
- Backups ficam em `E:\CalmonRoyale_Backups\`.

## Regras gerais (valem para todas as partes)
1. **Orçamento da GTX 1650:**
   - 1080p em escalabilidade **Média** com **40 FPS ou mais** no centro da cidade, com 30 participantes.
   - **VRAM abaixo de 3,3 GB** (meça com `stat RHI` e `r.Streaming.PoolSize`).
   - Meça antes e depois de cada parte e registre os números no relatório.
   - Se uma melhoria visual furar o orçamento, crie um nível de qualidade "Alto" opcional e deixe o padrão leve.
2. **Licenças:** use somente fontes que permitem uso em jogo:
   - **CC0:** Poly Haven, ambientCG;
   - **CC BY:** ESA WorldCover, Google Open Buildings;
   - **ODbL:** OpenStreetMap, Microsoft Building Footprints;
   - **CC BY-SA**, só como referência visual: Mapillary.
   - Crie `CREDITOS.md` com a atribuição exigida por cada fonte.
   - **Não** use imagens do Google Maps, Google Earth ou Street View, nem texturas extraídas delas (os termos proíbem).
   - Imagem de satélite da Esri ou do Bing pode servir **só como referência visual para você analisar**. Nunca como textura dentro do jogo.
3. **Originalidade:** nada de personagens, skins, nomes ou visuais de Free Fire, Fortnite, PUBG etc.
   - Os temas são **originais e baianos/sertanejos**.
   - Não use pessoas reais nem marcas reais: nada de logotipos de lojas, bancos ou operadoras nas fachadas.
4. **Segurança do projeto:**
   - Faça backup antes de mexer em arquivos que já existem.
   - Não apague os atores atuais da cidade sem ter a versão nova pronta. Use **Data Layers** do World Partition para alternar entre a cidade V1 (procedural) e a V2 (real) e poder voltar atrás.
   - Sem commits git e sem nada fora de `E:\UnrealProjetos`, `E:\CalmonCidade` e `E:\CalmonRoyale_Backups`. Exceção: as ferramentas listadas abaixo.
5. **Ferramentas:** pode instalar o **Blender** com winget (`BlenderFoundation.Blender`) para gerar modelos por script em modo headless. Mantenha os `.blend` e os scripts em `E:\UnrealProjetos\CalmonRoyale_Fontes\Blender\`.
6. **Etapas:** trabalhe em etapas. Compile, abra o editor, teste em PIE e só então avance.
   - No fim de cada parte, salve um print do jogo em `E:\UnrealProjetos\CalmonRoyale_Fontes\Prints\`. Isso permite comparar o antes e o depois.
   - Abra sempre pelo `UnrealEditor.exe`, e o executável precisa estar fechado para compilar.
   - O campo **Default Gameplay Experience não pode ser alterado por Python**. Se precisar trocar, peça ao usuário.

---

## Parte A — Ajustes e validação da etapa 1
1. **Desempenho e VRAM:**
   - Defina a escalabilidade padrão como **Média** para o jogo e o PIE (`DefaultScalability.ini` ou `DefaultGameUserSettings.ini` e device profile).
   - Ajuste o `r.Streaming.PoolSize` para o que a placa aguenta.
   - Confira as texturas grandes da cidade e do terreno: reduza mip e LOD bias das que estiverem acima de 2K sem necessidade.
   - Coloque cull distance nos HISM de detalhe (postes, lixeiras, fiação).
   - A mensagem vermelha de VRAM não pode mais aparecer no centro da cidade.
2. **HLOD:** corrija a camada `HLOD_CC_Instancias`, que está inválida. Gere os HLODs com o commandlet do World Partition e explique o comando ao usuário.
3. **Teste automático do fluxo completo:** PIE com 1 jogador e 29 bots, com o jogador controlado por um teste de automação ou um modo "piloto automático" de debug. A sequência é:
   1. avião;
   2. salto;
   3. paraquedas abre sozinho a 120 m;
   4. pouso sem dano;
   5. pega 1 arma e 1 kit no chão;
   6. a zona fecha e dá dano fora dela;
   7. elimina um bot;
   8. tela de vitória **"CALMON É SEU!"** (ou derrota com a colocação).

   Corrija o que falhar. Grave os prints de cada momento.
4. **Avião e paraquedas de verdade (originais):**
   - Avião bimotor pequeno, de asa alta e rústico, como um avião de fazenda ou de carga do interior. Pintura própria: branco e verde com faixa amarela e o nome "Avião da Feira". Hélices girando e som de motor (gerado ou CC0).
   - Paraquedas com velame retangular de gomos, cordas e cores do jogador.
   - Modele no Blender por script, com 3 LODs e Nanite desligado nas peças animadas.

---

## Parte B — Cidade fiel à realidade (não só o mapa de ruas)
O usuário quer que Miguel Calmon fique **parecida com a cidade real, como se fosse uma foto**, e não só o traçado do OpenStreetMap. Use dados reais de satélite e de footprints:

1. **Casas nos lugares reais:**
   - Baixe os footprints de prédios para a área do mapa (bbox de cerca de 2 km ao redor do centro):
     - **Google Open Buildings v3**, do Brasil, que traz polígonos e confiança. Use confiança ≥ 0,70.
     - **Microsoft Global ML Building Footprints**, para comparar.
     - Os prédios que existirem no OSM.
   - Junte as fontes e remova duplicatas por sobreposição maior que 50%.
   - Gere uma **nova etapa de casas (V2)** que coloca cada casa **no polígono real**, com o tamanho e a orientação reais. A altura sai da área do polígono e da zona: centro com sobrados, periferia térrea.
   - Use o terreno para a base da casa e crie fundação ou degrau onde houver desnível.
   - Mantenha as regras já existentes: casas acessíveis, comércio no centro e colisão.
   - Crie a Data Layer `Cidade_V2` e deixe a V1 desligada, sem apagar.
2. **Cobertura do solo real:**
   - Baixe o **ESA WorldCover 10 m** (2021) da área. Classes: árvore, arbusto, campo, cultivo, construído, solo exposto e água.
   - Opcionalmente, use o **MapBiomas** para a caatinga.
   - Gere máscaras alinhadas ao terreno e use para:
     - pintar as camadas do material da paisagem (terra vermelha, cascalho, capim seco, caatinga, calçamento e asfalto);
     - distribuir a vegetação com PCG (Procedural Content Generation, que vem no UE 5.9).
3. **Água:**
   - Pegue do OSM os rios, córregos, açudes e lagoas da área (`waterway=*`, `natural=water`, `landuse=reservoir`). Confira também pelo WorldCover.
   - Use o **plugin Water** do UE: `WaterBodyRiver` e `WaterBodyLake`, com escavação no terreno.
   - Se não houver água dentro do mapa, informe e não invente um rio grande. No máximo um açude pequeno onde os dados indicarem.
4. **Referência de aparência:** consulte fotos do **Mapillary** da cidade, se houver cobertura, para anotar o padrão real:
   - cores das fachadas;
   - platibandas;
   - portas e janelas;
   - calçadas, postes e meio-fios;
   - árvores de rua (ficus, nim, algaroba e oiti são comuns no sertão baiano).

   Grave essas notas em `CalmonRoyale_Fontes\referencias.md` e use para definir paletas e modelos. Não copie fotos para dentro do jogo.
5. **Marcos:** posicione a Igreja Matriz, as praças, o mercado e a feira, o estádio e a caixa d'água pelos dados reais (OSM e footprints). Corrija o que estiver deslocado. Lembre que a conferência da etapa 60 pediu revisão da igreja, da caixa d'água e dos degraus.

---

## Parte C — Visual realista
1. **Céu e luz:**
   - `SkyAtmosphere` mais `VolumetricCloud` em qualidade baixa ou média, com nuvens de cúmulo do sertão.
   - Sol forte com o horário configurável. O padrão é a tarde, por volta das 15h30.
   - Exposição automática calibrada.
   - Neblina de altura leve com poeira.
   - **Lumen** em modo software, qualidade Média. Se não couber no orçamento, use Distance Field AO mais Skylight e explique.
   - Use as Virtual Shadow Maps só se o orçamento permitir. Se não, Cascaded Shadow Maps ajustadas.
2. **Materiais de verdade (CC0 do Poly Haven e do ambientCG):**
   - reboco pintado e desgastado, com variação por instância: cor, sujeira na base e umidade;
   - telha colonial;
   - laje com caixa d'água azul;
   - paralelepípedo, asfalto gasto e calçada de cimento;
   - meio-fio;
   - terra vermelha e cascalho.

   Faça um material master para fachada com parâmetros por instância, usando Per Instance Custom Data nos HISM. Use texturas de 1K a 2K, com Virtual Texturing se ajudar a VRAM.
3. **Casas mais detalhadas:**
   - Monte um kit modular no Blender por script: paredes com aberturas, portas de ferro e de madeira, janelas com grade, platibandas, toldos e muros com portão, além de 2 a 3 variações de telhado.
   - Cada casa V2 é montada com peças do kit. Use Nanite nas peças estáticas.
   - As casas acessíveis têm interior simples: piso, parede interna e uma porta que abre.
4. **Árvores e vegetação:**
   - Árvores de rua e da caatinga: algaroba, umbuzeiro, juazeiro, mandacaru, xique-xique e capim seco.
   - Use o **Procedural Vegetation Editor** do UE 5.9, se estiver disponível e estável, ou o Blender por script (sapling/geometry nodes).
   - Folhagem com Nanite (Nanite foliage) e vento leve. Densidade pelo WorldCover e pelo PCG.
   - Teste a densidade contra o orçamento de FPS.
5. **Detalhes de rua:** postes de concreto com fiação curvada (catenária), placas de rua genéricas, lombadas, bancos de praça, orelhão antigo, bicicletas, motos e carros genéricos sem marca, entulho e lixo leve.
6. **Pós-processamento:** gradação de cor quente e seca, bloom e motion blur discretos, e AA com TSR.

---

## Parte D — Personagens e skins (com os desenhos do usuário)

O usuário já criou os personagens. **Todos são inventados**: são personagens originais do jogo, não pessoas reais (confirmado pelo usuário em 16/12/2026). A regra de não usar pessoas reais não se aplica a eles. As referências estão em `E:\UnrealProjetos\CalmonRoyale_Fontes\Personagens\`. Todas as imagens são de frente, em **pose A** e com fundo cinza. A pose é a mesma do Manny/Quinn do Lyra.

**Personagens jogáveis** (`Referencias\`), cada um é um corpo próprio:
- `01_Pistolinha_frente.png`: baixinho e forte. Boné preto para trás, bigode, camiseta xadrez marrom e preta, corrente prateada, calça cargo preta e tênis cinza.
- `02_Homem_de_terno_frente.png`: homem de meia-idade com blazer e calça azul-marinho, camisa azul, cinto marrom e sapatênis marrom.
- `03_Mulher_de_verde_frente.png`: mulher de meia-idade de cabelo cacheado ruivo-escuro, óculos e brincos dourados. Regata verde e branca, calça azul-marinho com detalhe vermelho e tênis preto.
- `04_Personagem_base_gratuito.png`: homem jovem de camiseta azul, calça cargo verde-oliva e tênis cinza. É o **personagem padrão grátis** e a **base das skins**.

**Skins do personagem base** (`Skins_PersonagemBase\`), mesmo rosto e corpo do personagem base com outra roupa:

| Arquivo | Nome no jogo | Raridade | Descrição |
|---|---|---|---|
| `01_Vaqueiro_do_Sertao.png` | Vaqueiro do Sertão | azul | Jaqueta de couro bordada, chapéu de couro, lenço, jeans e botas |
| `02_Guardiao_da_Serra.png` | Guardião da Serra | roxa | Jaqueta de trilha verde e areia, mochila, luvas, corda com mosquetões e calça cargo com joelheiras |
| `03_Corredor_Noturno.png` | Corredor Noturno | roxa | Jaqueta bomber preta com faixas ciano e roxo **com emissive** e calça cargo preta |
| `04_Piloto_do_Trilhao.png` | Piloto do Trilhão | azul | Roupa de motocross vermelha, preta e creme, colar cervical, luvas e botas de trilha |
| `05_Elite_Dourada.png` | Elite Dourada | **dourada/lendária** | Jaqueta universitária azul-marinho e creme com bordado dourado, corrente e relógio dourados |

Nos nomes, descrições e materiais, não coloque marcas de roupa nem logos. Se algum tênis lembrar uma marca real, deixe genérico.

### D1. Malhas 3D a partir das imagens
Os 4 personagens já foram gerados no **Tripo Studio** (veja `Projetos_Tripo_personagens_3D.txt`), mas o plano gratuito bloqueia a exportação. Siga esta ordem:
1. **Se existir** a pasta `Personagens\Modelos_Tripo\` com arquivos `.glb` ou `.fbx`, use esses arquivos. É a melhor qualidade. O usuário pode exportar se assinar o Tripo, e a decisão é dele: **não assine nada**.
2. **Senão**, gere as malhas pelo caminho gratuito: modelos abertos de imagem para 3D, como o **Hunyuan3D-2** ou o **TRELLIS**, nos Spaces do Hugging Face, via `gradio_client`.
   - A GTX 1650 de 4 GB não roda esses modelos localmente.
   - Envie **somente** as imagens desta pasta.
   - Peça a malha com textura em `.glb` e uma resolução de cerca de 40 mil triângulos.
   - Se um Space estiver fora do ar ou com fila, tente o outro e registre qual foi usado.
   - Se exigir conta ou token, **pare e peça ao usuário**.
3. Limpe tudo no Blender por script:
   - escala de 1,80 m para o base, com o Pistolinha mais baixo, por volta de 1,60 m;
   - pés em Z=0 e olhando para +Y, no padrão do Mannequin;
   - remova o fundo e o lixo flutuante;
   - una os vértices duplicados;
   - texturas PBR em **2K para o corpo**, com LOD1 em 1K;
   - gere **LOD0 (cerca de 40k), LOD1 (15k), LOD2 (6k) e LOD3 (2k)**.

### D2. Rig compatível com o Lyra (sem retarget)
- Exporte do projeto o esqueleto e o corpo do **Manny** (`SKM_Manny` e o esqueleto `SK_Mannequin`) e do **Quinn** em FBX.
- No Blender, por script, para cada personagem:
  1. ajuste o esqueleto do Mannequin ao corpo da malha. As duas estão em pose A: alinhe articulação por articulação pelas proporções (quadril, joelhos, ombros, cotovelos, pulsos, pescoço, cabeça);
  2. transfira os pesos do corpo do Manny/Quinn para a malha (Data Transfer com o vértice mais próximo no espaço do rosto mais pesos automáticos), depois suavize;
  3. revise as mãos e os dedos. Como as malhas de imagem para 3D costumam ter dedos grudados, aceite mãos semi-rígidas se não der para separar;
  4. exporte como FBX **usando o próprio esqueleto `SK_Mannequin`**, para que todas as animações do Lyra funcionem direto. Para corpos diferentes (Pistolinha e Mulher de verde), use **retarget pose / IK Retargeter** só se a deformação ficar ruim.
- Teste cada personagem no editor com corrida, tiro, agachar, pular e morrer. Grave um print e um GIF curto de cada um em `CalmonRoyale_Fontes\Prints\`.

### D3. Sistema de skins no Lyra
- Use **Character Parts** do Lyra (`ULyraControllerComponent_CharacterParts` e `ULyraPawnComponent_CharacterParts`).
- Crie o DataAsset `UCRSkinDefinition` com: nome, raridade, ícone (retrato renderizado no editor), corpo (malha esquelética completa, já que as malhas da IA vêm com roupa e corpo juntos), materiais, emissive (para o Corredor Noturno) e altura da câmera.
- O seletor salva localmente num SaveGame próprio e é **replicado** para os outros jogadores.
- Os bots recebem personagens e skins aleatórios.
- Faça uma tela **"Guarda-Roupa"** no saguão:
  - personagem girando com luz de estúdio;
  - lista com os 4 personagens e as 5 skins;
  - botão Equipar;
  - moldura com a cor da raridade (branco, verde, azul, roxo e dourado). A Elite Dourada tem brilho dourado leve.
- **Desempenho:** com 30 personagens na tela, use LOD agressivo e limite de bones atualizados por distância (`URO`/Animation Budget Allocator), para manter os 40 FPS.

### D4. Animações
Mantenha as do Lyra. Adicione 2 emotes originais (comemoração e um passo de forró simples), feitos por script ou de fonte CC0, e acione pelo menu rápido.

### D5. MetaHuman (opcional, depois)
**Não use o MetaHuman agora.** Os personagens do usuário já têm rosto. Deixe só uma nota no LEIA-ME explicando como, no futuro, dá para trocar a cabeça por MetaHuman.

---

## Entrega
- Faça as partes na ordem **A → B → C → D**. A cada parte:
  - compile e teste;
  - meça FPS e VRAM;
  - salve prints;
  - atualize `Plugins\GameFeatures\CalmonRoyale\LEIA-ME-BR.md`.
- No fim, escreva um relatório com:
  - o que foi feito;
  - os números de desempenho antes e depois;
  - as fontes usadas, com licença;
  - o que precisa de ação manual do usuário (por exemplo, o MetaHuman ou o login no Fab, se você recomendar algum pacote gratuito de lá);
  - os problemas conhecidos.
- Se algo exigir login, compra ou aceite de termos (Fab, MetaHuman ou contas), **pare e peça ao usuário**. Não faça por ele.

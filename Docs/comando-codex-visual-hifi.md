# Calmon Royale — Etapa 5: visual "High-Fidelity Stylized 3D" + publicação no GitHub

Projeto: `E:\UnrealProjetos\LyraStarterGame.uproject` (Unreal Engine 5.9, base Lyra).
Plugin do jogo: `Plugins\GameFeatures\CalmonRoyale` (módulo C++ `CalmonRoyaleRuntime`).
Mapa padrão atual: `L_Calmon_Pontos` (Etapa 4). Não apague nem estrague `L_MiguelCalmon`.

Trabalhe sozinho, sem me fazer perguntas. Decida pelas regras deste arquivo e anote cada decisão no relatório. Se algo exigir login, compra, aceite de termos ou apagar trabalho existente, NÃO faça: pule, anote o motivo e continue.

## Objetivo

Transformar o visual atual (low-poly de cores chapadas) em **High-Fidelity Stylized 3D**:
- personagens semirrealistas;
- texturas de alta resolução;
- materiais PBR;
- iluminação dinâmica e sombras suaves;
- vegetação detalhada;
- desempenho de battle royale.

A direção de arte é **original**: formas levemente estilizadas e cores vivas do sertão baiano, com superfícies ricas e críveis (reboco gasto, telha cerâmica, paralelepípedo, terra vermelha, caatinga e serra verde). Não copie o visual, personagens, assets ou interface de nenhum jogo existente. Mantenha os 6 locais reconhecíveis pelas fotos em `CalmonRoyale_Fontes\Locais_Fotos`.

## Regras

1. **Backup antes de começar** em `E:\CalmonRoyale_Backups\Visual_<data>`: plugin `Content` e `Source`, `Config`, `CalmonRoyale_Fontes\Etapa3` e `Etapa4`. Confira a contagem de arquivos.
2. **Só assets gratuitos e sem login.**
   - Pode usar: CC0 (Poly Haven, ambientCG), material feito por você (Substrate/Material Editor, Blender) e ferramentas open-source com licença livre.
   - Não pode: Fab/Quixel, Mixamo, AccuRIG ou qualquer coisa que peça conta.
   - Anote cada fonte e licença em `CalmonRoyale_Fontes\CREDITOS.md`.
3. **Metas de desempenho.** Meça com o jogo aberto direto (não no editor), em 1080p, com 30 jogadores, igual à Etapa 4:
   - preset **Médio**: média ≥ 60 FPS e mínimo ≥ 45 FPS (na Etapa 4 estava entre 52,81 e 59,45 FPS);
   - VRAM no Médio ≤ 3,3 GB;
   - se o visual novo derrubar o FPS, otimize até voltar à meta antes de seguir.
4. **Presets de qualidade obrigatórios:** Baixo / Médio / Alto / Épico.
   - O **Baixo** tem que rodar em PC fraco e servir de base para a futura versão de celular. Nele: sem Lumen (luz fixa + AO simples), sombras simples e texturas de 1K.
   - Não use nada que não tenha alternativa no Baixo.
5. Não quebre o que já funciona:
   - avião, salto, paraquedas, zona, coleta, kit, eliminação e vitória;
   - guarda-roupa (G) e gestos (J);
   - minimapa, mapa (M) e bots;
   - teste com dois jogadores locais.
6. Teste depois de cada fase. Se algo quebrar, conserte ou volte o backup da parte afetada.

## Fase 0 — Defeitos que já existem (corrigir primeiro)

1. O nome do local na tela aparece como "PRAçA LAURO DE FREITAS" (ç minúsculo). Corrija a conversão para maiúsculas, que tem que funcionar com acentos e ç: Ç, Ã, Á, É, Ó, Ô, Ú. Confira os 6 nomes.
2. Na Praça Lauro de Freitas os painéis no chão estão borrados, como fotos esticadas.
   - Troque por piso PBR de verdade: pedra portuguesa ou ladrilho com desenho simples, mais canteiros.
   - Se o desenho vier da foto, recrie-o como textura limpa, sem esticar.
3. O "Vaqueiro do Sertão" aparece duas vezes no Guarda-Roupa (em "Skins do base" e em "Clássicos"). Deixe nomes únicos: o da skin do personagem base vira **"Vaqueiro do Sertão (IA)"**, ou outro nome claro que você escolher.
4. Cota do TRELLIS:
   - A cota grátis do TRELLIS volta por volta das 13h do dia 17/12. Se ela estiver disponível, gere as 3 skins pendentes (Corredor Noturno, Piloto do Trilhão, Elite Dourada) e os prédios a partir de `Locais_Fotos\Recortes_IA`. Use `CalmonRoyale_Fontes\Personagens\Ferramentas\gerar_trellis.py`. Integre-os como nas Etapas 3 e 4.
   - Se a cota não estiver disponível, pule e anote.

## Fase 1 — Guia de arte

Crie `CalmonRoyale_Fontes\Etapa5\GuiaDeArte.md` com:
- paleta de cores;
- nível de estilização (proporção, chanfros e quantidade de detalhe);
- regras de textura: densidade de texel, 2K para heróis e prédios dos 6 locais, 1K para casas comuns e props;
- regras de rugosidade e metal;
- um quadro de referência montado com prints do jogo e com as fotos dos locais.

Siga esse guia em todas as fases seguintes.

## Fase 2 — Materiais PBR e texturas

1. Crie uma **biblioteca de materiais mestres** com instâncias:
   - reboco/pintura (cor por instância, sujeira na base, desgaste nas quinas);
   - telha cerâmica;
   - madeira;
   - metal pintado/grade;
   - vidro;
   - asfalto;
   - paralelepípedo;
   - terra/cascalho;
   - pedra;
   - concreto;
   - grama.
2. Cada material tem Base Color, Normal, Roughness e AO (ORM empacotado), 2K, com mip/streaming corretos.
   - Use e melhore as texturas de `CalmonRoyale_Fontes\Realismo\Texturas`.
   - Complete com CC0 quando faltar.
3. Adicione:
   - decals de sujeira, escorrido de chuva, rachaduras, pichação simples e marcas de pneu nas ruas;
   - vertex paint ou máscara para variar a cor das casas sem criar textura nova.

## Fase 3 — Prédios e cidade

1. **Os 6 locais:**
   - **Geometria:** chanfros nas quinas, molduras, beirais, peitoris, grades, portas e janelas com profundidade, e telhado com telhas em relevo (normal ou geometria Nanite).
   - **Fidelidade às fotos:** cores, proporções, inscrição "CASARÃO DO ARROZ 1928", vitral da Igreja e letreiro do Portal.
   - **Interiores** do Casarão, da Rodoviária e da Igreja: materiais PBR e alguns props.
2. **Casas comuns (119):**
   - 4 a 6 modelos base de mais qualidade (chanfro, beiral, porta e janela com recuo), variados por material, cor e props.
   - Use instâncias (ISM/HISM) ou Nanite.
3. **Ruas:**
   - meio-fio, calçada, sarjeta e postes com fiação;
   - placas de rua com os nomes que já estão no mapa;
   - lixeiras, motos e carros estacionados, e bancas.
   - Tudo modelado por você ou CC0.
4. **Terreno:**
   - camadas PBR misturadas por altura e inclinação: terra vermelha, cascalho, grama seca, grama verde e pedra;
   - serra ao fundo com mais detalhe e névoa de distância.

## Fase 4 — Vegetação detalhada

1. Substitua as árvores e palmeiras low-poly por vegetação semirrealista:
   - palmeiras/coqueiros, umbuzeiro, juazeiro, mandacaru, cactos, arbustos da caatinga, capim e flores pequenas;
   - modelos próprios (Blender, SpeedTree não) ou CC0 (Poly Haven);
   - folhas com máscara alfa ou Nanite foliage;
   - vento por World Position Offset, desligado longe da câmera.
2. Grama e capim com distância de corte, densidade por preset e sem colisão.
3. Árvores grandes com colisão simples no tronco.
4. A vegetação não pode esconder jogadores injustamente: no Baixo, a grama some mais perto da câmera para todo mundo igual.

## Fase 5 — Personagens semirrealistas

1. **Personagens das Etapas 3 e 4** (Base, Pistolinha, Homem de terno, Mulher de verde, Vaqueiro, Guardião e os novos, se gerados):
   - Ampliar as texturas de 1024 para 2048: ampliação com IA open-source sem login, ou rebake no Blender.
   - Gerar mapas Normal e Roughness a partir da cor.
   - Separar o material da pele, com subsurface leve, do material da roupa.
   - Melhorar o rosto: limpar borrões, definir olhos, sobrancelhas e boca. Pintura à mão no Blender é permitida.
   - Corrigir a fivela distorcida do boné do Pistolinha.
   - Manter a aparência de cada pessoa das fotos de referência.
2. **Roupas clássicas** (Feirante, Mototaxista, Sanfoneiro, Baiana de Saia, Agente de Saúde, Garimpeiro, Lampião de Prata): passar para o mesmo nível PBR (tecido com trama, couro e metal).
3. **Geometria:** LODs de 20k, 10k, 5k e 2k tris. Limite de 20k tris no LOD0. Animações, esqueleto e retarget atuais intactos.

## Fase 6 — Iluminação dinâmica e sombras suaves

1. **Médio, Alto e Épico:**
   - Lumen (GI e reflexos) com qualidade por preset;
   - Virtual Shadow Maps com penumbra suave (source angle do sol coerente);
   - Sky Atmosphere, Volumetric Clouds e Exponential Height Fog.
2. **Ciclo de luz dinâmico na partida:**
   - o sol muda devagar de manhã para fim de tarde ao longo dos cerca de 8–10 minutos;
   - sombras e céu acompanham;
   - nunca fica escuro a ponto de atrapalhar o jogo.
3. **Pós-processamento estilizado:**
   - LUT/color grading quente do sertão, bloom moderado e AO;
   - sharpen leve com TSR;
   - sem exagero de vinheta ou aberração cromática.
4. **No Baixo:** sem Lumen, luz e skylight equivalentes, sombras simples e o mesmo clima de cor.

## Fase 7 — Otimização para battle royale

1. Nanite em prédios, props e vegetação onde for compatível; LODs no resto.
2. **Streaming e mundo:**
   - World Partition com HLOD gerado para longe;
   - texture streaming pool ajustado por preset.
3. **Custo de renderização:**
   - instanciar tudo que se repete;
   - cortar draw calls;
   - verificar shader complexity e overdraw na vegetação;
   - distâncias de corte por preset.
4. Medir com `stat unit`, `stat gpu`, `stat rhi` e Unreal Insights:
   - no avião, sobre a cidade;
   - pousando na Praça;
   - dentro do Casarão;
   - final com zona pequena e 30 vivos.
5. Registrar uma tabela por preset: FPS médio, FPS mínimo e VRAM, comparando antes e depois. As metas da regra 3 são obrigatórias no Médio.

## Fase 8 — Teste completo, prints e relatório

1. **Partida completa no Médio** (jogo aberto direto) e **partida curta no Baixo e no Épico**.
2. **Teste com dois jogadores locais** (skins visíveis entre si).
3. **Prints antes e depois com a mesma câmera**, em `CalmonRoyale_Fontes\Prints\E5_*`:
   - os 6 locais;
   - os personagens de frente e de costas;
   - a vegetação;
   - pôr do sol;
   - o Baixo e o Épico lado a lado.
4. **Arquivos para atualizar:**
   - `Galeria.html`, com uma seção "Etapa 5";
   - `Comparacao_Locais.html` (foto real × jogo);
   - `CalmonRoyale_Fontes\Etapa5\Relatorio.md`: decisões, fontes/licenças, desempenho e o que ficou pendente;
   - uma seção "Etapa 5" em `RELATORIO-REALISMO.md`.

## Fase 8.5 — Novo local: Praça Redonda (pedido do usuário)

Foto: `CalmonRoyale_Fontes\Locais_Fotos\07_Praca_Redonda.jpg` (vista aérea de drone).

**Nome e posição:**
- **Confirmado pelo usuário** (link do Google Maps: "Praça Redonda – R. Secunda Rosa dos Santos, 503").
- No `osm.xml` ela é a rótula/parque **"Praça Genésio César"** (ways 407247759 e 916029274), com centro em cerca de **L −290, N 296** m (L = leste, N = norte, mesmo sistema do `DA_CR_Pontos`) e raio de cerca de 30 m. Use a geometria do OSM para o anel.
- No mapa e no banner, o nome é **"Praça Redonda"**, sem asterisco. O nome oficial "Praça Genésio César" vai em letra menor no mapa (M).
- Ligue o anel às ruas do OSM em volta, incluindo a Rua Secunda Rosa Santos, que sai para o sudoeste. Se a área se sobrepuser a casas ou ruas já colocadas, reorganize-as.

**O que modelar** (fiel à foto, no padrão High-Fidelity Stylized da Etapa 5, escala real e PBR):
- **Formato:**
  - praça circular de cerca de 60–70 m de diâmetro, cercada por uma rua em anel de paralelepípedo, com faixa branca pintada no meio-fio;
  - as casas em volta ficam de frente para o anel.
- **Piso:** cimento/pedra clara com juntas em círculos concêntricos e raios, e manchas de terra amarela na borda.
- **Quiosques:**
  - três quiosques octogonais com telhado cônico de ripas de madeira clara e pilares de madeira;
  - o do centro é maior e tem uma base octogonal azul com um mural colorido de borboleta ou pássaro;
  - os outros dois, menores, ficam ao lado.
- **Canteiros:**
  - cinco canteiros de grama em formato de "gota ou fechadura", com uma ponta redonda e um braço reto, e meio-fio de pedra;
  - dentro deles: coqueiros/palmeiras baixas, agaves azuladas e arbustos com flor vermelha.
- **Outros elementos:**
  - uma árvore grande e frondosa no lado direito;
  - um parquinho com escorregador amarelo e torre, sobre uma base circular verde-água;
  - um chafariz circular raso verde-água, sem água ou com pouca;
  - postes de luz, lixeiras, tampas de bueiro redondas no piso e placas pequenas.
- **Em volta:**
  - 10 a 15 casas como as da foto: sobrados e térreas coladas, telha cerâmica, caixas d'água azuis, antenas parabólicas, portões de garagem e cores pastel (amarelo, rosa, verde-claro e branco);
  - carros estacionados: hatch, picape e van branca.

**Integração:**
- adicionar ao mapa (M), ao minimapa, ao banner de chegada e aos pontos de loot;
- regenerar a imagem do mapa;
- prints `E5_Praca_Redonda_*`, incluindo uma vista aérea parecida com a foto;
- adicionar à `Comparacao_Locais.html`;
- o mapa passa a ter **7 locais**;
- manter as metas de FPS.

## Fase 8.6 — Posições reais dos locais (confirmadas pelo usuário pelo Google Maps)

Conversão usada (a mesma do `DA_CR_Pontos`):
- L = (lon + 40.5955) × 109113
- N = (lat + 11.429) × 110574

| Local | lat, lon | L, N (m) | Situação |
|---|---|---|---|
| Casarão do Arroz | −11.4340761, −40.5863778 | **L 995, N −561** | **MUDOU MUITO** (antes era provisório em L −450, N 150). Tirar o asterisco "a confirmar". |
| Cruzeiro | −11.4203536, −40.5980484 | L −278, N 956 | Igual ao atual (L −278, N 978). Ajuste fino. |
| Praça Redonda | −11.4264041, −40.5982197 | L −297, N 287 | Confere com a Fase 8.5. |
| Igreja Matriz | Street View em −11.4248, −40.59432, olhando para 194° (SSO) | igreja a cerca de 20–30 m ao sul da câmera, ≈ L 123, N 442 | Mantém a atual. |
| Praça Lauro de Freitas | Street View em −11.42639, −40.59554, olhando para 140° (SE) | ≈ L 20, N 263 | Mantém a atual. |
| Rodoviária | Street View em −11.42582, −40.59292, olhando para 25° (NNE) | ≈ L 262–281, N 345–360 | Mantém a atual. Pode aproximar 10–20 m para nordeste. |
| Portal da Cidade | não informado | L 90, N 680 | Mantém a atual. |

**O que fazer:**
1. Mova o Casarão do Arroz (prédio, casas em volta, loot e banner) para **L 995, N −561**.
   - Se a área de jogo não chegar lá, **amplie o mapa** para cerca de **2,0 × 2,0 km**, centrado perto de **L 350, N 200**, para caber todos os 7 locais com margem.
   - A área nova é periferia e roça: terra, cerca, poucas casas e mais vegetação de caatinga. Cuidado com o FPS.
   - Ligue o Casarão à cidade por uma estrada usando as ruas do `osm.xml`. O limite leste dos dados é a longitude −40.58624, quase em cima do Casarão. Depois desse limite, invente um trecho de estrada de terra crível.
2. Atualize o `DA_CR_Pontos`, a imagem do mapa (M), o minimapa, a rota do avião, as zonas (o centro e o tamanho das zonas precisam cobrir o mapa maior) e a duração da partida (manter entre 8 e 12 minutos).
3. Deixe a área antiga do Casarão (L −450, N 150) como casas comuns ou vegetação, sem nome no mapa.
4. Prints `E5_Posicoes_Mapa.png` do mapa novo, e uma linha no relatório com a tabela acima.
5. Faça um commit próprio no GitHub.

## Meta visual do usuário (vale para as Fases 6 a 8 e para revisar 2 a 5)

Imagem: `CalmonRoyale_Fontes\Etapa5\Conceito_Visual_Alvo.png`. É a referência de **como o usuário quer que o jogo fique**. Compare cada print com ela e chegue o mais perto possível dentro das metas de FPS.

**Ignore da imagem** (são do jogo antigo): a posição do Casarão no mapa (vale a da Fase 8.6), os painéis coloridos no chão da Praça (vale o piso novo da Fase 0) e o Vaqueiro repetido.

**O que copiar da imagem:**
1. **Luz de fim de tarde dourada.**
   - Sol baixo e quente, com sombras longas e suaves e contraste alto entre a luz e a sombra.
   - Céu azul saturado com nuvens cúmulo volumétricas.
   - Serras verdes e cheias de árvores ao fundo, com névoa leve.
   - Esse deve ser o horário de início da partida ou o mais usado no ciclo de luz.
2. **Superfícies.**
   - Reboco com manchas, desgaste e sujeira escorrida.
   - Telha cerâmica laranja com variação de tom.
   - Calçadas e praças de bloquete ou paralelepípedo com juntas visíveis.
   - Quinas e molduras chanfradas que pegam luz.
3. **Vegetação cheia.**
   - Árvores de copa arredondada e densa (estilo oiti ou ficus), com folhas que filtram a luz.
   - Coqueiros detalhados.
   - **Canteiros de flores vermelhas, laranjas e amarelas** na frente da Igreja, do Casarão e nas praças.
   - Nada de copas low-poly facetadas.
4. **Personagens.**
   - Rosto definido, com barba e pele com volume e textura.
   - Roupa com trama visível (xadrez e tecido do moletom).
   - Tênis detalhado.
   - No Guarda-Roupa: fundo escuro em degradê, luz de recorte (rim light) e personagem em pé sobre um disco iluminado.
5. **Mapa (M) com estilo de mapa de satélite pintado.**
   - Copas de árvore em massas verdes, curvas de nível leves, ruas em bege e casas com telhado laranja visto de cima.
   - Mantenha os rótulos, a rota do avião, a zona e o pouso como estão.
6. **Interface.**
   - Painéis azul-escuros com detalhes dourados, como o título "CALMON ROYALE" e o botão "Equipar" com borda dourada.
   - Banner do local com fundo escuro.

**Quando terminar:** faça prints na mesma composição da imagem (mapa, Igreja, Casarão, Praça com o personagem e Guarda-Roupa). Monte `CalmonRoyale_Fontes\Prints\E5_Comparacao_Conceito.png` com o conceito em cima e o jogo embaixo. Anote no relatório o que ficou igual, o que ficou diferente e por quê (por exemplo, o limite de FPS).

## Fase 9 — Publicar no GitHub (repositório privado já configurado)

Repositório local: `E:\CalmonRoyale_GitHub`. Remoto: `origin`, branch `main`. Ele já usa Git LFS e o login já está salvo no Windows. É uma **cópia separada** do projeto: não transforme `E:\UnrealProjetos` em repositório git.

**Quando publicar:**
- **Primeiro**, antes de começar a Fase 0, publique o estado atual (Etapas 3 e 4) com a mensagem `Etapa 3 e 4: personagens das fotos e mapa com 6 locais`.
- **Depois**, um commit ao fim de cada fase que mudar arquivos, com a mensagem `Etapa 5 - Fase N: <resumo>`. No fim, um commit com relatório e galeria.

**Como sincronizar.** Feche o Unreal antes de copiar, para não pegar arquivo pela metade.
```powershell
$r='E:\CalmonRoyale_GitHub'
robocopy E:\UnrealProjetos\Plugins\GameFeatures\CalmonRoyale "$r\Plugins\GameFeatures\CalmonRoyale" /MIR /XD Binaries Intermediate Saved DerivedDataCache __pycache__
robocopy E:\UnrealProjetos\CalmonRoyale_Fontes "$r\CalmonRoyale_Fontes" /MIR /XD Blender dados geo_lib temporario __pycache__ /XF *.log *.bak
robocopy E:\UnrealProjetos\Config "$r\Config" /MIR
Copy-Item E:\UnrealProjetos\comando-codex-*.md "$r\Docs\" -Force
```
(O robocopy retorna código 0–7 quando dá certo. Só 8 ou mais é erro.)

**Ajuste no repositório.** Na cópia do repositório, `CalmonRoyale_Fontes\Prints` fica em **JPG** para economizar espaço:
- converta os `.png` novos para `.jpg` (qualidade cerca de 85) e apague o `.png` só na cópia do repositório;
- troque `.png` por `.jpg` nos links de `Galeria.html` da cópia;
- nunca apague nada em `E:\UnrealProjetos`.

**Verificações antes de cada `git commit`:**
1. **Segredos:** procure `hf_`, `sk-`, `ghp_`, `api_key`, `token`, `password` e `SecurityToken` nos arquivos de texto alterados. Se achar algum segredo de verdade, remova da cópia do repositório e anote.
2. **Tamanho:** o plano grátis do LFS tem cerca de 1 GB.
   - Confira o tamanho do LFS com `git lfs ls-files -s` e com o tamanho de `.git\lfs`.
   - Se o total for passar de **900 MB**, não envie as fontes pesadas. Coloque no `.gitignore` as texturas-fonte em alta resolução fora do `Content` e os `.blend` grandes, deixando só os `.uasset`. Anote o que ficou de fora.
   - Nenhum arquivo acima de 100 MB.
3. **Licença:** não envie conteúdo do Lyra (nada de `Content\` do Lyra nem `Plugins\` do Lyra fora do `CalmonRoyale`) nem nada sem licença de redistribuição.

**Como enviar:** `git add -A`, `git commit -m "..."` com a linha final `Co-Authored-By: Codex <noreply@openai.com>`, e depois `git push origin main`.
- Nunca use `--force`, nunca reescreva o histórico e nunca mude a visibilidade nem os colaboradores do repositório.
- Se o push pedir login ou falhar por autenticação, não tente logar: deixe os commits locais, anote e continue.

No fim, confira com `git status -sb` que está igual ao `origin/main` e coloque o link do último commit no relatório.

## Resumo final para mim

Em português simples, sem termos técnicos:
- o que mudou no visual;
- o FPS e a VRAM por preset (antes e depois);
- o que ficou pendente e por quê;
- os links da galeria, da comparação e do relatório;
- os commits enviados ao GitHub.

Deixe o Unreal fechado e o `L_Calmon_Pontos` como mapa padrão.

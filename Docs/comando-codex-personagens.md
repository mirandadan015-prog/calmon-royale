# Calmon Royale — Etapa 3: personagens do usuário no jogo

Você vai colocar no jogo os personagens que o usuário criou. Eles devem estar jogáveis: andar, correr, pular, agachar, mirar, atirar, cair de paraquedas e fazer os emotes. Também devem estar no Guarda-Roupa e nos bots.

## Estado atual

- Projeto: `E:\UnrealProjetos\LyraStarterGame.uproject` (UE 5.9, Lyra).
- Plugin: `Plugins\GameFeatures\CalmonRoyale`, com o módulo C++ `CalmonRoyaleRuntime`.
- Sistema de trajes da Etapa 2:
  - classes `UCRSkinDefinition`, `ACRModelo` e `UCRTrajes` em `CRTrajes.h`, `CRTrajes.cpp` e `CRCriarTrajes.cpp`;
  - ativos `DA_CR_Traje_00` a `07`;
  - Guarda-Roupa na tecla G, emotes na tecla J;
  - escolha replicada; bots sorteiam.
- As 8 roupas da Etapa 2 são peças de bloco sobre o Manny ou a Quinn. Não são os personagens do usuário.
- **Novo.** Modelos 3D gerados por IA (TRELLIS) a partir das imagens do usuário, em `CalmonRoyale_Fontes\Personagens\Modelos_IA\`:

| Arquivo | Personagem | Tipo |
|---|---|---|
| `01_Pistolinha_frente.glb` | Pistolinha (baixinho, forte, boné para trás) | Personagem |
| `02_Homem_de_terno_frente.glb` | Homem de terno | Personagem |
| `03_Mulher_de_verde_frente.glb` | Mulher de verde | Personagem (feminino) |
| `04_Personagem_base_gratuito.glb` | Personagem base | Personagem padrão gratuito |
| `01_Vaqueiro_do_Sertao.glb` | Vaqueiro do Sertão | Skin (raridade Rara) |
| `02_Guardiao_da_Serra.glb` | Guardião da Serra | Skin (raridade Épica) |

- **Faltam 3 skins**:
  - Corredor Noturno (Épica, com detalhes emissivos);
  - Piloto do Trilhão (Rara);
  - Elite Dourada (Lendária).
  - As imagens estão em `Personagens\Skins_PersonagemBase\03_*.png`, `04_*.png` e `05_*.png`.
  - Gere com `python Personagens\Ferramentas\gerar_trellis.py Personagens\Modelos_IA <imagens...>`. Este PC já tem login no Hugging Face, e o script usa esse login sozinho.
  - A cota grátis é de uns 6 modelos por dia. Se der erro de cota, não insista. Deixe o pipeline pronto para elas e documente o comando.
- Os personagens são **inventados**: são originais do jogo, não pessoas reais.
- `previa_blender.py` renderiza a frente e as costas de um GLB no Blender 5.3 (`C:\Program Files\Blender Foundation\Blender 5.3\blender.exe`).

### Como os GLBs chegam

- Cada um é uma malha única com textura baseColor de 1024 px e 5 a 8 mil triângulos.
- Altura normalizada em 1,0 m. No Blender a frente fica para −Y.
- Pose em A, com os braços a uns 45° e os dedos meio dobrados.
- As costas foram inventadas pela IA. O rosto tem pouco detalhe.
- O boné do Pistolinha tem um artefato (fivela torta na testa).

## Regras

1. **Backup antes de mexer:**
   - copie `Plugins\GameFeatures\CalmonRoyale\Content` e `Source` para `E:\CalmonRoyale_Backups\Personagens_<data>`;
   - não apague as 8 roupas antigas; elas ficam no fim da lista, como "Clássicos";
   - não faça commit no git.
2. **Sem login, compra ou aceite de termos.** Não use Mixamo, AccuRIG ou qualquer serviço que peça conta. Se algo exigir isso, pare e explique.
3. **Orçamento de desempenho** na GTX 1650 4 GB, em 1080p no Médio:
   - não pode piorar em relação à Etapa 2: 31 FPS e 2.321 MiB de VRAM com 30 vivos;
   - VRAM sempre abaixo de 3,3 GB;
   - no máximo 20 mil triângulos no LOD0 de cada personagem;
   - texturas de 1024, ou de 2048 só no rosto, se separar.
4. Compile e teste em cada fase. Registre os prints em `CalmonRoyale_Fontes\Prints\E3_*.png`.

## Fase 1 — Limpeza no Blender (headless, com script)

Script `Personagens\Ferramentas\preparar.py`. Para cada GLB:

- **Limpeza da malha:**
  - mescle os vértices duplicados;
  - remova as partes soltas pequenas;
  - feche os furos;
  - recalcule as normais para fora;
  - suavize as normais (auto smooth a 40°).
- **Correções de forma:**
  - corrija a fivela do boné do Pistolinha;
  - deixe a sola dos pés plana em Z = 0.
- **Altura real em cm:**

| Personagem | Altura |
|---|---|
| Pistolinha | 150 (preserve as proporções de baixinho forte; não estique) |
| Homem de terno | 180 |
| Mulher de verde | 168 |
| Personagem base | 178 |
| Skins do base | 178 |

- **Frente e topologia:**
  - a frente deve ficar para +Y do Unreal, como no SK_Mannequin;
  - se precisar de mais topologia nos ombros, cotovelos e joelhos, faça remesh ou subdivisão local para deformar bem, sem passar de 20 mil triângulos.
- **Textura:** reaproveite a textura do GLB e confira o UV.
- **Prévia:** gere a prévia de cada um antes e depois.

## Fase 2 — Esqueleto e pesos

O objetivo é usar **as animações do Lyra sem refazer nenhuma**.

**Caminho recomendado (proporções diferentes):**

1. **Esqueleto:**
   - exporte o `SK_Mannequin` (Manny para os masculinos, Quinn para a Mulher de verde) em FBX;
   - no Blender, encaixe as juntas no corpo de cada personagem, pelos pontos de referência (pelve, joelhos, tornozelos, ombros, cotovelos, punhos, pescoço, cabeça e dedos);
   - mantenha **os mesmos nomes de ossos e a mesma hierarquia**;
   - mantenha a pose de referência em A, igual à do modelo.
2. **Pesos:**
   - pesos automáticos (bone heat);
   - depois, transfira os pesos do Manny ou da Quinn nas regiões difíceis: quadril, axilas e dedos;
   - normalize os pesos, com no máximo 4 influências por vértice.
3. **No Unreal:**
   - importe o FBX como Skeletal Mesh com o esqueleto próprio de cada personagem;
   - crie IK Rig e IK Retargeter de `SK_Mannequin` para esse esqueleto;
   - em tempo de jogo, use **Retarget Pose From Mesh** num AnimBP próprio (`ABP_CR_PersonagemIA`);
   - a fonte é o corpo Lyra invisível do peão, que continua rodando a ABP original.
4. **Alternativa** para quem tem proporção parecida com o Manny (Homem de terno e Personagem base com skins):
   - pode usar o próprio esqueleto `SK_Mannequin` com Leader Pose, se o resultado for igual ou melhor;
   - decida pelo teste visual, não pela pressa.
5. **Testes de pose** para cada personagem:
   - poses: parado, corrida, pulo, agachado, mira com rifle, recarga, queda livre, paraquedas e os 2 emotes;
   - nada pode afundar ou esticar de forma grosseira;
   - a arma deve encaixar na mão (socket `weapon_r`);
   - os pés não podem deslizar.

## Fase 3 — Materiais e LODs

- **Material:** um material mestre `M_CR_PersonagemIA` com:
  - BaseColor da textura;
  - Roughness de 0,75 (ajustável);
  - Specular de 0,4;
  - um leve Subsurface no tom da pele, se não estourar o orçamento.
- **Corredor Noturno:** máscara emissiva nos detalhes roxos.
- **Elite Dourada:** metálico nas partes douradas.
- **LODs automáticos:** LOD1 com 50%, LOD2 com 25% e LOD3 com 12%. Distâncias adequadas para 30 jogadores.
- Capsule e física (Physics Asset) proporcionais à altura de cada um. O Pistolinha tem capsule menor e câmera um pouco mais baixa.

## Fase 4 — Integração com o Guarda-Roupa e os bots

- **Personagem do corpo inteiro na definição de skin:**
  - adicione em `UCRSkinDefinition` um campo `CorpoInteiro` (Skeletal Mesh), o AnimBP e a altura;
  - quando preenchido, `ACRModelo` esconde o corpo Lyra (mantendo-o como fonte de animação) e mostra só o personagem;
  - a escolha continua replicada, e a mira e a câmera não mudam.
- **Novos ativos `DA_CR_Personagem_*`:**

| Ordem no Guarda-Roupa | Ativo |
|---|---|
| 1 | Personagem base (padrão, gratuito) |
| 2 | Pistolinha |
| 3 | Homem de terno |
| 4 | Mulher de verde |
| depois | Skins com as raridades da tabela |
| no fim | As 8 roupas antigas, como "Clássicos" |

- **Bots** sorteiam entre os personagens novos, com peso maior para o Personagem base.
- O **save local** (`CR_GuardaRoupa`) continua funcionando. Se o save tiver um índice antigo, converta-o.

## Fase 5 — Teste completo e entrega

- **Partida completa** com 30 vivos: saguão, avião, salto, paraquedas, pouso, loot, zona, eliminação e vitória.
- **Prints** de cada personagem:
  - no Guarda-Roupa, de frente e de costas;
  - em movimento.
- **Teste de rede local** com 2 jogadores: um vê o personagem do outro.
- **Medição** de FPS e VRAM no centro, com 30 vivos.
- **Atualizações de documentação:**
  - acrescente a seção "Etapa 3" no `RELATORIO-REALISMO.md`;
  - inclua as novas imagens na `Galeria.html`;
  - em `CREDITOS.md`, escreva: modelos gerados com TRELLIS (Microsoft, licença MIT) a partir das artes originais do usuário, e esqueletos e animações do Lyra Starter Game (Epic).
- **Resumo final** em português simples, contendo:
  - o que ficou bom;
  - os defeitos que sobraram (rosto, costas inventadas, interseções);
  - quais das 3 skins faltantes foram geradas;
  - o comando exato para gerar as que faltarem.

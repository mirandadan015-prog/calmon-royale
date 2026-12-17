# Calmon Royale — Etapa 6: jogabilidade, animações, veículos, lobby e realismo dos objetos

Projeto: E:\UnrealProjetos\LyraStarterGame.uproject (UE 5.9, plugin Plugins\GameFeatures\CalmonRoyale). Mapa da partida: L_Calmon_Pontos. Não mexa em L_MiguelCalmon.

O usuário jogou e mandou 16 prints com 15 problemas. Estão em **E:\UnrealProjetos\CalmonRoyale_Fontes\Etapa6\Feedback\img01 … img16**. Abra todos antes de começar. A referência de sensação é a de um battle royale mobile moderno no estilo Free Fire: movimento fluido, responsivo e com peso. Todo o conteúdo tem que ser **original**. Não copie modelos, animações, nomes ou telas de nenhum jogo.

## Regras
- Antes de começar, faça backup em E:\CalmonRoyale_Backups\Etapa6_<data>. Teste depois de cada fase e não quebre o que já funciona.
- **Assets grátis e sem login:**
  - animações do próprio Lyra e do Unreal, como Manny/Quinn, com retarget pelo IK Retargeter;
  - Control Rig e animação procedural;
  - modelos CC0 do Poly Haven e do ambientCG;
  - modelagem própria;
  - modelos dos templates que vêm com o motor, como o Chaos Vehicles do VehicleTemplate;
  - TRELLIS, se a cota já voltou (ela volta por volta das 13h de 17/12).
  - Nada que exija login, compra ou aceite de termos: Fab, Quixel, Mixamo, AccuRIG e Sketchfab ficam de fora. Coloque os créditos em CREDITOS.md.
- **Desempenho:**
  - Médio a 1080p com 30 jogadores: média de 60 FPS ou mais e mínimo de 45 ou mais.
  - Memória de vídeo até 3,3 GB.
  - O Baixo continua leve, porque é a base da versão de celular.
- **GitHub, com o LFS em cerca de 941 MB de uns 1 GB grátis:**
  - Não suba fontes pesadas.
  - Antes de cada push, meça. Se passar de 950.000.000 bytes, faça só o commit local, **não faça push** e avise no resumo final. Isso não é erro: o usuário ainda vai decidir se compra espaço.
  - Nunca use force, nunca reescreva o histórico e nunca mude a visibilidade do repositório.
- Faça um commit por fase: "Etapa 6 - Fase N: <resumo>". Sincronize como na Fase 9 do comando-codex-visual-hifi.md.

## Fase 1 — Animações do personagem (img04, img15, img16) — prioridade máxima
- **Sem arma, o personagem fica parado, torto e flutuando** (img16, braços abertos e tortos):
  - Corrija o retarget dos 6 personagens e das skins para o esqueleto do Lyra.
  - Crie a camada de animação desarmada completa: parado com respiração, andar, correr, sprint, pulo (subida, queda e pouso), agachar parado e andando, girar no lugar e virar o corpo.
  - Os pés devem pisar no chão de verdade, com Foot IK e ajuste de altura em rampas e escadas, para nunca flutuar.
  - Coloque **agachar** (Ctrl/C) e **deitar** (Z), se der, para todos os estados.
- **Braço torcido ao mirar** (img04): corrija ombros, cotovelos e a mão de apoio, com IK de duas mãos ajustado por arma (pistola, fuzil e escopeta) nos 6 personagens.
- **Movimento fluido:**
  - aceleração e desaceleração suaves;
  - inclinação nas curvas;
  - transições com blend curto (0,1–0,2 s);
  - correr atirando com a parte de cima do corpo separada das pernas;
  - recuo visível da arma;
  - troca de arma animada.
- Confira com os 6 personagens, das 4 direções e em câmera lenta. Prints: E6_Anim_Parado, E6_Anim_Correndo, E6_Anim_Agachado, E6_Anim_Pulo, E6_Anim_Mira_Pistola, E6_Anim_Mira_Fuzil.

## Fase 2 — Queda livre e paraquedas (img06)
- **Queda livre controlável:**
  - corpo em pose de queda, de bruços com braços e pernas abertos;
  - W mergulha mais rápido e de cabeça para baixo, S plana mais devagar, A e D viram;
  - a câmera segue o personagem;
  - deriva horizontal de até uns 600 m, para dar para escolher onde cair.
- **Paraquedas:**
  - abre sozinho perto de 150 m ou com Espaço;
  - animação de abrir (o pano desdobra e enche, com tranco suave);
  - balanço e inclinação nas curvas;
  - mãos nos manetes;
  - modelo de paraquedas próprio, com tecido e cordas;
  - pouso com animação de rolamento ou flexão.
- Indicador de altura e da distância até o ponto marcado durante a queda.
- Prints: E6_Queda_Livre, E6_Queda_Mergulho, E6_Paraquedas_Abrindo, E6_Paraquedas_Curva, E6_Pouso.

## Fase 3 — Colisões e coreto (img02, img10, img11, img12)
- **Não pode dar para atravessar objetos.**
  - Revise a colisão de tudo que é sólido: cactos, cercas de arame e de madeira, carros, bicicletas, motos, postes, bancos, quiosques, brinquedos, casas, muros, pedras grandes, caixas-d'água, porteiras e árvores (só os troncos).
  - Use colisão simples e barata (caixas e cápsulas, sem usar a malha inteira).
  - Grama baixa, flores e folhas continuam sem colisão.
  - Faça um script que percorra todos os tipos de objeto e liste os que estão sem colisão. Salve a lista no relatório.
- **Coreto e quiosques** (img02): quando o jogador entrar embaixo do telhado, o telhado fica transparente ou some para a câmera, com fade, e a câmera não atravessa paredes. Faça o mesmo em todos os interiores com teto baixo.

## Fase 4 — Veículos (img13, img14)
- **Carro e moto dirigíveis**, com Chaos Vehicles:
  - F entra e sai, motorista e até 3 passageiros no carro, 1 garupa na moto;
  - física com peso;
  - som de motor (próprio ou CC0);
  - dano e explosão quando a vida do veículo acaba;
  - combustível opcional.
- A moto precisa de assistência de equilíbrio para não tombar sozinha.
- Modelos de verdade, com rodas redondas, faróis, para-choques, retrovisores, bancos e interior simples:
  - 2 carros populares;
  - 1 picape;
  - 1 moto de baixa cilindrada (tipo mototáxi).
- Espalhe os veículos pelo mapa (30–40 no total) e mostre no minimapa quando estiverem perto.
- Os bots podem ignorar veículos nesta etapa.
- Prints: E6_Carro_Dirigindo, E6_Moto_Dirigindo, E6_Carro_Explodindo.

## Fase 5 — Realismo dos objetos (img03, img05, img06, img10, img12, img13, img14)
**Objetos que hoje são só "formas", feitos de caixas e prismas, viram objetos de verdade.** Troque pelo menos estes:
- cesta de basquete: tabela, aro com rede e poste curvo;
- parquinho: escorregador, balanço com correntes e gangorra;
- mandacaru e xique-xique com gomos e espinhos;
- cercas com mourão de madeira e arame fino;
- carros, motos e bicicletas;
- bancos, postes, placas e lixeiras;
- caixas-d'água;
- barracas da feira.

Detalhes:
- Use PBR com bordas chanfradas e proporções reais.
- Vista de cima, as casas (img06) estão todas iguais, sem cor, com cara de caixa. Aplique as 8 variações com cores de verdade:
  - telhados de cerâmica com cumeeira e beiral;
  - quintais com muro, árvore, varal e caixa-d'água;
  - variação de altura e de cor das fachadas.
- O HLOD ou a versão de longe tem que manter as cores.
- Prints: antes e depois de cada objeto, em E6_Objetos_Antes_Depois.png.

## Fase 6 — Lobby completo (img07)
**Uma tela de lobby antes da partida**, com o personagem 3D grande no centro em um cenário bonito de Miguel Calmon ao fundo. Ela tem:
- **Jogar** (com seleção de modo: Solo, por enquanto);
- **Personagens**: escolher um dos 6, com nome, descrição e prévia girando;
- **Guarda-Roupa e skins**: o mesmo sistema do G, só que no lobby;
- **Nome do jogador**: editar e salvar (3–16 caracteres, sem palavrões, com filtro simples); o nome aparece na partida e nas eliminações;
- **Configurações**: os 4 níveis de gráfico, sensibilidade, volume e controles;
- **Perfil/estatísticas**: partidas, vitórias, eliminações e melhor posição, salvas localmente.

A escolha fica salva (SaveGame) e é usada ao entrar. O visual segue o HUD da Etapa 5.1 (azul-escuro, dourado, cantos inclinados) e a escala vai de 720p a 1440p.

Prints: E6_Lobby, E6_Lobby_Personagens, E6_Lobby_Nome, E6_Lobby_Config.

## Fase 7 — Área de espera antes do avião (img08)
- Depois do lobby, os jogadores aparecem numa **área de espera** (um pátio ou praça cercada, temática de Miguel Calmon, fora do mapa principal) por 30–60 s até o avião sair.
- Ali todo mundo anda, corre, pula, usa gestos e **atira sem causar dano**, com armas e munição infinitas só nessa área.
- Tem alvos de treino, uma contagem regressiva no HUD e o número de jogadores.
- Os bots também ficam lá, andando e atirando nos alvos.
- Depois, todos vão para o avião, como já funciona hoje.
- Prints: E6_Espera, E6_Espera_Tiro.

## Fase 8 — Rodoviária viva (img09)
- **NPCs simulados**, de 8 a 15 pessoas, com rotinas simples:
  - comprar passagem no guichê (fila com animação);
  - esperar sentado nos bancos;
  - andar com mala;
  - **ônibus que chega, para na baia, NPCs embarcam e desembarcam, e o ônibus sai**, num ciclo de alguns minutos.
- Use modelos de ônibus de viagem e um guichê de verdade.
- Os NPCs não são alvos e não dão loot. Eles fogem correndo quando há tiros perto e somem depois da zona 2, para economizar desempenho.
- Use Mass AI ou um sistema leve, com custo baixo no Médio.
- Prints: E6_Rodoviaria_Fila, E6_Rodoviaria_Onibus.

## Fase 9 — Linha de rota no mapa (img01)
- No **mapa M e no minimapa**, quando o jogador marcar um destino, aparece **uma linha** do jogador até o destino:
  - tracejada e dourada;
  - seguindo as ruas e estradas quando houver, e reta quando não houver;
  - com a distância em metros.
- Também mostre a **linha até a zona segura** (branca ou azul) quando o jogador estiver fora dela, e uma seta na borda do minimapa.
- Durante o avião, mostre a linha da rota do avião (já existe) e a linha do avião até o destino marcado.
- Prints: E6_Mapa_Rota, E6_Minimapa_Rota.

## Teste final e entrega
- Jogue no Médio o fluxo inteiro, com 30 participantes:
  - lobby, trocar personagem e nome;
  - área de espera atirando;
  - avião e queda livre direcionada;
  - paraquedas e pouso;
  - andar desarmado, agachar e pular;
  - pegar arma e mirar;
  - dirigir carro e moto;
  - passar pela rodoviária;
  - seguir a linha de rota;
  - zona e vitória.
- Teste também com 2 jogadores locais.
- Faça a tabela de FPS e memória de vídeo dos 4 níveis, antes e depois.
- Gere o painel **E6_Antes_Depois.png**: cada imagem do usuário (img01–img16) ao lado do mesmo problema corrigido.
- Escreva o relatório em CalmonRoyale_Fontes\Etapa6\Relatorio.md e termine com um resumo simples em português: o que foi feito, os FPS, as pendências e se o push foi feito ou ficou local por causa do limite.

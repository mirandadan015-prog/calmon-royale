# Calmon Royale — Etapa 4: mapa novo com os 6 pontos famosos e o jeito Free Fire

**Rode depois que a Etapa 3 (personagens) estiver terminada.**

O usuário quer um mapa menor, mais rápido e mais bonito, com **apenas 6 lugares reais de Miguel Calmon** ligados por ruas. Cada lugar tem o nome aparecendo no mapa. O ritmo e a leitura visual devem lembrar o Free Fire:

- partidas rápidas;
- movimento fluido;
- minimapa mostrando onde você está e onde vai cair;
- cores vivas.

Tudo deve ser original. Não copie modelos, texturas, ícones, sons nem interface do Free Fire.

## O que manter

- **O mapa atual não pode ser apagado nem alterado.** `L_MiguelCalmon` fica como está.
- **Crie um mapa novo**, `L_Calmon_Pontos`. Esse passa a ser o mapa padrão da experiência `B_Calmon_BattleRoyale`.
- **Ajuste a experiência no World Settings.** Python não consegue definir a experiência: se precisar, avise exatamente o que o usuário deve clicar.
- **Continue usando o que já existe:**
  - avião, salto e paraquedas;
  - zona, loot, bots;
  - Guarda-Roupa, emotes e os personagens da Etapa 3.
- **Backup** em `E:\CalmonRoyale_Backups\MapaPontos_<data>` antes de começar. Não faça commit no git.
- **Não use** login, compra, Google Maps ou Street View.

## Referência de jogabilidade (Free Fire)

O usuário mandou um vídeo de gameplay do Free Fire. Use isto como guia de **sensação**, não de aparência:

- **Câmera** em terceira pessoa, acima do ombro e perto do personagem.
- **Movimento:**
  - corrida rápida e sem inércia exagerada;
  - pulo curto;
  - agachar e levantar rápido.
- **Loot:**
  - rápido: munição e kit médico pegos ao passar por cima (coleta automática);
  - armas e colete com tecla E;
  - caixas de loot bem visíveis dentro das casas.
- **HUD limpo:**
  - **minimapa** no canto superior esquerdo;
  - vida e colete embaixo, no centro;
  - armas à direita;
  - feed de abates;
  - contador de vivos;
  - tempo da zona.
- **Cenário legível:**
  - sol forte, céu azul com nuvens;
  - cores saturadas, mas com materiais realistas;
  - casas com portas e janelas fáceis de ver;
  - espaço aberto entre os pontos, com cobertura (muros, árvores, carros, pedras).
- **Desempenho:** a meta é **60 FPS** na GTX 1650, com 30 participantes, em 1080p no Médio. O mínimo aceitável é 45 FPS. Esse é o principal motivo do mapa menor.

## Os 6 lugares

As fotos estão em `CalmonRoyale_Fontes\Locais_Fotos\`. Modele cada lugar **o mais fiel possível à foto**, em escala real: formas, cores, materiais e detalhes.

Coordenadas em metros a partir do centro do mapa antigo, que fica em lat −11,429, lon −40,5955. **L** é o eixo leste e **N** é o eixo norte, vindos do OSM em `Realismo\dados\osm.xml`.

Guarde as posições num Data Asset editável (`DA_CR_Pontos`), para o usuário corrigir depois sem mexer em código.

| # | Nome no mapa | Foto | Posição | Confiança |
|---|---|---|---|---|
| 1 | **Portal da Cidade** | `01_Portal_da_Cidade.jpg` | Entrada da cidade pela rodovia, depois do Posto Guanabara (L 80, N 579). Use cerca de L 90, N 680, sobre a estrada. | Aproximada. Na foto aparece a placa do Posto Guanabara atrás do portal. |
| 2 | **Igreja Matriz** | `02_Igreja_Catolica.jpg` | L 123, N 442 | OSM. |
| 3 | **Casarão do Arroz** | `03_Casarao_do_Arroz.jpg` | **Desconhecida.** Use um lugar provisório na borda oeste, ao pé de um morro (por exemplo L −450, N 150), e marque como "a confirmar". | Provisória. |
| 4 | **Rodoviária** | `04_Rodoviaria.jpg` | L 262, N 345 (Terminal Rodoviário) | OSM. |
| 5 | **Cruzeiro** | `05_Cruzeiro.jpg` | Monumento sem nome do OSM em L −278, N 978. O morro com a escadaria fica aí. | Provável. |
| 6 | **Praça Lauro de Freitas** | `06_Praca_Lauro_de_Freitas.jpg` | L 20, N 263 | OSM. |

Se ajudar na jogabilidade, você pode **aproximar** os pontos, até no máximo 30% da distância real. Mantenha a direção relativa: quem conhece a cidade tem que reconhecer que a Igreja fica ao norte da Praça e o Cruzeiro no alto, a noroeste.

### Modelos 3D por IA (decisão do usuário)

O usuário quer **a estética real das fotos** e aceita que a IA invente os lados e os fundos que a foto não mostra.

1. **Prédios gerados por IA a partir das fotos:**
   - entram no mapa Portal, Igreja, Casarão e Rodoviária;
   - os recortes centrados no prédio estão em `Locais_Fotos\Recortes_IA\*.png`.
2. **Comando para gerar** (TRELLIS no Hugging Face; o login já está feito neste PC):
   `python CalmonRoyale_Fontes\Personagens\Ferramentas\gerar_trellis.py CalmonRoyale_Fontes\Locais_Fotos\Modelos_IA <recortes...>`
   - A cota grátis é de uns 6 modelos por dia.
   - Se a Etapa 3 ainda estiver usando a cota com as skins, gere os prédios na ordem Casarão, Igreja, Rodoviária, Portal. Os que não couberem ficam para o dia seguinte. Documente isso.
   - Se um resultado sair ruim, tente de novo com outra `seed` (1, 2, 3) e escolha o melhor.
   - Sempre gere a prévia com `previa_blender.py`.
3. **Como usar cada GLB:**
   - **Escala:** ajuste para a altura real. Medidas aproximadas:
     - pilares do Portal com cerca de 9 m e vão de uns 14 m;
     - torres da Igreja com cerca de 16 m;
     - frontão do Casarão com cerca de 9 m;
     - Rodoviária com cerca de 5 m até a cumeeira.
   - **Fachada:** use o GLB como casca externa.
   - **Textura:** projete a própria foto sobre a fachada visível (camera projection no Blender, no ângulo da foto). Assim a frente fica com a nitidez da foto, e não só com a textura de 1024 da IA.
   - **Lados e fundos:** mantenha os da IA e corrija os erros grosseiros, como buracos, paredes derretidas e telhado torto.
   - **Interiores:** para Casarão, Rodoviária e Igreja, modele interiores simples dentro da casca, com portas abertas no lugar das portas da foto. Esses três precisam ser **acessíveis** e ter loot.
   - **Colisão:** feita à mão com caixas simples, nunca por polígono.
   - **Desempenho:** use Nanite se compensar na GTX 1650; caso contrário, LODs.
4. **Praça Lauro de Freitas e Cruzeiro:** são áreas, não objetos, e a IA de uma foto não funciona para eles. Modele à mão seguindo a foto.
   - Use as próprias fotos como referência de cor.
   - Na Praça, use a foto aérea para o mapa-múndi do piso e os painéis pintados (recorte e aplique como decal).
5. **Se a IA falhar em algum prédio** (cota ou resultado ruim), modele à mão pela foto, como descrito abaixo, e deixe registrado o comando para trocar depois.

### Descrição de cada foto (siga à risca)

1. **Portal da Cidade**
   - Dois pilares de uns 9 m, de pedra irregular cinza-bege assentada.
   - Uma viga azul com as letras escuras em relevo "BEM-VINDO A MIGUEL CALMON - BA".
   - No pilar direito, painéis turísticos: "Visite o Parque Estadual das Sete Passagens", fotos de cachoeira e mata.
   - Rodovia de asfalto com faixa amarela central e bordas brancas.
   - Ao lado, ciclovia ou pista de caminhada pintada de azul e vermelho, separada por uma linha branca.
   - Postes de luz curvos.
   - Terra avermelhada, mato de caatinga, palmeiras pequenas na base dos pilares e serras ao fundo.
2. **Igreja Matriz**
   - Igreja branca moderna, com duas torres quadradas.
   - Telhados piramidais marrons, cada um com uma cruz.
   - Corpo central marrom com frontão triangular e uma rosácea redonda (vitral).
   - Portas de madeira em arco: uma central e quatro na lateral da nave.
   - Nave longa com janelas estreitas em arco.
   - Escadaria larga com corrimão de inox, cerca viva baixa e um largo asfaltado na frente.
3. **Casarão do Arroz**
   - Casarão colonial amarelo, de um pavimento alto.
   - Frontão triangular com uma inscrição em relevo e um brasão no meio. A inscrição termina com a data **1928**: reproduza o texto em relevo de forma legível de longe.
   - Pilastras brancas e janelas altas com grade de ferro.
   - Duas varandas laterais em arco e arandelas.
   - Muro em volta, de pilares e balaústres, com a pintura amarela gasta e manchada.
   - Portão de ferro e calçada de pedra.
   - Rua de terra na frente e um morro verde atrás.
   - Tem que ter **interior acessível**, porque é um bom ponto de loot.
4. **Rodoviária**
   - Prédio térreo branco, com faixa azul na base.
   - Telhado de quatro águas com telha cerâmica.
   - Varanda em arcos com colunas revestidas de pedra preta e branca.
   - Janelas redondas vermelhas, tipo escotilha.
   - Calçamento de paralelepípedo em volta.
   - Postes de semáforo, árvores e palmeiras, e uma moto estacionada.
   - Plataformas de ônibus nos fundos. Ônibus parados servem de cobertura.
5. **Cruzeiro**
   - Morro alto coberto de caatinga verde e densa.
   - Escadaria branca reta e longa subindo do fim de uma rua até o topo, com patamares de muros brancos.
   - No topo: um cruzeiro, uma capelinha e uma torre de antena metálica.
   - Na base, uma rua com casas de telha cerâmica e caixas d'água azuis nos telhados.
   - É o ponto mais alto do mapa: bom para sniper.
   - Precisa de cobertura na escadaria, senão quem sobe vira alvo fácil.
6. **Praça Lauro de Freitas**
   - Praça retangular com canteiros curvos de meio-fio pintado de verde.
   - Gramado, palmeiras, árvores e uma buganvília rosa.
   - Quatro quiosques octogonais com telhado de madeira; o central é maior, com base verde.
   - Muitos postes com luminárias de globo branco.
   - Um **mapa-múndi grande pintado no piso**.
   - Painéis de arte pintados no chão ao longo da borda.
   - Parquinho, área azul e uma escultura de barco.
   - Bancos e pergolados.
   - Em volta, ruas de paralelepípedo, carros estacionados e uma fileira de sobrados e lojas coloniais coloridas, com algumas lojas acessíveis.

## Ruas e entorno

- Ligue os 6 pontos com ruas, usando o traçado real do OSM entre eles sempre que possível.
- Tipos de rua:
  - **paralelepípedo** no centro (Praça, Rodoviária, Igreja);
  - **asfalto** na rodovia do Portal;
  - **terra** no Casarão e na base do Cruzeiro.
- Em volta de cada ponto, coloque **10 a 25 casas** no estilo da cidade:
  - térreas e sobrados, com telha cerâmica;
  - fachadas coloridas e caixas d'água azuis;
  - parte delas acessível, com loot.
- Entre os pontos, deixe:
  - campo aberto de caatinga, com capim seco, arbustos, mandacarus, palmeiras e pedras;
  - cercas de arame;
  - alguns carros e motos abandonados como cobertura.
- Coloque morros nas bordas do mapa: a cidade fica num vale cercado de serras, como nas fotos.
- **Tamanho:** cerca de 1,5 × 1,5 km jogáveis, com uma borda de serra além disso. Ajuste para que 30 jogadores se encontrem em 8 a 10 minutos.

## Mapa e minimapa (prioridade alta)

1. **Mapa do mundo:**
   - gere uma imagem de cima do mapa final (captura ortográfica, estilizada e limpa);
   - escreva os **nomes dos 6 lugares** em destaque;
   - coloque nomes menores para as ruas principais, se houver.
2. **Minimapa** no canto superior esquerdo:
   - circular;
   - gira com o jogador, com uma seta no centro;
   - mostra os nomes dos lugares próximos;
   - mostra o círculo da zona atual (branco) e o da próxima (azul);
   - mostra os companheiros, se houver.
3. **Mapa cheio na tecla M:**
   - mostra o mapa inteiro, os nomes, a zona e a posição do jogador;
   - permite **marcar um ponto** com clique, que aparece no minimapa e numa bússola no topo da tela.
4. **No avião:**
   - o mapa mostra a **rota do avião** (linha) e a posição atual;
   - mostra um **marcador de onde você vai cair** se saltar agora;
   - durante a queda, o marcador mostra o ponto de pouso estimado.
5. **Nome do lugar na tela:** ao entrar em um dos 6 lugares, o nome aparece grande no centro-alto da tela por 2 segundos (por exemplo "PRAÇA LAURO DE FREITAS").
6. **Bússola** no topo, com os graus e os pontos marcados.

## Ajustes de ritmo

- 30 participantes com bots, como hoje. A partida dura cerca de 10 minutos, com a zona mais rápida e proporcional ao tamanho novo.
- Loot mais denso nos 6 pontos e mais raro no campo aberto.
- **Destaques de loot:** Casarão do Arroz e Rodoviária com loot melhor; o Cruzeiro com chance de rifle de precisão.
- O avião passa por uma rota aleatória que cruza o mapa.

## Teste e entrega

- Compile e jogue a partida completa no `L_Calmon_Pontos`: saguão, avião (com marcador de pouso), salto, paraquedas, pouso em cada um dos 6 lugares, loot, zona e vitória.
- **Prints** `E4_*.png`:
  - cada um dos 6 lugares, no mesmo ângulo da foto original, para comparar lado a lado;
  - o minimapa;
  - o mapa cheio com os nomes;
  - o marcador de pouso no avião.
- **Página de comparação:** monte `CalmonRoyale_Fontes\Comparacao_Locais.html` com a foto real e o print do jogo lado a lado.
- Meça FPS e VRAM com 30 vivos (meta de 60 FPS, mínimo de 45; VRAM abaixo de 3,3 GB).
- **Atualizações de documentação:**
  - seção "Etapa 4" no `RELATORIO-REALISMO.md`;
  - novos prints na `Galeria.html`;
  - origem dos materiais no `CREDITOS.md`.
- **Resumo final** em português simples, contendo:
  - o que ficou fiel às fotos;
  - o que ficou diferente;
  - as posições que precisam ser confirmadas pelo usuário (principalmente o Casarão do Arroz);
  - como corrigir uma posição no `DA_CR_Pontos`.

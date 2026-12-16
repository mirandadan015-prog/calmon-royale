# Calmon Royale • Etapa 5.1
## Interface em jogo

16 de dezembro de 2026 · Unreal 5.9 · L_Calmon_Pontos

Refiz a interface com desenho vetorial próprio no Slate. As montanhas, os atalhos, as silhuetas dos itens, as marcas de proteção e o inventário usam branco e dourado #E8B53A. A barra inferior tem cantos inclinados, fundos em degradê e margem de segurança de 3%. Ajustei também a bússola, o minimapa, o painel do mapa M, os menus do Guarda-Roupa e dos gestos e o resultado. A colocação continua no centro. O minimapa fica abaixo do logotipo durante o jogo e sai da tela no resultado.

O HUD usa a vida máxima do personagem, a quantidade de kits, o colete, os três espaços e a munição disponíveis no jogo. A vida é arredondada para cima para exibição. Capacete e mochila de proteção ficam em cinza, pois o inventário atual não informa equipamento ou nível para esses itens. A mochila maior no canto indica conteúdo na bolsa. O atalho G aparece no saguão. Na faixa de eliminações, o HUD lê o item ativo do autor no momento da notificação. Se o controlador remoto não fornecer o item, aparece uma marca neutra. O nome local aparece como “Você”. Não acrescentei equipamentos nem alterei as regras da partida.

## Verificação

- O backup HUD_20261216_1950 preservou 38 arquivos de código, 1.648 de conteúdo, 47 de configuração, 35 fontes de trabalho da Etapa 5 e os documentos de apoio. As contagens e os totais de bytes foram conferidos. Os caches e as texturas intermediárias ficaram fora da cópia.
- A partida completa no Médio durou 8 min 30 s do avião ao fim. Começou com 30 participantes e chegou a um sobrevivente. As seis zonas começaram com 30, 17, 15, 7, 6 e 4 vivos. O personagem automático ficou em 16º. A comparação conserva a referência acima e a captura real abaixo. O enquadramento e o número da colocação variam conforme a partida.
- Uma rodada controlada verificou voo, mapa, destino, queda, coleta, troca do espaço selecionado, dano, kit, eliminação e vitória. Depois da coleta, o teste completou os espaços e o colete usando o inventário do jogo. A zona reduziu a vida de 100 para 97,2. O uso do kit reduziu o estoque de 1 para 0 e a vida voltou a 100. A captura de vitória vem dessa rodada com fim controlado. O ensaio longo foi feito sem imunidade nem eliminação forçada.
- O teste de dois jogadores locais passou. O teste de gestos abriu o menu, executou comemoração e forró e confirmou o retorno. Verifiquei também a seleção e o salvamento no Guarda-Roupa. Os ensaios acionam as funções da interface e do jogo por automação.
- As capturas são de 1280 × 720, 1920 × 1080 e 2560 × 1440. Um erro de compilação de materiais deixou personagens sem textura na primeira tentativa de 1440p. Mantive a tentativa original no PC e repeti com sucesso sem alterar os materiais. Os ícones foram desenhados em código e não usam bibliotecas gráficas de terceiros. O teste de escala foi no PC, sem aparelho móvel.

## Desempenho

| HUD | Quadros | Duração | FPS médio | FPS mínimo |
|---|---:|---:|---:|---:|
| Anterior | 919 | 10,07 s | 91,22 | 38,79 |
| Novo | 907 | 10,05 s | 90,24 | 40,47 |

A diferença de 0,98 FPS na média ficou dentro do limite de 1 FPS. Comparei o painel anterior e os indicadores padrão do Lyra com o novo HUD na mesma compilação. A base de desenho do mapa e da bússola foi comum aos dois testes. Usei a mesma câmera na Praça Lauro de Freitas, 30 vivos, nível Médio, saída 1080p e escala interna de 60%. São amostras de dez segundos em rodadas distintas, sujeitas a variação. A rodada controlada com o acabamento final mediu 90,85 FPS de média e 14,37 no quadro mais lento. As medidas individuais estão em [Medidas.csv](Medidas.csv).

A pasta do projeto mantém os PNGs. O repositório privado recebe os arquivos alterados e as capturas finais em JPG de qualidade 85. Os arquivos originais da cidade, do chão, das caixas, das árvores e da iluminação foram preservados.

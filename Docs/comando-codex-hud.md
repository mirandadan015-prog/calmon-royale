# Calmon Royale — Etapa 5.1: novo visual da interface (HUD)

Projeto: E:\UnrealProjetos\LyraStarterGame.uproject (UE 5.9, plugin Plugins\GameFeatures\CalmonRoyale).
Referência do usuário: **E:\UnrealProjetos\CalmonRoyale_Fontes\Etapa5\Referencia_HUD.png**. Abra a imagem antes de começar.

O usuário quer **os ícones e controles da tela exatamente nesse estilo**. Mude só a interface. Não mexa no chão, na caixa, nas árvores ou na luz que aparecem na imagem.

## Regras
- Backup antes: E:\CalmonRoyale_Backups\HUD_<data>.
- Todos os ícones são **desenhos próprios**: SVG ou textura feitos por você, ou ícones CC0 com crédito em CREDITOS.md. Não copie ícones de outros jogos.
- Brancos e linhas de 1–2 px, cantos inclinados em diagonal e detalhe **dourado (#E8B53A, aproximado)**. Os fundos são gradientes escuros e translúcidos, nunca caixas sólidas.
- A interface deve escalar bem de 1280×720 a 2560×1440 (DPI scaling). Ela também vai servir de base para a versão de celular, então nada de elemento colado na borda: margem segura de 3%.
- Não quebre nada que já funciona. O desempenho não pode cair mais de 1 FPS no Médio.

## Elementos (iguais à referência)
1. **Canto superior esquerdo:** um ícone de logo próprio (montanhas/serra douradas em triângulo), uma barra vertical fina e o texto "CALMON ROYALE" em branco com espaçamento entre letras.
2. **Canto superior direito, painel de estado:**
   - Um traço dourado inclinado à esquerda, depois "Combate • 1 vivo": a fase da partida em branco e o número de vivos em dourado. Use singular e plural corretos ("1 vivo", "30 vivos").
   - Uma linha fina embaixo.
   - Lista de atalhos, cada linha com **ícone + tecla entre colchetes + ação**:
     - ícone de mão pegando ou chave: `[E] Pegar ou abrir`;
     - ícone de kit médico: `[H] Kit x0`;
     - ícone de mão aberta: `[J] Gestos`.
   - Outra linha fina no fim.
   - As fases Queda, Zona e Combate e o texto da zona ("fecha em 37s", "Na zona 0 m") continuam aparecendo neste painel, no mesmo estilo, quando forem relevantes.
3. **Canto inferior esquerdo, últimas eliminações:** um traço dourado inclinado e "Calmon 01 [ícone da arma usada] Calmon 11", em uma faixa escura inclinada. Cada arma tem a sua silhueta: fuzil, pistola, espingarda etc.
4. **Centro embaixo, vida:**
   - ícone "+", o número da vida em destaque e "/máximo" menor e cinza, com uma barra fina embaixo. Use os valores reais do jogo; o "/200" da imagem é só um exemplo;
   - uma barra vertical inclinada;
   - ícones de **capacete, colete e mochila**: cinza quando vazios, brancos ou dourados quando equipados, com o nível do item se existir. Esses ícones substituem o texto "SEM COLETE".
5. **Canto inferior direito, armas:**
   - 3 espaços em forma de paralelogramo com um quadradinho dourado numerado (1, 2, 3) e "VAZIO". Quando houver arma, mostre a silhueta e o nome da arma, e a munição se existir;
   - o espaço selecionado fica com a borda dourada;
   - uma barra vertical e o ícone da mochila (inventário) no fim.
6. **Centro:** o "#13 de 30" fica como está.
7. **Minimapa e bússola:** mantenha-os, mas no mesmo estilo (bordas finas, detalhe dourado, fundo translúcido). Aplique o mesmo visual ao mapa M, ao Guarda-Roupa e às telas de vitória e eliminação, para tudo ficar com a mesma cara.

## Teste e entrega
- Jogue uma partida completa no Médio e confira cada elemento: pegar item, usar kit, trocar de arma, levar dano, eliminar alguém, gestos, zona fechando e vitória.
- Prints em CalmonRoyale_Fontes\Prints:
  - E51_HUD_Saguao, E51_HUD_Queda, E51_HUD_Combate, E51_HUD_ComArmas, E51_HUD_Eliminacao, E51_HUD_Vitoria, E51_HUD_720p, E51_HUD_1440p;
  - **E51_HUD_Comparacao.png:** a referência do usuário em cima e o jogo embaixo, na mesma situação.
- No GitHub, sincronize como na Fase 9 do comando-codex-visual-hifi.md e faça um commit "Etapa 5.1: novo visual da interface (HUD)". Não use force e mantenha o LFS abaixo de 900 MB: os prints vão para o repositório em JPG.
- Termine com um resumo simples em português.

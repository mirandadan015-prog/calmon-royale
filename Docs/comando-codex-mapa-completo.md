# Calmon Royale — Etapa 5.2: corrigir chão e efeitos, e completar o mapa

Projeto: E:\UnrealProjetos\LyraStarterGame.uproject (UE 5.9, plugin Plugins\GameFeatures\CalmonRoyale). Mapa padrão: L_Calmon_Pontos (2 × 2 km, 7 locais). L_MiguelCalmon fica intacto.

**Pedido do usuário:** corrigir o que ficou feio e **completar o mapa para não ficar só aquele campo de mato vazio** entre os locais. A cidade e os arredores têm que parecer um lugar de verdade em todo canto onde o jogador pode cair.

## Regras (as mesmas da Etapa 5)
- Antes de começar, faça backup em E:\CalmonRoyale_Backups\Mapa_<data>.
- Use só assets grátis e sem login (Poly Haven/ambientCG CC0, modelagem própria, procedural). Coloque os créditos em CREDITOS.md.
- **Desempenho:**
  - Médio a 1080p com 30 jogadores: média de 60 FPS ou mais e mínimo de 45 ou mais. Hoje o Médio está em uns 90 FPS e não pode cair abaixo dessas metas.
  - Memória de vídeo até 3,3 GB.
  - O Baixo continua leve, porque é a base da versão de celular.
  - Use instâncias (HISM/ISM ou Foliage), LODs, HLOD e reaproveite peças e materiais que já existem.
- **Espaço no GitHub:**
  - O LFS já está em cerca de 851 MB, e o limite grátis é de cerca de 1 GB.
  - Reaproveite as texturas da Fase 2. Não adicione texturas novas acima de 1K sem necessidade e não versione fontes pesadas.
  - Antes do push, meça. Se for passar de 950 MB, faça o commit só local, não faça push e me avise no resumo.
- Não quebre nada que já funciona e teste depois de cada parte.

## Parte A — Correções
1. **Chão laranja borrado nos campos.**
   - O material de terreno fora da cidade está esticado e saturado, com manchas laranja e verde borradas.
   - Refaça com camadas PBR de verdade e tiling com variação (macro e micro, sem repetição visível): terra batida avermelhada do sertão, capim seco amarelado, capim verde em manchas, cascalho e trilhas.
   - As cores devem ser mais suaves e naturais, na paleta do GuiaDeArte.md.
   - Use grama 3D curta perto da câmera (com culling por nível) para o chão não parecer uma foto lisa.
2. **Caixa marrom sem textura no meio do campo.**
   - Descubra o que ela é: caixa de loot, ponto de spawn ou um placeholder esquecido.
   - Se for loot, troque por um modelo de verdade: caixote de madeira com ferragens, ou baú de suprimentos com detalhe dourado, PBR, que mostre que pode ser aberto.
   - Se for sobra, remova.
3. **Riscos verdes caindo na tela durante o combate** (veja E51_HUD_ComArmas.png).
   - Descubra o que são: chuva, partícula da zona, efeito de dano ou folhas.
   - Se for chuva, deixe com cor de água, fina e transparente, e só quando fizer sentido. Se for efeito da zona, deixe sutil e só fora dela.
   - Nunca podem tapar a visão do jogador.
4. **Também tem que ficar bonito:**
   - Canteiros de flores que ainda parecem blocos de papel dobrado: use flores com folhas e pétalas de verdade, em cards ou malha.
   - Casarão com amarelo forte demais: um amarelo ocre mais suave e com desgaste.
   - Árvores repetidas, com cara de "carimbo", na serra e no Cruzeiro: varie espécie, tamanho, rotação e cor.

## Parte B — Completar o mapa (2 × 2 km)
O objetivo é que **qualquer ponto do mapa tenha algo para ver, explorar ou usar como cobertura**, mantendo um battle royale jogável (linhas de visão, lugares para lutar, rotas).

1. **Cidade real completa.**
   - Use os dados do OpenStreetMap: o arquivo E:\UnrealProjetos\CalmonRoyale_Fontes\Realismo\dados\osm.xml e, se precisar de mais área, baixe da Overpass API (pública, sem login) o retângulo do mapa inteiro.
   - Crie todas as ruas e quarteirões que existem dentro do mapa, com casas geminadas, comércio na rua principal, calçadas, postes com fios, placas de rua e carros estacionados.
   - Reaproveite as 8 variações de casa da Fase 3, com cores, portas, janelas, toldos e caixas-d'água variados.
2. **Pontos novos e reconhecíveis**, menores que os 7 principais. Use os nomes e posições do OSM quando existirem; se não existirem, invente nomes genéricos:
   - escola, posto de saúde, posto de gasolina, campo de futebol de terra com traves, mercado ou feira coberta, oficina, igrejinha evangélica, quadra, caixa-d'água da cidade, cemitério, olaria e galpão.
3. **Zona rural, na periferia e entre os locais.** Use isso no lugar do mato vazio:
   - sítios com casa de taipa ou reboco, varanda, curral, cerca de arame e de madeira, chiqueiro e galinheiro;
   - roças de milho, mandioca e palma, em fileiras, com instâncias leves;
   - açude ou aguada com margem de barro, poço com bomba, cata-vento e cisterna de placas;
   - estradas de terra ligando tudo, porteiras, mata-burros e postes de madeira;
   - caatinga variada (umbuzeiro, juazeiro, mandacaru, xique-xique, macambira, pedras e lajedos), em **manchas**, deixando clareiras;
   - alguns pontos altos com pedras e lajedos para luta, e áreas abertas de propósito, com cobertura espalhada a cada 20–40 m: pedras, muretas, carroças, fardos de capim, carro velho, caixa-d'água.
4. **Loot e jogo.**
   - Espalhe os pontos de loot pelos lugares novos, com mais loot nos maiores, e mantenha o equilíbrio.
   - Atualize DA_CR_Pontos, o mapa M (no estilo satélite pintado, mostrando os novos quarteirões, sítios e estradas), o minimapa, as zonas e a rota do avião.
   - Os nomes dos pontos novos aparecem menores no mapa M.
5. **Desempenho do mapa cheio.**
   - Use HLOD e World Partition quando der certo; registre no relatório se der erro.
   - Use culling por distância e por nível, e instâncias para tudo o que se repete.
   - Meça os 4 níveis de novo e mostre a tabela antes × depois.

## Teste e entrega
- Jogue uma partida completa no Médio e caia pelo menos em: 1 sítio, 1 roça, a escola, o campo de futebol e a periferia leste do Casarão.
- Confira se dá para andar sem prender em cercas e se os bots navegam (NavMesh atualizado).
- Prints em CalmonRoyale_Fontes\Prints:
  - E52_Chao_Antes e E52_Chao_Depois;
  - E52_Caixa;
  - E52_Combate_SemRiscos;
  - E52_Flores, E52_Casarao, E52_Serra;
  - E52_Aerea_Cidade, E52_Aerea_Rural, E52_Sitio, E52_Roca, E52_Escola, E52_Campo, E52_Acude;
  - E52_Mapa_M;
  - E52_Antes_Depois.png: painel com o mesmo ângulo antes e depois em 4 lugares de campo vazio.
- No GitHub, sincronize como na Fase 9 do comando-codex-visual-hifi.md. Faça os commits:
  - "Etapa 5.2 - Parte A: chão, caixa, efeitos e flores";
  - "Etapa 5.2 - Parte B: cidade completa e zona rural".
  - Os prints vão em JPG. Não use force e respeite o limite de LFS acima.
- Termine com um resumo simples em português, com a tabela de FPS e as pendências.

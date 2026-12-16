# Calmon Royale • Realismo e skins

Miguel Calmon, ciclo de testes de 15 e 16 de dezembro de 2026. Projeto E:\UnrealProjetos\LyraStarterGame.uproject, mapa L_MiguelCalmon, experiência B_Calmon_BattleRoyale. O projeto ficou fechado após os testes. O código utilizado fica em Plugins\GameFeatures\CalmonRoyale\Source, com as notas de cada parte em LEIA-ME-BR.md.

## Como jogar

Abra o projeto no Unreal Editor, abra L_MiguelCalmon e inicie o PIE. O saguão começa uma contagem quando entra o jogador. Pressione G para abrir o Guarda-Roupa, clique em uma opção ou use as setas e confirme em Equipar ou Enter. O botão Voltar e a tecla G fecham a prévia. A escolha é local e só pode mudar no saguão. Durante o voo, F salta. No chão, E coleta e H usa kit. No saguão ou no combate, pare o personagem, pressione J e escolha 1 para a comemoração ou 2 para o forró.

## Desempenho

A placa do teste foi uma GTX 1650 de 4 GB. O computador tem 19,9 GB de memória física utilizável. A coluna RHI informa o pico de memória local medido pelo Unreal e a coluna NVIDIA traz a maior amostra de uso da placa pelo sistema no mesmo intervalo. O pool é só o espaço reservado ao streaming de texturas.

| Amostra de 10 s no centro | Antes em FPS | Depois em FPS | Pico RHI em MiB | Pico NVIDIA em MiB | Vivos no fim |
|---|---:|---:|---:|---:|---:|
| Referência | — | 30,97 | 2.867,0 | 3.817 | 29 |
| A • Partida e memória | 30,97 | 27,44 | 2.182,4 | 2.765 | 26 |
| B • Cidade V2 | 27,44 | 29,57 | 2.208,1 | 2.818 | 24 |
| C • Arte e atmosfera | 29,57 | 30,77 | 2.240,2 | 2.638 | 30 |
| D • Guarda-Roupa | 30,77 | 30,99 | 2.321,0 | 3.012 | 30 |

O editor abriu em segundo plano com saída de 1920 × 1080, sem áudio. As fases A a D usaram o padrão Médio com TSR em 60% e pool de 576 MiB. O ponto de medição foi o centro em X 12,5 m e Y −17,5 m. Cada partida começou com 1 jogador e 29 bots. Na referência e nas partes A e B ocorreram eliminações durante a medição. O teste de carga final das partes C e D mantém os 30 vivos com imunidade exclusiva do teste de editor. A amostra inicial de 1920 × 1048 e as rodadas intermediárias estão no CSV e ficam fora da comparação principal. As capturas com a interface do editor podem ter dimensões diferentes da área de renderização registrada pelo RHI.

A meta de VRAM abaixo de 3,3 GB foi atendida no centro. A taxa de 40 FPS ainda não foi atingida. Na primeira prova de D, antes da revisão de encaixe, foram 34,45 FPS com 30 vivos. O perfil -CRAlto fica opcional e não foi usado como referência. A variação de FPS depende da posição dos bots e das células carregadas. Os números de uma rodada de PIE não garantem a mesma taxa em uma versão empacotada. Nunca use a soma das colunas de memória. Cada coluna mede o uso por uma perspectiva diferente.

## O que mudou

- A • Ajuste de escalabilidade, distâncias de descarte, streaming e HLOD. O erro de camada inválida passou de 558 ocorrências para zero no MapCheck. O teste do fluxo abriu o paraquedas a 119,15 m e confirmou 100 de vida no pouso. O log de A registra coleta, kit, dano de zona, eliminação e vitória. As imagens Final_07 a Final_11 mostram esses momentos na versão integrada. A automação reposiciona o jogador, acelera a zona e força eliminações no final para validar o resultado. O avião e o paraquedas são modelos originais com três níveis de detalhe. O teste silencioso não confirma a saída do som do motor.
- B • Consolidação de 7.355 polígonos. O encaixe de retângulos nas áreas compatíveis gerou 5.932 construções, entre elas 1.244 acessíveis, 481 comércios e 307 sobrados. A posição e a orientação usam dados geográficos. A altura e a forma das fachadas são aproximações. As sete máscaras do WorldCover orientam a cobertura da paisagem e a vegetação, com vias separadas. O plugin Water recebeu um reservatório e sete segmentos de córregos. A opção de afetar o terreno foi conferida. A continuidade das margens e a escavação efetiva ainda precisam de inspeção. As notas dos marcos e os pontos sem confirmação estão em referencias.md.
- C • Materiais de reboco, telha, piso e vias, atmosfera de tarde, 26 modelos gerados no Blender e 12.276 objetos de detalhe. Dos 2.119 pontos PCG iniciais, 1.814 receberam vegetação. Os novos modelos estáticos foram importados com Nanite. A estrutura das casas mantém peças simples instanciadas, com revestimentos e ornamentação modular. As portas de proximidade são locais e não bloqueiam a passagem. O teste mediu 88° de abertura. O último construtor processou 347 HLODs com 0 erros e 706 avisos.
- D • Oito conjuntos originais de roupa, oito definições editáveis DA_CR_Traje_00 a 07, menu de gestos e dois emotes por script. A aparência inclui os dois corpos do Lyra e cinco níveis de raridade. Os acessórios e a roupa de cada conjunto estão em uma malha esquelética única. O mapa de peças informa as cinco categorias. A escolha é do conjunto completo. As versões ajustadas usam o sufixo _B. A primeira versão foi preservada. Os pesos vieram dos vértices próximos dos corpos, com correções de rigidez na cabeça e distribuição na saia.
- O código de UCRTrajes usa as operações públicas de Character Parts por reflexão, no controlador e no peão do Lyra. A escolha é replicada no personagem e o servidor valida a fase e o índice. A gravação local se chama CR_GuardaRoupa. A automação usa CR_Teste_GuardaRoupa para não alterar a escolha do jogador. Em dois mundos do PIE conectados pelo endereço local, o cliente recebeu Mototaxista e o servidor recebeu Baiana de Saia. As duas instâncias confirmaram as escolhas remotas e os modelos correspondentes. Não houve publicação na internet.

## Verificação final com dano

A rodada Final em 16/12/2026, após a integração do Guarda-Roupa, confirmou os 30 pousos, o paraquedas a 119,27 m, vida 100 no pouso, os dois itens coletados, a zona reduzindo a vida de 100 para 96, a eliminação e a tela CALMON É SEU! em primeiro de 30. A automação de resultado usa reposicionamento, zona acelerada e eliminações controladas. As 12 imagens Final foram feitas diretamente da janela da partida em 1920 × 1080. A medição ficou em 35,27 FPS e 2.302,1 MiB, com 21 vivos ao final da amostra. A referência de carga contínua continua sendo D com os 30 vivos.

Para repetir no diretório CalmonRoyale_Fontes/Realismo, use .\Testar2.ps1 Final com o editor fechado. Veja a sequência em CalmonRoyale_Fontes/Galeria.html e o relatório em CalmonRoyale_Fontes/RELATORIO-REALISMO.md.

O pico de memória registrado pela NVIDIA nessa rodada foi 2.539 MiB. Em algumas capturas iniciais de A a D o editor registrou a vista de edição em vez da janela de jogo. Elas continuam arquivadas, e a galeria usa a sequência Final para o fluxo completo. A galeria é local e precisa ficar ao lado da pasta Prints.

## Conferências e limites

A comparação por SHA-256 confirmou que os 1.330 arquivos do conteúdo do plugin anteriores à parte D foram preservados. A auditoria identificou também os 292 pacotes com tags da cidade original. A experiência do mapa foi mantida. A parte B acrescentou camadas de dados e vinculou 101 pacotes da V1 à camada de casas antiga. Não houve exclusão da cidade. O resultado é uma representação estilizada. Não há comprovação fotográfica de cada fachada, da altura dos prédios ou da posição da caixa-d’água. A consulta ao Mapillary não forneceu fotos úteis. As referências locais de personagens eram imagens. Não foi usado login do Tripo ou do Fab.

As roupas podem mostrar interseções em algumas poses, especialmente na saia e nos ombros. Os rostos continuam com o visual do Lyra. O arquivo GUIA-METAHUMAN.md explica o procedimento opcional para criar dois rostos. O slot está preparado para LOD 3 ou superior e ainda não foi testado com uma cabeça real do MetaHuman. Nenhuma conta, compra ou aceite foi feito.

Os logs trazem avisos de mobilidade de vias, localização, precedência de variáveis de escalabilidade e, nas partidas com eliminações, o aviso de cores de equipe do widget de eliminações do Lyra. A inicialização do editor também emite mensagens anteriores ao carregamento do plugin. A validação aqui usa os marcadores CR_R2, as imagens e os dados de cada ensaio. Não houve teste de pacote distribuído ou servidor público.

## Arquivos e restauração

- Prints contém as capturas Antes, A, B, C e D. Comece por A_11_Vitoria, B_05_Centro, C_07_Entrada e D_08_GuardaRoupa. As medidas completas estão em Medidas-20261216-003429.csv.
- Blender contém os arquivos .blend, suas fontes e os dados para importar as malhas. Realismo contém os scripts de montagem e de teste, logs e os dados geográficos V2. A pasta Source do plugin é a referência para compilar.
- No PowerShell, com o editor fechado, entre em E:\UnrealProjetos\CalmonRoyale_Fontes\Realismo e execute .\Compilar.ps1. Para repetir os testes, execute .\Testar2.ps1 D ou .\Testar2.ps1 RedeD. A execução de A é o teste de fluxo com dano no mapa atualmente ativo. MontarB e MontarC são usados na geração inicial. Não os repita na cidade pronta.
- Para reconstruir as representações distantes depois de mudar a geometria, feche o editor e execute .\HLOD.ps1 D. O script copia os pacotes, usa o WorldPartitionBuilderCommandlet com SetupHLODs para preparar as células e BuildHLODs para gerar as malhas. A sintaxe completa está na parte A do LEIA-ME-BR.md.
- Para voltar à distribuição antiga das casas, use as propriedades das instâncias de Data Layer no editor. Mude o estado inicial de Cidade_V2 para Unloaded e Cidade_V1 para Activated. Salve em uma cópia e confira em PIE. O material de paisagem e os ajustes gerais de luz são independentes das casas. Para reverter toda a etapa, use uma cópia consistente dos arquivos do projeto.
- Backups anteriores a cada parte em E:\CalmonRoyale_Backups\Realismo_20261215_A, _B, _C e _D. Faça qualquer restauração com o editor fechado e em uma cópia preservando a versão atual. Os pacotes externos precisam acompanhar o mapa.

## Fontes e licenças



### Cartografia e cobertura

- © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Recorte de prédios, cursos d’água e marcos sob [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Dados derivados no diretório Realismo/V2. Alterações locais incluem projeção, recorte, consolidação e simplificação das formas.
- [Google Research, Open Buildings v3](https://sites.research.google/gr/open-buildings/), bloco S2 077, polígonos com confiança de 0,70 ou mais. A fonte fornece as opções [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) e ODbL. O recorte associado ao OSM usa a opção ODbL. As alturas e as entradas são estimativas do gerador.
- [Microsoft Global ML Building Footprints](https://github.com/microsoft/GlobalMLBuildingFootprints), Brasil, quadkey 211020110, edição de 13 de agosto de 2026. [CDLA Permissive 2.0](https://cdla.dev/permissive-2-0/). Comparação e complementação por polígonos. O arquivo de origem não é uma textura. Inclua a licença ao compartilhar os dados.
- © ESA WorldCover project 2021 / Contains modified Copernicus Sentinel data (2021) processed by ESA WorldCover consortium. Zanaga, D. et al. (2022), [ESA WorldCover 10 m 2021 v200](https://doi.org/10.5281/zenodo.7254221), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Recorte S12W042, classes reamostradas para a grade local. Consulte a [documentação](https://esa-worldcover.org/en/data-access).
- A base consolidada predios.geojson é disponibilizada sob ODbL 1.0, com as atribuições acima. Mantenha esta nota, as licenças e acesso à base derivada ao publicar.

### Modelagem

Avião da Feira, hélices e paraquedas foram produzidos para o projeto com scripts Blender. O som do motor é um efeito de ruído sintetizado. O projeto continua utilizando a base Lyra e a tecnologia Unreal Engine da Epic Games nas condições das licenças do projeto. Não foram importadas fotografias de rua ou imagens de satélite como texturas.


### Superfícies e paisagem

Mapas de cor, normais e rugosidade a 1K, com recorte, ajustes de tom e escala, misturados nos materiais de jogo.

- [Poly Haven, CC0](https://polyhaven.com/license) — [Clay Roof Tiles](https://polyhaven.com/a/clay_roof_tiles), [Cobblestone 02](https://polyhaven.com/a/cobblestone_02), [Gravel Ground 01](https://polyhaven.com/a/gravel_ground_01).
- [ambientCG, CC0](https://docs.ambientcg.com/license/) — [Plaster001](https://ambientcg.com/view?id=Plaster001), [Concrete033](https://ambientcg.com/view?id=Concrete033), [Ground037](https://ambientcg.com/view?id=Ground037), [Asphalt012](https://ambientcg.com/view?id=Asphalt012).

O kit urbano e as seis espécies vegetais estilizadas foram modelados por script no Blender. A atmosfera e o volume de nuvens usam recursos da instalação do Unreal. As cores, os comércios e as fachadas são representações artísticas.

### Guarda-roupa

Oito conjuntos desenhados e modelados para este projeto, com base no roteiro e nas referências locais. Os corpos, os esqueletos e os pesos usados na adaptação são do Lyra Starter Game da Epic Games. As exportações de referência do Blender são arquivos de trabalho do projeto e não devem ser anunciadas como recursos CC0. As duas animações de gesto usam transformações programadas dos ossos e não têm trilha musical. Nenhum modelo de pessoa real, rosto MetaHuman ou pacote externo de personagem foi importado.

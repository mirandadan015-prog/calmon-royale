# Créditos de Calmon Royale

## Cartografia e cobertura

- © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Recorte de prédios, cursos d’água e marcos sob [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). Dados derivados no diretório Realismo/V2. Alterações locais incluem projeção, recorte, consolidação e simplificação das formas.
- [Google Research, Open Buildings v3](https://sites.research.google/gr/open-buildings/), bloco S2 077, polígonos com confiança de 0,70 ou mais. A fonte fornece as opções [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) e ODbL. O recorte associado ao OSM usa a opção ODbL. As alturas e as entradas são estimativas do gerador.
- [Microsoft Global ML Building Footprints](https://github.com/microsoft/GlobalMLBuildingFootprints), Brasil, quadkey 211020110, edição de 13 de agosto de 2026. [CDLA Permissive 2.0](https://cdla.dev/permissive-2-0/). Comparação e complementação por polígonos. O arquivo de origem não é uma textura. Inclua a licença ao compartilhar os dados.
- © ESA WorldCover project 2021 / Contains modified Copernicus Sentinel data (2021) processed by ESA WorldCover consortium. Zanaga, D. et al. (2022), [ESA WorldCover 10 m 2021 v200](https://doi.org/10.5281/zenodo.7254221), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Recorte S12W042, classes reamostradas para a grade local. Consulte a [documentação](https://esa-worldcover.org/en/data-access).
- A base consolidada predios.geojson é disponibilizada sob ODbL 1.0, com as atribuições acima. Mantenha esta nota, as licenças e acesso à base derivada ao publicar.

## Modelagem

Avião da Feira, hélices e paraquedas foram produzidos para o projeto com scripts Blender. O som do motor é um efeito de ruído sintetizado. O projeto continua utilizando a base Lyra e a tecnologia Unreal Engine da Epic Games nas condições das licenças do projeto. Não foram importadas fotografias de rua ou imagens de satélite como texturas.


## Superfícies e paisagem

Mapas de cor, normais e rugosidade a 1K, com recorte, ajustes de tom e escala, misturados nos materiais de jogo.

- [Poly Haven, CC0](https://polyhaven.com/license) — [Clay Roof Tiles](https://polyhaven.com/a/clay_roof_tiles), [Cobblestone 02](https://polyhaven.com/a/cobblestone_02), [Gravel Ground 01](https://polyhaven.com/a/gravel_ground_01).
- [ambientCG, CC0](https://docs.ambientcg.com/license/) — [Plaster001](https://ambientcg.com/view?id=Plaster001), [Concrete033](https://ambientcg.com/view?id=Concrete033), [Ground037](https://ambientcg.com/view?id=Ground037), [Asphalt012](https://ambientcg.com/view?id=Asphalt012).

O kit urbano e as seis espécies vegetais estilizadas foram modelados por script no Blender. A atmosfera e o volume de nuvens usam recursos da instalação do Unreal. As cores, os comércios e as fachadas são representações artísticas.

## Guarda-roupa

Oito conjuntos desenhados e modelados para este projeto, com base no roteiro e nas referências locais. Os corpos, os esqueletos e os pesos usados na adaptação são do Lyra Starter Game da Epic Games. As exportações de referência do Blender são arquivos de trabalho do projeto e não devem ser anunciadas como recursos CC0. As duas animações de gesto usam transformações programadas dos ossos e não têm trilha musical. Nenhum modelo de pessoa real, rosto MetaHuman ou pacote externo de personagem foi importado.


## Etapa 3 • Personagens

Modelos gerados com [TRELLIS, da Microsoft](https://github.com/microsoft/TRELLIS), a partir das artes originais do usuário. O [código do TRELLIS tem licença MIT](https://github.com/microsoft/TRELLIS/blob/main/LICENSE). A licença se refere ao código da ferramenta e não substitui os direitos das artes ou as condições dos serviços usados. Esqueletos e animações do Lyra Starter Game, da Epic Games, adaptados ao projeto. O ajuste dos modelos, os pesos e as prévias foram realizados no Blender. Nenhum personagem de outra franquia foi incorporado.


## Etapa 4 • Mapa de seis lugares

- Fotografias fornecidas pelo usuário em Locais_Fotos. Foram usadas como referência as imagens 01_Portal_da_Cidade, 02_Igreja_Catolica, 03_Casarao_do_Arroz, 04_Rodoviaria, 05_Cruzeiro e 06_Praca_Lauro_de_Freitas. Partes das imagens 01, 02, 03, 04 e 06 também aparecem nos modelos do jogo. O recorte é por UV. Nenhuma fotografia foi buscada na internet ou publicada.
- Traçados adaptados de [© colaboradores do OpenStreetMap](https://www.openstreetmap.org/copyright), extrato local Realismo/dados/osm.xml sob [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/). A tabela de coordenadas e as posições provisórias vêm do roteiro do usuário. A geometria das vias e as adaptações ficam em Etapa4/Construir.py e Etapa4/Mundo.json. Dados viários derivados continuam sob ODbL 1.0.
- Malhas originais, carta ortográfica T_Carta, ícones vetoriais, iluminação e interfaces criados para Calmon Royale. Cores, coordenadas de textura e volumes definidos em Etapa4/Lugares.py, Construir.py e Acabamento.py. Reutilizados Kit, Arte, os personagens da Etapa 3 e o sistema de jogo do Lyra e ShooterCore já instalado. O mecanismo de interface é Slate com a fonte do Unreal. Nenhum elemento de outro jogo usado como referência visual foi importado.
- Reutilizados [Poly Haven](https://polyhaven.com/license) e [ambientCG](https://docs.ambientcg.com/license/) para telhas, pedra, terra, asfalto, concreto e reboco. As texturas e seus endereços estão discriminados nos créditos da Etapa 2. Os materiais M_Bioma e M_Tinta combinam amostras locais de terra ou reboco com as cores dos vértices.
- TRELLIS não gerou prédios nesta etapa. O uso do serviço foi interrompido no primeiro aviso de cota da etapa anterior. Não foram usados Google Maps ou Street View.

## Etapa 5 • Materiais
Texturas procedurais originais do Calmon Royale em Etapa5/Superficies.py. Materiais feitos no editor por Materiais.py. As amostras T_Reboco_D e T_Terra_D reutilizam Plaster001 e Ground037 da ambientCG sob CC0. Fotos locais e personagens fornecidos pelo usuário. A foto 07_Praca_Redonda é referência de geometria e paleta. Base cartográfica local © colaboradores do OpenStreetMap, ODbL 1.0, incluindo vias 407247759 e 916029274.


Flora.py e Folhas.py geram as árvores, cactos, folhagem, máscara e vento originais do projeto. Nenhum modelo de vegetação foi baixado.


Materiais em Pessoas.py e Rebake.py criados no Blender e no Unreal a partir dos seis personagens originais fornecidos. Sem novos modelos externos. As referências de esqueleto seguem as condições do projeto Lyra.

Etapa 5, ajustes após a referência visual. Composição de iluminação, interface e cenário de prévia próprios. Material de nuvem e formas básicas referenciados no motor Unreal instalado, sem incluir os arquivos do motor. A referência de direção visual foi fornecida pelo usuário e permanece na instalação local.

Praça Redonda e atlas. Geometria própria a partir da foto 07 fornecida como referência local, sem incorporar essa fotografia à malha. Traçado adaptado de © colaboradores do OpenStreetMap, sob ODbL 1.0, https://www.openstreetmap.org/copyright . Inclui os caminhos 407247759 e 916029274. Pintura do mapa e curvas ilustrativas geradas localmente.

Etapa 5.1 • Interface. Ícones e marca da serra desenhados em código no Slate para o Calmon Royale, sem pacote externo. Referência de HUD fornecida pelo usuário para a comparação. Capturas obtidas no próprio jogo. A tipografia padrão é referenciada no motor instalado, sem redistribuir os arquivos do motor.

Etapa 5.2 • Parte A. Baú, canteiros, copas, gramíneas e acabamento do terreno criados para o projeto em Python e no Unreal. Os mapas PBR são os mesmos da Etapa 5, com os créditos e licenças indicados acima. A notificação de cura é referenciada na instalação local do Lyra.

Etapa 5.2 • Parte B. Ruas, nomes, áreas de água e posições de referência adaptados de © colaboradores do OpenStreetMap, https://www.openstreetmap.org/copyright . Dados sob ODbL 1.0, obtidos do arquivo local e de https://overpass-api.de/api/interpreter em 16/12/2026. O script de consulta e a lista dos identificadores permitem localizar o recorte. Edificações, arranjo de fachadas, desvios de acesso, vegetação e propriedades rurais são uma interpretação para o jogo. Peças e pintura do atlas produzidas no projeto com materiais já creditados.

Etapa 6, fase 1. Camada de movimento e IK próprios sobre os personagens fornecidos e o esqueleto, as animações e os equipamentos do Lyra já instalados. Não incluí assets do Lyra na cópia de publicação.

Etapa 6, fase 2. Animação e mecânica de voo próprias sobre o velame original do Calmon Royale.

Etapa 6, fase 3. Colisões e separação de coberturas próprias a partir da geometria local de Miguel Calmon.

Etapa 6, fase 4. Fase4.py gera carrocerias, interiores simples, rodas e acessórios originais. Física Chaos Vehicles do UE 5.9. Som de escapamento procedural próprio e faíscas do Lyra referenciadas localmente.

Etapa 6, fase 5. Modelos próprios por Fase5.py com materiais PBR da biblioteca local já creditada. Painel montado de capturas do Unreal em Objetos.ps1.

Etapa 6, fase 6. Lobby e perfil em Slate e SaveGame do Unreal. Personagens e roupas do catálogo do projeto, sem download adicional.

Etapa 6, fase 7. Fase7.py cria o pátio, as bandeirolas e os alvos. Equipamentos referenciados do próprio Lyra.

Etapa 6, fase 8. Ônibus, malas, guichê e passagem de plataforma por Fase8.py. Passageiros reutilizam personagens locais com poses procedurais próprias.

Etapa 6, fase 9. Malha de orientação criada a partir de dados © colaboradores do OpenStreetMap, licença ODbL, https://www.openstreetmap.org/copyright, e de estradas rurais do projeto. Referências do painel fornecidas pelo usuário e capturas do próprio jogo.

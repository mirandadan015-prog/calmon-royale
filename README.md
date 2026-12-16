# Calmon Royale

Battle royale original ambientado em Miguel Calmon (BA), feito no Unreal Engine 5.9 em cima do **Lyra Starter Game**.

Este repositório tem **só as partes do Calmon Royale**:

| Pasta | Conteúdo |
|---|---|
| `Plugins/GameFeatures/CalmonRoyale/` | O jogo: código C++ (avião, paraquedas, zona, loot, bots, skins) e conteúdo (mapa `L_MiguelCalmon`, cidade, materiais) |
| `Config/` | Configurações do projeto |
| `LyraStarterGame.uproject` | Arquivo do projeto, com os plugins ativados |
| `CalmonRoyale_Fontes/` | Dados geográficos, heightmap e referências dos personagens |
| `Ferramentas/CalmonCidade/` | Scripts Python que geram a cidade dentro do editor |
| `Docs/` | Comandos e planos de cada etapa |

O Lyra em si **não está aqui**. A licença da Epic não deixa redistribuir. Cada pessoa baixa o Lyra de graça pela própria conta.

## Como montar no seu PC

1. **Instale o Unreal Engine 5.9** pelo Epic Games Launcher.
2. **Instale o Visual Studio 2022 Community** com:
   - "Desenvolvimento de jogos com C++";
   - MSVC v143 (14.44);
   - Windows 11 SDK 10.0.26100;
   - Ferramentas do Visual Studio para Unreal Engine.
3. **Baixe o Lyra Starter Game** no Fab (é grátis) e crie o projeto para a versão 5.9, numa pasta como `D:\CalmonRoyale`.
4. **Instale o Git LFS** (`git lfs install`) e clone este repositório:
   ```
   git clone https://github.com/mirandadan015-prog/calmon-royale.git
   ```
5. **Copie tudo do repositório para dentro da pasta do Lyra**, substituindo quando perguntar. Isso inclui `Plugins`, `Config`, o `.uproject` e o resto.
6. Clique com o botão direito no `LyraStarterGame.uproject` e escolha **Generate Visual Studio project files**. Depois abra o projeto: ele vai compilar o plugin na primeira vez, e isso demora.
7. No editor:
   1. abra o mapa `/CalmonRoyale/Maps/L_MiguelCalmon`;
   2. em **Window → World Settings**, confira se **Default Gameplay Experience** está em `B_Calmon_BattleRoyale`;
   3. aperte **Play**.

## Controles

| Tecla | Ação |
|---|---|
| F | Saltar do avião |
| W | Mergulhar |
| Espaço | Abrir o paraquedas |
| E | Pegar item ou abrir caixa |
| H | Kit médico |

## Como trabalhar junto sem dar conflito

- Os arquivos do Unreal (`.uasset` e `.umap`) são **binários**: duas pessoas não conseguem juntar mudanças no mesmo arquivo. Antes de editar um asset, avise o grupo ou use `git lfs lock <arquivo>`.
- O mapa usa **World Partition com um arquivo por ator**, então várias pessoas podem mexer em partes diferentes do mapa.
- Crie uma **branch** para cada mudança e abra um Pull Request.
- `Binaries/`, `Intermediate/`, `Saved/` e `DerivedDataCache/` ficam fora do Git. Cada PC gera os seus.

## Requisitos

PC parecido com o do desenvolvimento (GTX 1650 de 4 GB e 20 GB de RAM), com o jogo em qualidade Média, ou melhor.

## Créditos e licenças

- **Dados do mapa:** © colaboradores do OpenStreetMap (ODbL).
- **Elevação:** AWS Terrain Tiles (Mapzen/SRTM).
- **Lyra Starter Game e Unreal Engine:** © Epic Games, sob a EULA do Unreal Engine.
- **Personagens e skins:** criações originais do projeto.


## Instalação complementar

O mapa padrão é L_Calmon_Pontos. Não há fotos de referência avulsas, cinco texturas fotográficas importadas, arquivos de trabalho do Blender ou exportações do Lyra nesta cópia. Restaure as fotos autorizadas em CalmonRoyale_Fontes/Locais_Fotos e use Personagens/Ferramentas/Lugares.py no editor para reconstruir as texturas antes de abrir o mapa. Os scripts e o atalho do PC de desenvolvimento usam caminhos locais. Os JPGs da galeria são cópias de consulta. O projeto original mantém os PNGs.

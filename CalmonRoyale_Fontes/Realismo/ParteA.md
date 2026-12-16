## Etapa 2 • Parte A

O perfil padrão do Calmon usa escalabilidade Média, TSR, sombras em cascata, duas cascatas e limite de 576 MiB para o streaming de texturas. A opção -CRAlto ativa o perfil mais pesado durante a partida. O tamanho do pool é uma parcela do uso de memória e não corresponde à VRAM total. A resolução da janela de medição é 1920 × 1080. A porcentagem de resolução do jogo é registrada no log. O editor pode redimensionar a área da interface ao tirar as capturas.

O teste percorre o mapa configurado em World Settings. Ele cria um jogador e 29 bots. A rota, o ponto de observação no centro e os deslocamentos até os itens são controlados somente no teste. A abertura automática usa a lógica da partida. O teste encurta o fechamento da zona, aplica um efeito de dano do jogador a um bot e encerra os demais bots para conferir o resultado. Essa etapa não mede a habilidade de combate dos bots nem simula uma rodada competitiva completa.

O protótipo do Avião da Feira e o velame vêm de CalmonRoyale_Fontes\Blender\voo.py. O arquivo Feira.blend contém as malhas em metros e Feira.json guarda o intercâmbio em centímetros. O código de importação cria três níveis de detalhe em malhas estáticas separadas. As hélices giram separadamente e o som é um efeito de motor por ruído filtrado e pulsos de escape. As medições com -NoSound não validam a saída de áudio.

### Repetir no PowerShell

Com o projeto fechado, a partir de E:\UnrealProjetos\CalmonRoyale_Fontes\Realismo, execute Compilar.ps1, depois Testar2.ps1 A. As imagens vão para a pasta Prints e os logs ficam ao lado dos scripts. Medir.py cria o CSV com as medições do RHI e da NVIDIA. Auditar.py confere a presença das tags dos atores originais. Os testes usam o editor em segundo plano.

O script HLOD.ps1 A salva uma cópia do mapa e dos pacotes externos, depois chama o comando abaixo. SetupHLODs identifica as células e os atores de representação à distância. BuildHLODs constrói as representações. Repita após mudar a geometria ou as camadas e com o projeto fechado.

    & "C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" "E:\UnrealProjetos\LyraStarterGame.uproject" /CalmonRoyale/Maps/L_MiguelCalmon -run=WorldPartitionBuilderCommandlet -Builder=WorldPartitionHLODsBuilder -SetupHLODs -BuildHLODs -AllowCommandletRendering -NoP4 -Unattended

[Documentação do World Partition e HLOD da Epic](https://dev.epicgames.com/documentation/unreal-engine/world-partition-hierarchical-level-of-detail-in-unreal-engine)

A medição de 10 s com 1 jogador e 29 bots começou com 30 participantes por partida. No fim da amostra de referência havia 29 vivos, com 30,97 FPS e 2.867 MiB no RHI. Após os ajustes havia 26 vivos, com 27,44 FPS e 2.182,4 MiB no RHI. O valor de 40 FPS não foi atingido. O ensaio registra um intervalo de jogo e pode variar com a distribuição dos bots e o carregamento das células. A amostra preliminar de 1920 × 1048 não entra nessa comparação.

Abertura automática observada a 119,15 m, pouso com 100 de vida, 30 pousos, duas coletas, dano fora da zona, eliminação e tela de vitória confirmados em PIE. O construtor processou 210 HLODs com 706 avisos e zero erros. Os avisos de camada inválida caíram de 558 ocorrências para zero. Há avisos de localização e de anexação de componentes em vias, além dos avisos anteriores de cor de equipe no HUD de eliminações do Lyra. Os 292 arquivos originais de atores com tags da cidade foram conferidos por SHA-256 sem divergências. A cópia do mapa que o usuário deixou marcada para salvamento está em E:\CalmonRoyale_Backups\Realismo_20261215_A\L_MiguelCalmon_usuario.umap.

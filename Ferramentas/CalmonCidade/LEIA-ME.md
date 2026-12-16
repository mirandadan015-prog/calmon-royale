# CalmonCidade | Miguel Calmon no Lyra

Extraia o ZIP em `E:\`. Confira se existe `E:\CalmonCidade\10-Chao.py` sem uma segunda pasta CalmonCidade. O pacote usa o projeto e as fontes já instalados no notebook. Não precisa baixar bibliotecas.

1. Guarde uma cópia do mapa com seus atores externos. Salve o trabalho pendente antes de começar. Abra `E:\UnrealProjetos\LyraStarterGame.uproject` e o nível **/CalmonRoyale/Maps/L_MiguelCalmon**. Saia do Play.
2. Em **Configurações → Escalabilidade do motor**, selecione **Médio**. Em **Janela → Partição do mundo → Editor da partição do mundo**, selecione o terreno inteiro e use **Carregar região da seleção**. Mantenha as camadas de dados carregadas. No Organizador, oculte **CR Planta guia** pelo olho para conferir o chão.
3. No **console do editor**, execute uma linha por vez, aguardando o fim de cada etapa. Leia as mensagens **Calmon •** no Registro de saída. Se houver erro, pare e consulte [AJUDA.md](AJUDA.md).

```text
py "E:/CalmonCidade/10-Chao.py"
py "E:/CalmonCidade/20-Ruas.py"
py "E:/CalmonCidade/30-Casas.py"
py "E:/CalmonCidade/40-Marcos.py"
py "E:/CalmonCidade/50-Detalhes.py"
```

Espere os shaders. Confira o chão, as calçadas, os pontos lidos, a igreja, a praça, o portal, a caixa-d’água e o PlayerStart. Use **Ctrl+Z** para desfazer a última montagem antes de salvar. Os recursos reutilizáveis são gravados separadamente em `/CalmonRoyale/Cidade/` e permanecem disponíveis.

**Somente depois da inspeção**, rode a conferência final. Ela valida os lotes e salva os pacotes pendentes do mapa e seus atores externos, inclusive outras edições pendentes nesse nível.

```text
py "E:/CalmonCidade/60-Conferir.py"
```

Confira `E:\CalmonCidade\Cache\relatorio_60.json`. Em **Construir → Construir HLODs** (Build → Build HLODs), gere os proxies de distância no editor. Reabra o mapa e use **Jogar**. No console do jogo, confira `stat fps`, `stat RHI` e `stat streaming`. A meta de 40 FPS e menos de 1.500 chamadas no centro depende de medição na GTX 1650. Esta entrega foi testada com dados sintéticos e interfaces simuladas.

**Opcional para desfazer as casas** — `py "E:/CalmonCidade/31-Limpar.py"` remove somente os atores identificados da etapa 30. Rode 30 novamente para reconstruir. Os muros da etapa 50 permanecem. Repetir uma etapa íntegra preserva o que já existe.

A experiência de jogo configurada manualmente, os arquivos geográficos e os plugins originais não são editados.

# Conferência e recuperação no editor

As traduções podem variar. Os comandos em inglês entre parênteses ajudam a localizar a função na versão instalada. Os scripts devem ser executados em modo de edição pelo console com `py`. Não abra .py por duplo clique. Mantenha a pasta `cidade` ao lado dos scripts numerados.

## Antes de gerar

- O nível precisa estar com World Partition ativo e os 256 componentes da paisagem carregados. O centro é (0, 0, 0), a escala é 100/100/100 e os limites são ±100800 cm. A conferência bloqueia mapas diferentes, Play e regiões incompletas. Se a identificação de atores estiver indisponível, verifique se o módulo de editor World Partition está disponível nesta versão. Evite rodar novamente sem verificar a região carregada.
- As fontes esperadas em `E:\UnrealProjetos\CalmonRoyale_Fontes` são `MiguelCalmon_Heightmap_2017.png` cinza 16 bits e `MiguelCalmon_dados.json`. Use o mesmo relevo usado no mapa. Alterações feitas depois com a ferramenta Esculpir podem produzir desníveis. A planta-guia é opcional.
- Mantenha uma cópia do conteúdo do Game Feature e das pastas de atores externos. Os scripts não copiam o projeto inteiro. Cada montagem tem transação própria. O editor pode limitar o histórico em cenas pesadas. Cancelamento da montagem tenta retirar apenas os atores recém-criados. Um erro no meio da operação deve ser revisado antes de salvar.
- Caso apareça o aviso de memória, feche outras janelas 3D, desabilite **Tempo real** no visor com Ctrl+R durante a montagem, selecione **Médio** e espere terminar a compilação. Se o aviso persistir, suspenda a geração até liberar memória. O pool de 1500 MB não limita toda a VRAM da GPU.

## 10 e 20 | Superfícies e vias

O script 10 cria `M_Sertao_<assinatura>` e `T_Bioma_<assinatura>` em **CalmonRoyale Content → Cidade → Chao**. A máscara de 1024² projeta o solo urbano a cerca de 40 m das vias e caatinga no restante. A variação de cor é procedural. Não apague M_Terreno. Confira no ator **Landscape → Detalhes → Material da paisagem** a nova atribuição. Para retoques, use **Paisagem → Pintar → Camadas de destino → + → Informações de camada com peso** (Weight-Blended Layer) para Terra, Caatinga e Calcamento. Terra é o fundo automático e a máscara funciona mesmo sem pintar.

Caso um pino de material esteja indisponível, verifique o log e abra o material no editor. A posição mundial absoluta XY dividida por 201600 e somada a 0,5 fornece UVs para T_Bioma. O canal R controla a mistura entre Terra e Caatinga. Os canais G e B controlam variação de cor. Use **Aplicar** e aguarde os shaders. Não substitua o material anterior por um grafo com erro. Para resolver um conflito de asset incompleto, preserve uma cópia e mova o pacote incompleto para outra pasta do Navegador de Conteúdo antes de repetir.

A etapa 20 recorta cada trecho em ±1008 m. Se uma via sair e voltar, as partes internas ficam separadas. O número de trechos pode diferir do total de ruas. Asfalto, paralelepípedos, calçadas e terra usam texturas locais pequenas. A pista segue o PNG a cada 3,5 m ou menos. O perfil de maior torção de cada trecho aproveitável usa **Spline Mesh**. Os demais prismas e calçadas são agrupados por malha, cor, colisão e distância em **HISM** (instâncias hierárquicas). Cruzamentos usam prioridades geométricas e recortes, com ajustes milimétricos. Verifique cruzamentos oblíquos e lombadas no relevo real.

## 30 a 50 | Construções e marcos

Os lotes ficam em células de 252 m. O gerador segue faces fechadas da rede e reserva espaços para praças, marcos e início. Ruas sem quadra fechada, lotes íngremes ou sem espaço podem ficar sem casas. A porcentagem de entradas abertas depende de soleiras acessíveis. As casas abertas têm um cômodo com colisão e piso. A colocação de itens de jogo está fora desta etapa.

Os pontos dentro dos limites são lidos sem filtro de categoria. Os marcadores comuns usam fachadas fictícias, sem marcas, residentes ou detalhes de instalações sensíveis. Se o volume não couber, um mosaico sem colisão marca a posição exata e o registro informa o índice do ponto. O portal requer uma via principal adequada ao norte. A torre usa a amostra mais alta até 800 m da praça. A escada evita vias e termina antes de um desnível excessivo.

Se a criação de Blueprint falhar, abra **CalmonRoyale Content → Cidade → V1 → Lotes**. No Blueprint indicado, verifique a quantidade de componentes pelo número final do nome. Para HISM procure **Adicionar → Hierarchical Instanced Static Mesh** e para Via use **Adicionar → Spline Mesh**. Mantenha os componentes sob a raiz, sem malhas ou transformações extras. Use **Compilar → Salvar**. Se a instalação não expuser alguma API, conserve o erro completo do Registro de saída para adaptação. O gerador exige sua própria marca de origem e recusa substituir assets manuais.

As formas básicas vêm da Engine. O pacote só solicita Nanite em cópias de formas curvas se permitido no perfil. O cubo leve mantém o descarte por distância. Para conferir uma cópia, abra **Cidade → V1 → Malhas → SM_CC_… → Configurações de Nanite → Habilitar suporte a Nanite**. Não edite a malha da Engine. Os componentes HISM usam cortes de 90, 205, 320 ou 440 m, sujeitos às regras do renderizador.

## 60 | Antes e depois de salvar

- O comando final confere o material, as assinaturas, a quantidade de atores e instâncias e os pontos. Se faltar um marco essencial ou uma entrada acessível, consulte `Cache/pendencias_60.json` quando disponível. Se o motivo for uma posição incompatível, revise o local no editor. A conferência não reconhece correções manuais como lotes gerados. Só salve manualmente depois da revisão. Se faltarem lotes, carregue as regiões ou desfaça a etapa com falha. Não apague etiquetas dos atores gerados.
- A verificação grava apenas os pacotes pendentes reconhecidos desse nível e suas pastas externas. Se o editor não confirmar o salvamento, veja **Registro de saída**, valide os atores no Organizador e use **Arquivo → Salvar tudo** somente após conferir as alterações pendentes dos demais pacotes.
- O proxy HLOD exige construção manual. Se a criação da camada não estiver disponível, use **Adicionar → Diversos → Camada HLOD** (HLOD Layer), tipo **Instancing**, em `Cidade/V1/Lotes`. Selecione os lotes HISM e Via no Organizador e atribua em **Detalhes → HLOD → Camada HLOD**. Construa HLODs após o salvamento. Essa tarefa pode demorar no disco USB.
- Confira **Configurações do projeto → Renderização → Sombras → Método de mapa de sombras → Mapas de sombras** (Shadow Maps). O perfil esperado tem `r.Shadow.Virtual.Enable 0` e `r.Streaming.PoolSize 1500`. O script lê as configurações existentes sem reescrever os INIs.
- A estimativa considera um envio por componente de cidade dentro do alcance radial em torno da praça. Oclusão, passes extras, HLOD, sombras, terreno, Lyra e a câmera real mudam o resultado. Com shaders prontos, repita o mesmo trajeto durante 60 s em Médio. Registre resolução, FPS, chamadas e memória. Entre numa casa aberta, teste colisão, observe as calçadas e confira o mapa após fechar e reabrir.

## Testes independentes

Para repetir os testes fora do Unreal, na pasta extraída, use `py -3 -B -m unittest discover -s tests -v` com Python 3.9 ou superior. Os cenários usam coordenadas fictícias. O pacote não requer pip, acesso à internet, Starter Content ou o código Python do pacote CalmonLocal.

## Etapa 3 • Personagens do usuário

O editor encerrou normalmente antes das alterações. A cópia E:\CalmonRoyale_Backups\Personagens_20261216_1214 inclui 1.354 arquivos de conteúdo, 33 de código, configurações, a documentação e as fontes dos personagens. O mapa e os seis GLBs originais foram conferidos. Cada correção do importador preserva a versão anterior do que foi alterado. Não foi feito commit.

### Modelos e animações

| Personagem | Altura | Triângulos próximos | Triângulos distantes |
|---|---:|---:|---:|
| Personagem base | 178 cm | 6.192 | 742 |
| Pistolinha | 150 cm | 9.952 | 1.194 |
| Homem de terno | 180 cm | 7.616 | 912 |
| Mulher de verde | 168 cm | 7.120 | 854 |
| Vaqueiro do Sertão | 178 cm | 7.496 | 898 |
| Guardião da Serra | 178 cm | 9.000 | 1.078 |

1. A limpeza removeu duplicações na malha, fechou bordas, corrigiu as normais, aplicou suavização a 40° e encostou as solas em Z zero. Reduzi a peça torta que atravessava a testa do Pistolinha sem pintar novamente a textura. Cada personagem manteve o mapa de cor de 1.024 × 1.024 e a proporção original. A frente em −Y no Blender passa para +Y no Unreal.
2. Os FBXs de Manny e Quinn exportados do Lyra na etapa anterior foram reaproveitados. Cada rig foi ajustado pelas seções transversais do corpo. Calculei pesos automáticos e transferi pesos dos vértices vizinhos da referência, com limite de quatro influências. A primeira corrida revelou ligações das mãos às coxas. Separei os membros pela conectividade da malha e corrigi a transição de quadril do Pistolinha. Usei um esqueleto próprio, IK Rig, IK Retargeter e um ABP_CR_PersonagemIA por corpo, com Retarget Pose From Mesh alimentado pelo componente invisível do Lyra. As animações originais foram preservadas.
3. O material mestre M_CR_PersonagemIA usa a cor de cada personagem, rugosidade 0,75 e especular 0,4. Reservei os parâmetros Neon e Dourado para as duas máscaras específicas de futuras skins. A dispersão de luz sob a pele foi deixada de fora para evitar custo na GTX 1650. A redução automática almeja 50%, 25% e 12% do total de triângulos. Cada modelo tem um ativo de física com 16 a 19 corpos. As imagens E3_02 documentam as formas antes do material. As E3_03 mostram os corpos texturizados.

As dez provas de pose usam os clipes do Lyra e os emotes do projeto. As vistas de queda e paraquedas usam os clipes de queda e ápice do salto para observar as articulações. A sequência de voo é verificada em partida. O teste lê o ponto de encaixe weapon_r na malha fonte. Ele não mede o contato exato dos dedos em todos os quadros nem o deslizamento de cada pé. Os modelos apresentam rosto pouco definido, dedos fundidos em algumas posições, pequenas interseções, deformações nas axilas e detalhe residual no boné. As costas foram estimadas pela IA.

### Seleção, prévia e gravação

No saguão, G abre o Guarda-Roupa. Clique ou use as setas, depois Equipar ou Enter. J abre os gestos para o personagem parado. A lista inclui Personagem base gratuito, Pistolinha, Homem de terno, Mulher de verde, Vaqueiro do Sertão raro e Guardião da Serra épico. Deixei as outras oito roupas em Clássicos, incluindo a versão anterior do Vaqueiro. As três opções pessoais sem raridade definida usam verde. Os bots têm peso 3 para a base e 1 para cada outro personagem novo. A prova E3_04 gerou 18 imagens, de frente, de costas e correndo. Mostrou seis escolhas entre os 29 bots, com nove usando o personagem base. A cápsula do Pistolinha tem 75 cm de meia altura e 32,5 cm de raio. A altura dos olhos passou de 80 cm para 66,7 cm, mantendo as regras de câmera e os controles originais.

Para evitar que uma nova skin mude a escolha gravada, o jogo salva o identificador estável do ativo. Ao ler um índice da Etapa 2 ele primeiro preserva uma cópia com o sufixo _Etapa2 e associa o índice ao Clássico correspondente. A gravação de teste conservou o Lampião de Prata no novo índice 13. As partidas automatizadas usam CR_Teste_GuardaRoupa, separado da escolha do jogador.

### Skins que aguardam cota

Não foi gerada nenhuma das três skins adicionais. O serviço TRELLIS retornou limite de ZeroGPU no primeiro pedido, para Corredor Noturno, e indicou 23 h 16 min de espera na ocasião. Parei no primeiro aviso. Piloto do Trilhão e Elite Dourada não foram enviados. Não houve novo login, assinatura ou aceite. Os seis GLBs existentes foram suficientes para concluir a integração.

Com cota disponível, execute os comandos abaixo separadamente no PowerShell. Pule modelos que já existirem e pare ao primeiro erro de cota.

```powershell
Set-Location -LiteralPath 'E:\UnrealProjetos\CalmonRoyale_Fontes'
python.exe -B -X utf8 .\Personagens\Ferramentas\gerar_trellis.py .\Personagens\Modelos_IA .\Personagens\Skins_PersonagemBase\03_Corredor_Noturno.png
python.exe -B -X utf8 .\Personagens\Ferramentas\gerar_trellis.py .\Personagens\Modelos_IA .\Personagens\Skins_PersonagemBase\04_Piloto_do_Trilhao.png
python.exe -B -X utf8 .\Personagens\Ferramentas\gerar_trellis.py .\Personagens\Modelos_IA .\Personagens\Skins_PersonagemBase\05_Elite_Dourada.png
```

O arquivo Personagens/Ferramentas/preparar.py reconhece os nove nomes e pula os já processados. Depois da geração, rode no Blender em segundo plano os scripts preparar.py e armar.py, nessa ordem. Os scripts gravam em Personagens/Etapa3. Com o editor fechado e um novo backup, use EditorIA.ps1 Importar, Testar2.ps1 IA2, EditorIA.ps1 Superficies, Testar2.ps1 E3_03 e Testar2.ps1 E3_04. EditorIA.ps1 fica em Personagens/Ferramentas. Testar2.ps1 e Compilar.ps1 ficam em Realismo. Verifique a pele, as mãos, o posicionamento do boné e as articulações das novas malhas antes de disponibilizá-las. A lista carrega somente definições disponíveis. A pasta do plugin para esses ativos é Content/IA.

### Resultado dos testes e decisões de desempenho

O primeiro percurso passou com 30,19 FPS e 2.173,2 MiB no RHI. A segunda tentativa chegou a 31,46 FPS e 2.399,7 MiB, mas o kit não foi confirmado no inventário. A busca do teste passou a verificar se há obstrução e a tentar outro ponto de coleta disponível, exigindo que o contador aumente. A regra de interação do jogador não foi alterada. Para reduzir o custo de desenhar os bots, usei os níveis de detalhe por distância, reduzi a atualização dos que estão longe e reservei animação completa para os próximos ou visíveis. O perfil Médio passou a usar uma cascata de sombra de até 896, menos amostras de nuvens, reserva para superfícies de renderização com mínimo de 205 MiB e 420 MiB para streaming de texturas. Isso pode diminuir a nitidez à distância. O modo Alto continua opcional.

| Ensaio no centro com 30 vivos | FPS | Pico RHI | Pico da placa no intervalo |
|---|---:|---:|---:|
| Etapa 2 | 30,99 | 2.321,0 MiB | 3.012 MiB |
| Etapa 3 final | 33,59 | 2.206,6 MiB | 3.189 MiB |

A medição no log PIE-E3_05-20261216-132558 durou 10,06 s, com 338 quadros a 1920 × 1080 e TSR a 60%. Durante todo o processo desse último teste, o máximo amostrado pela NVIDIA foi 3.283 MiB, incluindo o editor e os outros programas. Isso representa 3,21 GiB, ou 3,44 GB decimais. A coluna RHI é a referência usada pelo roteiro para o jogo. São amostras, sem garantia de uso máximo em todos os instantes. O CSV Medidas-20261216-133129.csv mantém inclusive a tentativa que falhou.

O último teste repetiu saguão, avião, salto, paraquedas automático a 119,97 m e 30 pousos. O jogador manteve 100 de vida. A automação manteve imunidade durante a medição para preservar os 30 vivos e a removeu dos 30 depois. O teste confirmou os dois itens no inventário, dano da zona de 100 para 96, eliminação e vitória. Os deslocamentos até pontos de teste e as eliminações finais são controlados. O teste de rede em duas instâncias locais confirmou que o cliente viu o Homem de terno e o servidor viu o Vaqueiro do Sertão. A conexão foi testada antes do último ajuste do perfil de gráficos. Não houve teste na internet. O teste do jogo foi feito no editor em PIE, sem som. O modo direto -game que apresentou erro de material do Landscape antes desta etapa não faz parte da validação.

O projeto compilou em todas as fases. O script Personagens/Ferramentas/validar_etapa3.py confirmou 1.354 arquivos de conteúdo anteriores intactos por SHA-256, 55 ativos novos e os testes. A galeria reúne as 62 imagens E3. O jogo abre com G no saguão para escolher o personagem. As fotos E3_05 são do fluxo final e a opção E3_Rede de Testar2.ps1 é o teste local com dois jogadores.

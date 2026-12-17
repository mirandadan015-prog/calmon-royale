from pathlib import Path
# Malha viária do jogo, incluindo ramais. Dados © colaboradores OpenStreetMap, ODbL.
aqui6=Path(__file__).resolve().parent
reg6=aqui6.parent/'Etapa52'/'Regiao.py'
__file__=str(reg6)
exec(reg6.read_text(encoding='utf8').split('# Constrói uma única malha')[0])
from math import ceil,dist
edges6=set()
for line6 in rede.geoms:
    for a6,b6 in zip(line6.coords,list(line6.coords)[1:]):
        n6=max(1,ceil(dist(a6,b6)/18))
        pts6=[tuple(round(a6[j]+(b6[j]-a6[j])*i/n6) for j in range(2)) for i in range(n6+1)]
        for p6,q6 in zip(pts6,pts6[1:]):
            if p6!=q6:edges6.add(tuple(sorted((p6,q6))))
print('arestas',len(edges6))
saida6=aqui6/'Ruas.txt'
saida6.write_text('// © colaboradores OpenStreetMap • ODbL • openstreetmap.org/copyright\n'+'\n'.join('{%d,%d,%d,%d},'%(*p6,*q6) for p6,q6 in sorted(edges6))+'\n',encoding='utf8')

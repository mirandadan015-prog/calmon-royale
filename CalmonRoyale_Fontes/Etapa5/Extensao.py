# Coordenadas (L,N) da tabela do usuário, metros. Malhas globais continuam no sistema local da Etapa 4.
centros[2]=['Casarão do Arroz',995,-561,0,'Confirmada']
centros[4]=['Cruzeiro',-278,956,54,'Confirmada']
delta=[-440,-350,0];lado=2000
import networkx as nx
g=nx.Graph()
for w in osm.findall('way'):
    tags={t.get('k'):t.get('v') for t in w.findall('tag')}
    if tags.get('highway') in ('primary','secondary','unclassified','residential','tertiary','service','trunk','track'):
        ps=pts(w)
        for a,b in zip(ps,ps[1:]):g.add_edge(a,b,weight=dist(a,b))
g=g.subgraph(max(nx.connected_components(g),key=len))
path=nx.shortest_path(g,min(g,key=lambda p:dist(p,(345,215))),min(g,key=lambda p:dist(p,(1085,1129))),weight='weight')
rota=list(LineString(path).simplify(11).coords)
# Desvio nos últimos metros para passar pela entrada, entre as duas fileiras de casas.
rota=[p for p in rota if p[0]<975]+[(998,1129),(1010,1129),(1085,1129),(1097,1129)]
vias_novas.extend([['Terra',10,rota],['Terra',8,[(1097,1129),(1176,1129),(1258,1104),(1323,1146),(1438,1184)]]])
vias_novas.append(['Terra',9,[(-188,-210),(-188,-141)]])
print('OSM:',len(path),'nós até o Casarão',round(LineString(rota).length),'m')
# Mantém a via antiga como acesso rural sem marcador.
for a in loot:
    if a[0]==-1:
        a[1]+=delta[0];a[2]+=delta[1]
        if max(abs(a[1]),abs(a[2]))>985:a[1],a[2]=uni(367,564),uni(601,647)
model('Piso');block(440,350,-1,2000,2000,2)
for j in range(81):
    y=j*25-650;line=[]
    for i in range(81):
        x=i*25-560;line.append((x,y,-.001))
        if i and j:poly([prev[i-1],line[-2],line[-1],prev[i]],'@Bioma:7a843b')
    prev=line
for j in range(4):
    x,y=rot(1000,0,j*90);block(x+440,y+350,75,1,2000,150,j*90)
slots('Piso')
model('Serras')
for k in range(4):
    for j in range(15):
        line=[]
        for i in range(161):
            t=i/160;d=1000+j*42
            x,y=rot((t-.5)*2*d,d,k*90)
            z=-.035 if j==0 else (1-cos(j*.31))*(64+sin(t*26+k)*21+sin(t*49)*11+uni(-2.7,2.7))
            line.append((x+440,y+350,z))
            if j and i:
                poly([prev[i-1],line[-2],line[-1],prev[i]],'@#MI5_Grama:'+tone('80ad54',uni(.88,1.12)))
                if 2<=j<=11 and i%2==0:
                    for q in range(2):
                        X=x+440+uni(-8,8);Y=y+350+uni(-7,7)
                        U=(X,Y,z+uni(3.5,7.2))
                        R=uni(5.,10.)
                        for t0 in [0,pi*.5]:
                            V=(R*cos(t0),R*sin(t0),0)
                            folha(sub(U,(0,0,8)),add(U,(0,0,8)),V,rand.choice(['55752c','547c37','668729','456a2a']))
        prev=line
slots('Serras')
nomes.extend(['Piso','Serras'])
tracado=[LineString(ps).buffer(w*.5+2.8) for mat,w,ps in vias_novas]
tracado.extend([rect(1002,1080,1172,1169),rect(505,809,616,862),rect(1205,1055,1281,1103)])
tree=STRtree(tracado)
def livre(x,y):return not len(tree.query(Point(x,y),predicate='intersects'))
def manter(a):
    gr,k,x,y=a[:4]
    if gr!=-1 or k in ('Piso','Vias','Serras'):return True
    if not (-557<x<1437 and -647<y<1347):return False
    if k in ('Capim','Moita','Palma','Rocha','Umbu','Juazeiro','Algaroba','Mandacaru','XiqueXique','Cerca') and LineString(rota).distance(Point(x,y))<8:return False
    return True
instances[:]=[a for a in instances if manter(a)]
for i in range(2350):
    x=uni(-555,1434);y=uni(-644,1344)
    if (x<746 and y<746) or not livre(x,y):continue
    k=rand.choice(['Algaroba','Mandacaru','Juazeiro','Umbu','XiqueXique','Moita','Moita','Mandacaru'])
    instance(k,x,y,-.06,uni(0,360),uni(.66,1.32),350)
    if i%2==0:instance('Capim',x+1,y+1,.03,0,1,85)
for i in range(71):
    x=uni(-424,-277);y=uni(376,447)
    if livre(x,y):instance(rand.choice(['Moita','Umbu','Mandacaru']),x,y,0,uni(0,360),uni(.8,1.3),320)
for i,(x,y) in enumerate([(552,840),(568,842),(1239,1081),(1260,1080)]):
    instance('Casa'+str(i),x,y,0,0,1,570)
    drop(x+delta[0]-1,y+delta[1]+2,.15,0)
    for j in range(-2,3):instance('Cerca',x+10*j,y-10,0,0,1,202)
for j in range(24):instance('Cerca',834+10*j,1067,0,0,1,210)
assert all(max(abs(a[1]),abs(a[2]))<985 for a in loot if a[0]<0)
assert max(abs(c[1]-350) for c in centros)<865 and max(abs(c[2]-200) for c in centros)<865

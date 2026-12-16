from pathlib import Path
import sys,math,json,random,collections
G=Path(__file__).resolve().parent;V=G/'V2'
sys.path[:0]=[str(G/'geo_lib'),r'E:\CalmonCidade\CalmonCidade']
import numpy as np
from PIL import Image
from shapely.geometry import Point,Polygon,LineString,shape,box
from shapely.affinity import affine_transform,scale
from shapely.strtree import STRtree
from cidade import casas,cena,dados
base=dados.carregar(G.parent)
rng=random.Random(1627)
lat,lon=-11.429,-40.5955;dy=110574;dx=111320*math.cos(math.radians(lat))
def obj(s):return json.loads((V/s).read_text(encoding='utf8'))
def gravar(s,d):(V/s).write_text(json.dumps(d,ensure_ascii=False,separators=(',',':')),encoding='utf8')
linhas=[LineString(r.pts) for r in base.ruas]
ruas=STRtree(linhas)
vias=STRtree([l.buffer(max(1.,r.largura*.37)) for l,r in zip(linhas,base.ruas)])
agua=obj('agua.json');cover=np.asarray(Image.open(V/'WorldCover.png'))
valas=[Polygon([v[:2] for v in a['pontos']]) if a['tipo']=='lago' else LineString([v[:2] for v in a['pontos']]).buffer(1.) for a in agua]
marcos=[Point(*m['xy']).buffer({'stadium':52,'marketplace':15,'place_of_worship':11,'park':6}.get(m['tipo'],5)) for m in obj('marcos.json')]
ocup=STRtree(valas+marcos+[Point(*base.topo).buffer(5)])
plano=cena.Cena(base)
casas_reais=[];grupos=collections.Counter()
def prof(x,y):
    return base.z(x,y)
def inscrever(p,seq):
    if p.area<22 or p.area>1600: return 'tamanho'
    if len(ocup.query(p,predicate='intersects')):return 'marco_ou_agua'
    for id in vias.query(p,predicate='intersects'):
        v=p.difference(vias.geometries[id])
        if v.is_empty:return 'via'
        if v.geom_type=='MultiPolygon':v=max(v.geoms,key=lambda u:u.area)
        if v.geom_type!='Polygon':return 'via'
        p=v
    if p.area<19:return 'via'
    centro=p.centroid
    q=p.minimum_rotated_rectangle
    if q.geom_type!='Polygon':return 'forma'
    for razao in (.994,.96,.9,.82,.74,.64,.56,.45):
        ret=scale(q,razao,razao)
        if p.buffer(.025).contains(ret):break
    else:return 'irregular'
    if ret.area<18:return 'irregular'
    coords=list(ret.exterior.coords)
    escolhas=[]
    for i in range(4):
        x,y=coords[i];xx,yy=coords[i+1]
        x1=(x+xx)/2;y1=(y+yy)/2
        w=math.hypot(x-xx,y-yy);d=ret.area/w
        if w<3.45 or d<3.35:continue
        linha=linhas[ruas.nearest(Point(x1,y1))]
        dist=linha.distance(Point(x1,y1))
        ang=math.atan2(ret.centroid.y-y1,ret.centroid.x-x1)-math.pi/2
        escolhas.append((dist,x1,y1,w,d,ang))
    if not escolhas:return 'estreita'
    dist,x,y,w,d,ang=min(escolhas)
    amostras=[prof(a,b) for a,b in coords[:4]]+[prof(x,y),prof(ret.centroid.x,ret.centroid.y)]
    piso=max(amostras)+.115;baixo=min(amostras)-.24
    if piso-baixo>6:return 'declive'
    if max(abs(x),abs(y))>1003:return 'borda'
    centro=math.hypot(x+70,y-16)<380
    sobrado=centro and ret.area>=95 and rng.random()<.46 or ret.area>260
    loja=centro and dist<17 and w>4.9 and rng.random()<.48
    px=x-w*.22*math.cos(ang);py=y-w*.22*math.sin(ang)
    soleira=prof(px,py)
    porta=w>5.15 and d>4 and dist<27 and piso-soleira<.58 and ret.area>=35 and rng.random()<(.68 if loja else .50)
    lote=casas.Lote(x,y,math.degrees(ang),w,dist,d,piso,baixo,porta)
    casas._montar(plano,lote,rng,porta,sobrado,loja)
    if piso-soleira>.24 and piso-soleira<1.3 and dist>2:
        degraus=math.ceil((piso-soleira)/.19)
        for i in range(degraus):
            altura=(1-i/degraus)*(piso-soleira)
            plano.caixa(px+math.sin(ang)*(.13+i*.28),py-math.cos(ang)*(.13+i*.28),soleira+altura/2-.08,2.42 if loja else 1.62,.29,altura+.08,'817A72',yaw=lote.yaw,colisao=True,grupo='medio')
    casas_reais.append([seq,*[round(t,3) for t in [ret.centroid.x,ret.centroid.y,piso,w,d,lote.yaw,x,y]],int(porta),int(loja),int(sobrado)])
    grupos['sobrados']+=int(sobrado);grupos['lojas']+=int(loja);grupos['acessiveis']+=int(porta)
    return 'casas'
polys=[]
for i,reg in enumerate(obj('predios.geojson')['features']):
    p=affine_transform(shape(reg['geometry']),[dx,0,0,-dy,-lon*dx,lat*dy])
    grupos[inscrever(p,i)]+=1;polys.append(p)
print('V2',grupos,flush=True)
assert grupos['casas']>1800 and grupos['acessiveis']>200
gravar('casas.json',casas_reais)
gravar('contagem.json',dict(grupos))
inst=0
with (V/'instancias.csv').open('w',encoding='ascii') as arq:
    for (i,j),lotes in sorted(plano.lotes.items()):
        for (forma,cor,col,grupo,piso),v in sorted(lotes.items()):
            assert forma=='Cube'
            for n in range(0,len(v),9):
                a=list(v[n:n+9])
                arq.write(f"{i},{j},{'telha' if piso=='telha' else cor},{int(col)},{cena.DISTANCIAS[grupo]},"+','.join(str(round(float(t),4)) for t in a)+'\n')
                inst+=1
print('Instâncias',inst)
# Amostras raster alinhadas ao terreno e locais candidatos para vegetação.
arvores=[];aridx=STRtree(polys)
for y in range(-999,1000,10):
    for x in range(-999,1000,10):
        tipo=int(cover[1008+y,1008+x]);chance={10:.29,20:.107,30:.043,40:.04,60:.014,50:.013}.get(tipo,0)
        if rng.random()>chance:continue
        a=x+rng.uniform(-4,4);b=y+rng.uniform(-4,4);pt=Point(a,b)
        if any(len(ind.query(pt.buffer(1.6),predicate='intersects')) for ind in [vias,ocup,aridx]):continue
        arvores.append([round(t,2) for t in [a,b,prof(a,b),tipo,rng.random()*360,rng.uniform(.71,1.25)]])
gravar('vegetacao.json',arvores)
print('Vegetação',len(arvores))
for q,a in zip(valas,agua):
    if a['tipo']!='lago':continue
    x1,y1,x2,y2=map(round,q.bounds)
    ocupados=[(x,y) for x in range(x1,x2+1,6) for y in range(y1,y2+1,6) if q.contains(Point(x,y))]
    confirmacao=sum(int(cover[y+1008,x+1008]==80) for x,y in ocupados)
    a['confirmado_ESA']=confirmacao>0
    print('Lago',a['id'],q.bounds,'pontos ESA',confirmacao,len(ocupados))
gravar('agua_validada.json',agua)
# Codificação do material e da amostra de cobertura em escala local
paleta={10:'576141',20:'91854d',30:'bf9859',40:'968249',50:'b18e69',60:'bd693e',80:'41696a'}
mapa=np.zeros((2017,2017,3),dtype=np.uint8)
for k,v in paleta.items():mapa[cover==k]=list(bytes.fromhex(v))
Image.fromarray(mapa).save(V/'Albedo_Cobertura.png')

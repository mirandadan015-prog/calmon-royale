from pathlib import Path
import math,json,sys,random,collections,csv
g=Path(__file__).resolve().parent;v=g/'V2'
sys.path[:0]=[str(g/'geo_lib'),r'E:\CalmonCidade\CalmonCidade']
from cidade import dados
from shapely.geometry import LineString,Point
from shapely.strtree import STRtree
from shapely.affinity import affine_transform
from shapely.geometry import shape
d=dados.carregar(g.parent)
r=random.Random(6710)
perfil={}
for row in csv.reader((v/'instancias.csv').open()):
    if row[3]=='1':
        x,y,z,w,b,h,yaw,pitch,roll=map(float,row[5:])
        key=round(x,1),round(y,1)
        if abs(roll)<1 and min(w,b)>2:perfil[key]=max(perfil.get(key,-999),z+h*.5)
itens=[]
def incluir(nome,x,y,z,a=0,sx=1,sy=1,sz=1,dist=95):
    itens.append([nome,*[round(a,4) for a in [x,y,z,a,sx,sy,sz]],dist])
for i,X,Y,p,w,b,a,x,y,aberta,loja,alto in json.loads((v/'casas.json').read_text()):
    u=math.cos(math.radians(a));s=math.sin(math.radians(a))
    def perto(m,dx,dy,z,sx=1,sy=1,sz=1,dist=75):
        incluir(m,x+dx*u-dy*s,y+dx*s+dy*u,p+z,a,sx,sy,sz,dist)
    perto('Grade',.22*w,-.19,.89)
    if aberta:perto('Ferro' if loja else 'Porta',-.22*w,-.015,.055,1.64 if loja else .98,1,.975,85)
    if loja:perto('Toldo',0,-.11,2.81,(w-.2)/3.05)
    if not aberta and not loja and w>9 and i%5==0:perto('Portao',-w*.22,-.16,.1,1,1,.94)
    h=perfil.get((round(X,1),round(Y,1)),-999)-p
    if 3.1<h<8.7 and i%4==0:incluir('Caixa',X,Y,p+h,a,1,1,1,177)
    if loja and 3<h<8.7:perto('Platibanda',0,-.12,h,w,1,1,150)
for pt in d.pontos:
    if pt.tipo in ['park','square'] and max(abs(pt.x),abs(pt.y))<970:
        for n in [-1,1]:incluir('Banco',pt.x+2*n,pt.y,d.z(pt.x+2*n,pt.y),90*n)
        incluir('Orelhao',pt.x+3,pt.y+3,d.z(pt.x+3,pt.y+3),-45)
lat,lon=-11.429,-40.5955;dy=110574;dx=111320*math.cos(math.radians(lat))
polys=STRtree([affine_transform(shape(e['geometry']),[dx,0,0,-dy,-lon*dx,lat*dy]) for e in json.loads((v/'predios.geojson').read_text())['features']])
for j,rua in enumerate(d.ruas):
    linha=LineString([p[:2] for p in rua.pts])
    if linha.length<25:continue
    anterior=None
    for k in range(12,int(linha.length)-6,32):
        centro=linha.interpolate(k);alvo=linha.interpolate(k+2)
        ang=math.atan2(alvo.y-centro.y,alvo.x-centro.x)
        lado=rua.largura*.5+.6
        x=centro.x-lado*math.sin(ang);y=centro.y+lado*math.cos(ang)
        if max(abs(x),abs(y))>980:continue
        z=d.z(x,y);a=math.degrees(ang)
        if j%5==0 and not len(polys.query(Point(x,y),predicate='intersects')):
            incluir('Poste',x,y,z,a,1,1,1,145)
            if anterior:
                X,Y,Z=anterior
                if abs(z-Z)<1.8 and math.hypot(x-X,y-Y)<38:
                    incluir('Fiacao',X,Y,Z+7.44,math.degrees(math.atan2(y-Y,x-X)),math.hypot(x-X,y-Y)/20,1,1,120)
            anterior=x,y,z
        if k==12 and j%3==0:incluir('Placa',x,y,z,a)
        if k==12 and j%17==0 and 5<rua.largura<12:incluir('Lombada',centro.x,centro.y,d.z(centro.x,centro.y)+.11,a,1,rua.largura/5)
        if r.random()<.173:
            nome=r.choice(['Entulho','Moto','Bicicleta','Carro'])
            if nome=='Carro' and rua.largura<7:continue
            l=rua.largura*.5-(1.03 if nome=='Carro' else .2)
            X=centro.x+l*math.sin(ang);Y=centro.y-l*math.cos(ang)
            if not len(polys.query(Point(X,Y).buffer(.83),predicate='intersects')):
                incluir(nome,X,Y,d.z(X,Y)+.135,a)
print(collections.Counter(q[0] for q in itens))
assert all(len(q)==9 and min(q[5:8])>0 for q in itens)
with (v/'rua.csv').open('w',newline='',encoding='ascii') as f:csv.writer(f).writerows(itens)

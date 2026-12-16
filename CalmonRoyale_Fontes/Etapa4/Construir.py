from pathlib import Path
exec(Path(__file__).with_name("Lugares.py").read_text(encoding="utf8"))

# Malha viária da cidade a partir do extrato OSM local
import networkx as nx
osm=ET.parse(ROOT.parent/'Realismo'/'dados'/'osm.xml').getroot()
nodes={n.get('id'):((float(n.get('lon'))+40.5955)*109110+90,550-(float(n.get('lat'))+11.429)*110610) for n in osm.findall('node')}
G=nx.Graph()
for way in osm.findall('way'):
    tags={e.get('k'):e.get('v') for e in way.findall('tag')}
    if tags.get('highway','') in ('','footway','steps','path','cycleway','pedestrian'):continue
    nd=[n.get('ref') for n in way.findall('nd')]
    for a,b in zip(nd,nd[1:]):
        if a in nodes and b in nodes:G.add_edge(a,b,weight=dist(nodes[a],nodes[b]),name=tags.get('name',''))
G=G.subgraph(max(nx.connected_components(G),key=len))
entradas=[(180,-28),(203,125),(-360,418),(352,208),(-188,-225),(110,317)]
points=[min(G,key=lambda v:dist(nodes[v],p)) for p in entradas]
pares=[(0,1),(1,3),(1,5),(3,5),(2,5),(4,0),(4,2)]

model('Vias');instance('Vias',0,0)
def rua(mat,w,*points,draw=True):
    if draw:
        for a,b in zip(points,points[1:]):
            x,y=mul(add(a,b),.5);ang=degrees(atan2(b[1]-a[1],b[0]-a[0]))
            box(x,y,.017+len(roads)*.00048,dist(a,b)+w*.34,w,.049,mat,ang)
    roads.append([mat,w,list(points)])
# Acessos ajustados, junto aos prédios. Traçado entre bairros simplificado a partir das rotas acima.
rua('Asfalto',13,(180,-736),(180,-275));rua('Asfalto',14,(180,-275),(180,15),draw=False)
rua('Asfalto',12,(180,15),(206,69),(230,78),(322,234),(346,198))
rua('Pedra',9,(206,69),(181,77),(181,125),(201,125),(205,247),(197,259),(154,257),(149,257))
rua('Pedra',10,(181,125),(247,125),(258,125));rua('Pedra',9,(236,125),(236,77),(181,77))
rua('Pedra',9,(322,234),(302,267),(154,257))
rua('Terra',10,(-360,418),(-396,491),(-301,525),(-211,295),(-170,264),(69,317))
rua('Terra',9,(-416,418),(-360,418),(-262,418))
rua('Terra',8,(-188,-242),(-188,-152))
rua('Terra',10,(-251,-207),(-127,-208),(-38,-266),(64,-186),(127,-213),(180,-79))
rua('Terra',8,(-38,-266),(106,-155),(107,20),(20,54),(-40,58),(-165,203),(-184,230),(-170,264))
rua('Pedra',8,(107,20),(193,41))
for x,y,w,h in [(110,287,41,30),(352,197,29,18)]:
    rua('Pedra',9,(x-w,y-h),(x+w,y-h),(x+w,y+h),(x-w,y+h),(x-w,y-h))
rua('Pedra',9,(381,215),(319,215))
rua('Pedra',8,(381,179),(324,179),(307,209))
rua('Pedra',9,(151,317),(205,247))
for i,(P,Q) in enumerate([((-231,-174),(-151,-174)),((141,-189),(226,-189)),((141,-85),(226,-85)),((143,-189),(143,-85)),((220,-189),(220,-85))]):
    rua('Terra',7,P,Q)
for a,b in [(0,1),(1,3),(1,5),(3,5),(2,5),(4,0),(4,2)]:
    path=nx.shortest_path(G,points[a],points[b],weight='weight')
    p=LineString([nodes[k] for k in path]).simplify(5)
    made=unary_union([LineString(v) for _,_,v in roads])
    print('Rota',a,b,round(p.length),'m, distância média:',round(sum(made.distance(p.interpolate(j/24,normalized=True)) for j in range(25))/25,2),'m')
    for n,m in zip(path,path[1:]):
        name=G[n][m]['name']
        if name and dist(nodes[n],nodes[m])>60:labels.append([name,*mul(add(nodes[n],nodes[m]),.5)])
# Casas acessíveis, lojas e sobrados
for j,c in enumerate(['e99546','7ac5af','c8544b','84a4c9','f8cd64','ede6d6','65b3d9','c7d277']):
    t=j%2;store=j in (2,5,6);openj=j%3!=1
    model('Casa'+str(j));w=8;d=9
    h=3.38+t*3.14
    if openj:
        hall(0,0,w,d,.125,h,c)
        front(0,4.48,.13,w,h,[-1.54],c,1.51 if store else .86,2.33)
        box(0,-4.12,1.62,4,.36,3,wood)
        solid(2.41,.3,.604,2.47,.86,1.1,oak)
        if t:box(0,0,3.34,8,9,.18,iv)
    else:
        solid(0,0,h/2,w,d,h,c)
        box(-1.6,4.56,1.36,1.66,.18,2.62,wood)
    if j%2:
        box(0,4.73,h+.31,8.35,.4,.94,c)
        box(0,4.82,h+.88,8.56,.51,.24,W)
        solid(0,0,h,8.33,9.11,.26,'Cimento')
    else:roof(0,0,h+.06,8.67,9.84,1.2)
    if store:
        box(0,5.1,3.08,7.5,1.38,.168,red)
        for k in range(10):box(k*.74-3.4,5.12,3.086,.35,1.4,.19,W)
    box(0,4.72,3.36,8.47,.39,.21,iv)
    for k in [-1,1]:
        box(3.84*k,4.68,h/2,.26,.31,h,W)
        for u in [-2.16,1.46]:
            box(k*4.16,u,1.67,.074,1.92,1.43,glass)
            box(k*4.2,u,.9,.179,2.06,.16,iv)
    for x,z in [(1.91,1.72)]+([(-2.1,4.98),(2.1,4.98)] if t else []):
        box(x,4.69,z,2.03,.13,1.69,iv);box(x,4.77,z,1.85,.04,1.51,glass)
        box(x,4.799,z,.09,.05,1.51,iv)
        box(x,4.83,z-.86,2.16,.26,.157,W)
        if z>4:rail(x,5.13,z-.91,2,.73)
    if j%3:
        pole(-1.72,-1.71,h+.72,.94,1.03,blue,12,.92);pole(-1.72,-1.71,h+1.66,.12,1.06,'134676',12)
        box(-1.72,-1.71,h+.32,2.24,2.24,.83,iv)
fills=[rect(-18,-35,18,35),rect(-27,-28,9,24),rect(-18,-17,18,13),rect(-19,-31,19,10),rect(-133,-146,133,188),rect(-36,-25,36,25)]
from shapely.affinity import translate
occ=[translate(b,*q) for b,q in zip(fills,xy)]+[LineString(ps).buffer(w*.5) for mat,w,ps in roads]
def livre(x,y,w,h):
    b=rect(x-w*.5,y-h*.5,x+w*.5,y+h*.5)
    if any(b.intersects(o) for o in occ):return False
    occ.append(b);return True
for group,positions in enumerate([
 [(sg*27,y,90*sg) for y in range(-44,45,11) for sg in (-1,1)]+[(x,y,0 if y<0 else 180) for x in range(-43,49,10) for y in (-72,59)],
 [(x,y,0 if y<0 else 180) for x in range(-38,49,10) for y in (-43,30)]+[(sg*46,y,90*sg) for y in range(-29,10,10) for sg in (-1,1)],
 [(x,30,180) for x in range(-65,70,10)]+[(sg*x,5,0) for x in range(27,73,10) for sg in (-1,1)],
 [(x,y,0 if y<0 else 180) for x in range(-45,46,10) for y in (-38,22)]+[(sg*41,y,90*sg) for y in range(-25,6,10) for sg in (-1,1)],
 [(x,y,0 if y==207 else 180) for x in range(-56,57,10) for y in (207,233)]+[(x,265,180) for x in range(-55,56,10)],
 [(x,y,0 if y<0 else 180) for x in range(-35,41,9) for y in (42,-42)]+[(sg*53,y,90*sg) for y in range(-22,23,11) for sg in (-1,1)]
]):
    X,Y=xy[group];count=0
    for x,y,a in positions:
        if count>=23 or not livre(X+x,Y+y,9 if a%180==0 else 10.6,10.6 if a%180==0 else 9):continue
        j=(count+group*3)%8
        instance('Casa'+str(j),x,y,0,a,1,560);count+=1
        if j%3!=1:
            u,v=rot(-1,1.7,a);drop(x+u,y+v,.18,1 if group in (2,3) and count%3==1 else 0)
            instance('CaixaAberta',x+u+.83,y+v,.15,a,1,97)
        if count%3==1:
            u,v=rot(0,7.43,a);instance('Carro',x+u,y+v,.04,a+90,1,211)
    print('Bairro',group,count,'casas')
    assert 10<=count<=25
    for j in range(7):
        ang=j*tau/7;r=40 if group!=4 else 44
        x,y=cos(ang)*r,sin(ang)*r+(224 if group==4 else 0)
        if livre(X+x,Y+y,3,3):instance('Juazeiro',x,y,0,j*102,1.15,285)
group=-1
model('CaixaAberta')
box(0,0,.189,.81,.56,.36,'ca8534');box(0,-.29,.51,.823,.088,.46,gold)
for i in [-1,1]:box(i*.28,0,.19,.071,.58,.38,D)
model('Piso');instance('Piso',0,0)
block(0,0,-1,1500,1500,2)
def shade(x,y):
    n=.42*sin(x*.031+y*.017)+.23*sin(y*.071)+.13*cos(x*.065-y*.032)
    return tone(rand.choice(['ac995e','b99e61','95955b','b68952','b19054']) if n<.3 else '8e9a51',1+n*.125)
for j in range(61):
    y=j*25-750;line=[]
    for i in range(61):
        x=i*25-750;line.append((x+(uni(-6,6) if i not in (0,60) else 0),y+(uni(-6,6) if j not in (0,60) else 0),-.001))
        if i and j:poly([prev[i-1],line[-2],line[-1],prev[i]],'@Bioma:'+shade(x,y))
    prev=line
for j in range(4):
    x,y=rot(750,0,j*90);block(x,y,75,1,1500,150,j*90)
model('Serras');instance('Serras',0,0)
for k in range(4):
    prev=[]
    for j in range(9):
        line=[]
        for i in range(65):
            t=i/64;d=750+j*97
            x,y=rot((t-.5)*2*d,d,k*90)
            z=-.02 if j==0 else (1-cos(j*.55))*(76+sin(t*26+k)*24+sin(t*49)*13+uni(-12,12))
            line.append((x,y,z))
            if j and i:poly([prev[i-1],line[-2],line[-1],prev[i]],'@Bioma:'+tone('657951',uni(.68,1.31)))
        prev=line
for x,y,w,d,h in [(-378,332,92,35,24),(-433,319,75,44,34),(-576,201,106,97,49),(514,-280,96,119,47),(640,362,105,81,38),(44,-640,112,69,36)]:
    for j in range(5):
        X=x;Y=y;r=.94 if j==0 else .45
        if j>0:continue
        ball(X,Y,-.07,w*r,d*r,h*r,'@Bioma:'+tone('728551',uni(.78,1.17)),13,9)
        for m in range(-5,6):
            for n in range(-5,6):
                a=m/5.5;b=n/5.5
                if a*a+b*b<.98 and j==0:
                    Z=h*r*sqrt(1-a*a-b*b);block(X+w*r*a,Y+d*r*b,Z/2,w*r/5.3,d*r/5.3,Z)
    occ.append(rect(x-w,y-d,x+w,y+d))
tree=STRtree(occ)
def clear(x,y,r):return not len(tree.query(rect(x-r,y-r,x+r,y+r),predicate='intersects'))
for j in range(3200):
    x=uni(-724,724);y=uni(-724,724)
    if not clear(x,y,1):continue
    k=rand.choices(['Umbu','Algaroba','Juazeiro','Moita','Mandacaru','XiqueXique','Palma','Rocha'],[9,7,10,22,14,8,4,21])[0]
    instance(k,x,y,-.05,uni(0,360),uni(.58,1.74),195 if k in ('Moita','Mandacaru','XiqueXique') else 382)
    if j%56==0:drop(x+2.5,y,0,-1)
    for i in range(2):
        instance('Capim',x+uni(-3,3),y+uni(-3,3),.01,uni(0,360),uni(.67,1.36),92)
for j in range(510):
    x=uni(-675,675);y=uni(-675,675);a=uni(0,360)
    if not clear(x,y,4):continue
    if j%4:
        instance(rand.choice(['Muro','Muro','Carro','Moto']),x,y,.02,a,1,217)
    else:
        for k in range(-2,3):
            u,v=rot(k*10,0,a)
            if clear(x+u,y+v,5):instance('Cerca',x+u,y+v,0,a,1,163)
for a in range(0,360,60):instance('Palma',*rot(9,18,a),0,a,.84,240)

# Exportação das faces na escala métrica e rasterização ortográfica de cima, sem rótulos fixos
from PIL import Image, ImageDraw
size=2048
img=Image.new('RGB',(size,size),'#84955b');draw=ImageDraw.Draw(img)
def pr(x,y):return round((x+750)*size/1500),round((y+750)*size/1500)
def dot(x,y,r,c):
    a,b=pr(x,y);R=r*size/1500
    draw.ellipse((a-R,b-R,a+R,b+R),c)
def topview(k,X,Y,a):
    faces=[]
    for m,hex,l,*vs in models[k]['f']:
        mat=models[k]['m'][m];v=[vs[i:i+3] for i in (0,5,10)]
        w=[pr(X+dx,Y+dy) for dx,dy in [rot(i,j,a) for i,j,_ in v]]
        if len(set(w))<3:continue
        color={'Pedra':'#c4b899','Cimento':'#ded4b5','Telha':'#b85936','Asfalto':'#88847a','Terra':'#cf9f70'}.get(mat,'#'+('%06x'%hex))
        if k=='Piso':color='#'+tone('859254',.87+((hex%30)*.005))
        faces.append((sum(i[2] for i in v),w,color))
    for z,w,c in sorted(faces):draw.polygon(w,c)
topview('Piso',0,0,0);topview('Serras',0,0,0);topview('Morro',*xy[4],0)
for mat,w,ps in roads:draw.line([pr(x,y) for x,y in ps],{'Pedra':'#dfd2ae','Terra':'#d2a06c','Asfalto':'#616763'}[mat],round(w*size/1500),joint='curve')
for gr,k,x,y,z,a,s,t,h,d in instances:
    if gr>=0:x+=xy[gr][0];y+=xy[gr][1]
    if k in ('Umbu','Algaroba','Juazeiro','Moita','Palma','Rocha'):
        dot(x+1,y+2,3*s,'#535e3d');dot(x,y,2.73*s,'#476a3e' if k!='Rocha' else '#88785b')
    if k.startswith('Casa') or k in ['Igreja','Portal','Praca','Rodoviaria','Cruzeiro','Casarao','Onibus']:topview(k,x,y,a)
img.resize((1024,1024),Image.Resampling.LANCZOS).save(ROOT/'T_Carta.png')
with (ROOT/'Mundo.json').open('w',encoding='utf8') as f:
    json.dump(dict(centros=centros,models=models,instances=instances,signs=signs,loot=loot,roads=roads,labels=labels),f,ensure_ascii=False,separators=(',',':'),allow_nan=False)
print('E4 PASS',len(models),'modelos',sum(len(m['f']) for m in models.values()),'triângulos',len(instances),'instâncias',len(loot),'pontos de loot',sum(len(m['b']) for m in models.values()),'caixas')

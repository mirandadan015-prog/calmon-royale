from pathlib import Path
import sys,json
raiz=Path(__file__).resolve().parent
fase5=raiz.parent/'Etapa5'
__file__=str(fase5/'Cena.py')
sys.argv=['Cena.py','52']
exec(Path(__file__).read_text(encoding='utf8'))
out=raiz
def ler5(k):return json.loads((fase5/(k+'.json')).read_text(encoding='utf8'))
rand.seed(522023)

from shapely import Polygon,MultiPolygon
from shapely.geometry import Point,LineString
from shapely.ops import nearest_points,triangulate
f=raiz.parent
def coord(nd):return (float(nd.get('lon'))+40.5955)*109113-350,200-(float(nd.get('lat'))+11.429)*110574
def tags(osm):return {t.get('k'):t.get('v') for t in osm.findall('tag')}
nodes={};ways={};pois={}
for path in [f/'Realismo/dados/osm.xml',f/'Etapa52/osm_extensao.xml']:
    root=ET.parse(path)
    for no in root.findall('node'):
        nodes[no.get('id')]=coord(no)
        if tags(no):pois['n'+no.get('id')]=[nodes[no.get('id')],tags(no)]
    for way in root.findall('way'):
        ways[way.get('id')]=([nd.get('ref') for nd in way.findall('nd')],tags(way))
for id0,(refs,t) in ways.items():
    ps=[nodes[r] for r in refs if r in nodes]
    if ps:pois['w'+id0]=[tuple(sum(a)/len(a) for a in zip(*ps)),t]
from shapely import LineString,Point,Polygon,box as bbox,STRtree
ls=[LineString([nodes[r] for r in refs if r in nodes]) for _,(refs,t) in ways.items() if t.get('highway')]
tree=STRtree(ls)
def prox(p):return round(ls[tree.nearest(Point(p))].distance(Point(p)),1)
fase=522
planta86=ler5("Layout86")
centros=planta86['centros'];delta=planta86['delta'];lado=planta86['lado'];loot=planta86['loot'];group=-1
exec((out/'Pecas.py').read_text(encoding='utf8'))
def local(p):return (p[0]+440,p[1]+350)
def world(row):
    g,k,x,y=row[:4]
    return (x-440,y-350) if g<0 else (x+centros[g][1]-350,y+200-centros[g][2])
def inst(k,x,y,ang=0,s=1,d=230,z=0):instance(k,x+440,y+350,z,ang,s,d)
def placa(texto,x,y,z,tam,a=0):letter(texto,x+440,y+350,z,tam,W,a)
def offset(p,x,y,ang):return add(p,rot(x,y,ang))
def lote(p,w,h,ang):return Polygon([offset(p,i*w/2,j*h/2,ang) for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]])
def agua_osm(k):
    return Polygon([nodes[r] for r in ways[str(k)][0]]).buffer(0).intersection(bbox(-998,-998,998,998)).simplify(.75)
lagos=[agua_osm(k) for k in (916048091,916048092)]
extras=[];ensaios=[];terrenos=[];bordas=[];pontos=[]
def extra(k,nome,x,y,ang,larg,prof,localnome=None,frente=0,h=0):
    inst(k,x,y,ang,d=690)
    extras.append([nome,x,y]);pontos.append((k,x,y,ang))
    terrenos.append(lote((x,y),larg,prof,ang))
    if localnome:placa(localnome,*offset((x,y),0,frente,ang),h,.52,ang)
    for i in [-1,1]:drop(*offset((x,y),i*larg*.24,prof*.45,ang),.17,int(k in ('Escola','Galpao','Feira','Posto')))
extra('Escola','Colégio Ação',-420,-167,27,37,33,'COLÉGIO AÇÃO',5.42,4.14)
extra('Campo','Campo de terra',-587,445,18,57,85)
extra('Posto','Posto Falcão',-222,-420,0,19,15,'POSTO FALCÃO',5.15,5.24)
extra('Feira','Feira Livre',-375,172,10,32,25)
extra('Quadra','Quadra',-491,-29,0,18,28)
extra('Templo','Igreja Evangélica',-284,417,0,15,18,'IGREJA EVANGÉLICA',6.91,4.46)
extra('Saude','Posto de Saúde',-680,128,15,18,17,'POSTO DE SAÚDE',4.46,3.61)
extra('Oficina','Oficina',185,-55,10,19,17,'OFICINA',5.52,4.44)
extra('Torre',"Caixa-d’água",172,-783,0,13,13)
extra('Olaria','Olaria',352,-170,-12,18,19)
extra('Galpao','Galpão',815,780,-8,30,22,'ARMAZÉM',7.57,5.65)
extras.append(['Cemitério',-897,423])
cem=agua_osm(407247793);terrenos.append(cem)
for x in range(-974,-819,6):
    for y in range(350,494,8):
        if cem.contains(Point(x,y)) and prox((x,y))>6 and abs(y-419)>5:inst('Jazigo',x,y,15,uni(.89,1.06),160)
for j in range(0,int(cem.length),6):
    p,q=cem.exterior.interpolate(j),cem.exterior.interpolate(j+6)
    if prox((p.x,p.y))>7 and j%54>6:inst('Muro',(p.x+q.x)*.5,(p.y+q.y)*.5,degrees(atan2(q.y-p.y,q.x-p.x)),(1,1,.79),260)
# Os cinco pontos de descida ficam em áreas transitáveis.
ensaios=[[495,381],[683,114],list(map(rnd,offset((-420,-167),0,13,27))),[-587,445],[815,791]]
terrenos.extend(lagos)
protegidos=[Point(t[1]-350,200-t[2]).buffer(r) for t,r in zip(centros,[30,41,39,43,145,41,38])]
sitios=[(495,370),(738,-148),(-720,-291),(446,-324),(865,-848),(320,790),(-90,-840),(-880,-641),(800,500),(-305,868),(92,196),(403,-675),(-845,-96),(674,838),(771,-553),(-840,892),(116,-462),(492,89),(181,397),(-945,-400),(875,26),(80,-186),(611,-918),(943,338)]
def livre80(p,distancia):
    return prox(p)>distancia and all(g.distance(Point(p))>distancia for g in terrenos+protegidos)
sitios=[p for p in sitios if livre80(p,32)]
for x,y in sitios:
    terrenos.append(lote((x,y),54,50,0))
    inst('Sitio',x,y,d=450);inst('Vento',x-9,y-2,d=620)
    inst('Cisterna',x+9,y+1,d=280);inst('Poco',x-7,y+7)
    inst('Abrigo',x+15,y-10);inst('Abrigo',x-16,y-14,90,.76)
    inst('Carroca',x-11,y+10,42);inst('Fardo',x+9,y+9,22)
    for j in (-4,-3,-2,-1,1,2,3,4):
        inst('Arame',x+5*j,y+18)
        inst('Cercado',x+5*j,y-22)
    for j in range(8):
        for s in (-1,1):inst('Arame',x+22.5*s,y-19.5+5*j,90)
    for j in range(3):
        for r in (0,1):inst('Cercado',x+7.5+j*5,y-6-r*10)
    for j in range(2):inst('Cercado',x+5,y-8.5-j*5,90)
    inst('Porteira',x,y+18)
    inst('Umbu',x-18,y+3,uni(0,360),1.3,390)
    inst('Juazeiro',x+16,y+7,uni(0,360),1.2,390)
    for u,v in [(-3,5),(9,7)]:drop(x+u,y+v,.09)
    for i in range(31):inst('Capim',x+uni(-21,21),y+uni(7,17),uni(0,360),uni(.66,1.15),86)
assert (495,370) in sitios
extras.extend([['Sítio',495,370],['Roça',685,105],['Açude',55,804],['Sítio da Serra',-720,-291]])
rocas=[(685,105),(461,290),(741,-212),(482,-442),(775,410),(-810,-330),(392,644),(380,912),(865,-778),(698,-630),(277,-735),(515,-810),(-825,-540),(942,-312),(239,-58),(-111,-928),(655,700),(340,-502),(877,118),(559,-152),(-893,-218),(556,566),(831,-88),(109,484)]
rocas+=[(x+60,y) for x,y in sitios if x<910]
rocas=[p for p in rocas if livre80(p,29)]
assert (685,105) in rocas
for j,(x,y) in enumerate(rocas):
    k=['Milho','Mandioca','Palmal'][j%3]
    terrenos.append(lote((x,y),48,32,0))
    for m in range(-7,8):
        if m in [0,4]:continue
        for i in range(-5,6):
            if i==1:continue
            inst(k,x+4.14*i,y+1.85*m,0,uni(.86,1.1),152,.025)
    inst('Fardo',x-9,y+8,14);inst('Carroca',x+8,y+11,-35)
    drop(x-7,y+8,.11,-1)
    for i in [-1,1]:inst('Mandacaru',x+22*i,y-14,0,1,150)
# Rede viária real recortada sem descartar as vias sem nome.
limite=bbox(-999.8,-999.8,999.8,999.8)
vias=[];ids=set();contagem=0
for chave,(refs,tags0) in sorted(ways.items()):
    tipo=tags0.get('highway')
    if not tipo:continue
    seg=LineString([nodes[r] for r in refs if r in nodes]).intersection(limite)
    if seg.is_empty or seg.length<.05:continue
    ids.add(chave)
    for l in getattr(seg,'geoms',[seg]):
        if l.length<.05:continue
        principal=tipo in ['primary','secondary','tertiary','tertiary_link']
        terra=tipo in ['path','track'] or tags0.get('surface') in ['dirt','unpaved','ground','sand']
        w=3.4 if terra else 10.4 if principal else 5.4 if tipo=='service' else 6.7
        vias.append(('Terra' if terra else 'Asfalto' if principal else 'Pedra',w,l.simplify(.38),tags0.get('name','')))
n_osm=len(vias)
vias_reais=unary_union([l for _,_,l,_ in vias])
# Ligações de porteira até a via ou ramal mais próximo.
rede=vias_reais
def ramal(ps,w=4.3):
    global rede
    l=LineString(ps).intersection(limite)
    if l.length<.3 or l.geom_type!='LineString':return
    vias.append(('Terra',w,l,''));rede=unary_union([rede,l])
for p in [(x,y+18) for x,y in sitios]+[(x+22,y) for x,y in rocas]+[(815,792),(645,779),(-628,-625),(352,-158),(185,-45),(-680,139),(172,-775)]:
    q=nearest_points(Point(p),rede)[1].coords[0]
    if dist(p,q)<5:continue
    # Procura um caminho curto desviando de edificações e de água.
    def custo(l):
        return l.length+sum(l.intersection(g).length*10 for g in terrenos+protegidos if g.distance(Point(p))>0 and l.intersects(g))
    op=[LineString([p,add(mul(add(p,q),.5),rot(r,0,deg)),q]) for r in [0,32,84] for deg in [0,90,180,270]]
    if (p[0],p[1]-18) in sitios:
        x,y=p
        contorno=[(x,y+10)]
        if q[1]<y+10:
            dx=31 if q[0]>x else -31
            contorno.extend([(x+dx,y+10),(x+dx,y-18)])
        ramal([p]+contorno+[q])
    else:ramal(list(min(op,key=custo).coords))
for mat,w,ps in base['roads']:
    pts0=[(x-440,y-350) for x,y in ps]
    if any(rede.distance(Point(p))>8 and max(map(abs,p))<998 for p in pts0):ramal(pts0,min(w,7.5))
# Constrói uma única malha para as faixas de circulação e uma para os açudes.
abrir('Vias')
faixas=[]
for j,(m,w,l,n) in enumerate(vias):
    faixa=l.buffer(w/2,cap_style='square',join_style='bevel',quad_segs=1).intersection(limite)
    faixas.append(faixa)
    altura={'Terra':.028,'Pedra':.047,'Asfalto':.069}[m]+.00011*(j%43)
    for t in triangulate(faixa):
        if not faixa.covers(t.representative_point()) or t.area<.0001:continue
        v=list(t.exterior.coords[:-1])
        poly([(*local(p),altura) for p in v[::-1]],m if m!='Terra' else '@#MI5_Cascalho:cdb28e')
slots('Vias')
abrir('Acude')
for area in lagos:
    for i,(m,g) in enumerate([('@#MI5_Cascalho:ac9975',area.buffer(4,quad_segs=2)),('@#MI5_Cascalho:97724f',area.buffer(2.7,quad_segs=2)),('@#MI5_Vidro:267583',area)]):
        for t in triangulate(g):
            if g.covers(t.representative_point()):
                poly([(*local(p),.045+i*.031) for p in list(t.exterior.coords[:-1])[::-1]],m)
    for j in range(0,int(area.length),6):
        v=area.exterior.interpolate(j)
        if max(abs(v.x),abs(v.y))<995:inst(rand.choice(['Moita','Capim','Rocha']),v.x,v.y,uni(0,360),uni(.5,1.2),155)
slots('Acude')
inst('Acude',-440,-350,d=0)
inst('Vento',33,799,d=560);inst('Poco',77,820);inst('Umbu',79,815,s=1.4,d=420)
# Proteção de lotes, corredores e vias.
estradas=STRtree(faixas)
fixos=STRtree(terrenos+protegidos)
vazios=STRtree(terrenos+[Point(*p).buffer(4.4) for p in ensaios])
def cruza(tree,g):return len(tree.query(g,predicate='intersects'))>0
ocupados=collections.defaultdict(list)
def celulas(g):
    x,y,X,Y=g.bounds
    for i in range(floor(x/24),floor(X/24)+1):
        for j in range(floor(y/24),floor(Y/24)+1):yield i,j
def ocupa(g):
    for c in celulas(g):ocupados[c].append(g)
def ocupado(g):return any(t.intersects(g) for c in celulas(g) for t in ocupados[c])
def encaixa(g):return limite.contains(g) and not cruza(fixos,g) and not cruza(estradas,g) and not ocupado(g)
for p in ensaios:ocupa(Point(p).buffer(4))
casas=[];legado=collections.Counter()
for row in planta86['instances']:
    g,k,x,y,z,ang,sx,sy,sz,alc=row
    p=world(row)
    if k.startswith('Casa') and k!='Casarao':
        shape=lote(p,8.65*sx,10.05*sy,ang)
        if cruza(estradas,shape) or cruza(vazios,shape):
            # Repõe a casa e seus itens na mesma quadra, sem bloquear a rua.
            for raio in [5,10,15,21,27,34,43,53]:
                achou=False
                for a0 in range(0,360,30):
                    du,dv=rot(raio,0,a0);q=add(p,(du,dv));g2=lote(q,8.65*sx,10.05*sy,ang)
                    if cruza(estradas,g2) or cruza(vazios,g2) or ocupado(g2) or not limite.contains(g2):continue
                    if any(dist(q,(t[1]-350,200-t[2]))<24 for t in centros):continue
                    if any(dist(q,world(b))<12 for b in planta86['instances'] if b[1].startswith('Casa') and b!=row):continue
                    for v in loot:
                        if v[0]==g and dist(v[1:3],(x,y) if g>=0 else p)<5.5:v[1]+=du;v[2]+=dv
                    row[2]+=du;row[3]+=dv;p=q;shape=g2;achou=True;legado['realocadas']+=1;break
                if achou:break
        ocupa(shape);casas.append((k,p,ang,sx,sy,sz))
    elif k in ('Piso','Vias','Serras','Morro','Praca','Cruzeiro','Igreja','Portal','Casarao','Rodoviaria','Redonda','Florada'):pass
    elif k in ['Umbu','Juazeiro','Algaroba','Rocha','Moita','Capim','Mandacaru','Cerca','Palma','XiqueXique','Muro','Carro','Moto']:
        if cruza(vazios,Point(p)) or (k not in ['Carro','Moto'] and cruza(estradas,Point(p))):
            if g<0 or k not in ['Carro','Moto']:continue
        if k in ['Umbu','Juazeiro','Algaroba']:
            row[5]=rnd(uni(0,360));row[6]=rnd(sx*uni(.68,1.22));row[7]=rnd(sy*uni(.77,1.16));row[8]=rnd(sz*uni(.71,1.38))
            if g==4 and rand.random()<.25:continue
        if k not in ['Moita','Capim','Cerca']:ocupa(Point(p).buffer(1.75))
    instances.append(row)
# Expande quarteirões por testada e orientação da rua. Os quarteirões da Etapa 4 continuam no mapa.
usados=set();novos_lotes=[];comercio=0
for j,(m,w,l,n) in sorted(enumerate(vias),key=lambda v:-v[1][1]):
    total=l.length
    if total<6:continue
    def junto(t,side,b):
        u=l.interpolate(min(total,max(0,t)));q=l.interpolate(min(total,t+2.4));r=l.interpolate(max(0,t-2.4))
        ang=degrees(atan2(q.y-r.y,q.x-r.x))
        return offset((u.x,u.y),0,side*b,ang),ang+(180 if side==1 else 0)
    if m!='Terra':
        for side in [-1,1]:
            for t0 in range(0,int(total),9):
                length=min(9,total-t0)
                if length<2:continue
                p,ang=junto(t0+length*.5,side,w/2+.87)
                if not cruza(fixos,Point(p)) and sum(faixas[z].intersects(Point(p)) for z in estradas.query(Point(p)))==0:
                    inst('Calcada',*p,ang,(length+.06,1,1),165)
            if total<13:continue
            for i in range(int(total/8.88)):
                u=5.1+i*8.88
                p,ang=junto(u,side,w/2+7.12);x,y=p
                if max(abs(x),abs(y))>985 or cruza(fixos,Point(p)):continue
                if (abs(x)>800 or y>624 or x>145 or y< -633) and rand.random()<.55:continue
                shape=lote(p,8.81,10.08,ang)
                if not encaixa(shape):continue
                ocupa(shape)
                k='Casa'+str(rand.randrange(8));h=rnd(uni(.93,1.075))
                inst(k,x,y,ang,(1,1,h),205)
                casas.append((k,p,ang,1,1,h));novos_lotes.append((p,ang))
                if m=='Asfalto' and i%2==0:
                    inst('Loja',*offset(p,0,5.15,ang),ang,d=119)
                    comercio+=1
                if (i+j)%9==0:inst('Carro',*junto(u,side,w/2-1.04)[0],ang+90,d=183)
                if (i+j)%7==0:inst('Palma',*offset(p,3.6,5.8,ang),ang,.55,172)
        if n and n not in usados and len(usados)<78:
            for t in [7,total-7,total*.45]:
                p,ang=junto(t,-1,w/2+.87)
                if cruza(fixos,Point(p)) or cruza(estradas,Point(p)):continue
                inst('Placa',*p,ang,d=112)
                nome=n.replace('Rua ','R. ').replace('Avenida ','Av. ').replace('Travessa ','Tv. ')
                placa(nome,*offset(p,0,.09,ang),2.51,min(.26,4.4/len(nome)),ang)
                usados.add(n);break
    # Uma fileira por via, vãos com quatro segmentos para a flecha do fio.
    ult=None
    for t in range(4,int(total),32 if m!='Terra' else 46):
        p,ang=junto(t,-1,w/2+1.25)
        if cruza(fixos,Point(p)) or cruza(estradas,Point(p)):ult=None;continue
        inst('Poste',*p,ang,d=210)
        if ult and dist(p,ult)>2:inst('Fios',*ult,degrees(atan2(p[1]-ult[1],p[0]-ult[0])),(dist(p,ult),1,1),135)
        ult=p
# Proxy de quadras por instâncias. A casca simplificada aparece na faixa de transição à distância.
for k in ('Baixo','Alto'):
    abrir('Hlod'+k)
    h=3.5 if k=='Baixo' else 6.3
    box(0,0,h*.5,7.98,8.96,h,'bfa277' if k=='Baixo' else 'aaa990')
    for s in [-1,1]:
        a0=(-4.24,4.7*s,h);b0=(4.24,4.7*s,h);u0=(-4.24,0,h+1.16);v0=(4.24,0,h+1.16)
        poly([a0,u0,v0,b0],'ae6042' if s==1 else 'c47153')
        poly([(4.24*s,-4.7,h),(4.24*s,0,h+1.16),(4.24*s,4.7,h)],'cc996d')
    for i in (-1,1):
        for z0 in ([1.9,4.85] if k=='Alto' else [1.92]):
            for x0 in [-2.32,2.32]:
                poly([(x0-.71,i*4.51,z0-.69),(x0+.71,i*4.51,z0-.69),(x0+.71,i*4.51,z0+.69),(x0-.71,i*4.51,z0+.69)],'486161')
        poly([(-.72,i*4.51,0),(.72,i*4.51,0),(.72,i*4.51,2.53),(-.72,i*4.51,2.53)],'573f30')
for k,p,a0,s,t,h in casas:
    alto=max(v[5] for v in models[k]['f'])>6.45
    inst('HlodAlto' if alto else 'HlodBaixo',*p,a0,(s,t,h),1280)
rand.shuffle(novos_lotes)
for p,ang in novos_lotes[:170]:drop(*offset(p,0,6.28,ang),.2,-1)

abrir('Plantio')
box(0,0,.007,46.3,29.3,.019,'@#MI5_Cascalho:826546')
for j in range(-7,8):
    if j in (0,4):continue
    for x,l in [(-10.37,24.76),(15.11,14.1)]:box(x,1.85*j,.029,l,.93,.015,'@#MI5_Grama:819643')
for x,y in rocas:inst('Plantio',x,y,d=775)
# Manchas irregulares e cobertura esparsa a partir de malha com ruído.
coberturas=['Rocha','Muro','Fardo','Carroca','Carro','Cisterna','Rocha','Rocha','Fardo']
for x in range(-980,985,31):
    for y in range(-980,985,31):
        p=x+uni(-4,4),y+uni(-4,4)
        if not encaixa(Point(p).buffer(3.3)):continue
        a0=uni(0,360);k=rand.choice(coberturas)
        if (x+980)%217==0 and (y+980)%155==0:k='Laje'
        inst(k,*p,a0,uni(.86,1.27),245 if k!='Laje' else 540)
        ocupa(Point(p).buffer(3))
for i in range(610):
    x,y=uni(-985,985),uni(-985,985)
    if cruza(fixos,Point(x,y)) or ocupado(Point(x,y)) or cruza(estradas,Point(x,y)):continue
    r=uni(9,31)
    for j in range(rand.randint(12,27)):
        p=offset((x,y),uni(-r,r),uni(-r*.55,r*.55),i*29)
        if max(map(abs,p))>993 or cruza(fixos,Point(p)) or ocupado(Point(p)) or cruza(estradas,Point(p)):continue
        k=rand.choice(['Umbu','Algaroba','Juazeiro','Mandacaru','XiqueXique','Macambira','Moita','Moita','Macambira','Rocha','Capim'])
        inst(k,*p,uni(0,360),(uni(.61,1.32),uni(.67,1.23),uni(.54,1.52)),260 if k in ('Umbu','Algaroba','Juazeiro') else 118)
for i in range(19400):
    x,y=uni(-995,995),uni(-995,995);p=Point(x,y)
    if not cruza(fixos,p) and not ocupado(p) and not cruza(estradas,p):inst('Capim',x,y,uni(0,360),uni(.64,1.41),86)
# Lotes compactados e validados antes de importar no editor.
assert all(max(abs(x),abs(y))<995 for x,y in ensaios)
assert len(novos_lotes)>500 and len(sitios)>=5 and len(rocas)>=8
print('vias, casas, lotes',len(ids),len(casas),len(novos_lotes))
assert len(ids)==sum(l.intersection(limite).length>=.05 for l in ls) and len(casas)==len(novos_lotes)+sum(row[1] in ['Casa'+str(i) for i in range(8)] for row in planta86['instances'])
assert len(instances)<95000 and all(len(r)==10 and min(r[6:9])>0 for r in instances)
assert all(len(r)==5 for r in loot)
(out/'ViasOSM.txt').write_text('\n'.join(sorted(ids))+'\n',encoding='utf8')
save(fase,[k for k in novas if k in ('Escola','Oficina','Galpao','Saude','Templo','Vias','Acude','Plantio','HlodBaixo','HlodAlto')])
layout=dict(centros=centros,delta=delta,lado=lado,instances=instances,loot=loot,extras=extras,ensaios=ensaios,signs=signs)
(out/f'Layout{fase}.json').write_text(json.dumps(layout,ensure_ascii=False,separators=(',',':'),allow_nan=False),encoding='utf8')
stats={'vias OSM':len(ids),'km OSM':round(sum(l.length for m,w,l,n in vias[:n_osm])/1000,2),'ramais':len(vias)-n_osm,'casas':len(casas),'novas':len(novos_lotes),'lojas':comercio,'placas de rua':len(usados),'sítios':len(sitios),'roças':len(rocas),'loot':len(loot),'instâncias':len(instances),'pontos menores':len(extras),**legado}
print(stats,flush=True)
(out/'Contagem.txt').write_text(json.dumps(stats,ensure_ascii=False,indent=2),encoding='utf8')
print(collections.Counter(r[1] for r in instances).most_common(16))
vias_novas=[(m,w,[local(p) for p in l.coords]) for m,w,l,n in vias]
models.update(ler5('F86'))
exec((out/'Carta.py').read_text(encoding='utf8'))

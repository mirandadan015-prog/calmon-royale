from pathlib import Path
exec(Path(__file__).with_name('Cidade.py').read_text(encoding='utf8'))
fase=int(sys.argv[1])
assert fase in (85,86)
centros=[list(a) for a in base['centros']]
centros.append(['Praça Redonda',-297,287,0,'Confirmada'])
delta=[0,0,0];lado=1500
instances=base['instances'];loot=base['loot']
osm=ET.parse(out.parent/'Realismo/dados/osm.xml').getroot()
nodes={n.get('id'):((float(n.get('lon'))+40.5955)*109113+90,550-(float(n.get('lat'))+11.429)*110574) for n in osm.findall('node')}
def pts(w):return [nodes[t.get('ref')] for t in w.findall('nd') if t.get('ref') in nodes]
def caminho(id):return pts(osm.find("way[@id='%s']"%id))
anel=caminho(407247759);parque=caminho(916029274)
centro=(-198.4,255.7);orig=(-207,263)
dx,dy=sub(centro,orig)
def arco(x,y,r,z,c,larg=.1,alt=.08,n=60):
    for i in range(n):
        a=i*360/n
        box(*add((x,y),rot(r,0,a)),z,larg,2*r*tan(pi/n)+.015,alt,c,a)
def flor(x,y,z,cor):
    pole(x,y,z,.31,.024,green,4)
    for a in [0,120,240]:
        u,v=rot(.071,0,a)
        ball(x+u,y+v,z+.33,.093,.093,.076,cor,4,2)
    pole(x,y,z+.357,.041,.05,gold,5)
def agave(x,y,z):
    for i in range(15):
        t=i*2.4;s=.74-i*.033
        a=(x,y,z);b=(x+cos(t)*s,y+sin(t)*s,z+.27+i*.043)
        u=(-sin(t)*.108,cos(t)*.108,0)
        q=add(mul(add(a,b),.5),(0,0,.187))
        for j in [-1,1]:
            mid=add(q,mul(u,j))
            for vs in ([a,mid,b],[b,mid,a]):poly(vs,'5b9383' if j==1 else '91b89e')
def jardim(x,y,a,s=1):
    def at(u,v):return add((x,y),rot(u*s,v*s,a))
    pole(x,y,.102,.215,3.53*s,green,40)
    box(*at(6,0),.22,6.7*s,3.46*s,.195,green,a)
    for i in range(5,36):
        v=a+9*i
        box(*add((x,y),rot(3.56*s,0,v)),.279,.215,.58*s,.318,iv,v)
    for j in [-1,1]:box(*at(6.2,j*1.74),.28,6.5*s,.19,.32,iv,a)
    box(*at(9.5,0),.28,.21,3.58*s,.32,iv,a)
    for u in [4,6.2,8.31]:agave(*at(u,uni(-.8,.6)),.32)
    for i in range(12):
        X,Y=at(uni(-1.7,1.7),uni(-2.12,-1.25))
        ball(X,Y,.45,.35,.29,.275,'498039',5,3)
        flor(X,Y,.455,rand.choice(['eb351c','c61927','ff6a1b']))
def quiosque(x,y,r,grande=False):
    h=3.3 if grande else 2.78
    pole(x,y,.115,.16,r*.86,blue if grande else iv,8)
    block(x,y,.14,1.34*r,1.34*r,.24)
    for i in range(8):
        a=i*45
        p=add((x,y),rot(r*.79,0,a+22.5))
        pole(*p,.225,h,.125,wood);block(*p,1.58,.21,.21,2.85)
        A=(*add((x,y),rot(r,0,a)),h+.18)
        B=(*add((x,y),rot(r,0,a+45)),h+.18)
        P=(x,y,h+.18+r*.43)
        poly([A,P,B],'@#MI5_Madeira:e5bf7b');poly([B,P,A],wood)
        tube(A,B,.082,wood)
        for k in range(10):
            U=add(A,mul(sub(B,A),k/10))
            tube(U,P,.044,'f5d190' if k%5==0 else 'd9a95e',5,.023)
    pole(x,y,h+r*.43+.1,.375,.152,oak)
    if grande:
        solid(x,y+2.54,1.18,5.35,.21,1.88,'1685cd')
        for i in [-1,1]:
            for j in [0,1]:
                ball(x+i*(.54 if j else .78),y+2.667,1.08+(.46 if not j else -.17),.61 if j else .83,.064,.48,'242138')
                ball(x+i*(.54 if j else .78),y+2.736,1.08+(.46 if not j else -.17),.485 if j else .68,.061,.365,'ff9628' if j else 'de3149')
                for k in range(3):ball(x+i*(.37+.29*k),y+2.794,.82+j*.63,.082,.03,.084,gold)
            tube((x,y+2.82,1.67),(x+i*.23,y+2.81,1.99),.028,D)
        ball(x,y+2.824,1.27,.133,.084,.49,D)
model('Redonda')
pole(0,0,.02,.114,24,'Cimento',88)
for i in range(2,24,2):arco(0,0,i,.136,'a59782',.041,.007,72)
for i in range(36):box(*rot(13,0,10*i),.138,21.9,.039,.006,'a59782',10*i)
for a,b in zip(parque,parque[1:]):
    X,Y=sub(mul(add(a,b),.5),centro)
    A=degrees(atan2(b[1]-a[1],b[0]-a[0]))
    box(X,Y,.107,dist(a,b)+.08,.33,.22,W,A)
    box(X,Y,.053,dist(a,b)+.17,2.1,.081,'c5a662',A)
for a in range(0,360,60):
    X,Y=rot(21.63,0,a)
    pole(X,Y,.134,.025,.738,steel,18)
    for j in [-1,0,1]:box(X,Y+j*.265,.161,1.14,.03,.016,D)
    X,Y=rot(23.3,0,a+10);pole(X,Y,.08,4.47,.093,steel)
    for j in [-1,1]:
        tube((X,Y,4.07),(X+j*.55,Y,4.52),.048,D)
        ball(X+j*.55,Y,4.64,.248,.248,.265,W)
    pole(X-.7,Y,.127,1.04,.32,'27705a');pole(X-.7,Y,1.16,.06,.35,D)
    box(X,Y,1.9,.85,.085,.51,'207b8b')
quiosque(0,0,4.27,True);quiosque(-6,5,3.03);quiosque(0,-8,3.09)
for x,y,a,s in [(-7,-14,154,1),(-16,6,-106,1),(7,15,-39,1),(15,-2,65,.86),(6,-18,13,.72)]:
    jardim(x,y,a,s)
for x,y in [(-6,15),(7,-13)]:
    pole(x,y,.13,.105,3.45,'60c2aa',36);arco(x,y,3.37,.28,'428f86',.185,.26,36)
arco(-6,15,4.69,.208,green,2.33,.21,40)
for i in [-1,1]:
    for j in [-1,1]:pole(7+i*.78,-13+j*.86,.12,2.9,.083,'bd5732')
solid(7,-13,1.43,1.91,2.02,.15,'3591a9')
cone(7,-13,3.01,2.34,2.3,.6,'42b598')
for i in range(6):box(8+i*.29,-13,1.39-i*.214,.32,.91,.16,'4591a4')
for j in [-1,1]:tube((6,-13+j*.43,1.61),(3.9,-13+j*.43,.37),.095,gold)
poly([(6,-13.44,1.48),(3.9,-13.44,.26),(3.9,-12.56,.26),(6,-12.56,1.48)],'ffba15')
for i in range(12):flor(-6+4.51*cos(i*.52),15+4.51*sin(i*.52),.42,'e32739')
# Casas voltadas para a via. Deixar as quatro bocas de rua livres.
group=6
instance('Redonda',dx,dy)
for j,a in enumerate([35,49,63,77,91,127,141,155,169,208,222,236,250,320,334]):
    x,y=rot(40,0,a)
    k=[4,1,5,3,7,6,5,0][j%8]
    instance('Casa'+str(k),x+dx,y+dy,0,a+90,1,560)
    drop(x+dx,y+dy,.13,0)
    h=8.2 if k%2 else 4.5
    if j%3==0:pole(x,y,h,1.01,.73,'176bbd',12,.86);pole(x,y,h+1,.13,.88,blue,12)
    if j%3==1:
        pole(x,y,h-1,1.37,.043,steel);ball(x,y,h+.45,.63,.53,.15,'d2d0cc')
    X,Y=rot(35.16,0,a)
    if j in [0,3,8,11,14]:box(*add((X,Y),rot(2,0,a+90)),1.24,2.94,.13,2.5,'c4b9ad',a+90)
for x,y,k,s in [(-7,-14,'Palma',.73),(-8,-13,'Palma',.64),(-16,6,'Palma',.81),(7,15,'Palma',.7),(6,-18,'Palma',.58),(15,-2,'Juazeiro',1.81),(-16,-5,'Umbu',1.11),(-3,18,'Palma',.65)]:
    instance(k,x+dx,y+dy,.19,uni(0,360),s,520)
for x,y in [(-6,5),(0,-8),(0,0),(-10,0),(12,9),(10,-7)]:drop(x+dx,y+dy,.31,1)
for j,a in enumerate([69,147,239,328]):
    X,Y=rot(31.13,0,a);instance('Carro',X+dx,Y+dy,0,a,1,325);block(X,Y,.68,1.86,3.9,1.3,a)
    if j==3:box(X,Y,1.53,1.92,4.45,1.44,W,a);box(X,Y,1.77,1.94,3.92,.59,glass,a)
    if j==0:box(X,Y,1.39,1.91,2.34,.81,red,a)
slots('Redonda')
# Floreiras repetidas utilizam uma única malha e um único material de flores.
model('Florada')
box(0,0,.21,3.29,.85,.42,'Cimento')
box(0,0,.44,3.17,.79,.07,green)
for i in range(25):
    x=uni(-1.46,1.46);y=uni(-.28,.28)
    ball(x,y,.56,.255,.219,.19,rand.choice(['3a822a','609237','38731e']),5,2)
    flor(x,y,uni(.37,.55),rand.choice(['fc3226','ffb013','ff7f12','d51b16']))
slots('Florada')
for group,ptsj in [(1,[(-16,5),(-10,5),(6,5)]),(2,[(-10,12.1),(-6,12.1),(6,12.1),(10,12.1)]),(5,[(-14,18),(13,17),(-13,-16),(13,-16)]),(6,[(dx-10,dy+10),(dx+7,dy+6)])]:
    for x,y in ptsj:instance('Florada',x,y,.03,0,1,108)
    if group!=6:
        for x,y,s in ([(-21,9,1.24),(10,7,1.38)] if group==1 else [(-15,10,1.28),(15,10,1.25)] if group==2 else [(-22,8,1.25),(20,8,1.33),(-19,-17,1.56),(15,-16,1.26)]):
            instance('Juazeiro',x,y,0,uni(0,360),s,480)
# Copa estratificada em arcos de folhas, sem miolo opaco.
fonte=(out/'Flora.py').read_text(encoding='utf8')
exec(fonte[fonte.index('def folha('):fonte.index("model('Palma')")].replace('range(6):','range(7):').replace('uni(.211,.36)','uni(.23,.39)').replace('uni(-.49,1.08)','uni(-.24,1.36)'))
for k,h,r in [('Juazeiro',6.23,3.18),('Umbu',5.74,3.38),('Algaroba',6.87,3.04)]:
    select(k)
    for i in range(46):
        a=2.39996*i;t=(i+.1)/46;d=r*sqrt(1-t*t)
        X,Y=d*cos(a),d*sin(a);z=h*(.58+.413*t)
        folha((X*.83,Y*.83,z-.77),(X,Y,z+.71),(-.86*sin(a),.86*cos(a),.24),rand.choice(['509223','7caa35','5c861f','527128']))
nomes=['Redonda','Vias','Florada','Juazeiro','Umbu','Algaroba']
group=-1
# Retira somente as instâncias procedurais na faixa reurbanizada, sem alterar o arquivo fonte.
instances[:]=[a for a in instances if a[0]!=-1 or a[1] in ('Piso','Vias','Serras') or dist(a[2:4],centro)>49]
vias_novas=[]
for mat,w,ps in base['roads']:
    recorte=LineString(ps).difference(Point(*centro).buffer(30))
    for linha in getattr(recorte,'geoms',[recorte]):
        if linha.length>2:vias_novas.append([mat,w,list(linha.coords)])
for n in [385256594,407247761,916029272,916029285]:
    ps=caminho(n)
    if n==385256594:ps=ps[-2:]
    elif n==407247761:ps=ps[:3]
    vias_novas.append(['Pedra',8,ps])
for w in osm.findall('way'):
    tags={t.get('k'):t.get('v') for t in w.findall('tag')}
    if tags.get('name')=='Rua Secunda Rosa Santos':vias_novas.append(['Terra',8,pts(w)[:4]])
vias_novas.append(['Pedra',9.19,anel])
if fase==86:exec((out/'Extensao.py').read_text(encoding='utf8'))
base['roads']=vias_novas
model('Vias')
for i,(mat,w,ps) in enumerate(vias_novas):
    for a,b in zip(ps,ps[1:]):
        if a[0]==b[0]==180 and min(a[1],b[1])==-275:continue
        x,y=mul(add(a,b),.5);ang=degrees(atan2(b[1]-a[1],b[0]-a[0]))
        box(x,y,.017+(i%65)*.00038,dist(a,b)+w*.36,w,.049,mat,ang)
for x,y,w,h in [(110,287,41,30),(352,197,29,18)]:box(x,y,.036,w,h,.049,'Pedra')
if fase==86:
    # Afastar fiação dos eixos das fachadas, preservando calçadas.
    fonte=(out/'Cidade.py').read_text(encoding='utf8')
    trecho=fonte[fonte.index('def ruas():'):fonte.index("if sys.argv[1]=='3':")]
    exec(trecho.replace('if l<29:continue', 'if l<29 or LineString([a,b]).distance(Point(1085,1111))<38 or LineString([a,b]).distance(Point(213,108))<38:continue'))
ruas()
save(fase,nomes)
for c in centros:c.extend([-90-delta[0],550+delta[1]])
layout=dict(centros=centros,loot=loot,instances=instances,lado=lado,delta=delta)
assert len(centros)==7 and len([a for a in instances if a[0]==6 and a[1].startswith('Casa')])==15
assert all(abs(a[1]-centros[0][5])<lado*.5-65 and abs(a[2]-centros[0][6])<lado*.5-65 for a in centros)
(out/f'Layout{fase}.json').write_text(json.dumps(layout,ensure_ascii=False,separators=(',',':')),encoding='utf8')
exec((out/'Atlas.py').read_text(encoding='utf8'))
print('E5 PASS',fase,len(loot),len(instances))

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
import copy
def dados(n):return json.loads((out.parent/'Etapa52'/('F'+str(n)+'.json')).read_text(encoding='utf8'))
legado=dados(521);novas=[]
def novo(k,orig=None):
    novas.append(k)
    if orig:models[k]=copy.deepcopy(orig);select(k)
    else:model(k)
def acabamento():
    for k in novas:slots(k)
    save(605,novas)
def anel(x,y,z,r,esp,c,n=20):
    for i in range(n):
        def a(j):return x+r*cos(j*tau/n),y+r*sin(j*tau/n),z
        tube(a(i),a(i+1),esp,c,5)
def cesta(s):
    y=s*12
    tube((0,y+s*.44,0),(0,y+s*.44,2.46),.088,steel,12)
    block(0,y+.44*s,1.23,.21,.21,2.46)
    for i in range(8):
        def a(j):return 0,y+s*(.44-.93*(1-cos(j*pi/16))),2.46+.92*sin(j*pi/16)
        tube(a(i),a(i+1),.084,steel,10)
    y-=s*.51
    box(0,y,3.48,1.84,.055,1.13,'e7e1c9')
    for d in [-1,1]:
        box(d*.89,y,3.48,.05,.105,1.16,D);box(0,y,3.48+.54*d,1.82,.105,.046,D)
        box(d*.298,y,3.34,.043,.101,.48,red);box(0,y,3.34+.23*d,.64,.101,.042,red)
    box(0,y-s*.095,3.12,.25,.23,.07,red)
    y-=s*.45
    anel(0,y,3.11,.24,.017,'dc5017',28)
    for j in range(12):
        for side in [-1,1]:
            t=j*tau/12
            tube((.238*cos(t),y+.238*sin(t),3.106),(.151*cos(t+.83*side),y+.151*sin(t+.83*side),2.67),.0062,W,4)
    anel(0,y,2.68,.15,.008,W,12)
novo('Quadra',legado['Quadra'])
M['f']=[v for v in M['f'] if v[5]<.2 or abs(v[3])>4];M['b']=[]
for s in [-1,1]:cesta(s)
novo('Parque')
for x in (-.91,.91):
    for y in [-1.,1.]:pole(x,y,.1,2.72,.086,'346e87',10);block(x,y,1.39,.16,.16,2.73)
for j in range(14):box(0,-1+j*.15,1.64,2.01,.142,.13,oak)
block(0,0,1.61,2,2.11,.14)
cone(0,0,2.98,2.56,2.53,.79,'267b88')
for s in (-1,1):
    for j in range(7):pole(-.87+j*.29,s,1.71,1.04,.029,gold,7)
    tube((-.99,s,2.73),(.99,s,2.73),.062,red,8)
    tube((.94,s*.49,1.73),(2.5,s*.49,.16),.06,steel)
for j in range(8):box(1+j*.21,0,1.615-j*.192,.22,.96,.135,'399493');block(1+j*.21,0,.8-j*.09,.21,.94,1.6-j*.18)
for i in range(20):
    def slide(j,y):
        t=j/20;return -.95-t*3,y,1.7-1.32*(.5-.5*cos(t*pi))
    poly([slide(i,-.47),slide(i+1,-.47),slide(i+1,.47),slide(i,.47)],'f1ac33')
    for side in [-.47,.47]:tube(slide(i,side),slide(i+1,side),.099,red,8)
    if i%4==0:
        x,y,z=slide(i+2,0);block(x,y,z*.5,.6,.98,z)
# Balanço e gangorra.
for x in [-6.4,-2.6]:
    for y in (3.14,5.48):tube((x,y,.18),(x,4.31,2.84),.078,'277487',9);block(x,y,.87,.17,.31,1.38)
tube((-6.6,4.31,2.84),(-2.38,4.31,2.84),.083,gold,10)
for x in [-5.36,-3.63]:
    solid(x,4.31,.79,.79,.51,.11,red)
    for s in [-.326,.326]:
        for j in range(17):
            z=.86+j*.115
            tube((x+s-.021,4.31,z),(x+s+.021,4.31,z+.13),.012,steel,4)
            tube((x+s+.021,4.31,z),(x+s-.021,4.31,z+.13),.012,D,4)
solid(2,4.49,.54,.68,.51,.8,'1c7483')
tube((-.26,4.49,.52),(4.26,4.49,1.25),.103,oak,9)
for x,z in [(0,.63),(4,1.29)]:
    box(x,4.49,z,.68,.46,.09,red)
    u=x+(.49 if x<1 else -.49);pole(u,4.49,z,.43,.039,steel)
    tube((u,4.21,z+.43),(u,4.76,z+.43),.038,D)
block(2,4.49,.9,4.3,.38,.21,0,9)
for name in ['Mandacaru','XiqueXique']:
    novo(name)
    alto=name=='Mandacaru'
    for j in range(4 if alto else 6):
        t=j*2.4;r=0 if j==0 else (.43 if alto else .37)
        x=r*cos(t);y=r*sin(t);z=0 if j==0 or not alto else 1.+j*.18
        h=(2.93 if j==0 else 1.63-j*.24) if alto else 1.24+sin(t)*.39
        b=(.161 if not j else .103) if alto else .082
        if r:tube((0,0,max(0,z-.3)),(x,y,z+.13),b,'447543',6)
        for k in range(6):
            a=k*tau/6;X=x+b*.58*cos(a);Y=y+b*.58*sin(a)
            pole(X,Y,z,h,b*.57,['638544','457445','57853b'][k%3],5,b*.49)
            if k%2==0:
                for d in [.19,.41,.68,.84]:
                    p=(X+b*.5*cos(a),Y+b*.5*sin(a),z+d*h)
                    poly([p,add(p,(.02,.008,.035)),add(p,(.058*cos(a),.058*sin(a),.05))],iv)
        ball(x,y,z+h,b,b,b*.78,'658740',8,3)
        if j%2:ball(x,y,z+h+b,.039,.051,.073,'bb452f',6,2)
    block(0,0,1.27 if alto else .61,.45 if alto else .75,.45 if alto else .74,2.54 if alto else 1.22)
for k,tam in [('Cerca',10),('Arame',5)]:
    novo(k)
    for x in [-tam/2,0,tam/2]:
        pole(x,0,0,1.52,.09,wood,8,.073)
        for z in [.37,.85,1.26]:pole(x,0,z,.048,.096,steel,6)
    for z in [.37,.85,1.26]:
        for j in range(4):
            x=tam*(j/4-.5)
            tube((x,0,z-.044*(j%2)),(x+tam*.25,0,z-.044*((j+1)%2)),.009,steel,4)
    block(0,0,.69,tam,.13,1.38)
novo('Banco')
for j in range(5):box(0,.128*j-.24,.52,1.98,.116,.067,oak)
for j in range(3):box(0,-.27,.68+.132*j,1.99,.07,.115,wood)
for x in (-.76,.76):
    for y in (-.24,.24):pole(x,y,0,.71,.041,D,8)
    tube((x,-.24,.71),(x,.24,.71),.035,D)
    pole(x,-.24,.68,.35,.038,D,7)
block(0,0,.44,1.95,.58,.87)
novo('Poste',legado['Poste'])
for s in [-1,1]:
    for j in range(4):pole(0,.63*s,7+j*.062,.042,.093,iv,6)
    tube((0,s*.52,7),(0,0,6.26),.041,steel)
for j in range(3):pole(0,0,1.2+j*.26,.07,.149,steel,8)
block(0,0,3.55,.23,.23,7.1)
novo('Placa',legado['Placa'])
for s in (-1,1):box(s*1.4,0,2.51,.03,.142,.46,iv)
for z in [1.3,1.85,2.1]:pole(0,0,z,.041,.085,D,8)
block(0,0,1.34,.14,.14,2.68)
novo('Lixeira')
pole(0,0,.06,.94,.296,'297665',14,.346)
for z in [.09,.19,.87,1]:pole(0,0,z,.053,.358,D,16)
for i in range(13):
    x,y=rot(.321,0,i*360/13);pole(x,y,.23,.64,.024,'4e9871')
pole(0,0,1.05,.18,.38,'226f5c',16,.214)
box(0,.298,.753,.336,.061,.172,D);block(0,0,.61,.59,.59,1.21)
novo('Bicicleta')
for x in [-.55,.55]:
    for j in range(20):
        a=j*tau/20;b=(j+1)*tau/20
        def pt(t):return (x+.332*cos(t),0,.36+.332*sin(t))
        tube(pt(a),pt(b),.023,D,6)
        if j%2==0:tube((x,0,.36),pt(a),.004,steel,3)
tri=[(-.55,0,.36),(-.12,0,.317),(-.21,0,.86),(-.55,0,.36)]
for a,b in zip(tri,tri[1:]):tube(a,b,.024,'126c82')
for a,b in [((-.21,0,.84),(.36,0,.78)),((-.12,0,.317),(.36,0,.78)),((.55,0,.36),(.289,0,1.04)),((.28,-.31,1.04),(.28,.31,1.04))]:tube(a,b,.022,'156084')
ball(-.21,0,.92,.153,.106,.056,D)
tube((-.12,-.18,.317),(-.12,.18,.317),.035,steel)
block(0,0,.55,1.63,.387,1.04)
for k in ['Torre','Cisterna']:
    novo(k,legado[k])
    if k=='Torre':
        for z in [12.3,12.74,14.56,16.53,17.13]:pole(0,0,z,.097,3.9+(z-12)*.121,'53646e',22)
        for t in [-.38,.38]:pole(t,2.42,0,13,.04,steel,6)
        for j in range(34):box(0,2.42,.3+j*.36,.8,.068,.04,steel)
        pole(0,0,17.33,.74,4.45,'729caa',24,.54)
    else:
        for j in range(13):pole(0,0,.14+j*.14,.037,2.38,'707f83',16)
        tube((2.33,0,1.7),(2.94,0,1.7),.08,steel)
        pole(2.94,0,.04,1.66,.079,steel)
novo('Feira',legado['Feira'])
for x in [-13,-5,5,13]:
    for y in [-9,0,9]:
        for j in range(9):box(x-1.764+j*.44,y,2.78,.435,1.64,.07,iv if j%2 else red)
        for s in [-1,1]:pole(x+1.83*s,y,1.15,1.64,.045,wood)
        for j in range(4):
            for a,b in [(-.21,.2),(.19,.11),(.01,-.15)]:ball(x-1.37+j*.92+a,y+b,1.49,.12,.106,.108,[red,lime,gold,green][j],5,2)
# Carrocerias originais da frota também nas vagas, em uma malha com rodas.
frota=json.loads((out/'F604.json').read_text(encoding='utf8'))
for k,orig in [('Carro','Compacto'),('Moto','Mototaxi')]:
    novo(k,frota[orig]);moto=k=='Moto'
    for i in range(2 if moto else 4):
        r=frota['RodaMoto' if moto else 'Roda']
        for row in r['f']:
            face=row.copy()
            mat=r['m'][row[0]]
            if mat not in M['m']:M['m'].append(mat)
            face[0]=M['m'].index(mat)
            for j in [3,8,13]:
                face[j]+= (.72 if not i else -.72) if moto else 1.31 if i<2 else -1.34
                face[j+1]+=0 if moto else .84 if i%2 else -.84
                face[j+2]-=.38
            M['f'].append(face)
    for v in M['f']:
        for j in (3,8,13):v[j],v[j+1],v[j+2]=-v[j+1],v[j],v[j+2]+.722
    for v in M['b']:v[0],v[1],v[2],v[6]=-v[1],v[0],v[2]+.722,v[6]+90
# Mesma família de cores nas malhas de distância.
for i,cor in enumerate(['e99546','55787a','c8544b','84a4c9','539180','ede6d6','65b3d9','ac8968']):
    novo('Bairro'+str(i))
    h=6.43 if i%2 else 3.42
    box(0,0,h*.5,8,9,h,cor)
    for s in [-1,1]:
        poly([(-4.3,4.84*s,h),(-4.3,0,h+1),(4.3,0,h+1),(4.3,4.84*s,h)],'be5937' if s==1 else 'd3734f')
        poly([(s*4,-4.5,h),(s*4,0,h+1),(s*4,4.5,h)],cor)
        for x in [-2.3,2.3]:
            for z in ([1.88,4.96] if i%2 else [1.89]):
                poly([(x-.72,4.53*s,z-.74),(x+.72,4.53*s,z-.74),(x+.72,4.53*s,z+.74),(x-.72,4.53*s,z+.74)],glass)
        poly([(-.67,s*4.54,0),(.67,s*4.54,0),(.67,s*4.54,2.63),(-.67,s*4.54,2.63)],wood)
    box(0,0,h+1,8.7,.18,.18,'ab4f31')
novo('Quintal')
solid(0,-1.4,.676,5.81,.17,1.34,'cbad88')
for x in [-2.44,2.44]:pole(x,.7,0,2,.046,wood)
box(0,.7,1.96,4.93,.023,.026,D)
for j in range(4):box(j*.73-1.43,.7,1.56,.66,.042,.81,[red,blue,iv,green][j])
pole(1.86,-.57,.05,1.37,.62,'326086',16,.71)
for z in [.32,.53,.74,1.12,1.39]:pole(1.86,-.57,z,.04,.73,'4988aa',16)
pole(1.86,-.57,1.44,.13,.739,'255058',16)
block(1.86,-.57,.69,1.22,1.22,1.38)
pole(-1.78,-.66,0,2.3,.141,wood)
for j in range(6):
    x,y=rot(.81,0,j*60);ball(x-1.78,y-.66,2.85+sin(j),1.01,.95,1.22,'@#MI5_Grama:'+rand.choice(['609452','739244']),7,4)
block(-1.78,-.66,1.1,.24,.24,2.2)
# Substitui a estrutura anterior do brinquedo sem remover os quiosques.
novo('Redonda',json.loads((out/'F603.json').read_text(encoding='utf8'))['Redonda'])
def brinquedo(v):
    x,y,z=[sum(v[j::5])/3 for j in (3,4,5)]
    return 3.64<x<10.32 and -14.29<y<-11.66 and z>.232
M['f']=[v for v in M['f'] if not brinquedo(v)]
M['b']=[v for v in M['b'] if not (abs(v[0]-7)<.2 and abs(v[1]+13)<.2)]
acabamento()

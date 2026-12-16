# Metros. Frente para +Y, norte -Y, Z para cima. Cada elemento sabe até que LOD é visível.
from pathlib import Path
from math import *
import random,json,sys,collections,xml.etree.ElementTree as ET
ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'Realismo'/'geo_lib'))
from shapely import LineString,Point,box as rect, STRtree
from shapely.ops import unary_union
rand=random.Random(26243)
uni=rand.uniform
def rnd(v):return round(v,4)
def rot(x,y,a):a=radians(a);return x*cos(a)-y*sin(a),x*sin(a)+y*cos(a)
def add(A,B):return tuple(x+y for x,y in zip(A,B))
def sub(A,B):return tuple(x-y for x,y in zip(A,B))
def mul(A,n):return tuple(x*n for x in A)
def norm(A):return mul(A,1./hypot(*A))
def cross(A,B):return A[1]*B[2]-A[2]*B[1],A[2]*B[0]-A[0]*B[2],A[0]*B[1]-A[1]*B[0]
def tone(c,g):
    return ''.join('%02x'%min(255,int(int(c[i:i+2],16)*g)) for i in (0,2,4))
W='f5f1e3';iv='ddcba3';D='293339';steel='869ba2';red='ae4233';wood='804325';oak='b66a38';gold='ebb444';blue='1d6eb5';green='39894a';lime='779737';glass='305563';wine='713723';earth='b26642'
models={}; instances=[];signs=[];loot=[];roads=[];labels=[];group=-1
def model(name):
    global M,L
    M=models[name]=dict(m=[],f=[],b=[])
    L=2
def instance(k,x,y,z=0,a=0,s=1,d=0):
    if type(s) in [int,float]:s=s,s,s
    instances.append([group,k,*map(rnd,(x,y,z,a,*s)),d])
def letter(text,x,y,z,size,color=D,angle=0):
    signs.append([group,text,x,y,z,size,color,angle])
def drop(x,y,z=0,tier=0):
    loot.append([group,x,y,z,tier])
def poly(v,c,uv=None,layer=None):
    mat='Tinta'
    if len(c)!=6 or c[0]=='@':
        if c.startswith('@'):mat,c=c[1:].split(':')
        else:mat=c;c='ffffff'
    if mat not in M['m']:M['m'].append(mat)
    idx=M['m'].index(mat)
    for j in range(2,len(v)):
        row=[idx,int(c,16),L if layer==None else layer]
        for i in [0,j-1,j]:
            x,y,z=v[i];u,w=uv[i] if uv else (x+y*.6,-z+y*.4)
            row.extend(map(rnd,(x,y,z,u,w)))
        M['f'].append(row)
def block(x,y,z,w,d,h,a=0,pitch=0):M['b'].append(list(map(rnd,[x,y,z,w,d,h,a,pitch])))
def box(x,y,z,w,d,h,c,a=0,b=False):
    U=rot(w*.5,0,a);V=rot(0,d*.5,a)
    ring=[(x+i*U[0]+j*V[0],y+i*U[1]+j*V[1]) for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]]
    top=[(*p,z+h*.5) for p in ring];bot=[(*p,z-h*.5) for p in ring]
    poly(top[::-1],c);poly(bot,c)
    for i in range(4):poly([top[i-1],top[i],bot[i],bot[i-1]],c)
    if b:block(x,y,z,w,d,h,a)
def solid(x,y,z,w,d,h,c,a=0):box(x,y,z,w,d,h,c,a,True)
def tube(A,B,r,c,n=7,r2=None):
    if r2==None:r2=r
    t=norm(sub(B,A))
    X=norm(cross(t,(0,0,1) if abs(t[2])<.99 else (0,1,0)));Y=cross(t,X)
    ring=[add(mul(X,cos(i*tau/n)),mul(Y,sin(i*tau/n))) for i in range(n)]
    top=[add(B,mul(k,r2)) for k in ring];bot=[add(A,mul(k,r)) for k in ring]
    poly(top[::-1],c);poly(bot,c)
    for i in range(n):poly([top[i-1],top[i],bot[i],bot[i-1]],c)
def pole(x,y,z,h,r,c,n=8,r2=None):tube((x,y,z),(x,y,z+h),r,c,n,r2)
def ball(x,y,z,w,d,h,c,n=8,steps=5):
    for j in range(steps+1):
        a=pi*((j+.05)/(steps+.1)-.5)
        top=[(x+w*cos(a)*cos(i*tau/n),y+d*cos(a)*sin(i*tau/n),z+h*sin(a)) for i in range(n)]
        if j:
            for i in range(n):poly([top[i-1],top[i],bot[i],bot[i-1]],c)
        bot=top
def cone(x,y,z,w,d,h,c,hip=0):
    A=(x-w/2,y-d/2,z);B=(x+w/2,y-d/2,z);C=(x+w/2,y+d/2,z);E=(x-w/2,y+d/2,z)
    U=(x-hip/2,y,z+h);V=(x+hip/2,y,z+h)
    poly([A,U,V,B] if hip else [A,U,B],c);poly([B,V,C],c);poly([C,V,U,E] if hip else [C,V,E],c);poly([E,U,A],c)
    for a,b in [(A,U),(B,V),(C,V),(E,U)]+([(U,V)] if hip else []):tube(a,b,.106,oak,5)
def roof(x,y,z,w,d,h):
    box(x,y,z-.09,w,d,.18,wood);cone(x,y,z,w,d,h,'Telha',max(0,w-d))
    block(x,y,z+.04,w,d,.28)
def photo(i,x,y,z,w,h,uv):
    a,b,c,d=uv
    poly([(x-w/2,y,z+h/2),(x+w/2,y,z+h/2),(x+w/2,y,z-h/2),(x-w/2,y,z-h/2)][::-1],'Frente'+str(i),[(u/1080,v/1440) for u,v in [(a,b),(c,b),(c,d),(a,d)]][::-1])
def arch(x,y,z,r,c,width=.11,n=15,fill=False):
    P=[(x+r*cos(k*pi/n),y,z+r*sin(k*pi/n)) for k in range(n+1)]
    for a,b in zip(P,P[1:]):tube(a,b,width,c,5)
    if fill:poly(P,fill)
def plus(x,y,z,h,c):
    box(x,y,z+h*.5,h*.083,h*.083,h,c);box(x,y,z+.69*h,h*.62,h*.09,h*.079,c)
def hall(x,y,w,d,z,h,c):
    solid(x,y,z-.085,w,d,.17,'Cimento')
    solid(x,y-d/2,z+h/2,w,.32,h,c)
    for a in (-1,1):solid(x+a*w/2,y,z+h/2,.32,d,h,c)
    solid(x,y,z+h,w,d,.16,c)
def front(x,y,z,w,h,doors,c,r=.95,t=2.4):
    start=x-w/2
    for X in doors:
        solid((start+X-r)*.5,y,z+h/2,X-r-start,.35,h,c)
        solid(X,y,z+t+(h-t)*.5,2*r,.35,h-t,c)
        arch(X,y+.22,z+t,r,c,.115,16,wood)
        for j in (-1,1):
            box(X+j*r,y+.19,z+t/2,.18,.17,t,wood)
            box(X+j*(r-.13),y-.51,z+t/2,.107,r,t,oak)
        start=X+r
    if start<x+w/2:solid((x+w/2+start)/2,y,z+h/2,x+w/2-start,.35,h,c)
def rail(x,y,z,length,h=1):
    tube((x-length/2,y,z+h),(x+length/2,y,z+h),.055,steel)
    for i in range(1+ceil(length/2)):
        pole(x-length/2+i*length/ceil(length/2),y,z,h,.041,steel)
def steps(x,y,z,w,n,step=.15,d=.36):
    for i in range(n):
        h=(n-i)*step
        solid(x,y+(i+.5)*d,z+h*.5,w,d+.01,h,'Cimento')
def flower(x,y,z=0):
    pole(x,y,z,.4,.3,red,9,.43)
    for k in range(9):
        a=tau*k/9
        tube((x,y,z+.33),(x+.53*cos(a),y+.53*sin(a),z+uni(.57,1.06)),.061,lime,4,.016)
def join(x,y,z,w,d,h,c,alpha=0):
    solid(x,y,z,w,d,h,c,alpha)

centros=[['Portal da Cidade',90,680,0,'Aproximada'],['Igreja Matriz',123,442,0,'OSM'],['Casarão do Arroz',-450,150,0,'A confirmar'],['Rodoviária',262,345,0,'OSM'],['Cruzeiro',-278,978,54,'Provável'],['Praça Lauro de Freitas',20,263,0,'OSM']]
xy=[(e+90,550-n) for _,e,n,_,_ in centros]
def begin(i,k):
    global group
    group=i;model(k);instance(k,0,0)
begin(0,'Portal')
for s in (-1,1):
    x=s*8.62
    solid(x,0,4.53,3.24,2.65,9,'b5a694')
    box(x,0,9.05,3.4,2.76,.17,iv)
    photo(0,x,1.34,4.54,3.22,8.9,(58,722,186,1104) if s<0 else (876,714,1041,1114))
    L=1
    for j in range(24):
        for i in [-1,1]:
            for k in [-1,1]:
                box(x+1.63*k,.63*i,j*.372+.22,.038,1.22,.344,rand.choice(['968773','c6b9a6','8c7965','b3a484']))
    L=2
    instance('Palma',x+s*.84,2.41,.02,0,.48,280)
    flower(x,2)
solid(0,0,6.67,14.1,1.14,1.67,'69b8eb')
photo(0,0,.586,6.67,13.99,1.62,(199,767,858,840))
for z in (5.86,7.49):box(0,0,z,14.23,1.35,.12,blue)
letter('BEM-VINDO A MIGUEL CALMON - BA',0,.635,6.68,.58,D)
letter('MIGUEL CALMON',0,-.61,6.7,.65,W,180)
letter('VISITE O PARQUE ESTADUAL',8.66,1.386,6.18,.153,W)
letter('DAS SETE PASSAGENS',8.66,1.39,5.96,.164,W)
for y in range(-132,136,33):
    instance('LuzCurva',-11.32,y,0,0,1,250)
for x,w,c in [(0,13.85,'Asfalto'),(0,.16,gold),(6.15,.19,W),(-6.15,.19,W),(-12.57,3.78,'296fbe'),(-13.48,1.84,'c2473b'),(-12.5,.135,W)]:
    box(x,0,.051+(0 if c=='Asfalto' else .009 if w>3 else .015 if w>1 else .021),w,290,.072,c)
for s in [-1,1]:
    for k in range(5):instance('Palma',s*17,k*16-32,0,uni(0,360),uni(.43,.84),310)
drop(10,4);drop(-10,-5)
begin(1,'Igreja')
# Nave longitudinal e ala baixa com quatro acessos laterais
hall(0,-13,12.6,26,.82,9.4,W)
front(0,0,.82,6.6,9.33,[0],wine,1.82,3.05)
for s in [-1,1]:
    x=4.84*s
    solid(x,-.72,6.74,3.4,4.12,13.41,W)
    cone(x,-.72,13.51,3.92,4.62,2.12,'Telha')
    solid(x,-.72,13.47,4.01,4.72,.23,wood)
    plus(x,-.72,15.5,1.27,D)
    for i in [-1,1]:
        box(x+i*1.49,1.38,7.2,.21,.24,11.8,iv)
        box(x+i*.65,1.37,10.36,.46,.13,2.67,glass)
        arch(x+i*.65,1.46,11.71,.23,W,.07,9,glass)
    for j in [1,8.46,12.75]:box(x,-.72,j,3.65,4.41,.2,iv)
    photo(1,x,1.404,4.6,2.64,6.8,(637,838,731,1034) if s<0 else (899,836,989,1031))
    for k in range(7):
        y=-4.3-3.22*k
        box(s*6.51,y,6.35,.14,.91,4.55,glass)
        box(s*6.53,y-1.19,5.26,.32,.36,9.41,iv)
        box(s*6.59,y,6.35,.14,.08,4.55,gold)
        for side in (-1,1):
            solid(s*3.09,y+side*.54,1.119,3.52,.43,.55,wood)
            box(s*3.09,y+side*.54+.2,1.58,3.55,.075,.61,oak)
photo(1,0,.202,8.4,6.22,3.49,(738,722,875,863))
poly([(-3.3,.23,10.11),(0,.23,11.91),(3.3,.23,10.11)],wine)
for s in [-1,1]:tube((0,.3,11.94),(3.6*s,.3,10.05),.19,iv)
for i in range(24):
    a=i*tau/24;b=(i+1)*tau/24
    def ring(t,r):return (r*cos(t),.291,7.85+r*sin(t))
    tube(ring(a,1.39),ring(b,1.39),.113,iv,6)
    if i%2==0:tube(ring(a,.41),ring(a,1.32),.044,oak,5)
    tube(ring(a,.41),ring(b,.41),.036,iv)
def rose(t):return (1.27*cos(t),.261,7.85+1.27*sin(t))
poly([rose(i*tau/32) for i in range(32)],'Frente1',[((805+37*cos(i*tau/32))/1080,(813-36*sin(i*tau/32))/1440) for i in range(32)])
roof(0,-13,10.38,13.04,26.93,1.77)
hall(-15.6,-5.35,18.9,10.6,.82,7.4,W)
front(-15.6,0,.82,18.9,7.42,[-22.7,-18,-13.3,-8.6],W,1.12,2.76)
roof(-15.6,-5.32,8.29,19.52,11.3,.96)
for x in [-22.7,-18,-13.3,-8.6]:
    box(x,.19,6.44,.62,.08,2.03,glass);arch(x,.26,7.46,.31,iv,.09,12,glass)
solid(-8.7,2,.39,33.1,4,.8,'Cimento')
steps(-8.7,4,0,33.1,5,.16,.41)
for x in [-24.5,-16.3,-6.9,-2.36,2.36,6.76]:
    for j in range(4):pole(x,4+j*.68,.79-j*.259,.95,.045,steel)
    tube((x,3.91,1.77),(x,6.2,.94),.059,steel)
for x in [-23,-19.8,-15.4,-11,-7.6,7.56,-4.97]:
    solid(x,7.65,.21,2.85,.83,.38,iv);box(x,7.65,.65,2.75,.84,.64,green)
    for j in range(6):ball(x+j*.42-1.03,7.64,.97,.38,.43,uni(.18,.4),lime,6,3)
plus(0,-25.54,3.4,3.8,wood)
for q in [(0,-8),(-12,-6),(0,-22),(-21,-7)]:drop(*q,.84)
box(-9,16,.049,38,19,.052,'Asfalto')
begin(2,'Casarao')
amber='edb63d';faded='d29939'
hall(0,-7,26,14,.32,5.61,amber)
front(0,0,.32,26,5.64,[-10.61,10.61],amber,1.31,2.96)
roof(0,-7,5.98,26.96,15.22,1.48)
poly([(-12.98,.22,5.79),(0,.22,9.08),(12.98,.22,5.79)],amber)
for s in [-1,1]:
    for z in (5.63,5.96):box(0,.31,z,26.4,.51,.134,W)
    tube((0,.35,9.09),(13.32*s,.35,5.91),.136,W)
    box(10.55*s,1.08,.16,5,2.76,.34,'Pedra')
    solid(s*8.4,1.11,2.67,.48,2.48,5.25,amber)
    solid(s*12.62,1.11,2.67,.48,2.48,5.25,amber)
    box(10.5*s,1.37,5.19,4.62,3.94,.41,iv)
    arch(10.5*s,2.41,3.1,2.08,W,.15,21)
    for xp in [8.44,12.58]:
        box(s*xp,2.41,1.66,.44,.33,3.37,W)
        box(s*xp,2.41,3.08,.65,.61,.28,iv)
        box(s*xp,2.65,2.42,.32,.29,.63,D)
        ball(s*xp,2.8,2.44,.119,.1,.235,gold)
    steps(10.53*s,2.45,0,4.6,2,.16)
    for j in range(4):solid(s*4,-3-2.5*j,1.056,3.55,.58,1.49,oak)
for i in range(-2,3):
    x=i*3.05
    box(x,.224,2.5,1.64,.16,2.83,glass)
    photo(2,x,.31,2.5,1.63,2.78,(501,1020,534,1116))
    for j in range(-4,5):box(x+j*.18,.36,2.51,.039,.056,2.78,D)
    for z in [1.09,2.45,3.94]:box(x,.36,z,1.87,.21,.116,iv if z!=2.45 else D)
    for s in [-1,1]:
        box(x+s*1.28,.253,2.96,.25,.29,5.75,W)
        box(x+s*1.28,.253,5.31,.5,.52,.42,iv)
box(0,.38,7.98,4.16,.48,2.64,amber)
photo(2,0,.64,8.03,3.94,2.45,(471,794,567,930))
box(0,.39,9.31,4.42,.58,.16,W)
box(0,.38,5.05,15.66,.18,.93,'f2c960')
letter('CASARÃO DO ARROZ   •   1928',0,.525,5.04,.63,wine)
for s in [-1,1]:
    solid(s*16,-1,1, .4,23,2,faded)
    solid(s*9.37,10,.39,13.31,.39,.78,faded)
    box(s*9.37,10,1.5,13.31,.53,.22,iv)
    for j in range(42):
        x=s*(2.88+j*.316)
        if j%8==0:solid(x,10,1,.58,.61,2,amber);box(x,10,2.04,.76,.74,.18,W)
        else:pole(x,10,.78,.641,.106,iv,6,.069)
    for j in range(9):box(2.73*s,10-.26*j,1.18,.1,.07,2.39,D)
    for z in [.35,1.95]:box(2.73*s,9,z,.12,2.28,.087,D)
    instance('Palma',14.24*s,5,0,30,1.3,340)
    drop(10*s,-8,.34,1)
box(0,11.43,.09,33.16,2.31,.18,'Pedra')
drop(0,-3,.34,1);drop(0,-11,.34,1)
begin(3,'Rodoviaria')
hall(0,-5,24,10,.15,3.59,W)
front(0,0,.15,24,3.6,[-7.3,0,7.3],W,1.53,2.42)
for x in (-10.4,-3.66,3.66,10.4):
    box(x,.189,.61,2.85,.09,1.04,blue)
    for j in [-1,1]:
        cx=x+.61*j
        tube((cx,.19,2.26),(cx,.318,2.26),.54,red,20)
        photo(3,cx,.322,2.26,1,1,(560,919,600,960))
        tube((cx,.325,2.26),(cx,.329,2.26),.38,glass,16)
        box(cx,.348,2.26,.069,.06,.84,red)
roof(0,-5,3.82,33.9,18.58,1.41)
solid(0,-5,.057,33,18,.153,'Cimento')
for s in (-1,1):
    x=s*12.19
    box(x,-5,.57,.063,10,.96,blue)
    for k in range(4):
        y=-1.6-k*2.3
        box(x,y,2.32,.06,1.64,1.1,glass)
        box(x+.036*s,y,2.32,.07,.11,1.18,W)
    for j in range(7):
        x=j*5.24-15.72;y=-5+8.13*s
        solid(x,y,1.84,.59,.64,3.68,D)
        photo(3,x,y+.34,1.9,.58,3.38,(751,893,779,1041))
        for k in range(5):box(x,y,.51+k*.681,.617,.65,.221,W)
        if j!=6:
            for k in range(9):
                h=.18+.72*abs(1-k/4)**2
                box(x+.53+.52*k,y,3.75-h*.5,.535,.61,h,W)
    for j in range(-1,2):solid(s*15.72,-5+j*4,1.84,.62,.64,3.67,iv)
    instance('Palma',19*s,4,0,0,1.03,310)
for j in range(-1,2):
    instance('Onibus',j*10,-22,.02,-23,1,365)
    solid(j*10+3.51,-17,.28,.51,6,.49,iv,-23)
    drop(j*8,-6,.17,1);drop(j*8,-12,.17,1)
letter('TERMINAL RODOVIÁRIO',0,3.63,3.35,.53,blue)
box(0,3.52,3.35,9.63,.15,.77,W)
instance('Moto',12,5.5,.12,27,1,156)
instance('Semaforo',19,11,0,0,1,246)
instance('Semaforo',-19,11,0,180,1,246)

begin(4,'Cruzeiro')
# Patamares de 15 m com degraus de 18 cm
def altura(t):
    t=min(180,max(0,t-8))
    return 54-min(54,int(t/15)*4.5+max(0,t%15-2.5)*.36)
for i in range(12):
    y=8+i*15;z=54-4.5*i
    solid(0,y+1.25,z-.18,7,2.5,.36,'Cimento')
    block(0,y+8.75,z-2.58,13.286,4.86,.65,90,-degrees(atan(.36)))
    for j in range(25):box(0,y+2.75+j*.5,z-.18*(j+1),4.66,.515,.365,W)
    for s in [-1,1]:
        solid(3.45*s,y+1.25,z+.56,.29,2.6,1.41,W)
        for j in range(5):
            solid(2.37*s,y+3.75+j*2.5,z-j*.9-.15,.26,2.56,1.39,W)
            pole(2.39*s,y+2.67+j*2.5,z-j*.9,.92,.16,iv)
        for j in [-1,1]:solid(2.74*s,y+1.22+j*1.12,z+.63,1.34,.21,1.29,W)
    solid(1.41*(-1)**i,y+1.21,z+.64,2.61,.35,1.32,W)
    if i%3==1:drop(-1.48*(-1)**i,y+1.3,z)
solid(0,0,53.73,21,17,.56,'Pedra')
solid(-4.5,.26,55.11,2.5,2.73,2.24,W)
plus(-4.5,.26,56.2,7.36,W)
solid(4,-2.3,56,5.26,7.3,4,'dfa28b')
roof(4,-2.3,58,5.78,7.94,1.14)
box(4,1.4,55.37,1.71,.13,2.65,wood)
arch(4,1.53,56.65,.85,W,.12,12,wood);plus(4,1.21,58.23,1.41,W)
for j in range(18):
    z=54+j*1.3
    for a in [-1,1]:
        pole(-.62+a*.56,-6.3,z,1.32,.062,steel,5)
        tube((-.62+a*.56,-6.3,z),(-.62-a*.56,-6.3,z+1.3),.034,steel,4)
        if j in (12,16):box(-.62+a*.74,-6.3,z,.27,.32,1.35,W)
pole(-.62,-6.71,54,26,.115,red)
drop(-5,4,54,2);drop(2,4,54,2)
def hill(x,y):
    t=hypot(x*1.42,y if y>0 else y*1.43)
    n=1.3*sin(x*.173+y*.21)+2.1*sin(x*.136-y*.092)
    return min(53.92,altura(t)-.41+min(1,abs(x)/19)*n) if t<188 else -.1
model('Morro')
instance('Morro',0,0)
def terrain(x,y,z):
    return '@Bioma:'+tone('83934f' if z>1 else 'a49962',uni(.77,1.11))
for x0,x1,u in [(-138,-2.39,26),(-2.39,2.39,1),(2.39,138,26)]:
    prev=[]
    for j in range(-28,39):
        y=j*5;line=[]
        for i in range(u+1):
            x=x0+(x1-x0)*i/u;z=hill(x,y);line.append((x,y,z))
            if i and prev and max(line[-2][2],z,prev[i][2],prev[i-1][2])>0:
                poly([prev[i-1],line[-2],line[-1],prev[i]],terrain(x,y,z))
                if not (x0==-2.39 and y>5):
                    cen=mul(add(add(line[-2],line[-1]),add(prev[i],prev[i-1])),.25)
                    v=norm(sub(line[-1],line[-2]));q=norm(sub(line[-1],prev[i]))
                    # Caixas inclinadas no eixo do declive radial
                    theta=atan2(cen[1]*(1 if cen[1]>0 else 2),2*cen[0])
                    block(cen[0],cen[1],cen[2]-.94,6.3,6.34,1.9,degrees(theta),-21 if z<53 else 0)
        prev=line
for j in range(920):
    x=uni(-121,121);y=uni(-126,187);z=hill(x,y)
    if z<.1 or abs(x)<6 or (abs(x)<12 and abs(y)<12):continue
    instance(rand.choice(['Umbu','Algaroba','Juazeiro','Moita','Moita']),x,y,z-.52,uni(0,360),uni(.72,1.44),395)
begin(5,'Praca')
box(0,0,.069,70,48,.102,'Cimento')
for i in range(4):
    a=i*90;X,Y=rot(0,23.81,a)
    box(X if not i%2 else X*1.46,Y,.17,70 if not i%2 else 48,.36,.28,green,a)
for x,y,S in [(-22,-11,.8),(-23,11,.74),(19,-11,.74),(0,-11,1.16)]:
    r=4.23*S
    pole(x,y,.12,.37,r,green,8)
    block(x,y,.26,1.67*r,1.67*r,.4)
    pole(x,y,3.64*S,.22,1.18*r,wood,8)
    pole(x,y,3.84*S,1.72*S,1.22*r,'9a512d',8,.29)
    pole(x,y,5.54*S,.56,.11,wood,6)
    for j in range(8):
        a=j*tau/8;u=x+.87*r*cos(a);v=y+.87*r*sin(a)
        pole(u,v,.31,3.52*S,.14,wood,7)
        tube((x,y,5.67*S),(x+1.24*r*cos(a),y+1.24*r*sin(a),3.79*S),.086,oak)
        if j%2==1:solid(x+.67*r*cos(a),y+.67*r*sin(a),.81,2.18*S,.61,.72,green,degrees(a)+90)
    drop(x,y,.54,0)
for x,y,w,d in [(-29,0,3,6),(-12,-14,2.86,6),(-12,10,2.16,6),(10,-11,2.34,7),(29,-11,2.59,9),(-1,-19,9,2),(29,12,2.58,6),(-24,-19,5,2.45),(-19,0,4,1.95)]:
    for j in range(24):
        a=j*tau/24;b=a+tau/24;F=lambda a,z:(x+w*cos(a),y+d*sin(a),z)
        poly([(x,y,.277),F(b,.277),F(a,.277)],'70a248')
        tube(F(a,.231),F(b,.231),.153,green,5)
    instance('Palma',x,y,.21,uni(0,360),uni(.76,1.36),323)
    for j in range(4):flower(x+uni(-w*.61,w*.61),y+uni(-d*.55,d*.55),.28)
for x in [-31,-16,0,16,31]:
    for y in [-21,21,-3]:
        pole(x,y,.04,3.9,.061,D)
        pole(x,y,.04,.67,.166,green)
        for j in [-1,1]:
            tube((x,y,3.21),(x+j*.46,y,3.49),.048,D)
            ball(x+j*.46,y,3.71,.23,.23,.237,W)
        ball(x,y,3.98,.27,.27,.27,W)
for x,y in [(-25,1),(24,14),(10,12),(-21,-19),(-9,-6),(32,3),(9,-2),(16,-18)]:
    instance('Banco',x,y,.12,0,1,142)
for x in (-19,19):
    for j in range(5):
        for s in [-1,1]:box(x+j*1.78-3.56,s*1.32,.92,.15,.15,2.47,wood)
    for j in range(18):box(x+j*.43-3.67,0,2.37,.152,3.02,.22,oak)
    for s in [-1,1]:box(x,s*1.19,2.21,7.9,.18,.2,wood)
    if x<0:
        for j in range(18):ball(x+uni(-3.67,3.67),uni(-1.35,1.35),2.71,1.02,.82,.73,rand.choice(['db3586','b82963','e657a7','5f943a']),6,4)
# Mapa-múndi e painéis de piso, projeção UV da foto do usuário
for j in range(48):
    t=j*tau/48;b=(j+1)*tau/48
    F=lambda a:(8.2*cos(a),7+8.2*sin(a),.137)
    U=lambda a:((571+152*cos(a))/1080,(994+104*sin(a))/1440)
    poly([(0,7,.137),F(b),F(t)],'Frente5',[(571/1080,994/1440),U(b),U(t)])
    tube(F(t),F(b),.105,green)
for i in range(10):
    x=i*6.5-29.25;u=106+93*i
    box(x,18,.13,5.87,4.74,.012,iv)
    poly([(x-2.76,15.9,.15),(x-2.76,20.1,.15),(x+2.76,20.1,.15),(x+2.76,15.9,.15)],'Frente5',[((u+a)/1080,b/1440) for a,b in [(-28,1162),(-28,1210),(28,1210),(28,1162)]])
box(19.5,9,.136,12.54,11.27,.024,blue)
for x in [16,19,22]:
    pole(x,7,.15,2.34,.143,red)
    tube((x,7,2.4),(x+2,10,.27),.23,gold)
box(19,7,2.37,6.31,1.36,.21,lime)
solid(23.43,13,.68,5.11,1.61,1.02,wood)
for i in [-1,1]:box(23.43,13+.7*i,1.22,5.34,.21,.28,red)
pole(23.43,13,1.06,3,.07,D)
poly([(23.43,13,4),(23.43,13,1.54),(25.65,13,1.54)],W)
drop(14,7,.17);drop(-28,2,.17)
group=-1
model('Palma')
pole(0,0,-.33,6.3,.24,'89694a',8,.131)
for j in range(12):
    a=j*tau/12;u,v=cos(a),sin(a);e=uni(.14,1.2);c=rand.choice([green,lime,'649133','4a8330'])
    for k in range(5):
        t=k*.25;d=t*2.87;w=.41*sin(t*pi)+.032;p=(u*d,v*d,5.77+5.26*t*(1-t)-e*t)
        v1=add(p,(w*v,-w*u,-w*.35));v2=add(p,(-w*v,w*u,-w*.35))
        if k:poly([prev[0],prev[1],v1,p],c);poly([prev[0],prev[2],v2,p],tone(c,.84))
        prev=(p,v1,v2)
block(0,0,2.71,.36,.36,5.5)
model('LuzCurva')
pole(0,0,0,8,.122,steel,8,.073)
for i in range(6):
    point=lambda k:(k*.32,0,8+sin(k*pi/12)*1.41)
    tube(point(i),point(i+1),.069,steel)
ball(2.12,0,9.38,.56,.21,.164,D)
model('Semaforo')
pole(0,0,0,5,.12,gold)
tube((0,0,4.84),(4.21,0,5.1),.097,gold)
box(4,0,4.54,.56,.36,1.64,D)
for i,c in enumerate([green,gold,red]):ball(4,.21,4.07+i*.47,.18,.11,.18,c)
model('Onibus')
solid(0,0,1.76,2.78,10.34,2.54,W)
box(0,0,.87,2.91,10.44,.78,blue)
box(0,0,2.17,2.89,10.48,1.31,glass)
for y in range(-5,6):box(0,y,2.17,2.94,.09,1.38,D)
for s in [-1,1]:
    box(0,5.26*s,1.06,2.91,.12,.35,red)
    for j in [-1,1]:
        ball(j,5.33*s,1.07,.31,.12,.16,W)
        tube((1.16*j,3.4*s,.586),(1.48*j,3.4*s,.586),.587,D,13)
        tube((1.466*j,3.4*s,.586),(1.49*j,3.4*s,.586),.31,steel,10)
model('Rocha')
ball(0,0,.68,1.12,1.24,1.02,'8c8472',7,4);block(0,0,.68,1.6,1.78,1.42)
model('Moita')
for i in range(4):ball(uni(-.7,.7),uni(-.7,.7),.56,uni(.47,.87),.66,uni(.48,.98),rand.choice([green,lime,'536638','687633']),6,3)
model('Cerca')
for i in [-5,0,5]:pole(i,0,0,1.47,.089,wood,5)
for i in range(3):box(0,0,.47+.39*i,10,.025,.025,steel)
model('Muro')
solid(0,0,.82,6,.28,1.64,'cdb080');box(0,0,1.68,6.06,.35,.16,iv)

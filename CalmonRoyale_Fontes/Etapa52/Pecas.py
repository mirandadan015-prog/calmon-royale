# Peças em metros, fachada voltada para +Y.
novas=[]
def abrir(k):
    novas.append(k);model(k)
def telhado(x,y,w,d,h,dz=1.1):
    cone(x,y,h,w+.8,d+.7,dz,'Telha',w*.88)
    tube((x-w*.45,y,h+dz),(x+w*.45,y,h+dz),.11,wine,6)
    box(x,y,h-.03,w+.7,d+.6,.15,wood)
def varanda(w,y,h):
    box(0,y,h,w,2.9,.18,'Telha')
    for i in range(ceil(w/3)+1):
        x=(i/ceil(w/3)-.5)*(w-.5)
        pole(x,y+1,0,h,.088,wood,6)
def predio(k,w,d,h,cor,faixa,marquise=False):
    abrir(k)
    solid(0,0,h/2,w,d,h,cor)
    telhado(0,0,w,d,h)
    y=d/2
    box(0,y,.39,w,.08,.78,faixa)
    box(0,y+.12,1.35,2.25,.22,2.7,D)
    for j in [-1,1]:
        box(j*.55,y+.24,1.3,1,.08,2.6,wood)
        for i in range(0 if k in ('Oficina','Galpao') else int((w-2)/6.3)):
            x=j*(2.42+3.12*i)
            box(x,y+.11,1.96,2.19,.17,1.7,iv)
            box(x,y+.22,1.96,1.97,.1,1.47,glass)
            for t in range(-2,3):box(x+t*.32,y+.28,1.96,.046,.05,1.47,steel)
    if marquise:varanda(w,y+1.3,h-.85)
    box(0,y+.18,h-.36,w+.1,.32,.77,faixa)
    box(0,y+.28,h+.07,w+.19,.45,.11,W)
predio('Escola',28,10,4.5,'e5dabb','136679',True)
for x in (-14,14):
    solid(x,-6,1.9,6,19,3.8,'deb985');telhado(x,-6,6,19,3.82)
    box(x,3.52,2,4.2,.22,1.5,glass)
for s in [-1,1]:
    solid(10*s,11,.53,14,.25,1.06,'216384')
    for j in range(18):box(s*(3.3+j*.79),11,1.55,.047,.05,1.1,D)
    box(s*10,11,2,14,.07,.07,steel)
    pole(s*3.1,11,0,2.5,.18,W)
pole(6,9,0,6,.05,steel)
box(6.9,9,5.36,1.8,.05,1.2,green);box(6.9,9.04,5.36,.68,.03,.68,gold)
predio('Saude',14,8,4,'dfebe7','227e84',True)
for w,h in ((1.3,.44),(.44,1.3)):box(4.6,4.5,3.72,w,.13,h,red)
predio('Templo',10,13,5.6,'e4d8b7','475a75')
box(0,6.5,5.9,3,.47,4.7,W)
for w,h in ((1.6,.27),(.27,2.64)):box(0,6.8,6.36,w,.19,h,wood)
predio('Oficina',14,10,4.8,'b2bcad','ae512e')
for x in (-3.1,3.1):
    box(x,5.35,1.95,5.7,.12,3.9,D)
    for j in range(7):box(x,5.5,3.73-j*.13,5.65,.08,.1,steel)
    for j in range(4):pole(x+1.8,6.4,j*.27,.23,.45,'313234',10)
predio('Galpao',22,14,6,'8d968b','8c513f')
for j in [-1,1]:
    for x in [6,8,10]:
        box(j*x,7.16,3.42,1.65,.28,1.82,iv)
        box(j*x,7.31,3.42,1.49,.06,1.68,glass)
        box(j*x,7.36,3.42,.07,.04,1.68,D)
for j in range(-14,15):box(j*.32,7.36,2.53,.3,.14,5.05,'576971' if j%2 else '778689')
abrir('Posto')
box(0,0,5.23,16,10,.72,'246475');box(0,0,5.31,16.14,10.1,.21,gold)
for x in [-5,5]:
    solid(x,0,2.5,.51,.6,5,W)
    solid(x,0,.14,2,7,.25,'Cimento')
    for y in (-2,2):
        solid(x,y,1,.89,.83,1.98,'1d7675')
        box(x,y,1.57,.96,.92,.63,W)
        box(x,y,1.6,1,.94,.35,D)
        tube((x-.5,y,1.55),(x-.76,y,.32),.045,D)
        tube((x-.76,y,.32),(x-.49,y,.76),.045,D)
abrir('Campo')
box(0,0,.056,56,84,.095,'@#MI5_Terra:cdceb4')
for y in [-39,0,39]:box(0,y,.114,50,.21,.017,iv)
for s in (-1,1):
    box(s*25,0,.115,.2,78,.024,iv)
    box(0,s*27,.116,26,.18,.023,iv)
    for x in [-13,13]:box(x,s*33,.116,.18,12,.02,iv)
    for x in [-3.66,3.66]:
        solid(x,s*39,1.26,.14,.14,2.52,W)
        tube((x,s*39,2.53),(x,s*41,0),.053,W)
    box(0,s*39,2.5,7.45,.14,.14,W)
    for i in range(21):
        x=(i-10)*.36
        tube((x,s*39,2.44),(x,s*41,.1),.012,iv,3)
    for j in range(7):box(0,s*(39.05+j*.315),2.44-j*.38,7.3,.025,.025,iv)
for j in range(36):
    x,y=rot(7,0,j*10);box(x,y,.119,.18,1.3,.018,iv,j*10)
abrir('Quadra')
box(0,0,.06,17,27,.115,'407a75')
for x in [-7,7]:box(x,0,.13,.15,24,.018,W)
for y in [-12,0,12]:box(0,y,.13,14,.16,.018,W)
for s in (-1,1):
    solid(0,s*12,1.8,.19,.19,3.6,steel)
    box(0,s*11.8,3.3,2,.11,1.3,W)
    tube((0,s*11.43,2.85),(0,s*11.26,2.85),.29,red)
    for y in range(-12,13,3):pole(s*8,y,0,3.4,.08,D)
    for z in range(1,5):box(s*8,0,z*.81,.045,24,.046,D)
abrir('Feira')
telhado(0,0,29,21,5,2.1)
for x in [-13,-5,5,13]:
    for y in [-9,0,9]:
        solid(x,y,2.5,.29,.36,5,wood)
        solid(x,y,.62,3.9,1.28,1.22,oak)
        for i in range(4):box(x-1.37+i*.92,y,1.33,.85,1.06,.29,rand.choice([red,green,gold,lime]))
abrir('Torre')
for x in [-1.62,1.62]:
    for y in [-1.62,1.62]:solid(x,y,6,.46,.46,12,'Cimento')
for h in [3,6,9,12]:box(0,0,h,4,4,.28,'Cimento')
pole(0,0,12,5,3.7,iv,16,4.33);pole(0,0,15,.95,4.24,'1c6c94',16);pole(0,0,17,.3,4.5,'Cimento',16)
abrir('Olaria')
pole(0,0,0,4,5,'Telha',16,4.5);block(0,0,2,8,8,4)
pole(0,0,4,3,4.55,wine,16,.82);pole(0,0,7,11,.88,earth,10,.64)
for i in range(5):box(-4+i*1.88,6,.71,1.71,2,1.4,'Telha')
abrir('Jazigo')
solid(0,0,.45,1.12,2.32,.92,'Cimento');box(0,0,.94,1.25,2.44,.15,iv)
box(0,-.87,1.46,.13,.14,1.01,W);box(0,-.87,1.68,.62,.14,.1,W)
abrir('Sitio')
solid(0,0,1.56,10,7,3.15,'debe8e');telhado(0,0,10,7,3.21,1.56)
box(0,3.54,.45,10,.16,.93,'a55840')
varanda(10,4.96,2.69)
for x in (-3.15,0,3.15):
    z=1.19 if x==0 else 1.76;h=2.37 if x==0 else 1.47
    box(x,3.67,z,1.62,.21,h,W)
    box(x,3.8,z,1.48,.17,h-.11,'337167')
    for i in range(7):box(x-.63+i*.21,3.9,z,.043,.062,h-.16,'569a79')
for i in (-1,1):box(i*3.4,4.62,.41,2.7,.51,.15,oak)
abrir('Cercado')
for x in [-2.5,0,2.5]:pole(x,0,0,1.53,.109,wood,6)
for h in [.4,.86,1.29]:box(0,0,h,5,.1,.174,oak)
block(0,0,.69,5,.17,1.39)
abrir('Arame')
for x in (-2.45,2.45):pole(x,0,0,1.43,.09,wood,5)
for h in [.42,.83,1.28]:box(0,0,h,5,.021,.023,steel)
block(0,0,.63,5,.15,1.28)
abrir('Porteira')
for x in [-2.4,2.4]:solid(x,0,1,.29,.31,2,wood)
for j in range(8):box(0,.45*j-1.57,.09,4.5,.16,.09,D)
for h in [.37,.8,1.25]:box(-2.43,2.12,h,.1,4.41,.17,oak)
tube((-2.44,0,.42),(-2.44,4.27,1.28),.088,wood)
block(-2.43,2.12,.71,.19,4.4,1.45)
abrir('Abrigo')
telhado(0,0,4.8,3.34,1.97,.68)
for x in (-2.2,2.2):
    for y in (-1.5,1.5):pole(x,y,0,1.94,.1,wood,5)
solid(0,0,.56,4.3,3,1.16,wood)
for j in range(9):box(j*.48-1.9,1.55,1,.14,.15,1.78,oak)
abrir('Cisterna')
pole(0,0,0,1.99,2.35,'Cimento',18);block(0,0,1,4,4,2)
pole(0,0,2,.61,2.41,W,18,.36);pole(0,0,2.61,.13,.41,'447080')
for h in [.48,1,1.56]:pole(0,0,h,.046,2.39,steel,18)
for i in range(18):
    x,y=rot(2.35,0,i*20);pole(x,y,0,2,.028,steel,4)
abrir('Poco')
pole(0,0,.01,.94,1.12,'Pedra',12);pole(0,0,.95,.08,.96,'17484b',12)
block(0,0,.5,1.78,1.78,1)
pole(.88,0,1,.86,.12,'277068')
tube((.88,0,1.71),(.29,0,1.64),.068,steel)
tube((.8,0,1.91),(1.56,0,2.18),.053,wood)
abrir('Vento')
for s in [-1,1]:
    for t in [-1,1]:
        tube((s*1.3,t*1.3,0),(s*.17,t*.17,10),.072,steel,5)
        tube((s*1.3,t*1.3,0),(-s*.72,t*.72,5),.035,D,4)
        tube((s*.72,t*.72,5),(s*.18,-t*.18,9.7),.035,D,4)
block(0,0,4,1.45,1.45,8)
for i in range(14):
    def pa(t,r):return r*cos((i+t)*tau/14),.37,10+r*sin((i+t)*tau/14)
    poly([pa(0,.55),pa(.6,.55),pa(.86,2.34),pa(.1,2.34)],iv if i%2 else steel)
tube((0,-.5,10),(0,.66,10),.32,red,10)
abrir('Fardo')
for x in (-.69,.69):
    tube((x,-.86,.71),(x,.86,.71),.72,'@#MI5_Grama:f5cb7e',11)
    for y in [-.61,.61]:tube((x,y,.71),(x,y+.049,.71),.745,wood,11)
block(0,0,.66,2.76,1.71,1.31)
abrir('Carroca')
solid(0,0,.81,1.63,2.2,.36,wood)
for i in [-1,1]:
    box(.73*i,0,1.2,.1,2.18,.51,oak)
    tube((.85*i,0,.56),(1.04*i,0,.56),.58,D,12)
    tube((1.04*i,0,.56),(1.06*i,0,.56),.41,oak,10)
    tube((i*.6,0,.79),(i*.68,3,.21),.07,wood,5)
for planta in ('Milho','Mandioca','Palmal','Macambira'):
    abrir(planta)
    for i in range(1 if planta=='Macambira' else 5):
        x=0 if planta=='Macambira' else (i-2)*.82;y=uni(-.1,.1)
        h=uni(1.48,1.96) if planta=='Milho' else uni(.68,1.08)
        if planta=='Palmal':
            for j in [-1,0,1]:ball(x+.23*j,y,.43 if j else .72,.2,.09,.47,'@#MI5_Grama:89a942',5,2)
            continue
        if planta!='Macambira':pole(x,y,0,h,.029,'6e882a',3)
        for j in range(10):
            a=j*2.4
            z=(.28+j*.108 if planta=='Milho' else h*.83) if planta!='Macambira' else .024
            def folha(d,w,b):return x+d*cos(a)-w*sin(a),y+d*sin(a)+w*cos(a),z+b
            poly([folha(0,0,0),folha(.26,-.079,.26),folha(.54,0,.11 if planta!='Macambira' else uni(.2,.55)),folha(.26,.079,.26)],'@#MI5_Grama:'+rand.choice(['89a538','bfd050','8ba748','78924c']))
        if planta=='Milho':pole(x,y,h-.19,.26,.04,'e7c654',4,.01)
abrir('Poste')
pole(0,0,0,7.4,.14,wood,7,.086);box(0,0,7, .14,1.46,.16,wood)
for y in [-.63,.63]:pole(0,y,7,.24,.074,iv,5)
abrir('Fios')
for y in [-.63,.63]:
    for j in range(4):tube((j*.25,y,7.24-.48*sin(j*pi/4)),((j+1)*.25,y,7.24-.48*sin((j+1)*pi/4)),.012,D,3)
abrir('Calcada')
box(0,0,.075,1,1.76,.145,'Cimento')
box(0,.91,.092,1,.14,.18,iv)
abrir('Placa')
pole(0,0,0,2.81,.061,steel)
box(0,0,2.51,2.85,.12,.56,'166378')
for h in [2.28,2.74]:box(0,0,h,2.79,.14,.032,iv)
abrir('Loja')
for i in range(14):box(i*.52-3.38,.57,2.72,.52,1.74,.21,red if i%2 else iv)
for x in [-3.4,3.4]:pole(x,1.35,0,2.72,.052,steel)
box(0,-.14,3.07,7.4,.34,.6,'147070')
abrir('Laje')
for x,y,r,z in [(0,0,4,1.8),(3,-1,2.4,1.12),(-1,3,2,.77)]:
    pole(x,y,-.04,z,r,'Pedra',8,r*.76)
    block(x,y,z*.51,r*1.43,r*1.45,z)
for k in novas:slots(k)

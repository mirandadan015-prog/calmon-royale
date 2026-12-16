from pathlib import Path
exec(Path(__file__).with_name('Cena.py').read_text(encoding='utf8'))
def chanfro(x,y,z,w,d,h,c,r=.033):
    w/=2;d/=2
    r=min(r,w*.47,d*.47,h*.4)
    def cont(a,t):
        return [(x+i,y+j,t) for i,j in [(-w+r,-d+a),(w-r,-d+a),(w-a,-d+r),(w-a,d-r),(w-r,d-a),(-w+r,d-a),(-w+a,d-r),(-w+a,-d+r)]]
    bot=cont(0,z-h*.5);meio=cont(0,z+h*.5-r);top=cont(.69*r,z+h*.5)
    for a,b in [(bot,meio),(meio,top)]:
        for j in range(8):poly([b[j-1],b[j],a[j],a[j-1]],c)
    poly(top[::-1],c)
def moldura(x,y,z,w,h,c,ferro=False):
    chanfro(x,y,z-h/2,w+.36,.39,.18,iv)
    chanfro(x,y,z+h/2,w+.32,.36,.16,c)
    for s in (-1,1):chanfro(x+s*w*.5,y,z,.124,.24,h,c)
    if ferro:
        for j in range(7):box(x+(j-3)*w/7,y+.065,z,.036,.039,h,D)
        for s in (-1,1):box(x,y+.054,z+s*h*.24,w,.05,.055,steel)
def mesa(x,y,z):
    chanfro(x,y,z+.82,1.84,.83,.105,oak)
    for u in [-.77,.77]:
        for v in [-.28,.28]:box(x+u,y+v,z+.4,.12,.11,.8,wood)
    box(x+.41,y,z+.96,.34,.23,.152,iv)
def lamp(x,y,z):
    chanfro(x,y,z,.33,.29,.51,D)
    ball(x,y+.15,z,.11,.09,.18,'f4be62')
def casinha(j):
    k='Casa'+str(j);select(k)
    t=j%2;store=j in [2,5,6];h=3.38+t*3.14
    moldura(1.91,4.93,1.72,1.83,1.53,iv,j%3==0)
    if t:
        for x in (-2.1,2.1):moldura(x,4.87,4.98,1.89,1.4,wood)
    d=1.51 if store else .86
    for s in (-1,1):
        chanfro(-1.54+d*s,4.77,1.37,.143,.31,2.5,wood)
        chanfro(s*3.83,4.81,h/2,.28,.24,h,iv)
        chanfro(s*3.18,4.78,.31,1.23,.28,.42,'9c8169')
    chanfro(0,4.82,h+.02,8.57,.61,.19,iv)
    for i in range(14):box(i*.598-3.87,4.87,h-.22,.094,.44,.32,wood)
    lamp(.44,4.91,2.25)
    if j in (0,3,7):
        pole(-2.71,-1,h+.44,1.22,.041,steel)
        tube((-2.71,-1,h+1.6),(-2.56,-.87,h+1.91),.106,'a2a6ac',12,.68)
        tube((-2.71,-1,h+1.6),(-2.42,-.69,h+2.24),.026,D)
    if j in (1,4,7):
        for i in range(17):box(-1.61,4.7,.26+.13*i,1.68,.088,.091,'55787a')
    if store:
        mesa(-.4,-2.6,.13)
        for i in range(3):box(2.29,-3, .43+.49*i,1.2,.7,.45,oak)
    paredes(4.69,-4,8,h);slots(k)
def lugares():
    praca();select('Praca')
    for x,y,s in [(-22,-11,.8),(-23,11,.74),(19,-11,.74),(0,-11,1.16)]:
        for k in range(40):
            a=tau*k/40
            tube((x,y,5.64*s),(x+5*s*cos(a),y+5*s*sin(a),3.8*s),.052,'c38648',4)
        for i in (-1,1):chanfro(x+2*s*i,y,.8,1.72,.51,.33,wood)
    select('Igreja')
    chanfro(0,-24.1,1.17,6.9,2.76,.65,iv);mesa(0,-23,1.5)
    for x in [-22.7,-18,-13.3,-8.6,0]:
        d=1.82 if x==0 else 1.12
        for s in (-1,1):chanfro(x+s*(d+.09),.32,2.16,.117,.39,2.78,wood)
        lamp(x+d+.44,.39,3.11)
    for s in (-1,1):
        for j in range(7):
            y=-3.3-3.14*j
            pole(5.53*s,y,.82,8.45,.26,iv)
            box(s*5.53,y,8.73,.89,.89,.57,W)
        chanfro(4.84*s,1.42,8.37,3.76,.41,.33,W)
    for j in range(24):
        a=j*tau/24;b=a+tau/24
        def pt(t,r):return (r*cos(t),.352,7.85+r*sin(t))
        poly([pt(a,.38),pt(b,.38),pt(b,1.09),pt(a,1.09)],['4586ac','8381b3','e0a85c','52a398'][j%4])
        tube(pt(a,.28),pt(a,1.14),.034,wood,5)
    select('Casarao')
    for i in range(-2,3):moldura(i*3.05,.426,2.5,1.76,2.86,W)
    for s in [-1,1]:
        mesa(s*2.31,-5.6,.33)
        for j in range(5):
            box(s*6.2,-11+.2*(j%2),.64+.63*j,.85,1.1,.61,oak)
        chanfro(10.6*s,2.46,5.53,5.02,.78,.23,iv)
    paredes(.202,-7.8,15.6,4.68)
    select('Rodoviaria')
    for x in [-9,-4,4,9]:
        mesa(x,-8.73,.19)
        chanfro(x,-9.7,2.55,3.39,.19,1.54,glass)
        for y in [-2.3,-4.1]:
            chanfro(x,y,.68,2.45,.53,.24,blue)
            box(x,y-.235,.97,2.45,.13,.53,blue)
            for s in [-1,1]:box(x+s,y,.42,.15,.49,.51,steel)
    for x in [-15.72,-10.48,-5.24,0,5.24,10.48,15.72]:
        chanfro(x,3.13,.31,.83,.92,.42,iv)
        chanfro(x,3.13,3.39,.93,.98,.25,W)
    select('Portal')
    for s in [-1,1]:
        chanfro(8.62*s,0,9.18,3.56,2.86,.26,iv)
        for k in range(18):
            box(s*10.27,.24, .29+k*.477,.152,1.76,.392,rand.choice(['b39271','b6a790','796c59']))
        lamp(8.62*s,1.47,8.64)
    for y in range(-128,120,24):trilha(2.9,y,0,3.27,17,.122)
    select('Cruzeiro')
    for j in range(12):
        z=54-j*4.5;y=9+j*15
        for s in [-1,1]:
            chanfro(s*3.47,y+.18,z+1.29,.47,2.89,.22,iv)
            lamp(3.3*s,y+1.51,z+.86)
    moldura(4,1.59,55.35,1.89,2.64,iv)
    for k in ['Praca','Portal','Igreja','Casarao','Rodoviaria','Cruzeiro']:slots(k)
def ruas():
    vias();select('Vias')
    def addlocal(name,x,y,z,w,d,h,c,a):
        box(*add(o,rot(x,y,a)),z,w,d,h,c,a)
    for mat,w,ps in base['roads']:
        for a,b in zip(ps,ps[1:]):
            l=dist(a,b);ang=degrees(atan2(b[1]-a[1],b[0]-a[0]));o=mul(add(a,b),.5)
            if l<13:continue
            if mat=='Pedra':
                for sign in (-1,1):
                    for off,Wd,z,h,c in [(.08,.18,.108,.175,'Cimento'),(.85,1.34,.079,.144,'Cimento'),(-.22,.4,.064,.032,'746f65')]:
                        addlocal('borda',0,(w*.5+off)*sign,z,l-2,Wd,h,c,ang)
            if mat=='Asfalto' and a[0]==180 and b[0]==180:continue
            if l<29:continue
            n=ceil(l/36)
            for j in range(n+1):
                X,Y=add(a,rot(j*l/n,-w*.5-.65,ang))
                pole(X,Y,0,7.81,.134,'a8a59b',7,.09)
                box(X,Y,7.31,.18,1.62,.14,steel,ang)
                if j:
                    for dx in [-.6,.6]:
                        A=add((X,Y),rot(0,dx,ang))
                        for t in range(5):
                            def fio(t):return (*add(A,rot(-l*t/(5*n),0,ang)),7.48-.59*sin(pi*t/5))
                            tube(fio(t),fio(t+1),.021,D,3)
                if j%3==1:
                    pole(X+.55,Y,.1,.88,.37,'2b7668')
                    pole(X+.55,Y,.98,.122,.41,D)
    for X,Y in [(71,282),(144,249),(327,221)]:
        for i in [-1,1]:
            for j in [-1,1]:box(X+1.42*i,Y+.78*j,1.13,.115,.115,2.26,wood)
        box(X,Y,1.02,3.1,1.5,.23,oak)
        for j in range(10):box(X+.33*j-1.5,Y,2.39,.333,2.21,.13,red if j%2 else W)
        for j in range(18):ball(X+uni(-1.33,1.33),Y+uni(-.51,.51),1.27,.158,.174,.15,rand.choice([gold,lime,red]),6,3)
    slots('Vias')
if sys.argv[1]=='3':
    for j in range(8):casinha(j)
    lugares();ruas()
    for k in ['Serras','Morro','Piso']:slots(k)
    save(3,['Casa'+str(j) for j in range(8)]+['Praca','Igreja','Portal','Rodoviaria','Casarao','Cruzeiro','Serras','Morro','Piso','Vias'])

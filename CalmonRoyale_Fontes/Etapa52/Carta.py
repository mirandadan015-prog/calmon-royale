# Textura ortográfica sem rótulos, com vegetação por massa e curvas de nível ilustrativas
from PIL import Image, ImageDraw
import numpy as np
size=1536
esc=size/lado
def pr(x,y):return round(size*.5+(x+delta[0])*esc),round(size*.5+(y+delta[1])*esc)
rng=np.random.default_rng(2491)
def ruido(n):
    return np.array(Image.fromarray(rng.standard_normal((n,n),dtype=np.float32)).resize((size,size),Image.Resampling.BICUBIC))
z=ruido(7)*.63+ruido(16)*.27+ruido(29)*.12
fino=ruido(96)*.46+ruido(202)*.33+ruido(517)*.15+ruido(1184)*.13
val=np.clip(.55+.32*z+.16*fino,0,1)
pintura=np.array([41,72,40],dtype='f')+(np.array([143,121,65],dtype='f')-np.array([41,72,40],dtype='f'))*val[:,:,None]
pintura+=(22*fino+12*np.gradient(z)[0]*35+41*(abs((z*5)%1-.5)<.055))[:,:,None]
img=Image.fromarray(np.uint8(pintura.clip(0,255)));draw=ImageDraw.Draw(img)
def el(x,y,r,c):
    X,Y=pr(x,y);a=max(1,int(r*esc))
    draw.ellipse((X-a,Y-a,X+a,Y+a),fill=c)
def copa(x,y,r):
    el(x+1,y+1,r*1.19,'#364129')
    c=rand.choice(['61732b','4e6629','657e2d','416437','657338','8c8b35'])
    el(x,y,r,'#'+c);el(x-r*.25,y-r*.28,r*.56,'#'+tone(c,1.34))
for j in range(0):
    x=uni(-lado*.5,lado*.5)-delta[0];y=uni(-lado*.5,lado*.5)-delta[1]
    if z[min(size-1,round(y*esc+delta[1]*esc+size*.5)),min(size-1,round(x*esc+delta[0]*esc+size*.5))]>.55:continue
    if min(dist((x,y),(q[1]+90,550-q[2])) for q in centros)<90:continue
    for i in range(rand.randint(7,30)):copa(x+uni(-31,31),y+uni(-19,19),uni(2,7))
def contorno(g,c):draw.polygon([pr(*local(pt)) for pt in g.exterior.coords],c)
for g in lagos:contorno(g.buffer(4),'#aa8658');contorno(g,'#397e85')
for x,y in rocas:
    contorno(lote((x,y),47,32,0),'#bd9b4e')
    for j in range(-7,8,2):draw.line([pr(*local((x+u,y+1.8*j))) for u in [-22,22]],'#879738',2)
for x,y in sitios:contorno(lote((x,y),46,43,0),'#b1a272')
for mat,w,ps in vias_novas:
    xy=[pr(*v) for v in ps]
    draw.line(xy,'#82694c',round((w+2)*esc),joint='curve')
    draw.line(xy,'#dfbd87' if mat=='Terra' else '#ebd6a8',round((w-.9)*esc),joint='curve')
def topo(k,x,y,a):
    faces=models[k]['f']
    for t in sorted(faces,key=lambda t:t[5]+t[10]+t[15]):
        xy=[pr(*add((x,y),rot(t[j],t[j+1],a))) for j in (3,8,13)]
        c=t[1]
        mat=models[k]['m'][t[0]]
        if 'Telha' in mat:c=0xe89048
        if 'Madeira' in mat:c=0xae7031
        if 'Cimento' in mat:c=0xddcaa0
        draw.polygon(xy,'#%06x'%c)
for gr,k,x,y,z,a,s,t,h,d in instances:
    if gr>=0:x+=centros[gr][1]+90;y+=550-centros[gr][2]
    if k.startswith('Casa') and k!='Casarao':
        def lote(r,b):return [pr(*add((x,y),rot(i*r,j*b,a))) for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]]
        draw.polygon(lote(5.1,5.8),'#694835');draw.polygon(lote(4.2,4.9),rand.choice(['#e58349','#e6a76e','#cc6a34']))
        draw.line([pr(*add((x,y),rot(i,0,a))) for i in [-4,4]],'#fbc886',1)
    elif k in ['Redonda','Portal','Igreja','Casarao','Praca','Rodoviaria','Cruzeiro']:topo(k,x,y,a)
    elif k in ['Juazeiro','Algaroba','Umbu','Palma']:copa(x,y,s*3.71)
for k,x,y,ang in pontos:
    topo(k,*local((x,y)),ang)
for x,y in sitios:topo('Sitio',*local((x,y)),0)
for j in range(0,100,7):
    for i in range(0,120,6):
        if cem.contains(Point(-954+i,367+j)):el(*local((-954+i,367+j)),2.1,'#d4c19e')
img.resize((1024,1024),Image.Resampling.LANCZOS).save(out/f'T_Carta{fase}.png')

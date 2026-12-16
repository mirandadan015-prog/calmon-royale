# Campos periódicos de altura em espaço métrico. Canais RGB = AO, rugosidade, metal.
import numpy as np
from PIL import Image
from pathlib import Path
import sys
base=Path(__file__).resolve().parent/'TexturasFonte';base.mkdir(exist_ok=True)
N=2048
Y,X=np.indices((N,N),dtype=np.float32)/N
rng=np.random.default_rng(5322)
def noise(n,m=None):
    m=m or n
    u=X*n;v=Y*m;a=u.astype('i');b=v.astype('i');u-=a;v-=b
    u=u*u*(3-2*u);v=v*v*(3-2*v)
    p=rng.standard_normal((m,n),dtype='f')
    return (1-v)*((1-u)*p[b,a]+u*p[b,(a+1)%n])+v*((1-u)*p[(b+1)%m,a]+u*p[(b+1)%m,(a+1)%n])
def sat(x):return np.clip(x,0,1)
def smooth(x):x=sat(x);return x*x*(3-2*x)
def write(key,suffix,d):
    path=base/f'T5_{key}_{suffix}.png'
    Image.fromarray(np.uint8(sat(d)*255+.5)).save(path,compress_level=2)
    with Image.open(path) as img:assert img.size==(N,N)
def arr(x):return np.full_like(X,x) if np.isscalar(x) else x
def rgb(r,g,b):return np.stack((arr(r),arr(g),arr(b)),2)
def normal(h):
    d=lambda i:np.roll(h,1,i)-np.roll(h,-1,i)
    a=d(1);b=d(0);l=np.sqrt(a*a+b*b+1)
    return rgb(a/l,b/l,1/l)*.5+.5
def render(k,c,r,metal=0):
    coarse=noise(6)*.55+noise(17)*.31+noise(47)*.14
    grain=noise(168)*.34+noise(434)*.39+noise(958)*.22
    sand=rng.standard_normal(X.shape,dtype='f')
    fleck=smooth((grain-.54)*3)
    t=coarse*.105+grain*.115+sand*.039
    h=grain*.11+sand*.032
    ao=.96+grain*.058
    if k in ('Pedra','Paralelo','Cimento'):
        m,n={'Pedra':(8,8),'Paralelo':(12,19),'Cimento':(3,3)}[k]
        u=m*X+.48*(np.floor(n*Y)%2 if k=='Paralelo' else 0)
        v=n*Y
        e=.5-abs(u%1-.5);f=.5-abs(v%1-.5)
        d=np.minimum(e,f)+.009*grain+.005*coarse
        bevel=.012 if k=='Cimento' else .084
        mask=smooth((d-bevel*.16)/bevel)
        block=rng.uniform(-.16,.14,(n,m)).astype('f')[v.astype('i')%n,u.astype('i')%m]
        h+=mask*(2 if k=='Cimento' else 4.5)+coarse*.32
        t+=block*mask-(1-mask)*.35;ao-=.39*(1-mask)
    if k=='Telha':
        x=13*X;v=Y*8;w=np.cos(x*np.pi*2);y=v%1
        lip=smooth(y*23)*smooth((1-y)*68)
        h+=11*w+lip*(2+5*y);t+=.14*w-.33*(1-lip)+.07*noise(13,8)
        ao-=.3*(1-lip)+.08*(1-w)
    if k=='Reboco':
        h+=fleck*.45;t+=fleck*.07
    if k in ('Madeira','Couro','Tecido'):
        if k=='Madeira':
            v=noise(184,7)*.21+np.sin(2*np.pi*(X*108+coarse*1.79+noise(24,5)))*.058
            h+=v;t+=v*.626
        elif k=='Tecido':
            v=np.cos(X*2*np.pi*256)*np.cos(Y*2*np.pi*256);h=h*.26+v*.175;t=t*.42+v*.082
        else:h+=fleck*.315;t+=grain*.05
    if k=='Metal':
        v=sat((noise(16,832)-1.58)*3);h=h*.14-v*.13;t=t*.44+v*.17
    if k=='Vidro':h*=.018;t*=.19;ao=1
    if k=='Asfalto':h+=fleck*.21;t+=fleck*.23
    if k in ('Terra','Grama','Cascalho'):
        v=noise(72,36);stone=smooth((v+grain*.12-.79)*4)
        if k=='Grama':
            v=noise(580,70);stone=sat((v-.48)*1.4)
        h+=stone*(1.15 if k=='Cascalho' else .51)+coarse*.65
        t+=v*.106+stone*.096+coarse*.07;ao-=.106*(1-stone)
    col=np.array(bytes.fromhex(c).hex() and list(bytes.fromhex(c)),dtype='f')/255.
    write(k,'D',(1+t[...,None])*col)
    write(k,'N',normal(h))
    write(k,'ORM',rgb(ao,sat(r+grain*.066+coarse*.041),metal))
    print('OK',k,flush=True)
types=[('Reboco','f1e9d9',.79),('Telha','bf6445',.74),('Madeira','c38956',.64),('Metal','ced0ca',.4,.19),('Vidro','487886',.16),('Asfalto','555755',.87),('Paralelo','ae9b89',.79),('Terra','ab6441',.91),('Cascalho','a08c76',.84),('Pedra','bcb3a0',.74),('Cimento','c5bba8',.81),('Grama','779251',.84),('Tecido','f2efe9',.78),('Couro','945635',.59)]
if __name__=='__main__':
    for a in types:render(*a)
    # Atlas de transparência de marcas de superfície
    u=X*2%1;v=Y*2%1
    n=noise(24);s=noise(110);edge=smooth((.47-np.maximum(abs(u-.5),abs(v-.5)))*7)
    chuva=sat(noise(94,5)+.25)*(1-v)**1.5
    rach=sat(1-abs(u-.5+.066*noise(13)+.008*s)*131)
    pneu=sat(1-abs(abs(u-.5)-.255)*12)*(np.sin(v*176+abs(u-.5)*62)>-.25)
    tag=sat(1-abs(abs(v-.52)-.11-.13*np.sin(u*20))*45)
    mask=np.where(X<.5,np.where(Y<.5,chuva,rach),np.where(Y<.5,pneu,tag))
    write('Marcas','D',rgb(edge*mask,edge*sat(n*.48+s*.2+.4),edge))

from pathlib import Path
import json,sys
out=Path(__file__).resolve().parent;old=out.parent/'Etapa4'
exec((old/'Lugares.py').read_text(encoding='utf8'))
base=json.loads((old/'Mundo.json').read_text(encoding='utf8'))
models=base['models']
models.update(json.loads((old/'Acabamento.json').read_text(encoding='utf8')))
def save(n,names):
    data={k:models[k] for k in names}
    for k,v in data.items():
        assert v['f'] and all(len(a)==18 and 0<=a[0]<len(v['m']) for a in v['f'])
        print(k,len(v['f']),len(v['b']))
    (out/f'F{n}.json').write_text(json.dumps(data,ensure_ascii=False,separators=(',',':'),allow_nan=False),encoding='utf8')
def select(k):
    global M,L
    M=models[k];L=2
def praca():
    select('Praca')
    M['f']=[a for a in M['f'] if a[0]!=2]
    M['m'].pop()
    for i in range(10):
        x=i*6.5-29.25
        box(x,18,.153,5.7,4.47,.032,'Pedra')
        for j in (-1,1):
            box(x+j*2.75,18,.18,.13,4.36,.032,iv);box(x,18+j*2.12,.18,5.55,.12,.032,iv)
        for j in range(4):
            u,v=rot(.51,.51,90*j)
            box(x+u,18+v,.185,1.18,.32,.023,iv,45+j*90)
    for i in range(3):
        pole(0,7,.116,.052+i*.018,8.16-i*.35,['Pedra',iv,'Pedra'][i],60)
    for i in range(32):
        a=i*tau/32;u,v=rot(6.65,0,i*360/32)
        box(u,7+v,.216,.87,.87,.029,iv if i%2 else '34766e',45+i*360/32)
    for i in range(16):
        a=i*tau/16
        def pt(t,r):return (r*cos(t),7+r*sin(t),.216)
        poly([pt(a,.52),pt(a+.158,2.38),pt(a,5.7 if i%2==0 else 3.9)],iv)
        poly([pt(a,.52),pt(a,5.7 if i%2==0 else 3.9),pt(a-.158,2.38)],'28817c')
    pole(0,7,.212,.02,.63,gold,22)
    for x in [-31,31,-22,22]:
        pole(x,-5,.1,.274,1.41,green,12)
        pole(x,-5,.33,.08,1.27,lime,12)
        for i in range(5):flower(x+.83*cos(i*1.26),-5+.83*sin(i*1.26),.41)
if __name__=='__main__' and sys.argv[1]=='0':
    praca();save(0,['Praca'])
def marca(quad,id,c):
    x=(id%2)*.5;y=(id//2)*.5
    poly(quad,'@#M5_Marca:'+c,[(x+.002,y+.002),(x+.498,y+.002),(x+.498,y+.498),(x+.002,y+.498)])
def trilha(x,y,a,w=3,d=6,z=.079,id=1):
    marca([(*add((x,y),rot(i*w/2,j*d/2,a)),z) for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]],id,'453b37' if id==1 else '574735')
def slots(k,bio=False):
    select(k)
    mats={'Telha':'Telha','Pedra':'Pedra','Cimento':'Cimento','Bioma':'Vale','Asfalto':'Asfalto','Terra':'Terra'}
    if k=='Vias':mats['Pedra']='Paralelo'
    for i,n in enumerate(M['m']):
        if n in mats:M['m'][i]='#MI5_'+mats[n]
    if 'Tinta' not in M['m']:return
    for t in M['f']:
        if M['m'][t[0]]!='Tinta':continue
        c='%06x'%t[1]
        mat='Reboco'
        if c in [wood,oak,'9a512d','89694a']:mat='Madeira';t[1]=0xe9d1b9
        elif c in [D,steel]:mat='Metal'
        elif c==glass:mat='Vidro';t[1]=0xeffaff
        elif c in [green,lime,'70a248']:mat='Grama';t[1]=0xa8dcb2
        m='#MI5_'+mat
        if m not in M['m']:M['m'].append(m)
        t[0]=M['m'].index(m)
    unused=M['m'].index('Tinta')
    if not any(t[0]==unused for t in M['f']):
        M['m'].pop(unused)
        for t in M['f']:
            if t[0]>unused:t[0]-=1
def vias():
    select('Vias')
    for mat,w,ps in base['roads']:
        for a,b in zip(ps,ps[1:]):
            length=dist(a,b)
            if length<15:continue
            ang=degrees(atan2(b[1]-a[1],b[0]-a[0]))
            for i in range(max(1,int(length//43))):
                u=(i+.48)/max(1,int(length//43))
                x,y=add(a,mul(sub(b,a),u))
                if mat=='Asfalto' and x==180 and -275<y<15:continue
                trilha(x,y,ang+90,3.1,uni(6,13),.074,id=1)
                trilha(x+2,y+1.4,ang,2.16,2.74,.077,id=2)
    slots('Vias')
def paredes(y,x,w,h):
    for i in range(4):
        X=x+w*(i+.45)/4
        z=h-.27
        marca([(X-.7,y,z),(X+.7,y,z),(X+.7,y,z-uni(.69,1.68)),(X-.7,y,z-1.43)],0,'a58c6b')
    X=x+w*.19
    marca([(X-.41,y,2.64),(X+.44,y,2.64),(X+.44,y,.62),(X-.41,y,.62)],2,'735749')
    X=x+w*.69
    marca([(X-1,y,1.75),(X+1,y,1.75),(X+1,y,.52),(X-1,y,.52)],3,'24787c')
if __name__=='__main__' and sys.argv[1]=='2':
    praca();slots('Praca');vias()
    select('Portal')
    for y in range(-128,120,24):trilha(2.9,y,0,3.27,17,.122)
    slots('Portal')
    save(2,['Praca','Vias','Portal'])

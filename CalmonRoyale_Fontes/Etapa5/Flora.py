from pathlib import Path
exec(Path(__file__).with_name('Cena.py').read_text(encoding='utf8'))
def folha(a,b,s,c,tipo=0,v0=0,v1=1):
    u=tipo*.5
    poly([sub(a,s),add(a,s),add(b,s),sub(b,s)],'@#M5_Folhas:'+c,[(u+.01,v0),(u+.49,v0),(u+.49,v1),(u+.01,v1)])
def arb(k,h,r,cores,n):
    model(k)
    block(0,0,h*.195,.37,.37,h*.39)
    pole(0,0,-.25,h*.36,.217,'@#MI5_Madeira:908674',8,.141)
    for i in range(n):
        a=tau*i/n+uni(-.41,.41)
        A=(0,0,h*uni(.19,.32));X=(r*uni(.28,.49)*cos(a),r*.48*sin(a),h*uni(.4,.54))
        tube(A,X,.119,'@#MI5_Madeira:79664a',6,.06)
        for j in range(3):
            b=a+(j-1)*.72
            Q=add(X,(r*.37*cos(b),r*.39*sin(b),h*(.32 if j==1 else .18)+uni(-.56,.36)))
            tube(X,Q,.067,'@#MI5_Madeira:856853',5,.022)
            for t in range(6):
                d=t*2.4+a
                U=(sin(d),-cos(d),uni(-.26,.26));W=mul(U,r*uni(.211,.36))
                V=add(Q,(r*uni(.25,.52)*cos(d),r*uni(.25,.52)*sin(d),uni(-.49,1.08)))
                folha(sub(Q,(.08,.06,.35)),V,W,rand.choice(cores))
    for t in range(13):
        a=t*2.399
        folha((0,0,h*.49),(r*.62*cos(a),r*.62*sin(a),h*uni(.81,1.04)),(-r*.41*sin(a),r*.41*cos(a),.05),rand.choice(cores))
arb('Juazeiro',6.23,3.18,['45672a','6f9233','98ac43','668834'],8)
arb('Umbu',5.74,3.38,['647c29','98a747','81943a','5f842a'],7)
arb('Algaroba',6.87,3.04,['587034','598155','779253'],6)
model('Palma')
block(0,0,2.85,.37,.37,5.88)
for i in range(24):
    r=.221-.0034*i
    tube((.123*sin(i*.175),0,i*.252-.125),(.123*sin((i+1)*.175),0,i*.252+.135),r,'@#MI5_Madeira:b4a487',7,r*.88)
for i in range(18):
    a=i*2.3999;c=rand.choice(['547d25','839b2f','427738','6d9e31']);d=uni(1.82,3.35);f=uni(-1.42,1.74)
    Q=(-.1,0,5.91)
    for j in range(5):
        t=(j+1)/5;B=(t*d*cos(a),t*d*sin(a),5.96+3.74*t*(1-t)+f*t)
        tube(Q,B,.037,lime,4,.023)
        folha(Q,B,(-.62*sin(a),.62*cos(a),-.04),c,1,j*.2,t)
        Q=B
for j in range(8):ball(.33*cos(j),.33*sin(j),5.83,.156,.161,.209,'999039',6,3)
for k in ['Mandacaru','XiqueXique']:
    model(k);h=2.91 if k=='Mandacaru' else 1.14
    pole(0,0,-.1,h,.133,'578349',9,.085)
    for i in range(6):
        a=i*2.39;u,v=cos(a),sin(a)
        A=(0,0,h*(.142+i*.08));B=(u*.47,v*.47,A[2]+.28)
        tube(A,B,.103,'3f7238',7,.084);b=uni(.36,.79);pole(*B,b,.1,'69944e',9,.065)
        for j in range(3):pole(B[0]+.074*cos(j*2),B[1]+.074*sin(j*2),B[2],b,.013,'94ad58',4)
        ball(B[0],B[1],B[2]+b,.064,.065,.093,'df5630',6,3)
for k,h,r,n in [('Moita',1.15,.78,22),('Capim',.369,.355,9)]:
    model(k)
    for i in range(n):
        a=i*2.3999
        Q=(r*.37*cos(a),r*.37*sin(a),-.069)
        V=(r*cos(a),r*sin(a),h*uni(.56,1.21))
        folha(Q,V,(-r*.64*sin(a),r*.64*cos(a),.02),rand.choice(['769235','51662b','8f942e']) if k=='Moita' else rand.choice(['ae9a45','cbb76c','9eab44']),0 if k=='Moita' else 1)
        if i%4==0 and k=='Moita':ball(*V,.06,.065,.061,'cb4361',5,3)
save(4,['Juazeiro','Algaroba','Umbu','Palma','Mandacaru','XiqueXique','Moita','Capim'])
import numpy as np
from PIL import Image
im=Image.new('RGB',(1024,1024))
y,x=np.indices((1024,1024),dtype='f')/1024.
x=(x%0.5)*4-1
def ellipse(q,v,a,b):
    return np.clip(1.3-((q/a)**2+(v/b)**2),0,1)
f=np.zeros_like(x);pal=np.zeros_like(x)
for i in range(26):
    q=uni(-.74,.74);v=uni(.12,.9);a=uni(-1,1)
    f=np.maximum(f,ellipse((x-q)*cos(a)+(y-v)*sin(a),(y-v)*cos(a)-(x-q)*sin(a)*.33,.25,.125))
for i in range(22):
    w=np.maximum(0.,1.0-(y-.4)**2*3)
    pal=np.maximum(pal,ellipse(x/w.clip(.08),y-.018-i*.042-.088*abs(x),.94,.031))
mask=np.where(np.indices(x.shape)[1]<512,f,pal)
mask=np.maximum(mask,np.clip((.058-abs(x))*32,0,1))
Image.fromarray(np.uint8(255*np.stack((mask,.65+.31*y,.22+.74*y),2))).save(out/'TexturasFonte/T5_Folha_Mask.png')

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
orig=ler5('F86')
models['Piso']=orig['Piso']
models['Piso']['m']=['#M52_Campo']
models['Casarao']=ler5('F3')['Casarao']
select('Casarao')
for t in M['f']:
    if t[0]==5:
        t[1]={0xedb63d:0xc6aa74,0xebb444:0xc1a777,0xb6874a:0x99795c,0xe7cd88:0xc2af8a,0xa16c37:0x84694e,0xffe4a0:0xe2cba3}.get(t[1],t[1])
for p in sorted({round(t[4],2) for t in M['f'] if t[1]==0xc6aa74 and t[4]>0},reverse=True)[:1]:
    paredes(p+.025,-9,18,3.25)
model('Bau')
box(0,0,0,.79,.47,.384,D)
for i in range(5):
    z=-.155+.08*i
    for s in [-1,1]:
        box(0,s*.238,z,.805,.023,.074,'@#MI5_Madeira:'+tone('e4bb8c',uni(.81,1.18)))
        box(s*.4,0,z,.022,.475,.074,'@#MI5_Madeira:f5d4a1')
for j in range(7):box(0,.068*(j-3),.198,.8,.065,.028,'@#MI5_Madeira:efc18f')
for s in [-1,1]:
    for z in [-.182,.114,.19]:box(0,0,z,.83,.508,.039 if z!=.114 else .019,D if z!=.114 else gold)
    for x in [-.369,.369,-.21,.21]:
        box(x,s*.25,0,.048,.016,.416,D)
        box(x,0,.212,.048,.48,.012,D)
        for z in [-.16,.07,.16]:tube((x,s*.253,z),(x,s*.265,z),.009,gold,7)
    box(0,s*.261,.104,.13,.013,.15,gold)
    box(0,s*.272,.093,.061,.01,.045,D)
    box(0,s*.282,.065,.023,.019,.078,steel)
    box(s*.424,0,.001,.029,.17,.04,steel)
    box(s*.426,0,.074,.027,.23,.023,D)
slots('Bau')
model('Florada')
box(0,0,.105,3.28,.85,.21,'Cimento')
box(0,0,.219,3.14,.75,.04,'@#MI5_Terra:80564b')
for j in range(3):
 for i in range(14):
    x=(i-6.5)*.22+uni(-.065,.065);y=(j-1)*.225+uni(-.06,.06);z=uni(.43,.7)
    pole(x,y,.23,z-.23,.009,'476821',4)
    for k in range(7):
        a=k*2.4+x;h=uni(.24,z-.075);w=uni(.087,.16)
        def pt(l,b,d):return x+cos(a)*l-sin(a)*b,y+sin(a)*l+cos(a)*b,h+d
        for s in [-1,1]:
            poly([pt(0,0,0),pt(w*.45,s*.042,.067),pt(w,0,.078),pt(w*.56,0,.087)],rand.choice(['346731','648535','82a740','477723']))
    color=rand.choice(['ffbd34','ec493c','fa814d','fff5cd','e63d56']) if i%5==0 else ['ffc340','d63742','ff773b'][i//5]
    for k in range(8):
        a=k*tau/8;h=z
        poly([pt(.007,0,0),pt(.042,.023,.014),pt(.069,.018,.026),pt(.076,0,.03),pt(.069,-.018,.024),pt(.042,-.023,.01)],tone(color,uni(.88,1.12)))
    pole(x,y,z,.021,.025,'f5971a',7,.016)
slots('Florada')
model('Capim')
for i in range(42):
    x,y=rot(uni(.01,1.52),0,uni(0,360));a=uni(0,tau);w=.019;h=uni(.075,.23)
    for j in range(3):
        a+=2.11
        poly([(x-w*sin(a),y+w*cos(a),-.02),(x+w*sin(a),y-w*cos(a),-.02),(x+.54*h*cos(a),y+.54*h*sin(a),h)],'@#MI5_Grama:'+rand.choice(['c5cc78','a5b86c','eed583','879956']))
especies={'Juazeiro':('537c39',.88,1.16),'Umbu':('779441',1.18,.86),'Algaroba':('97a356',1.02,.97)}
for k,(cor,s,h) in especies.items():
    models[k]=orig[k];select(k)
    for t in M['f']:
        for i in (3,8,13):
            x,y,z=t[i:i+3]
            t[i:i+3]=[rnd(x*s+sin(z*.77)*z*.082),rnd(y*(2-s)),rnd(z*h)]
        if t[0]==1:t[1]=int(tone(cor,1+sin(t[3]+t[4])*0.17),16)
models['Serras']=orig['Serras'];select('Serras')
# Mesetas com bosques irregulares, encostas expostas entre eles.
M['f']=[t for t in M['f'] if not t[0]]
for t in M['f'][::6]:
    x,y,z=t[3:6]
    if z<8 or sin(x*.032)+cos(y*.057)+uni(-1.5,1.5)<.63:continue
    for i in range(rand.randint(1,2)):
        w=uni(4,13)
        ball(x+uni(-8,8),y+uni(-8,8),z+2,w,w*uni(.68,1.26),w*uni(.55,1.4),'@#MI5_Grama:'+rand.choice(['59743c','587946','738437','365f40','768d58']),5,2)
save(52,['Piso','Bau','Capim','Casarao','Florada','Serras',*especies])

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
orig=json.loads((out/'F52.json').read_text(encoding='utf8'))
models.update(orig)
models['Piso']['m']=['#M52_Solo']
select('Casarao')
# Remove da versão experimental apenas os quatro decalques de teste que ficaram à frente do muro.
M['f']=M['f'][:-12]
for t in M['f']:
    if t[0]!=5:continue
    t[1]={0xc6aa74:0xaa967c,0xc1a777:0xb29e7f,0x99795c:0x816955,0xc2af8a:0xb5a289,0xddcba3:0xcfc5b6,0xe2cba3:0xcfc6ac}.get(t[1],t[1])
select('Serras')
M['f']=[t for t in M['f'] if t[0]==0][:17920]
for t in M['f'][::13]:
    x,y,z=t[3:6]
    if z<6 or sin(x*.024)+cos(y*.032)+uni(-1,1)<.11:continue
    for i in range(rand.randint(2,3)):
        w=uni(4,14)
        ball(x+uni(-8,8),y+uni(-8,8),z+.1,w*1.46,w*uni(.87,1.43),w*uni(.67,1.27),'@#MI5_Grama:'+rand.choice(['59743c','587946','738437','365f40','768d58']),6,2)
save(53,['Piso','Casarao','Serras'])

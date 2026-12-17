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
nomes=[]
def start(k):
    nomes.append(k);model(k)

start('Patio')
piso='@#MI5_Concreto:bea480'
box(0,0,-.26,44,54,.52,'bbac91')
block(0,0,-.26,44,54,.52)
for i in range(-10,11):
    box(2*i,0,.002,.032,54,.008,'847262')
    box(0,2*i,.004,44,.032,.009,'847262')
for s in [-1,1]:
    for y in [s*26]:
        box(0,y,.72,43,.38,1.44,iv)
        box(0,y,1.45,43,.47,.14,red)
        block(0,y,2,43,.47,4)
    box(s*21,0,1.05,.43,52,2.1,'b59370')
    block(s*21,0,2,.48,52,4)
    box(s*21,0,2.13,.51,52,.14,red)
    for i in range(-6,7):
        y=i*4
        pole(s*20.7,y,0,4,.116,wood)
        pole(s*17,y,0,3.2,.117,wood)
        block(s*17,y,1.65,.25,.25,3.3)
        for j in range(10):
            x=s*(16.8+j*.415)
            box(x,y,3.21+.088*j,.46,4,.15,'b75631' if j%2 else 'c2693b')
        if i%2==0:
            x=s*19.
            pole(x,y,0,4.1,.184,wood)
            for j in range(4):ball(x+sin(j*1.5)*1.76,y+cos(j*1.5)*1.76,5.7+j*.43,2.2,2.41,2.04,rand.choice(['607639','4e6839','889240']),9,5)
for i in range(-5,6):
    y=i*3.
    box(14,y,1.24,.14,1.44,1.83,'202f40')
    box(14,y,.32,.18,.19,.64,wood)
    block(14,y,1.07,.23,1.47,2.14)
    for j in range(5):
        x=13.915-j*.018
        tube((x,y,1.37),(x-.02,y,1.37),.646-.134*j,[iv,red,iv,red,gold][j],24)
    box(2.6,y,.011,.083,2.86,.015,gold)
    box(-8,y,.011,.083,2.86,.015,iv)
for x in [-18.,16.]:
    tube((x,-25,5.6),(x,25,5.6),.025,wood)
    for i in range(-32,33):
        y=.74*i
        poly([(x,y-.31,5.6),(x,y+.31,5.6),(x-.04,y,5.)],[red,blue,gold,green][i%4])
slots('Patio')
save(607,nomes)

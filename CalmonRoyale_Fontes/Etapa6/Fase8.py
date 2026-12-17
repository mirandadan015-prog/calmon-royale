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
def metal(c):return '@#MI5_Metal:'+c

start('Viacao')
# Frente no +X, portas no lado direito e bagageiros inferiores.
box(0,0,1.51,11.68,2.48,2.36,iv)
box(0,0,2.53,11.54,2.43,1.32,glass)
box(0,0,3.18,11.45,2.39,.21,iv)
box(0,0,3.33,6.2,1.82,.24,'b4c0bd')
box(0,0,.58,11.82,2.52,.35,blue)
for s in [-1,1]:
    for j in range(10):
        x=j*1.07-5
        box(x,1.25*s,2.45,1.007,.032,1.1,glass)
        box(x+.33,1.27*s,2.46,.212,.018,1.03,'416178')
        box(x,1.26*s,.999,1.016,.024,.64,metal('4b6a78'))
        box(x,1.28*s,1.24,.195,.05,.043,steel)
    for z,c in [(1.4,blue),(1.57,gold),(1.72,red)]:box(0,s*1.27,z,11.6,.045,.129,c)
    for x in [-4.13,-2.95,3.58]:
        tube((x,s*1.05,.55),(x,s*1.31,.55),.552,'1c2022',24)
        tube((x,s*1.31,.55),(x,s*1.33,.55),.31,steel,18)
        tube((x,s*1.33,.55),(x,s*1.35,.55),.165,'455460',12)
    box(5.839,s*.606,2.151,.068,1.16,1.55,glass)
    box(5.854,s*.856,.882,.107,.54,.193,'f9e9bb')
    box(-5.855,s*1.09,.96,.086,.21,.647,red)
    tube((5.51,s*1.23,2.88),(6.18,s*1.52,2.66),.05,steel)
    box(6.14,s*1.52,2.47,.185,.21,.57,blue)
    box(4.98,s*1.31,1.54,1.1,.079,2.48,'182431')
    for j in range(4):box(4.98,s*1.37,.39+j*.22,1.01,.12,.059,'918a76')
block(0,0,1.77,11.67,2.46,2.87)
slots('Viacao')
start('Guiche')
box(0,0,.57,4.4,.78,1.14,blue)
box(0,0,1.15,4.53,.91,.1,wood)
block(0,0,1.4,4.47,.81,2.8)
for x in [-2.11,0,2.11]:
    box(x,0,1.92,.1,.12,1.69,iv)
for x in [-1,1]:
    box(x,0,2.11,2.01,.07,.82,glass)
    box(x,-.145,1.465,.55,.21,.37,'27363d')
    box(x,.401,1.22,.501,.18,.035,iv)
    box(x,.301,1.83,.46,.053,.33,gold)
    for s in [-1,1]:box(x+.177*s,.333,1.83,.025,.01,.279,red)
    for s in range(5):box(x+.039*s-.08,.333,1.82,.014,.019,.145,'2a3640')
box(0,0,2.63,4.61,.61,.317,red)
for j in range(5):box(0,.32,2.52+j*.044,4.42,.021,.017,gold)
slots('Guiche')
start('Mala')
box(0,0,.38,.376,.268,.583,'a65c33')
for i in [-1,1]:
    box(i*.136,0,.38,.039,.287,.61,wood)
    tube((i*.116,0,.652),(i*.116,0,.89),.012,steel)
    tube((i*.13,-.07,.068),(i*.13,.07,.068),.067,'201c1c')
box(0,0,.9,.29,.058,.036,wood)
slots('Mala')
nomes.append('Rodoviaria')
models['Rodoviaria']=json.loads((out/'F603.json').read_text(encoding='utf8'))['Rodoviaria']
select('Rodoviaria')
def fundo(v):return all(abs(y+10)<.17 for y in v[4::5]) and all(abs(x)==12 for x in v[3::5])
M['f']=[v for v in M['f'] if not fundo(v)]
M['b'].pop(1)
for x,w in [(-5.45,13.1),(8.05,7.9)]:
    box(x,-10,1.945,w,.32,3.59,iv);block(x,-10,1.945,w,.32,3.59)
box(2.6,-10,3.27,3,.32,.92,blue);block(2.6,-10,3.27,3,.32,.92)
save(608,nomes)

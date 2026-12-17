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
def perfil(pontos,cor):
    # Anéis octogonais, caixas de roda, vincos e chanfros de lataria.
    rings=[]
    for x,w,b,h in pontos:
        q=.078
        ring=[(x,y,z) for y,z in [(-w+q,b),(w-q,b),(w,b+q),(w,h-q),(w-q,h),(-w+q,h),(-w,h-q),(-w,b+q)]]
        if rings:
            for i in range(8):poly([rings[-1][i-1],rings[-1][i],ring[i],ring[i-1]],cor)
        rings.append(ring)
    poly(rings[0],cor);poly(rings[-1][::-1],cor)
def roda(x,y,z,r=.344,a=.196):
    def eixo(dx,dy,raio,cor):
        tube((x,y+dx,z),(x,y+dy,z),raio,cor,28)
    eixo(-a/2,a/2,r,'222323')
    for s in [-1,1]:
        eixo(s*a*.49,s*a*.52,r*.72,'111818')
        eixo(s*a*.51,s*a*.53,r*.66,metal('a0a4a6'))
        eixo(s*a*.52,s*a*.54,r*.5,D)
        eixo(s*a*.53,s*a*.57,r*.196,metal('d3d2c8'))
        for j in range(7):
            t=j*tau/7
            tube((x,y+s*a*.55,z),(x+r*.62*cos(t),y+s*a*.55,z+r*.62*sin(t)),.017,steel,5)
for id0,cor in enumerate(['327892','df5934','b3aa8c']):
    start(['Compacto','Popular','Picape'][id0])
    p=metal(cor);cab=.71 if id0==2 else 1.12
    fim=-2.36 if id0==2 else (-2.1 if id0 else -1.95)
    perfil([(fim,.81,-.29,.19),(fim+.26,.895,-.34,.33),(.86,.91,-.34,.34),(1.87,.856,-.29,.223),(2.09,.78,-.26,.13)],p)
    perfil([(-cab-.42,.812,.27,.432),(-cab,.727,.295,.885-id0*.04),(.48,.7,.293,.883-id0*.04),(1.08,.815,.274,.47)],glass)
    box(-.5*(cab-.45),0,.89-id0*.04,cab+.54,1.42,.074,p)
    for s in [-1,1]:
        for x1,x2 in [(-cab-.42,-cab),(.04,.04),(1.06,.47)]:tube((x1,.83*s,.335),(x2,.697*s,.871-id0*.04),.051,p,7)
        for x in [.53,-.51]:
            box(x-.25,.906*s,.165,.19,.038,.039,steel)
            box(x-.54,.907*s,-.025,.015,.022,.54,D)
            box(x-.17,.38*s,.342,.54,.49,.15,wine)
            box(x-.37,.38*s,.474,.12,.49,.48,wine)
            box(x-.37,.38*s,.739,.12,.31,.17,D)
        tube((.81,.78*s,.386),(.78,1.02*s,.478),.038,D)
        ball(.78,1.03*s,.493,.08,.13,.068,p,10,4)
        box(2.082,.57*s,.059,.071,.36,.155,'fdf8c8')
        box(fim,.64*s,.064,.06,.275,.225,'c61d17')
        box(fim,.64*s,.139,.07,.27,.053,'ff8b25')
        box(0,.914*s,-.21,3.75,.034,.068,D)
        if id0==2:box(-1.727,.825*s,.39,1.17,.12,.27,p)
    if id0==2:
        box(-1.704,0,.353,1.18,1.55,.06,D)
        box(fim,0,.43,.08,1.65,.23,p)
    for i in range(5):box(2.098,0,.129-i*.064,.036,.72,.036,D)
    for x in [2.1,fim]:
        box(x,0,-.197,.14,1.64,.14,D);box(x+copysign(.09,x),0,-.145,.02,.45,.148,iv)
    block(0,0,.01,4.1,1.76,.62);block(-.13,0,.55,2.27,1.49,.6)
    slots(nomes[-1])
start('Roda');roda(0,0,0);slots('Roda')
start('RodaMoto');roda(0,0,0,.326,.117);slots('RodaMoto')
start('Mototaxi')
for s in [-1,1]:
    for a,b in [((-.72,.091*s,-.38),(-.18,.094*s,-.245)),((-.38,.09*s,.14),(.44,.07*s,.19)),((.45,.069*s,.38),(.72,.079*s,-.38)),((0,.08*s,-.24),(.43,.078*s,.23)),((-.64,.105*s,.16),(-.1,.084*s,-.27))]:
        tube(a,b,.04,metal('979b9e'),9)
    tube((.45,.061*s,.46),(.38,.412*s,.48),.027,D)
    tube((.39,.35*s,.47),(.44,.42*s,.67),.014,steel)
    ball(.44,.42*s,.686,.049,.074,.057,glass)
    box(-.63,s*.209,.042,.45,.14,.35,gold)
ball(.216,0,.193,.294,.221,.19,metal('e5af28'))
ball(-.334,0,.214,.47,.198,.092,'242020',14,5)
for j in range(6):box(.04,0,.022-.037*j,.3,.363,.024,steel)
tube((.5,0,.34),(.605,0,.34),.128,iv,16)
tube((-.16,.186,-.21),(-.9,.18,-.115),.069,steel,10)
box(-.793,0,.181,.087,.216,.1,red)
block(0,0,.013,1.65,.395,.62)
slots('Mototaxi')
save(604,nomes)

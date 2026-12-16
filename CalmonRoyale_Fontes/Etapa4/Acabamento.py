from pathlib import Path

# Aprimoramentos de superfície. Não alterar coordenadas ou rede viária.
exec(Path(__file__).with_name('Lugares.py').read_text(encoding='utf8'))
models=json.loads((ROOT/'Mundo.json').read_text(encoding='utf8'))['models']
L=2
M=models['Portal']
# A foto da viga já tem letreiro. Face azul limpa para receber as letras físicas do nível.
box(0,.603,6.67,13.97,.027,1.579,'448edf')
box(0,.621,7.383,13.98,.005,.071,'74bde8')
box(0,.621,5.971,13.98,.005,.07,'174681')
box(8.66,1.357,6.108,2.91,.026,.494,'296745')
for s in (-1,1):
    for j in range(3):
        for y in (-1.26,1.29):
            box(s*8.62,y*1.06,9.12-j*.081,3.29,.133,.061,'ccba91')
    for j in range(8):
        a=j*.33+1.38;X=s*(9.43+1.5*cos(a));Y=2.22+1.37*sin(a)
        pole(X,Y,0,.86,.082,'6d5327',6)
        for u in range(7):tube((X,Y,.69),(X+.41*cos(u),Y+.41*sin(u),1.2+.22*sin(1.8*u)),.089,'448539',4,.007)
M=models['Casarao']
for x in (-3.08,3.08):
    box(x,.28,6.83,1.77,.19,1.69,iv)
    photo(2,x,.412,6.83,1.56,1.72,(424,865,453,939))
    for j in range(-3,4):box(x+j*.207,.427,6.83,.038,.054,1.7,D)
    for z in (6.14,6.84,7.47):box(x,.427,z,1.47,.042,.077,D)
for i in range(12):
    a=i*tau/12
    pole(.57*cos(a),.737,8.61+.332*sin(a),.12,.074,'e7cd88',6)
tube((0,.66,8.57),(0,.738,8.57),.37,'ffe4a0',16)
tube((0,.745,8.57),(0,.76,8.57),.28,'be8133',16)
plus(0,.789,8.37,.43,'fff0ce')
for s in (-1,1):
    for i in range(24):
        x=s*(2.89+i*.55)
        box(x,10.204,.32,.341,.018,.49*abs(cos(i*2.3))+.06,'a16c37')
    for i in range(100):
        x=s*(2.89+(i%90)*.143)
        box(x,10.322,.527+.16*sin(i),.061,.01,.069,'b6874a')
    for i in range(14):pole(2.754*s,10-i*.154,.08,2.19,.037,D,5)
    box(2.72*s,10.09,1.61,.71,.66,3.28,'d1ac71')
    box(2.72*s,10.1,3.27,.94,.87,.24,iv)
arch(0,10.04,2.02,2.69,D,.13,18)
M=models['Igreja']
for x in [-4.84,4.84]:
    for v in [-.64,.64]:
        box(x+v,1.46,10.39,.58,.084,2.13,'33252a')
        for j in range(9):box(x+v,1.527,9.47+.215*j,.58,.04,.074,'643827')
for x in [-22.7,-18,-13.3,-8.6]:
    for s in (-1,1):
        box(x+s*1.08,.39,2.23,.18,.14,2.78,oak)
        box(x+s*1.08,.4,3.55,.34,.3,.2,iv)
for j in range(16):
    a=tau*j/16
    tube((1.154*cos(a),.294,7.85+1.154*sin(a)),(1.154*cos(a),.33,7.85+1.154*sin(a)),.087,['4b81c1','c78931','b14432','46815f'][j%4],6)
M=models['Rodoviaria']
for x in [-10.4,-3.66,3.66,10.4]:
    for j in [-1,1]:
        cx=x+.61*j
        for i in range(16):
            a=i*tau/16;b=a+tau/16
            tube((cx+.479*cos(a),.377,2.26+.479*sin(a)),(cx+.479*cos(b),.377,2.26+.479*sin(b)),.074,'ad2630',6)
    box(x,.251,.58,2.92,.058,.892,'2267ae')
for s in [-1,1]:
    for i in range(4):
        y=4*i-12.4
        for j in range(11):
            box(15.72*s,y+.36*j,3.69-.42*abs(1-j*.2)**2,.65,.37,.25+.81*abs(1-j*.2)**2,W)
M=models['Cruzeiro']
for j in range(12):
    z=54-4.5*j;y=j*15+8
    for n in range(25):
        box(0,y+3.006+n*.5,z-(n+1)*.18+.069,4.47,.031,.082,'bbab96')
    for s in (-1,1):
        tube((s*2.13,y+2.5,z+.89),(s*2.13,y+15,z-3.62),.06,iv)
        if j in [3,6,8]:
            box(s*4.24,y+1.2,z,.94,4.31,1.84,'e0e8db')
            for u in range(3):box(s*4.24,y+1.2,z-.33+u*.42,.953,4.37,.193,'6992be')
M=models['Praca']
# bancos de ripas e delineamento dos jardins
for x,y in [(-13,1),(12,-4),(-7,14),(7,14),(27,1),(-31,-9),(7,-19)]:
    for i in (-1,1):box(x+.79*i,y,.35,.2,.52,.55,'ad9a76')
    for j in range(5):box(x,y-.3+.13*j,.67,2.2,.11,.089,'996634')
    for j in range(3):box(x,y-.33,.96+j*.145,2.2,.17,.13,'a97035')
for x,y in [(15,11),(19,12),(23,10)]:
    for s in (-1,1):
        tube((x+s*.74,y-.8,.18),(x+s*.74,y,2.45),.068,red)
        tube((x+s*.74,y+.8,.18),(x+s*.74,y,2.45),.068,red)
    box(x,y,2.43,1.7,.145,.18,gold)
    box(x,y,.64,.84,.5,.103,green)
    for s in (-1,1):pole(x+s*.4,y,.66,1.75,.032,D,4)
# Cor do material na luz da tarde
for k,palette in [('Serras',['355738','345940','365739','40633a']),('Morro',['375c27','445f2a','4c6b31','47642c']),('Piso',['a37a4c','816838','7f7640','8f793d'])]:
    M=models[k]
    for f in M['f']:
        x,y=f[3:5]
        n=sin(x*.023+y*.015)+.64*sin(x*.067-y*.089)
        f[1]=int(tone(palette[int(min(3,max(0,2+n*1.21)))],.86+abs(n*.12)),16)
# Evitar o salto de silhueta de morros e clareiras de fundo no voo
M=models['Serras']
for j in range(1100):
    a=j*tau/1100;d=uni(710,914);x,y=d*cos(a),d*sin(a)
    if abs(x)<750 and abs(y)<750:continue
    ball(x,y,0,uni(16,63),uni(16,64),uni(9,31),'@Bioma:43602e',6,3)
for j in range(430):
    x=uni(-103,103);y=uni(-110,170);z=hill(x,y)
    if z<4 or abs(x)<5.6 or (abs(x)<14 and abs(y)<14):continue
    M=models['Morro'];ball(x,y,z+.14,uni(1.5,3.2),uni(1.5,3.2),uni(.7,2.5),rand.choice(['476639','41562b','6a7731']),5,3)
keys=['Portal','Igreja','Casarao','Rodoviaria','Praca','Cruzeiro','Serras','Morro','Piso']
with (ROOT/'Acabamento.json').open('w',encoding='utf8') as f:json.dump({k:models[k] for k in keys},f,ensure_ascii=False,separators=(',',':'),allow_nan=False)
print('Ajustes validados',[(n,len(models[n]['f'])) for n in keys])

"""Etapa 40. Marcos de jogo em metros. Somente dados e geometria instanciável."""
import math as m
import unicodedata
from collections import defaultdict

CAL, SOL, TELHA, GELO, TERRA = "FFF1D5", "E5A43C", "BD5032", "C3E1DA", "BD7551"
PEDRA, AREIA, CINZA, FERRO = "BAA48F", "E0C7A0", "817A72", "344448"
AZUL, VIDRO, MADEIRA, VERDE = "235381", "305E67", "76452D", "476839"
MATO, COPA, CORAL, AGUA, BANDEIRA = "8A9A53", "64843D", "D7634E", "56AAA1", "F8D575"
CORES = (SOL, AGUA, CORAL, CAL, GELO)
RAIO = {"igreja": 17, "mercado": 17, "feira": 15, "estadio": 63, "praca": 11, "bairro": 7.4}


def _normal(s):
    return unicodedata.normalize("NFKD", str(s)).encode("ascii", "ignore").decode().lower().replace("_", " ")


def _tipo(p):
    txt = _normal(f"{p.nome} {p.tipo}")
    for tipo, opcoes in (
        ("igreja", ("matriz", "imaculada conceicao")),
        ("estadio", ("estadio", "joao liberato", "stadium")),
        ("feira", ("feira", "fairground")),
        ("mercado", ("mercado municipal", "mercado publico", "marketplace")),
        ("praca", ("praca", "ruy barbosa", "rui barbosa", "square")),
    ):
        if any(item in txt for item in opcoes):
            return tipo
    if _normal(p.tipo) in ("mercado", "market"):
        return "mercado"
    return "bairro"


def _dist_seg(x, y, a, b):
    dx, dy = b[0]-a[0], b[1]-a[1]
    t = min(1, max(0, ((x-a[0])*dx+(y-a[1])*dy) / max(1e-12, dx*dx+dy*dy)))
    px, py = a[0]+t*dx-x, a[1]+t*dy-y
    return m.hypot(px, py), m.degrees(m.atan2(-px, py))


class _Vias:
    """Distância ao limite da calçada e direção da frente de cada fachada."""
    def __init__(self, d):
        self.grade = defaultdict(list)
        for rua in d.ruas:
            w = rua.largura*.5 + 1.5
            for a, b in zip(rua.pts, rua.pts[1:]):
                for i in range(m.floor((min(a[0],b[0])-w)/32), m.floor((max(a[0],b[0])+w)/32)+1):
                    for j in range(m.floor((min(a[1],b[1])-w)/32), m.floor((max(a[1],b[1])+w)/32)+1):
                        self.grade[i,j].append((a,b,w))

    def via(self, x, y, r=0):
        i, j, n = m.floor(x/32), m.floor(y/32), m.ceil(r/32)
        melhor = (1e6, 0)
        for u in range(i-n,i+n+1):
            for v in range(j-n,j+n+1):
                for a,b,w in self.grade.get((u,v),()):
                    dist, yaw = _dist_seg(x,y,a,b)
                    melhor = min(melhor,(dist-w, yaw))
        return melhor


def _portal(d, vias):
    candidatos = []
    for rua in d.ruas:
        if _normal(rua.tipo) not in ("primary", "primary link"):
            continue
        for a,b in zip(rua.pts, rua.pts[1:]):
            if b[1] < a[1]:
                a,b = b,a
            t = m.dist(a,b)
            if t < 1 or a[1] >= d.centro[1] or b[1]-a[1] < t*.25:
                continue
            ux, uy = (b[0]-a[0])/t, (b[1]-a[1])/t
            passo = min(14.,t*.5)
            x,y = a[0]+ux*passo, a[1]+uy*passo
            lado = rua.largura*.5 + 3.1
            if max(abs(x),abs(y))+lado+1 > 1008:
                continue
            if all(vias.via(x+s*uy*lado, y-s*ux*lado, 2)[0] > 1.1 for s in (-1,1)):
                candidatos.append((y,x,lado,m.degrees(m.atan2(-ux,uy))))
    return min(candidatos) if candidatos else None


def _descida(d, vias):
    """Faixa contínua que desce do topo em direção à cidade e para antes de atingir uma via."""
    x,y = d.topo
    ang = m.atan2(d.centro[1]-y,d.centro[0]-x)
    melhor, rota = 0, []
    for k in (0,1,-1,2,-2,3,-3,4,-4,6,-6,8):
        a = ang+k*m.pi/8
        ux, uy = m.cos(a),m.sin(a)
        h = d.z(x+3.2*ux,y+3.2*uy)
        caminho = []
        for passo in range(9, 405):
            px,py = x+passo*.4*ux,y+passo*.4*uy
            if max(abs(px),abs(py))>1005 or vias.via(px,py,2)[0]<1.65 or m.hypot(px,py)<4:
                break
            z = d.z(px,py)
            if z-h>.25 or h-z>.28:
                break
            h=z
            caminho.append((px,py,h,m.degrees(a)))
        if len(caminho)>16:
            nota = (d.z(x,y)-h) + len(caminho)*.016 - abs(k)*.85
            if nota>melhor:
                melhor,rota = nota,caminho
    return rota


def _dentro(x,y,pts):
    ok = False
    a = pts[-1]
    for b in pts:
        if (a[1]>y)!=(b[1]>y) and x < a[0]+(y-a[1])*(b[0]-a[0])/(b[1]-a[1]):
            ok = not ok
        a=b
    return ok


def _meio(pts):
    return tuple(sum(v)/len(v) for v in zip(*pts))


def reservas(dados):
    """Reservas circulares para o loteamento e para o mobiliário. Unidades em m."""
    via = _Vias(dados)
    out = [(0.,0.,4.), (*dados.topo,5.)]
    for area in dados.areas:
        if len(area.pts) >= 3:
            c = _meio(area.pts)
            out.append((*c,max(m.dist(c,p) for p in area.pts)))
    out.extend((p.x,p.y,RAIO[_tipo(p)]) for p in dados.pontos)
    porta = _portal(dados,via)
    if porta:
        y,x,r,a = porta
        out.append((x,y,r+2))
    out.extend((x,y,4) for x,y,_,_ in _descida(dados,via)[::12])
    return out


class _Base:
    """Sistema local de um prédio. X corre pela fachada e Y aponta para a rua."""
    def __init__(self,d,c,x,y,a,larg,prof,escala=1):
        self.c, self.a, self.k = c,a,escala
        self.x, self.y = x,y
        self.u, self.v = m.cos(m.radians(a)), m.sin(m.radians(a))
        hs=[d.z(*self.xy(i*larg/4,j*prof/4)) for i in range(-2,3) for j in range(-2,3)]
        self.z=max(hs)+.08
        self.baixo=min(hs)-.28

    def xy(self,x,y):
        return self.x+self.k*(self.u*x-self.v*y),self.y+self.k*(self.v*x+self.u*y)

    def obj(self,x,y,z,w,l,h,cor,col=False,forma='caixa',dist='medio',yaw=0,roll=0,pitch=0):
        getattr(self.c,forma)(*self.xy(x,y),self.z+z*self.k,w*self.k,l*self.k,h*self.k,cor,
                             yaw=self.a+yaw,roll=roll,pitch=pitch,colisao=col,grupo=dist)

    def piso(self,w,l,cor=PEDRA,dy=0):
        h=(self.z-self.baixo)/self.k
        self.obj(0,dy,-h*.5,w,l,h,cor,True,dist='longe')

    def letreiro(self,txt,x,y,z,alt,cor=CAL):
        self.c.texto(txt,*self.xy(x,y),self.z+z*self.k,alt*self.k,cor,yaw=self.a+90)

    def telhado(self,x,y,z,w,l,cor=TELHA):
        for s in (-1,1):
            self.obj(x+s*w*.25,y,z,w*.533,l,.18,cor,dist='longe',pitch=-s*17)
        self.obj(x,y,z+w*.078,.24,l+.04,.22,cor,dist='longe')


def _igreja(b):
    q=b.obj
    b.piso(17,25)
    q(0,-2.4,4.65,14,19,9.3,CAL,True,dist='longe')
    b.telhado(0,-2.4,10.45,15.4,20)
    # Fechar o oitão sob as duas águas em ambas as faces, até a cumeeira.
    for i in range(12):
        q(0,-2.4,9.395+i*.19,14.02-i*1.236,19,.19,CAL,dist='longe')
    q(0,7.1,9.4,14.6,.65,.5,SOL,dist='longe')
    for i in range(6):
        q(0,9.6-i*.4,.085*(i+1),8.5,.414,.17*(i+1),AREIA,True)
    for s in (-1,1):
        q(s*5.4,5.6,7.3,3.6,3.8,14.6,CAL,True,dist='longe')
        for alt in (1.,9.,11.,14.65):
            q(s*5.4,5.6,alt,3.88,4.1,.32,SOL)
        for j in (-1,1):
            q(s*5.4+j*1.5,7.53,7.35,.3,.18,14.35,SOL)
        q(s*5.4,7.55,12.75,1.65,.16,2.35,FERRO)
        q(s*5.4,7.7,12.63,1.13,1.13,1.3,SOL,forma='cone')
        q(s*5.4,7.8,11.95,.27,.27,.3,SOL,forma='esfera')
        q(s*5.4,5.6,16.65,4.7,4.7,3.95,TELHA,forma='cone',dist='longe')
        q(s*5.4,5.6,18.65,.37,.37,.52,SOL,forma='esfera')
        q(s*2.03,7.23,3.5,.5,.45,5.1,SOL)
        for j in range(5):
            q(s*7.03,j*3.25-10,5,.19,1.5,4,VIDRO)
            q(s*7.05,j*3.25-10,7,1.5,1.5,.18,VIDRO,forma='cilindro',yaw=90,roll=90)
    q(0,7.22,2.97,3.55,.26,4.05,MADEIRA)
    q(0,7.17,4.92,3.55,3.55,.28,MADEIRA,forma='cilindro',roll=90)
    q(0,7.39,3.1,.07,.06,4.,SOL)
    for y,r,cor in [(7.17,2.05,SOL),(7.29,1.6,AZUL)]:
        q(0,y,8,r,r,.18,cor,forma='cilindro',roll=90)
    q(0,7.1,11.8,.19,.19,2.75,SOL,dist='longe')
    q(0,7.1,12.45,1.35,.2,.19,SOL,dist='longe')


def _mercado(b,feira):
    b.piso(22,18)
    if not feira:
        b.telhado(0,-3,6.2,23,11.5)
        for x in range(-10,11,5):
            for y in (-8,2):
                b.obj(x,y,2.35,.46,.5,4.7,SOL,True)
        b.obj(0,2,4.45,21.9,.5,1.15,AGUA,dist='longe')
        b.letreiro("MERCADO",0,2.3,4.48,.73)
    for i,x in enumerate((-8,-4,0,4,8)):
        for y in ((-4,4) if feira else (-4,5)):
            b.obj(x,y,.48,3.2,1.35,.96,MADEIRA,True)
            for s in (-1,1):
                b.obj(x+s*1.45,y,1.77,.09,.09,1.75,FERRO)
                b.obj(x+s*.76,y,1.05,1.33,1,.2,CORES[(i+s)%5])
            b.obj(x,y,2.59,3.62,2.6,.22,CORES[i],roll=8)
            b.obj(x,y+1.25,2.3,3.62,.07,.24,CAL)


def _estadio(b):
    b.piso(99,72,TERRA)
    b.obj(0,0,.03,92,55,.06,MATO)
    q=b.obj
    for s in (-1,1):
        q(s*43,0,.068,.13,51,.014,CAL)
        q(0,s*25.5,.068,86,.13,.014,CAL)
        for k in range(5):
            q(0,s*(29+k*1.45),.25*(k+1),78,1.46,.5*(k+1),AREIA if k%2 else AZUL,True,dist='longe')
        for j in (-1,1):
            q(s*43,j*3.65,1.27,.16,.16,2.54,CAL, True)
        q(s*43,0,2.53,.17,7.46,.16,CAL)
    q(0,0,.068,.14,51,.014,CAL)
    for j in range(20):
        a=j*m.pi/10
        q(8*m.cos(a),8*m.sin(a),.07,2.535,.13,.017,CAL,yaw=j*18+90)


def _bairro(b,i):
    cor=CORES[i%5]
    b.piso(10,9)
    b.obj(0,0,2.1,9.8,8.8,4.2,cor,True,dist='longe')
    b.obj(0,0,4.32,10,9,.27,CAL)
    b.obj(0,4.48,4.2,10,.23,1.2,cor)
    for x in (-3,0,3):
        b.obj(x,4.43,1.65,2.37,.11,3.13,VIDRO)
        b.obj(x,4.54,1.64,.1,.11,3.13,CAL)
    b.obj(0,4.81,3.5,10,1.23,.17,TELHA)
    b.obj(0,4.6,4.25,3.4,.09,.25,CAL)


def _pavilhao(b):
    b.piso(6.5,6.5)
    b.obj(0,0,.13,6.4,6.4,.27,CAL,True,'cilindro')
    for i in range(8):
        a=i*m.pi/4
        b.obj(2.6*m.cos(a),2.6*m.sin(a),1.85,.18,.18,3.35,MADEIRA,True,'cilindro')
    b.obj(0,0,4.52,8.4,8.4,2.15,TELHA,False,'cone','longe')
    b.obj(0,0,3.48,7.6,7.6,.19,SOL,False,'cilindro')
    b.obj(0,0,5.7,.31,.31,.4,SOL,False,'esfera')


def _arvore(b):
    q=b.obj
    q(0,0,1.8,.38,.38,3.65,MADEIRA,True,"cilindro")
    q(0,0,4.45,6.4,5.9,3.6,VERDE,False,"esfera")
    q(1.2,.7,5.2,4.6,4.6,3.5,COPA,False,"esfera")
    q(-1.4,-.6,4.86,4.2,4.7,2.9,MATO,False,"esfera")


def _banco(b):
    for s in (-1,1):
        b.obj(.7*s,0,.22,.16,.55,.44,FERRO)
    b.obj(0,0,.48,1.94,.59,.13,MADEIRA,True)
    b.obj(0,-.23,.8,1.94,.12,.48,MADEIRA,True,roll=-8)


def _poste(b):
    b.obj(0,0,2,.12,.12,4,FERRO,True,"cilindro")
    b.obj(0,0,.34,.28,.28,.69,FERRO,True,"cilindro")
    b.obj(0,0,4.15,.62,.62,.62,BANDEIRA,False,"esfera")


def _piso(d,c,x,y,w,l,cor,dz=.07):
    """Patamar curto, inclinado nos dois eixos, acompanha o nível do chão."""
    sx=(d.z(x+w/2,y)-d.z(x-w/2,y))/w
    sy=(d.z(x,y+l/2)-d.z(x,y-l/2))/l
    c.caixa(x,y,d.z(x,y)-.12+dz,w*m.hypot(1,sx),l*m.hypot(1,sy),.24,cor,
            pitch=m.degrees(m.atan(sx)),roll=-m.degrees(m.atan(sy)),grupo='medio')


def _pracas(d,c,via,livre,ocupar):
    areas=[list(a.pts) for a in d.areas if len(a.pts)>=3]
    for p in d.pontos:
        if _tipo(p)=='praca' and not any(_dentro(p.x,p.y,pol) for pol in areas):
            areas.append([(p.x+9*i,p.y+9*j) for i,j in ((-1,-1),(1,-1),(1,1),(-1,1))])
    areas.sort(key=lambda pol:m.dist(_meio(pol),d.centro))
    coreto=False
    usados=set()
    for pol in areas:
        xs,ys=zip(*pol)
        cx,cy=_meio(pol)
        # Mesmo reticulado em todas as praças. Cada peça tem um só dono.
        lado=3.
        possiveis=[]
        for i in range(m.ceil(min(xs)/lado), m.floor(max(xs)/lado)+1):
            for j in range(m.ceil(min(ys)/lado),m.floor(max(ys)/lado)+1):
                x,y=i*lado,j*lado
                if (i,j) in usados or not _dentro(x,y,pol) or via.via(x,y,2.2)[0]<2:
                    continue
                if max(abs(x),abs(y))>1006:
                    continue
                usados.add((i,j))
                cor = AREIA if (i+j)%5 else PEDRA
                _piso(d,c,x,y,lado,lado,cor)
                possiveis.append((x,y))
        if not coreto:
            for x,y in sorted(possiveis,key=lambda pt:m.dist(pt,(cx,cy))):
                if (livre(x,y,5) and all(_dentro(x+u,y+v,pol) for u in (-4,4) for v in (-4,4))):
                    _pavilhao(_Base(d,c,x,y,0,6.5,6.5))
                    ocupar(x,y,5)
                    c.contar('coretos')
                    coreto=True
                    break
        itens = [(_arvore,1.85),(_banco,1.22),(_poste,.65)]
        limite=min(21, max(3,len(possiveis)//7))
        n=0
        for x,y in sorted(possiveis,key=lambda pt:(-m.dist(pt,(cx,cy)),pt)):
            fn,r=itens[n%3]
            if not livre(x,y,r):
                continue
            a=m.degrees(m.atan2(x-cx,cy-y))
            fn(_Base(d,c,x,y,a,1,1))
            ocupar(x,y,2.85)
            n+=1
            if n>=limite:
                break
        c.contar('pracas')
        if not possiveis:
            c.avisar('Uma área de praça sem espaço para piso de 3 m exige revisão.')
    if not coreto:
        c.avisar('Sem praça com área livre suficiente para o coreto.')


def _entrada(d,c,via,ocupar,livre):
    porta=_portal(d,via)
    if not porta:
        c.avisar('Sem trecho primary seguro de entrada ao norte. Portal pendente.')
        return
    y,x,dist,a=porta
    b=_Base(d,c,x,y,a,2*dist+2,2.2)
    if not all(livre(*b.xy(s*dist,0),1.1) for s in (-1,1)):
        c.avisar('Pilar do portal em área reservada. Confira a posição de início.')
        return
    for s in (-1,1):
        px,py=b.xy(s*dist,0)
        z=d.z(px,py)-b.z-.4
        b.obj(s*dist,0,(8+z)/2,1.86,1.9,8-z,PEDRA,True,dist='longe')
        b.obj(s*dist,0,8.03,2.12,2.14,.26,AREIA,dist='longe')
        for j in range(7):
            b.obj(s*dist,-.955,1+j*.9,1.78,.05,.05,CINZA)
        ocupar(px,py,1.55)
    b.obj(0,0,6.58,dist*2-1.8,.7,1.7,AZUL,dist='longe')
    b.obj(0,0,7.43,dist*2-1.8,.79,.09,SOL,dist='longe')
    c.texto("BEM-VINDO A MIGUEL CALMON - BA",*b.xy(0,-.38),b.z+6.58,min(.82,(dist*2-2)/22),CAL,yaw=a-90)
    c.texto("MIGUEL CALMON - BA",*b.xy(0,.38),b.z+6.58,min(.87,(dist*2-2)/15),CAL,yaw=a+90)
    c.contar('portais')


def _torre(d,c,via,livre,ocupar):
    x,y=d.topo
    if not livre(x,y,3.65):
        c.avisar('A posição máxima do relevo coincide com via, início ou outro marco. Confira o topo.')
        return
    b=_Base(d,c,x,y,0,6.4,6.4)
    b.piso(6.4,6.4)
    for i in (-1,1):
        for j in (-1,1):
            b.obj(i*1.95,j*1.95,6.8,.53,.53,13.6,CINZA,True,dist='longe')
            for h in (4.3,8.6):
                b.obj(i*1.95,0,h,.34,3.94,.35,PEDRA,dist='longe')
                b.obj(0,j*1.95,h,3.94,.34,.35,PEDRA,dist='longe')
    b.obj(0,0,16,8,8,5.1,GELO,True,'cilindro','longe')
    for h in (13.56,17.16,18.52):
        b.obj(0,0,h,8.22,8.22,.31,AZUL,False,'cilindro','longe')
    b.obj(0,0,18.75,7.96,7.96,.54,CAL,False,'cone','longe')
    ocupar(x,y,4.2)
    c.contar('caixas_agua')
    rota=_descida(d,via)
    if not rota:
        c.avisar('O topo não tem faixa livre para escadaria contínua.')
    for n,(px,py,h,a) in enumerate(rota):
        if n>6 and not livre(px,py,1.6):
            break
        ang=m.radians(a)
        laterais=[d.z(px-j*m.sin(ang),py+j*m.cos(ang)) for j in (-1.5,0,1.5)]
        hi,lo=max(max(laterais)+.09,b.z-.16*(n+1)),min(laterais)-.18
        c.caixa(px,py,(lo+hi)/2,.4,3.1,hi-lo,CAL if n%15 else AREIA,yaw=a,colisao=True,grupo='longe')
        for s in (-1,1):
            c.caixa(px-s*1.49*m.sin(ang),py+s*1.49*m.cos(ang),hi+.13,.4,.12,.31,AREIA,
                    yaw=a,colisao=True,grupo='medio')
        c.contar('degraus')
    for px,py,h,a in rota[::10]:
        ocupar(px,py,2.6)


def gerar(dados,cena):
    """Pontos do JSON viram cenários fictícios. Sem nomes de prédios privados."""
    d,c=dados,cena
    via=_Vias(d)
    ocupados=[(0.,0.,3.8),*getattr(c,"reservas",())]
    def livre(x,y,r):
        return (max(abs(x),abs(y))+r<=1008 and via.via(x,y,r)[0]>=r and
                all((x-u)**2+(y-v)**2 >= (r+t)**2 for u,v,t in ocupados))
    def ocupar(x,y,r):
        ocupados.append((x,y,r))

    _entrada(d,c,via,ocupar,livre)
    _torre(d,c,via,livre,ocupar)
    tamanhos={'igreja':(17,25),'estadio':(99,72),'mercado':(22,18),'feira':(22,18),'bairro':(10,9)}
    ordem={'igreja':0,'estadio':1,'mercado':2,'feira':3,'bairro':4,'praca':5}
    simbolos=[]
    for indice,p in sorted(enumerate(d.pontos),key=lambda it:ordem[_tipo(it[1])]):
        tipo=_tipo(p)
        x,y=p.x,p.y
        c.contar('pontos')
        if tipo=='praca':
            simbolos.append((x,y))
            continue
        _,a=via.via(x,y,70)
        escolhas=(1.,.88,.75,.6,.48)
        if tipo=='bairro':
            escolhas=(1.,.8,.6,.45)
        escala=next((k for k in escolhas if livre(x,y,RAIO[tipo]*k)),0.)
        if not escala:
            simbolos.append((x,y))
            c.contar('referencias_rasas')
            c.avisar(f'Ponto {indice+1} ({tipo}) sem espaço para volume. Referência de piso sem colisão.')
            continue
        if tipo=='igreja':
            a=m.degrees(m.atan2(x-d.centro[0], d.centro[1]-y))
        b=_Base(d,c,x,y,a,*tamanhos[tipo],escala)
        if tipo=='igreja':
            _igreja(b)
        elif tipo in ('mercado','feira'):
            _mercado(b,tipo=='feira')
        elif tipo=='estadio':
            _estadio(b)
        else:
            _bairro(b,indice)
        c.contar(tipo)
        ocupar(x,y,RAIO[tipo]*escala)

    _pracas(d,c,via,livre,ocupar)
    vistos=set()
    for x,y in simbolos:
        if (x,y) not in vistos:
            vistos.add((x,y))
            # Um único mosaico por coordenada, mesmo quando há cadastros coincidentes.
            dist,_=via.via(x,y,2)
            nivel=.215 if -1.5<=dist<=0 else .11
            _piso(d,c,x,y,1.15,1.15,AZUL,nivel)
            _piso(d,c,x,y,.8,.8,SOL,nivel+.013)

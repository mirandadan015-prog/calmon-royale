"""Mobiliário urbano modular. Medidas em metros, coordenadas locais do mapa."""
from collections import defaultdict
from math import atan2, cos, degrees, floor, hypot, radians, sin
from random import Random

from .dados import Dados

CIMENTO, PEDRA, FERRO, VIDRO = "C2B197", "817569", "282F33", "435E68"
MARFIM, VINHO, MAR = "F5E4C1", "AD4635", "48858A"
FOLHAS = ("526F40", "7D9144", "93A852")
TRONCO, PNEU = "76503C", "202024"
VIA, PASSEIO = .04, .19


def _percorrer(pts, inicio, intervalo):
    """Espaça os itens pela extensão acumulada, mesmo com muitos vértices."""
    distancia = 0.
    proxima = inicio
    for (x,y), (a,b) in zip(pts,pts[1:]):
        tam = hypot(a-x,b-y)
        if tam < 1e-6:
            continue
        ux,uy = (a-x)/tam,(b-y)/tam
        while proxima < distancia+tam:
            t = proxima-distancia
            yield (x+t*ux, y+t*uy, ux, uy, proxima)
            proxima += intervalo
        distancia += tam


def _celula(x,y):
    return floor(x/16), floor(y/16)


def _quadrante(x1,y1,x2,y2,margem):
    i,j = _celula(min(x1,x2)-margem,min(y1,y2)-margem)
    k,l = _celula(max(x1,x2)+margem,max(y1,y2)+margem)
    for a in range(i,k+1):
        for b in range(j,l+1):
            yield a,b


class _Rede:
    """Índice para excluir cruzamentos, curvas fechadas e objetos muito próximos."""
    def __init__(self,dados,cena):
        self.cena = cena
        self.vias = defaultdict(list)
        self.usado = defaultdict(list)
        for indice,rua in enumerate(dados.ruas):
            s = 0.
            for (x,y),(a,b) in zip(rua.pts,rua.pts[1:]):
                tam = hypot(a-x,b-y)
                if tam < 1e-6:
                    continue
                v = indice,s,x,y,(a-x)/tam,(b-y)/tam,tam,rua.largura*.5
                for celula in _quadrante(x,y,a,b,rua.largura*.5+8):
                    self.vias[celula].append(v)
                s += tam

    def livre(self,indice,s,x,y,r,estacionando=False):
        if max(abs(x),abs(y))+r > 1008 or not self.cena.livre(x,y,r):
            return False
        celula = _celula(x,y)
        for i,d,a,b,ux,uy,tam,meia in self.vias.get(celula,()):
            t = max(0.,min(tam,(x-a)*ux+(y-b)*uy))
            dist2 = (a+t*ux-x)**2+(b+t*uy-y)**2
            if i == indice and abs(s-d-t)<12:
                # Evita que itens do passeio caiam na pista após um cotovelo.
                if not estacionando and dist2 < (meia+.23)**2:
                    return False
                continue
            if dist2 < (meia+2.2+r)**2:
                return False
        for a,b,raio in self.usado.get(celula,()):
            if (x-a)**2+(y-b)**2 < (r+raio)**2:
                return False
        return True

    def acompanha(self,indice,s,x,y,folga):
        # Descarta um ponto quando o eixo real se afasta da tangente prevista.
        for i,d,a,b,ux,uy,tam,_ in self.vias.get(_celula(x,y),()):
            if indice == i and d <= s <= d + tam:
                return hypot(a+(s-d)*ux-x,b+(s-d)*uy-y) <= folga
        return False

    def ocupar(self,x,y,r):
        for celula in _quadrante(x,y,x,y,r+3):
            self.usado[celula].append((x,y,r))


def _fio(cena,p,q):
    x,y,z = p
    dx,dy,dz = q[0]-x,q[1]-y,q[2]-z
    comprimento = hypot(dx,dy)
    if not 12 < comprimento < 40 or abs(dz) > 7:
        return
    yaw = degrees(atan2(dy,dx))
    # Dois trechos mais baixos no ponto de flecha do vão.
    for t,h in ((.25,dz*.5-.66),(.75,dz*.5+.66)):
        cena.caixa(x+dx*t,y+dy*t,z+dz*t-.33,
                   hypot(comprimento*.5,h)+.008,.033,.033,FERRO,
                   yaw=yaw,pitch=degrees(atan2(h,comprimento*.5)))
    cena.contar('vaos_de_fiacao')


def _poste(cena,x,y,z,nx,ny):
    yaw = degrees(atan2(ny,nx))
    cena.cilindro(x,y,z+3.84,.21,.21,7.94,PEDRA,grupo='medio')
    cena.caixa(x,y,z+7.50,.21,1.07,.15,FERRO,yaw=yaw,grupo='medio')
    cena.caixa(x+.57*nx,y+.57*ny,z+5.92,1.30,.09,.095,FERRO,yaw=yaw,pitch=13.)
    cena.caixa(x+1.23*nx,y+1.23*ny,z+6.04,.51,.29,.13,MARFIM,yaw=yaw,grupo='medio')
    cena.contar('postes')
    return x,y,z+7.64


def _arvore(cena,x,y,z,yaw,rng):
    h = rng.uniform(2.9,4.15)
    cena.cilindro(x,y,z+h*.5-.05,.26,.26,h+.25,TRONCO,grupo='medio')
    ang = radians(yaw)
    # Copa achatada, mais larga na direção da rua. Mantém a calçada livre.
    for offset,subida,cor in ((-.58,0,FOLHAS[0]),(.55,.18,FOLHAS[1]),(-.08,.83,FOLHAS[2])):
        cena.esfera(x+offset*cos(ang),y+offset*sin(ang),z+h+subida,
                    rng.uniform(2.3,2.95),2.19,1.88,cor,yaw=yaw,grupo='medio')
    cena.contar('arvores_de_rua')


def _carro(dados,cena,x,y,ux,uy,rng):
    # Ajusta os dois eixos à inclinação média nos pontos de contato dos pneus.
    rodas = [(a,b,dados.z(x+ux*a-uy*b, y+uy*a+ux*b)+VIA)
             for a in (-1.31,1.31) for b in (-.75,.75)]
    z = sum(h for _,_,h in rodas)*.25
    sx = sum(a*(h-z) for a,_,h in rodas)/(4*1.31**2)
    sy = sum(b*(h-z) for _,b,h in rodas)/(4*.75**2)
    if max(abs(sx),abs(sy))>.15 or max(abs(z+a*sx+b*sy-h) for a,b,h in rodas)>.07:
        return False
    yaw = degrees(atan2(uy,ux))
    pitch = degrees(atan2(sx,1))
    roll = -degrees(atan2(sy,1))
    cor = rng.choice((MARFIM,MAR,VINHO,CIMENTO,PEDRA))

    def peca(a,b,c,dx,dy,dz,tinta,col=False):
        cena.caixa(x+a*ux-b*uy,y+a*uy+b*ux,z+c+a*sx+b*sy,dx,dy,dz,tinta,
                   yaw=yaw,pitch=pitch,roll=roll,colisao=col,grupo='medio' if col else 'perto')
    peca(0,0,.59,4.02,1.65,.60,cor,True)
    peca(-.17,0,1.12,2.28,1.42,.51,VIDRO,True)
    peca(-.17,0,1.40,2.20,1.47,.10,cor)
    peca(-.23,0,1.11,.12,1.45,.48,cor)
    for lado in (-1,1):
        peca(2.01,lado*.52,.69,.05,.41,.13,MARFIM)
        peca(-2.01,lado*.52,.71,.05,.35,.14,VINHO)
    for a,b,h in rodas:
        cena.cilindro(x+ux*a-uy*b,y+uy*a+ux*b,h+.30,.62,.62,.21,PNEU,yaw=yaw,roll=90.)
    cena.contar('carros')
    return True


def _muro(dados,cena,fachada):
    x,y,yaw,w,recuo = fachada
    if recuo < .70 or w < 5 or hypot(x-dados.centro[0],y-dados.centro[1]) < 285:
        return
    ang = radians(yaw)
    ux,uy = cos(ang),sin(ang)
    x += uy*(recuo-.15)
    y -= ux*(recuo-.15)
    if not cena.livre(x,y,w*.5) or max(abs(x),abs(y))+w*.5 > 1008:
        return
    # Vão aberto para a rua. O portão de correr permanece recolhido.
    # A porta usa a mesma convenção de casas._montar. O vão de 2,36m deixa
    # livre inclusive o acesso mais largo de um sobrado comercial.
    porta = -(w-.012)*.22
    esq,dir = porta-1.275,porta+1.275
    for inicio,fim,pilar in ((-w*.5+.05,esq,esq),(dir,w*.5-.05,dir)):
        comprimento = fim-inicio
        if comprimento > .14:
            meio = (inicio+fim)*.5
            a,b = x+ux*meio,y+uy*meio
            z = dados.z(a,b)
            cena.caixa(a,b,z+.33,comprimento,.15,.87,CIMENTO,yaw=yaw)
            cena.caixa(a,b,z+.80,comprimento+.025,.185,.08,MARFIM,yaw=yaw)
        a,b = x+ux*pilar,y+uy*pilar
        cena.caixa(a,b,dados.z(a,b)+.48,.185,.185,1.16,PEDRA,yaw=yaw)
    comprimento = min(2.50,w*.5-dir-.23)
    meio = dir+.11+comprimento*.5
    a,b = x+ux*meio-uy*.11,y+uy*meio+ux*.11
    cena.caixa(a,b,dados.z(a,b)+.61,comprimento,.052,1.08,FERRO,yaw=yaw)
    cena.contar('muros_com_portao')


def gerar(dados: Dados,cena,fachadas):
    """Gera o mobiliário sem consultar a ordem de criação dos atores do editor."""
    rede = _Rede(dados,cena)
    for i,rua in enumerate(dados.ruas):
        if rua.tipo in ('footway','path','steps','cycleway') or rua.largura<3.:
            continue
        rng = Random(90221+i)
        lado = rng.choice((-1,1))
        meia = rua.largura*.5
        anterior = None
        for cx,cy,ux,uy,s in _percorrer(rua.pts,9.,30.):
            nx,ny = uy*lado,-ux*lado
            x,y = cx-nx*(meia+.32),cy-ny*(meia+.32)
            if not rede.livre(i,s,x,y,.93):
                anterior = None
                continue
            topo = _poste(cena,x,y,dados.z(x,y)+PASSEIO,nx,ny)
            if anterior:
                p,ax,ay,bx,by = anterior
                if ax*ux+ay*uy > .96 and all(
                    rede.acompanha(i,s-30+30*t,bx+(cx-bx)*t,by+(cy-by)*t,.45)
                    for t in (.25,.5,.75)
                ):
                    _fio(cena,p,topo)
            anterior = topo,ux,uy,cx,cy
            rede.ocupar(x,y,.93)
        if rua.tipo == 'track':
            continue
        for cx,cy,ux,uy,s in _percorrer(rua.pts,15.,37.):
            x,y = cx+uy*lado*(meia+.31),cy-ux*lado*(meia+.31)
            if rede.livre(i,s,x,y,2.1):
                _arvore(cena,x,y,dados.z(x,y)+PASSEIO,degrees(atan2(uy,ux)),rng)
                rede.ocupar(x,y,2.1)
        for cx,cy,ux,uy,s in _percorrer(rua.pts,23.,65.):
            x,y = cx-uy*lado*(meia+.34),cy+ux*lado*(meia+.34)
            if rede.livre(i,s,x,y,.65):
                z = dados.z(x,y)+PASSEIO
                cena.cilindro(x,y,z+.42,.44,.44,.87,MAR)
                cena.cilindro(x,y,z+.87,.48,.48,.08,FERRO)
                cena.contar('lixeiras')
                rede.ocupar(x,y,.65)
        if rua.largura >= 7.5:
            for cx,cy,ux,uy,s in _percorrer(rua.pts,18.,62.):
                sinal = rng.choice((-1,1))
                x,y = cx-uy*sinal*(meia-1.20),cy+ux*sinal*(meia-1.20)
                if not rede.livre(i,s,x,y,2.8,estacionando=True):
                    continue
                if not all(rede.acompanha(i,s+t,cx+t*ux,cy+t*uy,.18)
                           for t in (-2.1,2.1)):
                    continue
                if _carro(dados,cena,x,y,ux*sinal,uy*sinal,rng):
                    rede.ocupar(x,y,2.8)
    rng = Random(58392)
    for fachada in fachadas:
        if rng.random() < .35:
            _muro(dados,cena,fachada)

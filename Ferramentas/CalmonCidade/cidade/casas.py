"""Etapa 30. Metros em XY, origem da fachada no centro da face da rua.

O ciclo positivo do grafo planar tem o interior à esquerda em coordenadas
cartesianas. Como Y cresce para sul no mapa, é horário quando visto na planta.
"""
from collections import defaultdict
from dataclasses import dataclass
from math import atan2, cos, degrees, floor, hypot, sin, radians
from random import Random

SEMENTE = 137061
PALETA = ('E5A43C','428EB8','56AAA1','E6868F','FFF1D5','D7634E','96B859','EA9856')
CAL, VIDRO, MADEIRA, BASE = 'FFF1D5', '305E67', '76452D', 'BAA48F'
TELHA, CUME, ACO = 'BD5032', 'E28051', '98A09F'


def _grade(x, y, rx, ry):
    for i in range(floor((x-rx)/25), floor((x+rx)/25)+1):
        for j in range(floor((y-ry)/25), floor((y+ry)/25)+1):
            yield i, j


def _rede(ruas):
    # Partes curtas até em vias que trazem apenas dois pontos distantes.
    trechos, cortes = [], []
    indice = defaultdict(list)
    for rua in ruas:
        for a,b in zip(rua.pts, rua.pts[1:]):
            dx,dy = b[0]-a[0], b[1]-a[1]
            if hypot(dx,dy) < .01:
                continue
            n = 1 + int(hypot(dx,dy)/40)
            for k in range(n):
                x,y = a[0]+k*dx/n, a[1]+k*dy/n
                u,v = dx/n, dy/n
                i = len(trechos)
                trechos.append((x,y,u,v,rua.largura/2+1.5))
                cortes.append([(0.,(x,y)),(1.,(x+u,y+v))])
                for chave in _grade(x+u/2,y+v/2,abs(u)/2+.08,abs(v)/2+.08):
                    indice[chave].append(i)
    pares = set()
    for lista in indice.values():
        for k,i in enumerate(lista):
            for j in lista[:k]:
                if (i,j) in pares:
                    continue
                pares.add((i,j))
                x,y,u,v,_ = trechos[i]
                a,b,p,q,_ = trechos[j]
                det = u*q-v*p
                if abs(det)>1.e-9:
                    t = ((a-x)*q-(b-y)*p)/det
                    s = ((a-x)*v-(b-y)*u)/det
                    if 0 <= t <= 1 and 0 <= s <= 1:
                        ponto = (x+t*u, y+t*v)
                        cortes[i].append((t,ponto))
                        cortes[j].append((s,ponto))
                        continue
                # Entroncamentos em T, inclusive extremidades de sobreposições.
                for r,h in [(i,j),(j,i)]:
                    x,y,u,v,_ = trechos[r]
                    for _,(a,b) in cortes[h][:2]:
                        t = ((a-x)*u+(b-y)*v)/(u*u+v*v)
                        if 0 < t < 1 and hypot(x+t*u-a,y+t*v-b) < .025:
                            cortes[r].append((t,(a,b)))
    grafo = defaultdict(dict)
    for trecho, subdiv in zip(trechos,cortes):
        pts = [(round(x,2),round(y,2)) for _,(x,y) in sorted(subdiv)]
        for a,b in zip(pts,pts[1:]):
            if a!=b:
                grafo[a][b] = grafo[b][a] = max(trecho[4],grafo[a].get(b,0.))
    return grafo, trechos


def _faces(grafo):
    # Remova pontas soltas do contorno, mas mantenha-as na verificação de recuo.
    fila = [p for p in grafo if len(grafo[p])<2]
    while fila:
        p = fila.pop()
        for q in grafo.pop(p):
            del grafo[q][p]
            if len(grafo[q]) == 1:
                fila.append(q)
    proxima = {}
    for b, vizinhos in grafo.items():
        ordem = sorted(vizinhos,key=lambda c: atan2(c[1]-b[1],c[0]-b[0]))
        for k,a in enumerate(ordem):
            proxima[a,b] = ordem[k-1]
    for a,b in sorted(proxima):
        if (a,b) not in proxima:
            continue
        rua, area2 = [], 0.
        while (a,b) in proxima:
            area2 += a[0]*b[1]-a[1]*b[0]
            rua.append((a,b,grafo[a][b]))
            a,b = b,proxima.pop((a,b))
        if area2 > 1:
            yield rua


def _unidade(a,b):
    u,v = b[0]-a[0], b[1]-a[1]
    l = hypot(u,v)
    return u/l,v/l,l


def _frentes(ciclo):
    # Iniciar numa esquina evita partir uma frente reta no fechamento.
    direcoes = [_unidade(a,b)[:2] for a,b,_ in ciclo]
    def curva(i):
        a,b = direcoes[i-1]
        c,d = direcoes[i]
        return a*c+b*d
    k = min(range(len(ciclo)),key=curva)
    frentes = []
    for a,b,r in ciclo[k:]+ciclo[:k]:
        if frentes:
            p,q,s = frentes[-1]
            ux,uy,_ = _unidade(p,q)
            vx,vy,l = _unidade(a,b)
            if abs(s-r)<.01 and ux*vx+uy*vy>.9995 and abs(ux*vy-uy*vx)*l<.07:
                frentes[-1] = (p,b,max(r,s))
                continue
        frentes.append((a,b,r))
    return [(*a,*_unidade(a,b),r) for a,b,r in frentes]


def _perto_via(caixa, trecho):
    # Teste de segmento contra os dois intervalos locais dilatados pela calçada.
    cx,cy,u,v,h,k = caixa
    x,y,dx,dy,r = trecho
    x -= cx
    y -= cy
    baixo,alto = 0.,1.
    for a,b,limite in [(x*u+y*v,dx*u+dy*v,h+r),(-x*v+y*u,-dx*v+dy*u,k+r)]:
        if abs(b)<1.e-9:
            if abs(a)>limite:
                return False
            continue
        i,j = (-limite-a)/b,(limite-a)/b
        baixo,alto = max(baixo,min(i,j)),min(alto,max(i,j))
        if baixo>alto:
            return False
    return True


def _sobrepoe(a,b):
    x,y,u,v,h,k = a
    X,Y,U,V,H,K = b
    dx,dy = X-x,Y-y
    c,s = abs(u*U+v*V),abs(u*V-v*U)
    return (abs(dx*u+dy*v)<h+H*c+K*s-.001 and abs(-dx*v+dy*u)<k+K*c+H*s-.001 and
            abs(dx*U+dy*V)<H+h*c+k*s-.001 and abs(-dx*V+dy*U)<K+k*c+h*s-.001)


@dataclass
class Lote:
    x: float
    y: float
    yaw: float
    largura: float
    recuo: float
    fundo: float
    piso: float
    baixo: float
    acessivel: bool

    def fachada(self):
        return self.x,self.y,self.yaw,self.largura,self.recuo


def _lotes(dados,cena):
    grafo,trechos = _rede(dados.ruas)
    vias = defaultdict(list)
    casas = defaultdict(list)
    for i,(x,y,u,v,r) in enumerate(trechos):
        for chave in _grade(x+u/2,y+v/2,abs(u)/2+r,abs(v)/2+r):
            vias[chave].append(i)
    rng = Random(SEMENTE)
    lotes = []
    total = 0
    for ciclo in _faces(grafo):
        total += 1
        frentes = _frentes(ciclo)
        for i,(x,y,u,v,l,r) in enumerate(frentes):
            if l < 5:
                continue
            recuo = rng.uniform(.4,.95)
            def margem(vizinha):
                _,_,a,b,_,s = vizinha
                curva = abs(a*v-b*u)
                if curva<.2:
                    return 0.
                return max(0., (s+(u*a+v*b)*(r+recuo))/curva + .15)
            inicio = margem(frentes[i-1])
            livre = l - inicio - margem(frentes[(i+1)%len(frentes)])
            if livre < 5:
                continue
            n = max(1,min(int(livre/5),round(livre/6.4)))
            w = min(8.,livre/n)
            inicio += (livre-n*w)/2
            for j in range(n):
                t = inicio + (j+.5)*w
                fx,fy = x+u*t-v*(r+recuo),y+v*t+u*(r+recuo)
                for d in (rng.uniform(8.4,15.),8.):
                    cx,cy = fx-v*d/2,fy+u*d/2
                    rx,ry = (abs(u)*w+abs(v)*d)/2,(abs(v)*w+abs(u)*d)/2
                    if max(abs(cx)+rx,abs(cy)+ry)>1007.75 or not cena.livre(cx,cy,hypot(w,d)/2):
                        continue
                    grade = list(_grade(cx,cy,rx,ry))
                    caixa = (cx,cy,u,v,w/2,d/2)
                    if any(_sobrepoe(caixa,outra) for chave in grade for outra in casas[chave]):
                        continue
                    if any(_perto_via(caixa,trechos[g]) for g in {g for chave in grade for g in vias[chave]}):
                        continue
                    def altura(a,b):
                        return dados.z(fx+a*u-b*v,fy+a*v+b*u)
                    amostras = [altura(a,b) for a in (-w/2,0,w/2) for b in (0,d/2,d)]
                    if max(amostras)-min(amostras)>2.:
                        continue
                    piso = max(amostras)+.10
                    # Limite a altura da soleira e evite o relevo entrando no cômodo.
                    acesso = piso-altura(-w*.22,-.1)<.38
                    if acesso:
                        topo = max(altura(a-w/2,b) for a in range(int(w)+1) for b in range(int(d)+1))
                        piso = max(piso,topo+.05)
                        acesso = piso-altura(-w*.22,-.1)<.38
                    lotes.append(Lote(fx,fy,degrees(atan2(v,u)),w,recuo,d,piso,min(amostras)-.20,acesso))
                    for chave in grade:
                        casas[chave].append(caixa)
                    break
    return lotes,total


def fachadas(dados,cena):
    """Mesmos lotes para muros, sem emitir peças."""
    return [l.fachada() for l in _lotes(dados,cena)[0]]


def _montar(cena,l,rng,aberta,sobrado,loja,placa=False):
    u,v = cos(radians(l.yaw)),sin(radians(l.yaw))
    w,d = l.largura-.012,l.fundo
    h = rng.uniform(3.2,4.)
    altura = h*(2 if sobrado else 1)
    tom = rng.choice(PALETA)
    detalhe = CAL if tom!=CAL else rng.choice((TELHA, VIDRO))
    def bloco(x,y,z,a,b,c,cor,col=False,grupo='longe',roll=0):
        cena.caixa(l.x+x*u-y*v,l.y+x*v+y*u,l.piso+z,a,b,c,cor,
                   yaw=l.yaw,roll=roll,colisao=col,grupo=grupo)

    base = l.piso-l.baixo
    porta = -w*.22
    largura = 2.28 if loja else 1.40
    if aberta:
        bloco(0,d/2,-base/2,w,d,base,BASE,True)
        for sinal in (-1,1):
            bloco(sinal*(w/2-.09),d/2+.09,altura/2,.18,d-.18,altura,tom,True)
            a = w/2-largura/2-sinal*porta
            bloco(sinal*(w/2-a/2),.09,1.2,a,.18,2.4,tom,True)
        bloco(0,.09,(altura+2.4)/2,w,.18,altura-2.4,tom,True)
        bloco(0,d-.09,altura/2,w-.36,.18,altura,tom,True)
        bloco(0,d/2,h-.09,w-.36,d-.36,.18,BASE,True)
        if sobrado:
            bloco(0,d/2,altura-.07,w-.36,d-.36,.14,BASE,True)
    else:
        bloco(0,d/2,(altura-base)/2,w,d,altura+base,tom,True)
        bloco(porta,-.048,1.2,largura,.10,2.40,ACO if loja else MADEIRA,False,'medio')
        if loja:
            for j in range(1,4):
                bloco(porta,-.102,j*.56,largura,.025,.035,VIDRO,False,'perto')
    # Os vãos e molduras ficam sempre fora da passagem da porta.
    bloco(porta,-.07,2.47,largura+.20,.16,.14,detalhe,False,'medio')
    def janela(x,z):
        bloco(x,-.048,z,1.24,.10,1.34,detalhe,False,'medio')
        bloco(x,-.106,z,1.06,.045,1.19,VIDRO,False,'medio')
        bloco(x,-.16,z-.64,1.36,.23,.085,CAL,False,'perto')
    janela(.22*w,1.55)
    # Vitrô traseiro com moldura, visível a partir dos pátios.
    bloco(0,d+.036,1.76,1.58,.08,1.08,CAL,False,'medio')
    bloco(0,d+.082,1.76,1.38,.044,.88,VIDRO,False,'medio')
    bloco(.22*w,-.14,1.55,.055,.045,1.19,CAL,False,'perto')
    if sobrado:
        for lado in (-1,1):
            janela(lado*w*.22,h+1.57)
        bloco(0,-.11,h,w,.24,.15,detalhe,False,'medio')
    if loja:
        bloco(0,-.46,2.67,w-.1,1.,.11,detalhe,False,'medio',-8.)
        bloco(0,-.11,3.08,w-.35,.20,.53,VIDRO,False,'medio')
        if placa:
            legenda = rng.choice(('FEIRA','CAFÉ','BAZAR','SORVETES','PADARIA'))
            cena.texto(legenda,l.x+.23*v,l.y-.23*u,l.piso+3.08,.31,CAL,yaw=l.yaw-90.)
    if loja or rng.random()<.42:
        bloco(0,d/2,altura+.055,w,d,.11,BASE,True)
        bloco(0,.09,altura+.29,w,.18,.58,tom)
        bloco(0,.03,altura+.60,w,.34,.10,detalhe,False,'medio')
    else:
        # Duas águas com caimento para a rua e o quintal, cumeeira de barro.
        subida = d*.105
        angulo = atan2(subida,d/2)
        meia_agua = hypot(d/2,subida)
        esp = (subida+.03)/cos(angulo)
        for lado in (-1,1):
            # As duas empenas seguem o intradorso do telhado sem degraus.
            # A folga evita a cintilação das superfícies no encontro das águas.
            y = d/2+lado*(d/4-sin(angulo)*esp/2)
            for sinal in (-1,1):
                bloco(sinal*(w/2-.10+.005*lado),y,altura-.015,.155,meia_agua,
                      esp,tom,roll=lado*degrees(angulo))
            bloco(0,d/2+lado*d/4,altura+subida/2,w,meia_agua+.08,.13,
                  TELHA,True,roll=lado*degrees(angulo))
        bloco(0,d/2,altura+subida+.048,w,.22,.17,CUME,False,'medio')


def gerar(dados,cena):
    lotes,quadras = _lotes(dados,cena)
    rng = Random(SEMENTE+1)
    candidatos = [i for i,l in enumerate(lotes) if l.acessivel]
    meta = round(len(lotes)*.15)
    abertas = set(rng.sample(candidatos,min(meta,len(candidatos))))
    altos = set(rng.sample(range(len(lotes)),round(len(lotes)/8)))
    centro = {i for i,l in enumerate(lotes)
              if hypot(l.x-dados.centro[0],l.y-dados.centro[1])<=250.}
    comerciais = {i for i in range(len(lotes)) if rng.random() < (.53 if i in centro else .07)}
    lojas = len(comerciais)
    alvos = sorted(centro & comerciais)
    placas = set(rng.sample(alvos,min(10,len(alvos))))
    for i,l in enumerate(lotes):
        _montar(cena,l,rng,i in abertas,i in altos,i in comerciais,i in placas)
    for nome,n in [('quarteiroes',quadras),('casas',len(lotes)),('acessiveis',len(abertas)),
                   ('sobrados',len(altos)),('comercios',lojas)]:
        cena.contar(nome,n)
    if not lotes:
        cena.avisar('Não há lotes viáveis. Confira os cruzamentos e os recuos das ruas.')
    if len(abertas)<meta:
        cena.avisar('Poucos lotes com soleira acessível no relevo. Revise os desníveis.')
    return [l.fachada() for l in lotes]

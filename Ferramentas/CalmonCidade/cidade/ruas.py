"""Faixas em metros. Resolve o encontro de perfis no plano antes de gerar malha."""
from collections import defaultdict
from dataclasses import dataclass
from math import ceil, floor, hypot, isfinite, tan, atan2

LIMITE = 1008.
PASSEIO = 1.50
GUIA = .17
PASSO = 3.5
CELULA = 28.
CORES = dict(asfalto="54575B", pedra="998A78", terra="B3734C", calcada="CEBDA3",
             meiofio="E0D5B9", tinta="EBB94A")
TIPOS = ("motorway", "trunk", "primary", "secondary", "tertiary")
TERRA = ("track", "path", "dirt", "terra", "trilha", "unpaved")


def _pavimento(tipo):
    chave = str(tipo).strip().casefold().split("_link")[0]
    if chave in TIPOS:
        return "asfalto", TIPOS.index(chave)
    if chave in TERRA:
        return "terra", 9
    return "pedra", 6


@dataclass
class _Trecho:
    via: int
    indice: int
    origem: tuple
    u: tuple
    comp: float
    meia: float
    material: str
    classe: int
    inicio: float = 0.
    fim: float = 0.
    camada: float = 0.

    def xy(self, t, lateral=0.):
        a, b = self.origem
        x, y = self.u
        return a+x*t-y*lateral, b+y*t+x*lateral

    def celulas(self):
        a, b = self.origem
        c, d = self.xy(self.comp)
        r = (self.meia + PASSEIO)*1.5
        for i in range(floor((min(a,c)-r)/CELULA), floor((max(a,c)+r)/CELULA)+1):
            for j in range(floor((min(b,d)-r)/CELULA), floor((max(b,d)+r)/CELULA)+1):
                yield i, j

    def prioridade(self):
        # Uma continuação longa é preferível a uma via de acesso no encontro em T.
        return self.classe, -self.meia, -self.comp, self.via, self.indice


def _curva(pts):
    """Arredonda quinas por um trecho quadrático curto. Mantém os dois extremos."""
    simples = []
    for p in pts:
        if not simples or hypot(p[0]-simples[-1][0], p[1]-simples[-1][1]) > .01:
            simples.append(p)
    if len(simples) < 3:
        return simples
    r = [simples[0]]
    for a, p, b in zip(simples, simples[1:], simples[2:]):
        x, y = a[0]-p[0], a[1]-p[1]
        u, v = b[0]-p[0], b[1]-p[1]
        la, lb = hypot(x,y), hypot(u,v)
        ang = -(x*u+y*v)/(la*lb)
        if ang > .977 or ang < -.35 or min(la,lb)<4.:
            r.append(p)
            continue
        recuo = min(.24*min(la,lb), 2.4)
        for t in (0., .5, 1.):
            r.append((p[0]+recuo*((1-t)**2*x/la+t*t*u/lb),
                      p[1]+recuo*((1-t)**2*y/la+t*t*v/lb)))
    return r + [simples[-1]]


def _eixos(ruas):
    eixos = []
    for via, rua in enumerate(ruas):
        pts = _curva(rua.pts)
        if not isfinite(rua.largura) or not 0 < rua.largura <= 100.:
            raise ValueError("Confira a largura da rua " + str(via+1))
        prev = None
        for i, (a, b) in enumerate(zip(pts, pts[1:])):
            x, y = b[0]-a[0], b[1]-a[1]
            dist = hypot(x,y)
            if dist < .01:
                continue
            ux, uy = x/dist, y/dist
            atual = _Trecho(via, i, tuple(a), (ux,uy), dist, rua.largura*.5, *_pavimento(rua.tipo))
            if prev is not None:
                px, py = prev.u
                # Interseção das retas paralelas às duas tangentes. Limita pontas agudas.
                m = tan(.5*atan2(px*uy-py*ux, px*ux+py*uy))
                prev.fim = atual.inicio = max(-1.,min(1.,m))
            eixos.append(atual)
            prev = atual
    return sorted(eixos, key=_Trecho.prioridade)


def _cortar(t0, t1, valor, taxa, menor, maior):
    """Intersecta [t0,t1] com menor <= valor+taxa*t <= maior."""
    if maior < menor:
        return None
    if abs(taxa) < 1e-9:
        return (t0,t1) if menor <= valor <= maior else None
    a, b = (menor-valor)/taxa, (maior-valor)/taxa
    t0, t1 = max(t0,min(a,b)), min(t1,max(a,b))
    return (t0,t1) if t1 > t0+1e-6 else None


def _contato(a, b, lateral, margem, extra, t0, t1):
    """Intervalo de contato da faixa de a com b no referencial ortonormal de b.

    margem positiva cobre qualquer contato transversal, negativa exige cobertura
    de toda a faixa. A diferença entre os dois casos é a boca oblíqua.
    """
    x,y = a.xy(0.,lateral)
    x -= b.origem[0]
    y -= b.origem[1]
    ux,uy = b.u
    c = a.u[0]*ux + a.u[1]*uy
    s = a.u[1]*ux - a.u[0]*uy
    r = margem*abs(s)
    intervalo = _cortar(t0,t1,x*ux+y*uy,c,-r,b.comp+r)
    if intervalo:
        r = b.meia+extra+margem*abs(c)
        return _cortar(*intervalo,y*ux-x*uy,s,-r,r)
    return None


def _livre(t0, t1, cortes):
    for a,b in sorted(c for c in cortes if c):
        if a > t0+.002:
            yield t0, min(a,t1)
        t0 = max(t0,b)
        if t0 >= t1:
            return
    if t1 > t0+.002:
        yield t0,t1


def _limites(e, lateral):
    # Aparar o lado interno e estender o externo até a bissetriz.
    return -lateral*e.inicio, e.comp-lateral*e.fim


def _faixa(cena, dados, e, tipo, inicio, fim, lateral, largura, esp, topo):
    x, y = e.xy(0., lateral)
    t = _cortar(inicio, fim, x, e.u[0], -LIMITE, LIMITE)
    if t:
        t = _cortar(*t, y, e.u[1], -LIMITE, LIMITE)
    if not t or t[1]-t[0] < .01:
        return
    inicio, fim = t
    n = max(1, ceil((fim-inicio)/PASSO))
    z0 = topo-esp*.5
    def pos(t, offset):
        x,y = e.xy(t,offset)
        return x,y,dados.z(x,y)+z0

    a = pos(inicio,lateral)
    for i in range(n):
        t0 = inicio+(fim-inicio)*i/n
        t1 = inicio+(fim-inicio)*(i+1)/n
        b = pos(t1,lateral)
        # Em lombadas pronunciadas, encurtar um único vão em vez de refinar toda a via.
        tm = .5*(t0+t1)
        meio = pos(tm,lateral)
        quebre = t1-t0 > 2.4 and abs(meio[2]-.5*(a[2]+b[2])) > .055
        transversal = False
        if largura > 3.:
            l, r = pos(tm,lateral-largura*.5), pos(tm,lateral+largura*.5)
            transversal = abs(meio[2]-.5*(l[2]+r[2])) > .12
        partes = [(t0,tm,a,meio),(tm,t1,meio,b)] if quebre else [(t0,t1,a,b)]
        for ta,tb,p,q in partes:
            if transversal:
                for side in (-.25,.25):
                    s = lateral+side*largura
                    cena.faixa(tipo,pos(ta,s),pos(tb,s),largura*.5,esp,CORES[tipo],True)
            else:
                cena.faixa(tipo,p,q,largura,esp,CORES[tipo],tipo != "tinta")
        a = b


def _pista(cena, dados, e, acima):
    # Em uma curva a face externa dos dois prismas precisa alcançar a bissetriz.
    ini, fim = -e.meia*abs(e.inicio), e.comp+e.meia*abs(e.fim)
    contatos = [_contato(e,b,0,e.meia,0.,ini,fim) for b in acima]
    largos = [_contato(e,b,0,-e.meia,0.,ini,fim) for b in acima]
    def emitir(a,b,s,w):
        _faixa(cena,dados,e,e.material,a,b,s,w,.24,.04+e.camada)
    for a,b in _livre(ini,fim,largos):
        # Em cruzamento perpendicular, a largura completa já cabe no recorte.
        parciais = [(max(a,x[0]),min(b,x[1])) for x in contatos
                    if x and min(b,x[1])-max(a,x[0]) > .002]
        if not parciais:
            emitir(a,b,0,2*e.meia)
            continue
        # Só subdividir transversalmente a região de contato parcial.
        intactos = list(_livre(a,b,parciais))
        for x,y in intactos:
            emitir(x,y,0,2*e.meia)
        n = min(10, max(2,ceil(2*e.meia/.85)))
        w = 2*e.meia/n
        for ta,tb in _livre(a,b,intactos):
            for i in range(n):
                s = (i+.5)*w-e.meia
                cortes = [_contato(e,k,s,-w*.5,0.,ta,tb) for k in acima]
                for x,y in _livre(ta,tb,cortes):
                    emitir(x,y,s,w)


def _laterais(cena, dados, e, viz):
    for lado in (-1,1):
        for tipo, larg, centro in (("meiofio", GUIA, GUIA*.5),
                                   ("calcada", PASSEIO-GUIA, (PASSEIO+GUIA)*.5)):
            s = lado*(e.meia+centro)
            ini, fim = _limites(e,s)
            if fim <= ini:
                continue
            # A borda de uma rua coincidente apenas toca o passeio, sem eliminá-lo.
            cortes = [_contato(e,b,s,larg*.5-1e-5,
                                PASSEIO if b.prioridade()<e.prioridade() else 0.,ini,fim)
                      for b in viz]
            for a,b in _livre(ini,fim,cortes):
                _faixa(cena,dados,e,tipo,a,b,s,larg,.38,.19+e.camada)


def _pintura(cena, dados, e, viz):
    if e.material != "asfalto" or e.meia < 2.4:
        return
    cortes = [_contato(e,b,0.,.08,1.,0.,e.comp) for b in viz]
    for a,b in _livre(0.,e.comp,cortes):
        t = a+1.4
        while t+2.6 < b:
            # Seguir os mesmos extremos da placa subjacente para não enterrar a tinta.
            n = ceil(e.comp/PASSO)
            largura = e.comp/n
            i = floor(t/largura)
            inicio = i*largura
            fim = (i+1)*largura
            if inicio>=a and fim<=b:
                _faixa(cena,dados,e,"tinta",inicio,fim,0,.11,.015,.053+e.camada)
            t += 7.


def gerar(dados,cena):
    """Gera perfis, recortes e indicação central. Não interage com o editor."""
    eixos = _eixos(dados.ruas)
    if not eixos:
        raise ValueError("Não há eixos de rua utilizáveis para construir o pavimento.")
    grade = defaultdict(list)
    for i, e in enumerate(eixos):
        for chave in e.celulas():
            grade[chave].append(i)
    encontros = 0
    camadas = {}
    # Emissão agrupada por via para promover somente uma seção a spline.
    # O índice original em eixos conserva a prioridade dos recortes.
    for i,e in sorted(enumerate(eixos), key=lambda par:(par[1].via,par[1].indice)):
        indices = sorted({j for chave in e.celulas() for j in grade[chave] if j!=i})
        acima, viz = [], []
        usadas = set()
        for j in indices:
            b = eixos[j]
            t = _contato(e,b,0.,e.meia+PASSEIO,PASSEIO,-e.meia-PASSEIO,e.comp+e.meia+PASSEIO)
            if t:
                if j in camadas:
                    usadas.add(camadas[j])
                if b.via==e.via and abs(e.indice-b.indice)<=2:
                    continue
                viz.append(b)
                if j<i:
                    acima.append(b)
                    encontros += 1
        # Coloração local dos encontros para separar as sobras de recortes
        # oblíquos e quinas da mesma rua, mesmo em terreno inteiramente plano.
        opcoes = (0., -.008, .008, -.016, .016, -.004, .004, -.012, .012)
        livre = next((v for v in opcoes if v not in usadas), None)
        if livre is None:  # em nós muito densos, ocupar o maior vão restante
            limites = sorted(usadas | {-.02, .02})
            _, livre = max((b-a,(b+a)*.5) for a,b in zip(limites,limites[1:]))
        e.camada = camadas[i] = livre
        getattr(cena, "iniciar_rua", lambda numero: None)(e.via)
        _pista(cena,dados,e,acima)
        _laterais(cena,dados,e,viz)
        _pintura(cena,dados,e,viz)
    cena.contar("trechos viários",len(dados.ruas))
    cena.contar("encontros de perfis",encontros)

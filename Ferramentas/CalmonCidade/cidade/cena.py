"""Plano geométrico em metros. Cada célula é independente para streaming no World Partition."""
from array import array
from collections import Counter, defaultdict
from math import atan2, cos, degrees, floor, hypot, isfinite, radians, sin, sqrt
from functools import lru_cache

GRADE = 252.0
DISTANCIAS = {'perto': 90, 'medio': 205, 'longe': 440, 'via': 320}
PISOS = ('asfalto','terra','pedra','calcada')
FAIXAS = ('asfalto', 'terra', 'pedra')


def celula(x, y):
    return tuple(max(-4, min(3, floor(i / GRADE))) for i in (x, y))


def origem(chave):
    return tuple((i + .5) * GRADE for i in chave)


@lru_cache(maxsize=500)
def cor_hex(valor):
    s = valor.strip().lstrip('#').upper()
    if len(s) != 6 or any(c not in '0123456789ABCDEF' for c in s):
        raise ValueError('Cor inválida ' + str(valor))
    return s


class Cena:
    def __init__(self, dados, reservas=()):
        self.dados = dados
        self.reservas = tuple(reservas)
        self.lotes = defaultdict(lambda: defaultdict(lambda: array('f')))
        self.curvas = defaultdict(list)
        self.textos = []
        self.contagens = Counter()
        self.avisos = []
        self._via = None
        self._especial = None

    def contar(self, nome, n=1):
        self.contagens[nome] += n

    def avisar(self, texto):
        self.avisos.append(str(texto))

    def livre(self, x, y, raio=0.):
        return all((x-u)**2+(y-v)**2 > (r+raio)**2 for u,v,r in self.reservas)

    def _forma(self, forma, x,y,z,dx,dy,dz,cor,yaw=0,pitch=0,roll=0,colisao=False,grupo='perto',piso=''):
        valores = (x,y,z,dx,dy,dz,yaw,pitch,roll)
        if not all(map(isfinite, valores)) or min(dx,dy,dz) <= 0 or grupo not in DISTANCIAS:
            raise ValueError(f'Geometria inválida {forma} {valores} {grupo}')
        if cor in ('B04D33','BD5032') and forma=='Cube' and dz<.24 and max(dx,dy)>2:
            piso='telha'
        chave = forma, cor_hex(cor), bool(colisao), grupo, piso
        self.lotes[celula(x,y)][chave].extend(valores)

    def caixa(self,*args,**kw):
        self._forma('Cube',*args,**kw)

    def esfera(self,*args,**kw):
        self._forma('Sphere',*args,**kw)

    def cilindro(self,*args,**kw):
        self._forma('Cylinder',*args,**kw)

    def cone(self,*args,**kw):
        self._forma('Cone',*args,**kw)

    def texto(self, texto, x,y,z,altura,cor,yaw=0):
        if not all(map(isfinite,(x,y,z,altura,yaw))) or altura <= 0:
            raise ValueError('Medida inválida na placa')
        self.textos.append((' '.join(str(texto).split())[:80], x,y,z,altura,cor_hex(cor),yaw))

    def iniciar_rua(self, numero):
        if numero != self._via:
            self._fechar_rua()
            self._via = numero

    def _fechar_rua(self):
        if self._especial is not None:
            _, dados = self._especial
            _, a, b = dados[:3]
            self.curvas[celula((a[0]+b[0])*.5, (a[1]+b[1])*.5)].append(dados)
            self._especial = None

    def faixa(self, tipo, a, b, largura, espessura, cor, colisao=False):
        # O perfil de maior torção de cada via continua deformável. Trechos
        # prismáticos são agrupados por malha, material, colisão e distância.
        vx,vy,vz = (b[i]-a[i] for i in range(3))
        d = hypot(vx,vy)
        if d < .0001:
            return
        if min(largura, espessura) <= 0 or not all(map(isfinite, (*a,*b,largura,espessura))):
            raise ValueError('Faixa de via inválida')
        nx,ny = -vy/d*largura/2, vx/d*largura/2
        z = self.dados.z
        pitch = atan2(vz,d)
        def transversal(p):
            dz = z(p[0]+nx,p[1]+ny)-z(p[0]-nx,p[1]-ny)
            return max(-32.,min(32.,-degrees(atan2(dz,largura*cos(pitch)))))
        ra,rb = transversal(a), transversal(b)
        dados = (tipo,a,b,largura,espessura,cor_hex(cor),bool(colisao),ra,rb)
        if tipo in FAIXAS:
            nota = abs(ra-rb) + min(d,4)*.001
            if self._especial is None:
                self._especial = (nota,dados)
                return
            if nota > self._especial[0]:
                dados,self._especial = self._especial[1],(nota,dados)
        self._reta(*dados)

    def _reta(self,tipo,a,b,largura,espessura,cor,colisao,ra,rb):
        vx,vy,vz = (b[i]-a[i] for i in range(3))
        roll = (ra+rb)/2.
        self._forma('Cube', *( (a[i]+b[i])/2 for i in range(3) ),
                    sqrt(vx*vx+vy*vy+vz*vz), largura/cos(radians(roll)), espessura,
                    cor, degrees(atan2(vy,vx)), degrees(atan2(vz,hypot(vx,vy))), roll,
                    colisao, 'via' if tipo in FAIXAS else 'medio', tipo if tipo in PISOS else '')

    def concluir(self):
        self._fechar_rua()
        if not self.lotes and not self.curvas and not self.textos:
            raise ValueError('A etapa não gerou geometria. Confira as fontes e as reservas.')
        return self

    def medidas(self):
        lotes = [it for grupos in self.lotes.values() for it in grupos.values()]
        curvas = sum(map(len,self.curvas.values()))
        return dict(celulas=len(set(self.lotes)|set(self.curvas)), lotes=len(lotes),
                    instancias=sum(len(arr)//9 for arr in lotes), splines=curvas,
                    placas=len(self.textos), itens=dict(self.contagens))


def construir(etapa, dados, inicios=()):
    from . import marcos, ruas, casas, detalhes
    reservas = list(inicios)
    if etapa in (30,50):
        reservas += list(marcos.reservas(dados))
    cena = Cena(dados, reservas)
    if etapa == 20:
        ruas.gerar(dados,cena)
    elif etapa == 30:
        casas.gerar(dados,cena)
    elif etapa == 40:
        marcos.gerar(dados,cena)
    elif etapa == 50:
        detalhes.gerar(dados,cena,casas.fachadas(dados,cena))
    else:
        raise ValueError(f'Sem geometria para etapa {etapa}')
    return cena.concluir()

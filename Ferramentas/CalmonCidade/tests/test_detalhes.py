import unittest
from collections import Counter
from math import hypot, isfinite

from cidade.dados import Dados, Rua
from cidade import detalhes


class Cena:
    def __init__(self,permitir=lambda x,y,r: True):
        self.obj = []
        self.livre = permitir
        self.q = Counter()

    def contar(self,nome,n=1):
        self.q[nome] += n

    def _registrar(self,forma,x,y,z,dx,dy,dz,cor,yaw=0,pitch=0,roll=0,colisao=False,grupo='perto'):
        assert all(isfinite(v) for v in (x,y,z,dx,dy,dz,yaw,pitch,roll))
        assert min(dx,dy,dz) > 0 and len(cor) == 6
        assert grupo in ('perto','medio','longe')
        self.obj.append((forma,x,y,z,dx,dy,dz,cor,yaw,pitch,roll,colisao,grupo))

    def caixa(self,*a,**kw):
        self._registrar('caixa',*a,**kw)

    def cilindro(self,*a,**kw):
        self._registrar('cilindro',*a,**kw)

    def esfera(self,*a,**kw):
        self._registrar('esfera',*a,**kw)


def rua(*pts,largura=9,tipo='primary'):
    return Rua(list(pts),largura,tipo)


class TesteDetalhes(unittest.TestCase):
    def test_mobiliario_repetivel(self):
        dados = Dados([rua((-400.,0.),(-390.,0.),(0.,0.),(400.,0.))],[],[],
                      lambda x,y: .015*x+.03*y)
        fachadas = [(300.+6*i,6.8,0,6,.8) for i in range(15)]
        cena = Cena()
        detalhes.gerar(dados,cena,fachadas)
        for grupo in ('postes','vaos_de_fiacao','arvores_de_rua','lixeiras','carros','muros_com_portao'):
            self.assertGreater(cena.q[grupo],0,grupo)
        self.assertLessEqual(len({f[7] for f in cena.obj}),16)
        self.assertEqual(cena.q['postes']-1,cena.q['vaos_de_fiacao'])
        postes = [o for o in cena.obj if o[6]==7.94]
        for a,b in zip(postes,postes[1:]):
            self.assertAlmostEqual(hypot(a[1]-b[1],a[2]-b[2]),30.)
        for roda in (o for o in cena.obj if o[7]==detalhes.PNEU):
            self.assertAlmostEqual(roda[3],dados.z(*roda[1:3])+.34)
        outra = Cena()
        detalhes.gerar(dados,outra,fachadas)
        self.assertEqual(outra.obj,cena.obj)

    def test_pontos_preservados_e_intersecao(self):
        dados = Dados([rua((-159.,0.),(165.,0.)),rua((0.,-99.),(0.,180.))],[],[],lambda x,y:0)
        cena = Cena(lambda x,y,r:hypot(x-90,y)>r+12)
        detalhes.gerar(dados,cena,[])
        for obj in cena.obj:
            x,y = obj[1:3]
            self.assertGreater(max(abs(x),abs(y)),6)
            self.assertGreater(hypot(x-90,y),10)
        bloqueada = Cena(lambda x,y,r:False)
        detalhes.gerar(dados,bloqueada,[(350,450,120,6,.80)]*12)
        self.assertEqual(bloqueada.obj,[])

    def test_portao_livre_e_recuo(self):
        dados = Dados([],[],[],lambda x,y:0)
        for largura in (5,6.8,8):
            cena = Cena()
            detalhes._muro(dados,cena,(0,0,0,largura,.9))
            detalhes._muro(dados,cena,(0,500,0,largura,.4))
            self.assertEqual(cena.obj,[])
            detalhes._muro(dados,cena,(0,400,0,largura,.75))
            self.assertEqual(cena.q['muros_com_portao'],1)
            porta = -(largura-.012)*.22
            for _,x,y,_,dx,dy,*resto in cena.obj:
                self.assertGreaterEqual(abs(x-porta)-dx*.5,1.15)
                self.assertGreater(y-dy*.5,399.25)
                self.assertLess(y+dy*.5,400.)

    def test_estreitas_periferia_e_degeneradas(self):
        cena = Cena()
        dados = Dados([rua((0.,0.),(0.,0.),(0.,1008.),largura=5),
                       rua((-1008.,0.),(-1008.,700.),tipo='path')],[],[],lambda x,y: 0.)
        detalhes.gerar(dados,cena,[])
        self.assertGreater(cena.q['postes'],0)
        self.assertEqual(cena.q['carros'],0)
        for o in cena.obj:
            self.assertTrue(max(abs(o[1]),abs(o[2])) < 1008)

    def test_estacionamento_sem_cotovelo_nem_final_de_pista(self):
        for pts in [((0,0),(19,0)),((0,0),(19,0),(19,24))]:
            dados = Dados([rua(*pts)],[],[],lambda x,y: 0.)
            cena = Cena()
            detalhes.gerar(dados,cena,[])
            self.assertEqual(cena.q['carros'],0)

"""Validação geométrica sem editor. Unidades em metros."""
from collections import Counter
from math import hypot, radians, sin, cos
import unittest

from cidade.dados import Dados, Rua
from cidade.ruas import gerar


class Coleta:
    def __init__(self):
        self.itens = []
        self.contagem = Counter()

    def contar(self, nome, n=1):
        self.contagem[nome] += n

    def iniciar_rua(self, numero):
        self.via = numero

    def faixa(self, tipo, a, b, largura, espessura, cor, colisao):
        self.itens.append((tipo, a, b, largura, espessura, cor, colisao, self.via))

    def cobrindo(self, x, y):
        hits = []
        for item in self.itens:
            tipo, a, b, w, h, cor, col, id_via = item
            dx, dy = b[0]-a[0], b[1]-a[1]
            along = ((x-a[0])*dx+(y-a[1])*dy)/(dx*dx+dy*dy)
            across = abs((x-a[0])*dy-(y-a[1])*dx)/hypot(dx,dy)
            if -1e-8 <= along <= 1.00000001 and across <= w*.5+1e-8:
                hits.append(tipo)
        return hits


def montar(ruas, z=lambda x,y: 0.):
    cena = Coleta()
    gerar(Dados(ruas, [], [], z), cena)
    return cena


class TestRuas(unittest.TestCase):
    def test_tipos_dimensoes_e_topos_em_rampa(self):
        def altura(x,y):
            return .12*x + .04*y
        for tipo, mat in [('primary','asfalto'),('secondary','asfalto'),('tertiary','asfalto'),
                          ('residential','pedra'), ('unclassified','pedra'),
                          ('path','terra'),('track','terra')]:
            c = montar([Rua([(-40,10),(40,10)],7,tipo)], altura)
            self.assertIn(mat,c.cobrindo(1,10))
            self.assertEqual('asfalto'==mat, any(a[0]=='tinta' for a in c.itens))
            self.assertEqual(c.cobrindo(1,10-3.55),['meiofio'])
            self.assertEqual(c.cobrindo(1,10+3.55),['meiofio'])
            self.assertEqual(c.cobrindo(1,10-4.99),['calcada'])
            self.assertEqual(c.cobrindo(1,10+4.99),['calcada'])
            self.assertFalse(c.cobrindo(1,10-5.01))
            self.assertFalse(c.cobrindo(1,10+5.01))
            for t,p,q,w,h,cor,col,via in c.itens:
                self.assertEqual(col, t!='tinta')
                if t==mat:
                    self.assertEqual(w,7)
                for x,y,z in (p,q):
                    if t!='tinta':
                        alvo = .04 if t==mat else .19
                        self.assertAlmostEqual(z+h*.5-altura(x,y),alvo)
                self.assertLessEqual(hypot(p[0]-q[0],p[1]-q[1]),4)
                self.assertEqual(via,0)
                self.assertRegex(cor,r'^[0-9A-F]{6}$')

    def test_cruzamento_recorta_rua_secundaria_e_calçadas(self):
        c = montar([Rua([(0,-30),(0,30)],6,'residential'),
                    Rua([(-30,0),(30,0)],8,'primary')])
        self.assertEqual(c.cobrindo(.4,.6), ['asfalto'])
        self.assertEqual(c.cobrindo(.4,4.01), ['pedra'])
        for t in (-5.2, -4.1, -3.6, -.4, .4, 3.6, 4.1, 5.2):
            for px,py in ((t,.6), (.6,t)):
                hits = c.cobrindo(px,py)
                self.assertFalse({'calcada','meiofio'} & set(hits))
                self.assertTrue({'asfalto','pedra'} & set(hits))
        self.assertEqual(c.cobrindo(3.6,4.6),['calcada'])
        self.assertEqual(c.contagem['trechos viários'],2)

    def test_t_preserva_passagem_e_passeio_oposto(self):
        c = montar([Rua([(-30,0),(30,0)],8,'primary'),Rua([(0,-30),(0,0)],6,'residential')])
        self.assertEqual(c.cobrindo(.7,4.3),['calcada'])
        self.assertEqual(c.cobrindo(.7,-4.3),['pedra'])
        self.assertEqual(c.cobrindo(.7,1.2),['asfalto'])

    def test_diagonal_sem_falhas_no_pavimento(self):
        c = montar([Rua([(-20,0),(20,0)],8,'primary'),Rua([(-22,-22),(22,22)],6,'residential')])
        for i in range(-22,23):
            v = i*.34
            for offset in (-1.9,0,1.9):
                hits = c.cobrindo(v-offset,v+offset)
                self.assertTrue({'asfalto','pedra'} & set(hits), (v, offset))
                self.assertFalse({'calcada','meiofio'} & set(hits), (v, offset))

    def test_amostragem_na_curva_limite_e_repetibilidade(self):
        ruas=[Rua([(-1008,0),(-995,0),(-995,0),(-995,20),(-970,16)],6,'residential')]
        c = montar(ruas)
        self.assertEqual(c.itens,montar(ruas).itens)
        for i in range(20):
            self.assertIn('pedra',c.cobrindo(-995,i))
        for t,p,q,*_ in c.itens:
            for x,y,z in (p,q):
                self.assertLessEqual(max(abs(x),abs(y)),1008.000001)

    def test_duplicata_nao_gera_pavimento_sobreposto(self):
        r = Rua([(-14,0),(14,0)],6,'residential')
        c = montar([r,r])
        self.assertEqual(c.cobrindo(1.09,2.11),['pedra'])
        self.assertEqual(c.cobrindo(1.09,3.1),['meiofio'])
        self.assertEqual(c.cobrindo(1.09,4.1),['calcada'])

    def test_ordem_de_emissao_agrupa_por_via(self):
        c = montar([Rua([(0,0),(10,0),(25,1),(125,1)],6,'residential'),
                    Rua([(-40,50),(40,50)],6,'residential')])
        vias = [i[-1] for i in c.itens]
        self.assertEqual(set(vias),{0,1})
        self.assertEqual(vias,sorted(vias))

    def test_cobertura_de_cruzamentos_com_no_compartilhado_em_17_angulos(self):
        for graus in range(10, 180, 10):
            ang = radians(graus)
            x,y = cos(ang)*30,sin(ang)*30
            c = montar([Rua([(-30,0),(0,0),(30,0)],7,'residential'),
                        Rua([(-x,-y),(0,0),(x,y)],9,'primary')])
            for i in range(-24,25):
                for lateral in (-3.48,0,3.48):
                    hits = set(c.cobrindo(i*.5,lateral))
                    self.assertTrue(hits & {'asfalto','pedra'},(graus,i,lateral))
                    self.assertFalse(hits & {'calcada','meiofio'},(graus,i,lateral))

    def test_ruas_invalidas(self):
        for ruas in ([],[Rua([(1,2),(1,2)],4,'primary')],[Rua([(1,2),(3,5)],0,'path')]):
            with self.assertRaises(ValueError):
                montar(ruas)

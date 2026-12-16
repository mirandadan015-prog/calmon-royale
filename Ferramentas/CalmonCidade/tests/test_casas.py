"""Testes de topologia, loteamento e geometria sem a API do Unreal."""
from collections import Counter
from math import cos, sin, radians, hypot, isfinite
from random import Random
from unittest import TestCase

from cidade import casas
from cidade.dados import Dados, Rua


class Cena:
    def __init__(self):
        self.pecas, self.textos, self.avisos = [], [], []
        self.contas = Counter()

    def livre(self,x,y,r):
        return True

    def caixa(self,x,y,z,a,b,c,cor,**kw):
        self.pecas.append((x,y,z,a,b,c,cor,kw))

    def contar(self,nome,n=1):
        self.contas[nome] += n

    def avisar(self,aviso):
        self.avisos.append(aviso)

    def texto(self,*args,**kw):
        self.textos.append((args,kw))


def _cidade(origem=0,angulo=0):
    def p(x,y):
        return origem+x*cos(angulo)-y*sin(angulo),x*sin(angulo)+y*cos(angulo)
    ruas = []
    for i in range(3):
        ruas.append(Rua([p(i*100,-10),p(i*100,220)],8,'secondary'))
        ruas.append(Rua([p(-10,i*100),p(220,i*100)],8,'secondary'))
    return Dados(ruas,[],[],lambda x,y:0.)


class TestCasas(TestCase):
    def test_ciclos_cruzamentos_t_e_sobreposicao(self):
        cidade = _cidade()
        cidade.ruas += [Rua([(30,0),(30,50)],6,'track'),
                        Rua([(100,100),(0,100)],8,'secondary')]
        grafo,_ = casas._rede(cidade.ruas)
        quadras = list(casas._faces(grafo))
        self.assertEqual(len(quadras),4)
        self.assertTrue(all(len(casas._frentes(q))==4 for q in quadras))
        cidade.ruas.append(Rua([(30,50),(30,100)],6,'track'))
        self.assertEqual(len(list(casas._faces(casas._rede(cidade.ruas)[0]))),5)

    def test_quadra_repetivel_sem_duplicar_as_fachadas(self):
        dados = _cidade()
        cena,outra = Cena(),Cena()
        fachadas = casas.gerar(dados,cena)
        self.assertEqual(fachadas,casas.fachadas(dados,Cena()))
        self.assertEqual(fachadas,casas.gerar(dados,outra))
        self.assertEqual(cena.pecas, outra.pecas)
        self.assertEqual(cena.textos, outra.textos)
        self.assertLessEqual(len(cena.textos),10)
        self.assertGreater(len(cena.textos),0)
        self.assertEqual(len(fachadas),len(set(fachadas)))
        self.assertEqual(cena.contas['quarteiroes'],4)
        self.assertGreater(len(fachadas),100)
        self.assertEqual(cena.contas['sobrados'],round(len(fachadas)/8))
        self.assertEqual(cena.contas['acessiveis'],round(len(fachadas)*.15))
        self.assertLessEqual(len({p[6] for p in cena.pecas}),18)
        for x,y,z,w,d,h,cor,kw in cena.pecas:
            self.assertGreater(min(w,d,h),0)
            self.assertTrue(all(map(isfinite,(x,y,z,w,d,h,kw['yaw'],kw['roll']))))
            self.assertIn(kw['grupo'],{'perto','medio','longe'})
            self.assertRegex(cor,'^[0-9A-F]{6}$')

    def test_recuos_nas_quatro_orientacoes_e_geminadas(self):
        dados = _cidade()
        lotes,n = casas._lotes(dados,Cena())
        self.assertEqual(n,4)
        self.assertEqual(set(l.yaw for l in lotes),{0,90,180,-90})
        for l in lotes:
            self.assertTrue(0<=l.recuo<=1)
            self.assertTrue(5<=l.largura<=8)
            self.assertTrue(8<=l.fundo<=15)
            ang = radians(l.yaw)
            x = l.x+sin(ang)*(l.recuo+5.5)
            y = l.y-cos(ang)*(l.recuo+5.5)
            self.assertLess(min(abs(x-round(x/100)*100),abs(y-round(y/100)*100)),1.e-6)
        self.assertAlmostEqual(lotes[0].x+lotes[0].largura,lotes[1].x)

    def test_viradas_nao_intersectam_lotes_ou_vias(self):
        dados = _cidade(angulo=.63)
        dados.ruas.append(Rua([(0,0),(46,150)],6,'residential'))
        lotes,_ = casas._lotes(dados,Cena())
        self.assertGreater(len(lotes),100)
        _,trechos = casas._rede(dados.ruas)
        caixas = []
        for l in lotes:
            u,v = cos(radians(l.yaw)),sin(radians(l.yaw))
            cx,cy = l.x-v*l.fundo/2,l.y+u*l.fundo/2
            caixa = (cx,cy,u,v,l.largura/2,l.fundo/2)
            self.assertFalse(any(casas._sobrepoe(caixa,p) for p in caixas))
            self.assertFalse(any(casas._perto_via(caixa,t) for t in trechos))
            caixas.append(caixa)

    def test_reserva_dos_monumentos_e_terreno_inclinado(self):
        dados = _cidade()
        cena = Cena()
        cena.livre = lambda x,y,r: hypot(x-20,y-5)>r+60
        lotes,_ = casas._lotes(dados,cena)
        self.assertGreater(len(lotes),0)
        for l in lotes:
            self.assertGreater(hypot(l.x-20,l.y-5),60)
        dados.z = lambda x,y:x
        self.assertEqual(casas.gerar(dados,cena),[])
        self.assertTrue(cena.avisos)

    def test_porta_sem_colisao_e_quarto_livre(self):
        lote = casas.Lote(0,0,0,5,.6,8,.2,-.3,True)
        for loja in (False,True):
            for aberta in (False,True):
                cena = Cena()
                casas._montar(cena,lote,Random(12),aberta,True,loja)
                colisoes = [p for p in cena.pecas if p[-1]['colisao']]
                # Faixa para a cápsula de um personagem, do umbral ao interior.
                p = -(lote.largura-.012)*.22
                def obstrui(x,y,z,w,d,h,*_):
                    return (x-w/2<p+.48 and x+w/2>p-.48 and y-d/2<6 and y+d/2>-.5
                            and z+h/2>.21 and z-h/2<2.3)
                self.assertEqual(any(obstrui(*c) for c in colisoes),not aberta)

    def test_mais_lojas_no_centro(self):
        centro, periferia = Cena(), Cena()
        casas.gerar(_cidade(),centro)
        casas.gerar(_cidade(500),periferia)
        self.assertGreater(centro.contas['comercios'],periferia.contas['comercios'])
        self.assertFalse(periferia.textos)

    def test_sem_face_nao_constroi_em_via_solitaria(self):
        um = Dados([Rua([(0,0),(100,100)],8,'track')],[],[],lambda x,y:0.)
        cena = Cena()
        self.assertEqual(casas.gerar(um,cena),[])
        self.assertEqual(cena.pecas,[])
        self.assertEqual(cena.contas['quarteiroes'],0)

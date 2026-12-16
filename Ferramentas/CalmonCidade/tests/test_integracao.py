"""Cidade pequena de teste. Todas as posições são sintéticas, em metros."""
from hashlib import sha256
from math import hypot, isfinite
import unittest

from cidade.cena import construir, DISTANCIAS, PISOS
from cidade.dados import Dados, Rua, Area, Ponto


def exemplo():
    """Malha urbana fictícia, um bairro periférico, relevo e 45 pontos."""
    ruas = [
        Rua([(-45,-180),(-45,155)],10,'primary','Avenida'),
        Rua([(45,-150),(45,155)],8,'secondary'),
        Rua([(-150,-45),(150,-45)],8,'tertiary'),
        Rua([(-150,45),(150,45)],7,'residential'),
        Rua([(135,-150),(135,155)],7,'unclassified'),
        Rua([(-135,-150),(-135,155)],7,'residential'),
        Rua([(-150,-135),(150,-135)],6,'residential'),
        Rua([(-150,135),(150,135)],6,'residential'),
        Rua([(-135,135),(-162,167),(-219,180)],5,'track'),
        Rua([(45,135),(40,146),(21,173)],2,'path'),
        Rua([(315,60),(395,60),(395,150),(315,150),(315,60)],8,'residential')
    ]
    areas = [Area([(-21,-21),(21,-21),(21,21),(-21,21)],'Praça Ruy Barbosa'),
             Area([(76,80),(104,80),(104,100),(76,100)],'Praça do Coreto')]
    pontos = [
        Ponto(0,0,'Praça Ruy Barbosa','praca'),
        Ponto(0,-90,'Igreja Matriz','igreja'),
        Ponto(-90,0,'Mercado Municipal','mercado'),
        Ponto(90,0,'Feira Livre','feira'),
        Ponto(230,-90,'Estádio João Liberato','estadio')
    ]
    tipos = ('escola','banco','posto','hospital','prefeitura','rodoviaria','outro')
    for i in range(40):
        pontos.append(Ponto(-294+18*(i%8),-145+18*(i//8),
                            'Referência fictícia '+str(i+1),tipos[i%len(tipos)]))

    def altura(x,y):
        return 1.+max(0.,36.-.30*hypot(x-210.,y-219.))

    return Dados(ruas,areas,pontos,altura,(0.,0.),(210.,219.),
                 resumo={'pontos_origem':len(pontos),'trechos':len(ruas)},
                 assinatura=sha256(b'Cidade de teste 1').hexdigest())


def _hash(cena):
    """As transformações, e não apenas suas quantidades, devem se repetir."""
    h = sha256()
    for chave, grupos in sorted(cena.lotes.items()):
        h.update(repr(chave).encode())
        for chave_grupo, vetores in sorted(grupos.items()):
            h.update(repr(chave_grupo).encode())
            h.update(vetores.tobytes())
    h.update(repr((sorted(cena.curvas.items()), cena.textos,
                   cena.medidas(), cena.avisos)).encode())
    return h.hexdigest()


class TestIntegracao(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.d = exemplo()
        cls.inicios = [(0.,0.,4.)]
        cls.cenas = {etapa:construir(etapa, cls.d, cls.inicios)
                     for etapa in (20,30,40,50)}

    def test_geometria_e_grupos_de_culling(self):
        vistos = set()
        for etapa, cena in self.cenas.items():
            with self.subTest(etapa=etapa):
                total = 0
                formas = set()
                colisoes = set()
                for chave, lotes in cena.lotes.items():
                    self.assertTrue(all(-4 <= pos < 4 for pos in chave))
                    for (forma,cor,colisao,grupo,_), valores in lotes.items():
                        vistos.add(grupo)
                        formas.add(forma)
                        colisoes.add(colisao)
                        self.assertGreater(DISTANCIAS[grupo],0)
                        self.assertRegex(cor,r'^[0-9A-F]{6}$')
                        self.assertEqual(len(valores)%9,0)
                        self.assertGreater(len(valores),0)
                        self.assertTrue(all(map(isfinite,valores)))
                        for i in range(0,len(valores),9):
                            x,y,z,dx,dy,dz,yaw,pitch,roll = valores[i:i+9]
                            self.assertGreater(min(dx,dy,dz),0)
                            self.assertLessEqual(max(abs(x),abs(y)),1008)
                        total += len(valores)//9
                self.assertEqual(cena.medidas()['instancias'],total)
                self.assertGreater(total,20)
                self.assertEqual(colisoes,{True,False})
                self.assertIn('Cube',formas)
                if etapa == 40:
                    self.assertTrue({'Cylinder','Sphere','Cone'} <= formas)
        self.assertEqual(vistos,{'via','longe','medio','perto'})

    def test_ruas_e_perfis(self):
        c = self.cenas[20]
        pisos = {k[-1] for grupos in c.lotes.values() for k in grupos}
        self.assertTrue(set(PISOS)<=pisos)
        self.assertGreater(c.contagens['encontros de perfis'],0)
        self.assertEqual(c.medidas()['splines'],len(self.d.ruas))
        for faixas in c.curvas.values():
            for tipo,a,b,w,h,cor,col,ra,rb in faixas:
                self.assertIn(tipo,{'asfalto','pedra','terra'})
                self.assertTrue(all(map(isfinite,(*a,*b,w,h,ra,rb))))
                self.assertNotEqual(a[:2],b[:2])
                self.assertGreater(min(w,h),0)

    def test_arquitetura_e_mobiliario(self):
        itens = self.cenas[30].contagens
        self.assertGreaterEqual(itens['quarteiroes'],9)
        self.assertGreater(itens['casas'],50)
        self.assertEqual(itens['acessiveis'],round(.15*itens['casas']))
        self.assertEqual(itens['sobrados'],round(itens['casas']/8))
        self.assertGreater(itens['comercios'],0)
        for nome in ('postes','vaos_de_fiacao','arvores_de_rua','carros',
                     'lixeiras','muros_com_portao'):
            self.assertGreater(self.cenas[50].contagens[nome],0,nome)

    def test_todos_os_pontos_e_monumentos(self):
        c = self.cenas[40]
        self.assertEqual(len(self.d.pontos),45)
        self.assertEqual(c.contagens['pontos'],len(self.d.pontos))
        self.assertEqual(c.contagens['bairro'],40)
        for nome in ('igreja','mercado','feira','estadio','portais','caixas_agua','coretos'):
            self.assertEqual(c.contagens[nome],1,nome)
        self.assertEqual(c.contagens['pracas'],len(self.d.areas))
        self.assertGreater(c.contagens['degraus'],0)
        self.assertIn('BEM-VINDO A MIGUEL CALMON - BA',[p[0] for p in c.textos])

    def test_repeticao_com_fontes_independentes(self):
        novos = exemplo()
        for etapa,cena in reversed(list(self.cenas.items())):
            with self.subTest(etapa=etapa):
                repetida = construir(etapa,novos,self.inicios)
                self.assertEqual(_hash(cena),_hash(repetida))

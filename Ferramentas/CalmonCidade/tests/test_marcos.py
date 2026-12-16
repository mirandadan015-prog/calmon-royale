import math
from collections import Counter
import unittest

from cidade.dados import Dados, Area, Ponto, Rua
from cidade.marcos import gerar, reservas, _portal, _Vias, _tipo


class Cena:
    def __init__(self):
        self.pecas=[]
        self.rotulos=[]
        self.avisos=[]
        self.total=Counter()

    def _peca(self,forma,x,y,z,dx,dy,dz,cor,yaw=0,pitch=0,roll=0,colisao=False,grupo='perto'):
        if not all(math.isfinite(v) for v in (x,y,z,dx,dy,dz,yaw,pitch,roll)):
            raise AssertionError('coordenada não finita')
        if min(dx,dy,dz)<=0 or len(cor)!=6 or grupo not in ('perto','medio','longe'):
            raise AssertionError('dimensões ou material inválidos')
        int(cor,16)
        self.pecas.append((forma,x,y,z,dx,dy,dz,cor,yaw,pitch,roll,colisao,grupo))

    def __getattr__(self,k):
        if k in ('caixa','cilindro','esfera','cone'):
            return lambda *args,**kwargs:self._peca(k,*args,**kwargs)
        raise AttributeError(k)

    def texto(self,texto,x,y,z,altura,cor,yaw=0):
        self.rotulos.append((texto,x,y,z,altura,cor,yaw))

    def contar(self,k,n=1):
        self.total[k]+=n

    def avisar(self,mensagem):
        self.avisos.append(mensagem)


def base():
    def z(x,y):
        return 98.-.16*math.hypot(x-270,y-200)
    return Dados(
        [Rua([(250,-1008),(250,1008)], 12,'primary')],
        [Area([(-25,-25),(25,-25),(25,25),(-25,25)],'Praça Ruy Barbosa')],
        [Ponto(0,0,'Praça Ruy Barbosa'),Ponto(0,-62,'Igreja Matriz'),Ponto(-70,0,'Mercado Municipal'),
         Ponto(-165,-205,'Estádio João Liberato'),Ponto(90,50,'Feira Livre')],
        z,topo=(270,200)
    )


class TestMarcos(unittest.TestCase):
    def test_marcos_instanciados_com_reservas_deterministas(self):
        dados=base()
        a,b=Cena(),Cena()
        gerar(dados,a)
        gerar(dados,b)
        self.assertEqual(a.pecas,b.pecas)
        self.assertEqual(a.rotulos,b.rotulos)
        self.assertEqual(a.avisos,[])
        self.assertLessEqual(len({p[7] for p in a.pecas}),25)
        self.assertEqual(a.total['pontos'],len(dados.pontos))
        for k in ('portais','caixas_agua','igreja','pracas','coretos','mercado','estadio','feira'):
            self.assertEqual(a.total[k],1,k)
        self.assertGreater(a.total['degraus'],20)
        self.assertIn('BEM-VINDO A MIGUEL CALMON - BA',[p[0] for p in a.rotulos])
        r=reservas(dados)
        for p in dados.pontos:
            self.assertTrue(any((p.x,p.y)==(x,y) for x,y,t in r))
        self.assertTrue(any((270,200)==(x,y) for x,y,t in r))
        self.assertTrue(any(p[0]=='cilindro' and p[1:3]==dados.topo and p[3]>98 for p in a.pecas))
        # Corredor livre ao nível do passeio sob o portal e no início.
        for _,x,y,z,dx,dy,dz,_,yaw,_,_,col,_ in a.pecas:
            if col:
                self.assertGreater(math.hypot(x,y),2.8)
                self.assertGreater(abs(x-250),6.)

    def test_equipamentos_genericos_e_ponto_conflitante(self):
        d=base()
        d.pontos=[Ponto(-234+i*30,295,'Nome reservado',tipo)
                  for i,tipo in enumerate(('escola','hospital','prefeitura','posto','banco','rodoviária'))]
        d.pontos.append(Ponto(250,0,'Na via','outro'))
        cena=Cena()
        gerar(d,cena)
        self.assertEqual(cena.total['pontos'],7)
        self.assertEqual(cena.total['bairro'],6)
        self.assertEqual(cena.total['referencias_rasas'],1)
        self.assertNotIn('Nome reservado',str(cena.rotulos))
        self.assertTrue(any(p[1:3]==(250,0) and not p[11] for p in cena.pecas))
        self.assertEqual(_tipo(Ponto(2,2,'João Liberato','ponto')),'estadio')

    def test_portal_orientado_ao_norte_mesmo_com_via_invertida(self):
        d=base()
        d.ruas += [Rua([(-300,0),(-300,800)],12,'primary')]
        d.ruas[0].pts.reverse()
        y,x,dist,a=_portal(d,_Vias(d))
        self.assertLess(y,-950)
        self.assertEqual(x,250)
        self.assertGreater(dist,7.5)
        self.assertAlmostEqual(a,0)
        d.ruas.pop(0)
        self.assertIsNone(_portal(d,_Vias(d)))

    def test_respeita_outros_inicios_e_conta_todos_os_pontos(self):
        from cidade.cena import Cena as CenaReal
        d=base()
        d.pontos.extend(Ponto(-600+i*20,350,"Local de bairro") for i in range(40))
        c=CenaReal(d,[(0,-62,3.5)])
        gerar(d,c)
        m=c.concluir().medidas()
        self.assertEqual(m['itens']['pontos'],45)
        self.assertEqual(m['itens']['bairro'],40)
        self.assertEqual(m['itens']['referencias_rasas'],1)
        self.assertNotIn('igreja',m['itens'])
        self.assertEqual(m['placas'],3)

    def test_topo_no_inicio_nao_obstrui(self):
        d=Dados([],[],[],lambda x,y:0.)
        c=Cena()
        gerar(d,c)
        self.assertFalse(c.pecas)
        self.assertTrue(any('topo' in s for s in c.avisos))
        self.assertTrue(any('primary' in s for s in c.avisos))


if __name__ == '__main__':
    unittest.main()

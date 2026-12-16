"""Contrato da montagem com dublês em memória. Não inicia nem mede o Unreal."""
from collections import namedtuple
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from cidade import montagem as m
from cidade.cena import construir, Cena, DISTANCIAS
if __package__:
    from .test_integracao import exemplo
else:
    from test_integracao import exemplo


Vetor = namedtuple('Vetor','x y z')
Rotacao = namedtuple('Rotacao','roll pitch yaw',defaults=(0,0,0))
Transform = namedtuple('Transform','pos rot escala')


class _Objeto:
    def __init__(self):
        self.props = {}
        self.modificado = False

    def modify(self):
        self.modificado = True

    def set_editor_property(self,key,value):
        self.props[key] = value

    def get_editor_property(self,key):
        return self.props.get(key)

    def set_mobility(self,mob):
        self.mobilidade = mob


class _Componente(_Objeto):
    def __init__(self):
        super().__init__()
        self.lotes = []

    def set_static_mesh(self,malha):
        self.props['static_mesh'] = malha

    def set_material(self,slot,material):
        assert slot == 0
        self.material = material

    def set_collision_profile_name(self,nome,atualizar):
        self.colisao = nome

    def set_cast_shadow(self,ativa):
        self.sombra = ativa


class _HISM(_Componente):
    def add_instances(self,vetores,indices,mundo,navegacao):
        assert mundo and 0 < len(vetores) <= 2048
        self.lotes.append(vetores)

    def get_instance_count(self):
        return sum(map(len,self.lotes))

    def set_cull_distances(self,inicio,fim):
        self.culling = (inicio,fim)


class _Spline(_Componente):
    def set_forward_axis(self,eixo,agora):
        self.eixo = eixo

    def set_spline_up_dir(self,vetor,agora):
        self.cima = vetor

    def set_start_and_end(self,a,ta,b,tb,agora):
        self.pontos = a,b
        self.tangentes = ta,tb

    def set_start_scale(self,escala,agora):
        self.escalainicio = escala

    def set_end_scale(self,escala,agora):
        self.escalafim = escala

    def set_start_roll_degrees(self,angulo,agora):
        self.rollinicio = angulo

    def set_end_roll_degrees(self,angulo,agora):
        self.rollfim = angulo

    def update_mesh(self):
        self.atualizado = True


class _Texto(_Componente):
    def set_text(self,valor):
        self.texto = valor

    def set_world_size(self,altura):
        self.altura = altura

    def set_horizontal_alignment(self,val):
        self.horiz = val

    def set_vertical_alignment(self,val):
        self.vert = val

    def set_text_render_color(self,cor):
        self.cor = cor


class _Ator(_Objeto):
    def __init__(self,nome,classe=(_HISM,1),pos=None,rot=None,tags=()):
        super().__init__()
        componente,quantos = classe
        self.nome,self.pos,self.rot = nome,pos,rot
        self.props.update(tags=list(tags),root_component=_Objeto())
        self.componentes = [componente() for _ in range(quantos)]

    def get_components_by_class(self,classe):
        return [c for c in self.componentes if isinstance(c,classe)]

    def set_actor_label(self,rotulo):
        self.rotulo = rotulo

    def set_folder_path(self,pasta):
        self.pasta = pasta

    def get_name(self):
        return self.nome

    def get_actor_label(self):
        return self.rotulo


class _Editor:
    def __init__(self):
        self.atores = [_Ator('Manual'), _Ator('CalmonLocal',tags=['CalmonLocal'])]
        self.tentativas = 0
        self.falha = None

    def spawn_actor_from_class(self,classe,pos,rot):
        self.tentativas += 1
        if self.tentativas == self.falha:
            return None
        ator = _Ator('Ator_'+str(self.tentativas),classe,pos,rot)
        self.atores.append(ator)
        return ator

    def get_all_level_actors(self):
        return list(self.atores)

    def destroy_actors(self,alvos):
        if not all(a in self.atores for a in alvos):
            return False
        self.atores = [a for a in self.atores if a not in alvos]
        return True


class _Recursos:
    def __init__(self,unreal,pasta,log):
        self.nanite = set()
        self.aviso = log

    def classe(self,tipo,capacidade):
        return {'HISM':_HISM,'Via':_Spline}[tipo],capacidade

    def malha(self,forma):
        # A esfera de teste tem dimensões distintas para conferir os três fatores.
        maxima = Vetor(100,25,75) if forma=='Sphere' else Vetor(50,50,50)
        caixa = SimpleNamespace(min=Vetor(*[-x for x in maxima]),max=maxima)
        return SimpleNamespace(get_bounding_box=lambda:caixa)

    def material(self,cor,piso):
        return cor,piso

    def hlod(self):
        return 'Camada de teste'


class _Escopo:
    def __init__(self,cancelar=None):
        self.cancelar = cancelar
        self.passos = 0
        self.cancelado = self.finalizado = False

    def __enter__(self):
        return self

    def __exit__(self,*args):
        self.finalizado = True

    def cancel(self):
        self.cancelado = True

    def make_dialog(self,pode_cancelar):
        assert pode_cancelar

    def should_cancel(self):
        return self.passos == self.cancelar

    def enter_progress_frame(self,passo,mensagem):
        self.passos += passo


class _Unreal:
    Vector = Vetor
    Transform = Transform
    Rotator = Rotacao
    Vector2D = namedtuple('Vector2D','x y')
    Color = namedtuple('Color','r g b a')
    Name = str
    SplineMeshComponent = _Spline
    HierarchicalInstancedStaticMeshComponent = _HISM
    TextRenderComponent = _Texto
    TextRenderActor = (_Texto,1)
    ComponentMobility = SimpleNamespace(STATIC='static')
    SplineMeshAxis = SimpleNamespace(X='x')
    HorizTextAligment = SimpleNamespace(EHTA_CENTER='centro')
    VerticalTextAligment = SimpleNamespace(EVRTA_TEXT_CENTER='centro')

    def __init__(self):
        self.cancelar = None
        self.transacoes = []

    def ScopedEditorTransaction(self,nome):
        tx = _Escopo()
        self.transacoes.append(tx)
        return tx

    def ScopedSlowTask(self,quantos,mensagem):
        self.progresso = _Escopo(self.cancelar)
        return self.progresso


class TestMontagem(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.d = exemplo()
        cls.cenas = {n:construir(n,cls.d,[(0.,0.,4.)]) for n in (20,30,40,50)}

    def setUp(self):
        self.u = _Unreal()
        self.sub = _Editor()
        self.log = []
        recursos = patch.object(m,'Recursos',_Recursos)
        recursos.start()
        self.addCleanup(recursos.stop)

    def conferir(self,etapa):
        return m.verificar(self.u,self.sub.get_all_level_actors(),etapa,self.d.assinatura)

    def garantir(self,etapa):
        return self.conferir(etapa) or m.montar(
            self.u,Path('.'),self.sub,self.cenas[etapa],etapa,self.d.assinatura,self.log.append)

    def limpar(self):
        m.limpar(self.u,self.sub,self.sub.get_all_level_actors(),self.log.append)

    def test_cidade_completa_repeticao_e_conversoes(self):
        for etapa,cena in self.cenas.items():
            medidas = cena.medidas()
            gerado = self.garantir(etapa)
            for q in ('instancias','placas','splines'):
                self.assertEqual(gerado.get(q,0),medidas[q])
            self.assertEqual(gerado['componentes'],medidas['lotes']+medidas['splines'])
            self.assertEqual(gerado['atores'],len(list(m.tarefas(cena))))
            self.assertEqual(self.u.progresso.passos,gerado['atores'])
            self.assertEqual(gerado,self.conferir(etapa))
            self.assertEqual(gerado,self.garantir(etapa))
            atores = m.meus(self.sub.atores,etapa)
            for ator,(tipo,centro,cap,itens) in zip(atores,m.tarefas(cena)):
                self.assertTrue(ator.modificado and ator.props['is_spatially_loaded'])
                self.assertEqual(len(ator.componentes),cap)
                self.assertEqual(ator.pos[:2],tuple(t*100 for t in centro))
                if tipo!='Placa':
                    self.assertEqual(ator.props['hlod_layer'],'Camada de teste')
                for comp,registro in zip(ator.componentes,itens):
                    self.assertTrue(comp.modificado)
                    if tipo=='Placa':
                        texto,x,y,z,altura,cor,yaw = registro
                        self.assertEqual(comp.texto,texto)
                        self.assertEqual(comp.altura,altura*100)
                        self.assertEqual(ator.pos.z,z*100)
                        self.assertEqual(ator.rot.yaw,yaw)
                    elif tipo=='Via':
                        _,a,b,largura,esp,_,_,ra,rb = registro
                        self.assertTrue(comp.atualizado)
                        for local,p in zip(comp.pontos,(a,b)):
                            for coordenada,origem,esperada in zip(local,ator.pos,p):
                                self.assertAlmostEqual(coordenada+origem,100*esperada)
                        self.assertEqual((comp.rollinicio,comp.rollfim),(ra,rb))
                        self.assertEqual(comp.escalainicio.y,esp)
                    else:
                        (forma,cor,col,grupo,piso),vetor = registro
                        self.assertEqual(comp.culling[1],DISTANCIAS[grupo]*100)
                        self.assertEqual(comp.colisao,'BlockAll' if col else 'NoCollision')
                        self.assertEqual(comp.material,(cor,piso))
                        self.assertEqual(comp.get_instance_count(),len(vetor)//9)
                        t = comp.lotes[0][0]
                        self.assertEqual(t.pos,tuple(i*100 for i in vetor[:3]))
                        self.assertEqual(t.rot,(vetor[8],vetor[7],vetor[6]))
                        fatores = (.5,2,2/3) if forma=='Sphere' else (1,1,1)
                        for escala,valor,fator in zip(t.escala,vetor[3:6],fatores):
                            self.assertAlmostEqual(escala,valor*fator)
        self.assertEqual(len(self.u.transacoes),4)
        self.assertTrue(all(t.finalizado and not t.cancelado for t in self.u.transacoes))

    def test_limpeza_so_da_etapa_30(self):
        for n in self.cenas:
            self.garantir(n)
        casas = set(m.meus(self.sub.atores,30))
        dono = next(iter(casas))
        copia = _Ator('CopiaManual',tags=dono.props['tags'])
        impostor = _Ator('Impostor',tags=[m.MARCA,m.VERSAO,'CC_E30'])
        self.sub.atores.extend([copia,impostor])
        preservar = set(self.sub.atores)-casas
        self.limpar()
        self.assertEqual(set(self.sub.atores),preservar)
        self.assertIsNone(self.conferir(30))
        self.limpar()
        self.assertEqual(set(self.sub.atores),preservar)
        for n in (20,40,50):
            self.assertIsNotNone(self.conferir(n))
        self.garantir(30)
        self.assertEqual(len(m.meus(self.sub.atores,30)),len(casas))

    def test_fonte_divergente_regiao_parcial_e_instancia_removida(self):
        self.garantir(30)
        with self.assertRaises(RuntimeError):
            m.verificar(self.u,self.sub.atores,30,'outra fonte')
        with self.assertRaises(RuntimeError):
            m.verificar(self.u,self.sub.atores[:-1],30,self.d.assinatura)
        grupo = m.meus(self.sub.atores,30)[0].componentes[0]
        grupo.lotes[0].pop()
        with self.assertRaises(RuntimeError):
            self.conferir(30)

    def test_cancelamento_e_falha_retirando_somente_atores_incompletos(self):
        self.garantir(40)
        antes = self.sub.get_all_level_actors()
        for erro in ('cancelar','falhar'):
            self.u.cancelar = 2 if erro=='cancelar' else None
            self.sub.falha = self.sub.tentativas+3 if erro=='falhar' else None
            with self.assertRaises(RuntimeError):
                self.garantir(30)
            self.assertEqual(self.sub.atores,antes)
            tx = self.u.transacoes[-1]
            self.assertTrue(tx.cancelado and tx.finalizado)
            self.assertTrue(self.u.progresso.finalizado)
            self.assertIsNone(self.conferir(30))

    def test_lote_grande_fracionado_sem_perda(self):
        c = Cena(self.d)
        for i in range(4101):
            c.caixa(2,3,i*.001,1.,1.,1.,'D45434')
        m.montar(self.u,Path('.'),self.sub,c,50,self.d.assinatura,self.log.append)
        comp = m.meus(self.sub.atores,50)[0].componentes[0]
        self.assertEqual(list(map(len,comp.lotes)),[2048,2048,5])
        self.assertEqual(self.conferir(50)['instancias'],4101)

    def test_limpeza_recusa_celula_ausente_e_etapas_contraditorias(self):
        self.garantir(30)
        todos = self.sub.get_all_level_actors()
        ultimo = self.sub.atores.pop()
        with self.assertRaisesRegex(RuntimeError,'Limpeza bloqueada'):
            self.limpar()
        self.assertEqual(self.sub.atores,todos[:-1])
        self.sub.atores.append(ultimo)
        ultimo.props['tags'].append('CC_E40')
        self.assertNotIn(ultimo,m.meus(self.sub.atores,30))
        self.assertNotIn(ultimo,m.meus(self.sub.atores,40))
        with self.assertRaisesRegex(RuntimeError,'Limpeza bloqueada'):
            self.limpar()
        self.assertEqual(self.sub.atores,todos)
        self.assertEqual(len(self.u.transacoes),1)

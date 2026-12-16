"""Exercita as entradas numéricas, os limites da sessão e o salvamento seletivo."""
import json
import runpy
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace as NS
from unittest import TestCase
from unittest.mock import patch, Mock

from cidade import editor as ed, montagem as m, chao
from cidade.recursos import ladrilho, REPETICAO
from cidade.dados import _png
if __package__:
    from . import test_montagem as duplo
    from .test_integracao import exemplo
else:
    import test_montagem as duplo
    from test_integracao import exemplo


class _Terreno(duplo._Ator):
    def __init__(self):
        super().__init__('Landscape',classe=(duplo._HISM,0))
        def ponto(i,j):
            return NS(get_world_location=lambda:NS(x=i*12600-100800,y=j*12600-100800,z=0))
        self.grade = [ponto(i,j) for i in range(16) for j in range(16)]

    def get_components_by_class(self,classe):
        return self.grade


class _Inicio(duplo._Ator):
    def get_actor_location(self):
        return duplo.Vetor(0.,0.,115.)


class _Pacote:
    def __init__(self, nome):
        self.nome = nome

    def get_name(self):
        return self.nome


class Console(TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.pasta = Path(tmp.name).resolve()
        (self.pasta/'LyraStarterGame.uproject').touch()
        self.d = exemplo()
        self.d.resumo.update(ruas_origem=len(self.d.ruas),ruas_recortadas=0,avisos=[])
        self.log = []
        self.t = _Terreno()
        self.t.props['landscape_material'] = NS(get_path_name=lambda:chao.nome_material(self.d)+'.Material')
        self.sub = duplo._Editor()
        self.sub.atores.extend([self.t,_Inicio('Start')])
        self.pacotes = [_Pacote(n) for n in (ed.MAPA,ed.EXTERNOS[0]+'AAA','/Game/Outro',
                                           ed.MAPA+'Extra','/CalmonRoyale/Outro')]
        self.salvos = []
        def salvar(pacotes,dirty):
            self.assertTrue(dirty)
            for p in pacotes:
                self.salvos.append(p.get_name())
                self.pacotes.remove(p)
            return True
        u=self.u=duplo._Unreal()
        u.log=self.log.append
        u.PlayerStart=_Inicio
        u.LandscapeProxy=u.Landscape=_Terreno
        u.LandscapeComponent=object
        u.Paths=NS(project_dir=lambda:str(self.pasta),convert_relative_path_to_full=str)
        u.EditorActorSubsystem=duplo._Editor
        u.UnrealEditorSubsystem=object
        self.play=None
        self.nivel=ed.MAPA
        self.descs=[]
        u.WorldPartitionBlueprintLibrary=NS(get_actor_descs=lambda:self.descs)
        mundo=NS(get_editor_world=lambda:NS(get_path_name=lambda:self.nivel+'.World'),get_game_world=lambda:self.play)
        u.get_editor_subsystem=lambda classe:self.sub if classe is duplo._Editor else mundo
        u.SystemLibrary=NS(get_console_variable_int_value=lambda k:{'r.Streaming.PoolSize':1500,
            'r.Shadow.Virtual.Enable':0}.get(k,1),get_component_bounds=lambda c:(duplo.Vetor(0,0,0),None,1))
        u.EditorLoadingAndSavingUtils=NS(get_dirty_map_packages=lambda:self.pacotes,
                get_dirty_content_packages=lambda:[],save_packages=salvar)
        class Recursos(duplo._Recursos):
            def malha(self,nome):
                mesh=super().malha(nome)
                mesh.get_name=lambda:nome
                return mesh
        for d in [patch.object(ed,'RAIZ',self.pasta),patch.object(m,'Recursos',Recursos),
                  patch.object(ed,'carregar',return_value=self.d),
                  patch.object(duplo._HISM,'get_cull_distances',lambda c:c.culling,create=True),
                  patch.object(duplo._Componente,'get_material',lambda c,slot:c.material,create=True)]:
            d.start()
            self.addCleanup(d.stop)

    def rodar(self,n):
        return ed.executar(self.u,n,self.pasta)

    def test_entradas_console_em_projeto_errado(self):
        pasta=Path(__file__).resolve().parents[1]
        arquivos=sorted(pasta.glob('[0-9][0-9]-*.py'))
        self.assertEqual([int(p.name[:2]) for p in arquivos],[10,20,30,31,40,50,60])
        self.u.log_error=self.log.append
        with patch.dict(sys.modules,{'unreal':self.u}):
            for p in arquivos:
                with self.assertRaisesRegex(RuntimeError,'LyraStarterGame'):
                    runpy.run_path(str(p))
        self.assertTrue(all(s.startswith('Calmon •') for s in self.log))
        self.assertFalse(self.salvos)
        self.assertEqual(self.sub.tentativas,0)

    def test_mapa_particao_play(self):
        self.nivel='/Game/Lobby'
        with self.assertRaisesRegex(RuntimeError,'Abra'):
            self.rodar(31)
        self.nivel=ed.MAPA
        self.play=object()
        with self.assertRaisesRegex(RuntimeError,'Encerre'):
            self.rodar(20)
        self.play=None
        self.descs.append(NS(name='CC_A',label='CC • 30 • HISM 0003'))
        with self.assertRaisesRegex(RuntimeError,'Carregue'):
            self.rodar(31)
        self.descs.clear()
        self.t.grade.pop()
        with self.assertRaisesRegex(RuntimeError,'256'):
            self.rodar(20)
        self.assertFalse(self.salvos)

    def test_salva_somente_no_fim_e_nao_atinge_vizinhos(self):
        with self.assertRaisesRegex(RuntimeError,'20 primeiro'):
            self.rodar(40)
        for n in (20,30,40,50):
            self.rodar(n)
            anterior=self.sub.tentativas
            self.rodar(n)
            self.assertEqual(self.sub.tentativas,anterior)
        self.assertFalse(self.salvos)
        self.rodar(31)
        with self.assertRaisesRegex(RuntimeError,'30 ausente'):
            self.rodar(60)
        self.assertFalse(self.salvos)
        self.rodar(30)
        self.rodar(60)
        self.assertEqual(self.salvos,[ed.MAPA,ed.EXTERNOS[0]+'AAA'])
        self.rodar(60)
        self.assertEqual(len(self.salvos),2)
        rel=json.loads((self.pasta/'Cache/relatorio_60.json').read_text(encoding='utf8'))
        self.assertIsNone(rel['fps_medido'])
        self.assertEqual(rel['etapas']['40']['itens']['pontos'],45)
        self.assertGreater(rel['orcamento']['chamadas_estimadas_centro'],0)
        self.assertTrue(all(s.startswith('Calmon •') for s in self.log))

    def test_ponto_incompativel_ou_marco_faltante_bloqueia_gravacao(self):
        for n in (20,30,40,50):
            self.rodar(n)
        self.d.resumo['pontos_origem']+=1
        with self.assertRaisesRegex(RuntimeError,'pontos'):
            self.rodar(60)
        self.d.resumo['pontos_origem']-=1
        primeiro=m.meus(self.sub.atores,40)[0]
        primeiro.props['tags']=[s for s in primeiro.props['tags'] if not s.startswith('CC_R_igreja_')]
        with self.assertRaisesRegex(RuntimeError,'igreja'):
            self.rodar(60)
        self.assertFalse(self.salvos)
        self.assertTrue((self.pasta/'Cache/pendencias_60.json').is_file())

    def test_texturas_procedurais_independentes(self):
        imagens={ladrilho(tipo,32) for tipo in REPETICAO}
        self.assertEqual(len(imagens),5)
        self.assertTrue(all(t.startswith(b'\x89PNG') for t in imagens))
        self.assertEqual(ladrilho('pedra',32),ladrilho('pedra',32))

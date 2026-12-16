"""Verificações de materiais, persistência, HLOD e compatibilidade da biblioteca."""
from pathlib import Path
import tempfile
import unittest
from types import SimpleNamespace as NS
from unittest.mock import MagicMock

from cidade import recursos as r


class Ativo:
    def __init__(self,nome):
        self.nome=nome
        self.valores={}
    def get_path_name(self):
        return self.nome+'.Teste'
    def set_editor_property(self,k,v):
        self.valores[k]=v
    def get_editor_property(self,k):
        return self.valores.get(k)


class Recursos(unittest.TestCase):
    def setUp(self):
        pasta = tempfile.TemporaryDirectory()
        self.addCleanup(pasta.cleanup)
        self.p = Path(pasta.name)
        self.u = u = MagicMock()
        self.log = []
        u.LinearColor = lambda *v:v
        u.Material = u.MaterialInstanceConstant = u.HLODLayer = u.Blueprint = Ativo
        u.Paths.convert_relative_path_to_full.return_value = str(self.p)
        self.lib=u.EditorAssetLibrary
        self.assets={}
        self.lib.does_asset_exist.side_effect=lambda nome:nome in self.assets
        self.lib.load_asset.side_effect=lambda nome:self.assets[nome]
        self.lib.save_loaded_asset.side_effect=lambda obj,*a: self.assets.setdefault(obj.nome,obj)
        self.lib.set_metadata_tag.side_effect=lambda obj,k,v:obj.set_editor_property(k,v)
        self.lib.get_metadata_tag.side_effect=lambda obj,k:obj.get_editor_property(k)
        u.AssetToolsHelpers.get_asset_tools.return_value.create_asset.side_effect=lambda nome,base,*a:Ativo(base+'/'+nome)
        u.MaterialEditingLibrary.create_material_expression.side_effect=lambda m,t,x,y:Ativo('no')
        self.rec=r.Recursos(u,self.p,self.log.append)

    def test_cor_em_espaco_linear(self):
        self.assertEqual(r.linear(self.u,'FF0000'),(1.,0.,0.,1.))
        self.assertAlmostEqual(r.linear(self.u,'808080')[1],.21586,places=5)

    def test_compartilha_mestre_e_recusa_pacotes_estranhos(self):
        a=self.rec.material('FFEEDD')
        self.assertIs(a,self.rec.material('FFEEDD'))
        self.rec.material('CCAAEE')
        self.assertEqual(len(self.assets),3)
        self.assertEqual(self.u.MaterialEditingLibrary.recompile_material.call_count,1)
        segunda=r.Recursos(self.u,self.p,self.log.append)
        self.assertIs(a,segunda.material('FFEEDD'))
        self.assertEqual(self.lib.save_loaded_asset.call_count,3)
        a.valores.clear()
        with self.assertRaisesRegex(RuntimeError,'Conflito'):
            r.Recursos(self.u,self.p,self.log.append).material('FFEEDD')

    def test_hlod_celula_e_carregamento(self):
        camada=self.rec.hlod()
        self.assertEqual(camada.valores['cell_size'],50400)
        self.assertEqual(camada.valores['loading_range'],110000.)
        self.assertTrue(camada.valores['is_spatially_loaded'])
        self.assertEqual(camada.valores['layer_type'],self.u.HLODLayerType.INSTANCING)

    def test_nao_faz_escrita_fora_do_registro(self):
        raiz=self.rec.raiz/'Cidade/V1/Cores'
        raiz.mkdir(parents=True)
        p=raiz/'MI_CC_Tinta_FFEEBB.uasset'
        p.write_bytes(b'original')
        with self.assertRaisesRegex(RuntimeError,'fora do registro'):
            self.rec.material('FFEEBB')
        self.assertEqual(p.read_bytes(),b'original')
        self.lib.save_loaded_asset.assert_not_called()

    def test_nao_salva_instancia_incompleta(self):
        self.u.MaterialEditingLibrary.set_material_instance_vector_parameter_value.return_value=False
        with self.assertRaisesRegex(RuntimeError,'Parâmetro'):
            self.rec.material('123456')
        self.assertEqual(len(self.assets),1)
        self.assertTrue(all('M_CC_' in nome for nome in self.assets))

    def test_blueprint_compilado_uma_vez(self):
        subsistema=self.u.get_engine_subsystem.return_value
        subsistema.add_new_subobject.return_value=(object(),'')
        self.rec.classe('HISM',24)
        self.rec.classe('HISM',24)
        self.assertEqual(subsistema.add_new_subobject.call_count,24)
        self.u.BlueprintEditorLibrary.compile_blueprint.assert_called_once()
        self.assertEqual(self.lib.save_loaded_asset.call_count,1)

    def test_falha_de_criacao_de_componente(self):
        self.u.get_engine_subsystem.return_value.add_new_subobject.return_value=(None,'classe não disponível')
        with self.assertRaisesRegex(RuntimeError,'classe não disponível'):
            self.rec.classe('Via',8)
        self.lib.save_loaded_asset.assert_not_called()

    def test_nanite_em_copia_nao_altera_engine(self):
        self.u.StaticMesh=Ativo
        self.u.SystemLibrary.get_console_variable_int_value.return_value=1
        self.lib.duplicate_asset.side_effect=lambda src,nome:Ativo(nome)
        self.assets['/Engine/BasicShapes/Sphere']=origem=Ativo('original')
        self.assets['/Engine/BasicShapes/Cube']=Ativo('cubo')
        sm=self.u.get_editor_subsystem.return_value
        sm.get_nanite_settings.return_value=Ativo('opcoes')
        esfera=self.rec.malha('Sphere')
        self.rec.malha('Cube')
        self.assertEqual(self.lib.duplicate_asset.call_count,1)
        self.assertIs(sm.set_nanite_settings.call_args[0][0],esfera)
        self.assertIsNot(origem,esfera)
        self.assertFalse(origem.valores)
        self.assertIn('Sphere',self.rec.nanite)

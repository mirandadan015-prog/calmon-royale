"""Testes do raster do chão e contratos de editor em memória."""
import struct
import unittest
from unittest.mock import MagicMock, patch
from tempfile import TemporaryDirectory
from pathlib import Path
import zlib

from cidade import chao
from cidade.dados import Dados, Rua


class Papel:
    def __init__(self):
        self.props = {}
        self.edicoes = 0

    def set_editor_property(self,k,v):
        self.props[k] = v

    def get_editor_property(self,k):
        return self.props.get(k)

    def modify(self):
        self.edicoes += 1


def fontes():
    return Dados([Rua([(-1008,0),(0,0),(1008,0)],10,'primary'),
                  Rua([(0,-1008),(0,0)],6,'residential')], [], [], lambda x,y:0)


class Chao(unittest.TestCase):
    def test_distancia_bordas_orientacao_e_transicao(self):
        n = 505
        vals = chao.mascara(fontes(),n)
        def ler(x,y):
            return vals[((1008+y)//4)*n+(1008+x)//4]
        self.assertEqual(len(vals),n*n)
        for xy in ((-1008,0),(0,-1008),(0,0),(0,24),(1008,0),(52,24)):
            self.assertEqual(ler(*xy),0)
        for xy in ((-1008,-1008),(1008,1008),(0,1008),(60,60)):
            self.assertEqual(ler(*xy),255)
        self.assertGreater(ler(800,40),0)
        self.assertLess(ler(800,40),255)
        self.assertLess(ler(800,36),ler(800,44))

    def test_nao_aceita_gerar_sem_ruas(self):
        with self.assertRaises(ValueError):
            chao.mascara(Dados([],[],[],lambda x,y:0))

    def test_png_tres_canais_deterministico_e_integridade(self):
        n = 128
        a = chao.png(fontes(),n)
        self.assertEqual(a,chao.png(fontes(),n))
        self.assertEqual(a[:8],b'\x89PNG\r\n\x1a\n')
        pos = 8
        blocos = {}
        while pos < len(a):
            tam, tag = struct.unpack_from('>I4s',a,pos)
            fim = pos+8+tam
            self.assertEqual(zlib.crc32(a[pos+4:fim]),struct.unpack_from('>I',a,fim)[0])
            blocos[tag] = a[pos+8:fim]
            pos = fim+4
        self.assertEqual(struct.unpack('>IIBBBBB',blocos[b'IHDR']),(n,n,8,2,0,0,0))
        bruto = zlib.decompress(blocos[b'IDAT'])
        linhas = [bruto[k*(1+3*n)+1:(k+1)*(1+3*n)] for k in range(n)]
        self.assertEqual(linhas[n//2][0],0)
        self.assertEqual(linhas[0][0],255)
        self.assertGreater(len(set(linhas[-1][1::3])),40)
        self.assertGreater(len(set(linhas[-1][2::3])),50)

    def test_grafo_tem_pesos_escala_e_dois_usos_da_mesma_textura(self):
        u = MagicMock()
        nos = []
        def novo(mat,tipo,x,y):
            obj = Papel()
            nos.append((tipo,obj))
            return obj
        ed = u.MaterialEditingLibrary
        ed.create_material_expression.side_effect = novo
        tex = object()
        chao._grafo(u,Papel(),tex)
        mesmos = [a.props['texture'] for t,a in nos if t is u.MaterialExpressionTextureSample]
        self.assertEqual(mesmos,[tex,tex])
        pesos = [a.props['parameter_name'] for t,a in nos if t is u.MaterialExpressionLandscapeLayerSample]
        self.assertEqual(pesos,['Terra','Caatinga','Calcamento'])
        self.assertIn((1-1/chao.TAMANHO)/201600.,[a.props.get('const_b') for t,a in nos])
        self.assertEqual(ed.connect_material_property.call_count,2)
        ed.connect_material_expressions.return_value = False
        with self.assertRaises(RuntimeError):
            chao._grafo(u,Papel(),tex)

    def test_versao_preexistente_segura_e_idempotente(self):
        u = MagicMock()
        d = fontes()
        u.Landscape = Papel
        u.Material = Papel
        t, m = Papel(), Papel()
        u.get_editor_subsystem.return_value.get_all_level_actors.return_value = [t]
        lib = u.EditorAssetLibrary
        lib.does_asset_exist.return_value = True
        lib.load_asset.return_value = m
        lib.get_metadata_tag.return_value = 'editor manual'
        with self.assertRaisesRegex(RuntimeError,'preservado'):
            chao.aplicar(u,d,None,lambda txt:None)
        self.assertEqual(t.edicoes,0)
        lib.get_metadata_tag.return_value = chao._codigo(d)
        for _ in range(2):
            self.assertEqual(chao.aplicar(u,d,None,lambda txt:None),chao.nome_material(d))
        self.assertEqual(t.edicoes,1)
        self.assertIs(t.props['landscape_material'],m)
        lib.save_loaded_asset.assert_not_called()
        anterior = chao.nome_material(d)
        d.assinatura = 'mapa-revisto'
        self.assertNotEqual(anterior,chao.nome_material(d))

    def test_importa_textura_convencional_sem_substituir_cache(self):
        u = MagicMock()
        u.Texture2D = Papel
        pasta = TemporaryDirectory()
        self.addCleanup(pasta.cleanup)
        raiz = Path(pasta.name)
        u.Paths.convert_relative_path_to_full.return_value = raiz
        u.EditorAssetLibrary.does_asset_exist.return_value = False
        codigo = 'teste'
        nome = chao.PASTA + 'T_Bioma_teste'
        u.AssetImportTask.return_value.get_editor_property.return_value = [nome + '.T_Bioma_teste']
        tex = Papel()
        tex.get_path_name = lambda: nome + '.T_Bioma_teste'
        tex.props['virtual_texture_streaming'] = True
        u.EditorAssetLibrary.load_asset.return_value = tex
        with patch.object(chao, 'png', return_value=b'arquivo-procedural'):
            r = chao._textura(u,fontes(),raiz,codigo,lambda txt:None)
            self.assertIs(r,tex)
            self.assertFalse(tex.props['virtual_texture_streaming'])
            self.assertTrue(tex.props['srgb'])
            u.EditorAssetLibrary.save_loaded_asset.assert_called_once_with(tex,False)
            cache = raiz / 'Cache/T_Bioma_teste.png'
            self.assertEqual(cache.read_bytes(),b'arquivo-procedural')
            cache.write_bytes(b'alterado')
            with self.assertRaisesRegex(RuntimeError,'diverge'):
                chao._textura(u,fontes(),raiz,codigo,lambda txt:None)
            self.assertEqual(cache.read_bytes(),b'alterado')

    def test_paisagem_ausente_ou_ambigua(self):
        for atores in ([],[Papel(),Papel()]):
            u = MagicMock()
            u.Landscape = Papel
            u.get_editor_subsystem.return_value.get_all_level_actors.return_value = atores
            with self.assertRaisesRegex(RuntimeError,'paisagem'):
                chao.aplicar(u,fontes(),None,lambda txt:None)
            u.AssetToolsHelpers.get_asset_tools.assert_not_called()

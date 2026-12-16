"""Fontes sintéticas, sem acesso ao editor, à instalação local nem à rede."""
import json
import math
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch
import zlib

from cidade import dados as d


def _bloco(tipo, corpo):
    return struct.pack(">I", len(corpo)) + tipo + corpo + struct.pack(">I", zlib.crc32(tipo+corpo))


def _png(arquivo, n=2017, bits=16, adam=0):
    cab = struct.pack(">IIBBBBB", n,n,bits,0,0,0,adam)
    corpo = zlib.compress(arquivo)
    return (b"\x89PNG\r\n\x1a\n" + _bloco(b"IHDR",cab) + _bloco(b"IDAT",corpo[:12])
            + _bloco(b"IDAT",corpo[12:]) + _bloco(b"IEND",b""))


def _relevo(valores):
    linha = b"\0"+b"\x80\0"*2017
    bruto = bytearray(linha*2017)
    for (x,y),valor in valores.items():
        pos = (1008+y)*len(linha) + 1 + (1008+x)*2
        struct.pack_into(">H", bruto, pos, valor)
    return _png(bruto)


def _rua(*pts):
    return dict(nome="Rua", tipo="residential", largura_m="5,5", pts_m=list(pts))


class TestDados(unittest.TestCase):
    def test_cruzamento_sem_vertices_internos(self):
        self.assertEqual(d.recortar_rua([(-1100, -1100),(1100,1100)]),
                         [[(-1008,-1008),(1008,1008)]])
        self.assertEqual(d.recortar_rua([(0, 2000),(0,-2000)]), [[(0,1008),(0,-1008)]])
        self.assertEqual(d.recortar_rua([(1,5),(1,5)]), [])
        self.assertEqual(d.recortar_rua([(0, 1009),(1,1009)]), [])
        self.assertEqual(d.recortar_rua([(0, 1008),(1,1008)]), [[(0,1008),(1,1008)]])
        self.assertEqual(d.recortar_rua([(1009,1007),(1007,1009)]), []) # toca quina

    def test_reentra_sem_criar_atalho_na_borda(self):
        dados = {"ruas":[_rua((0,0),(1100,0),(1100,100),(0,100)), _rua((0,1400),(0,1600))]}
        ruas, _, _, _, resumo = d._extrair(dados)
        self.assertEqual(len(ruas),2)
        self.assertEqual(ruas[0].pts,[(0,0),(1008,0)])
        self.assertEqual(ruas[1].pts,[(1008,100),(0,100)])
        self.assertEqual(ruas[0].largura,5.5)
        self.assertEqual(resumo["ruas_origem"],2)
        self.assertEqual(resumo["ruas_recortadas"],1)
        self.assertEqual(sum(resumo["excluidos"].values()),1)

    def test_anel_recortado_e_centro_da_praca(self):
        area = {"Nome":"PRAÇA RUI BARBOSA",
                "pts_m":[[0,0],[24,0],[24,48],[0,48],[0,0]]}
        _, areas, _, centro, _ = d._extrair({"ruas":[_rua((0,0),(2,3))],"áreas":[area]})
        self.assertEqual(len(areas[0].pts),4)
        self.assertEqual(centro,(12.,24.))
        poligono = d.recortar_area([(-1020,-1020),(1020,-1020),(1020,1020),(-1020,1020)])
        self.assertEqual(set(poligono),{(-1008,-1008),(-1008,1008),(1008,1008),(1008,-1008)})
        self.assertEqual(d.recortar_area([(1100,0),(1100,20),(1200,0)]), [])

    def test_197_ruas_parciais_e_45_pontos_sem_filtro(self):
        ruas = [_rua((0,y),(1300,y)) for y in range(197)]
        ruas.extend(_rua((5,-y),(10,-y)) for y in range(274))
        nomes = ["Hospital","Escola","Rodoviária","Prefeitura","Banco","Feira Livre","Quadra","Igreja","Posto"]
        pontos = [dict(nome=nomes[i%9],x_m=i,y_m=22,tipo="qualquer") for i in range(45)]
        vias, _, marcos, _, resumo = d._extrair({"ruas":ruas,"pontos":pontos})
        self.assertEqual((len(vias),len(marcos)),(471,45))
        self.assertEqual(resumo["ruas_recortadas"],197)
        self.assertEqual(resumo["excluidos"],{})
        self.assertEqual([p.x for p in marcos],list(range(45)))
        self.assertEqual(set(p.nome for p in marcos),set(nomes))

    def test_variantes_inclusao_e_avisos(self):
        rua = _rua((0,0),(3,10))
        pontos = [{"nome":"mercado","pos_m":[8,7]}, {"name":"Matriz","pts_m":[[1,2]]},
                  ["Praça Ruy Barbosa", "square", 4, 5], ["Feira", [9,10]], [7,8,"estádio"],
                  {"nome":"limite","x":1008,"y":1008}, {"xy_m":[1009,-1]}, {"y":8}]
        _, _, marcos, centro, resumo = d._extrair({"ruas":[rua],"pontos":pontos})
        self.assertEqual(len(marcos),6)
        self.assertEqual(centro, (4,5))
        self.assertEqual(marcos[2].tipo,"square")
        self.assertEqual(marcos[-1].x,1008)
        self.assertEqual(sum(resumo["excluidos"].values()),2)
        self.assertTrue(any("pontos[6]" in msg for msg in resumo["avisos"]))
        _, _, marcos, _, _ = d._extrair({"ruas":[rua],
                                        "pontos":{"Casa":[1,2],"Igreja":{"X":1,"Y":2}}})
        self.assertEqual([p.nome for p in marcos],["Casa","Igreja"])

    def test_png_real_relevo_metros_e_topo(self):
        with tempfile.TemporaryDirectory() as tmp:
            pasta = Path(tmp)
            png = _relevo({(0,0):32768,(1,0):33024,(1,1):33152,(0,1):32640,
                           (808,0):38000,(809,0):39000,(-1008,-1008):32640})
            (pasta/d.ALTURA).write_bytes(png)
            origem = {"ruas":[_rua((-5,0),(12,0))],"pontos":{"Praça Ruy Barbosa":[8,0]}}
            caminho = pasta/d.DADOS
            caminho.write_text(json.dumps(origem),encoding="utf-8-sig")
            antes = {p.name:p.read_bytes() for p in pasta.iterdir()}
            dados = d.carregar(pasta)
            self.assertEqual(dados.centro,(8,0))
            self.assertEqual(dados.topo,(808,0))
            self.assertEqual(dados.z(0,1),-1)
            self.assertEqual(dados.z(1,0),2)
            self.assertEqual(dados.z(.5,.5),1)
            self.assertEqual(dados.z(-1009,-1200),-1)
            self.assertEqual(dados.z(1008,1008),0)
            self.assertEqual(dados.assinatura,d.carregar(pasta).assinatura)
            self.assertEqual(antes,{p.name:p.read_bytes() for p in pasta.iterdir()})
            json.dumps(dados.resumo,allow_nan=False)
            caminho.write_text(json.dumps(origem),encoding="utf-8")
            self.assertNotEqual(dados.assinatura,d.carregar(pasta).assinatura)

    def test_altura_empatada_mais_proxima_e_centro_fracionario(self):
        plano = d._png(_relevo({(101,200):48000,(300,300):48000}))
        topo = d._topo(plano,(120.4,175.2))
        self.assertEqual(topo,(101,200))
        self.assertLessEqual(math.dist(topo,(120.4,175.2)),800)

    def test_rejeita_fontes_ausentes_ou_invalidas(self):
        with tempfile.TemporaryDirectory() as tmp, self.assertRaisesRegex(ValueError,d.ALTURA):
            d.carregar(Path(tmp))
        for cab in (_png(b"",n=9),_png(b"",bits=8),_png(b""), _png(b"")[:-1]+b"x"):
            with self.assertRaises(ValueError):
                d._png(cab)
        for meta in ({"eixo_y":"norte"},{"axes":{"x":"west"}},{"xy_units":"cm"},{"north_up":False}):
            with self.assertRaisesRegex(ValueError,"metadados|metros"):
                d._extrair({"meta":meta,"ruas":[_rua([0,0],[2,1])]})

    def test_cinco_filtros_png(self):
        alvo = b"\x80\x80\x81\x00"
        linhas = (b"\x00"+alvo+b"\x01\x80\x80\x01\x80"+b"\x02\0\0\0\0"
                  +b"\x03\x40\x40\x01\xc0"+b"\x04\0\0\0\0")
        self.assertEqual(list(d._desfiltrar(linhas,2,5)),[32896,33024]*5)

    def test_adam7(self):
        n = 9
        padrao = ((0,0,8,8),(4,0,8,8),(0,4,4,8),(2,0,4,4),(0,2,2,4),(1,0,2,2),(0,1,1,2))
        linhas = []
        for x, y, dx, dy in padrao:
            for j in range(y,n,dy):
                linhas.append(b"\0" + b"".join(struct.pack(">H", j*n+i) for i in range(x,n,dx)))
        with patch.object(d,"N",n):
            valores = d._png(_png(b"".join(linhas),n,adam=1))
        self.assertEqual(list(valores),list(range(n*n)))


if __name__ == "__main__":
    unittest.main()

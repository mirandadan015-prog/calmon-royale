"""Fontes locais do terreno. Python 3.9+, sem dependências ou gravações."""
from array import array
from collections import Counter
from dataclasses import dataclass, field
from typing import Callable
from hashlib import sha256
import json
import math
from pathlib import Path
import re
import struct
import sys
import unicodedata
import zlib

ALTURA = "MiguelCalmon_Heightmap_2017.png"
DADOS = "MiguelCalmon_dados.json"
N = 2017
RAIO = (N - 1) // 2
ZERO = 32768


@dataclass
class Rua:
    pts: list
    largura: float
    tipo: str
    nome: str = ""


@dataclass
class Area:
    pts: list
    nome: str = ""
    tipo: str = "praca"


@dataclass
class Ponto:
    x: float
    y: float
    nome: str
    tipo: str = ""


@dataclass
class Dados:
    ruas: list
    areas: list
    pontos: list
    z: Callable[[float, float], float]
    centro: tuple = (0., 0.)
    topo: tuple = (0., 0.)
    resumo: dict = field(default_factory=dict)
    assinatura: str = ""


def _desfiltrar(dados, largura, linhas):
    """Reconstrói os filtros PNG por byte, antes da conversão de endian."""
    anterior = bytearray(largura * 2)
    valores = array("H")
    for y in range(linhas):
        pos = y * (largura * 2 + 1)
        filtro = dados[pos]
        linha = bytearray(dados[pos + 1:pos + largura * 2 + 1])
        if filtro == 1:
            for i in range(2, len(linha)):
                linha[i] = (linha[i] + linha[i-2]) & 255
        elif filtro == 2:
            linha = bytearray((a + b) & 255 for a, b in zip(linha, anterior))
        elif filtro in (3, 4):
            for i, valor in enumerate(linha):
                a = linha[i-2] if i >= 2 else 0
                b = anterior[i]
                if filtro == 3:
                    pred = (a + b) // 2
                else:
                    c = anterior[i-2] if i >= 2 else 0
                    p = a + b - c
                    da, db, dc = abs(p-a), abs(p-b), abs(p-c)
                    pred = a if da <= db and da <= dc else b if db <= dc else c
                linha[i] = (valor + pred) & 255
        elif filtro != 0:
            raise ValueError("filtro PNG inválido")
        valores.frombytes(linha)
        anterior = linha
    if sys.byteorder == "little":
        valores.byteswap()
    return valores


def _png(arquivo):
    """Verifica cabeçalho, CRCs, fim do fluxo zlib e tamanho das linhas."""
    if not arquivo.startswith(b"\x89PNG\r\n\x1a\n"):
        raise ValueError("assinatura PNG inválida")
    pos, compactado = 8, bytearray()
    while pos + 12 <= len(arquivo):
        tam, tag = struct.unpack_from(">I4s", arquivo, pos)
        fim = pos + tam + 8
        if fim + 4 > len(arquivo):
            raise ValueError("bloco PNG incompleto")
        bloco = arquivo[pos+8:fim]
        if zlib.crc32(bloco, zlib.crc32(tag)) != struct.unpack_from(">I", arquivo, fim)[0]:
            raise ValueError("CRC incorreto no PNG")
        if pos == 8:
            if tag != b"IHDR" or tam != 13:
                raise ValueError("cabeçalho PNG ausente ou inválido")
            w, h, bits, cor, comp, filtro, entrelacado = struct.unpack(">IIBBBBB", bloco)
            if (w, h) != (N, N):
                raise ValueError(f"resolução {w} × {h}, esperado {N} × {N}")
            if (bits, cor) != (16, 0):
                raise ValueError("o relevo exige tons de cinza de 16 bits sem alfa")
            if comp or filtro or entrelacado > 1:
                raise ValueError("formato PNG inválido")
        elif tag == b"IHDR":
            raise ValueError("cabeçalho PNG repetido")
        elif tag == b"IDAT":
            compactado.extend(bloco)
        elif tag == b"IEND" and tam == 0:
            if fim + 4 != len(arquivo):
                raise ValueError("bytes extras após IEND")
            break
        pos = fim + 4
    else:
        raise ValueError("PNG incompleto, sem IEND")

    # Os sete passos de Adam7 ou uma única passagem para PNG sem entrelaçamento.
    passos = [(0,0,8,8), (4,0,8,8), (0,4,4,8), (2,0,4,4),
              (0,2,2,4), (1,0,2,2), (0,1,1,2)] if entrelacado else [(0,0,1,1)]
    planos = []
    for x, y, dx, dy in passos:
        nx, ny = len(range(x, w, dx)), len(range(y, h, dy))
        passo = 1 + 2 * nx
        planos.append((x, y, dx, dy, nx, ny, passo))
    total = sum(ny * passo for *_, ny, passo in planos)
    stream = zlib.decompressobj()
    bruto = stream.decompress(compactado, total + 1)
    if len(bruto) != total or not stream.eof or stream.unused_data:
        raise ValueError("dados PNG incompletos ou incompatíveis com a resolução")
    valores = array("H", [0]) * (w*h) if entrelacado else None
    pos = 0
    for x, y, dx, dy, nx, ny, passo in planos:
        fatia = bruto[pos:pos+ny*passo]
        plano = _desfiltrar(fatia, nx, ny)
        if entrelacado:
            for j in range(ny):
                inicio = (y+j*dy)*w
                valores[inicio+x:inicio+w:dx] = plano[j*nx:(j+1)*nx]
        else:
            valores = plano
        pos += len(fatia)
    return valores


def _texto(valor):
    s = unicodedata.normalize("NFKD", str(valor)).encode("ascii", "ignore").decode()
    return re.sub("[^a-z0-9]+", " ", s.lower()).strip()


def _numero(n):
    if isinstance(n, bool):
        raise ValueError("número inválido")
    try:
        v = float(str(n).strip().replace(",", "."))
    except (ValueError, OverflowError):
        raise ValueError("número inválido") from None
    if not math.isfinite(v):
        raise ValueError("número inválido")
    return v


def _validar_eixos(dados):
    """Detecta metadados incompatíveis sem tentar espelhar os dados."""
    for fonte in (dados, dados.get("meta"), dados.get("metadata"), dados.get("metadados")):
        if not isinstance(fonte, dict):
            continue
        eixos = fonte.get("eixos", fonte.get("axes", {}))
        texto = _texto(eixos) if isinstance(eixos, str) else ""
        if not isinstance(eixos, dict):
            eixos = {}
        for eixo, valido in (("x", ("leste", "east")), ("y", ("sul", "south"))):
            valor = _texto(eixos.get(eixo, eixos.get(eixo.upper(), fonte.get("eixo_"+eixo, ""))))
            if valor in ("norte","sul","leste","oeste","north","south","east","west") and valor not in valido:
                raise ValueError(f"direção incompatível para {eixo.upper()} nos metadados")
        if re.search(r"\b(x (oeste|west|north|norte|south|sul)|y (norte|north|east|leste|west|oeste))\b", texto):
            raise ValueError("eixos incompatíveis nos metadados")
        if fonte.get("north_up") is False or fonte.get("norte_para_cima") is False:
            raise ValueError("os metadados indicam que o norte não está no topo")
        unidade = _texto(fonte.get("unidade_xy", fonte.get("xy_units", "")))
        if unidade in ("cm", "centimetros", "km", "mm", "graus", "degrees", "px", "pixels"):
            raise ValueError("o JSON precisa usar coordenadas locais em metros")


def _dentro(p):
    return max(abs(p[0]), abs(p[1])) <= RAIO


def _limitar(v):
    return max(-RAIO, min(RAIO, v))


def _segmento(a, b):
    """Intervalo paramétrico de AB que pertence ao retângulo do Landscape."""
    inicio, fim = 0., 1.
    for x, y in zip(a, b):
        d = y-x
        if d == 0:
            if abs(x) > RAIO:
                return None
        else:
            baixo, alto = sorted(((-RAIO-x)/d, (RAIO-x)/d))
            inicio, fim = max(inicio, baixo), min(fim, alto)
            if inicio >= fim:  # tangência num único ponto
                return None

    def interpolar(t):
        if t == 0.:
            return a
        if t == 1.:
            return b
        return tuple(_limitar(round(x+(y-x)*t, 9)) for x,y in zip(a,b))
    return interpolar(inicio), interpolar(fim)


def recortar_rua(pts):
    """Preserva a ordem e separa as reentradas sem traçar uma rua na divisa."""
    partes = []
    for a, b in zip(pts, pts[1:]):
        trecho = _segmento(a, b)
        if not trecho or trecho[0] == trecho[1]:
            continue
        p, q = trecho
        if partes and _dentro(a) and partes[-1][-1] == p:
            partes[-1].append(q)
        else:
            partes.append([p, q])
    if len(partes) > 1 and pts[0] == pts[-1] and _dentro(pts[0]) and partes[0][0] == partes[-1][-1]:
        partes[0] = partes.pop()[:-1] + partes[0]
    return partes


def _limpar(pts):
    return [p for i, p in enumerate(pts) if not i or p != pts[i-1]]


def recortar_area(pts):
    """Sutherland-Hodgman. A aresta de fechamento do anel é implícita."""
    for eixo in (0, 1):
        for sentido in (-1, 1):
            if not pts:
                return []
            resultado = []
            anterior = pts[-1]
            for atual in pts:
                u = anterior[eixo]*sentido
                v = atual[eixo]*sentido
                if (u <= RAIO) != (v <= RAIO):
                    t = (RAIO-u)/(v-u)
                    k = 1-eixo
                    outra = anterior[k] + (atual[k]-anterior[k])*t
                    par = (sentido*RAIO, outra)
                    resultado.append(par if eixo == 0 else par[::-1])
                if v <= RAIO:
                    resultado.append(atual)
                anterior = atual
            pts = _limpar(resultado)
    if len(pts) > 1 and pts[0] == pts[-1]:
        pts.pop()
    return pts


def _centroide(pts):
    soma = x = y = 0.
    for a, b in zip(pts, pts[1:]+pts[:1]):
        termo = a[0]*b[1]-a[1]*b[0]
        soma += termo
        x += (a[0]+b[0])*termo
        y += (a[1]+b[1])*termo
    if abs(soma) < 1e-6:
        raise ValueError("polígono vazio, externo ou sem área")
    return x/(3*soma), y/(3*soma)


def _topo(alturas, centro):
    """Maior amostra do círculo. Em empate, escolher a mais perto da praça."""
    x, y = centro
    melhor = (-1, -math.inf)
    destino = None
    for j in range(max(-RAIO, math.ceil(y-800)), min(RAIO, math.floor(y+800))+1):
        alcance = math.sqrt(max(0., 800**2-(j-y)**2))
        a = max(-RAIO, math.ceil(x-alcance))
        b = min(RAIO, math.floor(x+alcance))
        if a > b:
            continue
        pos = (j+RAIO)*N + RAIO
        linha = alturas[pos+a:pos+b+1]
        alto = max(linha)
        if alto < melhor[0]:
            continue
        # Evita varrer duas vezes milhões de pixels quando o relevo é plano.
        meio = min(b, max(a, round(x)))
        if linha[meio-a] == alto:
            i = meio
        else:
            i = min((a+k for k, v in enumerate(linha) if v == alto), key=lambda p: abs(x-p))
        nota = (alto, -((x-i)**2+(y-j)**2))
        if nota > melhor:
            melhor, destino = nota, (float(i),float(j))
    if destino is None:
        raise ValueError("não há amostras do terreno ao redor do centro")
    return destino


def _amostrar(alturas):
    def z(x,y):
        u, v = _limitar(x)+RAIO, _limitar(y)+RAIO
        i, j = min(int(u), N-2), min(int(v), N-2)
        a, b = u-i, v-j
        k = j*N + i
        norte = alturas[k]*(1-a) + alturas[k+1]*a
        sul = alturas[k+N]*(1-a) + alturas[k+N+1]*a
        return ((1-b)*norte + b*sul - ZERO)/128.
    return z


def _campo(obj, *campos, padrao=None):
    for chave in campos:
        if chave in obj and obj[chave] not in (None, ""):
            return obj[chave]
    return padrao


def _par(p):
    if isinstance(p, dict):
        if any(k in p for k in ("x", "x_m", "X", "X_m")):
            p = [_campo(p, "x_m", "x", "X", "X_m"), _campo(p, "y_m", "y", "Y", "Y_m")]
        else:
            p = _campo(p, "xy_m", "pt_m", "pos_m", "centro_m", "ponto_m", "coord_m", "coords_m",
                       "pts_m", "xy", "centro", "pos", "p", "coordinates", "coordenadas",
                       "p_m", "xy_metros", "coordenadas_m", "point_m", "pt", "posicao_m")
            if isinstance(p, dict):
                return _par(p)
    if isinstance(p, (list, tuple)) and len(p) == 1:
        p = p[0]
    if not isinstance(p, (list, tuple)) or len(p) != 2:
        raise ValueError("coordenadas ausentes ou incompatíveis")
    x, y = map(_numero, p)
    return x, y


def _registros(valor, pontos):
    if isinstance(valor, dict):
        return [dict(v, nome=v.get("nome") or v.get("name") or k) if isinstance(v, dict)
                else {"nome": k, "xy_m" if pontos else "pts_m": v} for k, v in valor.items()]
    if isinstance(valor, list):
        return valor
    raise ValueError("grupo de feições precisa ser uma lista ou objeto")


def _registro(item, pontos):
    if isinstance(item, dict):
        return {str(k).casefold():v for k,v in item.items()}
    if not isinstance(item, (tuple,list)) or not item:
        raise ValueError("registro inválido")
    if pontos:
        if isinstance(item[0], str) and not re.match(r"^[+\-\d.]", item[0]):
            if len(item)==2:
                return {"nome":item[0], "xy_m":item[1]}
            if len(item)==4 and isinstance(item[1],str) and not re.match(r"^[+\-\d.]", item[1]):
                return {"nome":item[0], "tipo":item[1], "xy_m":item[2:]}
            return {"nome":item[0], "xy_m":item[1:3], "tipo":item[3] if len(item)>3 else ""}
        return {"xy_m":item[:2], "nome":item[2] if len(item)>2 else "", "tipo":item[3] if len(item)>3 else ""}
    return {"pts_m":item}


def _extrair(obj):
    if not isinstance(obj, dict):
        raise ValueError("a raiz do JSON precisa ser um objeto")
    _validar_eixos(obj)
    ruas, areas, pontos = [], [], []
    saida = {"ruas": ruas, "areas": areas, "pontos": pontos}
    resumo = {"ruas_recortadas": 0}
    motivos, avisos = Counter(), []
    chaves = {_texto(k): v for k, v in obj.items()}
    for grupo in saida:
        registros = _registros(chaves.get(grupo, []), grupo=="pontos")
        resumo[grupo+"_origem"] = len(registros)
        for indice, bruto in enumerate(registros):
            try:
                item = _registro(bruto, grupo=="pontos")
                tags = item.get("tags") if isinstance(item.get("tags"), dict) else {}
                nome = str(_campo(item,"nome","name","titulo","label",padrao=tags.get("name", ""))).strip()
                tipo = str(_campo(item,"tipo","kind","type","categoria","classe","highway",
                                  padrao=_campo(tags, "highway","amenity","leisure","shop",padrao=""))).strip().lower()
                if grupo == "pontos":
                    x,y = _par(item)
                    if not _dentro((x,y)):
                        raise ValueError("fora do terreno")
                    pontos.append(Ponto(x, y, nome, tipo))
                    continue
                caminho = _campo(item, "pts_m", "poligono_m", "poly_m", "polygon_m", "vertices_m", "coords_m", "pts")
                if not isinstance(caminho, list):
                    raise ValueError("lista de vértices ausente")
                if (len(caminho)==1 and isinstance(caminho[0],list) and caminho[0]
                        and isinstance(caminho[0][0], (list,dict))):
                    caminho = caminho[0]
                pts = _limpar([_par(v) for v in caminho])
                if grupo == "areas":
                    poligono = recortar_area(pts)
                    _centroide(poligono)
                    areas.append(Area(poligono, nome, tipo or "praca"))
                    continue
                if len(pts) < 2:
                    raise ValueError("menos de dois vértices distintos")
                largura = _campo(item, "largura_m", "largura", "width_m", "width", padrao=tags.get("width"))
                if largura is None:
                    raise ValueError("largura ausente em largura_m")
                largura = _numero(largura)
                if not 0 < largura <= 100:
                    raise ValueError("largura fora da faixa de 0 a 100 m")
                partes = recortar_rua(pts)
                if not partes:
                    raise ValueError("sem extensão dentro do terreno")
                resumo["ruas_recortadas"] += int(any(not _dentro(p) for p in pts))
                ruas.extend(Rua(part, largura, tipo or "unclassified", nome) for part in partes)
            except ValueError as e:
                motivos[f"{grupo} — {e}"] += 1
                if grupo == "pontos":
                    avisos.append(f"Confira pontos[{indice}] — {e}")
    if not ruas:
        raise ValueError("Nenhuma rua utilizável em ruas[]. Confira pts_m e largura_m. " + str(dict(motivos)))

    def praca(objeto):
        return re.search(r"\bru[yi] barbosa\b", _texto(objeto.nome+" "+objeto.tipo))
    centro = next(((p.x,p.y) for p in pontos if praca(p)), None)
    if centro is None:
        centro = next((_centroide(a.pts) for a in areas if praca(a)), None)
    if centro is None:
        centro = 0.,0.
        avisos.append("Praça Ruy Barbosa não identificada pelo nome. Centro de referência em (0, 0).")
    if not areas:
        avisos.append("Nenhuma área utilizável. Confira areas[].")
    if not pontos:
        avisos.append("Nenhum ponto utilizável. Confira pontos[].")
    if motivos:
        avisos.append("Itens não usados — " + ", ".join(f"{k} ({v})" for k,v in motivos.items()))
    resumo.update(trechos=len(ruas), areas=len(areas), pontos=len(pontos), centro_m=centro,
                  excluidos=dict(motivos), avisos=avisos)
    return ruas, areas, pontos, centro, resumo


def carregar(pasta):
    """Lê o próprio JSON e o PNG usado no Landscape. Todas as distâncias em metros."""
    altura, dados = Path(pasta)/ALTURA, Path(pasta)/DADOS
    faltas = [str(p) for p in (altura,dados) if not p.is_file()]
    if faltas:
        raise ValueError("Arquivos ausentes em CalmonRoyale_Fontes — " + ", ".join(faltas))
    if altura.stat().st_size > 64*1024**2:
        raise ValueError(f"O arquivo {altura} excede 64 MiB")
    try:
        png = altura.read_bytes()
        alturas = _png(png)
    except (ValueError, OSError, zlib.error) as e:
        raise ValueError(f"{altura} — {e}") from e
    try:
        bruto = dados.read_bytes()
        ruas, areas, pontos, centro, resumo = _extrair(json.loads(bruto.decode("utf-8-sig")))
    except (ValueError, OSError, RecursionError) as e:
        raise ValueError(f"{dados} — {e}") from e
    digest = sha256(png)
    digest.update(bruto)
    topo = _topo(alturas, centro)
    z = _amostrar(alturas)
    resumo["topo_m"] = (*topo,z(*topo))
    return Dados(ruas, areas, pontos, z, centro, topo, resumo, digest.hexdigest())

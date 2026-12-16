"""Etapa 10. Máscara de distância + macrovariação + grão em uma textura RGB."""
import hashlib
import math
from pathlib import Path
import random
import struct
import zlib

PASTA = '/CalmonRoyale/Cidade/Chao/'
TAMANHO = 1024
VERSAO = 'chao04'
TAG = 'CalmonCidade_Chao'
CORES = {'Terra': (.55, .227, .094), 'Caatinga': (.302, .322, .152),
         'Calcamento': (.315, .293, .253)}


def _codigo(dados):
    # Não depender de nomes de usuários ou diretórios absolutos para os assets.
    assinatura = getattr(dados, 'assinatura', None)
    if not assinatura:
        assinatura = repr([rua.pts for rua in dados.ruas])
    return hashlib.sha256((VERSAO + '|' + str(assinatura)).encode()).hexdigest()[:16]


def nome_material(dados):
    return PASTA + 'M_Sertao_' + _codigo(dados)


def _borrar(a, n, raio):
    # Filtro separável de janela móvel, sem bibliotecas externas. Transpõe a cada passo.
    for _ in range(2):
        b = bytearray(n*n)
        for i in range(n):
            linha = a[i*n:(i+1)*n]
            total = sum(linha[:raio])
            for j in range(n):
                if j+raio < n:
                    total += linha[j+raio]
                if j > raio:
                    total -= linha[j-raio-1]
                b[j*n+i] = total // (min(n-1, j+raio)-max(0, j-raio)+1)
        a = b
    return a


def mascara(dados, n=TAMANHO):
    """0 na mancha urbana, 255 na caatinga. Linha zero ao norte."""
    if not dados.ruas:
        raise ValueError('Não há vias válidas para delimitar a mancha urbana.')
    px = (n-1) / 2016.
    raio = 40 * px
    rural = bytearray([255]) * (n*n)
    # Carimbos a cada 4 m limitam o recuo entre discos a cerca de 5 cm.
    discos = []
    for dy in range(-int(raio), int(raio)+1):
        dx = int(math.sqrt(raio**2-dy**2))
        discos.append((dy, dx, bytes(2*dx+1)))
    visitados = set()
    for rua in dados.ruas:
        for (x0,y0),(x1,y1) in zip(rua.pts,rua.pts[1:]):
            total = max(1, math.ceil(math.hypot(x1-x0, y1-y0)/4))
            for k in range(total+1):
                x = round((1008+x0+(x1-x0)*k/total)*px)
                y = round((1008+y0+(y1-y0)*k/total)*px)
                if (x,y) in visitados:
                    continue
                visitados.add((x,y))
                for dy,dx,faixa in discos:
                    if not 0 <= y+dy < n:
                        continue
                    esquerda = max(0, x-dx)
                    direita = min(n, x+dx+1)
                    if direita > esquerda:
                        p = (y+dy)*n
                        rural[p+esquerda:p+direita] = faixa[:direita-esquerda]
    return _borrar(rural, n, max(1, round(5*px)))


def _ruido(n, passo, rng):
    """Ruído de valores, com interpolação cúbica, em uma frequência espacial."""
    grade = 2 + n//passo
    aleatorio = [rng.random() for _ in range(grade*grade)]
    peso = [(k/passo)**2 * (3.-2.*k/passo) for k in range(passo)]
    for y in range(n):
        i = y//passo*grade
        t = peso[y%passo]
        fila = [(1-t)*aleatorio[j] + t*aleatorio[j+grade] for j in range(i, i+grade)]
        for x in range(n):
            j = x//passo
            f = peso[x%passo]
            yield fila[j]*(1-f)+fila[j+1]*f


def _bloco(tag, dados):
    return struct.pack('>I',len(dados))+tag+dados+struct.pack('>I',zlib.crc32(tag+dados))


def png(dados, n=TAMANHO):
    # RGB comum, com gama sRGB no import. G e B modulam a cor sem controlar o peso.
    m = mascara(dados,n)
    rng = random.Random(201706)
    bruto = bytearray((n*3+1)*n)
    gama = [round(255*(i/255)**(1/2.2)) for i in range(256)]
    for k,(a,b) in enumerate(zip(_ruido(n,55,rng),_ruido(n,13,rng))):
        i = k*3 + k//n + 1
        bruto[i] = gama[m[k]]
        bruto[i+1] = 78 + int(170*(.70*a+.30*b))
        bruto[i+2] = 50 + int(rng.random()*204)
    return (b'\x89PNG\r\n\x1a\n' + _bloco(b'IHDR',struct.pack('>IIBBBBB',n,n,8,2,0,0,0))
            + _bloco(b'IDAT',zlib.compress(bruto,4)) + _bloco(b'IEND',b''))


def _registrado(u, caminho, classe, codigo):
    lib = u.EditorAssetLibrary
    if not lib.does_asset_exist(caminho):
        raiz = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_plugins_dir()))
        arquivo = raiz / 'GameFeatures/CalmonRoyale/Content' / caminho.split('/',2)[2]
        if arquivo.with_suffix('.uasset').exists() or arquivo.with_suffix('.umap').exists():
            raise RuntimeError('Pacote ainda não registrado, confira no Navegador de Conteúdo: '+caminho)
        return None
    obj = lib.load_asset(caminho)
    if not isinstance(obj, classe) or lib.get_metadata_tag(obj, TAG) != codigo:
        raise RuntimeError('Asset preservado por conflito de versão ou origem: '+caminho)
    return obj


def _salvar(u, obj, caminho, codigo):
    if obj is None or obj.get_path_name().split('.')[0] != caminho:
        raise RuntimeError('Confira o caminho do pacote '+caminho)
    u.EditorAssetLibrary.set_metadata_tag(obj,TAG,codigo)
    if not u.EditorAssetLibrary.save_loaded_asset(obj,False):
        raise RuntimeError('Não foi possível salvar '+caminho)


def _textura(u, dados, pasta, codigo, log):
    caminho = PASTA + 'T_Bioma_' + codigo
    tex = _registrado(u,caminho,u.Texture2D,codigo)
    if tex:
        return tex
    arquivo = Path(pasta) / 'Cache' / (caminho.split('/')[-1]+'.png')
    arquivo.parent.mkdir(exist_ok=True,parents=True)
    log('Calculando máscara urbana • raio 40 m • variação de solo em duas escalas.')
    imagem = png(dados)
    if arquivo.exists():
        if arquivo.read_bytes() != imagem:
            raise RuntimeError('O PNG local diverge da assinatura. Confira '+str(arquivo))
    else:
        with arquivo.open('xb') as f:
            f.write(imagem)
    tarefa = u.AssetImportTask()
    for prop, valor in [('filename',str(arquivo.resolve())),('destination_path',PASTA.rstrip('/')),
                        ('automated',True),('replace_existing',False),('save',False)]:
        tarefa.set_editor_property(prop,valor)
    u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([tarefa])
    caminhos = tarefa.get_editor_property('imported_object_paths')
    if len(caminhos) != 1 or str(caminhos[0]).split('.')[0] != caminho:
        raise RuntimeError('Confira a importação de '+caminho)
    tex = u.EditorAssetLibrary.load_asset(caminho)
    if not isinstance(tex,u.Texture2D):
        raise RuntimeError('Importação não produziu uma Texture2D.')
    # Um projeto com importação VT automática pode converter até mapas de 1K.
    # Mantemos o sampler de cor convencional, compartilhado pelas duas escalas.
    if tex.get_editor_property('virtual_texture_streaming'):
        tex.set_editor_property('virtual_texture_streaming',False)
    tex.set_editor_property('srgb',True)
    _salvar(u,tex,caminho,codigo)
    return tex


def _grafo(u, mat, tex):
    ed = u.MaterialEditingLibrary

    def no(classe,x,y,**valores):
        obj = ed.create_material_expression(mat, getattr(u,'MaterialExpression'+classe), x,y)
        if not obj:
            raise RuntimeError('O editor não criou o nó '+classe)
        for prop, valor in valores.items():
            obj.set_editor_property(prop,valor)
        return obj

    def ligar(origem,destino,entrada=''):
        if not ed.connect_material_expressions(origem,'',destino,entrada):
            raise RuntimeError('Confira o pino '+entrada+' do material do chão.')
        return destino

    def par(op,a,b,x,y):
        expr = no(op,x,y)
        ligar(a,expr,'A')
        return ligar(b,expr,'B')

    def canal(origem,qual,x,y):
        return ligar(origem,no('ComponentMask',x,y,r='r' in qual,g='g' in qual,b='b' in qual,a=False))

    def modulador(dado,x,y,fator,base):
        escala = ligar(dado,no('Multiply',x,y,const_b=fator),'A')
        return ligar(escala,no('Add',x+175,y,const_b=base),'A')

    xy = canal(no('WorldPosition',-2950,60),'rg',-2650,60)
    # Os extremos da cidade batem com os centros dos texels inicial e final.
    uv = modulador(xy,-2450,60,(1-1/TAMANHO)/201600.,.5)
    mapa = ligar(uv,no('TextureSample',-2060,60,texture=tex),'UVs')
    rural = canal(mapa,'r',-1760,40)
    macro = modulador(canal(mapa,'g',-1760,440),-1500,440,.53,.80)
    uv2 = ligar(xy,no('Multiply',-2400,720,const_b=1/3270.),'A')
    amostra = ligar(uv2,no('TextureSample',-2060,720,texture=tex),'UVs')
    grao = modulador(canal(amostra,'b',-1760,720),-1500,720,.42,.84)
    variacao = par('Multiply',macro,grao,-930,540)
    cores = [no('Constant3Vector',-1710,-650+i*210,constant=u.LinearColor(*cor,1.))
             for i,cor in enumerate(CORES.values())]
    automatico = par('LinearInterpolate',cores[0],cores[1],-1430,-540)
    ligar(rural,automatico,'Alpha')
    # Terra é a camada base automática. Com pesos inexistentes a base continua
    # cobrindo tudo. Com pesos normalizados as três cores têm mistura ponderada.
    terra,caatinga,pedra = [no('LandscapeLayerSample',-1480,65+i*110,parameter_name=nome,
                               preview_weight=float(i==0)) for i,nome in enumerate(CORES)]
    outros = par('Add',caatinga,pedra,-1220,240)
    restante = ligar(outros,no('OneMinus',-1020,240))
    fundo = par('Max',terra,restante,-830,120)
    solo = par('Multiply',automatico,fundo,-620,-490)
    vegetacao = par('Multiply',cores[1],caatinga,-620,-300)
    calcamento = par('Multiply',cores[2],pedra,-620,-100)
    cor = par('Add',par('Add',solo,vegetacao,-440,-380),calcamento,-300,-210)
    final = par('Multiply',cor,variacao,-130,-100)
    aspereza = no('Constant',-220,300,r=.89)
    for expr,destino in [(final,u.MaterialProperty.MP_BASE_COLOR),(aspereza,u.MaterialProperty.MP_ROUGHNESS)]:
        if not ed.connect_material_property(expr,'',destino):
            raise RuntimeError('Confira a conexão de '+str(destino)+' no material de paisagem.')


def aplicar(u, dados, pasta, log):
    """Requer o mapa aberto, o Landscape carregado e a transação do chamador."""
    atores = u.get_editor_subsystem(u.EditorActorSubsystem).get_all_level_actors()
    alvos = [a for a in atores if isinstance(a,u.Landscape)]
    if len(alvos) != 1:
        raise RuntimeError('É necessário carregar exatamente uma paisagem principal.')
    terreno = alvos[0]
    caminho, codigo = nome_material(dados), _codigo(dados)
    mat = _registrado(u,caminho,u.Material,codigo)
    if mat is None:
        tex = _textura(u,dados,pasta,codigo,log)
        mat = u.AssetToolsHelpers.get_asset_tools().create_asset(caminho.split('/')[-1],PASTA.rstrip('/'),
                                                                 u.Material,u.MaterialFactoryNew())
        if mat is None:
            raise RuntimeError('Não foi possível criar '+caminho)
        _grafo(u,mat,tex)
        u.MaterialEditingLibrary.recompile_material(mat)
        _salvar(u,mat,caminho,codigo)
    if terreno.get_editor_property('landscape_material') != mat:
        with u.ScopedEditorTransaction('CalmonCidade • 10 • material do terreno'):
            terreno.modify()
            terreno.set_editor_property('landscape_material',mat)
            if terreno.get_editor_property('landscape_material') != mat:
                raise RuntimeError('Confira manualmente o material da paisagem principal.')
    log('Chão • '+caminho+' • Terra, Caatinga e Calcamento. Aguarde os shaders e confira a paisagem.')
    return caminho

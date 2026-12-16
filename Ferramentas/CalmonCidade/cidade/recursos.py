"""Recursos compartilhados por todos os lotes. Não modifica assets da Engine."""
from math import cos, sin, pi
from pathlib import Path
import random
import struct
import zlib

from .chao import _bloco

BASE = '/CalmonRoyale/Cidade/V1'
MARCA = 'CalmonCidadeGerador'
VERSAO = 'CC1'
REPETICAO = dict(pedra=240., asfalto=375., calcada=320., terra=480., telha=224.)
CAPACIDADE = 24


def ladrilho(tipo, n=256):
    """Uma imagem pequena e repetível por acabamento, criada sem downloads."""
    if tipo not in REPETICAO:
        raise ValueError('Acabamento desconhecido')
    rng = random.Random(101 + list(REPETICAO).index(tipo))
    px = bytearray()
    for y in range(n):
        px.append(0)
        for x in range(n):
            u, v = x/n, y/n
            valor = 220 + rng.randrange(-12,13)
            if tipo in ('pedra','calcada','telha'):
                cx,cy = {'pedra':(8,16), 'calcada':(4,4), 'telha':(14,7)}[tipo]
                fy = v*cy
                fx = u*cx + (.5*(int(fy)%2) if tipo=='pedra' else 0)
                a,b = fx%1, fy%1
                junta = min(a,1-a,b*cx/cy,(1-b)*cx/cy)
                valor += ((13*int(fx)%cx + 9*int(fy))%23)-11
                if junta < .029:
                    valor -= 62 if tipo=='pedra' else 40
                elif junta < .058:
                    valor += 18
                if tipo=='telha':
                    valor += int(cos(2*pi*(a-.4))*24)
            elif tipo=='terra':
                valor += int(14*sin(2*pi*(3*u+v)) + 7*cos(2*pi*(7*v-u)))
            elif rng.random()<.14:
                valor += rng.randrange(-32,32)
            px.extend([max(0,min(255,valor))]*3)
    return (b'\x89PNG\r\n\x1a\n' + _bloco(b'IHDR',struct.pack('>IIBBBBB',n,n,8,2,0,0,0))
            + _bloco(b'IDAT',zlib.compress(px,5)) + _bloco(b'IEND',b''))


def linear(u, cor):
    def canal(i):
        v = int(cor[i:i+2],16)/255.
        return v/12.92 if v<=.04045 else ((v+.055)/1.055)**2.4
    return u.LinearColor(canal(0), canal(2), canal(4), 1.)


class Recursos:
    def __init__(self, u, pasta, log):
        self.u,self.pasta,self.log = u,Path(pasta),log
        self.lib = u.EditorAssetLibrary
        self.tools = u.AssetToolsHelpers.get_asset_tools()
        self.raiz = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_plugins_dir())) / 'GameFeatures/CalmonRoyale/Content'
        self.cache = {}
        self.nanite = set()
        self.alertas = []

    def aviso(self, msg):
        self.alertas.append(msg)
        self.log('Aviso • '+msg)

    def obter(self, nome, classe, criar):
        caminho = BASE + '/' + nome
        if nome in self.cache:
            return self.cache[nome]
        if self.lib.does_asset_exist(caminho):
            obj = self.lib.load_asset(caminho)
            if not isinstance(obj,classe) or str(self.lib.get_metadata_tag(obj,MARCA)) != VERSAO:
                raise RuntimeError('Conflito com asset existente, preservado em ' + caminho)
        else:
            arquivo = self.raiz/caminho.split('/',2)[2]
            if any(arquivo.with_suffix(e).exists() for e in ('.uasset','.umap')):
                raise RuntimeError('Asset fora do registro em '+caminho)
            obj = criar(caminho)
            if not isinstance(obj,classe) or obj.get_path_name().split('.')[0] != caminho:
                raise RuntimeError('Falha ao criar ' + caminho)
            self.lib.set_metadata_tag(obj,MARCA,VERSAO)
            if not self.lib.save_loaded_asset(obj,False):
                raise RuntimeError('Falha ao salvar recurso ' + caminho)
        self.cache[nome] = obj
        return obj

    def novo(self, caminho, classe, fabrica):
        pasta, nome = caminho.rsplit('/',1)
        obj = self.tools.create_asset(nome,pasta,classe,fabrica)
        if not obj:
            raise RuntimeError('Falha ao criar '+caminho)
        return obj

    def textura(self, tipo):
        u = self.u
        def criar(caminho):
            arquivo = self.pasta/'Cache'/(caminho.split('/')[-1]+'.png')
            arquivo.parent.mkdir(exist_ok=True)
            imagem = ladrilho(tipo)
            if not arquivo.exists():
                with arquivo.open('xb') as f:
                    f.write(imagem)
            elif arquivo.read_bytes() != imagem:
                raise RuntimeError('Cache divergente. Preserve ou mova '+str(arquivo))
            tarefa = u.AssetImportTask()
            for k, v in [('filename', str(arquivo)),('destination_path',caminho.rsplit('/',1)[0]),
                         ('automated',True),('replace_existing',False),('save',False)]:
                tarefa.set_editor_property(k,v)
            self.tools.import_asset_tasks([tarefa])
            nomes = tarefa.get_editor_property('imported_object_paths')
            if len(nomes)!=1 or str(nomes[0]).split('.')[0] != caminho:
                raise RuntimeError('O importador não confirmou '+caminho)
            tex = self.lib.load_asset(caminho)
            if tex.get_editor_property('virtual_texture_streaming'):
                tex.set_editor_property('virtual_texture_streaming',False)
            return tex
        return self.obter('Superficies/T_CC_'+tipo,u.Texture2D,criar)

    def mestre(self, tipo):
        u = self.u
        def criar(caminho):
            tex = self.textura(tipo) if tipo else None
            m = self.novo(caminho,u.Material,u.MaterialFactoryNew())
            m.set_editor_property('used_with_instanced_static_meshes',True)
            if tipo:
                m.set_editor_property('used_with_spline_meshes',True)
            ed = u.MaterialEditingLibrary
            def no(nome,x,y,**args):
                expr = ed.create_material_expression(m,getattr(u,'MaterialExpression'+nome),x,y)
                for k,v in args.items():
                    expr.set_editor_property(k,v)
                return expr
            def ligar(a,b,pino):
                if not ed.connect_material_expressions(a,'',b,pino):
                    raise RuntimeError('Conexão de material não confirmada em '+caminho)
                return b
            base = no('VectorParameter',-630,-80,parameter_name='Cor',default_value=u.LinearColor(1.,1.,1.,1.))
            if tex:
                xy = ligar(no('WorldPosition',-1400,230),no('ComponentMask',-1170,230,r=True,g=True,b=False,a=False),'')
                uv = ligar(xy,no('Multiply',-930,230,const_b=1./REPETICAO[tipo]),'A')
                textura = ligar(uv,no('TextureSample',-680,230,texture=tex),'UVs')
                mult = ligar(base,no('Multiply',-305,55),'A')
                base = ligar(textura,mult,'B')
            for expr, prop in ((base,u.MaterialProperty.MP_BASE_COLOR),
                               (no('Constant',-225,390,r=.85),u.MaterialProperty.MP_ROUGHNESS)):
                if not ed.connect_material_property(expr,'',prop):
                    raise RuntimeError('Não foi possível ligar a saída de '+caminho)
            ed.recompile_material(m)
            return m
        return self.obter('Superficies/M_CC_'+(tipo or 'Tinta'),u.Material,criar)

    def material(self, cor, tipo=''):
        u = self.u
        def criar(caminho):
            mestre = self.mestre(tipo)
            mi = self.novo(caminho,u.MaterialInstanceConstant,u.MaterialInstanceConstantFactoryNew())
            ed = u.MaterialEditingLibrary
            ed.set_material_instance_parent(mi,mestre)
            if not ed.set_material_instance_vector_parameter_value(mi,'Cor',linear(u,cor)):
                raise RuntimeError('Parâmetro Cor não encontrado em '+caminho)
            ed.update_material_instance(mi)
            return mi
        return self.obter('Cores/MI_CC_'+(tipo or 'Tinta')+'_'+cor,u.MaterialInstanceConstant,criar)

    def malha(self, nome):
        # O cubo de 12 triângulos permanece tradicional para conservar o culling
        # das milhares de peças pequenas. Nanite só nas cópias de malhas curvas.
        chave = 'mesh_'+nome
        if chave in self.cache:
            return self.cache[chave]
        u = self.u
        origem = '/Engine/BasicShapes/'+nome
        mesh = self.lib.load_asset(origem)
        if not isinstance(mesh,u.StaticMesh):
            raise RuntimeError('Malha básica indisponível '+origem)
        if nome != 'Cube' and u.SystemLibrary.get_console_variable_int_value('r.Nanite')>0:
            def criar(destino):
                clone = self.lib.duplicate_asset(origem,destino)
                if not clone or clone.get_path_name().split('.')[0]!=destino:
                    raise RuntimeError('Falha ao duplicar '+origem)
                sm = u.get_editor_subsystem(u.StaticMeshEditorSubsystem)
                op = sm.get_nanite_settings(clone)
                op.set_editor_property('enabled',True)
                sm.set_nanite_settings(clone,op,True)
                return clone
            try:
                mesh = self.obter('Malhas/SM_CC_'+nome,u.StaticMesh,criar)
                if u.get_editor_subsystem(u.StaticMeshEditorSubsystem).get_nanite_settings(mesh).get_editor_property('enabled'):
                    self.nanite.add(nome)
                else:
                    self.aviso('Nanite não confirmado em '+nome)
            except Exception as exc:
                self.aviso(f'Malha convencional da Engine em {nome}. Confira Nanite na cópia do plugin. {exc}')
        self.cache[chave] = mesh
        return mesh

    def hlod(self):
        u = self.u
        def criar(caminho):
            camada = self.novo(caminho,u.HLODLayer,u.HLODLayerFactory())
            for k,v in (('layer_type',u.HLODLayerType.INSTANCING),('is_spatially_loaded',True),
                        ('cell_size',50400),('loading_range',110000.)):
                camada.set_editor_property(k,v)
            return camada
        return self.obter('Lotes/HLOD_CC_Instancias',u.HLODLayer,criar)

    def classe(self, tipo, capacidade):
        u = self.u
        nome = f'Lotes/BP_CC_{tipo}_{capacidade}'
        if 'classe_'+nome not in self.cache:
            def criar(caminho):
                fabrica = u.BlueprintFactory()
                fabrica.set_editor_property('parent_class',u.Actor.static_class())
                bp = self.novo(caminho,u.Blueprint,fabrica)
                sub = u.get_engine_subsystem(u.SubobjectDataSubsystem)
                classe = u.HierarchicalInstancedStaticMeshComponent if tipo=='HISM' else u.SplineMeshComponent
                for _ in range(capacidade):
                    raiz = sub.k2_gather_subobject_data_for_blueprint(bp)[0]
                    param = u.AddNewSubobjectParams(parent_handle=raiz,new_class=classe.static_class(),
                                                   blueprint_context=bp,skip_mark_blueprint_modified=True)
                    _, falha = sub.add_new_subobject(param)
                    if str(falha).strip():
                        raise RuntimeError('Erro ao adicionar componente '+str(falha))
                u.BlueprintEditorLibrary.compile_blueprint(bp)
                return bp
            self.obter(nome,u.Blueprint,criar)
            classe = self.lib.load_blueprint_class(BASE+'/'+nome)
            if not classe:
                raise RuntimeError('Compile o Blueprint '+nome+' e confira os componentes.')
            self.cache['classe_'+nome] = classe
        return self.cache['classe_'+nome]

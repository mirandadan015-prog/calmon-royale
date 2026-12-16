"""Ponto de entrada exclusivo para o editor. Nunca converte nem cria um projeto."""
import json
from math import hypot
from pathlib import Path

from . import chao
from .cena import construir
from .dados import carregar
from .montagem import ETAPAS, ROTULO, componentes, limpar, meus, montar, verificar, tags, _valor

MAPA = '/CalmonRoyale/Maps/L_MiguelCalmon'
RAIZ = Path(r'E:\UnrealProjetos')
EXTERNOS = tuple('/CalmonRoyale/'+n+'/Maps/L_MiguelCalmon/' for n in ('__ExternalActors__','__ExternalObjects__'))


def conferir(u, etapa):
    local = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
    alvo = local/'LyraStarterGame.uproject'
    if local!=RAIZ.resolve() or not alvo.is_file():
        raise RuntimeError('Abra o projeto E:/UnrealProjetos/LyraStarterGame.uproject.')
    obter = getattr(u.Paths, 'get_project_file_path', None)
    if obter and Path(u.Paths.convert_relative_path_to_full(obter())).resolve()!=alvo:
        raise RuntimeError('O editor está com outro projeto aberto.')
    editor = u.get_editor_subsystem(u.UnrealEditorSubsystem)
    mundo = editor.get_editor_world()
    if not mundo or mundo.get_path_name().split('.',1)[0]!=MAPA:
        raise RuntimeError('Abra '+MAPA+' antes de rodar este script.')
    if editor.get_game_world():
        raise RuntimeError('Encerre Jogar ou Simular primeiro.')
    sub = u.get_editor_subsystem(u.EditorActorSubsystem)
    atores = list(sub.get_all_level_actors())
    wp = getattr(u,'WorldPartitionBlueprintLibrary',None)
    if not wp or not hasattr(wp,'get_actor_descs'):
        raise RuntimeError('A API de descritores do World Partition está indisponível. Veja o LEIA-ME.')
    descritores = wp.get_actor_descs()
    if descritores is None:
        raise RuntimeError('Não foi possível confirmar o World Partition do nível.')
    visiveis = {str(a.get_name()) for a in atores}
    faltantes = [str(d.label) for d in descritores if str(d.label).startswith(ROTULO) and str(d.name) not in visiveis]
    if faltantes:
        raise RuntimeError(f'Faltam {len(faltantes)} atores da cidade. Carregue todas as regiões e camadas de dados.')
    if etapa != 31:
        conferir_terreno(u,atores)
    return local,sub,atores


def conferir_terreno(u,atores):
    esperadas = {(i,j) for i in range(16) for j in range(16)}
    if sum(isinstance(a,u.Landscape) for a in atores)!=1:
        raise RuntimeError('Carregue a paisagem principal do mapa de Miguel Calmon.')
    for a in atores:
        if not isinstance(a,u.LandscapeProxy):
            continue
        for c in a.get_components_by_class(u.LandscapeComponent):
            p = c.get_world_location()
            i,j = (p.x+100800.)/12600., (p.y+100800.)/12600.
            ij = round(i),round(j)
            if ij not in esperadas or abs(i-ij[0])>.0001 or abs(j-ij[1])>.0001 or abs(p.z)>1.:
                raise RuntimeError('Paisagem deslocada ou duplicada. Confira o terreno centrado e Z zero.')
            esperadas.remove(ij)
    if esperadas:
        raise RuntimeError(f'Faltam {len(esperadas)} dos 256 componentes. Carregue a região inteira no World Partition.')


def _solo(u,atores,dados):
    terreno = next(a for a in atores if isinstance(a,u.Landscape))
    mat = terreno.get_editor_property('landscape_material')
    if not mat or mat.get_path_name().split('.')[0]!=chao.nome_material(dados):
        raise RuntimeError('O material da etapa 10 não confere com as fontes. Confira o Landscape.')


def _perfil(u,log):
    cfg = {}
    for k in ('r.Streaming.PoolSize','r.Shadow.Virtual.Enable','r.Nanite','sg.ShadowQuality',
              'sg.GlobalIlluminationQuality','sg.ViewDistanceQuality','sg.TextureQuality'):
        cfg[k] = u.SystemLibrary.get_console_variable_int_value(k)
    log('Perfil efetivo • '+str(cfg))
    if cfg['r.Streaming.PoolSize']!=1500 or cfg['r.Shadow.Virtual.Enable']!=0:
        log('AVISO • confira pool de 1500 MB e mapas de sombras convencionais no LEIA-ME.')
    if any(val!=1 for k,val in cfg.items() if k.startswith('sg.')):
        log('AVISO • parte da escalabilidade difere de Médio.')
    return cfg


def _orcamento(u,atores,dados):
    chamadas = 0
    sem_hlod = 0
    x,y = dados.centro
    nanite = set()
    for etapa in ETAPAS:
        for a in meus(atores,etapa):
            tipo = _valor(tags(a),'CC_Tipo_')
            if tipo!='Placa' and not a.get_editor_property('hlod_layer'):
                sem_hlod += 1
            for c in componentes(u,a,tipo):
                if tipo!='Placa':
                    mesh = c.get_editor_property('static_mesh')
                    if not mesh:
                        continue
                    if c.get_material(0) is None:
                        raise RuntimeError('Sem material em '+a.get_actor_label())
                    if tipo=='HISM' and str(mesh.get_name()).startswith('SM_CC_'):
                        nanite.add(str(mesh.get_name()))
                centro,_,raio = u.SystemLibrary.get_component_bounds(c)
                limite = c.get_cull_distances()[1] if tipo=='HISM' else c.get_editor_property('ld_max_draw_distance')
                if not limite or hypot(centro.x-100*x,centro.y-100*y)<=limite+raio:
                    chamadas += 1
    return dict(chamadas_estimadas_centro=chamadas, sem_camada_hlod=sem_hlod,
                malhas_curvas_plugin=sorted(nanite))


def salvar(u,log):
    # Restringir a gravação ao nível corrente e seus pacotes externos. Não usar Save All.
    util = u.EditorLoadingAndSavingUtils
    pacotes = {}
    for p in list(util.get_dirty_map_packages())+list(util.get_dirty_content_packages()):
        caminho = str(p.get_name())
        if caminho==MAPA or caminho.startswith(EXTERNOS):
            pacotes[caminho] = p
    if not pacotes:
        log('Nenhum pacote pendente deste nível. Confira o Organizador e o Registro de saída.')
        return 0
    if not util.save_packages(list(pacotes.values()),True):
        raise RuntimeError('O editor não confirmou o salvamento de todos os pacotes. Confira os arquivos externos.')
    restos = [p for p in list(util.get_dirty_map_packages())+list(util.get_dirty_content_packages())
              if str(p.get_name()) in pacotes]
    if restos:
        raise RuntimeError('Há pacotes pendentes após o salvamento. Confira o Registro de saída.')
    log(f'Etapa 60 • {len(pacotes)} pacotes do nível gravados. Reabra o mapa antes do teste em Play.')
    return len(pacotes)


def finalizar(u,pasta,dados,atores,log):
    totais = {}
    for etapa in ETAPAS:
        info = verificar(u,atores,etapa,dados.assinatura)
        if not info:
            raise RuntimeError(f'Etapa {etapa} ausente. Nível sem salvar.')
        totais[etapa] = info
        log(f'Etapa {etapa} • {info}')
    if (not dados.pontos or dados.resumo['pontos_origem'] != len(dados.pontos)
            or totais[40]['itens'].get('pontos',0) != len(dados.pontos)):
        raise RuntimeError('Há pontos inválidos ou externos. Revise o JSON antes de salvar.')
    marcos = totais[40]['itens']
    ausentes = [k for k in ('pracas','igreja','caixas_agua','portais','degraus') if not marcos.get(k)]
    if not totais[30]['itens'].get('acessiveis'):
        ausentes.append('casas com entrada')
    orcamento = _orcamento(u,atores,dados)
    total = sum(v.get('instancias',0) for v in totais.values())
    n = sum(v['atores'] for v in totais.values())
    chamadas = orcamento['chamadas_estimadas_centro']
    log(f'Cidade • {n} atores gerados, {total} instâncias e ~{chamadas} chamadas no centro (estimativa geométrica).')
    if chamadas>=1500:
        log('AVISO • orçamento de 1.500 chamadas atingido. Meça a cena com stat RHI.')
    if orcamento['sem_camada_hlod']:
        log('AVISO • há lotes sem camada HLOD. Confira a associação manual no guia.')
    relatorio = dict(mapa=MAPA, fontes=dados.resumo, assinatura=dados.assinatura,
                     etapas=totais, perfil=_perfil(u,log), orcamento=orcamento,
                     criterio='Uma chamada por componente de cidade no alcance radial. Sem passes adicionais ou oclusão.',
                     fps_medido=None, vram_medida=None)
    cache = pasta/'Cache'
    cache.mkdir(exist_ok=True)
    if ausentes:
        relatorio['pendencias'] = ausentes
        (cache/'pendencias_60.json').write_text(json.dumps(relatorio,ensure_ascii=False,indent=2),encoding='utf-8')
        raise RuntimeError('Salvamento automático suspenso. Confira no mapa • '+', '.join(ausentes))
    relatorio['pacotes_salvos'] = salvar(u,log)
    arquivo = cache/'relatorio_60.json'
    arquivo.write_text(json.dumps(relatorio,ensure_ascii=False,indent=2),encoding='utf-8')
    log('Relatório em '+str(arquivo)+'. Construa HLODs, confira os shaders e meça FPS e VRAM no notebook.')


def executar(u,etapa,pasta):
    def log(msg):
        u.log('Calmon • '+str(msg))
    log(f'Etapa {etapa} • conferindo projeto e mapa.')
    raiz, sub, atores = conferir(u,etapa)
    if etapa==31:
        return limpar(u,sub,atores,log)
    dados = carregar(raiz/'CalmonRoyale_Fontes')
    r = dados.resumo
    log(f"Fontes • {r['ruas_origem']} ruas, {r['ruas_recortadas']} recortadas, {len(dados.ruas)} trechos, "
        f"{len(dados.areas)} áreas, {len(dados.pontos)}/{r['pontos_origem']} pontos.")
    for aviso in r['avisos']:
        log('AVISO • '+aviso)
    if etapa==10:
        for n in ETAPAS:
            if any('CC_F_'+dados.assinatura not in tags(a) for a in meus(atores,n)):
                raise RuntimeError('Fontes divergentes dos lotes presentes. Preserve o mapa antes de mudar a base.')
        return chao.aplicar(u,dados,pasta,log)
    _solo(u,atores,dados)
    if etapa==60:
        return finalizar(u,pasta,dados,atores,log)
    if etapa not in ETAPAS:
        raise ValueError('Etapa inválida')
    for n in ETAPAS:
        if n > etapa:
            break
        info = verificar(u,atores,n,dados.assinatura)
        if n<etapa and not info:
            raise RuntimeError(f'Execute a etapa {n} primeiro.')
        if n==etapa and info:
            log(f'Etapa {n} já íntegra. Nenhum lote duplicado. {info}')
            return
    inicios = []
    for a in atores:
        if isinstance(a,u.PlayerStart):
            p = a.get_actor_location()
            inicios.append((p.x/100,p.y/100,3.5))
    if not inicios:
        raise RuntimeError('Nenhum PlayerStart carregado. Confira o nível existente.')
    cena = construir(etapa,dados,inicios)
    log('Plano de geração • '+str(cena.medidas()))
    for aviso in cena.avisos:
        log('AVISO • '+aviso)
    if etapa==40 and cena.contagens['pontos']!=len(dados.pontos):
        raise RuntimeError('A contagem de pontos da etapa 40 está incompleta.')
    return montar(u,pasta,sub,cena,etapa,dados.assinatura,log)

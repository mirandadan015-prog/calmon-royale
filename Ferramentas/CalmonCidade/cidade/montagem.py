"""Conversão de unidades, lotes espaciais, perfis viários e autoria de atores."""
from collections import Counter
from hashlib import sha256
from math import cos, radians
from .cena import DISTANCIAS, origem
from .recursos import CAPACIDADE, Recursos, VERSAO

MARCA = 'CalmonCidade'
ROTULO = 'CC • '
ETAPAS = (20,30,40,50)


def _grupos(itens):
    for i in range(0,len(itens),CAPACIDADE):
        parte = itens[i:i+CAPACIDADE]
        yield next(k for k in (1,4,8,16,CAPACIDADE) if k>=len(parte)), parte


def tarefas(cena):
    for cel, lotes in sorted(cena.lotes.items()):
        for k, itens in _grupos(sorted(lotes.items())):
            yield 'HISM',origem(cel),k,itens
    for cel, curvas in sorted(cena.curvas.items()):
        for k, itens in _grupos(curvas):
            yield 'Via',origem(cel),k,itens
    for t in cena.textos:
        yield 'Placa',(t[1],t[2]),1,[t]


def _qtd(tipo, itens):
    if tipo=='HISM':
        return sum(len(v)//9 for _,v in itens)
    return len(itens)


def _identidade(ator):
    # O nome interno é estável ao mudar o rótulo. Uma cópia manual tem outra identidade.
    return 'CC_Dono_'+sha256(ator.get_name().encode('utf8')).hexdigest()[:16]


def tags(ator):
    return {str(v) for v in ator.get_editor_property('tags')}


def meus(atores, etapa):
    res = []
    for a in atores:
        ts = tags(a)
        if not {MARCA,VERSAO,'CC_E'+str(etapa)} <= ts:
            continue
        if {s for s in ts if s.startswith('CC_E')} == {'CC_E'+str(etapa)} and _identidade(a) in ts:
            res.append(a)
    return res


def _valor(ts, prefixo):
    valores = [s[len(prefixo):] for s in ts if s.startswith(prefixo)]
    if len(valores)!=1:
        raise RuntimeError('Etiquetas inconsistentes em um lote CalmonCidade. Confira os atores.')
    return valores[0]


def componentes(u, a, tipo):
    classe = {'Via':u.SplineMeshComponent, 'Placa':u.TextRenderComponent,
              'HISM':u.HierarchicalInstancedStaticMeshComponent}[tipo]
    # Ajuste: ordem estável por nome e sem peças descartadas pelo Unreal.
    return sorted((c for c in a.get_components_by_class(classe) if not c.get_name().startswith('TRASH_')),
                  key=lambda c: c.get_name())


def verificar(u, atores, etapa, assinatura):
    alvos = meus(atores,etapa)
    if not alvos:
        return None
    ids = set()
    quantidades = {}
    totais = Counter(atores=len(alvos))
    for a in alvos:
        ts = tags(a)
        if 'CC_F_'+assinatura not in ts:
            raise RuntimeError(f'As fontes mudaram desde a etapa {etapa}. Preserve o mapa e revise os lotes anteriores.')
        ids.add(int(_valor(ts,'CC_I_')))
        if 'CC_I_0' in ts:
            for tag in ts:
                if tag.startswith('CC_R_'):
                    nome, n = tag[5:].rsplit('_',1)
                    quantidades[nome] = int(n)
        if int(_valor(ts,'CC_T_'))!=len(alvos):
            raise RuntimeError(f'Etapa {etapa} incompleta ou células descarregadas. Carregue toda a região antes de repetir.')
        tipo = _valor(ts,'CC_Tipo_')
        total = 0
        for c in componentes(u,a,tipo):
            if tipo=='Placa':
                total += 1
            elif c.get_editor_property('static_mesh'):
                total += c.get_instance_count() if tipo=='HISM' else 1
                totais['componentes'] += 1
        if total != int(_valor(ts,'CC_Q_')):
            raise RuntimeError(f'Quantidade divergente em {a.get_actor_label()}. Confira antes de salvar.')
        totais[{'HISM':'instancias','Via':'splines','Placa':'placas'}[tipo]] += total
    if ids != set(range(len(alvos))):
        raise RuntimeError(f'Sequência incompleta na etapa {etapa}.')
    return dict(totais,itens=quantidades)


def limpar(u, sub, atores, log):
    alvos = meus(atores,30)
    if not alvos:
        log('Não há lotes próprios da etapa 30 carregados.')
        return
    if (any(int(_valor(tags(a),'CC_T_'))!=len(alvos) for a in alvos) or
            {int(_valor(tags(a),'CC_I_')) for a in alvos} != set(range(len(alvos)))):
        raise RuntimeError('Limpeza bloqueada. Carregue todos os lotes da etapa 30 e confira as etiquetas.')
    with u.ScopedEditorTransaction('CalmonCidade • 31 • remover apenas os lotes 30'):
        if not sub.destroy_actors(alvos):
            raise RuntimeError('Limpeza interrompida. Confira o histórico de transações antes de continuar.')
    if meus(sub.get_all_level_actors(),30):
        raise RuntimeError('O editor ainda mostra lotes da etapa 30.')
    log(f'Etapa 31 • {len(alvos)} atores de casas retirados. As demais etapas e os assets permanecem. Nível sem salvar.')


def _componente(u, c, mesh, mat, col, grupo, sombra):
    c.modify()
    # Ajuste: a malha precisa ser definida antes de a peça ficar estática.
    if not c.set_static_mesh(mesh):
        c.set_editor_property('static_mesh', mesh)
    # Ajuste: a peça fica estática só depois de receber as instâncias (ver _hism/_spline).
    c.set_mobility(u.ComponentMobility.MOVABLE)
    c.set_editor_property('enable_auto_lod_generation', grupo in ('via','longe','medio'))
    c.set_editor_property('can_ever_affect_navigation',bool(col))
    c.set_collision_profile_name('BlockAll' if col else 'NoCollision',False)
    c.set_cast_shadow(bool(sombra))
    atual = c.get_editor_property('static_mesh')
    if atual is None or atual.get_path_name() != mesh.get_path_name():
        raise RuntimeError('O editor não aceitou a malha básica do lote.')
    c.set_material(0,mat)


def _hism(u, c, recursos, chave, vetor, buscar=None):
    forma, cor, colisao, grupo, piso = chave
    mesh = recursos.malha(forma)
    _componente(u,c,mesh,recursos.material(cor,piso),colisao,grupo,grupo!='perto' and grupo!='via' and not piso in ('calcada','asfalto','pedra'))
    fim = DISTANCIAS[grupo]*100
    c.set_cull_distances(round(fim*.83),fim)
    if buscar:
        c = buscar()  # Ajuste: o Unreal recria a peça após cada mudança
    if c.get_instance_count():
        raise RuntimeError('O Blueprint de lote deve estar vazio antes da geração.')
    # Transforms em coordenadas de mundo, compensando as dimensões da malha básica.
    box = mesh.get_bounding_box()
    medida = (box.max.x-box.min.x,box.max.y-box.min.y,box.max.z-box.min.z)
    if min(medida)<=0:
        raise RuntimeError('A malha básica não tem volume.')
    sx,sy,sz = (100./v for v in medida)
    for i in range(0,len(vetor),9*2048):
        bloco = []
        for j in range(i,min(i+9*2048,len(vetor)),9):
            x,y,z,dx,dy,dz,yaw,pitch,roll = vetor[j:j+9]
            bloco.append(u.Transform(u.Vector(x*100,y*100,z*100),u.Rotator(roll=roll,pitch=pitch,yaw=yaw),
                                      u.Vector(dx*sx,dy*sy,dz*sz)))
        if buscar:
            c = buscar()
        antes = c.get_instance_count()
        c.add_instances(bloco,False,True,True)
        if c.get_instance_count() == antes and bloco:
            # Ajuste: alguns componentes recusam o lote em mundo; tenta instância por instância.
            for t in bloco:
                c.add_instance(t, True)
        if c.get_instance_count() == antes and bloco:
            u.log(f'Calmon DIAG falhou forma={forma} cor={cor} piso={piso} mesh={mesh.get_path_name()} comp={c.get_name()} sm={c.get_editor_property("static_mesh")} t0={vetor[i:i+9]}')
    if buscar:
        c = buscar()
    if c.get_instance_count() != len(vetor)//9:
        raise RuntimeError('O lote de instâncias não foi retido pelo componente.')


def _spline(u, c, recursos, centro, valores):
    tipo, a,b, largura, espessura, cor, colisao, ra,rb = valores
    _componente(u,c,recursos.malha('Cube'),recursos.material(cor,tipo),colisao,'via',False)
    def local(p):
        return u.Vector(100*(p[0]-centro[0]),100*(p[1]-centro[1]),100*p[2])
    tangente = u.Vector(*[100*(b[i]-a[i]) for i in range(3)])
    c.set_editor_property('ld_max_draw_distance',DISTANCIAS['via']*100.)
    c.set_editor_property('allow_spline_editing_per_instance',True)
    c.set_forward_axis(u.SplineMeshAxis.X,False)
    c.set_spline_up_dir(u.Vector(0,0,1),False)
    c.set_start_and_end(local(a),tangente,local(b),tangente,False)
    c.set_start_scale(u.Vector2D(largura/cos(radians(ra)),espessura),False)
    c.set_end_scale(u.Vector2D(largura/cos(radians(rb)),espessura),False)
    c.set_start_roll_degrees(ra,False)
    c.set_end_roll_degrees(rb,False)
    c.update_mesh()


def _placa(u,c,dados):
    texto,_,_,_,altura,cor,_ = dados
    c.modify()
    c.set_text(texto)
    c.set_world_size(altura*100.)
    c.set_horizontal_alignment(u.HorizTextAligment.EHTA_CENTER)
    c.set_vertical_alignment(u.VerticalTextAligment.EVRTA_TEXT_CENTER)
    c.set_text_render_color(u.Color(r=int(cor[:2],16),g=int(cor[2:4],16),b=int(cor[4:],16),a=255))
    c.set_editor_property('ld_max_draw_distance',24000. if altura>.6 else 8500.)
    c.set_collision_profile_name('NoCollision',False)
    c.set_cast_shadow(False)


def _preparar(u, recursos, trabalhos):
    # Salvamento de assets fora da transação da cena, sem salvar o nível.
    for tipo,_,cap,itens in trabalhos:
        if tipo=='Placa':
            continue
        recursos.classe(tipo,cap)
        if tipo=='Via':
            recursos.malha('Cube')
            for registro in itens:
                recursos.material(registro[5],registro[0])
        else:
            for (forma,cor,_,_,piso),_ in itens:
                recursos.malha(forma)
                recursos.material(cor,piso)


def montar(u, pasta, sub, cena, etapa, assinatura, log):
    trabalhos = list(tarefas(cena))
    if not trabalhos:
        raise RuntimeError('Não há lotes para montar.')
    recursos = Recursos(u,pasta,log)
    log('Preparando malhas, materiais e Blueprints de instâncias. Não feche o editor.')
    _preparar(u,recursos,trabalhos)
    try:
        hlod = recursos.hlod()
    except Exception as exc:
        hlod = None
        recursos.aviso('Configure a camada HLOD manualmente conforme o LEIA-ME. '+str(exc))
    criados = []
    with u.ScopedSlowTask(len(trabalhos),f'Calmon • montando etapa {etapa}') as progresso:
        progresso.make_dialog(True)
        with u.ScopedEditorTransaction(f'CalmonCidade • {etapa} • montar lotes') as tx:
            try:
                for i,(tipo,centro,cap,itens) in enumerate(trabalhos):
                    if progresso.should_cancel():
                        raise RuntimeError('Cancelado pelo operador.')
                    progresso.enter_progress_frame(1.,f'Calmon • {etapa} • lote {i+1} de {len(trabalhos)}')
                    placa = tipo=='Placa'
                    classe = u.TextRenderActor if placa else recursos.classe(tipo,cap)
                    pos = u.Vector(centro[0]*100,centro[1]*100,itens[0][3]*100 if placa else 0)
                    rot = u.Rotator(yaw=itens[0][6] if placa else 0.)
                    a = sub.spawn_actor_from_class(classe,pos,rot)
                    if not a:
                        raise RuntimeError(f'Falha ao criar lote {i} da etapa {etapa}.')
                    criados.append(a)
                    a.modify()
                    a.set_actor_label(f'{ROTULO}{etapa} • {tipo} {i:04d}')
                    a.set_folder_path(f'CalmonCidade/E{etapa}')
                    valores = (MARCA,VERSAO,f'CC_E{etapa}',_identidade(a),'CC_F_'+assinatura,
                               f'CC_Tipo_{tipo}',f'CC_I_{i}',f'CC_T_{len(trabalhos)}',f'CC_Q_{_qtd(tipo,itens)}')
                    if i == 0:
                        valores += tuple('CC_R_'+k+'_'+str(v) for k,v in sorted(cena.contagens.items())
                                         if k.isascii() and k.isidentifier() and isinstance(v,int))
                    a.set_editor_property('tags',[u.Name(s) for s in valores])
                    a.set_editor_property('is_spatially_loaded',True)
                    a.set_editor_property('enable_auto_lod_generation',not placa)
                    if not placa and hlod:
                        a.set_editor_property('hlod_layer',hlod)
                    raiz = a.get_editor_property('root_component')
                    if not raiz:
                        raise RuntimeError('Ator sem raiz de cena. Confira o Blueprint do lote.')
                    raiz.set_mobility(u.ComponentMobility.MOVABLE)
                    comps = componentes(u,a,tipo)
                    if len(comps)!=cap:
                        raise RuntimeError(f'{tipo} exige {cap} componentes. Encontrados {len(comps)}. Veja o LEIA-ME.')
                    for k,item in enumerate(itens):
                        c = componentes(u,a,tipo)[k]
                        if tipo=='HISM':
                            _hism(u,c,recursos,*item,buscar=lambda k=k: componentes(u,a,tipo)[k])
                        elif tipo=='Via':
                            _spline(u,c,recursos,centro,item)
                        else:
                            _placa(u,c,item)
                    # Ajuste: trava como estático no fim, rebuscando os componentes (o Unreal os recria).
                    for k in range(cap):
                        atuais = componentes(u,a,tipo)
                        if k < len(atuais):
                            atuais[k].set_mobility(u.ComponentMobility.STATIC)
                    a.get_editor_property('root_component').set_mobility(u.ComponentMobility.STATIC)
                resultado = verificar(u,criados,etapa,assinatura)
                if not resultado or resultado['atores']!=len(trabalhos):
                    raise RuntimeError('Não foi possível confirmar as etiquetas dos lotes.')
            except Exception:
                if criados and not sub.destroy_actors(criados):
                    log('Erro ao retirar os lotes incompletos. Não salve. Reabra o nível e confira o Organizador.')
                tx.cancel()
                raise
    log(f'Etapa {etapa} verificada em memória • {resultado}. Nível ainda sem salvar.')
    if recursos.nanite:
        log('Nanite ligado nas cópias do plugin • '+', '.join(sorted(recursos.nanite)))
    return resultado

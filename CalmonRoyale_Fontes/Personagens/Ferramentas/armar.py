from pathlib import Path
import bpy,sys,math,json,statistics
from mathutils import Vector,Matrix
from mathutils.kdtree import KDTree
sys.path.insert(0,str(Path(__file__).parent));sys.dont_write_bytecode=True
from preparar import base,out,prints,proteger
def interp(v,lista):
    for (a,x),(b,y) in zip(lista,lista[1:]):
        if v<=b:return x+(v-a)*(y-x)/(b-a)
    return lista[-1][1]+v-lista[-1][0]
def mistura(x,y,t):return x+(y-x)*max(0.,min(1.,t))
def armar(p):
    j=json.loads((p/'limpeza.json').read_text(encoding='utf8'));id=j['id'];h=j['altura']/100;fem=id=='Verde'
    fbx=p/('SK_IA_'+id+'.fbx')
    if '--baixo' in sys.argv and not id=='Pistolinha':return
    if (p/'rig.json').exists() and '--refazer' not in sys.argv:return
    bpy.ops.wm.open_mainfile(filepath=str(p/'Limpo.blend'));o=bpy.data.objects[id];m=o.data
    b='Quinn' if fem else 'Manny'
    bpy.ops.import_scene.fbx(filepath=str(base.parent/'Blender'/(b+'_Lyra.fbx')),use_anim=False)
    modelo=next(o for o in bpy.context.scene.objects if o.type=='MESH' and o.name!=id)
    rig=modelo.parent
    W=rig.matrix_world.copy(); original={bone.name:W@bone.head_local for bone in rig.data.bones}
    pontos=[v.co/h for v in m.vertices]
    curto=id=='Pistolinha'
    # Centros das extremidades nas seções transversais do corpo.
    braco=[v for v in pontos if abs(v.x)>.187 and v.z>.24 and v.z<.695]
    punho=min(v.z for v in braco)+(.133 if curto else .102)
    ombro=.746 if curto else .788 if id not in ['Vaqueiro','Guardiao'] else .761
    cot=(punho+ombro)/2+.008
    pelve=.466 if curto else .529 if id not in ['Vaqueiro','Guardiao'] else .504
    joelho=pelve*.55
    def secao(z,minimo,maximo,defx,defy=0):
        ps=[v for v in pontos if abs(v.z-z)<.021 and minimo<abs(v.x)<maximo]
        if len(ps)<4:return defx,defy
        ys=sorted(v.y for v in ps);xs=sorted(abs(v.x) for v in ps)
        return (xs[int(len(xs)*.06)]+xs[int(len(xs)*.94)])*.5,(ys[int(len(ys)*.06)]+ys[int(len(ys)*.94)])*.5
    px,py=secao(punho,.166,.41,.235)
    ex,ey=secao(cot,.135,.39,.18)
    ax,ay=secao(.079,.01,.17,.09)
    kx,ky=secao(joelho,.01,.158,.08)
    sx=.137 if curto else .097 if fem else .117
    z0=original['pelvis'].z;z1=original['upperarm_l'].z
    mao=original['hand_l'];co=original['lowerarm_l']
    esc=[(0.,0.),(.082,.049),(.52,joelho),(z0,pelve),(z1,ombro),(original['head'].z,.846 if curto else .887),(1.805,1.)]
    def ajustar(v,n=''):
        x,y,z=v;X=abs(x);s=1 if x>=0 else -1
        if n=='root' or v.length<.001:return Vector((0,0,0))
        arm=(any(u in n for u in ('upperarm','lowerarm','_arm','hand','finger','index','thumb','ring','pinky','middle','elbow','weapon')) and X>.13) if n else X>max(.184,.195+(1.4-z)*.27) and z>.78
        if arm:
            a0=abs(original['upperarm_l'].x);a1=abs(co.x);a2=abs(mao.x)
            if X<a1:
                t=(X-a0)/(a1-a0)
                return Vector((s*(sx+(ex-sx)*t),.006*(1-t)+ey*t+(y-interp(X,[(a0,.026),(a1,co.y)]))*.94,(ombro+(cot-ombro)*t)+(z-(z1+(co.z-z1)*t))*.52))*h
            t=max(0,min(1,(X-a1)/(a2-a1)))
            # O parâmetro usa também o avanço do braço para a frente na referência.
            eixo=Vector((a2-a1,mao.y-co.y,mao.z-co.z))
            u=max(0,min(1,(Vector((X,y,z))-Vector((a1,co.y,co.z))).dot(eixo)/eixo.length_squared))
            cx=a1+(a2-a1)*u;cy=co.y+(mao.y-co.y)*u;cz=co.z+(mao.z-co.z)*u
            return Vector((s*(ex+(px-ex)*u+(X-cx)*.48),ey+(py-ey)*u+(y-cy)*.46,cot+(punho-cot)*u+(z-cz)*.59))*h
        zn=interp(z,esc)
        fator=.67 if curto else .54
        if z<z0:
            a=interp(z,[(0,ax/max(.14,original['foot_l'].x)),(.12,ax/.14),(.52,kx/.122),(z0,.71 if curto else .57)])
            cy=interp(z,[(0,ay),(.1,ay),(.52,ky+.02),(z0,.013)])
            return Vector((x*a,y*fator+cy,zn))*h
        return Vector((x*fator,y*fator+.008,zn))*h
    tree=KDTree(len(modelo.data.vertices))
    for k,v in enumerate(modelo.data.vertices):tree.insert(ajustar(modelo.matrix_world@v.co),k)
    tree.balance()
    bpy.ops.object.select_all(action='DESELECT');bpy.context.view_layer.objects.active=rig;rig.select_set(True)
    bpy.ops.object.mode_set(mode='EDIT')
    deltas={}
    for bone in rig.data.edit_bones:
        bone.use_connect=False
        pos=W@bone.head; nova=ajustar(pos,bone.name)
        deltas[bone.name]=(nova-pos)
        bone.translate(W.inverted().to_3x3()@(nova-pos))
        bone.use_deform=bone.name.split('_')[0] in ['pelvis','spine','neck','head','clavicle','upperarm','lowerarm','hand','thigh','calf','foot','ball'] and len(bone.name.split('_'))<3
    bpy.ops.object.mode_set(mode='OBJECT')
    # Bone heat no esqueleto principal. Os controladores auxiliares não recebem peso por proximidade.
    o.select_set(True)
    try:bpy.ops.object.parent_set(type='ARMATURE_AUTO')
    except RuntimeError as e:print('E3_02 calor',str(e)[:160])
    calor=[]
    for v in m.vertices:calor.append({o.vertex_groups[g.group].name:g.weight for g in v.groups if g.weight>.002})
    o.vertex_groups.clear()
    if o.parent is None:
        o.parent=rig;o.matrix_parent_inverse=W.inverted()
        mod=o.modifiers.new('Corpo','ARMATURE');mod.object=rig
    for bone in rig.data.bones:bone.use_deform=True
    adj=[[] for _ in m.vertices]
    for e in m.edges:
        i,l=e.vertices;adj[i].append(l);adj[l].append(i)
    maos=set(i for i,v in enumerate(pontos) if abs(v.x)>.179 and punho-.17<v.z<punho+.024)
    fila=list(maos)
    while fila:
        i=fila.pop()
        for viz in adj[i]:
            v=pontos[viz]
            if viz not in maos and abs(v.x)>(.154 if curto else .114) and v.z<ombro-.10 and v.z>punho-.19:
                maos.add(viz);fila.append(viz)
    if curto:
        maos={i for i,v in enumerate(pontos) if abs(v.x)>.238 and .38<v.z<.47}
        fila=list(maos)
        while fila:
            i=fila.pop()
            for viz in adj[i]:
                v=pontos[viz]
                if viz not in maos and v.z<.557 and abs(v.x)>.10:
                    maos.add(viz);fila.append(viz)
        assert all(abs(pontos[i].x)>.128 for i in maos)
    def calc(v,k):
        x,y,z=v/h;s='l' if x>0 else 'r'
        ponta=abs(x)>.16 and z>punho-.19 and z<ombro+.04
        wg={}
        for _,idx,d in tree.find_n(v,6):
            for gg in modelo.data.vertices[idx].groups:
                n=modelo.vertex_groups[gg.group].name
                if n not in rig.data.bones:continue
                if (z<pelve-.04 or ponta) and n.endswith('_'+('l' if s=='r' else 'r')):continue
                wg[n]=wg.get(n,0)+gg.weight/(d+.001)**2
        if z>(.849 if curto else .889):return [('head',1.)]
        if z<.055:return [('foot_'+s,1.)]
        if curto and k not in maos and z<.557:
            if z<.371:
                t=max(0,min(1,(z-joelho+.045)/.09))
                if z<.073:t=0
                return [(n,a) for n,a in [('calf_'+s,1-t),('thigh_'+s,t)] if a>0]
            if z<.526:
                t=max(0,min(1,(z-.372)/.126))
                return [(n,a) for n,a in [('thigh_'+s,1-t),('pelvis',t)] if a>0]
            t=max(0,min(1,(z-.526)/.083))
            return [(n,a) for n,a in [('pelvis',1-t),('spine_03',t)] if a>0]
        if curto and .557<=z<.724:
            a=max(0,min(1,(abs(x)-(.13-.017*min(1,(z-.557)/.1)))/.039))
            br=max(0,min(1,(z-.568)/.069))
            return [(n,w) for n,w in [('spine_04',1-a),('lowerarm_'+s,a*(1-br)),('upperarm_'+s,a*br)] if w>0]
        if curto and abs(x)<.155 and z<.651:
            wg={n:a for n,a in wg.items() if not n.startswith(('hand','upperarm','lowerarm','wrist','index','thumb','pinky','ring','middle'))}
        if k in maos or (abs(x)>.159 and punho-.17<z<cot+.025):
            braco=max(0.,min(1.,(z-cot+.035)/.07))
            mao=max(0.,min(1.,(punho+.024-z)/.046))
            dedos=sorted(((n,a) for n,a in wg.items() if n.startswith(('index','middle','ring','pinky','thumb')) and n.endswith('_'+s)),key=lambda e:-e[1])[:2]
            wdedo=.18*mao if dedos else 0.
            tupla=[('hand_'+s,mao-wdedo),('lowerarm_'+s,1-mao-braco),('upperarm_'+s,braco)]
            tupla.extend((n,wdedo*a/sum(d for _,d in dedos)) for n,a in dedos)
            return [(n,a) for n,a in tupla if a>0]
        if abs(x)<(.159 if curto else .135) and z<pelve+.055 and z>joelho+.06:
            t=max(0,min(1,(z-pelve+.087)/.115))
            return [(n,a) for n,a in [('pelvis',t),('thigh_'+s,1-t)] if a>0]
        if z<joelho+.13:wg={n:w for n,w in wg.items() if n.startswith(('thigh','calf','foot','ball'))}
        if z<pelve-.055 and abs(x)<.143:wg={n:w for n,w in wg.items() if n.startswith(('thigh','calf','foot','ball','pelvis'))}
        if not wg:wg={'thigh_'+s:1} if z<pelve else {'spine_03':1}
        total=sum(wg.values());w={n:a/total for n,a in wg.items()}
        if calor[k]:
            taxa=.06 if abs(z-pelve)<.087 or ponta and z<punho+.025 or z>ombro-.11 else .28
            for n,a in calor[k].items():
                if n in wg:w[n]+=taxa*a
        ws=sorted(w.items(),key=lambda x:-x[1])[:4]
        soma=sum(w for n,w in ws)
        return [(n,w/soma) for n,w in ws]
    for k,v in enumerate(m.vertices):
        for n,w in calc(v.co,k):
            g=o.vertex_groups.get(n) or o.vertex_groups.new(name=n);g.add([k],w,'REPLACE')
    assert all(1<=len(v.groups)<=4 and abs(sum(g.weight for g in v.groups)-1)<.0002 for v in m.vertices)
    modelo.hide_set(True);modelo.hide_render=True
    bpy.ops.object.select_all(action='DESELECT');o.select_set(True);rig.select_set(True)
    world=rig.matrix_world.copy();rig.parent=None;rig.matrix_world=world
    bpy.context.scene.unit_settings.system='METRIC';bpy.context.scene.unit_settings.scale_length=.01
    rig.matrix_world=Matrix.Scale(100.,4)@world
    bpy.context.view_layer.update()
    bpy.context.view_layer.objects.active=rig
    bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
    o.name='SK_IA_'+id
    bpy.context.view_layer.update()
    proteger(fbx)
    bpy.ops.export_scene.fbx(filepath=str(fbx),use_selection=True,object_types={'ARMATURE','MESH'},add_leaf_bones=False,bake_anim=False,use_mesh_modifiers=False,apply_unit_scale=True,mesh_smooth_type='FACE',axis_forward='-Y',axis_up='Z',path_mode='STRIP')
    arquivo=p/'Personagem.blend';proteger(arquivo);bpy.ops.wm.save_as_mainfile(filepath=str(arquivo))
    info=dict(j,calor=sum(bool(x) for x in calor),ossos=len(rig.data.bones),grupos=len(o.vertex_groups),alt_fb=round(o.dimensions.z,3),juntas=[pelve,joelho,ombro,cot,punho],ref=b)
    print('E3_02 malha',info,flush=True)
    assert abs(o.dimensions.z-j['altura'])<.02 and fbx.stat().st_size>200000
    f=p/'rig.json';proteger(f);f.write_text(json.dumps(info,ensure_ascii=False),encoding='utf8')
for arq in sorted(out.glob('*/limpeza.json')):armar(arq.parent)

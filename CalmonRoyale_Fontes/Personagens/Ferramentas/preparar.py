# coding: utf-8
from pathlib import Path
import bpy,bmesh,sys,math,json,shutil,datetime
from mathutils import Vector
base=Path(__file__).resolve().parents[1]
out=base/'Etapa3'; prints=base.parent/'Prints'
backup=Path(r'E:\CalmonRoyale_Backups')/('IA_'+datetime.datetime.now().strftime('%Y%m%d_%H%M%S'))
def proteger(p):
    if p.exists():
        b=backup/p.relative_to(base.parent);b.parent.mkdir(parents=True,exist_ok=True)
        shutil.copy2(p,b)
dados=[
('04_Personagem_base_gratuito','Base','Personagem base',178,0),
('01_Pistolinha_frente','Pistolinha','Pistolinha',150,1),
('02_Homem_de_terno_frente','Terno','Homem de terno',180,1),
('03_Mulher_de_verde_frente','Verde','Mulher de verde',168,1),
('01_Vaqueiro_do_Sertao','Vaqueiro','Vaqueiro do Sertão',178,2),
('02_Guardiao_da_Serra','Guardiao','Guardião da Serra',178,3),
('03_Corredor_Noturno','Noturno','Corredor Noturno',178,3),
('04_Piloto_do_Trilhao','Piloto','Piloto do Trilhão',178,2),
('05_Elite_Dourada','Elite','Elite Dourada',178,4)]
def previa(o,nome):
    sc=bpy.context.scene
    sc.render.engine='CYCLES';sc.cycles.samples=3;sc.cycles.use_denoising=True
    sc.render.resolution_x=1000;sc.render.resolution_y=720;sc.render.resolution_percentage=100
    sc.view_settings.view_transform='AgX'
    w=bpy.data.worlds.new('Fundo');sc.world=w;w.use_nodes=True
    w.node_tree.nodes['Background'].inputs[0].default_value=(.52,.60,.71,1)
    w.node_tree.nodes['Background'].inputs[1].default_value=.85
    h=o.dimensions.z
    dup=o.copy();sc.collection.objects.link(dup);dup.rotation_mode='XYZ';dup.rotation_euler.z=math.pi
    o.location.x=-.35*h;dup.location.x=.35*h
    cam=bpy.data.objects.new('Câmera',bpy.data.cameras.new('Câmera'));sc.collection.objects.link(cam);sc.camera=cam
    cam.data.type='ORTHO';cam.data.ortho_scale=h*1.51;cam.location=(0,-3*h,h*.5);cam.rotation_euler=(math.pi/2,0,0)
    for i,xyz in enumerate([(-1,-2,2.1),(1,-1,.65),(.6,1,2.4)]):
        d=bpy.data.lights.new('Softbox','AREA');d.energy=[95,42,115][i]*h*h;d.shape='DISK';d.size=1.8*h
        lamp=bpy.data.objects.new(d.name,d);sc.collection.objects.link(lamp);lamp.location=Vector(xyz)*h
        lamp.rotation_euler=(Vector((0,0,h*.55))-lamp.location).to_track_quat('-Z','Y').to_euler()
    arq=prints/('E3_01_'+nome+'.png');proteger(arq)
    sc.render.filepath=str(arq);bpy.ops.render.render(write_still=True)
    o.location.x=0
    for ob in list(sc.objects):
        if ob!=o:bpy.data.objects.remove(ob,do_unlink=True)
def limpar(indice,dado):
    stem,id,nome,altura,raro=dado
    arq=base/'Modelos_IA'/(stem+'.glb')
    if not arq.is_file(): return
    pasta=out/id;pasta.mkdir(parents=True,exist_ok=True)
    if (pasta/'limpeza.json').exists() and '--refazer' not in sys.argv:return
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=str(arq))
    o=next(o for o in bpy.context.scene.objects if o.type=='MESH')
    bpy.context.view_layer.objects.active=o;bpy.ops.object.select_all(action='DESELECT');o.select_set(True)
    bpy.ops.object.transform_apply(location=True,rotation=True,scale=True)
    me=o.data;o.name=id
    im=next(i for i in bpy.data.images if i.type=='IMAGE')
    assert tuple(im.size)==(1024,1024) and len(me.uv_layers)==1
    dest=pasta/('T_IA_'+id+'.png');proteger(dest);im.filepath_raw=str(dest);im.file_format='PNG';im.save();im.pack()
    z=min(v.co.z for v in me.vertices)
    for v in me.vertices:v.co.z-=z
    me.update();bpy.context.view_layer.update()
    previa(o,id+'_Antes')
    bm=bmesh.new();bm.from_mesh(me);antes=len(bm.verts)
    bmesh.ops.remove_doubles(bm,verts=list(bm.verts),dist=.000085)
    fusoes=antes-len(bm.verts)
    livres=set(bm.verts);retirados=0
    while livres:
        fila=[livres.pop()];comp=[]
        while fila:
            v=fila.pop();comp.append(v)
            for e in v.link_edges:
                q=e.other_vert(v)
                if q in livres:livres.remove(q);fila.append(q)
        if len(comp)<35:
            bmesh.ops.delete(bm,geom=comp,context='VERTS');retirados+=len(comp)
    bmesh.ops.dissolve_degenerate(bm,dist=.000002,edges=list(bm.edges))
    bordas=[e for e in bm.edges if e.is_boundary]
    if bordas:bmesh.ops.holes_fill(bm,edges=bordas,sides=0)
    baixo=min(v.co.z for v in bm.verts);topo=max(v.co.z for v in bm.verts)
    h=altura*.01
    for v in bm.verts:
        v.co.z-=baixo;v.co*=h/(topo-baixo)
    ajuste=0
    if id=='Pistolinha':
        # Alisar apenas a peça que cruza a testa, abaixo da cinta traseira do boné.
        for v in bm.verts:
            x,y,z=v.co/h
            if .882<z<.931 and y<-.107 and abs(x)<.078:
                v.co.y=h*(-.089+min(.014,x*x*2.1))
                v.co.z=h*(.916+(z-.91)*.38)
                ajuste+=1
        viz=[v for v in bm.verts if abs(v.co.x)<.068*h and v.co.y<-.081*h and .912*h<v.co.z<.933*h]
        for j in range(2):bmesh.ops.smooth_vert(bm,verts=viz,factor=.42,use_axis_x=True,use_axis_y=True,use_axis_z=True)
        assert ajuste>0
    for lado in [-1,1]:
        pe=[v for v in bm.verts if v.co.x*lado>0 and v.co.z<h*.08]
        z0=min(v.co.z for v in pe)
        for v in pe:
            z=v.co.z
            if z-z0<.009*h:v.co.z=0
            else:v.co.z=(z-z0-.009*h)*(.08*h)/(.08*h-z0-.009*h)
    bmesh.ops.triangulate(bm,faces=list(bm.faces))
    # Reforço localizado em juntas sem perder a UV original.
    if len(bm.faces)<11000:
        es=[e for e in bm.edges if e.calc_length()>.022*h and (abs(e.verts[0].co.z/h-.28)<.045 or (.57<e.verts[0].co.z/h<.83 and abs(e.verts[0].co.x)>.09*h))]
        if es:bmesh.ops.subdivide_edges(bm,edges=es[:1800],cuts=1,use_grid_fill=False)
    bmesh.ops.triangulate(bm,faces=list(bm.faces))
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    for face in bm.faces:face.smooth=True
    for e in bm.edges:e.smooth=e.calc_face_angle(0)<math.radians(40)
    if any(e.is_boundary for e in bm.edges):
        bmesh.ops.holes_fill(bm,edges=[e for e in bm.edges if e.is_boundary],sides=0)
        bmesh.ops.triangulate(bm,faces=list(bm.faces))
    if id=='Pistolinha':
        for v in bm.verts:
            x,y,z=v.co/h
            if y<-.080 and .912<z<.93 and abs(x)<.075:
                v.co.z=h*(.922+(z-.915)*.13)
    for _ in range(6):
        ruins=[e for e in bm.edges if len(e.link_faces)>2]
        if not ruins:break
        retirar=set()
        for e in ruins:
            fs=sorted(e.link_faces,key=lambda f:(-sum(not k.is_manifold for k in f.edges),f.calc_area()))
            retirar.update(fs[:-2])
        bmesh.ops.delete(bm,geom=list(retirar),context='FACES')
        bmesh.ops.holes_fill(bm,edges=[e for e in bm.edges if e.is_boundary],sides=0)
        bmesh.ops.triangulate(bm,faces=list(bm.faces))
    for _ in range(64):
        ab=[e for e in bm.edges if not e.is_manifold and e.link_faces]
        if not ab:break
        bmesh.ops.pointmerge(bm,verts=list(min(ab,key=lambda e:e.calc_length()).verts),merge_co=sum((v.co for v in min(ab,key=lambda e:e.calc_length()).verts),Vector())/2)
        bmesh.ops.holes_fill(bm,edges=[e for e in bm.edges if e.is_boundary],sides=0)
        bmesh.ops.triangulate(bm,faces=list(bm.faces))
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    livres=sum(e.is_boundary for e in bm.edges)
    bm.to_mesh(me);bm.free();me.update();bpy.context.view_layer.update()
    uv=me.uv_layers.active.data
    erros=sum(not all(math.isfinite(k) and -.01<=k<=1.01 for k in l.uv) for l in uv)
    print("E3_01 conferir",id,erros,livres,o.dimensions.z,h,len(me.polygons),flush=True)
    assert not erros and not livres and abs(o.dimensions.z-h)<.0001 and len(me.polygons)<=20000
    previa(o,id+'_Depois')
    arqBlend=pasta/'Limpo.blend';proteger(arqBlend);bpy.ops.wm.save_as_mainfile(filepath=str(arqBlend))
    info=dict(id=id,nome=nome,altura=altura,raridade=raro,ordem=indice,material=im.name,vertices=len(me.vertices),triangulos=len(me.polygons),fusoes=fusoes,fragmentos=retirados,furos=len(bordas),bordas_finais=livres,uv_erros=erros,ajuste_bone=ajuste)
    prot=pasta/'limpeza.json';proteger(prot);prot.write_text(json.dumps(info,ensure_ascii=False,indent=2),encoding='utf8')
    print('E3_01 PASS',info,flush=True)
if __name__=='__main__':
    for i,d in enumerate(dados):limpar(i,d)

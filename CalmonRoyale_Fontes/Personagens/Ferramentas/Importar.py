from pathlib import Path
import json,unreal as u
root=Path(r'E:\UnrealProjetos\CalmonRoyale_Fontes\Personagens\Etapa3')
A=u.EditorAssetLibrary;T=u.AssetToolsHelpers.get_asset_tools()
def load(path): return A.load_asset(path) if A.does_asset_exist(path) else None
def prop(x,k,v):x.set_editor_property(k,v)
def importa(path,pasta,op=None):
    t=u.AssetImportTask();t.filename=str(path);t.destination_path=pasta;t.automated=True;t.save=True;t.replace_existing=bool(op)
    if op:
        t.options=op;t.factory=u.FbxFactory()
    T.import_asset_tasks([t]);u.log('E3_02 arquivos '+str(t.imported_object_paths))
def fbx_novo(f,pasta,nome):
    return (f.parent/(nome+'.fbx')).stat().st_mtime>(root.parents[2]/'Plugins/GameFeatures/CalmonRoyale/Content/IA'/f.parent.name/(nome+'.uasset')).stat().st_mtime
for f in sorted(root.glob('*/rig.json')):
    j=json.loads(f.read_text(encoding='utf8'));id=j['id'];pasta='/CalmonRoyale/IA/'+id
    nome='SK_IA_'+id
    ant=load(pasta+'/'+nome)
    if not ant or fbx_novo(f,pasta,nome):
        op=u.FbxImportUI()
        for k,v in dict(automated_import_should_detect_type=False,mesh_type_to_import=u.FBXImportType.FBXIT_SKELETAL_MESH,import_as_skeletal=True,import_mesh=True,import_animations=False,import_materials=False,import_textures=False,create_physics_asset=True).items():prop(op,k,v)
        obj=op.get_editor_property('skeletal_mesh_import_data')
        prop(obj,'normal_import_method',u.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS)
        prop(obj,'convert_scene',True);prop(obj,'convert_scene_unit',True)
        if ant:
            op.set_editor_property('skeleton',ant.get_editor_property('skeleton'));op.set_editor_property('create_physics_asset',False)
        importa(f.parent/(nome+'.fbx'),pasta,op)
    m=load(pasta+'/'+nome);assert m,nome
    u.log('E3_02 importado '+id+' '+str(m.get_bounds().box_extent)+' '+str(m.get_editor_property('skeleton'))+' '+str(m.get_editor_property('physics_asset')))
    assert m.get_editor_property('skeleton') and abs(m.get_bounds().box_extent.z*2-j['altura'])<4
    if not load(pasta+'/T_IA_'+id):importa(f.parent/('T_IA_'+id+'.png'),pasta)
    rig=pasta+'/IK_'+id;rtg=pasta+'/RTG_'+id
    path='/Game/Characters/Heroes/Mannequin/Rig/'
    di=load(rig) or A.duplicate_asset(path+'IK_Mannequin',rig)
    assert di
    cr=u.IKRigController.get_controller(di)
    cr.set_skeletal_mesh(m);A.save_loaded_asset(di,False)
    rt=load(rtg) or A.duplicate_asset(path+'RTG_Mannequin',rtg)
    ctrl=u.IKRetargeterController.get_controller(rt)
    ctrl.set_ik_rig(u.RetargetSourceOrTarget.TARGET,di)
    ctrl.set_preview_mesh(u.RetargetSourceOrTarget.TARGET,m)
    assert A.save_loaded_asset(rt,False)
    u.log('E3_02 IK pronto '+id)
u.log('E3_02 PASS esqueletos')

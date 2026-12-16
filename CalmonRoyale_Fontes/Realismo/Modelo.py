import unreal as u
from pathlib import Path
raiz=Path(r'E:\UnrealProjetos\CalmonRoyale_Fontes\Blender')
for nome in ['Manny','Quinn']:
    m=u.EditorAssetLibrary.load_asset('/Game/Characters/Heroes/Mannequin/Meshes/SKM_'+nome)
    assert m
    u.log('CR_ROUPA base '+m.get_path_name()+' '+m.get_editor_property('skeleton').get_path_name())
    arq=raiz/(nome+'_Lyra.fbx')
    if not arq.exists():
        t=u.AssetExportTask()
        t.object=m;t.automated=True;t.prompt=False;t.filename=str(arq)
        t.exporter=u.SkeletalMeshExporterFBX()
        op=u.FbxExportOption()
        op.set_editor_property('level_of_detail',False)
        op.set_editor_property('collision',False)
        t.options=op
        assert u.Exporter.run_asset_export_task(t),str(t.errors)
    assert arq.stat().st_size>100000
u.log('CR_ROUPA PASS exportacao de referencia')

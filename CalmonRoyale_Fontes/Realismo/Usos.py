import unreal as u
A=u.EditorAssetLibrary
for nome in ['Reboco','Cimento','Telha','Asfalto','Pedra','Terra','Cascalho','Folha','Madeira','Metal']:
    m=A.load_asset('/CalmonRoyale/Arte/M_CR_'+nome)
    assert m,nome
    flags=['instanced_static_meshes']
    if nome in ['Madeira','Metal','Folha','Telha','Reboco']:flags.append('nanite')
    if nome in ['Asfalto','Pedra','Cimento','Terra','Cascalho']:flags.append('spline_meshes')
    if nome in ['Madeira','Metal']:flags.append('skeletal_mesh')
    for flag in flags:
        m.set_editor_property('used_with_'+flag,True)
        assert m.get_editor_property('used_with_'+flag)
    u.MaterialEditingLibrary.recompile_material(m)
    assert A.save_loaded_asset(m,False)
    u.log('CR_ARTE usos '+nome+' '+str(flags))
u.log('CR_ARTE PASS usos')

import unreal as u
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
ed=u.get_editor_subsystem(u.UnrealEditorSubsystem)
world=ed.get_editor_world()
assert world.get_name()=='L_Calmon_Pontos'
A=u.EditorAssetLibrary
cube=A.load_asset('/Engine/BasicShapes/Cube')
mat=A.load_asset('/CalmonRoyale/Visual/MI5_Metal')
tinta=A.load_asset('/CalmonRoyale/Arte/Cores/MI_CR_Madeira_305E67')
todos={a.get_actor_label():a for a in actors.get_all_level_actors()}
def put(cl,n,x,y,z):
    a=todos.get(n) or actors.spawn_actor_from_class(cl,u.Vector(x,y,z),u.Rotator(0,0,90))
    a.set_actor_label(n);return a
for i,(nome,x,y) in enumerate([('R. Otonio V. Velozo',-92,-237),('R. Benjamin Constant',-67,292),('R. da Saudade',-343,516),('R. Serafim Barreto',268,134)]):
    x*=100;y*=100
    for j,z,d,m in [('Haste',129,(.08,.075,2.59),mat),('Painel',252,(.075,2.83,.54),tinta)]:
        a=put(u.StaticMeshActor,'Rua '+j+' '+nome,x,y,z)
        c=a.get_component_by_class(u.StaticMeshComponent);c.set_static_mesh(cube);c.set_material(0,m);c.set_collision_profile_name('NoCollision')
        a.set_actor_scale3d(u.Vector(*d))
    a=put(u.TextRenderActor,'Rua Nome '+nome,x,y+5,252)
    t=a.get_component_by_class(u.TextRenderComponent)
    t.set_text(nome);t.set_world_size(18.5)
    t.set_horizontal_alignment(u.HorizTextAligment.EHTA_CENTER)
    t.set_vertical_alignment(u.VerticalTextAligment.EVRTA_TEXT_CENTER)
    t.set_text_render_color(u.Color(240,241,232,255))
count=0
for a in todos.values():
    if a.get_actor_label()=='Casarão do Arroz':
        for t in a.get_components_by_class(u.TextRenderComponent):
            t.set_text("CASARÃO DO ARROZ 1928");count+=1
assert count==2,count
assert u.get_editor_subsystem(u.LevelEditorSubsystem).save_current_level()
u.log("E5 PASS placas e inscrição")

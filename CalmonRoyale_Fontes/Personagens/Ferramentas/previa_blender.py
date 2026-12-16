import bpy, sys, math, mathutils
argv = sys.argv[sys.argv.index("--")+1:]; glb, out = argv[0], argv[1]
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.gltf(filepath=glb)
objs=[o for o in bpy.context.scene.objects if o.type=='MESH']
pts=[o.matrix_world @ mathutils.Vector(c) for o in objs for c in o.bound_box]
mn=mathutils.Vector((min(p.x for p in pts),min(p.y for p in pts),min(p.z for p in pts))); mx=mathutils.Vector((max(p.x for p in pts),max(p.y for p in pts),max(p.z for p in pts)))
ctr=(mn+mx)/2; size=max(mx-mn)
print("DIM", tuple(round(v,3) for v in (mx-mn)), "tris", sum(len(o.data.polygons) for o in objs))
sc=bpy.context.scene; sc.render.engine='BLENDER_EEVEE' if 'BLENDER_EEVEE' in [e.identifier for e in bpy.types.RenderSettings.bl_rna.properties['engine'].enum_items] else 'BLENDER_EEVEE_NEXT'
sc.render.resolution_x=640; sc.render.resolution_y=800
w=bpy.data.worlds.new("w"); sc.world=w; w.use_nodes=True; w.node_tree.nodes['Background'].inputs[0].default_value=(0.8,0.8,0.8,1); w.node_tree.nodes['Background'].inputs[1].default_value=1.0
cam=bpy.data.objects.new("cam",bpy.data.cameras.new("cam")); sc.collection.objects.link(cam); sc.camera=cam
cam.data.type='ORTHO'; cam.data.ortho_scale=size*1.15
# vista frente (descobre eixo frontal pelo menor eixo horizontal)
for i,ang in enumerate([0,180]):
    up=2 if (mx-mn).z>= (mx-mn).y else 1
    r=size*3
    a=math.radians(ang)
    if up==2: cam.location=ctr+mathutils.Vector((math.sin(a)*r,-math.cos(a)*r,0))
    else: cam.location=ctr+mathutils.Vector((math.sin(a)*r,0,math.cos(a)*r))
    d=ctr-cam.location; cam.rotation_euler=d.to_track_quat('-Z','Z' if up==2 else 'Y').to_euler()
    sc.render.filepath=f"{out}_{ang}.png"; bpy.ops.render.render(write_still=True)


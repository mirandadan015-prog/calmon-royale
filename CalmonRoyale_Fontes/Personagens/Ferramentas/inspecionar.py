from pathlib import Path
import bpy,mathutils
base=Path(__file__).resolve().parents[1]
for f in sorted((base/'Modelos_IA').glob('*.glb')):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=str(f))
    o=next(o for o in bpy.context.scene.objects if o.type=='MESH')
    print(f.name,len(o.data.vertices),len(o.data.polygons),[tuple(round(x,3) for x in o.matrix_world@mathutils.Vector(o.bound_box[i])) for i in (0,6)],[(im.name,tuple(im.size)) for im in bpy.data.images if im.type=='IMAGE'],len(o.data.uv_layers))
    if 'Pistolinha' in f.name:
        for i in range(87,100):
            vs=[o.matrix_world@v.co for v in o.data.vertices];z=min(v.z for v in vs)+i*.01
            pp=[v for v in vs if abs(v.z-z)<.005 and abs(v.x)<.046]
            if pp:print(i,len(pp),round(min(v.y for v in pp),4),round(max(v.y for v in pp),4))

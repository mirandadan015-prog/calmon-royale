import bpy
from pathlib import Path
bpy.ops.wm.open_mainfile(filepath=str(Path(__file__).resolve().parents[1]/'Etapa3/Pistolinha/Personagem.blend'))
o=bpy.data.objects['SK_IA_Pistolinha'];pts=[o.matrix_world@v.co/150 for v in o.data.vertices]
for z in [.32,.38,.46,.51,.56,.60,.62,.64,.66,.68,.71,.75]:
    subset=sorted([(abs(v.x),o.vertex_groups[max(o.data.vertices[i].groups,key=lambda g:g.weight).group].name) for i,v in enumerate(pts) if abs(v.z-z)<.012 and abs(v.x)>.065])
    prev=0;n='';ns=[]
    for x,k in subset:
        a=k[:3]
        if a!=n or x-prev>.018:ns.append((round(x,3),a))
        prev=x;n=a
    print(z,ns[:12],round(prev,3))

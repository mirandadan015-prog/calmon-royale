from pathlib import Path
import bpy,json,collections
e=Path(__file__).resolve().parents[1]/'Etapa3'
for p in sorted(e.glob('*/Personagem.blend')):
    bpy.ops.wm.open_mainfile(filepath=str(p));id=p.parent.name;o=bpy.data.objects['SK_IA_'+id]
    h=o.dimensions.z
    erros=[]
    for v in o.data.vertices:
        x,y,z=(o.matrix_world@v.co)/h
        if .29<z<.63 and abs(x)>.164:
            w=max(v.groups,key=lambda g:g.weight)
            n=o.vertex_groups[w.group].name
            if not any(a in n for a in ('arm','hand','thumb','pinky','middle','index','ring')):
                erros.append((round(x,3),round(y,3),round(z,3),n))
    print('E3_DIAG',id,len(erros),erros[:4])

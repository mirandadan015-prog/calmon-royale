import bpy,math,collections
from pathlib import Path
for f in sorted((Path(__file__).resolve().parents[1]/'Etapa3').glob('*/Personagem.blend')):
    bpy.ops.wm.open_mainfile(filepath=str(f));id=f.parent.name;o=bpy.data.objects['SK_IA_'+id]
    pts=[o.matrix_world@v.co/o.dimensions.z for v in o.data.vertices]
    def principal(v):
        return o.vertex_groups[max(v.groups,key=lambda g:g.weight).group].name
    def familia(n):
        return 'mao' if n.startswith(('hand','wrist','lowerarm','middle','ring','thumb','pinky','index','upperarm','elbow')) else 'perna' if n.startswith(('thigh','calf','ball','foot')) else 'centro'
    diferenca=[]
    for e in o.data.edges:
        i,j=e.vertices;a=pts[i];b=pts[j];n=principal(o.data.vertices[i]);m=principal(o.data.vertices[j]);x={familia(n),familia(m)}
        if ('mao' in x and len(x)>1 and min(a.z,b.z)<.614) or ('perna' in x and 'centro' in x and min(a.z,b.z)<.33):
            diferenca.append((tuple(round(t,3) for t in a),n,m))
    print('E3_02',id,len(diferenca),diferenca[:4])
    if id=='Pistolinha':
        for l,r in [(0,.32),(.32,.42),(.42,.53),(.53,.62),(.62,.68)]:
            print('E3_02',l,collections.Counter(principal(v) for v in o.data.vertices if l<pts[v.index].z<r and 0<pts[v.index].x<.16))

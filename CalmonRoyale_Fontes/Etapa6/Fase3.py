from pathlib import Path
import sys,json
raiz=Path(__file__).resolve().parent
fase5=raiz.parent/'Etapa5'
__file__=str(fase5/'Cena.py')
sys.argv=['Cena.py','52']
exec(Path(__file__).read_text(encoding='utf8'))
out=raiz
def ler5(k):return json.loads((fase5/(k+'.json')).read_text(encoding='utf8'))
rand.seed(522023)
# As coberturas ficam em componentes separados para a câmera local.
grupo=ler5('F3')
grupo.update(ler5('F86'))
dados={}
for nome,regioes in {
'Praca':[(-22,-11,4.28,2.8),(-23,11,4.04,2.58),(19,-11,4.04,2.58),(0,-11,6.38,4.11),(-19,0,5,2.10),(19,0,5,2.10)],
'Redonda':[(0,0,4.4,3.33),(-6,5,3.14,2.86),(0,-8,3.2,2.86)],
'Rodoviaria':[(0,-5,20,3.78)]
}.items():
    m=grupo[nome];resto=[]
    faces=[[] for r in regioes]
    for tri in m['f']:
        x,y,z=[sum(tri[j::5])/3 for j in (3,4,5)]
        idx=next((i for i,(u,v,r,h) in enumerate(regioes) if z>=h and hypot(x-u,y-v)<=r),None)
        if idx==None:resto.append(tri)
        else:faces[idx].append(tri)
    for i,ff in enumerate(faces):
        assert len(ff)>0
        dados[nome+'T'+str(i)]={'m':m['m'],'f':ff,'b':[]}
    dados[nome]={'m':m['m'],'f':resto,'b':m['b']}
models.update(dados)
save(603,list(dados))

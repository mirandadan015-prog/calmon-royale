from pathlib import Path
import hashlib,json,sys,collections,math
G=Path(__file__).resolve().parent
V=G/'V2'
antes=Path(r'E:\CalmonRoyale_Backups\Realismo_20261215_B\Content')
agora=G.parents[1]/'Plugins/GameFeatures/CalmonRoyale/Content'
def armazenados(pasta):
    return [p for p in (pasta/'__ExternalActors__').rglob('*.uasset')]
count=collections.Counter()
for p in armazenados(antes):
    a=p.read_bytes()
    if b'CalmonCidade' not in a:continue
    n=agora/p.relative_to(antes)
    assert n.exists()
    b=n.read_bytes()
    for v in (b'CalmonCidade',b'CC_E20',b'CC_E30',b'CC_E40',b'CC_E50'):
        if v in a:assert v in b
    if b'CC_E30' in a:
        assert b'Cidade_V1' in b
        count['V1 com camada']+=1
    else:
        count['antigos não residenciais']+=1
        if b!=a:count['outras mudanças']+=1
for p in armazenados(agora):
    b=p.read_bytes()
    if b'CalmonV2' in b and b'Casas' in b and b'Cidade_V2' in b:count['V2']+=1
    if b'Agua_Calmon' in b:count['agua']+=1
print(dict(count))
assert count['V1 com camada']==101 and count['V2']==57 and count['agua']==8
casas=json.loads((V/'casas.json').read_text())
assert len(casas)==5932 and len(set(k[0] for k in casas))==len(casas)
assert all(len(a)==12 and 0<a[4]<130 and 0<a[5]<130 and math.isfinite(a[3]) for a in casas)
print('Casas',len(casas),'acessíveis',sum(q[9] for q in casas),'comércio',sum(q[10] for q in casas))
print('Conferência B OK')

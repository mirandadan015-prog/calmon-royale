from pathlib import Path
import json,struct,hashlib,sys
raiz=Path(__file__).resolve().parents[1]; e=raiz/'Etapa3';b=Path(r'E:\CalmonRoyale_Backups\Personagens_20261216_1214\Fontes\Personagens')
def sha(x):return hashlib.sha256(x.read_bytes()).digest()
q=list((raiz/'Modelos_IA').glob('*.glb'))
for k in q:
    if (b/'Modelos_IA'/k.name).exists():assert sha(k)==sha(b/'Modelos_IA'/k.name)
metas=[json.loads(a.read_text(encoding='utf8')) for a in sorted(e.glob('*/limpeza.json'))]
assert len(metas)==len(q)>=6
for m in metas:
    id=m['id'];p=e/id
    assert not m['bordas_finais'] and not m['uv_erros'] and m['triangulos']<=20000 and (p/'Limpo.blend').stat().st_size>200000
    assert struct.unpack('>II',(p/f'T_IA_{id}.png').read_bytes()[16:24])==(1024,1024)
    for lado in ['Antes','Depois']:
        pr=raiz.parent/'Prints'/f'E3_01_{id}_{lado}.png'
        assert pr.stat().st_size>50000 and b'IEND' in pr.read_bytes()[-15:]
    print(id,m['altura'],m['triangulos'])
print('E3_01 OK',len(metas))

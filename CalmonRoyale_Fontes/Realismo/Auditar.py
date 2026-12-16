from pathlib import Path
import csv,hashlib,sys,re
from datetime import datetime
p=Path(r'E:\UnrealProjetos')
b=Path(r'E:\CalmonRoyale_Backups\Realismo_20261215_A')
src=p/'Plugins/GameFeatures/CalmonRoyale'
g=Path(__file__).parent
tipo=sys.argv[1]
def hash(f):
    with f.open('rb') as stream: return hashlib.file_digest(stream,'sha256').hexdigest().upper()
with (b/'sha256.csv').open(encoding='utf-8-sig') as arq:
    orig=[p/k['Arquivo'] for k in csv.DictReader(arq) if '\\Content\\__ExternalActors__\\' in k['Arquivo']]
def dados(f):
    data=f.read_bytes()
    return {t for t in [b'CalmonCidade',b'CC_E20',b'CC_E30',b'CC_E40',b'CC_E50'] if t in data}
total,alterados=0,0
for f in orig:
    old=b/f.relative_to(p)
    tags=dados(old)
    if not tags: continue
    total+=1
    assert f.is_file() and tags.issubset(dados(f)),str(f)
    if hash(f)!=hash(old):alterados+=1
print('Atores originais com tags conferidos',total,'pacotes modificados',alterados)
if tipo in ['Antes','A']:assert not alterados
assert b'B_Calmon_BattleRoyale' in (src/'Content/Maps/L_MiguelCalmon.umap').read_bytes()
logs=sorted(g.glob('PIE-'+tipo+'-*.log'))
if logs:
    texto=logs[-1].read_text(encoding='utf-8',errors='replace')
    fotos=list((p/'CalmonRoyale_Fontes/Prints').glob(tipo+'_*.png'))
    print('Avisos HLOD',sum('MapCheck:' in i and 'HLOD_CC_Instancias' in i for i in texto.splitlines()))
    for line in texto.splitlines():
        if 'CR_R2 MEDIDA' in line or 'CR_R2 PASS' in line or 'CR_R2 FAIL' in line:print(line)
    print('Imagens',len(fotos))
    for foto in fotos:
        image=foto.read_bytes()
        assert image[:8]==b'\x89PNG\r\n\x1a\n',str(foto)
        print(foto.name,int.from_bytes(image[16:20],'big'),int.from_bytes(image[20:24],'big'),len(image))

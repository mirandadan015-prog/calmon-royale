from pathlib import Path
import json,zipfile,subprocess,hashlib
from PIL import Image
g=Path(__file__).resolve().parent
d=g/'dados'
p=g/'Texturas';p.mkdir(exist_ok=True)
def salvar(caminho,data):
    if caminho.exists():assert caminho.read_bytes()==data
    else:caminho.write_bytes(data)
    with Image.open(caminho) as img:
        assert img.size==(1024,1024);img.verify()
for nome,origem in [('Reboco','Plaster001'),('Terra','Ground037'),('Cimento','Concrete033'),('Asfalto','Asphalt012')]:
    with zipfile.ZipFile(d/(origem+'_1K-JPG.zip')) as z:
        for canal,ext in [('Color','D'),('NormalDX','N'),('Roughness','R')]:
            salvar(p/('T_'+nome+'_'+ext+'.jpg'),z.read(origem+'_1K-JPG_'+canal+'.jpg'))
for nome,origem in [('Telha','clay_roof_tiles'),('Pedra','cobblestone_02'),('Cascalho','gravel_ground_01')]:
    item=json.loads((d/(origem+'.json')).read_text())
    for canal,ext in [('Diffuse','D'),('nor_dx','N'),('Rough','R')]:
        q=item[canal]['1k']['jpg'];url=q['url']
        assert url.startswith('https://dl.polyhaven.org/file/ph-assets/Textures/jpg/1k/'+origem+'/')
        data=subprocess.check_output(['curl.exe','-fsSL','--proto','=https','--retry','2','--max-time','50',url])
        if 'md5' in q:assert hashlib.md5(data).hexdigest()==q['md5']
        salvar(p/('T_'+nome+'_'+ext+'.jpg'),data)
print('Texturas CC0 validadas',len(list(p.glob('*.jpg'))))

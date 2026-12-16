from pathlib import Path
import csv,hashlib,json,struct,re,datetime
p=Path(r'E:\UnrealProjetos')
g=Path(__file__).resolve().parent
base=g.parent
c=p/'Plugins/GameFeatures/CalmonRoyale'
b=Path(r'E:\CalmonRoyale_Backups\Realismo_20261215_D')
def sha(x):
    return hashlib.sha256(x.read_bytes()).hexdigest()
def audit():
    snap=b/'Content'
    antes=[x for x in snap.rglob('*') if x.is_file()]
    for f in antes:
        assert sha(f)==sha(c/'Content'/f.relative_to(snap)),str(f)
    print('Pacotes da cópia D intactos',len(antes))
    for idx in range(8):
        nome='SK_CR_%02d'%idx
        da=c/('Content/Trajes/DA_CR_Traje_%02d.uasset'%idx)
        m=c/('Content/Trajes/'+nome+'_B.uasset')
        assert (nome+'_B').encode() in da.read_bytes() and m.stat().st_size>10000,da
        dados=json.loads((base/'Blender'/(nome+'.json')).read_text(encoding='utf8'))
        assert len(dados['cores'])==6 and len(dados['pecas'])==5
        assert all(len(pt[3])>0 and abs(sum(x[1] for x in pt[3])-1)<.01 for pt in dados['v'])
        print(dados['titulo'],len(dados['v']),'vértices',len(dados['f']),'triângulos')
    for etapa in 'ABCD':
        log=sorted(g.glob('PIE-'+etapa+'-*.log'))[-1]
        txt=log.read_text(encoding='utf8',errors='replace')
        assert 'CR_R2 PASS parte='+etapa in txt,log.name
        imgs=sorted((base/'Prints').glob(etapa+'_*.png'))
        for img in imgs:
            z=img.read_bytes()
            assert z[:8]==b'\x89PNG\r\n\x1a\n' and b'IEND' in z[-16:] and img.name in txt,img.name
        print(etapa,len(imgs),'imagens',log.name,txt.count('CR_POUSO id='),'pousos',txt.count('missing usage flag'),'avisos de materiais')
    rede=sorted(g.glob('PIE-RedeD-*.log'))
    if rede:
        linhas=rede[-1].read_text(encoding='utf8',errors='replace').splitlines()
        for ln in linhas:
            if 'CR_R2 PASS' in ln or 'CR_ROUPA cliente recebeu' in ln or 'CR_R2 FAIL' in ln:print(ln)
if __name__=='__main__':audit()

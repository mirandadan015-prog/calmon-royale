import json,pathlib,hashlib,struct,re,csv,datetime
from pathlib import Path
p=Path(r'E:\UnrealProjetos');c=p/'Plugins/GameFeatures/CalmonRoyale';f=p/'CalmonRoyale_Fontes';g=f/'Realismo';r=f/'Prints';b=Path(r'E:\CalmonRoyale_Backups\Personagens_20261216_1214')
def validar(a):
    assert a.is_file(),a
    dados=a.read_bytes()
    assert len(dados)>20000 and dados[:8]==b'\x89PNG\r\n\x1a\n' and dados[-8:-4]==b'IEND',a
    return struct.unpack('>II',dados[16:24])
def sha(a):return hashlib.sha256(a.read_bytes()).digest()
def ultimo(n):return sorted(g.glob('PIE-'+n+'-*.log'))[-1].read_text(encoding='utf8',errors='replace')
def auditar():
    for nome in ['E3_02','E3_03','E3_04','E3_05','E3_Rede']:
        txt=ultimo(nome)
        assert 'CR_R2 PASS parte='+nome in txt,nome
        imagens=list(r.glob(nome+'_*.png'))
        assert all(validar(a)==(1920,1080) and a.name in txt for a in imagens)
        print(nome,len(imagens),'imagens')
        if nome in ('E3_02','E3_03'):
            assert len(re.findall('CR_POSE .*socket=1',txt))==60
            assert len(imagens)>=10
        if nome=='E3_03':assert txt.count('CR_IA LOD')==24
        if nome=='E3_04':assert 'classicos=8 bots=29' in txt and len(imagens)>=18
        if nome=='E3_05':
            assert 'vivos=30 centro=' in txt and 'CR_R2 zona' in txt and 'E3_TESTE dano restaurado em 30' in txt and len(imagens)>=12
            print(*[ln for ln in txt.splitlines() if 'CR_R2 MEDIDA' in ln],sep='\n')
        if nome=='E3_Rede':assert 'CR_ROUPA cliente recebeu' in txt
    ant=[a for a in (b/'Content').rglob('*') if a.is_file()]
    divergentes=[str(a) for a in ant if sha(a)!=sha(c/a.relative_to(b))]
    print('Conteúdo anterior',len(ant),'diferentes',len(divergentes),divergentes[:2]);assert not divergentes
    print('IA',len(list((c/'Content/IA').rglob('*.uasset'))),'ativos')
    print('E3 FIM OK')
if __name__=='__main__':auditar()

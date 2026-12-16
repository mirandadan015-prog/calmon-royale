"""Confere mapas, cópias originais e provas do Unreal. Uso por linha de comando na pasta da Etapa4."""
from pathlib import Path
import hashlib,json,sys,struct,re,datetime,csv
e=Path(__file__).resolve().parent
f=e.parent;g=f/'Realismo';p=f.parent;c=p/'Plugins/GameFeatures/CalmonRoyale';b=Path(r'E:\CalmonRoyale_Backups\MapaPontos_20261216_1333')
def check(val,msg):
    if not val:raise RuntimeError(msg)
def sha(p):return hashlib.sha256(p.read_bytes()).digest()
def ultimo(k):
    arq=sorted(g.glob('PIE-'+k+'-*.log'))[-1]
    txt=arq.read_text(encoding='utf8',errors='replace')
    check('CR_R2 PASS parte='+k in txt and 'Fatal error' not in txt and 'CR_R2 FAIL' not in txt,arq)
    print(arq.name,'OK')
    return txt
def validar(imagem):
    a=imagem.read_bytes()
    check(a[:8]==b'\x89PNG\r\n\x1a\n' and a[-8:-4]==b'IEND' and len(a)>27000,imagem)
    return struct.unpack('>II',a[16:24])
def fontes():
    orig=[a for a in (b/'Content').rglob('*') if a.is_file()]
    for a in orig:
        atual=c/'Content'/a.relative_to(b/'Content')
        check(atual.is_file() and sha(a)==sha(atual),atual)
    print('SHA-256 preservado em',len(orig),'arquivos, incluindo L_MiguelCalmon e atores externos')
    shape=json.loads((e/'Mundo.json').read_text(encoding='utf8'))
    for i,(name,l,n,z,t) in enumerate(shape['centros']):
        casas=[k for bairro,k,*etc in shape['instances'] if bairro==i and re.fullmatch(r'Casa\d+',k)]
        cofre=[a for a in shape['loot'] if a[0]==i]
        print(name,'L',l,'N',n,t,len(casas),'casas,',len(cofre),'posições de loot')
        check(10<=len(casas)<=25 and cofre,name)
    for a in ('Pontos/DA_CR_Pontos.uasset','Pontos/T_Carta.uasset','Maps/L_Calmon_Pontos.umap'):
        check((c/'Content'/a).is_file(),a)
    for k in ('E4_Gerar','E4_Arte','E4_Nav','E4_Vistas'):
        data=ultimo(k)
        if k=='E4_Nav':check('confirmados=6' in data and 'tiles=0' not in data,'nav')
    fotos=[a for a in (f/'Prints').glob('E4_Vistas_*.png')]
    check(len(fotos)>=6 and all(validar(a)==(1920,1080) for a in fotos),fotos)
    print(len(fotos),'vistas HD')
def partida(k):
    t=ultimo(k)
    pousos=re.findall(r'E4_TESTE pouso (\d+) erro=([\d.]+)m',t)
    check(len(set(i for i,d in pousos))==6 and max(float(d) for i,d in pousos)<3.,pousos)
    check(len(re.findall('CR_POUSO id=',t))==30,'Quantidade de pousos')
    for q in ['CR_E4 marcou','CR_R2 abertura auto=1','CR_R2 zona','CR_R2 pouso vida=100.0/100.0','CR_E4 automatico tipo=6','CR_R2 coleta id=','CR_R2 MEDIDA '+k+' 1920x1080','ECRFase::Fim, 1 vivos']:
        check(q in t,q)
    if k in ('E4_Final','E4_Jogo'):
        check(len(re.findall('entrada [123] livre=1',t))==3,'Interiores')
        check('CR_E4 automatico tipo=4' in t,'Munição automática')
    for a in (f/'Prints').glob(k+'_*.png'):
        check(validar(a)==(1920,1080),a)
    print('Pousos',pousos)
    print(re.search('CR_R2 MEDIDA .*',t).group(0))
if __name__=='__main__':
    fontes()
    if len(sys.argv)>1:partida(sys.argv[1])
    if 'completo' in sys.argv:
        check((p/'Config/DefaultEngine.ini').read_text(encoding='utf8').count('Map=/CalmonRoyale/Maps/L_Calmon_Pontos.L_Calmon_Pontos')>=2,'Padrao')
        ultimo('E4_Rede')
        tempo=ultimo('E4_Tempo')
        check('natural fim' in tempo,'Rodada')
        html=(f/'Comparacao_Locais.html').read_text(encoding='utf8')
        refs=re.findall(r'<img .*?src="([^"]+)"',html)
        check(len(refs)==12 and all((f/a).is_file() for a in refs),'Comparação')
    print('VERIFICAÇÃO CONCLUÍDA')

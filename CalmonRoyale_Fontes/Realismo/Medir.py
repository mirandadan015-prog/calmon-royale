from pathlib import Path
import csv,re,sys,datetime
raiz=Path(__file__).resolve().parent
dest=raiz.parent
medidas=[]
for arq in sorted(raiz.glob('PIE-*.log')):
    data=arq.read_text(encoding='utf-8',errors='replace')
    valores=re.findall(r'\[([^\]]+)\].*CR_R2 MEDIDA (\w+) (\d+x\d+) frames=(\d+) segundos=([\d.]+) fps=([\d.]+) picoMiB=([\d.]+) orcamentoMiB=([\d.]+) pool=(\d+) tela=([\d.]+) vivos=(\d+)',data)
    for hora,parte,tam,frames,seg,fps,pico,orcamento,pool,tela,vivos in valores:
        # Logs do Unreal usam UTC e nvidia-smi registra a hora local da Bahia.
        fim=datetime.datetime.strptime(hora,"%Y.%m.%d-%H.%M.%S:%f")-datetime.timedelta(hours=3)
        ini=fim-datetime.timedelta(seconds=float(seg))
        amostras=[]
        if arq.with_suffix('.csv').exists():
            for ln in arq.with_suffix('.csv').read_text().splitlines():
                if ln.count(',')!=2:continue
                t,m,u=ln.split(',')
                try:
                    if ini<=datetime.datetime.strptime(t,'%Y/%m/%d %H:%M:%S.%f')<=fim:amostras.append((int(m),int(u)))
                except ValueError:continue
        nvidia=max((m for m,u in amostras),default='sem amostra')
        hlod=sum('HLOD_CC_Instancias' in l and 'MapCheck:' in l for l in data.splitlines())
        medidas.append((arq.name,parte,tam,frames,seg,fps,pico,orcamento,pool,tela,vivos,nvidia,hlod,len(re.findall('CR_POUSO id=',data)),'sim' if 'CR_R2 PASS' in data else 'não'))
for row in medidas:print(row)
arq=dest/('Medidas-'+datetime.datetime.now().strftime('%Y%m%d-%H%M%S')+'.csv')
with arq.open('x',encoding='utf-8-sig',newline='') as f:
    w=csv.writer(f,delimiter=';')
    w.writerow(['Log','Etapa','Resolução','Quadros','Segundos','FPS','Pico RHI MiB','Orçamento RHI MiB','Pool MiB','r.ScreenPercentage','Vivos','Pico sistema MiB','Alertas HLOD','Pousos observados','Teste concluído'])
    w.writerows(medidas)

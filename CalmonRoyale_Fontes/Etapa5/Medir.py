from pathlib import Path
from datetime import datetime,timedelta
import re,csv
root=Path(__file__).resolve().parent;rows=[]
for log in sorted((root.parent/'Realismo').glob('PIE-E5*.log'),key=lambda l:l.stat().st_mtime_ns):
    text=log.read_text(encoding='utf8',errors='replace')
    if 'CR_R2 PASS' not in text:continue
    csvfile=log.with_suffix('.csv')
    if not csvfile.exists():continue
    data=[]
    for l in csvfile.read_text().splitlines():
        try:
            d,m,u=l.split(',');data.append((datetime.strptime(d,'%Y/%m/%d %H:%M:%S.%f'),int(m),int(u)))
        except ValueError:pass
    size=re.findall(r'^\[(.*?)\].*?CR_R2 MEDIDA .*? (\d+x\d+) frames=(\d+) segundos=([\d.]+) fps=([\d.]+) picoMiB=([\d.]+).*?tela=([\d.]+) vivos=(\d+)',text,re.M)
    minima=re.findall(r'E5 quadros=\d+ minimo=([\d.]+) p1=([\d.]+)',text)
    for ((date,res,frames,dur,avg,rhi,scale,alive),(minimum,percentil)) in zip(size,minima):
        fim=datetime.strptime(date,'%Y.%m.%d-%H.%M.%S:%f')-timedelta(hours=3)
        ini=fim-timedelta(seconds=float(dur))
        obs=[(mem,u) for d,mem,u in data if ini<=d<=fim]
        assert res=='1920x1080' and alive=='30' and min(float(minimum),float(avg))>0,log
        rows.append([log.name,res,scale,alive,frames,dur,avg,minimum,percentil,rhi,max([i for i,j in obs],default='-'),max([i for d,i,j in data],default='-')])
for r in rows[-4:]:print(*r)
with (root/'Desempenho.csv').open('w',encoding='utf-8-sig',newline='') as f:
    w=csv.writer(f,delimiter=';')
    w.writerow(['Log','Saída','Escala (%)','Vivos','Quadros','Tempo (s)','FPS médio','FPS mínimo por quadro','FPS no percentil 1','Pico RHI MiB','Pico placa MiB amostra','Pico placa MiB sessão'])
    w.writerows(rows)

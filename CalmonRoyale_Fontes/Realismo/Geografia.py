"""Censo V2. Metro local a leste e ao sul de (-11.429,-40.5955)."""
from pathlib import Path
import json,math,xml.etree.ElementTree as etree, gzip,csv,collections,sys,random
G=Path(__file__).resolve().parent
D=G/'dados';V=G/'V2';V.mkdir(exist_ok=True)
sys.path[:0]=[str(G/'geo_lib'),r'E:\CalmonCidade\CalmonCidade']
import numpy as np,shapely as sh,rasterio
from shapely.geometry import shape,Point,LineString,Polygon,box,mapping
from shapely.affinity import affine_transform
from shapely.strtree import STRtree
from PIL import Image
from cidade import dados,casas,cena
base=dados.carregar(G.parent)
lat,lon=-11.429,-40.5955
dy=110574;dx=111320*math.cos(math.radians(lat))
def local(a,b):return ((a-lon)*dx,(lat-b)*dy)
def loc(p):return affine_transform(p,[dx,0,0,-dy,-lon*dx,lat*dy])
area=box(-1008,-1008,1008,1008)
os=etree.parse(D/'osm.xml').getroot()
ns={n.get('id'):local(float(n.get('lon')),float(n.get('lat'))) for n in os.findall('node')}
propostas=[];aguas=[];marcos=[]
def grava(nome,obj):
    (V/nome).write_text(json.dumps(obj,ensure_ascii=False,separators=(',',':'),allow_nan=False),encoding='utf8')
def incluir(p,fonte,c):
    if p.is_valid and area.contains(p.centroid) and 12<p.area<12000:
        propostas.append((p,fonte,c))
def rec(geom):
    if geom.is_empty:return []
    if geom.geom_type in ('LineString','Polygon'):return [geom]
    return [z for q in getattr(geom,'geoms',[]) for z in rec(q)]
for n in os:
    tags={v.get('k'):v.get('v') for v in n.findall('tag')}
    if n.tag=='node':p=Point(ns[n.get('id')])
    elif n.tag=='way':
        pts=[ns[x.get('ref')] for x in n.findall('nd') if x.get('ref') in ns]
        if len(pts)<2:continue
        p=Polygon(pts) if pts[0]==pts[-1] and len(pts)>=4 else LineString(pts)
        if 'building' in tags and p.geom_type=='Polygon':incluir(p,'osm',1.)
        if tags.get('natural')=='water' or tags.get('landuse')=='reservoir' or 'waterway' in tags:
            for q in rec(p.intersection(area)):
                if q.length<3:continue
                pontos=q.simplify(.85)
                lago=pontos.geom_type=='Polygon'
                xy=list(pontos.exterior.coords)[:-1] if lago else list(pontos.coords)
                aguas.append(dict(id=n.get('id'),tipo='lago' if lago else 'corrego',nome=tags.get('name',''),
                    pontos=[[round(x,2),round(y,2),round(base.z(x,y),2)] for x,y in xy],area=round(q.area),extensao=round(q.length)))
    else:continue
    if (tags.get('amenity') in ('place_of_worship','marketplace') or tags.get('leisure') in ('stadium','park') or tags.get('man_made')=='water_tower' or tags.get('place')=='square') and area.contains(p.centroid):
        marcos.append(dict(id=n.get('id'),nome=tags.get('name',''),tipo=tags.get('man_made') or tags.get('amenity') or tags.get('leisure') or 'square',xy=[round(p.centroid.x,2),round(p.centroid.y,2)]))
grava('agua.json',aguas);grava('marcos.json',marcos)
with gzip.open(D/'077.csv.gz','rt') as arq:
    next(arq)
    for row in arq:
        a,b,*_=row.split(',',2)
        if abs(float(a)-lat)>.00925 or abs(float(b)-lon)>.00945:continue
        a,b,m,c,wkt,cod=next(csv.reader([row]))
        if float(c)>=.70:incluir(loc(sh.from_wkt(wkt)),'google',float(c))
with gzip.open(D/'ms.csv.gz','rt') as arq:
    for row in arq:
        obj=json.loads(row);p=obj['geometry']
        if p['type']!='Polygon':continue
        x,y=local(*p['coordinates'][0][0][:2])
        if max(abs(x),abs(y))<1200:incluir(loc(shape(p)),'microsoft',obj['properties'].get('confidence') or 0)
propostas.sort(key=lambda a:({'osm':0,'google':1,'microsoft':2}[a[1]],-a[2]))
counts=collections.Counter(p[1] for p in propostas)
print('Originais',counts,flush=True)
assert counts['google']>100 and counts['microsoft']>10
index=STRtree([e[0] for e in propostas]);selecionados=[];usados=set();dup=collections.Counter()
for i,(p,fonte,c) in enumerate(propostas):
    for j in index.query(p):
        if j not in usados:continue
        q=propostas[j][0]
        if p.intersection(q).area>.50*min(q.area,p.area):
            dup[fonte]+=1;break
    else:selecionados.append((p,fonte,c));usados.add(i)
print('Sobreposições removidas',dup,'seleção',len(selecionados),flush=True)
grava('predios.geojson',dict(type='FeatureCollection',features=[dict(type='Feature',properties={'fonte':f,'confianca':round(c,4)},geometry=mapping(affine_transform(p,[1/dx,0,0,-1/dy,lon,lat]))) for p,f,c in selecionados]))
with rasterio.open(D/'worldcover.tif') as src:
    xs=lon+np.arange(-1008,1009)/dx;ys=lat-np.arange(-1008,1009)/dy
    cols=np.floor((xs-src.transform.c)/src.transform.a).astype(int)
    rows=np.floor((ys-src.transform.f)/src.transform.e).astype(int)
    win=rasterio.windows.Window(cols.min(),rows.min(),int(np.ptp(cols))+1,int(np.ptp(rows))+1)
    cover=src.read(1,window=win)[np.ix_(rows-rows.min(),cols-cols.min())]
    assert cover.shape==(2017,2017) and (cover>0).all()
    Image.fromarray(cover).save(V/'WorldCover.png')
    tipos={10:'arvore',20:'arbusto',30:'campo',40:'cultivo',50:'construido',60:'solo',80:'agua'}
    masks={s:int(np.sum(cover==k)) for k,s in tipos.items()}
    for k,s in tipos.items():Image.fromarray((cover==k).astype('uint8')*255).save(V/(s+'.png'))
    print('Cobertura',masks)
print('Água',[(x['tipo'],x['nome'],x['area'],x['extensao']) for x in aguas])
print('Marcos',[(x['nome'],x['xy']) for x in marcos if x['tipo'] not in ('park','square')])
grava('estatisticas.json',dict(candidatos=counts,excluidos=dup,unicos=len(selecionados),pixels=masks))

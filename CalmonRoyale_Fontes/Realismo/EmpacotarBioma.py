"""Empacota o índice rural WorldCover no canal R e as duas escalas de ruído nos demais canais."""
from pathlib import Path
import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from scipy.ndimage import zoom
p=Path(__file__).resolve().parent/'V2'
v=np.asarray(Image.open(p/'WorldCover.png'))
b=np.zeros_like(v)
for k,x in {10:250,20:213,30:160,40:189,50:65,60:23,80:110}.items(): b[v==k]=x
r=gaussian_filter(b.astype(float),3.2)[::2,::2]
r=zoom(r,1024/len(r),order=1)
gen=np.random.default_rng(154)
g=gaussian_filter(gen.standard_normal(r.shape),6)
g=170+g/g.std()*24
a=np.clip(np.stack([r,g,gen.normal(176,35,r.shape)],axis=2),0,255).astype('uint8')
assert a.shape==(1024,1024,3) and a[:,:,0].min()<60 and a[:,:,0].max()>215
Image.fromarray(a).save(p/'T_CC_Bioma_V2.png')
print('CR_BIOMA',a.shape,int(a.min()),int(a.max()))

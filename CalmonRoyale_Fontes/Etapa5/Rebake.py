import bpy,numpy as np
from pathlib import Path
root=Path(__file__).resolve().parent
saida=root/'TexturasFonte'
def salvar(t,a,cor=False):
    n=a.shape[0]
    im=bpy.data.images.new(t,width=n,height=n,alpha=False,float_buffer=False)
    im.colorspace_settings.name='sRGB' if cor else 'Non-Color'
    if a.shape[2]==3:a=np.dstack((a,np.ones_like(a[:,:,0])))
    im.pixels.foreach_set(np.ascontiguousarray(a.clip(0,1),dtype=np.float32).ravel());im.update()
    im.filepath_raw=str(saida/(t+'.png'));im.file_format='PNG';im.save()
def uv_rebake(k):
    p=root.parent/'Personagens'/'Etapa3'/k
    bpy.ops.wm.open_mainfile(filepath=str(p/'Personagem.blend'))
    mesh=bpy.data.objects['SK_IA_'+k].data
    im=bpy.data.images.load(str(p/f'T_IA_{k}.png'),check_existing=False)
    n=2048
    im.scale(n,n);data=np.empty(n*n*4,dtype='f');im.pixels.foreach_get(data)
    cor=data.reshape(n,n,4)[:,:,:3].copy()
    def media(z,d=1):
        return (np.roll(z,d,1)+np.roll(z,-d,1)+np.roll(z,d,0)+np.roll(z,-d,0))*.25
    # Reconstrução por triângulo no UV original. Peso de pele separado por altura e cromaticidade.
    xyz=np.zeros((n,n,3),dtype='f')
    uv=np.array([a.uv[:] for a in mesh.uv_layers.active.data],dtype='f')*n-.5
    verts=np.array([v.co[:] for v in mesh.vertices],dtype='f');h=verts[:,2].max()
    for face in mesh.loop_triangles:
        a,b,c=uv[list(face.loops)];B=b-a;C=c-a;den=B[0]*C[1]-C[0]*B[1]
        if abs(den)<.01:continue
        x0,y0=np.maximum(np.floor(np.minimum(np.minimum(a,b),c)),0).astype(int)
        x1,y1=np.minimum(np.ceil(np.maximum(np.maximum(a,b),c)),n-1).astype(int)
        y,x=np.ogrid[y0:y1+1,x0:x1+1];u=x-a[0];v=y-a[1]
        w=(u*C[1]-v*C[0])/den;z=(v*B[0]-u*B[1])/den
        mask=(w>=-.001)&(z>=-.001)&(w+z<=1.001)
        A,U,V=verts[list(face.vertices)]
        xyz[y0:y1+1,x0:x1+1][mask]=A+w[mask,None]*(U-A)+z[mask,None]*(V-A)
    X,Y,Z=xyz.transpose(2,0,1)/h
    cara=(Z>.806)&(Y<-.004)&(abs(X)<.082)
    r,g,b=cor.transpose(2,0,1)
    pele=(r>g*1.12)&(r>b*1.24)&(g>.016)&(r<.94)&((Z>.80)|((abs(X)>.15)&(Z>.32)&(Z<.69)))
    mascara=media(pele.astype('f'))
    tom=(cor*.96+.04*media(cor))
    altos=tom-media(media(tom,2),3)
    cor=tom+np.clip(altos,-.054,.075)*np.where(cara,.63,.19).astype('f')[:,:,None]
    # Friso limpo no miolo da faixa do boné, sem deformar o crânio
    if k=='Pistolinha':
        faixa=(Z>.913)&(Z<.931)&(abs(X)<.033)&(Y<-.04)
        contorno=faixa&((abs(X)>.025)|(abs(Z-.922)>.0058))
        cor[faixa]=(.035,.025,.021);cor[contorno]=(.34,.19,.066)
        print('E5 FIVELA',faixa.sum(),flush=True)
    luz=cor.mean(2);bump=media(luz)-media(luz,4)
    ax=(np.roll(bump,1,1)-np.roll(bump,-1,1))*.44
    ay=(np.roll(bump,1,0)-np.roll(bump,-1,0))*.44
    norma=np.sqrt(1+ax*ax+ay*ay)
    salvar('T5_'+k+'_D',cor,True)
    salvar('T5_'+k+'_N',np.stack((ax/norma,ay/norma,1/norma),2)*.5+.5)
    salvar('T5_'+k+'_ORM',np.stack((.975+np.clip(bump,-.18,.024),.81-.12*luz-.24*mascara,mascara),2))
    assert np.isfinite(cor).all() and cara.sum()>200
    print('E5 UV',k,int(cara.sum()),int(pele.sum()),len(mesh.loop_triangles),flush=True)
for k in ['Pistolinha','Base','Terno','Verde','Vaqueiro','Guardiao']:uv_rebake(k)

import unreal as u
from pathlib import Path
root=Path(r'E:\UnrealProjetos\CalmonRoyale_Fontes\Etapa5')
pasta='/CalmonRoyale/Visual'
A=u.EditorAssetLibrary;E=u.MaterialEditingLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
def carregar(nome):
    if A.does_asset_exist(pasta+'/'+nome):return A.load_asset(pasta+'/'+nome)
def importar(p):
    if not carregar(p.stem):
        t=u.AssetImportTask()
        for k,v in dict(filename=str(p),destination_path=pasta,automated=True,replace_existing=False,save=False).items():t.set_editor_property(k,v)
        tools.import_asset_tasks([t])
    tex=carregar(p.stem);assert tex,p
    if p.stem.endswith('_N'):
        tex.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_NORMALMAP);tex.set_editor_property('srgb',False)
    elif p.stem.endswith('_ORM') or 'Marcas' in p.stem or p.stem.endswith('_Mask'):
        tex.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_MASKS);tex.set_editor_property('srgb',False)
    else:
        tex.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_DEFAULT);tex.set_editor_property('srgb',True)
    tex.set_editor_property('never_stream',False)
    assert A.save_loaded_asset(tex,False)
    return tex
def no(k,x,y,**kw):
    n=E.create_material_expression(m,getattr(u,'MaterialExpression'+k),x,y)
    if not n:raise Exception(k)
    for key,val in kw.items():n.set_editor_property(key,val)
    return n
def link(a,b,slot='',pin=''):
    if not E.connect_material_expressions(a,pin,b,slot):raise RuntimeError(str((a,b,slot,pin)))
    return b
def par(k,a,b,x,y):return link(b,link(a,no(k,x,y),'A'),'B')
def canal(a,c,x,y):return link(a,no('ComponentMask',x,y,r='r' in c,g='g' in c,b='b' in c,a=False))
def ganho(a,g,x,y):return link(a,no('Multiply',x,y,const_b=g),'A')
def soma(a,g,x,y):return link(a,no('Add',x,y,const_b=g),'A')
def terminar(a,p):
    if not E.connect_material_property(a,'',p):raise RuntimeError('pino '+str(p))
def salvar():
    E.recompile_material(m)
    if not A.save_loaded_asset(m,False):raise RuntimeError('Falha em material')
    u.log('CR_ARTE salvo '+m.get_name())
M=u.MaterialProperty


def tex(k,uv,x,y,parname=None):
    t=carregar(k) if k[0]!='/' else A.load_asset(k);assert t,k
    sampler='NORMAL' if k.endswith('_N') else 'MASKS' if k.endswith(('_ORM','_Mask')) or 'Marcas' in k else 'COLOR'
    a=no('TextureSampleParameter2D' if parname else 'TextureSample',x,y,texture=t,sampler_type=getattr(u.MaterialSamplerType,'SAMPLERTYPE_'+sampler),**({'parameter_name':parname} if parname else {}))
    if uv:link(uv,a,'UVs')
    return a
def mi(nome,pai,params={},floats={}):
    obj=carregar(nome) or tools.create_asset(nome,pasta,u.MaterialInstanceConstant,u.MaterialInstanceConstantFactoryNew())
    E.set_material_instance_parent(obj,pai)
    for k,t in params.items():E.set_material_instance_texture_parameter_value(obj,k,carregar(t))
    for k,val in floats.items():E.set_material_instance_scalar_parameter_value(obj,k,val)
    E.update_material_instance(obj);assert A.save_loaded_asset(obj,False)
def mix(a,b,v,x,y):return link(v,par('LinearInterpolate',a,b,x,y),'Alpha')
def saturate(a,x,y):return link(a,no('Saturate',x,y))
def scalar(k,v,x,y):return no('ScalarParameter',x,y,parameter_name=k,default_value=v)
def nova(nome):
    global m
    m=tools.create_asset(nome,pasta,u.Material,u.MaterialFactoryNew())
    m.set_editor_property('two_sided',True);m.set_editor_property('used_with_instanced_static_meshes',True)
    return m

pessoas=['Pistolinha','Base','Terno','Vaqueiro','Guardiao','Verde']
for k in pessoas:
    for s in ('D','N','ORM'):
        nome='T5_'+k+'_'+s
        if not carregar(nome):importar(root/'TexturasFonte'/(nome+'.png'))
for tipo in ['Pele','Roupa']:
    nome='M5_'+tipo
    if carregar(nome):continue
    nova(nome)
    m.set_editor_property('used_with_skeletal_mesh',True)
    if tipo=='Pele':m.set_editor_property('shading_model',u.MaterialShadingModel.MSM_SUBSURFACE)
    uv=no('TextureCoordinate',-2150,0)
    if tipo=='Roupa':uv=ganho(uv,7.,-1850,0)
    prefix='T5_'+('Base' if tipo=='Pele' else 'Tecido')+'_'
    d=tex(prefix+'D',uv,-1350,-415,'Cor')
    n=tex(prefix+'N',uv,-1350,155,'Relevo')
    o=tex(prefix+'ORM',uv,-1350,540,'ORM')
    if tipo=='Pele':
        skin=canal(o,'b',-820,570)
        terminar(ganho(par('Multiply',skin,d,-510,861),.21,-253,803),M.MP_SUBSURFACE_COLOR)
        terminar(soma(ganho(skin,-.105,-482,1003),1.,-170,990),M.MP_OPACITY)
        terminar(ganho(d,1.075,-780,-442),M.MP_BASE_COLOR)
        terminar(no('Constant',-210,-154,r=.34),M.MP_SPECULAR)
    else:
        tint=no('VectorParameter',-1210,-714,parameter_name='Tinta',default_value=u.LinearColor(1.,1.,1.,1.))
        terminar(par('Multiply',d,tint,-482,-432),M.MP_BASE_COLOR)
        terminar(scalar('Metal',0.,-240,1060),M.MP_METALLIC)
    terminar(n,M.MP_NORMAL)
    terminar(canal(o,'r',-480,350),M.MP_AMBIENT_OCCLUSION);terminar(canal(o,'g',-480,640),M.MP_ROUGHNESS)
    salvar()
for k in pessoas:
    i=A.load_asset('/CalmonRoyale/IA/'+k+'/MI_IA_'+k);assert i,k
    E.set_material_instance_parent(i,carregar('M5_Pele'))
    for n,s in [('Cor','D'),('Relevo','N'),('ORM','ORM')]:assert E.set_material_instance_texture_parameter_value(i,n,carregar('T5_'+k+'_'+s))
    E.update_material_instance(i);assert A.save_loaded_asset(i,False)
for k in ['Tecido','Couro','Metal']:
    b='T5_'+k+'_'
    mi('MI5_Roupa'+k,carregar('M5_Roupa'),{'Cor':b+'D','Relevo':b+'N','ORM':b+'ORM'},{'Metal':.89 if k=='Metal' else 0.})
u.log('E5 PASS seis personagens e materiais clássicos')

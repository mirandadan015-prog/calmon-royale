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

importar(root/'TexturasFonte/T5_Folha_Mask.png')
if not carregar('M5_Folhas'):
    nova('M5_Folhas')
    m.set_editor_property('blend_mode',u.BlendMode.BLEND_MASKED)
    a=tex('T5_Folha_Mask',None,-1650,-460)
    terminar(canal(a,'r',-910,-320),M.MP_OPACITY_MASK)
    color=par('Multiply',no('VertexColor',-1000,-650),canal(a,'g',-1020,-405),-630,-640)
    terminar(color,M.MP_BASE_COLOR);terminar(ganho(color,.065,-280,-510),M.MP_EMISSIVE_COLOR)
    terminar(no('Constant',-200,0,r=.79),M.MP_ROUGHNESS)
    wp=no('WorldPosition',-2400,230);t=no('Time',-1940,40)
    distancia=par('Distance',wp,no('CameraPositionWS',-2300,910),-1710,890)
    perto=saturate(soma(ganho(distancia,-.00029,-1480,890),1.58,-1240,860),-980,890)
    fase=par('Add',ganho(canal(wp,'r',-2090,480),.00135,-1760,460),ganho(t,.31,-1670,140),-1360,440)
    amp=par('Multiply',link(fase,no('Sine',-1010,420)),perto,-740,456)
    v=canal(no('TextureCoordinate',-1610,1240),'g',-1140,1280)
    vento=par('Multiply',amp,v,-460,531)
    dir=no('Constant3Vector',-670,932,constant=u.LinearColor(4.6,2.2,.93,1.))
    terminar(par('Multiply',vento,dir,-150,540),M.MP_WORLD_POSITION_OFFSET)
    salvar()
assert carregar('M5_Folhas')
u.log('E5 PASS folhas')

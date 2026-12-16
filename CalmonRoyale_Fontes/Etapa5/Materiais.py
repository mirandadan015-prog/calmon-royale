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

names=['Reboco','Telha','Madeira','Metal','Vidro','Asfalto','Paralelo','Terra','Cascalho','Pedra','Cimento','Grama','Tecido','Couro']
for p in sorted((root/'TexturasFonte').glob('T5_*.png')):
    if not carregar(p.stem):importar(p)
for key in names:
    for c in ('D','N','ORM'):assert carregar('T5_'+key+'_'+c),key
for tipo in ['PBR','Parede','Vale']:
    if carregar('M5_'+tipo):continue
    nova('M5_'+tipo)
    wp=no('WorldPosition',-2800,300)
    x=canal(wp,'r',-2510,-300);y=canal(wp,'g',-2510,-60);z=canal(wp,'b',-2510,295)
    if tipo=='Parede':
        uv=par('AppendVector',par('Add',x,y,-2320,-200),ganho(z,-1.,-2310,175),-2090,0)
    else:uv=canal(wp,'rg',-2120,0)
    uv=par('Multiply',uv,scalar('Escala',.0025,-2010,-245),-1760,0)
    vert=no('VertexColor',-970,-1080)
    cor=tex('T5_Reboco_D',uv,-1520,-590,'Cor')
    norm=tex('T5_Reboco_N',uv,-1520,0,'Relevo')
    orm=tex('T5_Reboco_ORM',uv,-1520,417,'ORM')
    if tipo=='Parede':
        solo=saturate(soma(ganho(z,-.012,-1450,-1020),1.,-1240,-970),-950,-875)
        desgaste=par('Multiply',solo,tex('/CalmonRoyale/Arte/T_Reboco_D',uv,-1370,-1410),-610,-1000)
        cor=par('Multiply',cor,soma(ganho(desgaste,-.45,-420,-930),1.,-180,-790),17,-505)
    if tipo=='Vale':
        altura=saturate(soma(ganho(z,.0003,-1930,1190),.07,-1650,1190),-1340,1190)
        ruido=canal(tex('/CalmonRoyale/Arte/T_Terra_D',ganho(uv,.08,-2220,1850),-1880,1650),'r',-1530,1650)
        cobertura=saturate(par('Add',altura,soma(ganho(ruido,3.3,-1200,1570),-.54,-960,1570),-725,1440),-515,1410)
        face=canal(no('VertexNormalWS',-1880,2340),'b',-1640,2340)
        face=link(face,no('Abs',-1440,2340))
        face=link(face,no('VertexInterpolator',-1220,2300))
        rocha=saturate(soma(ganho(face,-5.,-890,2100),4.74,-680,2100),-405,2060)
        for j,(k,w) in enumerate([('Grama',cobertura),('Pedra',rocha)]):
            off=450*j
            cor=mix(cor,tex('T5_'+k+'_D',uv,-730+off,-299),w,-370+off,-388)
            norm=mix(norm,tex('T5_'+k+'_N',uv,-730+off,178),w,-370+off,71)
            orm=mix(orm,tex('T5_'+k+'_ORM',uv,-730+off,678),w,-370+off,524)
        cor=mix(cor,tex('T5_Cascalho_D',uv,-120,-1030),ganho(ruido,.32,200,-985),460,-633)
        vert=soma(ganho(vert,.55,15,-1260),.73,300,-1210)
    terminar(par('Multiply',cor,vert,723,-389),M.MP_BASE_COLOR)
    terminar(norm,M.MP_NORMAL)
    for v,k,j in [('r',M.MP_AMBIENT_OCCLUSION,1),('g',M.MP_ROUGHNESS,2),('b',M.MP_METALLIC,3)]:terminar(canal(orm,v,755,215*j),k)
    salvar()
for k in names+['Vale']:
    master='Parede' if k in ['Reboco','Madeira','Metal','Vidro','Couro','Tecido'] else 'Vale' if k=='Vale' else 'PBR'
    b='T5_'+('Terra' if k=='Vale' else k)+'_'
    mi('MI5_'+k,carregar('M5_'+master),{'Cor':b+'D','Relevo':b+'N','ORM':b+'ORM'},{'Escala':1./(217 if k=='Telha' else 710 if k=='Vale' else 396)})
if not carregar('M5_Marca'):
    nova('M5_Marca')
    m.set_editor_property('blend_mode',u.BlendMode.BLEND_MASKED)
    uv=no('TextureCoordinate',-1560,-200)
    a=tex('T5_Marcas_D',uv,-930,-270)
    terminar(no('VertexColor',-350,-720),M.MP_BASE_COLOR)
    terminar(canal(a,'r',-350,220),M.MP_OPACITY_MASK)
    salvar()
u.log('E5 PASS materiais 43 mapas e 15 instancias')

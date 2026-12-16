from pathlib import Path
import json, unreal as u
A=u.EditorAssetLibrary;E=u.MaterialEditingLibrary;tools=u.AssetToolsHelpers.get_asset_tools()
pasta='/CalmonRoyale/IA'
def carregar(p):
    return A.load_asset(p) if A.does_asset_exist(p) else None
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
nome='M_CR_PersonagemIA';m=carregar(pasta+'/'+nome)
if not m:
    m=tools.create_asset(nome,pasta,u.Material,u.MaterialFactoryNew())
    m.set_editor_property('used_with_skeletal_mesh',True)
    t=carregar(pasta+'/Base/T_IA_Base');assert t
    tex=no('TextureSampleParameter2D',-1640,-120,parameter_name='Cor',texture=t,sampler_type=u.MaterialSamplerType.SAMPLERTYPE_COLOR)
    terminar(tex,M.MP_BASE_COLOR)
    terminar(no('ScalarParameter',-570,160,parameter_name='Rugosidade',default_value=.75),M.MP_ROUGHNESS)
    terminar(no('ScalarParameter',-555,255,parameter_name='Brilho',default_value=.4),M.MP_SPECULAR)
    r=canal(tex,'r',-1300,40);g=canal(tex,'g',-1300,190);b=canal(tex,'b',-1300,345)
    roxo=par('Subtract',par('Min',b,r,-1110,510),g,-910,510)
    roxo=link(ganho(roxo,6.,-720,520),no('Saturate',-528,520))
    brilho=no('ScalarParameter',-580,662,parameter_name='Neon',default_value=0.)
    terminar(par('Multiply',tex,par('Multiply',roxo,brilho,-310,582),-132,462),M.MP_EMISSIVE_COLOR)
    ouro=par('Subtract',par('Min',r,g,-1110,820),b,-898,810)
    ouro=link(ganho(ouro,4.,-724,804),no('Saturate',-541,810))
    metal=no('ScalarParameter',-576,958,parameter_name='Dourado',default_value=0.)
    terminar(par('Multiply',ouro,metal,-310,820),M.MP_METALLIC)
    salvar()
root=Path(r'E:\UnrealProjetos\CalmonRoyale_Fontes\Personagens\Etapa3')
for f in sorted(root.glob('*/rig.json')):
    d=json.loads(f.read_text(encoding='utf8'));id=d['id'];dir=pasta+'/'+id
    txt=carregar(dir+'/T_IA_'+id)
    assert txt,id
    ni='MI_IA_'+id
    inst=carregar(dir+'/'+ni) or tools.create_asset(ni,dir,u.MaterialInstanceConstant,u.MaterialInstanceConstantFactoryNew())
    E.set_material_instance_parent(inst,m)
    assert E.set_material_instance_texture_parameter_value(inst,'Cor',txt)
    if id=='Noturno':E.set_material_instance_scalar_parameter_value(inst,'Neon',2.1)
    if id=='Elite':E.set_material_instance_scalar_parameter_value(inst,'Dourado',.82)
    E.update_material_instance(inst)
    assert A.save_loaded_asset(inst,False)
    u.log('E3_03 PBR '+id)
u.log('E3_03 PASS superficies')

import unreal as u
from pathlib import Path
raiz=Path(r'E:\UnrealProjetos\CalmonRoyale_Fontes')
pasta='/CalmonRoyale/Pontos'
A=u.EditorAssetLibrary;E=u.MaterialEditingLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
def carregar(nome):
    if A.does_asset_exist(pasta+'/'+nome):return A.load_asset(pasta+'/'+nome)
def textura(p):
    if not carregar(p.stem):
        t=u.AssetImportTask()
        for k,v in dict(filename=str(p),destination_path=pasta,automated=True,replace_existing=False,save=False).items():t.set_editor_property(k,v)
        tools.import_asset_tasks([t])
    tex=carregar(p.stem)
    assert tex,p
    tex.set_editor_property('srgb',True)
    if p.suffix=='.png':
        tex.set_editor_property('lod_group',u.TextureGroup.TEXTUREGROUP_UI)
        tex.set_editor_property('never_stream',True)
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

for i,p in enumerate(sorted((raiz/'Locais_Fotos').glob('*.jpg'))):
    if i==4:continue
    t=textura(p)
    if not carregar('M_Frente'+str(i)):
        m=tools.create_asset('M_Frente'+str(i),pasta,u.Material,u.MaterialFactoryNew())
        m.set_editor_property('two_sided',True)
        m.set_editor_property('used_with_instanced_static_meshes',True)
        foto=no('TextureSample',-900,-230,texture=t)
        terminar(ganho(foto,.91,-330,-260),M.MP_BASE_COLOR)
        terminar(ganho(foto,.09,-325,-35),M.MP_EMISSIVE_COLOR)
        terminar(no('Constant',-250,110,r=.77),M.MP_ROUGHNESS)
        salvar()
for nome,escala in [('Tinta',320),('Bioma',1760)]:
    if carregar('M_'+nome):continue
    m=tools.create_asset('M_'+nome,pasta,u.Material,u.MaterialFactoryNew())
    m.set_editor_property('two_sided',True)
    m.set_editor_property('used_with_instanced_static_meshes',True)
    cor=no('VertexColor',-850,-830)
    wp=no('WorldPosition',-2350,-120)
    x=canal(wp,'r',-1980,-490);y=canal(wp,'g',-1980,-140);z=ganho(canal(wp,'b',-1980,150),-1,-1770,150)
    uv=par('AppendVector',par('Add',x,ganho(y,.38,-1770,-160),-1570,-320),par('Add',z,y,-1520,230),-1300,0)
    t=A.load_asset('/CalmonRoyale/Arte/T_'+('Reboco' if nome=='Tinta' else 'Terra')+'_D')
    def amostra(f,y):
        return link(ganho(uv,1./f,-1040,y),no('TextureSample',-820,y,texture=t),'UVs')
    txt=amostra(escala,-300)
    if nome=='Bioma':
        txt=par('Multiply',soma(ganho(txt,1.75,-536,-230),.53,-320,-230),soma(ganho(amostra(280.,170),1.34,-536,170),.61,-320,170),-100,-110)
    else:txt=soma(ganho(txt,.51,-506,-265),.72,-310,-240)
    terminar(par('Multiply',cor,txt,160,-510),M.MP_BASE_COLOR)
    terminar(no('Constant',190,0,r=.83),M.MP_ROUGHNESS)
    salvar()
for p in (raiz/'Etapa4').glob('T_Carta*.png'):textura(p)
u.log('E4_Fotos PASS')

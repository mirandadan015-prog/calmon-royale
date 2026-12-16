import unreal as u
from pathlib import Path
pasta='/CalmonRoyale/Arte'
raiz=Path(r'E:\UnrealProjetos\CalmonRoyale_Fontes\Realismo\Texturas')
A=u.EditorAssetLibrary;E=u.MaterialEditingLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
def carregar(nome):
    if A.does_asset_exist(pasta+'/'+nome):return A.load_asset(pasta+'/'+nome)
tarefas=[]
for p in sorted(raiz.glob('T_*.jpg')):
    if carregar(p.stem):continue
    tarefa=u.AssetImportTask()
    for k,v in dict(filename=str(p),destination_path=pasta,automated=True,replace_existing=False,save=False).items():tarefa.set_editor_property(k,v)
    tarefas.append(tarefa)
if tarefas: tools.import_asset_tasks(tarefas)
for p in sorted(raiz.glob('T_*.jpg')):
    t=carregar(p.stem)
    assert t,p.stem
    if p.stem.endswith('_N'):
        t.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_NORMALMAP)
        t.set_editor_property('srgb',False)
    elif p.stem.endswith('_R'):
        t.set_editor_property('compression_settings',u.TextureCompressionSettings.TC_MASKS)
        t.set_editor_property('srgb',False)
    A.save_loaded_asset(t,False)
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
for nome in ['Reboco','Cimento','Telha','Asfalto','Pedra','Terra','Cascalho','Folha','Madeira','Metal']:
    path='M_CR_'+nome
    if carregar(path):continue
    m=tools.create_asset(path,pasta,u.Material,u.MaterialFactoryNew())
    cor=no('VectorParameter',-900,-770,parameter_name='Tinta',default_value=u.LinearColor(1.,1.,1.,1.))
    if nome in ['Folha','Madeira','Metal']:
        terminar(cor,M.MP_BASE_COLOR)
        terminar(no('Constant',-250,110,r=.36 if nome=='Metal' else .78),M.MP_ROUGHNESS)
        if nome=='Metal':terminar(no('Constant',-250,230,r=.62),M.MP_METALLIC)
        if nome=='Folha':
            m.set_editor_property('two_sided',True)
            pos=no('WorldPosition',-1720,0)
            tempo=no('Time',-1470,-190)
            fase=ganho(canal(pos,'r',-1430,100),.0017,-1230,100)
            fase=par('Add',ganho(tempo,.26,-1200,-190),fase,-990,-50)
            vento=link(fase,no('Sine',-790,-50))
            dir=no('Constant3Vector',-780,140,constant=u.LinearColor(1.35,.86,.18,1.))
            terminar(par('Multiply',vento,dir,-450,110),M.MP_WORLD_POSITION_OFFSET)
        salvar();continue
    wp=no('WorldPosition',-2750,150)
    if nome=='Reboco':
        x=canal(wp,'r',-2530,-120);y=canal(wp,'g',-2530,30);z=ganho(canal(wp,'b',-2530,235),-1,-2280,235)
        uv=par('AppendVector',par('Add',x,y,-2270,-90),z,-2040,-40)
    else:uv=canal(wp,'rg',-2160,40)
    tamanho={'Telha':210.,'Reboco':260.,'Pedra':270.,'Cimento':230.,'Terra':375.,'Asfalto':345.,'Cascalho':220.}[nome]
    uv=ganho(uv,1./tamanho,-1810,20)
    def tex(s,k,y):
        t=carregar('T_'+nome+'_'+s)
        assert t
        return link(uv,no('TextureSample',-1510,y,texture=t,sampler_type=getattr(u.MaterialSamplerType,'SAMPLERTYPE_'+k)),'UVs')
    d=tex('D','COLOR',-350);n=tex('N','NORMAL',170);rough=tex('R','MASKS',520)
    final=par('Multiply',cor,d,-850,-300)
    if nome=='Reboco':
        v=no('PerInstanceCustomData',-1630,-970,data_index=0,const_default_value=1.)
        v=link(v,no('VertexInterpolator',-1350,-970))
        final=par('Multiply',final,v,-615,-610)
        uvbase=no('TextureCoordinate',-1390,-1300)
        borda=canal(uvbase,'g',-1170,-1300)
        peso=link(soma(ganho(borda,4.,-965,-1300),-3.,-737,-1300),no('Saturate',-490,-1290))
        seco=par('Multiply',final,no('Constant3Vector',-390,-960,constant=u.LinearColor(.56,.47,.36,1.)),-145,-870)
        mix=par('LinearInterpolate',final,seco,105,-530);link(peso,mix,'Alpha');final=mix
    terminar(final,M.MP_BASE_COLOR);terminar(n,M.MP_NORMAL);terminar(canal(rough,'r',-470,540),M.MP_ROUGHNESS)
    salvar()
u.log('CR_ARTE PASS 10 materiais 21 texturas')

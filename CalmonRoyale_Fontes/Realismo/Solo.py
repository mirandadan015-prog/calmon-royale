import unreal as u
import sys
from pathlib import Path
sys.path.insert(0,r'E:\CalmonCidade\CalmonCidade')
from cidade import chao
g=Path(r'E:\UnrealProjetos\CalmonRoyale_Fontes\Realismo')
pasta='/CalmonRoyale/Cidade/V2'
assets=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
def obter(nome):
    caminho=pasta+'/'+nome
    if assets.does_asset_exist(caminho):return assets.load_asset(caminho)
t=obter('T_CC_Bioma_V2')
if not t:
    tarefa=u.AssetImportTask()
    for k,v in dict(filename=str(g/'V2/T_CC_Bioma_V2.png'),destination_path=pasta,automated=True,replace_existing=False,save=True).items():tarefa.set_editor_property(k,v)
    tools.import_asset_tasks([tarefa]);t=obter('T_CC_Bioma_V2')
if not t:raise RuntimeError('Falha ao importar o WorldCover')
mat=obter('M_Sertao_V2')
if not mat:
    mat=tools.create_asset('M_Sertao_V2',pasta,u.Material,u.MaterialFactoryNew())
    chao._grafo(u,mat,t)
    u.MaterialEditingLibrary.recompile_material(mat)
    if not assets.save_loaded_asset(mat,False):raise RuntimeError('Falha ao salvar o material')
atores=u.get_editor_subsystem(u.EditorActorSubsystem).get_all_level_actors()
ls=[a for a in atores if isinstance(a,u.Landscape)]
if len(ls)!=1:raise RuntimeError('Landscape principal não encontrado')
alvo=ls[0]
if 'L_MiguelCalmon' not in alvo.get_path_name():raise RuntimeError('Outro mapa carregado')
anterior=alvo.get_editor_property('landscape_material')
u.log('CR_BIOMA anterior '+anterior.get_path_name())
if anterior!=mat:
    alvo.modify()
    alvo.set_editor_property('landscape_material',mat)
    if alvo.get_editor_property('landscape_material')!=mat:raise RuntimeError('Atribuição falhou')
    pkgs=[alvo.get_package()]
    if not u.EditorLoadingAndSavingUtils.save_packages(pkgs,False):raise RuntimeError('Falha ao salvar o Landscape')
u.log('CR_BIOMA PASS '+mat.get_path_name())

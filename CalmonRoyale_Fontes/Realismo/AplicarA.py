from pathlib import Path
import shutil
base=Path(r'E:\UnrealProjetos')
backup=Path(r'E:\CalmonRoyale_Backups\Realismo_20261215_A')
g=base/'CalmonRoyale_Fontes/Realismo'
r=base/'Plugins/GameFeatures/CalmonRoyale/Source/CalmonRoyaleRuntime'
def le(f): return f.read_text(encoding='utf-8-sig')
def ler(f): return le(backup/f.relative_to(base))
def gravar(f,txt):
    if f.exists() and le(f)!=txt:
        dest=backup/'AntesPerfil'/f.relative_to(base)
        if not dest.exists():
            dest.parent.mkdir(parents=True,exist_ok=True)
            shutil.copy2(f,dest)
        elif le(dest)!=le(f): raise Exception('Arquivo já modificado '+str(f))
    f.write_text(txt,encoding='utf-8',newline='\n')
def trocar(t,a,b):
    assert t.count(a)==1,a
    return t.replace(a,b)
def recorte(t,a,b,miolo):
    i=t.index(a);j=t.index(b,i)
    return t[:i]+miolo+t[j:]
priv=r/'Private'
saidas={}
f=r/'Public/CRVoo.h'
t=trocar(ler(f),'    ACRAviao();','''    ACRAviao();
    virtual void BeginPlay() override;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Casco;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> HeliceA;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> HeliceB;
    UPROPERTY() TObjectPtr<class UAudioComponent> Motor;''')
saidas[f]=trocar(t,'TObjectPtr<UProceduralMeshComponent> Cobertura','TObjectPtr<UStaticMeshComponent> Cobertura')
f=priv/'CRAviao.cpp'
t=trocar(ler(f),'#include "UObject/ConstructorHelpers.h"','''#include "CRModelo.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWaveProcedural.h"
#include "GameFramework/PlayerController.h"''')
t=recorte(t,'    static ConstructorHelpers::','void ACRAviao::GetLifetimeReplicatedProps',le(g/'casco.inc')+'\n')
t=trocar(t,'    Super::Tick(Delta);','    Super::Tick(Delta);\n'+le(g/'helice.inc'))
t=trocar(t,'    Partida=GetWorld()', '''#if WITH_EDITOR
    if(FParse::Param(FCommandLine::Get(),TEXT("CRRotaTeste")))Rota(0,0,Config.AlturaAviao*100,Inicio,Fim);
#endif
    Partida=GetWorld()''')
saidas[f]=t
f=priv/'CRVoo.cpp'
t=trocar(ler(f),'#include "ProceduralMeshComponent.h"','#include "CRModelo.h"')
t=recorte(t,'        Cobertura=NewObject<','\n    }\n}\n\nvoid UCRVooComponent::AtualizarLocal',le(g/'velame.inc'))
t=t.replace('bBordo?-18:-23,Rumo,0','bBordo?-18:(Estado==ECRVoo::Aberto?-13:-23),bBordo?Rumo+24:Rumo,0')
t=t.replace('P->GetActorLocation()+FVector(0,0,85)','P->GetActorLocation()+FVector(0,0,Estado==ECRVoo::Aberto?180:85)').replace('bBordo?3800.:670.','bBordo?2560.:(Estado==ECRVoo::Aberto?860.:670.)')
t=trocar(t,'#include "CRModelo.h"','#include "CRModelo.h"\n#include "Components/WorldPartitionStreamingSourceComponent.h"')
t=trocar(t,'    Estado=ECRVoo::Livre;','''    // Um controlador de IA não é fonte de streaming. Solicita somente a vizinhança do pouso.
    if(Cast<AAIController>(P->GetController()) && !P->FindComponentByClass<UWorldPartitionStreamingSourceComponent>())
    {
        auto* Fonte=NewObject<UWorldPartitionStreamingSourceComponent>(P);
        FStreamingSourceShape Forma;
        Forma.bUseGridLoadingRange=false;
        Forma.Radius=9800;
        Fonte->Shapes.Add(Forma);
        Fonte->Priority=EStreamingSourcePriority::Low;
        Fonte->EnableStreamingSource();
        Fonte->RegisterComponent();
    }
    Estado=ECRVoo::Livre;''')
saidas[f]=t
f=priv/'CRFluxoPartidaComponent.cpp'
t=trocar(ler(f),'namespace CRPartida',le(g/'perfil.inc')+'\nnamespace CRPartida')
t=trocar(t,'    Super::BeginPlay();','''    Super::BeginPlay();
    CRQualidade::Aplicar(GetWorld());
    for(auto* Nivel:GetWorld()->GetLevels())CRQualidade::Detalhes(Nivel,GetWorld());
    FWorldDelegates::LevelAddedToWorld.AddWeakLambda(this,[this](ULevel* L,UWorld* W){if(W==GetWorld())CRQualidade::Detalhes(L,W);});''')
t=trocar(t,'    PreCarga.Reset();','    FWorldDelegates::LevelAddedToWorld.RemoveAll(this);\n    PreCarga.Reset();')
saidas[f]=t
saidas[priv/'CRModelo.h']=le(g/'CRModelo.h')
saidas[priv/'CRMalha.cpp']=le(g/'CRMalha.cpp')
f=priv/'CRRealismo.cpp'
t=trocar(le(f),'bool Grade(UWorld* W)','bool Importar(const FString&,const FString&,bool);\nbool Grade(UWorld* W)')
t=trocar(t,'return Fim(Grade(M),TEXT("HLOD"));','return Fim(Importar(TEXT("Feira.json"),TEXT("Voo"),false) && Grade(M),TEXT("HLOD e modelos"));')
saidas[f]=trocar(t,'            Texturas();','''            if(Parte==TEXT("Pacote"))return Fim(Importar(TEXT("Feira.json"),TEXT("Voo"),false),TEXT("Modelos"));
            Texturas();''')
f=base/'Config/DefaultGameUserSettings.ini'
assert not f.exists()
saidas[f]='[ScalabilityGroups]\nsg.ResolutionQuality=60\n'+''.join('sg.'+n+'Quality=1\n' for n in 'ViewDistance AntiAliasing Shadow GlobalIllumination Reflection PostProcess Texture Effects Foliage Shading Landscape'.split())
f=base/'Config/DefaultDeviceProfiles.ini'
saidas[f]=ler(f)+'''\n[Windows DeviceProfile]
+CVars=r.Streaming.LimitPoolSizeToVRAM=1
+CVars=r.Streaming.PoolSize=576

[WindowsEditor DeviceProfile]
+CVars=r.Streaming.LimitPoolSizeToVRAM=1
+CVars=r.Streaming.PoolSize=576\n'''
for k,v in saidas.items():
    if k.is_relative_to(r) and (backup/k.relative_to(base)).exists():assert ler(k)==le(k)
    print(k.name,len(v))
import sys
if '--aplicar' in sys.argv:
    for k,v in saidas.items():gravar(k,v)

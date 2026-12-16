#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/Level.h"
#include "Scalability.h"
namespace CRQualidade
{
static void Aplicar(UWorld* Mundo)
{
    if(!Mundo || Mundo->GetNetMode()==NM_DedicatedServer)return;
    const bool Alto=FParse::Param(FCommandLine::Get(),TEXT("CRAlto"));
    auto Q=Scalability::GetQualityLevels();
    Q.SetFromSingleQualityLevel(Alto?2:1);
    Q.ResolutionQuality=Alto?83.f:60.f;
    Scalability::SetQualityLevels(Q,true);
    auto Valor=[](const TCHAR* Chave,int32 Nivel)
    {
        if(auto* C=IConsoleManager::Get().FindConsoleVariable(Chave))C->Set(Nivel,ECVF_SetByGameOverride);
    };
    Valor(TEXT("r.Streaming.PoolSize"),Alto?1000:576);
    Valor(TEXT("r.Streaming.LimitPoolSizeToVRAM"),1);
    Valor(TEXT("r.ScreenPercentage"),Alto?83:60);
    Valor(TEXT("r.Shadow.Virtual.Enable"),0);
    Valor(TEXT("r.Shadow.CSM.MaxCascades"),Alto?3:2);
    Valor(TEXT("r.Shadow.MaxCSMResolution"),Alto?2048:1024);
    Valor(TEXT("r.Lumen.HardwareRayTracing"),0);
    Valor(TEXT("r.Lumen.DiffuseIndirect.Allow"),Alto?1:0);
    Valor(TEXT("r.Lumen.Reflections.Allow"),0);
    Valor(TEXT("r.SSR.Quality"),Alto?2:0);
    Valor(TEXT("r.VolumetricFog"),Alto?1:0);
    Valor(TEXT("r.TSR.History.ScreenPercentage"),100);
    Valor(TEXT("r.AntiAliasingMethod"),4);
    Valor(TEXT("r.Streaming.MaxTempMemoryAllowed"),48);
    UE_LOG(LogTemp,Display,TEXT("CR_GRAFICOS nivel=%d pool=%d"),Scalability::GetQualityLevels().TextureQuality,IConsoleManager::Get().FindConsoleVariable(TEXT("r.Streaming.PoolSize"))->GetInt());
}
static void Detalhes(ULevel* Nivel, UWorld* Mundo)
{
    if(!Nivel||!Mundo||!Mundo->IsGameWorld())return;
    for(AActor* A:Nivel->Actors)
    {
        if(!IsValid(A)||!A->ActorHasTag(TEXT("CC_E50"))||!A->ActorHasTag(TEXT("CalmonCidade")))continue;
        TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Grupos(A);
        for(auto* C:Grupos)
        {
            int32 Inicio,Fim;
            C->GetCullDistances(Inicio,Fim);
            const int32 Maximo=Fim>0?FMath::Min(Fim,15500):15500;
            if(Fim!=Maximo)C->SetCullDistances(Maximo*4/5,Maximo);
        }
    }
}
}

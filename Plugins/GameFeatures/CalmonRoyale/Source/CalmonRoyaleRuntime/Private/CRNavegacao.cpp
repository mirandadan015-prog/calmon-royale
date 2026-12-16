#if WITH_EDITOR
#include "CRZona.h"
#include "Editor.h"
#include "NavigationSystem.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "NavMesh/RecastNavMesh.h"
#include "ActorFactories/ActorFactory.h"
#include "Builders/CubeBuilder.h"
#include "WorldPartition/WorldPartition.h"
#include "WorldPartition/WorldPartitionHelpers.h"
#include "WorldPartition/WorldPartitionHandle.h"
#include "EngineUtils.h"
#include "UObject/SavePackage.h"
#include "UObject/UnrealType.h"
#include "Misc/PackageName.h"

namespace CRTeste
{
static bool SalvarNavegacao(AActor* Novo)
{
    if (!Novo || !Novo->ActorHasTag(TEXT("CR_Navegacao")) || Novo->ActorHasTag(TEXT("CalmonCidade"))) return false;
    if (!Novo->IsPackageExternal()) Novo->SetPackageExternal(true);
    auto* Pacote=Novo->GetExternalPackage();
    if (!Pacote || !Pacote->GetName().StartsWith(TEXT("/CalmonRoyale/__ExternalActors__/Maps/L_MiguelCalmon/"))) return false;
    const FString Arquivo=FPackageName::LongPackageNameToFilename(Pacote->GetName(),FPackageName::GetAssetPackageExtension());
    FSavePackageArgs Args;
    Args.TopLevelFlags=RF_Standalone;
    Args.SaveFlags=SAVE_NoError;
    bool Ok=UPackage::SavePackage(Pacote,nullptr,*Arquivo,Args);
    UE_LOG(LogTemp,Display,TEXT("CR_NAV salvo=%d classe=%s arquivo=%s"),Ok,*Novo->GetClass()->GetName(),*Arquivo);
    return Ok;
}

// Volume e dados externos próprios. Não salvar mundo, paisagem ou grupos de instâncias.
int Navegacao()
{
    static TWeakObjectPtr<ANavMeshBoundsVolume> Volume;
    static double Esperar=0;
    UWorld* W=GEditor->GetEditorWorldContext().World();
    if (!W || !W->GetMapName().Contains(TEXT("L_MiguelCalmon")) || !W->GetWorldPartition()) return -1;
    auto* N=FNavigationSystem::GetCurrent<UNavigationSystemV1>(W);
    if (!N) return -1;
    if (!Volume.IsValid())
    {
        for (TActorIterator<ANavMeshBoundsVolume> It(W);It;++It)
        {
            if (!It->ActorHasTag(TEXT("CR_Navegacao"))) return 1;
            Volume=*It;
            break;
        }
        for (TActorIterator<ARecastNavMesh> It(W);It;++It)
        {
            if (Volume.IsValid() && It->GetNumActiveTiles()>0 && It->GetRuntimeGenerationMode()==ERuntimeGenerationType::DynamicModifiersOnly)
            {
                UE_LOG(LogTemp,Display,TEXT("CR_NAV existente tiles=%d"),It->GetNumActiveTiles());
                return 1;
            }
        }
        if (!Volume.IsValid())
        {
            FActorSpawnParameters Params;
            Params.bCreateActorPackage=true;
            Params.ObjectFlags=RF_Transactional;
            auto* V=W->SpawnActor<ANavMeshBoundsVolume>(ANavMeshBoundsVolume::StaticClass(),FVector::ZeroVector,FRotator::ZeroRotator,Params);
            if (!V) return -1;
            Volume=V;
            V->SetActorLabel(TEXT("CR - Limites de navegacao"));
            V->Tags.AddUnique(TEXT("CR_Navegacao"));
            auto* Caixa=NewObject<UCubeBuilder>(V);
            Caixa->X=202000;
            Caixa->Y=202000;
            Caixa->Z=24000;
            UActorFactory::CreateBrushForVolumeActor(V,Caixa);
            V->PostEditChange();
            N->OnNavigationBoundsUpdated(V);
            UE_LOG(LogTemp,Display,TEXT("CR_NAV volume criado dimensoes=%s"),*V->GetComponentsBoundingBox(true).GetSize().ToCompactString());
        }
        Esperar=FPlatformTime::Seconds()+2;
        return 0;
    }
    if (FPlatformTime::Seconds()<Esperar) return 0;
    auto* Recast=Cast<ARecastNavMesh>(N->GetDefaultNavDataInstance(FNavigationSystem::Create));
    if (!Recast || Recast->ActorHasTag(TEXT("CalmonCidade"))) return -1;
    if (Recast->IsPackageExternal() && FPackageName::DoesPackageExist(Recast->GetPackage()->GetName()) && !Recast->ActorHasTag(TEXT("CR_Navegacao"))) return -1;
    Recast->Tags.AddUnique(TEXT("CR_Navegacao"));
    auto* Modo=FindFProperty<FProperty>(Recast->GetClass(),TEXT("RuntimeGeneration"));
    auto* Lado=FindFProperty<FFloatProperty>(Recast->GetClass(),TEXT("TileSizeUU"));
    if (!Modo || !Lado) return -1;
    Lado->SetPropertyValue_InContainer(Recast,3072.f);
    Modo->ImportText_Direct(TEXT("DynamicModifiersOnly"),Modo->ContainerPtrToValuePtr<void>(Recast),Recast,PPF_None);
    if (Recast->GetRuntimeGenerationMode()!=ERuntimeGenerationType::DynamicModifiersOnly) return -1;
    Recast->SetMaxSimultaneousTileGenerationJobsCount(2);
    static TArray<FWorldPartitionReference> Referencias;
    if (Referencias.IsEmpty())
    {
    FWorldPartitionHelpers::ForEachActorDescInstance<>(W->GetWorldPartition(),[&](const FWorldPartitionActorDescInstance* D)
    {
        if (D->GetTags().Contains(TEXT("CalmonCidade")) || D->GetNativeClass().ToString().Contains(TEXT("Landscape")))
            Referencias.Emplace(D->GetContainerInstance(),D->GetGuid());
        return true;
    });
        UE_LOG(LogTemp,Display,TEXT("CR_NAV leitura de %d referencias, aguardando carregamento"),Referencias.Num());
        Esperar=FPlatformTime::Seconds()+4;
        return 0;
    }
    if (N->IsNavigationBuildingLocked(ENavigationBuildLock::AsyncLoadLock))
    {
        if (FPlatformTime::Seconds()-Esperar<240) return 0;
        Referencias.Reset();
        return -1;
    }
    N->ProcessPendingOctreeUpdates();
    UE_LOG(LogTemp,Display,TEXT("CR_NAV iniciando build"));
    N->Build();
    UE_LOG(LogTemp,Display,TEXT("CR_NAV tiles=%d modo=%d"),Recast->GetNumActiveTiles(),int(Recast->GetRuntimeGenerationMode()));
    bool bOk=Recast->GetNumActiveTiles()>0 && SalvarNavegacao(Volume.Get()) && SalvarNavegacao(Recast);
    Referencias.Reset();
    return bOk?1:-1;
}
}
#endif

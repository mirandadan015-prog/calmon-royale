#include "CRZona.h"
#include "CRPontos.h"
#include "WorldPartition/WorldPartition.h"
#include "WorldPartition/DataLayer/DataLayerAsset.h"
#include "WorldPartition/DataLayer/DataLayerInstance.h"
#include "WorldPartition/DataLayer/DataLayerManager.h"
#include "WorldPartition/DataLayer/WorldDataLayers.h"
#include "WorldPartition/WorldPartitionHelpers.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
namespace CRCidade
{
UCRTerritorio* Territorio(UWorld* W)
{
    if(UCRPontos::Ativo(W))if(auto* M=UCRPontos::Dados())return M->Territorio(W);
    if(auto* WP=W->GetWorldPartition())
    {
        auto* L=LoadObject<UDataLayerAsset>(nullptr,TEXT("/CalmonRoyale/Cidade/V2/Cidade_V2.Cidade_V2"),nullptr,LOAD_NoWarn);
        if(auto* Ger=WP->GetDataLayerManager())
        {
            auto* I=L?Ger->GetDataLayerInstance(L):nullptr;
            if(I && Ger->GetDataLayerInstanceEffectiveRuntimeState(I)==EDataLayerRuntimeState::Activated)
                if(auto* T=LoadObject<UCRTerritorio>(nullptr,TEXT("/CalmonRoyale/Experiences/DA_CRTerritorioV2.DA_CRTerritorioV2")))
                {
                    UE_LOG(LogTemp,Display,TEXT("CR_CIDADE V2 casas=%d pisos=%d"),T->Casas.Num(),T->Pisos.Num());
                    return T;
                }
        }
    }
    return LoadObject<UCRTerritorio>(nullptr,TEXT("/CalmonRoyale/Experiences/DA_CRTerritorio.DA_CRTerritorio"));
}
}
#if WITH_EDITOR
#include "Editor.h"
#include "FileHelpers.h"
#include "DataLayer/DataLayerEditorSubsystem.h"
#include "WorldPartition/WorldPartitionHandle.h"
#include "WorldPartition/HLOD/HLODLayer.h"
#include "Misc/FileHelper.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "WaterBodyLakeActor.h"
#include "WaterBodyRiverActor.h"
#include "WaterBodyComponent.h"
#include "WaterSplineMetadata.h"
#include "WaterSplineComponent.h"
#include "UObject/SavePackage.h"
namespace CRCidade
{
static const FString Dir=TEXT("CalmonRoyale_Fontes/Realismo/V2");
static bool Salvar(UObject* Obj)
{
    UPackage* Pkg=Obj->GetPackage();
    FSavePackageArgs Args;Args.TopLevelFlags=RF_Public|RF_Standalone;
    auto Arq=FPackageName::LongPackageNameToFilename(Pkg->GetName(),FPackageName::GetAssetPackageExtension());
    Obj->MarkPackageDirty();
    return UPackage::SavePackage(Pkg,Obj,*Arq,Args);
}
static UDataLayerInstance* Camada(const FString& Nome)
{
    UDataLayerEditorSubsystem* D=UDataLayerEditorSubsystem::Get();
    const FString Caminho=TEXT("/CalmonRoyale/Cidade/V2/")+Nome;
    UPackage* Pkg=CreatePackage(*Caminho);Pkg->FullyLoad();
    auto* L=FindObject<UDataLayerAsset>(Pkg,*Nome);
    if(!L)
    {
        L=NewObject<UDataLayerAsset>(Pkg,*Nome,RF_Public|RF_Standalone|RF_Transactional);
        L->SetType(EDataLayerType::Runtime);
        FAssetRegistryModule::AssetCreated(L);
        if(!Salvar(L))return nullptr;
    }
    if(auto* I=D->GetDataLayerInstance(L))return I;
    FDataLayerCreationParameters Args;Args.DataLayerAsset=L;Args.bIsPrivate=false;
    return D->CreateDataLayerInstance(Args);
}
static bool Catalogo()
{
    FString S;TArray<TSharedPtr<FJsonValue>> Lista;
    if(!FFileHelper::LoadFileToString(S,*(FPaths::ProjectDir()/Dir/TEXT("casas.json"))) ||
       !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(S),Lista))return false;
    auto* Base=LoadObject<UCRTerritorio>(nullptr,TEXT("/CalmonRoyale/Experiences/DA_CRTerritorio.DA_CRTerritorio"));
    if(!Base)return false;
    UPackage* Pacote=CreatePackage(TEXT("/CalmonRoyale/Experiences/DA_CRTerritorioV2"));Pacote->FullyLoad();
    auto* T=FindObject<UCRTerritorio>(Pacote,TEXT("DA_CRTerritorioV2"));
    if(!T)
    {
        T=DuplicateObject<UCRTerritorio>(Base,Pacote,TEXT("DA_CRTerritorioV2"));
        T->SetFlags(RF_Public|RF_Standalone);
        FAssetRegistryModule::AssetCreated(T);
    }
    T->Casas.Reset();T->Pisos.Reset();T->PisosVerificados.Reset();
    for(auto& Item:Lista)
    {
        const auto& A=Item->AsArray();
        FVector P(A[1]->AsNumber()*100,A[2]->AsNumber()*100,A[3]->AsNumber()*100+3);
        T->Casas.Add(FVector2D(P));
        if(A[9]->AsNumber()>0)
        {
            T->Pisos.Add(P);
            for(double X:{0.,90.,-90.}) T->PisosVerificados.Add(P+FVector(X,0,0));
        }
    }
    return T->Casas.Num()==5932 && T->Pisos.Num()==1244 && Salvar(T);
}
struct FLote
{
    FIntPoint Celula;
    FString Cor;
    bool Col;
    int Dist;
    TArray<FTransform> T;
};
static AActor* Celula(UWorld* W,FIntPoint Key, UDataLayerInstance* L,const FString& Nome)
{
    auto* A=W->SpawnActor<AActor>();
    if(!A)return nullptr;
    auto* R=NewObject<USceneComponent>(A,TEXT("Raiz"),RF_Transactional);
    A->AddInstanceComponent(R);A->SetRootComponent(R);
    R->SetWorldLocation(FVector((Key.X+.5)*25200,(Key.Y+.5)*25200,0));
    R->SetMobility(EComponentMobility::Static);R->RegisterComponent();
    A->SetActorLabel(FString::Printf(TEXT("CC V2 %s %d %d"),*Nome,Key.X,Key.Y));
    A->SetIsSpatiallyLoaded(true);
    A->Tags.Add(TEXT("CalmonV2"));A->Tags.Add(FName(*Nome));
    auto* H=LoadObject<UHLODLayer>(nullptr,TEXT("/CalmonRoyale/Cidade/V1/Lotes/HLOD_CC_Instancias.HLOD_CC_Instancias"));
    if(H)A->SetHLODLayer(H);
    return A->AddDataLayer(L)?A:nullptr;
}
static UHierarchicalInstancedStaticMeshComponent* Grupo(AActor* A,UStaticMesh* M,UMaterialInterface* Mat,int Dist,bool Col,TArray<FTransform>& T)
{
    auto* C=NewObject<UHierarchicalInstancedStaticMeshComponent>(A,NAME_None,RF_Transactional);
    A->AddInstanceComponent(C);C->SetupAttachment(A->GetRootComponent());
    C->SetStaticMesh(M);
    if(Mat)C->SetMaterial(0,Mat);
    C->SetCollisionProfileName(Col?TEXT("BlockAll"):TEXT("NoCollision"));
    C->SetCanEverAffectNavigation(Col);
    C->SetCastShadow(Col);
    C->SetCullDistances(Dist*82,Dist*100);
    C->SetMobility(EComponentMobility::Static);
    C->RegisterComponent();
    C->bAutoRebuildTreeOnInstanceChanges=false;
    C->AddInstances(T,false,true,false);
    C->bAutoRebuildTreeOnInstanceChanges=true;
    C->BuildTreeIfOutdated(false,true);
    A->MarkPackageDirty();
    return C;
}

static int Agua(UWorld* W,UDataLayerInstance* L,TArray<UPackage*>& Pacotes)
{
    FString S;TArray<TSharedPtr<FJsonValue>> Lista;
    if(!FFileHelper::LoadFileToString(S,*(FPaths::ProjectDir()/Dir/TEXT("agua_validada.json"))) ||
      !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(S),Lista))return -1;
    int Qt=0;
    for(const auto& Item:Lista)
    {
        auto O=Item->AsObject();
        bool Lago=O->GetStringField(TEXT("tipo"))==TEXT("lago");
        if(Lago && !O->GetBoolField(TEXT("confirmado_ESA")))continue;
        if(!Lago && O->GetNumberField(TEXT("extensao"))<50)continue;
        TArray<FVector> Pts;
        for(auto& Q:O->GetArrayField(TEXT("pontos")))
        {
            auto& V=Q->AsArray();Pts.Emplace(V[0]->AsNumber()*100,V[1]->AsNumber()*100,V[2]->AsNumber()*100-12);
        }
        if(Pts.Num()<2)continue;
        FVector Centro=FVector::ZeroVector;
        for(auto Vet:Pts)Centro+=Vet;
        Centro/=Pts.Num();
        if(Lago)Centro.Z=-7130;
        for(auto& Vet:Pts){Vet-=Centro;if(Lago)Vet.Z=0;}
        AWaterBody* Rio=nullptr;
        if(Lago)Rio=W->SpawnActor<AWaterBodyLake>(Centro,FRotator::ZeroRotator);
        else Rio=W->SpawnActor<AWaterBodyRiver>(Centro,FRotator::ZeroRotator);
        if(!Rio)return -1;
        auto* Sp=Rio->GetWaterSpline();
        if(!Sp)return -1;
        Sp->ResetSpline(Pts);
        Sp->SetClosedLoop(Lago);
        if(auto* M=Rio->GetWaterSplineMetadata())
        {
            for(auto& K:M->RiverWidth.Points)K.OutVal=125;
            for(auto& K:M->Depth.Points)K.OutVal=Lago?135.f:55.f;
        }
        Sp->UpdateSpline();
        FOnWaterBodyChangedParams Params;Params.bShapeOrPositionChanged=true;
        Rio->GetWaterBodyComponent()->UpdateAll(Params);
        Rio->SetActorLabel((Lago?FString(TEXT("Açude ")):FString(TEXT("Córrego ")))+O->GetStringField(TEXT("id")));
        Rio->Tags.Add(TEXT("Agua_Calmon"));
        if(Rio->CanAddDataLayer(L))Rio->AddDataLayer(L);
        Rio->MarkPackageDirty();Pacotes.AddUnique(Rio->GetPackage());Qt++;
        UE_LOG(LogTemp,Display,TEXT("CR_CIDADE Agua %s terreno=%d"),*Rio->GetActorLabel(),Rio->AffectsLandscape());
    }
    return Qt;
}
bool Montar(UWorld* W)
{
    auto* WP=W->GetWorldPartition();
    TArray<FWorldPartitionReference> Refs;
    TArray<AActor*> V1;
    int Existentes=0;
    FWorldPartitionHelpers::ForEachActorDescInstance<>(WP,[&](const FWorldPartitionActorDescInstance* D)
    {
        if(D->GetTags().Contains(TEXT("CalmonV2")))++Existentes;
        if(D->GetTags().Contains(TEXT("CalmonCidade")) && D->GetTags().Contains(TEXT("CC_E30")))
        {
            Refs.Emplace(D->GetContainerInstance(),D->GetGuid());
            if(auto* A=D->GetActor())V1.Add(A);
        }
        return true;
    });
    UE_LOG(LogTemp,Display,TEXT("CR_CIDADE V1=%d já montados=%d"),V1.Num(),Existentes);
    if(V1.IsEmpty()||Existentes||!Catalogo())return false;
    auto* Antiga=Camada(TEXT("Cidade_V1"));auto* Nova=Camada(TEXT("Cidade_V2"));
    if(!Antiga||!Nova)return false;
    auto* Cubo=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
    if(!Cubo)return false;
    TArray<FString> Linhas;
    if(!FFileHelper::LoadFileToStringArray(Linhas,*(FPaths::ProjectDir()/Dir/TEXT("instancias.csv"))))return false;
    TMap<FString,FLote> Lotes;
    TMap<FIntPoint,AActor*> Atores;
    TArray<UPackage*> Pacotes;
    for(auto& Linha:Linhas)
    {
        TArray<FString> V;
        if(Linha.ParseIntoArray(V,TEXT(","),false)!=14)return false;
        FString Id=V[0]+TEXT("/")+V[1]+TEXT("/")+V[2]+TEXT("/")+V[3]+TEXT("/")+V[4];
        auto& F=Lotes.FindOrAdd(Id);
        auto D=[&](int J){return FCString::Atod(*V[J]);};
        F.Celula=FIntPoint(int(D(0)),int(D(1)));F.Cor=V[2];F.Col=D(3)!=0;F.Dist=int(D(4));
        F.T.Emplace(FRotator(D(12),D(11),D(13)),FVector(D(5),D(6),D(7))*100,FVector(D(8),D(9),D(10)));
    }
    int Total=0;
    for(auto& Par:Lotes)
    {
        auto& F=Par.Value;
        auto*& A=Atores.FindOrAdd(F.Celula);
        if(!A)A=Celula(W,F.Celula,Nova,TEXT("Casas"));
        if(!A)return false;
        FString Cor=F.Cor==TEXT("telha")?TEXT("telha_BD5032"):FString(TEXT("Tinta_"))+F.Cor;
        FString Nome=TEXT("MI_CC_")+Cor;
        auto* Mat=LoadObject<UMaterialInterface>(nullptr,*(TEXT("/CalmonRoyale/Cidade/V1/Cores/")+Nome+TEXT(".")+Nome));
        if(!Mat)return false;
        auto* C=Grupo(A,Cubo,Mat,F.Dist,F.Col,F.T);
        Total+=C->GetInstanceCount();
        Pacotes.AddUnique(A->GetPackage());
    }
    UE_LOG(LogTemp,Display,TEXT("CR_CIDADE novas celulas=%d instancias=%d"),Atores.Num(),Total);
    if(Total!=Linhas.Num()||Total<10000)return false;
    int Hidro=Agua(W,Nova,Pacotes);
    if(Hidro<1)return false;
    for(AActor* A:V1)
    {
        A->Modify();
        if(!A->ContainsDataLayer(Antiga)&&!A->AddDataLayer(Antiga))return false;
        A->MarkPackageDirty();Pacotes.AddUnique(A->GetPackage());
    }
    Antiga->SetIsInitiallyVisible(false);Antiga->SetVisible(false);
    Antiga->SetInitialRuntimeState(EDataLayerRuntimeState::Unloaded);
    Nova->SetIsInitiallyVisible(true);Nova->SetVisible(true);
    Nova->SetInitialRuntimeState(EDataLayerRuntimeState::Activated);
    auto* Dono=Nova->GetOuterWorldDataLayers();
    Dono->MarkPackageDirty();Pacotes.AddUnique(Dono->GetPackage());
    if(!UEditorLoadingAndSavingUtils::SavePackages(Pacotes,false))return false;
    UE_LOG(LogTemp,Display,TEXT("CR_CIDADE V2 gravada, %d pacotes, %d águas"),Pacotes.Num(),Hidro);
    return true;
}
}
#endif
#include "CRArte.inl"

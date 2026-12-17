#include "CRPontos.h"
#include "CRZona.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "Components/SceneComponent.h"

UCRPontos* UCRPontos::Dados()
{
    static TWeakObjectPtr<UCRPontos> Ref;
    if(!Ref.IsValid())Ref=LoadObject<UCRPontos>(nullptr,TEXT("/CalmonRoyale/Pontos/DA_CR_Pontos.DA_CR_Pontos"));
    return Ref.Get();
}
bool UCRPontos::Ativo(const UWorld* Mundo){return Mundo&&Mundo->GetMapName().Contains(TEXT("L_Calmon_Pontos"));}
ACRBairro::ACRBairro()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Centro")));
    RootComponent->SetMobility(EComponentMobility::Static);
}
void ACRBairro::PreRegisterAllComponents()
{
    if(Plano && RootComponent && Indice>=0 && !RootComponent->IsRegistered())
        RootComponent->SetRelativeLocation(Plano->Origem(Indice));
    Super::PreRegisterAllComponents();
}
UCRTerritorio* UCRPontos::Territorio(UWorld* Mundo)
{
    auto* Fonte=LoadObject<UCRTerritorio>(nullptr,TEXT("/CalmonRoyale/Experiences/DA_CRTerritorio.DA_CRTerritorio"));
    if(!Fonte)return nullptr;
    auto* T=NewObject<UCRTerritorio>(Mundo);
    T->Cura=Fonte->Cura;T->Definicoes=Fonte->Definicoes;T->Parede=Fonte->Parede;T->Aura=Fonte->Aura;
    for(const auto& I:Itens)
    {
        FVector P=Origem(I.Bairro)+I.Local;
        T->Pisos.Add(P);
        if(I.Nivel>=0)T->Casas.Add(FVector2D(P));
    }
    return T;
}
#if WITH_EDITOR
#include "Editor.h"
#include "FileHelpers.h"
#include "ImageUtils.h"
#include "Engine/StaticMesh.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Materials/MaterialInterface.h"
#include "EngineUtils.h"
#include "StaticMeshAttributes.h"
#include "MeshDescription.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#include "UObject/UnrealType.h"
#include "Misc/FileHelper.h"
#include "StaticMeshCompiler.h"
#include "PhysicsEngine/BodySetup.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "NavigationSystem.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "NavMesh/RecastNavMesh.h"
#include "ActorFactories/ActorFactory.h"
#include "Builders/CubeBuilder.h"
#include "Player/LyraPlayerStart.h"
#include "GameModes/LyraWorldSettings.h"
#include "GameModes/LyraExperienceDefinition.h"

namespace CRMapa {
using FValores=TArray<TSharedPtr<FJsonValue>>;
static double N(const FValores& A,int32 I){return A[I]->AsNumber();}
static FVector V(const FValores& A,int I){return FVector(N(A,I),N(A,I+1),N(A,I+2));}
static FString S(const FValores& A,int I){return A[I]->AsString();}
static const FString Prefixo=TEXT("/CalmonRoyale/Pontos/");
static bool Gravar(UObject* O)
{
    FAssetRegistryModule::AssetCreated(O);O->MarkPackageDirty();
    FSavePackageArgs Args;Args.TopLevelFlags=RF_Public|RF_Standalone;
    FString Arquivo=FPackageName::LongPackageNameToFilename(O->GetPackage()->GetName(),FPackageName::GetAssetPackageExtension());
    return UPackage::SavePackage(O->GetPackage(),O,*Arquivo,Args);
}
static UStaticMesh* Criar(FString Nome,TSharedPtr<FJsonObject> Obj)
{
    const auto Caminho=Prefixo+Nome;
    if(FPackageName::DoesPackageExist(Caminho))return LoadObject<UStaticMesh>(nullptr,*(Caminho+TEXT(".")+Nome));
    auto* Pkg=CreatePackage(*Caminho);Pkg->FullyLoad();
    auto* Mesh=NewObject<UStaticMesh>(Pkg,*Nome,RF_Public|RF_Standalone|RF_Transactional);
    Mesh->InitResources();Mesh->GetNaniteSettings().bEnabled=Nome.EndsWith(TEXT("_Redonda"))||Nome.EndsWith(TEXT("_Florada"));
    TArray<FStaticMaterial> Slots;
    for(auto& Mat:Obj->GetArrayField(TEXT("m")))
    {
        FString Tipo=Mat->AsString();
        bool Proprio=Tipo==TEXT("Bioma")||Tipo==TEXT("Tinta")||Tipo.StartsWith(TEXT("Frente"));
        FString NomeM=(Proprio?TEXT("M_"):TEXT("M_CR_"))+Tipo;
        FString Path=(Proprio?Prefixo:TEXT("/CalmonRoyale/Arte/"))+NomeM+TEXT(".")+NomeM;
        if(Tipo.StartsWith(TEXT("#")))Path=FString(TEXT("/CalmonRoyale/Visual/"))+Tipo.Mid(1)+TEXT(".")+Tipo.Mid(1);
        auto* M=LoadObject<UMaterialInterface>(nullptr,*Path);
        if(!M){UE_LOG(LogTemp,Error,TEXT("CR_E4 material %s"),*Path);return nullptr;}
        FName Rotulo(*NomeM);Slots.Emplace(M,Rotulo,Rotulo);
    }
    Mesh->SetStaticMaterials(Slots);
    Mesh->SetNumSourceModels(3);
    for(int L=0;L<3;++L)
    {
        auto& Source=Mesh->GetSourceModel(L);
        Source.BuildSettings.bRecomputeNormals=true;Source.BuildSettings.bRecomputeTangents=true;
        Source.BuildSettings.bGenerateLightmapUVs=false;Source.BuildSettings.bUseMikkTSpace=false;
        Source.ReductionSettings.BaseLODModel=0;
        bool Fixar=Nome.EndsWith(TEXT("Piso"))||Nome.EndsWith(TEXT("Vias"))||Nome.EndsWith(TEXT("Serras"));
        Source.ReductionSettings.PercentTriangles=!L||Fixar?1.f:L==1?.55f:.21f;
    }
    FMeshDescription Desc;FStaticMeshAttributes Attr(Desc);Attr.Register();
    auto Pos=Attr.GetVertexPositions();auto UV=Attr.GetVertexInstanceUVs();UV.SetNumChannels(1);
    auto Col=Attr.GetVertexInstanceColors();TArray<FPolygonGroupID> Groups;
    for(auto& Slot:Slots)
    {
        auto Id=Desc.CreatePolygonGroup();Groups.Add(Id);
        Attr.GetPolygonGroupMaterialSlotNames()[Id]=Slot.MaterialSlotName;
    }
    TMap<FVector3f,FVertexID> Vertices;
    for(auto& Face:Obj->GetArrayField(TEXT("f")))
    {
        auto& A=Face->AsArray();int32 C=int32(N(A,1));
        FLinearColor T=FLinearColor::FromSRGBColor(FColor((C>>16)&255,(C>>8)&255,C&255));
        FVector3f P[3];for(int I=0;I<3;++I)P[I]=FVector3f(V(A,3+5*I)*100);
        if(FVector3f::CrossProduct(P[1]-P[0],P[2]-P[0]).SizeSquared()<.00001f)continue;
        TArray<FVertexInstanceID> Tri;
        for(int I=0;I<3;++I)
        {
            auto* Encontrado=Vertices.Find(P[I]);
            auto Vert=Encontrado?*Encontrado:Desc.CreateVertex();
            if(!Encontrado){Vertices.Add(P[I],Vert);Pos[Vert]=P[I];}
            auto Id=Desc.CreateVertexInstance(Vert);Tri.Add(Id);
            UV.Set(Id,0,FVector2f(N(A,6+5*I),N(A,7+5*I)));
            if(Nome.EndsWith(TEXT("_Piso")))
            {
                FVector2D Q(P[I].X,P[I].Y);
                float H=.5f+.55f*FMath::PerlinNoise2D(Q*.000073)+.23f*FMath::PerlinNoise2D(Q*.00021)+.13f*FMath::PerlinNoise2D(Q*.000409);
                T=FMath::Lerp(FLinearColor::FromSRGBColor(FColor(77,94,48)),FLinearColor::FromSRGBColor(FColor(162,102,58)),FMath::Clamp(H,0.f,1.f));
            }
            Col[Id]=FVector4f(T.R,T.G,T.B,1);
        }
        Desc.CreateTriangle(Groups[int32(N(A,0))],Tri);
    }
    for(auto Id:Desc.Edges().GetElementIDs())Attr.GetEdgeHardnesses()[Id]=!Nome.EndsWith(TEXT("_Serras"));
    Mesh->CreateMeshDescription(0,MoveTemp(Desc));Mesh->CommitMeshDescription(0);
    Mesh->Build(true);FStaticMeshCompilingManager::Get().FinishCompilation({Mesh});
    Mesh->CreateBodySetup();auto* Body=Mesh->GetBodySetup();
    Body->CollisionTraceFlag=CTF_UseSimpleAsComplex;
    for(auto& B:Obj->GetArrayField(TEXT("b")))
    {
        auto& A=B->AsArray();
        FKBoxElem Caixa;Caixa.Center=V(A,0)*100;Caixa.X=N(A,3)*100;Caixa.Y=N(A,4)*100;Caixa.Z=N(A,5)*100;
        Caixa.Rotation=FRotator(N(A,7),N(A,6),0);Body->AggGeom.BoxElems.Add(Caixa);
    }
    Body->InvalidatePhysicsData();Body->CreatePhysicsMeshes();Mesh->PostEditChange();
    FStaticMeshCompilingManager::Get().FinishCompilation({Mesh});
    UE_LOG(LogTemp,Display,TEXT("CR_E4 modelo %s caixas=%d LODs=%d"),*Nome,Body->AggGeom.BoxElems.Num(),Mesh->GetNumLODs());
    return Gravar(Mesh)?Mesh:nullptr;
}
bool Campo(UWorld* W)
{
    if(!UCRPontos::Ativo(W))return false;
    FString Texto;TSharedPtr<FJsonObject> J;
    if(!FFileHelper::LoadFileToString(Texto,*(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Etapa4/Acabamento.json")))||
       !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texto),J))return false;
    auto* Piso=Criar(TEXT("SM_Campo_Piso"),J->GetObjectField(TEXT("Piso")));
    if(!Piso)return false;
    for(TActorIterator<ACRBairro> I(W);I;++I)if(I->Indice<0)
    {
        TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Lista(*I);
        for(auto* C:Lista)
        {
            auto Nome=GetNameSafe(C->GetStaticMesh());
            if(Nome.EndsWith(TEXT("_Piso")))return true;
            if(Nome==TEXT("SM_Vale_Piso") || Nome==TEXT("SM_MC_Piso"))
            {
                I->Modify();C->Modify();C->SetStaticMesh(Piso);C->MarkRenderStateDirty();return true;
            }
        }
    }
    return false;
}
bool Acabamento(UWorld* W)
{
    if(!UCRPontos::Ativo(W))return false;
    FString Texto;TSharedPtr<FJsonObject> J;
    if(!FFileHelper::LoadFileToString(Texto,*(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Etapa4/Acabamento.json")))||
        !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texto),J))return false;
    TMap<FString,UStaticMesh*> Trocas;
    for(const auto& Par:J->Values)
    {
        FString Chave(*Par.Key);
        auto* Mesh=Criar(FString(TEXT("SM_Vale_"))+Chave,Par.Value->AsObject());
        if(!Mesh)return false;
        Trocas.Add(TEXT("SM_MC_")+Chave,Mesh);
    }
    int32 Total=0;
    for(TActorIterator<ACRBairro> I(W);I;++I)
    {
        TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Lista(*I);
        I->Modify();
        for(auto* Comp:Lista)
        {
            auto Nome=GetNameSafe(Comp->GetStaticMesh());
            Comp->Modify();
            if(auto** Mesh=Trocas.Find(Nome))
            {
                Comp->SetStaticMesh(*Mesh);++Total;
            }
            if(Nome.StartsWith(TEXT("SM_MC_Casa")))Comp->SetCullDistances(106000,122000);
            if(Nome==TEXT("SM_CR_Juazeiro")||Nome==TEXT("SM_CR_Algaroba")||Nome==TEXT("SM_CR_Umbu")||Nome==TEXT("SM_MC_Palma"))
                Comp->SetCullDistances(67300,78400);
            Comp->MarkRenderStateDirty();
        }
        TInlineComponentArray<UTextRenderComponent*> Letras(*I);
        for(auto* Letra:Letras)
        {
            Letra->Modify();
            if(I->Indice==0 && Letra->GetRelativeLocation().Y>63 && Letra->GetRelativeLocation().Y<99){Letra->SetTextRenderColor(FColor(26,40,58));Letra->SetWorldSize(72);}
        }
    }
    UE_LOG(LogTemp,Display,TEXT("CR_E4 novas malhas=%d"),Total);
    return Total==9 && UEditorLoadingAndSavingUtils::SaveMap(W,TEXT("/CalmonRoyale/Maps/L_Calmon_Pontos"));
}
static bool AtualizarBairros(UWorld* W,int32 Fase,TMap<FString,UStaticMesh*>& Novas)
{
    FString Txt;TSharedPtr<FJsonObject> J;
    if(!FFileHelper::LoadFileToString(Txt,*(FPaths::ProjectDir()/(Fase>=600?TEXT("CalmonRoyale_Fontes/Etapa6"):Fase==52||Fase==53||Fase>=520?TEXT("CalmonRoyale_Fontes/Etapa52"):TEXT("CalmonRoyale_Fontes/Etapa5"))/FString::Printf(TEXT("Layout%d.json"),Fase)))||
        !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Txt),J))return false;
    auto* D=UCRPontos::Dados();
    FString NomeCarta=FString::Printf(TEXT("T_Carta%d"),Fase);
    FString Pacote=TEXT("/CalmonRoyale/Visual/")+NomeCarta;
    UTexture2D* Carta=nullptr;
    if(FPackageName::DoesPackageExist(Pacote))Carta=LoadObject<UTexture2D>(nullptr,*(Pacote+TEXT(".")+NomeCarta));
    else
    {
        FImage Img;
        if(!FImageUtils::LoadImage(*(FPaths::ProjectDir()/(Fase>=600?TEXT("CalmonRoyale_Fontes/Etapa6"):Fase==52||Fase==53||Fase>=520?TEXT("CalmonRoyale_Fontes/Etapa52"):TEXT("CalmonRoyale_Fontes/Etapa5"))/(NomeCarta+TEXT(".png"))),Img))return false;
        auto* Pkg=CreatePackage(*Pacote);Pkg->FullyLoad();
        Carta=Cast<UTexture2D>(FImageUtils::CreateTexture(ETextureClass::TwoD,Img,Pkg,NomeCarta,RF_Standalone|RF_Public|RF_Transactional,false));
        if(!Carta)return false;
        Carta->LODGroup=TEXTUREGROUP_UI;Carta->NeverStream=true;Carta->PostEditChange();
        if(!Gravar(Carta))return false;
    }
    if(!D||!Carta||J->GetArrayField(TEXT("centros")).Num()!=7)return false;
    using HISM=UHierarchicalInstancedStaticMeshComponent;
    TMap<int,ACRBairro*> Bairros;
    TMap<FString,HISM*> Modelos;
    TMap<FString,HISM*> Existentes;
    TMap<FString,UStaticMesh*> Malhas;
    auto Key=[](int Id,FString K){return FString::FromInt(Id)+TEXT(":")+K;};
    for(TActorIterator<ACRBairro> I(W);I;++I)
    {
        auto* B=*I;Bairros.Add(B->Indice,B);
        TInlineComponentArray<HISM*> Lista(B);
        for(auto* C:Lista)
        {
            FString K;
            if(!GetNameSafe(C->GetStaticMesh()).Split(TEXT("_"),nullptr,&K,ESearchCase::CaseSensitive,ESearchDir::FromEnd))continue;
            Modelos.Add(K,C);Malhas.Add(K,C->GetStaticMesh());Existentes.Add(Key(B->Indice,K),C);
        }
    }
    Malhas.Append(Novas);
    struct FLote{int Id=0,Dist=0;FString Nome;TArray<FTransform> Itens;};
    TMap<FString,FLote> Lotes;
    for(auto& Valor:J->GetArrayField(TEXT("instances")))
    {
        auto& A=Valor->AsArray();int I=int(N(A,0));FString K=S(A,1);
        if(!Malhas.Contains(K)){UE_LOG(LogTemp,Error,TEXT("E5 falta %s"),*K);return false;}
        auto& L=Lotes.FindOrAdd(Key(I,K));L.Id=I;L.Nome=K;L.Dist=FMath::Max(L.Dist,int(N(A,9)));
        L.Itens.Emplace(FRotator(0,N(A,5),0),V(A,2)*100,V(A,6));
    }
    D->Modify();D->Carta=Carta;
    D->Lugares.Reset();D->Itens.Reset();
    for(auto& Valor:J->GetArrayField(TEXT("centros")))
    {
        auto& A=Valor->AsArray();auto& B=D->Lugares.AddDefaulted_GetRef();
        B.Nome=S(A,0);B.Leste=N(A,1);B.Norte=N(A,2);B.Altitude=N(A,3);B.Confianca=S(A,4);
        B.Referencia=FVector2D(N(A,5),N(A,6));
    }
    for(auto& Valor:J->GetArrayField(TEXT("loot")))
    {
        auto& A=Valor->AsArray();auto& B=D->Itens.AddDefaulted_GetRef();
        B.Bairro=int(N(A,0));B.Local=V(A,1)*100;B.Nivel=int(N(A,4));
    }
    if(Fase>=520)
    {
        D->Menores.Reset();D->Destinos.Reset();
        for(auto& Valor:J->GetArrayField(TEXT("extras")))
        {
            auto& A=Valor->AsArray();auto& B=D->Menores.AddDefaulted_GetRef();
            B.Nome=S(A,0);B.Leste=N(A,1);B.Norte=-N(A,2);B.Referencia=FVector2D::ZeroVector;
        }
        for(auto& Valor:J->GetArrayField(TEXT("ensaios")))
        {
            auto& A=Valor->AsArray();D->Destinos.Emplace(N(A,0)*100,N(A,1)*100,0);
        }
        if(D->Destinos.Num()!=5||D->Menores.Num()<12)return false;
    }
    if(!Bairros.Contains(6))Bairros.Add(6,W->SpawnActor<ACRBairro>());
    auto& Delta=J->GetArrayField(TEXT("delta"));
    FVector Global=V(Delta,0)*100.;
    for(auto& Par:Bairros)
    {
        auto* B=Par.Value;B->Modify();B->Plano=D;B->Indice=Par.Key;
        B->UnregisterAllComponents();
        B->GetRootComponent()->SetRelativeLocation(Par.Key<0?Global:D->Origem(Par.Key));
        if(Par.Key==6)B->SetActorLabel(TEXT("Praça Redonda"));
    }
    for(auto& Par:Lotes)
    {
        auto& L=Par.Value;auto* B=Bairros[L.Id];auto* Mesh=Malhas[L.Nome];auto* C=Existentes.FindRef(Par.Key);
        if(!C)
        {
            C=NewObject<HISM>(B,NAME_None,RF_Transactional);
            C->SetMobility(EComponentMobility::Static);C->SetupAttachment(B->GetRootComponent());B->AddInstanceComponent(C);
        }
        C->Modify();C->ClearInstances();C->SetStaticMesh(Mesh);
        if(Novas.Contains(L.Nome))C->EmptyOverrideMaterials();
        else if(auto* M=Modelos.FindRef(L.Nome);M && M!=C)
            for(int Jj=0;Jj<M->GetNumMaterials();++Jj)C->SetMaterial(Jj,M->GetMaterial(Jj));
        if(Novas.Contains(L.Nome)||!Existentes.Contains(Par.Key))
        {
            bool Solido=Mesh->GetBodySetup() && Mesh->GetBodySetup()->AggGeom.BoxElems.Num()>0;
            C->SetCollisionProfileName(Solido?TEXT("BlockAll"):TEXT("NoCollision"));C->SetCanEverAffectNavigation(Solido);
            C->SetGenerateOverlapEvents(false);C->SetCastShadow(L.Nome!=TEXT("Piso")&&L.Nome!=TEXT("Vias"));
        }
        if(!Existentes.Contains(Par.Key)||Fase>=520)C->SetCullDistances(L.Dist*85,L.Dist*100);
        C->AddInstances(L.Itens,false,false,false);
    }
    if(Fase>=520)
    {
        auto* B=Bairros.FindRef(-1);if(!B)return false;
        TInlineComponentArray<UTextRenderComponent*> Antigas(B);
        int Cont=0;
        for(auto& Valor:J->GetArrayField(TEXT("signs")))
        {
            auto& A=Valor->AsArray();FName Id(*FString::Printf(TEXT("Placa52_%d"),Cont++));
            UTextRenderComponent* T=nullptr;
            for(auto* Letra:Antigas)if(Letra->GetFName()==Id)T=Letra;
            if(!T)
            {
                T=NewObject<UTextRenderComponent>(B,Id,RF_Transactional);B->AddInstanceComponent(T);
                T->SetMobility(EComponentMobility::Static);T->SetupAttachment(B->GetRootComponent());
            }
            T->SetHorizontalAlignment(EHTA_Center);T->SetVerticalAlignment(EVRTA_TextCenter);
            T->SetText(FText::FromString(S(A,1)));T->SetWorldSize(N(A,5)*100);
            T->SetTextRenderColor(FColor::White);
            T->SetRelativeLocationAndRotation(V(A,2)*100,FRotator(0,90+N(A,7),0));
            T->SetCullDistance(N(A,5)>.4?9400:3800);
        }
        UE_LOG(LogTemp,Display,TEXT("E52 placas=%d pontos menores=%d"),Cont,D->Menores.Num());
    }
    for(auto& Par:Bairros)
    {
        Par.Value->RegisterAllComponents();
        TInlineComponentArray<HISM*> Lista(Par.Value);
        for(auto* C:Lista){C->BuildTreeIfOutdated(false,true);C->MarkRenderStateDirty();}
    }
    for(TActorIterator<AActor> I(W);I;++I)
    {
        if(!I->GetActorLabel().StartsWith(TEXT("Rua ")))continue;
        if(Global.IsNearlyZero()||I->ActorHasTag(TEXT("E5Centro")))continue;
        I->Modify();I->UnregisterAllComponents();I->GetRootComponent()->SetRelativeLocation(I->GetRootComponent()->GetRelativeLocation()+Global);
        I->Tags.Add(TEXT("E5Centro"));I->RegisterAllComponents();
    }
    for(TActorIterator<ANavMeshBoundsVolume> I(W);I;++I)
    {
        I->Modify();I->SetActorScale3D(FVector(J->GetNumberField(TEXT("lado"))/1500.,J->GetNumberField(TEXT("lado"))/1500.,1.));
        I->PostEditChange();
        if(auto* Nav=FNavigationSystem::GetCurrent<UNavigationSystemV1>(W))Nav->OnNavigationBoundsUpdated(*I);
    }
    D->MarkPackageDirty();FSavePackageArgs Args;Args.TopLevelFlags=RF_Public|RF_Standalone;
    FString Arq=FPackageName::LongPackageNameToFilename(D->GetPackage()->GetName(),FPackageName::GetAssetPackageExtension());
    if(!UPackage::SavePackage(D->GetPackage(),D,*Arq,Args))return false;
    UE_LOG(LogTemp,Display,TEXT("E5 bairros=%d grupos=%d itens=%d Redonda=%s"),Bairros.Num(),Lotes.Num(),D->Itens.Num(),*D->Lugares[6].Titulo());
    return UEditorLoadingAndSavingUtils::SaveMap(W,TEXT("/CalmonRoyale/Maps/L_Calmon_Pontos"));
}
bool AtualizarVisual(UWorld* W,int32 Fase)
{
    if(!UCRPontos::Ativo(W))return false;
    FString Texto;TSharedPtr<FJsonObject> J;
    if(!FFileHelper::LoadFileToString(Texto,*(FPaths::ProjectDir()/(Fase>=600?TEXT("CalmonRoyale_Fontes/Etapa6"):Fase==52||Fase==53||Fase>=520?TEXT("CalmonRoyale_Fontes/Etapa52"):TEXT("CalmonRoyale_Fontes/Etapa5"))/FString::Printf(TEXT("F%d.json"),Fase)))||
       !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texto),J))return false;
    TMap<FString,UStaticMesh*> Novas;
    for(auto& Par:J->Values)
    {
        FString K(*Par.Key);
        auto* Malha=Criar(Fase>=600?FString::Printf(TEXT("SM_E6_%d_%s"),Fase-600,*K):FString::Printf(TEXT("SM_H%d_%s"),Fase,*K),Par.Value->AsObject());
        if(!Malha)return false;
        Novas.Add(K,Malha);
    }
    if(Fase>=600)return Novas.Num()>0;
    if(Fase>=85)return AtualizarBairros(W,Fase,Novas);
    int Refs=0;TSet<FString> Ativas;
    for(TActorIterator<ACRBairro> I(W);I;++I)
    {
        TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Lista(*I);
        for(auto* C:Lista)
        {
            FString Nome=GetNameSafe(C->GetStaticMesh());FString K;
            if(!Nome.Split(TEXT("_"),nullptr,&K,ESearchCase::CaseSensitive,ESearchDir::FromEnd))continue;
            if(Fase==53&&K==TEXT("Capim")&&I->Indice==-1&&C->GetInstanceCount()<10000)
            {
                I->Modify();C->Modify();
                FRandomStream G(520344);TArray<FTransform> Novos;
                for(int Haste=0;Haste<17024;++Haste)
                {
                    const double X=Haste<24?G.FRandRange(490,501):G.FRandRange(238,995);
                    const double Y=Haste<24?G.FRandRange(368,379):G.FRandRange(-995,995);
                    if(FMath::Abs(X-645)<51&&FMath::Abs(Y-761)<49)continue;
                    Novos.Emplace(FRotator(0,G.FRandRange(-180,180),0),FVector(X+440,Y+350,.008)*100,FVector(G.FRandRange(.71,1.33)));
                }
                C->AddInstances(Novos,false,false,false);C->BuildTreeIfOutdated(false,true);
            }
            auto** Novo=Novas.Find(K);if(!Novo)continue;
            I->Modify();C->Modify();
            C->EmptyOverrideMaterials();C->SetStaticMesh(*Novo);
            bool Solido=(*Novo)->GetBodySetup()->AggGeom.BoxElems.Num()>0;
            C->SetCollisionProfileName(Solido?TEXT("BlockAll"):TEXT("NoCollision"));
            C->SetCanEverAffectNavigation(Solido);
            C->MarkRenderStateDirty();C->BuildTreeIfOutdated(false,true);
            Refs+=C->GetInstanceCount();Ativas.Add(K);
        }
    }
    UE_LOG(LogTemp,Display,TEXT("E5 montagem %d modelos=%d instancias=%d"),Fase,Ativas.Num(),Refs);
    return Refs>0 && UEditorLoadingAndSavingUtils::SaveMap(W,TEXT("/CalmonRoyale/Maps/L_Calmon_Pontos"));
}
bool Montar()
{
    const FString Mapa=TEXT("/CalmonRoyale/Maps/L_Calmon_Pontos");
    if(FPackageName::DoesPackageExist(Mapa))return false;
    FString Texto;TSharedPtr<FJsonObject> J;
    if(!FFileHelper::LoadFileToString(Texto,*(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Etapa4/Mundo.json"))) ||
       !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texto),J))return false;
    UCRPontos* D=nullptr;
    auto Caminho=Prefixo+TEXT("DA_CR_Pontos");
    if(FPackageName::DoesPackageExist(Caminho))D=UCRPontos::Dados();
    else
    {
        auto* Pkg=CreatePackage(*Caminho);Pkg->FullyLoad();
        D=NewObject<UCRPontos>(Pkg,TEXT("DA_CR_Pontos"),RF_Standalone|RF_Public|RF_Transactional);
        D->Carta=LoadObject<UTexture2D>(nullptr,TEXT("/CalmonRoyale/Pontos/T_Carta.T_Carta"));
        if(!D->Carta)return false;
        for(auto& Valor:J->GetArrayField(TEXT("centros")))
        {
            auto& A=Valor->AsArray();auto& B=D->Lugares.AddDefaulted_GetRef();
            B.Nome=S(A,0);B.Leste=N(A,1);B.Norte=N(A,2);B.Altitude=N(A,3);B.Confianca=S(A,4);
        }
        for(auto& Valor:J->GetArrayField(TEXT("loot")))
        {
            auto& A=Valor->AsArray();auto& B=D->Itens.AddDefaulted_GetRef();
            B.Bairro=int(N(A,0));B.Local=V(A,1)*100;B.Nivel=int(N(A,4));
        }
        if(!Gravar(D))return false;
    }
    if(!D || D->Lugares.Num()!=6)return false;
    TMap<FString,UStaticMesh*> Meshes;
    for(const auto& Par:J->GetObjectField(TEXT("models"))->Values)
    {
        auto* Mesh=Criar(FString(TEXT("SM_MC_"))+*Par.Key,Par.Value->AsObject());
        if(!Mesh)return false;
        Meshes.Add(FString(*Par.Key),Mesh);
    }
    UWorld* W=UEditorLoadingAndSavingUtils::NewBlankMap(false);
    if(!W || W->GetWorldPartition())return false;
    D=UCRPontos::Dados();
    if(!D)return false;
    auto* WS=Cast<ALyraWorldSettings>(W->GetWorldSettings());if(!WS)return false;
    auto* Prop=FindFProperty<FSoftClassProperty>(WS->GetClass(),TEXT("DefaultGameplayExperience"));
    if(!Prop)return false;
    *Prop->ContainerPtrToValuePtr<TSoftClassPtr<ULyraExperienceDefinition>>(WS)=TSoftClassPtr<ULyraExperienceDefinition>(FSoftObjectPath(TEXT("/CalmonRoyale/Experiences/B_Calmon_BattleRoyale.B_Calmon_BattleRoyale_C")));
    UE_LOG(LogTemp,Display,TEXT("CR_E4 experiencia=%s"),*WS->GetDefaultGameplayExperience().ToString());
    auto* Sol=W->SpawnActor<ADirectionalLight>();Sol->GetRootComponent()->SetMobility(EComponentMobility::Movable);
    Sol->SetActorRotation(FRotator(-53,50,0));
    auto* Ceu=W->SpawnActor<ASkyLight>();Ceu->GetRootComponent()->SetMobility(EComponentMobility::Movable);
    auto* Start=LoadClass<APlayerStart>(nullptr,TEXT("/Script/LyraGame.LyraPlayerStart"));
    if(!Start||!W->SpawnActor<APlayerStart>(Start,FVector(0,0,126),FRotator::ZeroRotator))return false;
    TArray<ACRBairro*> Bairros;
    for(int I=-1;I<6;++I)
    {
        auto* B=W->SpawnActor<ACRBairro>(ACRBairro::StaticClass(),D->Origem(I),FRotator::ZeroRotator);
        B->Plano=D;B->Indice=I;B->SetActorLabel(I<0?FString(TEXT("Vale | Vias e cobertura")):D->Lugares[I].Nome);
        Bairros.Add(B);
    }
    struct FGrupoMC{int Bairro=0,Dist=0;FString Nome;TArray<FTransform> Lista;};
    TMap<FString,FGrupoMC> Grupos;
    for(auto& Valor:J->GetArrayField(TEXT("instances")))
    {
        auto& A=Valor->AsArray();int I=N(A,0);FString Nome=S(A,1);
        auto& G=Grupos.FindOrAdd(FString::FromInt(I)+TEXT("_")+Nome);
        G.Nome=Nome;G.Bairro=I;G.Dist=FMath::Max(G.Dist,int(N(A,9)));
        G.Lista.Emplace(FRotator(0,N(A,5),0),V(A,2)*100,V(A,6));
    }
    for(auto& Par:Grupos)
    {
        auto& G=Par.Value;auto* B=Bairros[G.Bairro+1];
        auto* C=NewObject<UHierarchicalInstancedStaticMeshComponent>(B,NAME_None,RF_Transactional);
        C->SetMobility(EComponentMobility::Static);C->SetupAttachment(B->GetRootComponent());B->AddInstanceComponent(C);
        bool Kit=!Meshes.Contains(G.Nome);
        FString Nome=TEXT("SM_CR_")+G.Nome;
        auto* Mesh=Kit?LoadObject<UStaticMesh>(nullptr,*(TEXT("/CalmonRoyale/Kit/")+Nome+TEXT(".")+Nome)):
            LoadObject<UStaticMesh>(nullptr,*(Prefixo+TEXT("SM_MC_")+G.Nome+TEXT(".SM_MC_")+G.Nome));
        if(!Mesh)return false;
        C->SetStaticMesh(Mesh);
        if(Kit)
        {
            bool Planta=G.Nome!=TEXT("Carro")&&G.Nome!=TEXT("Moto")&&G.Nome!=TEXT("Banco");
            const TCHAR* Cores[]={TEXT("D8C8AD"),TEXT("476135"),TEXT("90613E"),TEXT("202B34"),TEXT("688193"),TEXT("B55737"),TEXT("82964A")};
            for(int K=0;K<7;++K)
            {
                int Id=Mesh->GetMaterialIndex(FName(*FString::Printf(TEXT("Cor_%d"),K)));
                if(Id<0)continue;
                FString Tipo=(Planta&&(K==1||K==6||G.Nome==TEXT("Capim")))?TEXT("Folha"):K==3||K==4?TEXT("Metal"):TEXT("Madeira");
                auto Mat=TEXT("MI_CR_")+Tipo+TEXT("_")+Cores[K];
                auto* M=LoadObject<UMaterialInterface>(nullptr,*(TEXT("/CalmonRoyale/Arte/Cores/")+Mat+TEXT(".")+Mat));
                if(!M)return false;
                C->SetMaterial(Id,M);
            }
        }
        bool Colide=!Kit && Mesh->GetBodySetup() && Mesh->GetBodySetup()->AggGeom.BoxElems.Num()>0;
        C->SetCollisionProfileName(Colide?TEXT("BlockAll"):TEXT("NoCollision"));C->SetCanEverAffectNavigation(Colide);
        C->SetGenerateOverlapEvents(false);C->SetCastShadow((!Kit||G.Nome==TEXT("Carro"))&&G.Nome!=TEXT("Piso")&&G.Nome!=TEXT("Vias"));
        C->SetCullDistances(G.Dist*86,G.Dist*100);C->AddInstances(G.Lista,false,false,false);
        C->RegisterComponent();C->BuildTreeIfOutdated(false,true);
        if(G.Nome==TEXT("Carro")||G.Nome==TEXT("Moto"))
        {
            auto* K=NewObject<UHierarchicalInstancedStaticMeshComponent>(B,NAME_None,RF_Transactional);
            K->SetMobility(EComponentMobility::Static);K->SetupAttachment(B->GetRootComponent());B->AddInstanceComponent(K);
            K->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube")));K->SetVisibility(false);K->SetHiddenInGame(true);
            K->SetCollisionProfileName(TEXT("BlockAll"));K->SetCastShadow(false);
            for(FTransform X:G.Lista){X.AddToTranslation(FVector(0,0,63));X.SetScale3D(G.Nome==TEXT("Moto")?FVector(.5,1.65,1.2):FVector(1.76,3.8,1.28));K->AddInstance(X);}
            K->RegisterComponent();
        }
    }
    for(auto& Valor:J->GetArrayField(TEXT("signs")))
    {
        auto& A=Valor->AsArray();auto* B=Bairros[1+int(N(A,0))];
        for(int Jj=0;Jj<2;++Jj)
        {
            auto* T=NewObject<UTextRenderComponent>(B,NAME_None,RF_Transactional);B->AddInstanceComponent(T);
            T->SetMobility(EComponentMobility::Static);T->SetupAttachment(B->GetRootComponent());
            T->SetHorizontalAlignment(EHTA_Center);T->SetVerticalAlignment(EVRTA_TextCenter);
            T->SetText(FText::FromString(S(A,1)));T->SetWorldSize(N(A,5)*100);
            T->SetTextRenderColor(Jj?FColor::FromHex(S(A,6)):FColor(94,71,49));
            FRotator R(0,90+N(A,7),0);
            T->SetRelativeLocationAndRotation(V(A,2)*100+(Jj?R.Vector()*2.5:FVector(0,0,-2)),R);
            T->SetCullDistance(25000);T->RegisterComponent();
        }
    }
    auto* Nav=FNavigationSystem::GetCurrent<UNavigationSystemV1>(W);
    if(!Nav){FNavigationSystem::AddNavigationSystemToWorld(*W,FNavigationSystemRunMode::EditorMode);Nav=FNavigationSystem::GetCurrent<UNavigationSystemV1>(W);}
    if(!Nav)return false;
    auto* Volume=W->SpawnActor<ANavMeshBoundsVolume>();
    auto* Caixa=NewObject<UCubeBuilder>(Volume);Caixa->X=150000;Caixa->Y=150000;Caixa->Z=16900;
    UActorFactory::CreateBrushForVolumeActor(Volume,Caixa);Volume->PostEditChange();Nav->OnNavigationBoundsUpdated(Volume);
    auto* Recast=Cast<ARecastNavMesh>(Nav->GetDefaultNavDataInstance(FNavigationSystem::Create));if(!Recast)return false;
    if(auto* Lado=FindFProperty<FFloatProperty>(Recast->GetClass(),TEXT("TileSizeUU"))) Lado->SetPropertyValue_InContainer(Recast,3072.f);
    Nav->ProcessPendingOctreeUpdates();Nav->Build();
    UE_LOG(LogTemp,Display,TEXT("CR_E4 grupos=%d nav=%d itens=%d"),Grupos.Num(),Recast->GetNumActiveTiles(),D->Itens.Num());
    if(!UEditorLoadingAndSavingUtils::SaveMap(W,Mapa))return false;
    return true;
}
}
#endif

#if WITH_EDITOR
#include "CRTrajes.h"
#include "SkeletalMeshEditorSubsystem.h"
#include "Animation/AnimBlueprint.h"
#include "Animation/Skeleton.h"
#include "Engine/SkeletalMesh.h"
#include "AnimGraphNode_RetargetPoseFromMesh.h"
#include "Retargeter/IKRetargeter.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "AssetToolsModule.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#include "EdGraph/EdGraph.h"
#include "Rendering/SkeletalMeshModel.h"
#include "Rendering/SkeletalMeshLODModel.h"
#include "SkinnedAssetCompiler.h"
#include "PhysicsEngine/PhysicsAsset.h"
#include "Materials/MaterialInterface.h"
#include "Engine/Texture2D.h"
namespace CRIA
{
const TCHAR* const Itens[]={TEXT("Base"),TEXT("Pistolinha"),TEXT("Terno"),TEXT("Verde"),TEXT("Vaqueiro"),TEXT("Guardiao"),TEXT("Noturno"),TEXT("Piloto"),TEXT("Elite")};
const TCHAR* const Nomes[]={TEXT("Personagem base"),TEXT("Pistolinha"),TEXT("Homem de terno"),TEXT("Mulher de verde"),TEXT("Vaqueiro do Sertão"),TEXT("Guardião da Serra"),TEXT("Corredor Noturno"),TEXT("Piloto do Trilhão"),TEXT("Elite Dourada")};
int Alturas[]={178,150,180,168,178,178,178,178,178};
int Raros[]={0,1,1,1,2,3,3,2,4};
static bool Salvar(UObject* O)
{
    UPackage* Pkg=O->GetPackage();O->MarkPackageDirty();
    FSavePackageArgs Args;Args.TopLevelFlags=RF_Public|RF_Standalone;
    const auto Arq=FPackageName::LongPackageNameToFilename(Pkg->GetName(),FPackageName::GetAssetPackageExtension());
    return UPackage::SavePackage(Pkg,O,*Arq,Args);
}
template<class T> static T* Abrir(FString Id,FString Prefixo)
{
    const FString N=Prefixo+Id;
    return LoadObject<T>(nullptr,*(TEXT("/CalmonRoyale/IA/")+Id+TEXT("/")+N+TEXT(".")+N),nullptr,LOAD_NoWarn);
}
static bool CriarABP(int I,USkeletalMesh* M)
{
    FString Id=Itens[I],Dir=TEXT("/CalmonRoyale/IA/")+Id;
    bool Ajustado=false;
    if(!M->GetSkeleton())
    {
        const FString Nome=M->GetName()+TEXT("_Skeleton");
        UPackage* P=CreatePackage(*(Dir+TEXT("/")+Nome));P->FullyLoad();
        auto* Es=FindObject<USkeleton>(P,*Nome);
        if(!Es)
        {
            Es=NewObject<USkeleton>(P,*Nome,RF_Public|RF_Standalone|RF_Transactional);
            if(!Es->MergeAllBonesToBoneTree(M,false))return false;
            Es->SetPreviewMesh(M);FAssetRegistryModule::AssetCreated(Es);
            if(!Salvar(Es))return false;
        }
        M->SetSkeleton(Es);Ajustado=true;
    }
    if(!M->GetPhysicsAsset())
    {
        auto* Fisica=USkeletalMeshEditorSubsystem::CreatePhysicsAsset(M,true,0);
        if(!Fisica||!Salvar(Fisica))return false;
        Ajustado=true;
    }
    if(Ajustado&&!Salvar(M))return false;
    auto* RTG=Abrir<UIKRetargeter>(Id,TEXT("RTG_"));
    if(!RTG)return false;
    auto* Orig=LoadObject<UAnimBlueprint>(nullptr,TEXT("/Game/Characters/Heroes/Mannequin/Animations/ABP_Mannequin_Retarget.ABP_Mannequin_Retarget"));
    if(!Orig)return false;
    auto* BP=Abrir<UAnimBlueprint>(Id,TEXT("ABP_CR_PersonagemIA_"));
    if(!BP)
    {
        BP=Cast<UAnimBlueprint>(FAssetToolsModule::GetModule().Get().DuplicateAsset(TEXT("ABP_CR_PersonagemIA_")+Id,Dir,Orig));
        if(!BP)return false;
        BP->TargetSkeleton=M->GetSkeleton();BP->SetPreviewMesh(M);
        TArray<UEdGraph*> Graphs;BP->GetAllGraphs(Graphs);
        int Total=0;
        for(auto* Graph:Graphs)for(UEdGraphNode* N:Graph->Nodes)
            if(auto* G=Cast<UAnimGraphNode_RetargetPoseFromMesh>(N))
            {
                auto* Prop=FindFProperty<FStructProperty>(G->GetClass(),TEXT("Node"));if(!Prop)return false;
                auto* Node=Prop->ContainerPtrToValuePtr<FAnimNode_RetargetPoseFromMesh>(G);
                Node->IKRetargeterAsset=RTG;
                Node->RetargetFrom=ERetargetSourceMode::ParentSkeletalMeshComponent;
                ++Total;
            }
        if(Total!=1)return false;
        FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(BP);
        FKismetEditorUtilities::CompileBlueprint(BP);
        if(!BP->GeneratedClass||BP->Status==BS_Error||!Salvar(BP))return false;
    }
    const auto& Ref=M->GetRefSkeleton();
    TArray<FTransform> Pose;
    for(int B=0;B<Ref.GetRawBoneNum();B++)
    {
        auto T=Ref.GetRefBonePose()[B];if(B)T*=Pose[Ref.GetParentIndex(B)];Pose.Add(T);
    }
    for(const TCHAR* Osso:{TEXT("root"),TEXT("head"),TEXT("hand_l"),TEXT("foot_r"),TEXT("pelvis"),TEXT("index_01_r")})
        if(Ref.FindBoneIndex(FName(Osso))==INDEX_NONE){UE_LOG(LogTemp,Display,TEXT("CR_IA ausente %s em %s"),Osso,*Id);return false;}
    UE_LOG(LogTemp,Display,TEXT("CR_IA ABP %s bones=%d mao=%s cabeca=%s LOD=%d fisica=%d"),*Id,Ref.GetRawBoneNum(),
        *Pose[Ref.FindBoneIndex(TEXT("hand_l"))].GetLocation().ToCompactString(),*Pose[Ref.FindBoneIndex(TEXT("head"))].GetLocation().ToCompactString(),M->GetLODNum(),M->GetPhysicsAsset()!=nullptr);
    return BP->GeneratedClass&&BP->TargetSkeleton==M->GetSkeleton();
}
static bool Niveis(int I,USkeletalMesh* M)
{
    const FString Id=Itens[I];
    auto* MI=Abrir<UMaterialInterface>(Id,TEXT("MI_IA_"));
    if(!MI || !M->GetPhysicsAsset() || M->GetMaterials().Num()!=1)return false;
    M->Modify();M->GetMaterials()[0].MaterialInterface=MI;
    if(M->GetLODNum()<4&&!USkeletalMeshEditorSubsystem::RegenerateLOD(M,4,false,false))return false;
    const float Pct[]={1,.5f,.25f,.12f};
    const float Tela[]={1,.24f,.106f,.045f};
    for(int N=1;N<4;N++)
    {
        auto* Info=M->GetLODInfo(N);
        if(!Info)return false;
        Info->ScreenSize.Default=Tela[N];
        auto& R=Info->ReductionSettings;
        R.TerminationCriterion=SMTC_NumOfTriangles;R.ReductionMethod=SMOT_NumOfTriangles;
        R.NumOfTrianglesPercentage=Pct[N];R.BaseLOD=0;R.MaxBonesPerVertex=4;
    }
    if(!USkeletalMeshEditorSubsystem::RegenerateLOD(M,4,true,false))return false;
    M->PostEditChange();
    TArray<USkinnedAsset*> Lista={M};FSkinnedAssetCompilingManager::Get().FinishCompilation(Lista);
    auto& L=M->GetImportedModel()->LODModels;
    if(L.Num()!=4||L[0].NumTexCoords<1||L[0].NumVertices==0)return false;
    for(int N=0;N<4;N++)
    {
        auto Tris=L[N].IndexBuffer.Num()/3;
        UE_LOG(LogTemp,Display,TEXT("CR_IA LOD %s %d %d triangles alvo=%.0f fisica=%d"),*Id,N,Tris,Pct[N]*100,M->GetPhysicsAsset()->SkeletalBodySetups.Num());
        if(Tris>20000||Tris<100||FMath::Abs(Tris/float(L[0].IndexBuffer.Num()/3)-Pct[N])>.075f)return false;
    }
    return Salvar(M);
}
static bool Definir(int I,USkeletalMesh* M)
{
    const FString Id=Itens[I];
    auto* BP=Abrir<UAnimBlueprint>(Id,TEXT("ABP_CR_PersonagemIA_"));if(!BP)return false;
    auto* D=Abrir<UCRSkinDefinition>(Id,TEXT("DA_CR_Personagem_"));
    if(!D)
    {
        FString Nome=TEXT("DA_CR_Personagem_")+Id;
        auto* P=CreatePackage(*(TEXT("/CalmonRoyale/IA/")+Id+TEXT("/")+Nome));P->FullyLoad();
        D=NewObject<UCRSkinDefinition>(P,*Nome,RF_Public|RF_Standalone|RF_Transactional);
        FAssetRegistryModule::AssetCreated(D);
        D->Nome=FText::FromString(Nomes[I]);D->CorpoInteiro=M;D->AnimBP=BP->GeneratedClass;D->Altura=Alturas[I];
        D->Raridade=ECRRaridadeTraje(Raros[I]);
        D->Pecas.Add(TEXT("Colete"),I==0?TEXT("Gratuito"):I<4?TEXT("Personagem"):TEXT("Skin"));
        if(!Salvar(D))return false;
    }
    return D->CorpoInteiro==M&&D->AnimBP!=nullptr;
}
bool Preparar(int Fase)
{
    int N=0;
    for(int I=0;I<9;I++)
    {
        const FString Id=Itens[I];
        if(!FPackageName::DoesPackageExist(TEXT("/CalmonRoyale/IA/")+Id+TEXT("/SK_IA_")+Id))continue;
        auto* M=Abrir<USkeletalMesh>(Id,TEXT("SK_IA_"));
        if(!M)return false;
        UE_LOG(LogTemp,Display,TEXT("CR_IA etapa=%d modelo=%s"),Fase,*Id);
        if(Fase==2 && !CriarABP(I,M))return false;
        if(Fase==3 && !Niveis(I,M))return false;
        if(Fase==4 && !Definir(I,M))return false;
        ++N;
    }
    return N>=6;
}
}
#endif

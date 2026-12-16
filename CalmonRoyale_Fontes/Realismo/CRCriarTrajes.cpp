#if WITH_EDITOR
#include "CRTrajes.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/Skeleton.h"
#include "SkeletalMeshAttributes.h"
#include "SkinWeightsAttributesRef.h"
#include "Rendering/SkeletalMeshModel.h"
#include "Rendering/SkeletalMeshLODModel.h"
#include "SkinnedAssetCompiler.h"
#include "Materials/MaterialInterface.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
namespace CRModa
{
static bool Gravar(UObject* O)
{
    auto* Pkg=O->GetPackage();FAssetRegistryModule::AssetCreated(O);O->MarkPackageDirty();
    FSavePackageArgs Args;Args.TopLevelFlags=RF_Public|RF_Standalone;
    auto Arq=FPackageName::LongPackageNameToFilename(Pkg->GetName(),FPackageName::GetAssetPackageExtension());
    return UPackage::SavePackage(Pkg,O,*Arq,Args);
}
bool Montar()
{
    FString Dir=TEXT("/CalmonRoyale/Trajes/");
    auto* Pano=LoadObject<UMaterialInterface>(nullptr,TEXT("/CalmonRoyale/Arte/M_CR_Madeira.M_CR_Madeira"));
    auto* Metal=LoadObject<UMaterialInterface>(nullptr,TEXT("/CalmonRoyale/Arte/M_CR_Metal.M_CR_Metal"));
    if(!Pano||!Metal)return false;
    for(int I=0;I<8;I++)
    {
        FString Nome=FString::Printf(TEXT("SK_CR_%02d"),I);
        FString Skin=FString::Printf(TEXT("DA_CR_Traje_%02d"),I);
        FString S;TSharedPtr<FJsonObject> J;
        if(!FFileHelper::LoadFileToString(S,*(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Blender")/(Nome+TEXT(".json"))))||
            !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(S),J))return false;
        FString BN=TEXT("SKM_")+J->GetStringField(TEXT("corpo"));
        auto* Base=LoadObject<USkeletalMesh>(nullptr,*(TEXT("/Game/Characters/Heroes/Mannequin/Meshes/")+BN+TEXT(".")+BN));
        if(!Base)return false;
        const FString Versao=Nome+TEXT("_B");
        auto* P=CreatePackage(*(Dir+Versao));P->FullyLoad();
        auto* M=FindObject<USkeletalMesh>(P,*Versao);
        if(!M)
        {
            M=NewObject<USkeletalMesh>(P,*Versao,RF_Public|RF_Standalone|RF_Transactional);
            M->SetSkeleton(Base->GetSkeleton());
            M->SetRefSkeleton(Base->GetRefSkeleton());
            M->SetImportedBounds(Base->GetImportedBounds().ExpandBy(32.));
            auto& Ref=Base->GetRefSkeleton();
            TArray<FTransform> Espaco;
            for(int B=0;B<Ref.GetRawBoneNum();B++)
            {
                auto T=Ref.GetRefBonePose()[B];
                if(B)T*=Espaco[Ref.GetParentIndex(B)];
                Espaco.Add(T);
            }
            auto Mao=Espaco[Ref.FindBoneIndex(TEXT("hand_l"))].GetLocation();
            UE_LOG(LogTemp,Display,TEXT("CR_ROUPA %s mao esquerda %s"),*Nome,*Mao.ToCompactString());
            auto& L=M->AddLODInfo();
            L.BuildSettings.bRecomputeNormals=true;L.BuildSettings.bRecomputeTangents=true;L.BuildSettings.bUseMikkTSpace=false;
            L.BuildSettings.bRemoveDegenerates=true;
            auto* Import=M->GetImportedModel();
            if(!Import->LODModels.Num())Import->LODModels.Add(new FSkeletalMeshLODModel());
            M->CalculateInvRefMatrices();
            FMeshDescription Desc;FSkeletalMeshAttributes At(Desc);At.Register();
            auto Nomes=At.GetBoneNames();auto Pais=At.GetBoneParentIndices();auto Ossos=At.GetBonePoses();
            for(int B=0;B<Ref.GetRawBoneNum();B++)
            {
                FBoneID Id=At.CreateBone();Nomes[Id]=Ref.GetBoneName(B);Pais[Id]=Ref.GetParentIndex(B);Ossos[Id]=Ref.GetRefBonePose()[B];
            }
            auto Pos=At.GetVertexPositions();auto Uv=At.GetVertexInstanceUVs();Uv.SetNumChannels(1);
            auto Slots=At.GetPolygonGroupMaterialSlotNames();
            auto Pesos=At.GetVertexSkinWeights();
            TArray<FPolygonGroupID> Grupos;
            for(int K=0;K<6;K++)
            {
                auto Id=Desc.CreatePolygonGroup();Grupos.Add(Id);
                FName Slot(*FString::Printf(TEXT("Cor_%d"),K));Slots[Id]=Slot;
                M->GetMaterials().Emplace(K==5?Metal:Pano,Slot,Slot);
            }
            TArray<FVertexID> Vert;
            for(auto& V:J->GetArrayField(TEXT("v")))
            {
                auto& A=V->AsArray();auto Id=Desc.CreateVertex();Vert.Add(Id);
                FVector3f Pt(A[0]->AsNumber(),A[1]->AsNumber(),A[2]->AsNumber());
                if(FMath::Abs(Mao.X)<FMath::Abs(Mao.Y))Pt=FVector3f(Pt.Y,-Pt.X,Pt.Z);
                Pos[Id]=Pt;
                TArray<UE::AnimationCore::FBoneWeight> Lista;
                for(auto& W:A[3]->AsArray())
                {
                    auto& Par=W->AsArray();
                    int Bone=Ref.FindBoneIndex(FName(*Par[0]->AsString()));
                    if(Bone>=0)Lista.Emplace(Bone,float(Par[1]->AsNumber()));
                }
                if(Lista.IsEmpty())return false;
                Pesos.Set(Id,MakeArrayView(Lista));
            }
            for(auto& V:J->GetArrayField(TEXT("f")))
            {
                auto& T=V->AsArray();TArray<FVertexInstanceID> Tri;
                for(int K=1;K<=3;K++)
                {
                    auto Id=Vert[int(T[K]->AsNumber())];auto Vi=Desc.CreateVertexInstance(Id);Tri.Add(Vi);
                    auto Q=Pos[Id];Uv.Set(Vi,0,FVector2f((Q.X+Q.Y*.38f)*.01f,-Q.Z*.01f));
                }
                Desc.CreateTriangle(Grupos[int(T[0]->AsNumber())],Tri);
            }
            M->CreateMeshDescription(0,MoveTemp(Desc));
            if(!M->CommitMeshDescription(0))return false;
            M->PostEditChange();
            TArray<USkinnedAsset*> ListaFim={M};FSkinnedAssetCompilingManager::Get().FinishCompilation(ListaFim);
            if(!M->GetLODNum()||M->GetImportedModel()->LODModels[0].Sections.IsEmpty())return false;
            if(!Gravar(M))return false;
        }
        auto* PK=CreatePackage(*(Dir+Skin));PK->FullyLoad();
        if(auto* Existente=FindObject<UCRSkinDefinition>(PK,*Skin))
        {
            if(Existente->Conjunto==M)continue;
            Existente->Modify();Existente->Conjunto=M;
            FSavePackageArgs Args;Args.TopLevelFlags=RF_Public|RF_Standalone;
            auto Arq=FPackageName::LongPackageNameToFilename(PK->GetName(),FPackageName::GetAssetPackageExtension());
            if(!UPackage::SavePackage(PK,Existente,*Arq,Args))return false;
            UE_LOG(LogTemp,Display,TEXT("CR_ROUPA atualizado %s"),*Skin);continue;
        }
        auto* DA=NewObject<UCRSkinDefinition>(PK,*Skin,RF_Public|RF_Standalone|RF_Transactional);
        DA->Nome=FText::FromString(J->GetStringField(TEXT("titulo")));
        DA->Corpo=Base;DA->Conjunto=M;DA->Raridade=ECRRaridadeTraje(int(J->GetNumberField(TEXT("raridade"))));
        const TCHAR* Chaves[]={TEXT("Chapeu"),TEXT("Colete"),TEXT("Calca"),TEXT("Botas"),TEXT("Mochila")};
        for(int K=0;K<5;K++)DA->Pecas.Add(FName(Chaves[K]),J->GetArrayField(TEXT("pecas"))[K]->AsString());
        for(auto& H:J->GetArrayField(TEXT("cores")))
        {
            DA->Materiais.Add(DA->Cores.Num()==5?Metal:Pano);
            DA->Cores.Add(FLinearColor::FromSRGBColor(FColor::FromHex(H->AsString())));
        }
        if(!Gravar(DA))return false;
        UE_LOG(LogTemp,Display,TEXT("CR_ROUPA salvo %s %s partes=%d materiais=%d"),*Skin,*DA->Nome.ToString(),DA->Pecas.Num(),DA->Materiais.Num());
    }
    return true;
}
}
#endif

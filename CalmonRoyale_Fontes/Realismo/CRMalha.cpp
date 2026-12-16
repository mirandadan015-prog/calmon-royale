#if WITH_EDITOR
#include "Engine/StaticMesh.h"
#include "StaticMeshAttributes.h"
#include "MeshDescription.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#include "Materials/MaterialInterface.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "StaticMeshCompiler.h"
namespace CRRealismo
{
bool Importar(const FString& Fonte, const FString& Pasta, bool Nanite)
{
    FString Texto;
    TSharedPtr<FJsonObject> Json;
    if(!FFileHelper::LoadFileToString(Texto,*(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Blender")/Fonte)) ||
        !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texto),Json)) return false;
    auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if(!Base || !Json.IsValid())return false;
    for(const auto& Par:Json->Values)
    {
        const FString Nome=FString(TEXT("SM_CR_"))+*Par.Key;
        const FString Caminho=TEXT("/CalmonRoyale/")+Pasta+TEXT("/")+Nome;
        const auto& Lods=Par.Value->AsArray();
        if(Lods.Num()!=3 || Nome.Contains(TEXT("/")) || Nome.Contains(TEXT(".")))return false;
        auto* Pkg=CreatePackage(*Caminho);
        Pkg->FullyLoad();
        auto* Mesh=FindObject<UStaticMesh>(Pkg,*Nome);
        if(Mesh){UE_LOG(LogTemp,Display,TEXT("CR_R2 já existe %s"),*Nome);continue;}
        Mesh=NewObject<UStaticMesh>(Pkg,*Nome,RF_Public|RF_Standalone|RF_Transactional);
        Mesh->InitResources();
        Mesh->GetNaniteSettings().bEnabled=Nanite;
        TArray<FStaticMaterial> Slots;
        for(int J=0;J<7;J++)
        {
            FName Label(*FString::Printf(TEXT("Cor_%d"),J));
            Slots.Emplace(Base,Label,Label);
        }
        Mesh->SetStaticMaterials(Slots);
        Mesh->SetNumSourceModels(3);
        for(int L=0;L<3;L++)
        {
            auto Obj=Lods[L]->AsObject();
            auto& S=Mesh->GetSourceModel(L);
            S.BuildSettings.bRecomputeNormals=true;
            S.BuildSettings.bRecomputeTangents=true;
            S.BuildSettings.bGenerateLightmapUVs=false;
            S.BuildSettings.bUseMikkTSpace=false;
            S.ReductionSettings.PercentTriangles=1;
            S.ReductionSettings.BaseLODModel=L;
            FMeshDescription Desc;
            FStaticMeshAttributes Attr(Desc);Attr.Register();
            auto Pos=Attr.GetVertexPositions();
            auto Uvs=Attr.GetVertexInstanceUVs();Uvs.SetNumChannels(1);
            auto SlotsN=Attr.GetPolygonGroupMaterialSlotNames();
            TArray<FPolygonGroupID> Groups;
            for(int J=0;J<7;J++)
            {
                auto Grupo=Desc.CreatePolygonGroup(); Groups.Add(Grupo);
                SlotsN[Grupo]=Slots[J].MaterialSlotName;
            }
            TArray<FVertexID> Verts;
            for(auto& V:Obj->GetArrayField(TEXT("v")))
            {
                const auto& XYZ=V->AsArray();auto Id=Desc.CreateVertex();Verts.Add(Id);
                Pos[Id]=FVector3f(XYZ[0]->AsNumber(),XYZ[1]->AsNumber(),XYZ[2]->AsNumber());
            }
            for(auto& T:Obj->GetArrayField(TEXT("f")))
            {
                const auto& Face=T->AsArray();
                int I=Face[0]->AsNumber();
                if(!Groups.IsValidIndex(I))return false;
                TArray<FVertexInstanceID> Tri;
                for(int K=1;K<4;K++)
                {
                    int N=Face[K]->AsNumber();if(!Verts.IsValidIndex(N))return false;
                    auto Id=Desc.CreateVertexInstance(Verts[N]);Tri.Add(Id);
                    auto Q=Pos[Verts[N]];
                    Uvs.Set(Id,0,FVector2f(Q.X+Q.Y*.37f,Q.Z+Q.Y*.72f)*.01f);
                }
                Desc.CreateTriangle(Groups[I],Tri);
            }
            for(auto Edge:Desc.Edges().GetElementIDs())Attr.GetEdgeHardnesses()[Edge]=true;
            Mesh->CreateMeshDescription(L,MoveTemp(Desc));Mesh->CommitMeshDescription(L);
        }
        Mesh->Build(true);
        FStaticMeshCompilingManager::Get().FinishCompilation({Mesh});
        Mesh->CreateBodySetup();
        Mesh->PostEditChange();
        FStaticMeshCompilingManager::Get().FinishCompilation({Mesh});
        FAssetRegistryModule::AssetCreated(Mesh);
        Mesh->MarkPackageDirty();
        FSavePackageArgs Args;
        Args.TopLevelFlags=RF_Public|RF_Standalone;
        FString Arquivo=FPackageName::LongPackageNameToFilename(Caminho,FPackageName::GetAssetPackageExtension());
        if(!UPackage::SavePackage(Pkg,Mesh,*Arquivo,Args))return false;
        UE_LOG(LogTemp,Display,TEXT("CR_R2 %s LOD=%d Nanite=%d"),*Nome,Mesh->GetNumLODs(),int(Mesh->GetNaniteSettings().bEnabled));
        if (!Nanite && Mesh->GetNumLODs()!=3)return false;
    }
    return true;
}
}
#endif

#if WITH_EDITOR
#include "CRZona.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Equipment/LyraPickupDefinition.h"
#include "GameplayEffect.h"
#include "Misc/FileHelper.h"
#include "Editor.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Subsystems/EditorAssetSubsystem.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "WorldPartition/WorldPartition.h"
#include "WorldPartition/WorldPartitionHelpers.h"
#include "WorldPartition/WorldPartitionHandle.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Materials/Material.h"
#include "Materials/MaterialExpressionVectorParameter.h"
#include "Materials/MaterialExpressionTextureCoordinate.h"
#include "Materials/MaterialExpressionCustom.h"
#include "Materials/MaterialExpressionVertexColor.h"

namespace CRTeste
{
bool PrepararItens()
{
    auto* T=LoadObject<UCRTerritorio>(nullptr,TEXT("/CalmonRoyale/Experiences/DA_CRTerritorio.DA_CRTerritorio"));
    if (!T) return false;
    if (T->Locais.Num() && T->Definicoes.Num()==4 && T->Cura && T->Aura &&
        T->PisosVerificados.Num()==3*T->Pisos.Num() && T->LocaisVerificados.Num()==6*T->Locais.Num()) return true;
    const FString CaminhoMat=TEXT("/CalmonRoyale/Materials/M_CRAura");
    auto* A=GEditor->GetEditorSubsystem<UEditorAssetSubsystem>();
    if (A->DoesAssetExist(CaminhoMat)) T->Aura=Cast<UMaterial>(A->LoadAsset(CaminhoMat));
    else
    {
        auto* Mat=NewObject<UMaterial>(CreatePackage(*CaminhoMat),TEXT("M_CRAura"),RF_Standalone|RF_Public);
        Mat->SetShadingModel(MSM_Unlit);
        Mat->BlendMode=BLEND_Additive;
        Mat->TwoSided=true;
        Mat->SetMaterialUsage(MATUSAGE_InstancedStaticMeshes);
        auto* Tint=NewObject<UMaterialExpressionVectorParameter>(Mat);
        Tint->ParameterName=TEXT("Cor");
        Tint->DefaultValue=FLinearColor::White;
        auto* UV=NewObject<UMaterialExpressionTextureCoordinate>(Mat);
        auto* Anel=NewObject<UMaterialExpressionCustom>(Mat);
        Anel->OutputType=CMOT_Float1;
        Anel->Inputs.SetNum(1);
        Anel->Inputs[0].InputName=TEXT("Coord");
        UV->ConnectExpression(&Anel->Inputs[0].Input,0);
        Anel->Code=TEXT("return saturate(1.0-abs(length(Coord-0.5)-0.34)*8.0);");
        auto& Expr=Mat->GetExpressionCollection();
        Expr.AddExpression(Tint);
        Expr.AddExpression(UV);
        Expr.AddExpression(Anel);
        Tint->ConnectExpression(&Mat->GetEditorOnlyData()->EmissiveColor,0);
        Anel->ConnectExpression(&Mat->GetEditorOnlyData()->Opacity,0);
        FAssetRegistryModule::AssetCreated(Mat);
        Mat->PostEditChange();
        Mat->MarkPackageDirty();
        if (!A->SaveLoadedAsset(Mat,false)) return false;
        T->Aura=Mat;
    }
    FString Texto;
    TSharedPtr<FJsonObject> Geo;
    if (!FFileHelper::LoadFileToString(Texto,*(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/MiguelCalmon_dados.json"))) ||
        !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texto),Geo)) return false;
    T->Modify();
    T->Locais.Reset();
    for (const auto& Valor:Geo->GetArrayField(TEXT("pontos")))
    {
        auto P=Valor->AsObject();
        FString Tipo=P->GetStringField(TEXT("tipo"));
        if (Tipo!=TEXT("marketplace") && Tipo!=TEXT("stadium") && Tipo!=TEXT("square") && Tipo!=TEXT("park")) continue;
        const auto& XY=P->GetArrayField(TEXT("xy_m"));
        T->Locais.Add(FVector(XY[0]->AsNumber()*100,XY[1]->AsNumber()*100,(P->GetNumberField(TEXT("altitude_m"))-601.9)*100));
    }
    UWorld* Mundo=GEditor->GetEditorWorldContext().World();
    if (!Mundo || !Mundo->GetWorldPartition()) return false;
    TArray<FWorldPartitionReference> Referencias;
    FWorldPartitionHelpers::ForEachActorDescInstance<>(Mundo->GetWorldPartition(),[&](const FWorldPartitionActorDescInstance* D)
    {
        if (D->GetTags().Contains(TEXT("CalmonCidade")) || D->GetNativeClass().ToString().Contains(TEXT("Landscape")))
            Referencias.Emplace(D->GetContainerInstance(),D->GetGuid());
        return true;
    });
    int Confirmados=0;
    auto Piso=[&](FVector Pos,double Extensao)
    {
        const FVector D(0,0,Extensao);
        FHitResult H;
        if (Mundo->LineTraceSingleByObjectType(H,Pos+D,Pos-D,FCollisionObjectQueryParams(ECC_WorldStatic)))
        {
            ++Confirmados;
            return H.ImpactPoint+FVector(0,0,3);
        }
        return FVector::ZeroVector;
    };
    T->PisosVerificados.Reset();
    for (const FVector& P:T->Pisos)
        for (double X:{0.,90.,-90.}) T->PisosVerificados.Add(Piso(P+FVector(X,0,0),105));
    T->LocaisVerificados.Reset();
    for (const FVector& P:T->Locais)
        for (int J=0;J<6;++J)
        {
            const double Angulo=J*PI/3;
            T->LocaisVerificados.Add(Piso(P+FVector(FMath::Cos(Angulo)*420,FMath::Sin(Angulo)*420,0),1800));
        }
    UE_LOG(LogTemp,Display,TEXT("CR_LOOT pisos verificados por trace=%d/%d"),Confirmados,T->PisosVerificados.Num()+T->LocaisVerificados.Num());
    if (!Confirmados) return false;
    Referencias.Reset();
    T->Definicoes.Reset();
    for (const TCHAR* Nome:{TEXT("Pistol"),TEXT("Rifle"),TEXT("Shotgun"),TEXT("Heal_Small")})
    {
        const FString Caminho=FCString::Strcmp(Nome,TEXT("Heal_Small"))==0?TEXT("/ShooterCore/Items/HealthPickup"):
            FString::Printf(TEXT("/ShooterCore/Weapons/%s"),Nome);
        auto* Def=LoadObject<ULyraPickupDefinition>(nullptr,*FString::Printf(TEXT("%s/WeaponPickupData_%s.WeaponPickupData_%s"),*Caminho,Nome,Nome));
        if (!Def || !Def->DisplayMesh) return false;
        T->Definicoes.Add(Def);
    }
    T->Cura=LoadClass<UGameplayEffect>(nullptr,TEXT("/ShooterCore/Items/HealthPickup/GE_InstantHeal_Part.GE_InstantHeal_Part_C"));
    UE_LOG(LogTemp,Display,TEXT("CR_LOOT JSON pontos=%d definicoes=%d cura=%d"),T->Locais.Num(),T->Definicoes.Num(),T->Cura!=nullptr);
    if (!T->Cura || T->Locais.IsEmpty()) return false;
    T->MarkPackageDirty();
    return GEditor->GetEditorSubsystem<UEditorAssetSubsystem>()->SaveLoadedAsset(T,false);
}

bool Catalogar()
{
    auto* Assets=GEditor->GetEditorSubsystem<UEditorAssetSubsystem>();
    const FString Nome=TEXT("/CalmonRoyale/Experiences/DA_CRTerritorio");
    if (Assets->DoesAssetExist(Nome)) return true;
    auto* WP=GEditor->GetEditorWorldContext().World()->GetWorldPartition();
    if (!WP) return false;
    auto* Terreno=NewObject<UCRTerritorio>(CreatePackage(*Nome),TEXT("DA_CRTerritorio"),RF_Standalone|RF_Public);
    int32 Total=0,Abertas=0,Grupos=0;
    TMap<FIntPoint,FVector> Bases;
    TSet<FIntPoint> Tetos;
    FWorldPartitionHelpers::ForEachActorDescInstance<>(WP,[&](const FWorldPartitionActorDescInstance* Desc)
    {
        if (!Desc->GetTags().Contains(TEXT("CC_E30"))) return true;
        FWorldPartitionReference Ler(Desc->GetContainerInstance(),Desc->GetGuid());
        AActor* A=Desc->GetActor();
        if (!A || !A->ActorHasTag(TEXT("CalmonCidade"))) return true;
        ++Grupos;
        for (FName Tag:A->Tags)
        {
            FString S=Tag.ToString();
            if (S.RemoveFromStart(TEXT("CC_R_casas_"))) Total=FCString::Atoi(*S);
            if (S.RemoveFromStart(TEXT("CC_R_acessiveis_"))) Abertas=FCString::Atoi(*S);
        }
        TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Conjuntos(A);
        for (auto* C:Conjuntos)
        {
            if (!C->GetStaticMesh()) continue;
            const FVector Unidade=C->GetStaticMesh()->GetBoundingBox().GetSize();
            for (int32 I=0;I<C->GetInstanceCount();++I)
            {
                FTransform T;
                if (!C->GetInstanceTransform(I,T,true)) continue;
                const FVector D=Unidade*T.GetScale3D().GetAbs();
                if (D.X<250 || D.Y<250) continue;
                const FVector P=T.GetLocation();
                FIntPoint Chave(FMath::RoundToInt(P.X),FMath::RoundToInt(P.Y));
                // Casas fechadas têm corpo único. Nas abertas, a base e a laje de
                // 18 cm são concêntricas. Telhas e platibandas não contam como lotes.
                if (FMath::Abs(D.Z-18)<.1) Tetos.Add(Chave);
                if (D.Z>=29.9) Bases.Add(Chave,P+FVector(0,0,D.Z*.5));
            }
        }
        return true;
    });
    for (const auto& Par:Bases)
    {
        Terreno->Casas.Add(FVector2D(Par.Value));
        if (Tetos.Contains(Par.Key)) Terreno->Pisos.Add(Par.Value);
    }
    UE_LOG(LogTemp,Display,TEXT("CR_CIDADE CC_E30=%d casas=%d/%d acessiveis=%d/%d"),Grupos,Terreno->Casas.Num(),Total,Terreno->Pisos.Num(),Abertas);
    if (!Grupos || !Total || Total!=Terreno->Casas.Num() || !Abertas || Abertas!=Terreno->Pisos.Num()) return false;
    const FString NomeMat=TEXT("/CalmonRoyale/Materials/M_CRBrilho");
    auto* Mat=Cast<UMaterial>(Assets->DoesAssetExist(NomeMat)?Assets->LoadAsset(NomeMat):nullptr);
    if (!Mat)
    {
        Mat=NewObject<UMaterial>(CreatePackage(*NomeMat),TEXT("M_CRBrilho"),RF_Standalone|RF_Public);
        Mat->BlendMode=BLEND_Additive;
        Mat->TwoSided=true;
        Mat->SetShadingModel(MSM_Unlit);
        auto* Cores=NewObject<UMaterialExpressionVertexColor>(Mat);
        Cores->MaterialExpressionEditorX=-360;
        Mat->GetExpressionCollection().AddExpression(Cores);
        Cores->ConnectExpression(&Mat->GetEditorOnlyData()->EmissiveColor,0);
        Cores->ConnectExpression(&Mat->GetEditorOnlyData()->Opacity,4);
        FAssetRegistryModule::AssetCreated(Mat);
        Mat->PostEditChange();
        Mat->MarkPackageDirty();
        if (!Assets->SaveLoadedAsset(Mat,false)) return false;
    }
    Terreno->Parede=Mat;
    FAssetRegistryModule::AssetCreated(Terreno);
    Terreno->MarkPackageDirty();
    return Assets->SaveLoadedAsset(Terreno,false);
}
}
#endif

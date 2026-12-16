#if WITH_EDITOR
#include "PCGDataAsset.h"
#include "Data/PCGPointArrayData.h"
#include "Utils/PCGValueRange.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
namespace CRCidade
{
bool PontosPCG()
{
    FString Dados;
    TArray<TSharedPtr<FJsonValue>> Lista;
    if(!FFileHelper::LoadFileToString(Dados,*(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Realismo/V2/vegetacao.json"))) ||
       !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Dados),Lista) || Lista.Num()!=2119)return false;
    FString Caminho=TEXT("/CalmonRoyale/Cidade/V2/PCG_Caatinga");
    auto* Pacote=CreatePackage(*Caminho);Pacote->FullyLoad();
    if(FindObject<UPCGDataAsset>(Pacote,TEXT("PCG_Caatinga")))return false;
    auto* Asset=NewObject<UPCGDataAsset>(Pacote,TEXT("PCG_Caatinga"),RF_Public|RF_Standalone);
    auto* Pontos=NewObject<UPCGPointArrayData>(Asset,TEXT("WorldCover"));
    Pontos->SetNumPoints(Lista.Num());
    auto Pos=Pontos->GetTransformValueRange();
    auto Peso=Pontos->GetDensityValueRange();
    auto Chave=Pontos->GetSeedValueRange();
    for(int32 I=0;I<Lista.Num();++I)
    {
        const auto& A=Lista[I]->AsArray();
        const int Tipo=(int)A[3]->AsNumber();
        const FVector Centro(A[0]->AsNumber()*100,A[1]->AsNumber()*100,A[2]->AsNumber()*100);
        Pos[I]=FTransform(FRotator(0,A[4]->AsNumber(),0),Centro,FVector(A[5]->AsNumber()));
        Peso[I]=Tipo==10?1.f:Tipo==20?.85f:Tipo==30?.66f:.46f;
        Chave[I]=100000*Tipo+I;
    }
    auto& D=Asset->Data.TaggedData.Emplace_GetRef();
    D.Data=Pontos;D.Pin=TEXT("Out");D.Tags.Add(TEXT("WorldCover_2021"));
    FAssetRegistryModule::AssetCreated(Asset);
    Asset->MarkPackageDirty();
    FSavePackageArgs Args;Args.TopLevelFlags=RF_Public|RF_Standalone;
    auto Arq=FPackageName::LongPackageNameToFilename(Caminho,FPackageName::GetAssetPackageExtension());
    if(!UPackage::SavePackage(Pacote,Asset,*Arq,Args))return false;
    UE_LOG(LogTemp,Display,TEXT("CR_CIDADE pontos PCG=%d"),Pontos->GetNumPoints());
    return true;
}
}
#endif

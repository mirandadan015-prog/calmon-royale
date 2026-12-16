#if WITH_EDITOR
#include "PCGDataAsset.h"
#include "Data/PCGPointArrayData.h"
#include "Utils/PCGValueRange.h"
#include "Materials/MaterialInstanceConstant.h"
namespace CRCidade
{
static UMaterialInterface* Material(const FString& Tipo,const FString& Hex=TEXT(""))
{
    const FString Base=TEXT("M_CR_")+Tipo;
    auto* M=LoadObject<UMaterialInterface>(nullptr,*(TEXT("/CalmonRoyale/Arte/")+Base+TEXT(".")+Base));
    if(!M||Hex.IsEmpty())return M;
    const FString Nome=TEXT("MI_CR_")+Tipo+TEXT("_")+Hex;
    FString NomePkg=TEXT("/CalmonRoyale/Arte/Cores/")+Nome;
    auto* P=CreatePackage(*NomePkg);P->FullyLoad();
    if(auto* Ant=FindObject<UMaterialInstanceConstant>(P,*Nome))return Ant;
    auto* I=NewObject<UMaterialInstanceConstant>(P,*Nome,RF_Public|RF_Standalone);
    I->SetParentEditorOnly(M);
    FLinearColor Cor=FLinearColor::FromSRGBColor(FColor::FromHex(Hex));
    if(Tipo==TEXT("Reboco")){Cor*=1.16f;Cor.A=1;}
    I->SetVectorParameterValueEditorOnly(FMaterialParameterInfo(TEXT("Tinta")),Cor);
    I->PostEditChange();FAssetRegistryModule::AssetCreated(I);
    return Salvar(I)?I:nullptr;
}
struct FKit
{
    FString Nome;
    FIntPoint Cel;
    int32 Fim=85;
    TArray<FTransform> Ts;
};
bool Arte(UWorld* W)
{
    auto* WP=W->GetWorldPartition();
    auto* L=Camada(TEXT("Cidade_V2"));
    if(!WP||!L)return false;
    TArray<FWorldPartitionReference> Refs;
    TArray<AActor*> Casas;
    int Exist=0;
    FWorldPartitionHelpers::ForEachActorDescInstance<>(WP,[&](const FWorldPartitionActorDescInstance* D)
    {
        if(D->GetTags().Contains(TEXT("DetalhesCR")))++Exist;
        if(D->GetTags().Contains(TEXT("CalmonV2")) && D->GetTags().Contains(TEXT("Casas")))
        {
            Refs.Emplace(D->GetContainerInstance(),D->GetGuid());
            if(auto* A=D->GetActor())Casas.Add(A);
        }
        return true;
    });
    UE_LOG(LogTemp,Display,TEXT("CR_ARTE celulas residenciais=%d existentes=%d"),Casas.Num(),Exist);
    if(Casas.Num()!=57||Exist)return false;
    TArray<UPackage*> Pacotes;
    TMap<FString,UMaterialInterface*> Cores;
    int Tintas=0;
    for(AActor* A:Casas)
    {
        A->Modify();
        TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Cs(A);
        for(auto* C:Cs)
        {
            auto* Ant=C->GetMaterial(0);
            if(!Ant)continue;
            auto Nome=Ant->GetName();
            auto Hex=Nome.Right(6);
            FString Tipo=Nome.Contains(TEXT("telha"))?TEXT("Telha"):TEXT("Reboco");
            if(Hex==TEXT("305E67")||Hex==TEXT("76452D"))Tipo=TEXT("Madeira");
            auto*& MI=Cores.FindOrAdd(Nome);
            if(!MI)MI=Material(Tipo,Tipo==TEXT("Telha")?TEXT(""):Hex);
            if(!MI)return false;
            C->Modify();C->SetMaterial(0,MI);
            C->SetNumCustomDataFloats(1);
            for(int I=0;I<C->GetInstanceCount();I++)
            {
                FTransform Tr;C->GetInstanceTransform(I,Tr,true);
                double Base=Tr.GetTranslation().Z-50*Tr.GetScale3D().Z;
                float V=.86f+.22f*FMath::Abs(FMath::Sin(float(Tr.GetLocation().X*.014+Tr.GetLocation().Y*.009)));
                if(Base<-6500)V*=.86f;
                C->SetCustomDataValue(I,0,V,false);Tintas++;
            }
            C->MarkRenderStateDirty();
        }
        A->MarkPackageDirty();Pacotes.AddUnique(A->GetPackage());
    }
    UE_LOG(LogTemp,Display,TEXT("CR_ARTE dados de cor=%d"),Tintas);
    if(Tintas<100000)return false;
    TMap<FString,FKit> Grupos;
    auto Inst=[&](const FString& Nome,const FTransform& T,int Dist)
    {
        auto P=T.GetLocation();
        FIntPoint Cel(FMath::FloorToInt(P.X/25200.),FMath::FloorToInt(P.Y/25200.));
        auto& G=Grupos.FindOrAdd(Cel.ToString()+Nome);
        G.Cel=Cel;G.Nome=Nome;G.Fim=Dist;G.Ts.Add(T);
    };
    TArray<FString> Linhas;
    if(!FFileHelper::LoadFileToStringArray(Linhas,*(FPaths::ProjectDir()/Dir/TEXT("rua.csv"))))return false;
    for(auto& Linha:Linhas)
    {
        TArray<FString> V;if(Linha.ParseIntoArray(V,TEXT(","),false)!=9)return false;
        auto D=[&](int J){return FCString::Atod(*V[J]);};
        Inst(V[0],FTransform(FRotator(0,D(4),0),FVector(D(1),D(2),D(3))*100,FVector(D(5),D(6),D(7))),int(D(8)));
    }
    auto* Fonte=LoadObject<UPCGDataAsset>(nullptr,TEXT("/CalmonRoyale/Cidade/V2/PCG_Caatinga.PCG_Caatinga"));
    if(!Fonte||Fonte->Data.TaggedData.IsEmpty())return false;
    auto* Pts=Cast<UPCGPointArrayData>(Fonte->Data.TaggedData[0].Data.Get());
    if(!Pts)return false;
    auto Poses=Pts->GetTransformsCopy();
    auto Seeds=Pts->GetConstSeedValueRange();auto Dens=Pts->GetConstDensityValueRange();
    int N=0;
    const TCHAR* Nomes[]={TEXT("Algaroba"),TEXT("Juazeiro"),TEXT("Umbu"),TEXT("Mandacaru"),TEXT("XiqueXique"),TEXT("Capim")};
    for(int I=0;I<Poses.Num();I++)
    {
        int32 Tipo=Seeds[I]/100000;
        FRandomStream Sorte(Seeds[I]+37);
        if(Sorte.FRand()>Dens[I])continue;
        int K=Tipo==10||Tipo==50?Sorte.RandRange(0,2):Tipo==20?Sorte.RandRange(2,4):5;
        Inst(Nomes[K],Poses[I],K<3?225:K==5?65:112);N++;
    }
    TMap<FIntPoint,AActor*> Setores;
    TMap<FString,UStaticMesh*> Malhas;
    int Qtd=0;
    for(auto& Par:Grupos)
    {
        auto& G=Par.Value;auto*& A=Setores.FindOrAdd(G.Cel);
        if(!A)A=Celula(W,G.Cel,L,TEXT("DetalhesCR"));
        if(!A)return false;
        const FString Nome=TEXT("SM_CR_")+G.Nome;
        auto*& M=Malhas.FindOrAdd(Nome);
        if(!M)M=LoadObject<UStaticMesh>(nullptr,*(TEXT("/CalmonRoyale/Kit/")+Nome+TEXT(".")+Nome));
        if(!M)return false;
        auto* C=Grupo(A,M,nullptr,G.Fim,false,G.Ts);
        const bool Planta=G.Nome==TEXT("Algaroba")||G.Nome==TEXT("Umbu")||G.Nome==TEXT("Juazeiro")||G.Nome==TEXT("Capim")||G.Nome==TEXT("Mandacaru")||G.Nome==TEXT("XiqueXique");
        const bool Porta=G.Nome==TEXT("Porta")||G.Nome==TEXT("Ferro");
        if(Porta){C->SetMobility(EComponentMobility::Movable);C->ComponentTags.Add(TEXT("PortaCalmon"));}
        const TCHAR* Lista[]={TEXT("D8C8AD"),TEXT("476135"),TEXT("90613E"),TEXT("202B34"),TEXT("688193"),TEXT("B55737"),TEXT("82964A")};
        for(int J=0;J<7;J++)
        {
            auto Slot=M->GetMaterialIndex(FName(*FString::Printf(TEXT("Cor_%d"),J)));
            if(Slot==INDEX_NONE)continue;
            FString Tipo=(Planta && (J==1||J==6||G.Nome==TEXT("Capim")))?TEXT("Folha"):J==4||J==3?TEXT("Metal"):TEXT("Madeira");
            FString Hex=G.Nome==TEXT("Caixa")?TEXT("246BA1"):Lista[J];
            auto*& MI=Cores.FindOrAdd(Tipo+Hex);
            if(!MI)MI=Material(Tipo,Hex);
            if(!MI)return false;
            C->SetMaterial(Slot,MI);
        }
        Qtd+=G.Ts.Num();Pacotes.AddUnique(A->GetPackage());
    }
    UE_LOG(LogTemp,Display,TEXT("CR_ARTE setores=%d objetos=%d vegetacao=%d"),Setores.Num(),Qtd,N);
    if(Qtd<10000||N<700)return false;
    return UEditorLoadingAndSavingUtils::SavePackages(Pacotes,false);
}
}
#endif

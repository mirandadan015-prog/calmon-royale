#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameFramework/Actor.h"
#include "CRPontos.generated.h"

USTRUCT(BlueprintType)
struct FCRLocal
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere,Category="Local") FString Nome;
    UPROPERTY(EditAnywhere,Category="Local") double Leste=0;
    UPROPERTY(EditAnywhere,Category="Local") double Norte=0;
    UPROPERTY(EditAnywhere,Category="Local") FString Confianca;
    UPROPERTY(VisibleAnywhere,Category="Local") float Altitude=0;
    FString Titulo() const
    {
        FString S=Nome.ToUpper();
        const FString Min=TEXT("áàâãéêíóôõúüç"),Mai=TEXT("ÁÀÂÃÉÊÍÓÔÕÚÜÇ");
        for(auto& Letra:S){int32 Id;if(Min.FindChar(Letra,Id))Letra=Mai[Id];}
        return S;
    }
    UPROPERTY() FVector2D Referencia=FVector2D(-90,550);
    FVector Origem() const {return FVector((Leste-Referencia.X)*100.,(Referencia.Y-Norte)*100.,0);}
};
USTRUCT()
struct FCRDeposito
{
    GENERATED_BODY()
    UPROPERTY() int32 Bairro=-1;
    UPROPERTY() FVector Local=FVector::ZeroVector;
    UPROPERTY() int32 Nivel=0;
};
UCLASS(BlueprintType)
class CALMONROYALERUNTIME_API UCRPontos : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditFixedSize,EditAnywhere,Category="Posicoes em metros",meta=(TitleProperty="Nome")) TArray<FCRLocal> Lugares;
    UPROPERTY() TArray<FCRDeposito> Itens;
    UPROPERTY() TArray<FCRLocal> Menores;
    UPROPERTY() TArray<FVector> Destinos;
    UPROPERTY() TObjectPtr<class UTexture2D> Carta;
    FVector Origem(int32 I)const{return Lugares.IsValidIndex(I)?Lugares[I].Origem():FVector::ZeroVector;}
    static UCRPontos* Dados();
    static bool Ativo(const UWorld* Mundo);
    class UCRTerritorio* Territorio(UWorld* Mundo);
};
UCLASS()
class CALMONROYALERUNTIME_API ACRBairro: public AActor
{
    GENERATED_BODY()
public:
    ACRBairro();
    UPROPERTY(VisibleAnywhere,Category="Calmon") TObjectPtr<UCRPontos> Plano;
    UPROPERTY(VisibleAnywhere,Category="Calmon") int32 Indice=-1;
    virtual void PreRegisterAllComponents() override;
};
#if WITH_EDITOR
namespace CRMapa { bool AtualizarVisual(UWorld*,int32); bool Montar(); bool Acabamento(UWorld* W); bool Campo(UWorld* W); }
#endif

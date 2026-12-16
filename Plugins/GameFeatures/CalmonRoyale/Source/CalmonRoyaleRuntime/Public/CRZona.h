#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CRConfigPartida.h"
#include "CRZona.generated.h"

UCLASS()
class UCRTerritorio : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(VisibleAnywhere) TArray<FVector2D> Casas;
    UPROPERTY(VisibleAnywhere) TArray<FVector> Pisos;
    UPROPERTY(VisibleAnywhere) TArray<FVector> Locais;
    UPROPERTY(VisibleAnywhere) TArray<FVector> PisosVerificados;
    UPROPERTY(VisibleAnywhere) TArray<FVector> LocaisVerificados;
    UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<class ULyraPickupDefinition>> Definicoes;
    UPROPERTY(VisibleAnywhere) TSubclassOf<class UGameplayEffect> Cura;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UMaterialInterface> Parede;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UMaterialInterface> Aura;
};

USTRUCT()
struct FCRCirculo
{
    GENERATED_BODY()
    UPROPERTY() FVector2D Centro=FVector2D::ZeroVector;
    UPROPERTY() float Raio=0;
};

UCLASS()
class ACRZona : public AActor
{
    GENERATED_BODY()
public:
    ACRZona();
    void BeginPlay() override;
    void Tick(float Delta) override;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    void Iniciar(UCRConfigPartida* Config);
    void Proxima();
    void AplicarDano();
    FCRCirculo Atual() const;
    double Agora() const;
    static FCRCirculo Escolher(FCRCirculo Origem,float NovoRaio,const TArray<FVector2D>& Casas,FRandomStream& Sorteio);
    UPROPERTY(Replicated) FCRCirculo De;
    UPROPERTY(Replicated) FCRCirculo Para;
    UPROPERTY(Replicated) double Inicio=0;
    UPROPERTY(Replicated) double Fim=0;
    UPROPERTY(Replicated) int32 Etapa=-1;
    UPROPERTY(Transient) TObjectPtr<UCRTerritorio> Territorio;
    UPROPERTY(Transient) TObjectPtr<UCRConfigPartida> Dados;
    UPROPERTY(VisibleAnywhere) TObjectPtr<class UProceduralMeshComponent> Malha;
private:
    FRandomStream Sorteio;
    double ProximoDano=0;
    void CriarParede();
};

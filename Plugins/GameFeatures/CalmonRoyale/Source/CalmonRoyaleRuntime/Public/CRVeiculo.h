#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ChaosVehicleWheel.h"
#include "CRVeiculo.generated.h"

UCLASS()
class UCRDianteira : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    UCRDianteira();
};
UCLASS()
class UCRTraseira : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    UCRTraseira();
};
UCLASS()
class ACRVeiculo : public APawn
{
    GENERATED_BODY()
public:
    ACRVeiculo();
    void BeginPlay() override;
    void Tick(float Delta) override;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    UPROPERTY(ReplicatedUsing=Visual) int32 Tipo=-1;
    UPROPERTY(ReplicatedUsing=Visual) float Vida=450;
    UPROPERTY(ReplicatedUsing=Ocupar) TArray<TObjectPtr<ACharacter>> Pessoas;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Casco;
    UPROPERTY() TObjectPtr<class UChaosWheeledVehicleMovementComponent> Rodar;
    UPROPERTY() TObjectPtr<class UAudioComponent> Motor;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Rodas;
    UFUNCTION() void Visual();
    UFUNCTION() void Ocupar();
    void Comando(float Frente,float Lado,bool Freio);
    bool Usar(ACharacter* P);
    void Ferir(float Dano);
    bool Moto()const{return Tipo==3;}
    float Giro=0,Angulo=0,Acelerador=0,UltimaOrdem=0;
    bool Explodiu=false,Freando=false;
    TArray<TWeakObjectPtr<ACharacter>> Anterior;
    static void Espalhar(UWorld* W);
    static ACRVeiculo* Atual(APawn* P);
};

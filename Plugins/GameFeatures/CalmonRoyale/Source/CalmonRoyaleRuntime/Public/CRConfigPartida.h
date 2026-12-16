#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CRConfigPartida.generated.h"

USTRUCT(BlueprintType)
struct FCRFaseZona
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Zona",meta=(ClampMin="0")) float Espera=90;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Zona",meta=(ClampMin="0.1")) float Fechamento=60;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Zona",meta=(ClampMin="0")) float RaioMetros=700;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Zona",meta=(ClampMin="0")) float DanoPorSegundo=2;
};

UCLASS(BlueprintType)
class CALMONROYALERUNTIME_API UCRConfigPartida : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Partida",meta=(ClampMin="2",ClampMax="200"))
    int32 Participantes=50;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Itens",meta=(ClampMin="0",ClampMax="1500")) int32 LimiteLoot=1500;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Itens",meta=(ClampMin="1",ClampMax="3")) int32 MaximoPorCasa=3;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Itens",meta=(ClampMin="1",ClampMax="12")) int32 PorPontoEspecial=6;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Itens",meta=(ClampMin="10",ClampMax="80")) float AlcanceVisualMetros=38;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Itens",meta=(ClampMin="1")) int32 ReservaMunicao=25;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Zona",meta=(ClampMin="1426")) float RaioInicialMetros=1450;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Zona") TArray<FCRFaseZona> FasesZona={
        {90,60,700,2},{60,45,400,4},{45,40,200,6},{30,30,80,9},{20,20,0,15}
    };
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Partida",meta=(ClampMin="2",ClampMax="200"))
    int32 ParticipantesPIE=30;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Bots",meta=(ClampMin="0")) float BuscaMinima=30;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Bots",meta=(ClampMin="0")) float BuscaMaxima=60;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Bots",meta=(ClampMin="1")) float DistanciaBuscaMetros=125;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Partida",meta=(ClampMin="1",Units="s"))
    float TempoSaguao=20.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Partida",meta=(ClampMin="3",Units="s"))
    float TempoResultado=10.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Partida")
    FVector PontoSaguao=FVector(115000,0,14500);
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Voo",meta=(ClampMin="1"))
    float AlturaAviao=900.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Voo",meta=(ClampMin="1"))
    float VelocidadeAviao=60.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Voo",meta=(ClampMin="1"))
    float TerminalLivre=50.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Voo",meta=(ClampMin="1"))
    float TerminalMergulho=70.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Voo",meta=(ClampMin="1"))
    float AbrirAcima=120.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Voo",meta=(ClampMin="1"))
    float VelocidadeVertical=6.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Voo",meta=(ClampMin="1"))
    float VelocidadeHorizontal=12.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Voo",meta=(ClampMin="1"))
    float GiroGraus=85.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Partida")
    TSoftClassPtr<class AAIController> ClasseBot{FSoftObjectPath(TEXT("/ShooterCore/Bot/B_AI_Controller_LyraShooter.B_AI_Controller_LyraShooter_C"))};
};

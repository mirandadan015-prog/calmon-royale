#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "Abilities/GameplayAbility.h"
#include "CRVoo.generated.h"

class UCRConfigPartida;
class ACameraActor;
class UProceduralMeshComponent;
class UStaticMeshComponent;

UCLASS()
class ACRAviao : public AActor
{
    GENERATED_BODY()
public:
    ACRAviao();
    virtual void BeginPlay() override;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Casco;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> HeliceA;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> HeliceB;
    UPROPERTY() TObjectPtr<class UAudioComponent> Motor;
    void Iniciar(const UCRConfigPartida& Config);
    void Tick(float Delta) override;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    UPROPERTY(Replicated) FVector Inicio=FVector::ZeroVector;
    UPROPERTY(Replicated) FVector Fim=FVector::ZeroVector;
    UPROPERTY(Replicated) double Partida=0;
    UPROPERTY(Replicated) float Duracao=0;
    float Progresso() const;
    static void Rota(float Angulo,float Desvio,float Altura,FVector& A,FVector& B);
};

UENUM()
enum class ECRVoo : uint8 { Solo, Bordo, Livre, Aberto };

UCLASS()
class UCRVooComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UCRVooComponent();
    void Embarcar(ACRAviao* Rota,UCRConfigPartida* Dados,int32 Cor);
    void TickComponent(float Delta,ELevelTick Tipo,FActorComponentTickFunction* Fn) override;
    void EndPlay(const EEndPlayReason::Type Motivo) override;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    UFUNCTION(Server,Reliable) void ServerSalto(bool bAbrir);
    UFUNCTION(Server,Unreliable) void ServerComando(float Frente,float Lado,float Direcao);
    UPROPERTY(Replicated) ECRVoo Estado=ECRVoo::Solo;
    UPROPERTY(Replicated) TObjectPtr<ACRAviao> Aviao;
    UPROPERTY(Replicated) int32 Indice=0;
    UPROPERTY(Replicated) FVector_NetQuantize10 Posicao;
    UPROPERTY(Replicated) float Rumo=0;
    UPROPERTY(Transient) TObjectPtr<UCRConfigPartida> DadosVoo;
    UPROPERTY(Transient) TObjectPtr<ACameraActor> Camera;
    UPROPERTY(Transient) TObjectPtr<UStaticMeshComponent> Cobertura;
    UPROPERTY(Replicated) float Queda=0;
    UPROPERTY(Replicated) float Altura=0;
    UPROPERTY(Replicated) float Avanco=0;
    UPROPERTY(Replicated) float Curva=0;
    float Inflar=0,TempoAr=0;
    FVector Saida6=FVector::ZeroVector;
    static float Horizontal(float Comando){return Comando<0?2250-1775*Comando:2250-680*Comando;}
    bool bAutomatico=false, bEjetado=false;
    void AtivarQueda();
#if WITH_EDITOR
    bool bEnsaiado=false;
    FVector DestinoProva=FVector::ZeroVector;
#endif
private:
    float Quando=1, Olhar=0, Envio=0;
    float Gravidade=1, Controle=0;
    ECRVoo Ultimo=ECRVoo::Solo;
    bool bIniciado=false;
    void AtualizarLocal(float Dt);
    void Apresentar();
    void EncerrarCamera();
    void Descer(float Dt);
    void Pousar(FVector Local);
};

UCLASS()
class UCRSaltoAbility : public UGameplayAbility
{
    GENERATED_BODY()
public:
    UCRSaltoAbility();
    void ActivateAbility(const FGameplayAbilitySpecHandle Handle,const FGameplayAbilityActorInfo* Info,const FGameplayAbilityActivationInfo Ativacao,const FGameplayEventData* Evento) override;
};

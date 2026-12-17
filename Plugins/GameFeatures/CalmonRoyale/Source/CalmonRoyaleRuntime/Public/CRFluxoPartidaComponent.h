#pragma once
#include "CoreMinimal.h"
#include "Components/GameStateComponent.h"
#include "CRFluxoPartidaComponent.generated.h"

class APlayerState;
class ACharacter;
class UCRPainel;
class UCRConfigPartida;

UENUM(BlueprintType)
enum class ECRFase : uint8 { Saguao, Aviao, Queda, Combate, Fim };

USTRUCT(BlueprintType)
struct FCRParticipante
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly) TObjectPtr<APlayerState> Estado=nullptr;
    UPROPERTY(BlueprintReadOnly) int32 Lugar=0;
};

UCLASS(ClassGroup=(Calmon),meta=(BlueprintSpawnableComponent))
class CALMONROYALERUNTIME_API UCRFluxoPartidaComponent : public UGameStateComponent
{
    GENERATED_BODY()
public:
    UCRFluxoPartidaComponent(const FObjectInitializer& Init);
    void BeginPlay() override;
    void EndPlay(const EEndPlayReason::Type Motivo) override;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    UPROPERTY(Replicated,BlueprintReadOnly,Category="Partida") ECRFase Fase=ECRFase::Saguao;
    UPROPERTY(Replicated,BlueprintReadOnly,Category="Partida") int32 Vivos=0;
    UPROPERTY(Replicated,BlueprintReadOnly,Category="Partida") float Limite=0;
    UPROPERTY(Replicated,BlueprintReadOnly,Category="Partida") TArray<FCRParticipante> Lista;
    UPROPERTY(Replicated) TObjectPtr<class ACRZona> Zona;
    UPROPERTY(Replicated) TObjectPtr<class ACRGeradorLoot> Loot;
    UPROPERTY(Transient) TObjectPtr<UCRPainel> Painel;
    UPROPERTY(Transient) TObjectPtr<UCRConfigPartida> Config;
    UPROPERTY(Transient) TObjectPtr<class UBehaviorTree> Arvore;
    void IniciarBot(class AAIController* IA);
    UPROPERTY(ReplicatedUsing=Construir6) bool Treino6=false;
    int32 AcertosBots=0;
    UFUNCTION() void MedirDano(class ULyraHealthComponent* Vida,float Antes,float Depois,AActor* Autor);
    int32 Posicao(const APlayerState* Estado) const;
    float Restante() const;
private:
    UPROPERTY(Transient) TObjectPtr<class ACRAviao> Aeronave;
    UPROPERTY(Transient) TObjectPtr<class UStaticMeshComponent> Patio6;
    UFUNCTION() void Construir6();
    void Treinar6(bool Iniciar);
    void Praticar6();
    void IniciarVoo();
    int32 TurnoBots=0;
    void DosarBots();
    void AcompanharVoo();
    FTimerHandle Relogio;
    int32 Capacidade=0;
    bool bPronto=false,bAdaptador=false;
    TSharedPtr<struct FStreamableHandle> PreCarga;
    TWeakObjectPtr<APlayerState> LocalBloqueado;
    void Atualizar();
    void NovoSaguao();
    void Preencher();
    bool Inscrever(AController* Controle);
    void Mudar(ECRFase Nova,float Segundos=0);
    void Encerrar();
    void RegistrarSaida(int32 Indice);
    void AtualizarPainel();
    UFUNCTION() void AoMorrer(AActor* Ator);
};

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayEffect.h"
#include "Camera/CameraModifier.h"
#include "CRLoot.generated.h"

class UCRConfigPartida;
class UCRTerritorio;
class ULyraPickupDefinition;
class UProceduralMeshComponent;
class UStaticMeshComponent;

UENUM()
enum class ECRItem : uint8 { Pistola, Rifle, Escopeta, Cura, Municao, Colete, Kit };

struct FCRItem
{
    ECRItem Tipo=ECRItem::Kit;
    int32 Reserva=-1, Carga=-1;
    UClass* Definicao=nullptr;
    bool bSerra=false;
};

struct FCRPonto
{
    FVector Local=FVector::ZeroVector;
    ECRItem Tipo=ECRItem::Kit;
    uint8 Raridade=0;
    bool bEspecial=false;
    bool bNoPiso=false;
    bool bSerra=false;
};

UCLASS()
class UCRColeteGE : public UGameplayEffect
{
    GENERATED_BODY()
public:
    UCRColeteGE();
};

UCLASS()
class UCRKitAbility : public UGameplayAbility
{
    GENERATED_BODY()
public:
    UCRKitAbility();
    void ActivateAbility(const FGameplayAbilitySpecHandle Handle,const FGameplayAbilityActorInfo* Info,const FGameplayAbilityActivationInfo Ativacao,const FGameplayEventData* Evento) override;
    void EndAbility(const FGameplayAbilitySpecHandle Handle,const FGameplayAbilityActorInfo* Info,const FGameplayAbilityActivationInfo Ativacao,bool bReplicar,bool bCancelar) override;
private:
    FTimerHandle Relogio;
    int32 Pulsos=0;
    void Pulso();
};

UCLASS()
class ACRCaixa : public AActor
{
    GENERATED_BODY()
public:
    ACRCaixa();
    virtual void BeginPlay() override;
    TArray<FCRItem> Itens;
    UPROPERTY() TArray<TObjectPtr<UClass>> Classes;
};

UCLASS()
class UCRVisor : public UCameraModifier
{
    GENERATED_BODY()
public:
    virtual bool ModifyCamera(float DeltaTime,FMinimalViewInfo& InOutPOV) override;
    float Mistura=0,Interior6=0;
};

UCLASS()
class UCRBolsaComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UCRBolsaComponent();
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    void TickComponent(float Dt,ELevelTick F,FActorComponentTickFunction* Fn) override;
    UFUNCTION(Server,Reliable) void ServerInteragir(bool Kit);
    UPROPERTY(Replicated) uint8 Serra=0;
    TWeakObjectPtr<UObject> ArmaAnterior6;
    int UltimaCarga6=0;
    bool Foco() const;
    UPROPERTY(Replicated) int32 Kits=0;
    UPROPERTY(Replicated) bool bColete=false;
    bool Guardar(FCRItem Item);
    ACRCaixa* Esvaziar(bool bCaixa);
    int32 Armas() const;
    void Preparar();
    int Disparos6=0;
    void Repor6();
    double BuscaAte=0,ProximoMovimento=0;
    bool bFugindo=false,Isolado=false;
    int32 Coletas=0,IdasZona=0,AlvosVisiveis=0;
    int32 AlvoLoot=INDEX_NONE;
    FVector OrigemZona=FVector::ZeroVector;
private:
    FActiveGameplayEffectHandle Protecao;
    double UltimoUso=-1,ProximoAuto=0;
};

USTRUCT()
struct FCRVisual
{
    GENERATED_BODY()
    int32 Objeto=INDEX_NONE, Luz=INDEX_NONE;
    int32 Indice=INDEX_NONE;
};

UCLASS()
class ACRGeradorLoot : public AActor
{
    GENERATED_BODY()
public:
    ACRGeradorLoot();
    void BeginPlay() override;
    void Tick(float Dt) override;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    void Inicializar(UCRConfigPartida* Dados);
    bool Interagir(APawn* P,bool Passagem=false);
    int32 Perto(FVector Local,float Distancia,bool bSoEquipamento=false) const;
    bool Ajustar(int32 I);
    bool Disponivel(int32 I) const;
    void Gerar();
    int32 Visiveis() const;
    UPROPERTY(Transient) TObjectPtr<UCRTerritorio> Territorio;
    UPROPERTY(Transient) TObjectPtr<UCRConfigPartida> Config;
    UPROPERTY(Transient) TArray<FCRVisual> Pool;
    UPROPERTY(Replicated) int32 Semente=0;
    UPROPERTY(Replicated) TArray<uint8> Coletados;
    TArray<FCRPonto> Pontos;
    TMap<FIntPoint,TArray<int32>> Regioes;
    TArray<float> Amostras;
    int32 Especiais=0;
private:
    void Visualizar();
    void ReceberPiso(const struct FTraceHandle& Chave,struct FTraceDatum& Resultado);
    void Mostrar(FCRVisual& Visual,int32 I);
    float ProximaBusca=0;
    TArray<int32> Candidatos;
    int32 Cursor=0;
    UPROPERTY() TArray<TObjectPtr<class UInstancedStaticMeshComponent>> Grupos;
    TArray<TArray<int32>> Livres;
    int32 Exibir(int32 Grupo,const FTransform& Pose);
    void Ocultar(int32 Grupo,int32 Slot);
    UPROPERTY() TObjectPtr<UStaticMesh> Plano;
    UPROPERTY() TObjectPtr<UStaticMesh> Cubo;
    UPROPERTY() TObjectPtr<UStaticMesh> Cilindro;
};

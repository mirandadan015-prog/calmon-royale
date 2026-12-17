#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameFramework/SaveGame.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "CRTrajes.generated.h"

class UAnimInstance;
class USkeletalMeshComponent;
class USkeletalMesh;
class UPoseableMeshComponent;
class UMaterialInterface;
class ACameraActor;
class SWidget;

UENUM(BlueprintType)
enum class ECRRaridadeTraje : uint8 { Comum, Incomum, Raro, Epico, Lendario };

UCLASS(BlueprintType)
class CALMONROYALERUNTIME_API UCRSkinDefinition : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Arte") FText Nome;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Arte") ECRRaridadeTraje Raridade;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Arte") TObjectPtr<USkeletalMesh> Corpo;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Arte") TObjectPtr<USkeletalMesh> Conjunto;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Personagem") TObjectPtr<USkeletalMesh> CorpoInteiro;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Personagem") TSubclassOf<UAnimInstance> AnimBP;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Personagem") float Altura=180.f;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Arte") TMap<FName,FString> Pecas;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Arte") TArray<TObjectPtr<UMaterialInterface>> Materiais;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Arte") TArray<FLinearColor> Cores;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Rosto") TSoftObjectPtr<USkeletalMesh> CabecaMetaHuman;
    UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Rosto",meta=(ClampMin=3)) int32 LODCabeca=3;
};

UCLASS()
class UCRPerfil6 : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) FString Nome=TEXT("Viajante");
    UPROPERTY(SaveGame) int32 Nivel=1;
    UPROPERTY(SaveGame) float Volume=1;
    UPROPERTY(SaveGame) float Sensibilidade=1;
    UPROPERTY(SaveGame) bool Trocar=false;
    UPROPERTY(SaveGame) int32 Partidas=0;
    UPROPERTY(SaveGame) int32 Vitorias=0;
    UPROPERTY(SaveGame) int32 Eliminacoes=0;
    UPROPERTY(SaveGame) int32 Melhor=0;
};
UCLASS()
class UCRGuardaRoupaSave : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) uint8 Traje=0;
    UPROPERTY(SaveGame) FName Codigo;
};

UCLASS()
class CALMONROYALERUNTIME_API ACRModelo : public AActor
{
    GENERATED_BODY()
public:
    ACRModelo();
    void Passageiro(float Passo6,float Forca6,bool Sentado6,bool Pagar6);
    UPROPERTY() TObjectPtr<USkeletalMeshComponent> Corpo;
    UPROPERTY() TObjectPtr<USkeletalMeshComponent> Roupa;
    UPROPERTY() TObjectPtr<USkeletalMeshComponent> Rosto;
    UPROPERTY() TObjectPtr<UPoseableMeshComponent> Pose;
    UPROPERTY() TObjectPtr<UCRSkinDefinition> Ativo;
    UPROPERTY() TObjectPtr<USkeletalMeshComponent> Guia;
    void Vestir(UCRSkinDefinition* S,USkeletalMeshComponent* Base);
    void Gesto(int Id);
    void Encerrar();
    virtual void Tick(float Dt) override;
    void Mover(float Dt);
    bool Ativo6=false,NoAr=false;
    int Arma6=0;
    float Pes6[2]={},Mira6=0,Rec6=0,Troca6=0,Passada=0,UltimoYaw=0,Velocidade=0,Inclina=0,Deita6=0,Baixo6=0,Salto6=0,Pouso6=0;
    int Acao=0;
    float Tempo=0;
};

UCLASS()
class CALMONROYALERUNTIME_API UCRTrajes : public UActorComponent
{
    GENERATED_BODY()
public:
    UCRTrajes();
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
    virtual void TickComponent(float Dt,ELevelTick Tipo,FActorComponentTickFunction* Tick) override;
    UPROPERTY(ReplicatedUsing=Aplicar) uint8 Escolha=0;
    UFUNCTION() void Aplicar();
    UFUNCTION(Server,Reliable) void Selecionar(uint8 Id);
    UFUNCTION(Server,Reliable) void PedirGesto(uint8 Id);
    UFUNCTION(NetMulticast,Unreliable) void MostrarGesto(uint8 Id);
    UPROPERTY() TObjectPtr<ACRModelo> Modelo;
    UPROPERTY() TObjectPtr<ACRModelo> Previa;
    UPROPERTY() TObjectPtr<ACameraActor> Camera;
    UPROPERTY() TArray<TObjectPtr<UCRSkinDefinition>> Catalogo;
    UPROPERTY() TWeakObjectPtr<AActor> Voltar;
    TSharedPtr<SWidget> Janela;
    void Menu(int Modo);
    void Fechar();
    void Ver(int Id);
    bool Equipar();
    void Instalar();
    UPROPERTY(Replicated) bool Deitado=false;
    UFUNCTION(Server,Reliable) void Postura(bool Baixa,bool Deitar,bool Sprint);
    UFUNCTION(Server,Reliable) void Veiculo();
    UFUNCTION(Server,Unreliable) void Acelerar(float Frente,float Lado,bool Freio);
    float Envio6=0;
    bool Correndo6=false;
    UPROPERTY() TObjectPtr<UCRPerfil6> Perfil6;
    UPROPERTY(Replicated) bool Pronto6=false;
    TSharedPtr<class SEditableTextBox> Campo6;
    bool Invalido6=false,Chamou6=false;
    int Tela6=0;
    void Salvar6();
    void Lobby6(int Tela);
    void Jogar6();
    UFUNCTION(Server,Reliable) void Confirmar6(const FString& Nome);
    int Novos=0;
    int MenuAtual=0;
    int Destaque=0;
    bool Instalado=false;
    bool Carregou=false;
    bool Cursor=false;
    float MeiaBase=0.f,RaioBase=0.f,Olho=0.f,Agacha=0.f;
    FVector OrigemMalha=FVector::ZeroVector;
    float Proximo=0.f;
    float Ultimo=-10.f;
};

#pragma once
#include "CoreMinimal.h"
#include "GameplayCueNotify_Static.h"
#include "CRDanoVisual.generated.h"

// Adaptador de apresentação para personagens fora da relevância de rede.
UCLASS()
class UCRDanoVisual : public UGameplayCueNotify_Static
{
    GENERATED_BODY()
public:
    UCRDanoVisual(const FObjectInitializer& Init);
    static bool Conectar();
    static void Desconectar();
    void HandleGameplayCue(AActor* Alvo,EGameplayCueEvent::Type Evento,const FGameplayCueParameters& P) override;
};

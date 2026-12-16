#pragma once
#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "CRBots.generated.h"

UCLASS()
class UCRIrParaZona : public UBTService
{
    GENERATED_BODY()
public:
    UCRIrParaZona(const FObjectInitializer& Init);
    void TickNode(UBehaviorTreeComponent& BT,uint8* Mem,float Dt) override;
};

UCLASS()
class UCRPegarLootPerto : public UBTService
{
    GENERATED_BODY()
public:
    UCRPegarLootPerto(const FObjectInitializer& Init);
    void TickNode(UBehaviorTreeComponent& BT,uint8* Mem,float Dt) override;
};

#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CRPainel.generated.h"

UCLASS()
class CALMONROYALERUNTIME_API UCRPainel : public UUserWidget
{
    GENERATED_BODY()
public:
    void Atualizar(const class UCRFluxoPartidaComponent& Fluxo);
    virtual void ReleaseSlateResources(bool bReleaseChildren) override;
protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
private:
    TSharedPtr<class STextBlock> Contador;
    TSharedPtr<class STextBlock> Resultado;
};

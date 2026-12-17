#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CRPainel.generated.h"

UCLASS()
class CALMONROYALERUNTIME_API UCRPainel : public UUserWidget
{
    GENERATED_BODY()
public:
    TArray<FVector2D> Caminho6;
    FVector2D Origem6=FVector2D::ZeroVector;
    double Proxima6=0;
    bool Aberto=false,Marcado=false;
    FVector2D Alvo=FVector2D::ZeroVector;
    void AbrirMapa(bool Mostrar);
    void LerTeclas();
    void Marcar(FVector2D UV);
    virtual int32 NativePaint(const FPaintArgs& Args,const FGeometry& G,const FSlateRect& Culling,FSlateWindowElementList& Out,int32 Layer,const FWidgetStyle& Style,bool Enabled) const override;
private:
    UPROPERTY(Transient) TObjectPtr<class UCRPontos> Carta;
    UPROPERTY(Transient) TObjectPtr<class UCRFluxoPartidaComponent> Partida;
    int32 LocalAtual=-1;
    double Ate=0;
    FVector2D Pouso=FVector2D::ZeroVector;
    FSlateBrush Fundo;
    void Navegar(const class UCRFluxoPartidaComponent& Fluxo);
public:
    void Atualizar(const class UCRFluxoPartidaComponent& Fluxo);
    virtual void ReleaseSlateResources(bool bReleaseChildren) override;
protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
private:
    TSharedPtr<struct FCRVisor51> Visor51;
    TSharedPtr<class SBorder> CaixaLegada;
    TSharedPtr<class STextBlock> Contador;
    TSharedPtr<class STextBlock> Resultado;
};

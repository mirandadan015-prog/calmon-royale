#include "CRPainel.h"
#include "CRSeis.h"
#include "CRTrajes.h"
#include "CRFluxoPartidaComponent.h"
#include "CRZona.h"
#include "CRLoot.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"

#include "CRAtlas.inl"
TSharedRef<SWidget> UCRPainel::RebuildWidget()
{
    return SNew(SOverlay).Visibility(EVisibility::HitTestInvisible)
        +SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(24,40)
        [
            SAssignNew(CaixaLegada,SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
            .BorderBackgroundColor(FLinearColor(0.012f,0.028f,0.06f,0.88f)).Padding(FMargin(18,10))
            [
                SAssignNew(Contador,STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",16))
                .ColorAndOpacity(FLinearColor(0.83f,0.99f,0.94f)).Justification(ETextJustify::Right)
            ]
        ]
        +SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
        [
            SAssignNew(Resultado,STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",34))
            .ColorAndOpacity(FLinearColor(1.f,0.73f,0.12f)).ShadowOffset(FVector2D(2,3))
            .ShadowColorAndOpacity(FLinearColor::Black).Justification(ETextJustify::Center)
        ];
}

void UCRPainel::Atualizar(const UCRFluxoPartidaComponent& F)
{
    if (!Contador || !Resultado || !GetOwningPlayer()) return;
    if(UCRPontos::Ativo(GetWorld()))
    {
        Navegar(F);
#if WITH_EDITOR
        if(!FParse::Param(FCommandLine::Get(),TEXT("CRHUDAnterior")))
#endif
        {
            if(!Visor51)Visor51=MakeShared<FCRVisor51>();
            CaixaLegada->SetVisibility(EVisibility::Collapsed);
            Visor51->Atualizar(GetOwningPlayer(),F);
            const int Lugar=F.Posicao(GetOwningPlayer()->PlayerState);
            FString Texto;
            if(!Aberto)
            {
                if(Lugar>0)
                {
                    if(Lugar==1)Texto=TEXT("CALMON É SEU!\n");
                    Texto+=FString::Printf(TEXT("#%d de %d"),Lugar,F.Lista.Num());
                }
                else if(Lugar==INDEX_NONE&&F.Fase!=ECRFase::Saguao)Texto=TEXT("Aguarde a próxima rodada");
            }
            Resultado->SetText(FText::FromString(Texto));
            return;
        }
    }
    const TCHAR* Nomes[]={TEXT("Saguão"),TEXT("Avião da Feira"),TEXT("Queda"),TEXT("Combate"),TEXT("Resultado")};
    FString Linha=FString::Printf(TEXT("%s   •   %d vivos"),Nomes[int32(F.Fase)],F.Vivos);
    if (F.Limite>0) Linha+=FString::Printf(TEXT("   %ds"),FMath::CeilToInt(F.Restante()));
    if (IsValid(F.Zona) && F.Zona->Etapa>=0 && GetOwningPlayerPawn())
    {
        const auto* Z=F.Zona.Get();
        FVector2D Vetor=Z->Para.Centro-FVector2D(GetOwningPlayerPawn()->GetActorLocation());
        double Angulo=FMath::RadiansToDegrees(FMath::Atan2(Vetor.Y,Vetor.X))-GetOwningPlayer()->GetControlRotation().Yaw;
        const TCHAR* Setas[]={TEXT("↑"),TEXT("↗"),TEXT("→"),TEXT("↘"),TEXT("↓"),TEXT("↙"),TEXT("←"),TEXT("↖")};
        const int Dist=FMath::Max(0,FMath::CeilToInt((Vetor.Size()-Z->Para.Raio)/100));
        bool Espera=Z->Agora()<Z->Inicio;
        int Seg=FMath::Max(0,FMath::CeilToInt((Espera?Z->Inicio:Z->Fim)-Z->Agora()));
        Linha+=FString::Printf(TEXT("\nZona %d   %s %ds\n%s %d m"),Z->Etapa+1,Espera?TEXT("fecha em"):TEXT("fechando"),Seg,
            Dist?Setas[FMath::RoundToInt(FRotator::ClampAxis(Angulo)/45.)%8]:TEXT("Na zona"),Dist);
    }
    if (F.Loot && F.Fase!=ECRFase::Fim)
        if (auto* Bolsa=GetOwningPlayer()->FindComponentByClass<UCRBolsaComponent>())
            Linha+=FString::Printf(TEXT("\n[E] Pegar ou abrir   [H] Kit ×%d%s"),Bolsa->Kits,Bolsa->bColete?TEXT("   •   Colete de Couro"):TEXT(""));
    if(Carta)
        if(auto* Bolsa=GetOwningPlayer()->FindComponentByClass<UCRBolsaComponent>();Bolsa&&Bolsa->Foco())Linha+=TEXT("\nSerra • Precisão");
    if(F.Fase==ECRFase::Saguao)Linha+=TEXT("\n[G] Guarda-Roupa    [J] Gestos");
    else if(F.Fase==ECRFase::Combate)Linha+=TEXT("\n[J] Gestos");
    const int32 Lugar=F.Posicao(GetOwningPlayer()->PlayerState);
    FString Texto;
    if (Lugar>0)
    {
        if (Lugar==1) Texto=TEXT("CALMON É SEU!\n");
        Texto+=FString::Printf(TEXT("#%d de %d"),Lugar,F.Lista.Num());
    }
    else if (Lugar==INDEX_NONE && F.Fase!=ECRFase::Saguao) Texto=TEXT("Aguarde a próxima rodada");
    Contador->SetVisibility(Aberto?EVisibility::Collapsed:EVisibility::HitTestInvisible);
    Contador->SetText(FText::FromString(Linha));
    Resultado->SetText(FText::FromString(Texto));
}

void UCRPainel::ReleaseSlateResources(bool bReleaseChildren)
{
    Super::ReleaseSlateResources(bReleaseChildren);
    Visor51.Reset();CaixaLegada.Reset();
    Contador.Reset();
    Resultado.Reset();
}

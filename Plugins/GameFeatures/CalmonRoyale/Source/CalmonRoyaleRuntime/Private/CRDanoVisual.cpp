#include "CRDanoVisual.h"
#include "CRFluxoPartidaComponent.h"
#include "GameplayCueManager.h"
#include "GameplayCueSet.h"
#include "GameplayCueNotify_Actor.h"
#include "AbilitySystemGlobals.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/Pawn.h"
#include "UObject/StrongObjectPtr.h"

namespace CRVisual
{
    static int32 Usuarios=0;
    static TStrongObjectPtr<UClass> Original;
    static TWeakObjectPtr<UGameplayCueSet> Conjunto;
    static bool Ausente(AActor* A)
    {
        const auto* PS=Cast<APlayerState>(A);
        return PS && !IsValid(PS->GetPawn());
    }
}
UCRDanoVisual::UCRDanoVisual(const FObjectInitializer& Init):Super(Init)
{
    IsOverride=true;
}

bool UCRDanoVisual::Conectar()
{
    using namespace CRVisual;
    if (Usuarios>0) {++Usuarios; return true;}
    auto* Gestor=UAbilitySystemGlobals::Get().GetGameplayCueManager();
    auto* Lista=Gestor?Gestor->GetRuntimeCueSet():nullptr;
    if (!Lista) return false;
    for (auto& D:Lista->GameplayCueData)
    {
        if (D.GameplayCueTag.ToString()!=TEXT("GameplayCue.Character.DamageTaken") ||
            !D.GameplayCueNotifyObj.ToString().Contains(TEXT("GCNL_Character_DamageTaken"))) continue;
        UClass* Classe=D.LoadedGameplayCueClass.Get();
        if (!Classe) Classe=Cast<UClass>(D.GameplayCueNotifyObj.TryLoad());
        if (!Classe || !Classe->IsChildOf(AGameplayCueNotify_Actor::StaticClass())) return false;
        Original.Reset(Classe);
        Conjunto=Lista;
        D.LoadedGameplayCueClass=StaticClass();
        Usuarios=1;
        UE_LOG(LogTemp,Display,TEXT("CR_VISUAL adaptador de dano ativo"));
        return true;
    }
    return false;
}
void UCRDanoVisual::Desconectar()
{
    using namespace CRVisual;
    if (Usuarios<=0 || --Usuarios>0) return;
    if (Conjunto.IsValid())
        for (auto& D:Conjunto->GameplayCueData)
            if (D.LoadedGameplayCueClass==StaticClass()) D.LoadedGameplayCueClass=Original.Get();
    Conjunto.Reset();
    Original.Reset();
}
void UCRDanoVisual::HandleGameplayCue(AActor* Alvo,EGameplayCueEvent::Type Evento,const FGameplayCueParameters& P)
{
    using namespace CRVisual;
    if (!IsValid(Alvo) || !Original.IsValid()) return;
    auto* GS=Alvo->GetWorld()?Alvo->GetWorld()->GetGameState():nullptr;
    // O PlayerState pode chegar ao cliente sem o pawn distante. O Blueprint do Lyra
    // consulta esse pawn no OnExecute. Nunca tocar no efeito de dano nem no feed.
    if (Evento==EGameplayCueEvent::Executed && GS && GS->FindComponentByClass<UCRFluxoPartidaComponent>() &&
        (Ausente(P.EffectContext.GetInstigator()) || Ausente(P.Instigator.Get()) || Ausente(Alvo))) return;
    auto* Modelo=Original->GetDefaultObject<AGameplayCueNotify_Actor>();
    if (!Modelo || !Modelo->HandlesEvent(Evento)) return;
    auto* Gestor=UAbilitySystemGlobals::Get().GetGameplayCueManager();
    if (auto* Notificacao=Gestor->GetInstancedCueActor(Alvo,Original.Get(),P))
    {
        Notificacao->HandleGameplayCue(Alvo,Evento,P);
        if (Evento==EGameplayCueEvent::Executed && !P.bGameplayEffectActive && Modelo->bAutoDestroyOnRemove)
            Notificacao->HandleGameplayCue(Alvo,EGameplayCueEvent::Removed,P);
    }
}

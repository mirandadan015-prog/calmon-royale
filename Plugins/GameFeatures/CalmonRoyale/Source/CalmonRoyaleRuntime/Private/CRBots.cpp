#include "CRBots.h"
#include "CRFluxoPartidaComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "AIController.h"
#include "CRZona.h"
#include "CRLoot.h"
#include "CRVoo.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/Pawn.h"
#include "BehaviorTree/BTCompositeNode.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"
#include "Navigation/PathFollowingComponent.h"

namespace CRBots
{
static bool Caminhar(AAIController* IA,FVector P,float Margem)
{
    auto* Nav=FNavigationSystem::GetCurrent<UNavigationSystemV1>(IA->GetWorld());
    FNavLocation Alvo;
    if (!Nav || !Nav->ProjectPointToNavigation(P,Alvo,FVector(380,380,1900))) return false;
    return IA->MoveToLocation(Alvo.Location,Margem,true,true,false,true,{},true)!=EPathFollowingRequestResult::Failed;
}
}

void UCRFluxoPartidaComponent::IniciarBot(AAIController* IA)
{
    if (!IA || !IA->HasAuthority() || !IA->GetPawn()) return;
    auto* Bolsa=IA->FindComponentByClass<UCRBolsaComponent>();
    if (!Bolsa) return;
    if (!Arvore)
    {
        auto* Original=LoadObject<UBehaviorTree>(nullptr,TEXT("/ShooterCore/Bot/BT/BT_Lyra_Shooter_Bot.BT_Lyra_Shooter_Bot"));
        if (!Original || !Original->RootNode) return;
        Arvore=DuplicateObject<UBehaviorTree>(Original,this);
        if (Arvore->RootNode==Original->RootNode)
        {
            Arvore=nullptr;
            UE_LOG(LogTemp,Error,TEXT("CR_BOT arvore sem raiz independente"));
            return;
        }
        // A árvore é uma cópia transitória, compartilhada pelos bots desta partida.
        Arvore->RootNode->Services.Add(NewObject<UCRIrParaZona>(Arvore));
        Arvore->RootNode->Services.Add(NewObject<UCRPegarLootPerto>(Arvore));
    }
    if (auto* Antigo=Cast<UBehaviorTreeComponent>(IA->GetBrainComponent()))
    {
        if (Antigo->IsPaused()) Antigo->ResumeLogic(TEXT("Calmon"));
        Antigo->StopTree(EBTStopMode::Forced);
    }
    Bolsa->BuscaAte=GetWorld()->GetTimeSeconds()+FMath::FRandRange(Config->BuscaMinima,FMath::Max(Config->BuscaMinima,Config->BuscaMaxima));
    if (!IA->RunBehaviorTree(Arvore)) UE_LOG(LogTemp,Error,TEXT("CR_BOT falha na arvore"));
}

UCRIrParaZona::UCRIrParaZona(const FObjectInitializer& Init):Super(Init)
{
    NodeName=TEXT("IrParaZona");
    Interval=1;
    RandomDeviation=.15f;
    INIT_SERVICE_NODE_NOTIFY_FLAGS();
}
UCRPegarLootPerto::UCRPegarLootPerto(const FObjectInitializer& Init):Super(Init)
{
    NodeName=TEXT("PegarLootPerto");
    Interval=.55f;
    RandomDeviation=.1f;
    INIT_SERVICE_NODE_NOTIFY_FLAGS();
}
void UCRIrParaZona::TickNode(UBehaviorTreeComponent& BT,uint8* Mem,float Dt)
{
    Super::TickNode(BT,Mem,Dt);
    auto* IA=BT.GetAIOwner();
    if (!IA || !IA->HasAuthority() || !IA->GetPawn()) return;
    auto* F=IA->GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
    auto* B=IA->FindComponentByClass<UCRBolsaComponent>();
    if (!F || !B || !F->Zona || F->Posicao(IA->PlayerState)!=0) return;
    auto* Z=F->Zona.Get();
    const FVector Aqui=IA->GetPawn()->GetActorLocation();
    const auto Atual=Z->Atual();
    const FVector2D P(Aqui);
    B->bFugindo=(P-Atual.Centro).Size()>Atual.Raio || (Z->Agora()>=Z->Inicio && (P-Z->Para.Centro).Size()>Z->Para.Raio*.85);
    if (B->bFugindo && Z->Agora()>=B->ProximoMovimento)
    {
        const FVector2D Delta=Z->Para.Centro-P;
        const FVector2D Destino=P+Delta.GetSafeNormal()*FMath::Min(Delta.Size(),8500.);
        FVector Meta(Destino,Aqui.Z);
        FHitResult H;
        if (IA->GetWorld()->LineTraceSingleByObjectType(H,Meta+FVector(0,0,5200),Meta-FVector(0,0,5200),FCollisionObjectQueryParams(ECC_WorldStatic)))
            Meta.Z=H.ImpactPoint.Z;
        if (CRBots::Caminhar(IA,Meta,85))
        {
            if (!B->IdasZona) B->OrigemZona=Aqui;
            ++B->IdasZona;
        }
        B->ProximoMovimento=Z->Agora()+1.5;
    }
}
void UCRPegarLootPerto::TickNode(UBehaviorTreeComponent& BT,uint8* Mem,float Dt)
{
    Super::TickNode(BT,Mem,Dt);
    auto* IA=BT.GetAIOwner();
    if (!IA || !IA->HasAuthority() || !IA->GetPawn()) return;
    auto* F=IA->GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
    auto* B=IA->FindComponentByClass<UCRBolsaComponent>();
    if (!F || !B || !F->Loot || F->Posicao(IA->PlayerState)!=0) return;
    const FVector Aqui=IA->GetPawn()->GetActorLocation();
    const double T=IA->GetWorld()->GetTimeSeconds();
    auto* BB=BT.GetBlackboardComponent();
    // Deixa a execução de combate com a árvore original do ShooterCore.
    APawn* Visivel=nullptr;
    double Dist=FMath::Square(6500.);
    if (B->Armas()>0 && BB)
    {
        for (auto& J:F->Lista)
        {
            if (!J.Estado || J.Lugar || J.Estado==IA->PlayerState || !J.Estado->GetPawn()) continue;
            auto* P=J.Estado->GetPawn();
            double D=FVector::DistSquared(Aqui,P->GetActorLocation());
            if (D<Dist && P->GetActorEnableCollision() && IA->LineOfSightTo(P)) { Visivel=P; Dist=D; }
        }
        if (Visivel)
        {
            BB->SetValueAsObject(TEXT("TargetEnemy"),Visivel);
            ++B->AlvosVisiveis;
        }
    }
    if (B->bFugindo || T>B->BuscaAte) return;
    auto* G=F->Loot.Get();
    if (G->Perto(Aqui,220)>=0 && G->Interagir(IA->GetPawn()))
    {
        ++B->Coletas;
        B->AlvoLoot=INDEX_NONE;
        return;
    }
    if (Visivel || T<B->ProximoMovimento) return;
    B->AlvoLoot=G->Perto(Aqui,F->Config->DistanciaBuscaMetros*100,!B->Armas());
    if (B->AlvoLoot<0) B->AlvoLoot=G->Perto(Aqui,F->Config->DistanciaBuscaMetros*100);
    if (B->AlvoLoot<0 && !B->Armas())
    {
        double Min=1.e14;
        for (int I=0;I<G->Pontos.Num();++I)
            if (G->Disponivel(I) && int32(G->Pontos[I].Tipo)<3)
            {
                const double D=FVector::DistSquared(Aqui,G->Pontos[I].Local);
                if (D<Min) {Min=D; B->AlvoLoot=I;}
            }
    }
    if (G->Disponivel(B->AlvoLoot))
    {
        CRBots::Caminhar(IA,G->Pontos[B->AlvoLoot].Local,105);
        B->ProximoMovimento=T+1.8;
    }
}

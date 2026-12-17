#include "AbilitySystem/LyraAbilitySystemComponent.h"
#include "Engine/StaticMesh.h"
namespace CRPatio
{
static FVector Origem(){return {110400,400,400};}
static FGameplayTag Tag(){return FGameplayTag::RequestGameplayTag(TEXT("Gameplay.DamageImmunity"));}
}
void CR6::Gatilho(APlayerState* PS,bool Aperta)
{
    auto* ASC=Cast<ULyraAbilitySystemComponent>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(PS));
    if(!ASC)return;
    for(auto Nome:{TEXT("InputTag.Weapon.Fire"),TEXT("InputTag.Weapon.FireAuto")})
    {
        auto T=FGameplayTag::RequestGameplayTag(FName(Nome));
        if(Aperta)ASC->AbilityInputTagPressed(T);else ASC->AbilityInputTagReleased(T);
    }
    if(PS->IsABot())ASC->ProcessAbilityInput(.2f,false);
}
void UCRFluxoPartidaComponent::Construir6()
{
    if(!Treino6)
    {
        if(IsValid(Patio6))Patio6->GetOwner()->Destroy();
        Patio6=nullptr;return;
    }
    if(IsValid(Patio6))return;
    auto* Suporte6=GetWorld()->SpawnActor<AActor>();
    Patio6=NewObject<UStaticMeshComponent>(Suporte6);Suporte6->SetRootComponent(Patio6);Suporte6->AddInstanceComponent(Patio6);
    Patio6->SetCanEverAffectNavigation(false);Patio6->SetStaticMesh(CR6::Malha(7,TEXT("Patio")));
    Patio6->SetCollisionProfileName(TEXT("BlockAll"));Patio6->SetWorldLocation(CRPatio::Origem());Patio6->RegisterComponent();
}
void UCRFluxoPartidaComponent::Treinar6(bool Iniciar)
{
    Treino6=Iniciar;Construir6();
    if(Iniciar)
    {
        Limite=GetWorld()->GetTimeSeconds()+36.f;
        Loot=GetWorld()->SpawnActor<ACRGeradorLoot>();
        if(Loot)Loot->SetActorTickEnabled(false);
    }
    for(int I=0;I<Lista.Num();++I)
    {
        auto* PS=Lista[I].Estado.Get();if(!PS)continue;
        auto* PC=PS->GetOwningController();
        auto* P=Cast<ACharacter>(PS->GetPawn());if(!PC||!P)continue;
        auto* B=PC->FindComponentByClass<UCRBolsaComponent>();
        auto* A=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(PS);
        if(!Iniciar)
        {
            CR6::Gatilho(PS,false);
            if(A)A->RemoveLooseGameplayTag(CRPatio::Tag());
            if(B)B->Esvaziar(false);
            P->UnCrouch();P->GetCharacterMovement()->StopMovementImmediately();
            P->GetCharacterMovement()->DisableMovement();P->SetActorEnableCollision(false);
            continue;
        }
        if(A)A->AddLooseGameplayTag(CRPatio::Tag());
        FVector Onde=CRPatio::Origem()+FVector(PS->IsABot()?-530+(I/10)*522:-874,PS->IsABot()?(I%10-4.5)*302:0,107);
        P->SetActorLocationAndRotation(Onde,FRotator::ZeroRotator,false,nullptr,ETeleportType::TeleportPhysics);
        P->SetActorEnableCollision(true);P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        PC->SetControlRotation(FRotator::ZeroRotator);
        if(auto* Humano=Cast<APlayerController>(PC))Humano->ClientSetRotation(FRotator::ZeroRotator,true);
        if(B){if(!PS->IsABot()){B->Guardar({ECRItem::Pistola});B->Guardar({ECRItem::Escopeta});}B->Guardar({ECRItem::Rifle});B->Repor6();B->Disparos6=0;}
    }
    if(!Iniciar&&Loot){Loot->Destroy();Loot=nullptr;}
    GetOwner()->ForceNetUpdate();
}
void UCRFluxoPartidaComponent::Praticar6()
{
    const double T=36.-Restante();
    for(int I=0;I<Lista.Num();++I)
    {
        auto* PS=Lista[I].Estado.Get();if(!PS)continue;
        auto* PC=PS->GetOwningController();auto* P=Cast<ACharacter>(PS->GetPawn());
        if(!PC||!P)continue;
        auto* B=PC->FindComponentByClass<UCRBolsaComponent>();if(B)B->Repor6();
        if(!PS->IsABot())continue;
        FVector Alvo=CRPatio::Origem()+FVector(1400,(I%10-5)*300,137);
        FRotator Olhar=(Alvo-P->GetPawnViewLocation()).Rotation();
        PC->SetControlRotation(Olhar);P->SetActorRotation(FRotator(0,Olhar.Yaw,0));
        // Movimento contínuo no tick do traje.
        CR6::Gatilho(PS,(int(T*5)+I*3)%21<2);
    }
}

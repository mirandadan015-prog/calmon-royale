#include "CRLoot.h"
#include "CRPontos.h"
#include "CRSeis.h"
#include "CRVeiculo.h"
#include "CRPainel.h"
#include "Camera/PlayerCameraManager.h"
#include "Camera/CameraTypes.h"
#include "CRVoo.h"
#include "CRFluxoPartidaComponent.h"
#include "CRZona.h"
#include "Character/LyraHealthComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystem/Attributes/LyraHealthSet.h"
#include "LyraGameplayTags.h"
#include "System/LyraGameData.h"
#include "Inventory/LyraInventoryManagerComponent.h"
#include "Inventory/LyraInventoryItemDefinition.h"
#include "Equipment/LyraQuickBarComponent.h"
#include "Equipment/LyraPickupDefinition.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "TimerManager.h"
#include "Net/UnrealNetwork.h"
#include "InputCoreTypes.h"

namespace CRBolsa
{
// Nem todas as classes do Lyra exportam seus símbolos. A ponte chama as mesmas
// UFunctions públicas dos Blueprints, sem alterar a ABI de LyraGame.
ULyraQuickBarComponent* Barra(AActor* C)
{
    UClass* Tipo=FindObject<UClass>(nullptr,TEXT("/Script/LyraGame.LyraQuickBarComponent"));
    return Tipo?static_cast<ULyraQuickBarComponent*>(C->FindComponentByClass(Tipo)):nullptr;
}
void Slot(ULyraQuickBarComponent* B,int32 I,ULyraInventoryItemInstance* Objeto)
{
    struct FParametros { int32 Indice; ULyraInventoryItemInstance* Item; } Args{I,Objeto};
    B->ProcessEvent(B->FindFunctionChecked(Objeto?TEXT("AddItemToSlot"):TEXT("RemoveItemFromSlot")),&Args);
    if (Objeto)
    {
        int32 Indice=I;
        B->ProcessEvent(B->FindFunctionChecked(TEXT("SetActiveSlotIndex")),&Indice);
    }
}
int32 Valor(ULyraInventoryItemInstance* Item,bool Reserva,int32 Novo=-1)
{
    FGameplayTag Tag=FGameplayTag::RequestGameplayTag(Reserva?TEXT("Lyra.ShooterGame.Weapon.SpareAmmo"):TEXT("Lyra.ShooterGame.Weapon.MagazineAmmo"));
    struct FParametros { FGameplayTag Tag; int32 Valor; } Args{Tag,0};
    Item->ProcessEvent(Item->FindFunctionChecked(TEXT("GetStatTagStackCount")),&Args);
    const int32 Antes=Args.Valor;
    if (Novo>=0 && Novo!=Antes)
    {
        Args.Valor=FMath::Abs(Novo-Antes);
        Item->ProcessEvent(Item->FindFunctionChecked(Novo>Antes?TEXT("AddStatTagStack"):TEXT("RemoveStatTagStack")),&Args);
    }
    return Antes;
}
}

UCRColeteGE::UCRColeteGE()
{
    DurationPolicy=EGameplayEffectDurationType::Infinite;
    auto& Mod=Modifiers.AddDefaulted_GetRef();
    Mod.Attribute=ULyraHealthSet::GetDamageAttribute();
    Mod.ModifierOp=EGameplayModOp::MultiplyAdditive;
    Mod.ModifierMagnitude=FScalableFloat(.7f);
}

UCRKitAbility::UCRKitAbility()
{
    InstancingPolicy=EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy=EGameplayAbilityNetExecutionPolicy::ServerOnly;
}
void UCRKitAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,const FGameplayAbilityActorInfo* Info,const FGameplayAbilityActivationInfo Ativacao,const FGameplayEventData* Evento)
{
    Pulsos=0;
    GetWorld()->GetTimerManager().SetTimer(Relogio,this,&ThisClass::Pulso,1,true);
}
void UCRKitAbility::Pulso()
{
    AActor* Avatar=GetAvatarActorFromActorInfo();
    auto* H=Avatar?Avatar->FindComponentByClass<ULyraHealthComponent>():nullptr;
    auto* ASC=GetAbilitySystemComponentFromActorInfo();
    if (!H || !ASC || H->IsDeadOrDying()) {EndAbility(CurrentSpecHandle,CurrentActorInfo,CurrentActivationInfo,false,true); return;}
    auto Spec=ASC->MakeOutgoingSpec(ULyraGameData::Get().HealGameplayEffect_SetByCaller.LoadSynchronous(),1,ASC->MakeEffectContext());
    if (Spec.IsValid())
    {
        Spec.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Heal,10);
        ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
    }
    if (++Pulsos==5) EndAbility(CurrentSpecHandle,CurrentActorInfo,CurrentActivationInfo,false,false);
}
void UCRKitAbility::EndAbility(const FGameplayAbilitySpecHandle H,const FGameplayAbilityActorInfo* I,const FGameplayAbilityActivationInfo A,bool R,bool Cancelar)
{
    GetWorld()->GetTimerManager().ClearTimer(Relogio);
    Super::EndAbility(H,I,A,R,Cancelar);
}

ACRCaixa::ACRCaixa()
{
    bReplicates=true;
    SetNetCullDistanceSquared(8000.f*8000);
    auto* Corpo=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Bau"));
    SetRootComponent(Corpo);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cubo(TEXT("/Engine/BasicShapes/Cube.Cube"));
    Corpo->SetStaticMesh(Cubo.Object);
    Corpo->SetWorldScale3D(FVector(.82,.5,.42));
    Corpo->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Corpo->SetCanEverAffectNavigation(false);
    Corpo->SetCastShadow(false);
}
void ACRCaixa::BeginPlay()
{
    Super::BeginPlay();
    if(!UCRPontos::Ativo(GetWorld()))return;
    if(auto* Bau=LoadObject<UStaticMesh>(nullptr,TEXT("/CalmonRoyale/Pontos/SM_H52_Bau.SM_H52_Bau")))
    {
        auto* C=CastChecked<UStaticMeshComponent>(GetRootComponent());
        C->SetStaticMesh(Bau);C->SetWorldScale3D(FVector::OneVector);
        C->SetCastShadow(true);
    }
}
UCRBolsaComponent::UCRBolsaComponent()
{
    SetIsReplicatedByDefault(true);
    PrimaryComponentTick.bCanEverTick=true;
}
void UCRBolsaComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UCRBolsaComponent,Serra);
    DOREPLIFETIME(UCRBolsaComponent,Kits);
    DOREPLIFETIME(UCRBolsaComponent,bColete);
}
void UCRBolsaComponent::Preparar()
{
    if (!GetOwner()->FindComponentByClass<ULyraInventoryManagerComponent>())
    {
        auto* Inv=NewObject<ULyraInventoryManagerComponent>(GetOwner());
        Inv->RegisterComponent();
    }
    if (!Cast<APlayerController>(GetOwner())){SetComponentTickEnabled(UCRPontos::Ativo(GetWorld()));SetComponentTickInterval(.22f);}
    Esvaziar(false);
}
int32 UCRBolsaComponent::Armas() const
{
    int32 N=0;
    if (auto* B=CRBolsa::Barra(GetOwner()))
        for (auto* I:B->GetSlots()) if (I) ++N;
    return N;
}

void UCRBolsaComponent::Repor6()
{
    if(auto* Barra6=CRBolsa::Barra(GetOwner()))
    {
        auto Slots6=Barra6->GetSlots();int Id6=Barra6->GetActiveSlotIndex();
        if(!Slots6.IsValidIndex(Id6)||!Slots6[Id6])return;
        const int Limite6=Cast<APlayerController>(GetOwner())?(Id6==0?12:Id6==1?8:30):30;
        int Falta6=Limite6-CRBolsa::Valor(Slots6[Id6],false);
        if(Falta6>0){Disparos6+=Falta6;CRBolsa::Valor(Slots6[Id6],false,Limite6);}
        CRBolsa::Valor(Slots6[Id6],true,120);
    }
}
bool UCRBolsaComponent::Guardar(FCRItem Item)
{
    AController* C=CastChecked<AController>(GetOwner());
    if (!C->HasAuthority() || !C->GetPawn()) return false;
    auto* F=GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
    if (!F || !F->Loot || !F->Loot->Territorio) return false;
    auto* T=F->Loot->Territorio.Get();
    auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(C->PlayerState);
    auto* Inv=C->FindComponentByClass<ULyraInventoryManagerComponent>();
    auto* B=CRBolsa::Barra(C);
    if (!ASC || !Inv || !B) return false;
    if (Item.Tipo==ECRItem::Colete)
    {
        if (bColete) return false;
        Protecao=ASC->ApplyGameplayEffectToSelf(GetDefault<UCRColeteGE>(),1,ASC->MakeEffectContext());
        bColete=Protecao.IsValid();
        return bColete;
    }
    if (Item.Tipo==ECRItem::Kit) {++Kits; return true;}
    if (Item.Tipo==ECRItem::Cura)
    {
        auto* H=C->GetPawn()->FindComponentByClass<ULyraHealthComponent>();
        if (!H || H->GetHealth()>=H->GetMaxHealth() || !T->Cura) return false;
        ASC->ApplyGameplayEffectToSelf(T->Cura.GetDefaultObject(),1,ASC->MakeEffectContext());
        return true;
    }
    const auto Itens=B->GetSlots();
    if (Item.Tipo==ECRItem::Municao)
    {
        int32 Ativo=B->GetActiveSlotIndex();
        if (!Itens.IsValidIndex(Ativo) || !Itens[Ativo]) return false;
        int32 Anterior=CRBolsa::Valor(Itens[Ativo],true);
        CRBolsa::Valor(Itens[Ativo],true,Anterior+F->Config->ReservaMunicao);
        return true;
    }
    int32 Livre=Itens.IndexOfByKey(nullptr);
    if (Livre<0 || Livre>2 || !T->Definicoes.IsValidIndex(int32(Item.Tipo))) return false;
    TSubclassOf<ULyraInventoryItemDefinition> Classe=T->Definicoes[int32(Item.Tipo)]->InventoryItemDefinition;
    if (Item.Definicao) Classe=Item.Definicao;
    if (!Classe.GetGCPtr()) return false;
    auto* Inst=Inv->AddItemDefinition(Classe,1);
    if (!Inst) return false;
    if (Item.Reserva>=0) CRBolsa::Valor(Inst,true,Item.Reserva);
    if (Item.Carga>=0) CRBolsa::Valor(Inst,false,Item.Carga);
    if(Item.bSerra)Serra|=1<<Livre;else Serra&=~(1<<Livre);
    CRBolsa::Slot(B,Livre,Inst);
    return true;
}

ACRCaixa* UCRBolsaComponent::Esvaziar(bool bCaixa)
{
    auto* C=CastChecked<AController>(GetOwner());
    if (!C->HasAuthority()) return nullptr;
    auto* B=CRBolsa::Barra(C);
    auto* Inv=C->FindComponentByClass<ULyraInventoryManagerComponent>();
    TSet<ULyraInventoryItemInstance*> ComFoco;
    ACRCaixa* Bau=nullptr;
    if (bCaixa && C->GetPawn())
    {
        FVector A=C->GetPawn()->GetActorLocation();
        FHitResult Hit;
        if (GetWorld()->LineTraceSingleByObjectType(Hit,A,A-FVector(0,0,30000),FCollisionObjectQueryParams(ECC_WorldStatic)))
            A=Hit.ImpactPoint+FVector(0,0,21);
        Bau=GetWorld()->SpawnActor<ACRCaixa>(A,FRotator::ZeroRotator);
    }
    if (B)
    {
        const auto Itens=B->GetSlots();
        for (int32 I=0;I<Itens.Num();++I)
            if (Itens[I])
            {
                if(I<3&&(Serra&(1<<I)))ComFoco.Add(Itens[I]);
                CRBolsa::Slot(B,I,nullptr);
            }
    }
    if (Inv)
        for (auto* Inst:Inv->GetAllItems())
            if (Inst)
            {
                if (Bau)
                {
                    FCRItem Item{ECRItem::Pistola};
                    Item.Definicao=Inst->GetItemDef().GetGCPtr().Get();
                    Item.bSerra=ComFoco.Contains(Inst);
                    Item.Reserva=CRBolsa::Valor(Inst,true);
                    Item.Carga=CRBolsa::Valor(Inst,false);
                    Bau->Classes.Add(Item.Definicao);
                    Bau->Itens.Add(Item);
                }
                Inv->RemoveItemInstance(Inst);
            }
    if (Bau)
    {
        if (bColete) Bau->Itens.Add(FCRItem{ECRItem::Colete});
        for (int32 I=0;I<Kits;++I) Bau->Itens.Add(FCRItem{ECRItem::Kit});
    }
    if (bColete)
        if (auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(C->PlayerState))
            ASC->RemoveActiveGameplayEffect(Protecao);
    Serra=0;
    bColete=false;
    Kits=0;
    return Bau;
}

void UCRBolsaComponent::ServerInteragir_Implementation(bool Kit)
{
    auto* C=CastChecked<AController>(GetOwner());
    auto* F=GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
    if (!C->GetPawn() || !F || !F->Loot || F->Posicao(C->PlayerState)!=0 || F->Fase==ECRFase::Fim) return;
    double T=GetWorld()->GetTimeSeconds();
    if (T-UltimoUso<.2) return;
    UltimoUso=T;
    if (!Kit) {F->Loot->Interagir(C->GetPawn()); return;}
    auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(C->PlayerState);
    auto* H=C->GetPawn()->FindComponentByClass<ULyraHealthComponent>();
    if (Kits<=0 || !ASC || !H || H->GetHealth()>=H->GetMaxHealth() || ASC->FindAbilitySpecFromClass(UCRKitAbility::StaticClass())) return;
    FGameplayAbilitySpec Spec(UCRKitAbility::StaticClass(),1);
    if (ASC->GiveAbilityAndActivateOnce(Spec).IsValid()) --Kits;
}
bool UCRBolsaComponent::Foco()const
{
    if(Serra)if(auto* B=CRBolsa::Barra(GetOwner()))
    {
        int N=B->GetActiveSlotIndex();
        return N>=0 && N<3 && (Serra&(1<<N));
    }
    return false;
}
bool UCRVisor::ModifyCamera(float Dt,FMinimalViewInfo& Vista)
{
    auto* PC=CameraOwner?CameraOwner->GetOwningPlayerController():nullptr;
    APawn* P=PC?PC->GetPawn().Get():nullptr;
    if(!P||PC->GetViewTarget()!=P||!UCRPontos::Ativo(P->GetWorld())){Mistura=0;return false;}
    auto* B=PC->FindComponentByClass<UCRBolsaComponent>();
    Mistura=FMath::FInterpTo(Mistura,(B&&B->Foco()&&!PC->bShowMouseCursor&&PC->IsInputKeyDown(EKeys::RightMouseButton))?1.f:0.f,Dt,13.f);
    if(auto* Car6=ACRVeiculo::Atual(P))
    {
        FVector Centro=Car6->GetActorLocation()+FVector(0,0,102);
        FRotator Rot6(-14,Car6->GetActorRotation().Yaw,0);
        FVector Dist=Centro-Rot6.Vector()*(Car6->Moto()?491:729);
        FHitResult T6;FCollisionQueryParams Par6(SCENE_QUERY_STAT(CameraVeiculo),false,Car6);Par6.AddIgnoredActor(P);
        bool Col=PC->GetWorld()->SweepSingleByObjectType(T6,Centro,Dist,FQuat::Identity,FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionShape::MakeSphere(20),Par6);
        Vista.Location=Col?T6.Location:Dist;Vista.Rotation=Rot6;Vista.FOV=79;return false;
    }
    FVector Olhos6=P->GetPawnViewLocation();
    bool Sob6=CR6::Telhados(PC,Dt);
    FHitResult H6;
    FCollisionQueryParams Q6(SCENE_QUERY_STAT(CRCamera),false,P);
    Q6.AddIgnoredActor(PC);
    bool Parede=PC->GetWorld()->SweepSingleByObjectType(H6,Olhos6,Vista.Location,FQuat::Identity,FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionShape::MakeSphere(11.f),Q6);
    Interior6=FMath::FInterpTo(Interior6,Sob6?.52f:0.f,Dt,15.f);
    Vista.Location=FMath::Lerp(Olhos6,Vista.Location,FMath::Min(Parede?FMath::Max(0.f,H6.Time-.02f):1.f,1.f-Interior6));
    Vista.FOV=FMath::Lerp(Vista.FOV,FMath::Min(Vista.FOV,38.f),Mistura);
    return false;
}
void UCRBolsaComponent::TickComponent(float Dt,ELevelTick F,FActorComponentTickFunction* Fn)
{
    Super::TickComponent(Dt,F,Fn);
    if(auto* Dono=Cast<APlayerController>(GetOwner());Dono&&Dono->HasAuthority()&&Dono->GetPawn()&&UCRPontos::Ativo(GetWorld())&&GetWorld()->GetTimeSeconds()>=ProximoAuto)
    {
        ProximoAuto=GetWorld()->GetTimeSeconds()+.12;
        auto* Estado=GetWorld()->GetGameState()?GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>():nullptr;
        auto* Voo=Dono->GetPawn()->FindComponentByClass<UCRVooComponent>();
        if(Estado && Estado->Loot && Estado->Fase!=ECRFase::Fim && Estado->Posicao(Dono->PlayerState)==0 && Voo && Voo->Estado==ECRVoo::Solo)
            Estado->Loot->Interagir(Dono->GetPawn(),true);
    }
    if(auto* Condutor=Cast<AController>(GetOwner());Condutor&&Condutor->GetPawn()&&(Condutor->HasAuthority()||Condutor->IsLocalController()))
    {
        if(auto* Barra6=CRBolsa::Barra(Condutor))
        {
            auto Slots6=Barra6->GetSlots();int Id6=Barra6->GetActiveSlotIndex();
            auto* Item6=Slots6.IsValidIndex(Id6)?Slots6[Id6]:nullptr;
            int Carga6=Item6?CRBolsa::Valor(Item6,false):0;
            if(Item6&&ArmaAnterior6.Get()==Item6&&Carga6<UltimaCarga6)
            {
                CR6::Estouro(GetWorld(),Condutor->GetPawn()->GetActorLocation());
                FVector De6;FRotator Rot6;Condutor->GetPlayerViewPoint(De6,Rot6);
                FHitResult Hit6;FCollisionQueryParams Teste6(SCENE_QUERY_STAT(CRVeiculo),false,Condutor->GetPawn());
                if(Condutor->HasAuthority()&&Cast<APlayerController>(Condutor)&&GetWorld()->LineTraceSingleByChannel(Hit6,De6,De6+Rot6.Vector()*21900,ECC_Visibility,Teste6))
                    if(auto* Alvo6=Cast<ACRVeiculo>(Hit6.GetActor()))Alvo6->Ferir(38);
            }
            ArmaAnterior6=Item6;UltimaCarga6=Carga6;
        }
    }
    if (auto* PC=Cast<APlayerController>(GetOwner());PC && PC->IsLocalController())
    {
        if(UCRPontos::Ativo(GetWorld())&&GetWorld()->GetGameState())
            if(auto* Estado=GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();Estado&&Estado->Painel)
            {
                if(PC->PlayerCameraManager&&!PC->PlayerCameraManager->FindCameraModifierByClass(UCRVisor::StaticClass()))
                    PC->PlayerCameraManager->AddNewCameraModifier(UCRVisor::StaticClass());
                Estado->Painel->LerTeclas();
                if(Estado->Painel->Aberto)return;
            }
        if (PC->WasInputKeyJustPressed(EKeys::E)) ServerInteragir(false);
        if (PC->WasInputKeyJustPressed(EKeys::H)) ServerInteragir(true);
    }
}

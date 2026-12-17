#include "CRVoo.h"
#include "CRPontos.h"
#include "CRConfigPartida.h"
#include "CRFluxoPartidaComponent.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "CRModelo.h"
#include "Components/WorldPartitionStreamingSourceComponent.h"
#include "Net/UnrealNetwork.h"
#include "InputCoreTypes.h"

UCRSaltoAbility::UCRSaltoAbility()
{
    InstancingPolicy=EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy=EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UCRSaltoAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,const FGameplayAbilityActorInfo* Info,const FGameplayAbilityActivationInfo Ativacao,const FGameplayEventData* Evento)
{
    auto* V=Info->AvatarActor.IsValid()?Info->AvatarActor->FindComponentByClass<UCRVooComponent>():nullptr;
    if (V) V->AtivarQueda();
    EndAbility(Handle,Info,Ativacao,false,!V);
}

UCRVooComponent::UCRVooComponent()
{
    PrimaryComponentTick.bCanEverTick=true;
    SetIsReplicatedByDefault(true);
}

void UCRVooComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UCRVooComponent,Estado);
    DOREPLIFETIME(UCRVooComponent,Aviao);
    DOREPLIFETIME(UCRVooComponent,Indice);
    DOREPLIFETIME_CONDITION(UCRVooComponent,Posicao,COND_OwnerOnly);
    DOREPLIFETIME(UCRVooComponent,Rumo);
}

void UCRVooComponent::Embarcar(ACRAviao* Rota,UCRConfigPartida* Dados,int32 Cor)
{
    check(GetOwner()->HasAuthority());
    SetComponentTickInterval(0.f);
    DadosVoo=Dados;
    Indice=Cor;
    Aviao=Rota;
    Rumo=Olhar=Rota->GetActorRotation().Yaw;
    Quando=FMath::FRandRange(.07f,.93f);
    Estado=ECRVoo::Bordo;
    Posicao=Rota->GetActorLocation();
    GetOwner()->SetActorHiddenInGame(true);
    GetOwner()->SetActorLocation(Posicao,false,nullptr,ETeleportType::TeleportPhysics);
    GetOwner()->ForceNetUpdate();
}

void UCRVooComponent::ServerComando_Implementation(float Frente,float Lado,float Direcao)
{
    if (!FMath::IsFinite(Frente) || !FMath::IsFinite(Lado) || !FMath::IsFinite(Direcao)) return;
    if (Estado!=ECRVoo::Livre && Estado!=ECRVoo::Aberto) return;
    Avanco=FMath::Clamp(Frente,-1.f,1.f);
    Curva=FMath::Clamp(Lado,-1.f,1.f);
    Olhar=FRotator::NormalizeAxis(Direcao);
}

void UCRVooComponent::ServerSalto_Implementation(bool bAbrir)
{
    if (Estado==ECRVoo::Livre && bAbrir)
    {
        Estado=ECRVoo::Aberto;
        GetOwner()->ForceNetUpdate();
    }
    else if (Estado==ECRVoo::Bordo && !bAbrir)
    {
        auto* P=CastChecked<ACharacter>(GetOwner());
        if (auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(P->GetPlayerState()))
        {
            FGameplayAbilitySpec Spec(UCRSaltoAbility::StaticClass(),1);
            ASC->GiveAbilityAndActivateOnce(Spec);
        }
    }
}

void UCRVooComponent::AtivarQueda()
{
    if (!GetOwner()->HasAuthority() || Estado!=ECRVoo::Bordo || !Aviao) return;
    ACharacter* P=CastChecked<ACharacter>(GetOwner());
    auto* M=P->GetCharacterMovement();
    Gravidade=M->GravityScale;
    Controle=M->AirControl;
    M->GravityScale=1.5f;
    M->AirControl=.8f;
    M->SetMovementMode(MOVE_Falling);
    // O servidor integra a velocidade sem o limite de queda do volume de física do mapa.
    M->SetComponentTickEnabled(false);
    P->SetActorHiddenInGame(false);
    Posicao=Aviao->GetActorLocation()-FVector(0,0,420);
    P->SetActorLocationAndRotation(Posicao,FRotator(0,Rumo,0),false,nullptr,ETeleportType::TeleportPhysics);
    // Um controlador de IA não é fonte de streaming. Solicita somente a vizinhança do pouso.
    if(Cast<AAIController>(P->GetController()) && !P->FindComponentByClass<UWorldPartitionStreamingSourceComponent>())
    {
        auto* Fonte=NewObject<UWorldPartitionStreamingSourceComponent>(P);
        FStreamingSourceShape Forma;
        Forma.bUseGridLoadingRange=false;
        Forma.Radius=9800;
        Fonte->Shapes.Add(Forma);
        Fonte->Priority=EStreamingSourcePriority::Low;
        Fonte->EnableStreamingSource();
        Fonte->RegisterComponent();
    }
    Estado=ECRVoo::Livre;
    P->ForceNetUpdate();
}

void UCRVooComponent::Pousar(FVector Local)
{
    auto* P=CastChecked<ACharacter>(GetOwner());
    auto* M=P->GetCharacterMovement();
    Posicao=Local;
    P->SetActorLocation(Local,false,nullptr,ETeleportType::TeleportPhysics);
    P->SetActorEnableCollision(true);
    M->SetComponentTickEnabled(true);
    M->StopMovementImmediately();
    M->GravityScale=Gravidade;
    M->AirControl=Controle;
    M->SetMovementMode(MOVE_Walking);
    Estado=ECRVoo::Solo;
    if (auto* IA=Cast<AAIController>(P->GetController()))
        if (auto* F=GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>()) F->IniciarBot(IA);
#if WITH_EDITOR
    if(bEnsaiado)UE_LOG(LogTemp,Display,TEXT("E4_TESTE pouso %d erro=%.2fm z=%.1f"),Indice,FVector::Dist2D(DestinoProva,Local)*.01,Local.Z);
#endif
    UE_LOG(LogTemp,Display,TEXT("CR_POUSO id=%d auto=%d local=%s"),Indice,bAutomatico,*Local.ToCompactString());
    P->ForceNetUpdate();
}

void UCRVooComponent::Descer(float Dt)
{
    auto* P=CastChecked<ACharacter>(GetOwner());
    auto* M=P->GetCharacterMovement();
    const float Meio=P->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()+2.f;
    FVector A=P->GetActorLocation();
    FHitResult Hit;
    FCollisionQueryParams Consulta(SCENE_QUERY_STAT(CRAltura),false,P);
    bool bPiso=GetWorld()->LineTraceSingleByObjectType(Hit,A,FVector(A.X,A.Y,-30000),
        FCollisionObjectQueryParams(ECC_WorldStatic),Consulta);
    Altura=bPiso?float(A.Z-Hit.ImpactPoint.Z)-Meio:float(A.Z-9000);
    if (Estado==ECRVoo::Livre && Altura<=DadosVoo->AbrirAcima*100)
    {
        bAutomatico=true;
        ServerSalto(true);
    }
    const bool bAberto=Estado==ECRVoo::Aberto;
#if WITH_EDITOR
    if(bAberto&&!bEnsaiado&&Indice>=1&&UCRPontos::Dados()&&((Indice<=7&&Indice<=UCRPontos::Dados()->Lugares.Num())||UCRPontos::Dados()->Destinos.IsValidIndex(Indice-8))&&Cast<AAIController>(P->GetController())&&
        (FString(FCommandLine::Get()).Contains(TEXT("-CRRealismo=E4_05"))||FString(FCommandLine::Get()).Contains(TEXT("-CRRealismo=E4_Final"))||FString(FCommandLine::Get()).Contains(TEXT("-CRRealismo=E4_Jogo"))))
    {
        const double Y[]={940,1480,539,830,450,736,700};
        bEnsaiado=true;Rumo=Olhar=-90;Avanco=Curva=0;
        if(Indice>7)DestinoProva=UCRPontos::Dados()->Destinos[Indice-8];
        else DestinoProva=UCRPontos::Dados()->Origem(Indice-1)+FVector(0,Y[Indice-1],100*UCRPontos::Dados()->Lugares[Indice-1].Altitude);
        A=DestinoProva+FVector(0,11200,7000+Meio);
        P->SetActorLocation(A,false,nullptr,ETeleportType::TeleportPhysics);
        Posicao=A;
        return;
    }
#endif
    if (bAberto)
    {
        Rumo=FRotator::NormalizeAxis(Rumo+Curva*DadosVoo->GiroGraus*Dt);
        Queda=DadosVoo->VelocidadeVertical*100;
    }
    else
    {
        Rumo=FMath::FixedTurn(Rumo,Olhar,150.f*Dt);
        const float Terminal=(Avanco>.5f?DadosVoo->TerminalMergulho:DadosVoo->TerminalLivre)*100;
        Queda=FMath::Min(Terminal,Queda+FMath::Abs(M->GetGravityZ())*Dt);
    }
    const FRotator Rot(0,Rumo,0);
    FVector V=Rot.Vector()*(bAberto?DadosVoo->VelocidadeHorizontal*100:850+Avanco*800);
    if (!bAberto) V+=FRotationMatrix(Rot).GetUnitAxis(EAxis::Y)*Curva*1500*M->AirControl;
    V.Z=-Queda;
    FVector B=A+V*Dt;
    const double Limite=UCRPontos::Ativo(GetWorld())?99700.:98400.;
    B.X=FMath::Clamp(B.X,-Limite,Limite);
    B.Y=FMath::Clamp(B.Y,-Limite,Limite);
    if (bPiso && Altura<=Queda*Dt+3)
    {
        Pousar(Hit.ImpactPoint+FVector(0,0,Meio));
        return;
    }
    if (!bPiso && B.Z<9300) return; // aguarda a célula do World Partition
    FHitResult Obstaculo;
    if (GetWorld()->SweepSingleByObjectType(Obstaculo,A,B,FQuat::Identity,FCollisionObjectQueryParams(ECC_WorldStatic),
        FCollisionShape::MakeCapsule(32.f,Meio-4),Consulta))
    {
        if (M->IsWalkable(Obstaculo)) { Pousar(Obstaculo.Location+FVector(0,0,5)); return; }
        B=Obstaculo.Location+Obstaculo.Normal*4;
        Rumo+=25.f;
    }
    M->Velocity=V;
    Posicao=B;
    P->SetActorLocationAndRotation(B,Rot,false,nullptr,ETeleportType::TeleportPhysics);
}

void UCRVooComponent::EncerrarCamera()
{
    auto* P=Cast<ACharacter>(GetOwner());
    if (IsValid(Camera))
    {
        if (P)
            if (auto* PC=Cast<APlayerController>(P->GetController());PC && PC->GetViewTarget()==Camera) PC->SetViewTarget(P);
        Camera->Destroy();
        Camera=nullptr;
    }
}

void UCRVooComponent::Apresentar()
{
    auto* P=CastChecked<ACharacter>(GetOwner());
    if (Estado==ECRVoo::Solo)
    {
        if (Cobertura) { Cobertura->DestroyComponent(); Cobertura=nullptr; }
        EncerrarCamera();
        if (!P->HasAuthority() && P->IsLocallyControlled())
        {
            P->SetActorLocation(Posicao,false,nullptr,ETeleportType::TeleportPhysics);
            P->SetActorEnableCollision(true);
            auto* M=P->GetCharacterMovement();
            M->StopMovementImmediately();
            M->SetComponentTickEnabled(true);
            M->SetMovementMode(MOVE_Walking);
        }
        SetComponentTickEnabled(false);
    }
    else if (Estado==ECRVoo::Aberto && GetNetMode()!=NM_DedicatedServer && !Cobertura)
    {
Cobertura=NewObject<UStaticMeshComponent>(P);
        Cobertura->SetupAttachment(P->GetRootComponent());
        Cobertura->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Cobertura->SetCanEverAffectNavigation(false);
        Cobertura->SetCastShadow(false);
        Cobertura->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/CalmonRoyale/Voo/SM_CR_Velame.SM_CR_Velame")));
        Cobertura->RegisterComponent();
        CRModelo::Pintar(Cobertura,Indice);

    }
}

void UCRVooComponent::AtualizarLocal(float Dt)
{
    auto* P=CastChecked<ACharacter>(GetOwner());
    auto* PC=Cast<APlayerController>(P->GetController());
    if (!PC || !PC->IsLocalController()) return;
    if (!P->HasAuthority())
    {
        P->GetCharacterMovement()->SetComponentTickEnabled(false);
        P->SetActorLocation(FMath::VInterpTo(P->GetActorLocation(),Posicao,Dt,20),false,nullptr,ETeleportType::TeleportPhysics);
    }
    if (!Camera)
    {
        FActorSpawnParameters Params;
        Params.ObjectFlags|=RF_Transient;
        Camera=GetWorld()->SpawnActor<ACameraActor>(ACameraActor::StaticClass(),P->GetActorLocation(),FRotator::ZeroRotator,Params);
        if (Camera)
        {
            Camera->GetCameraComponent()->bConstrainAspectRatio=false;
            Camera->GetCameraComponent()->SetFieldOfView(92.f);
        }
    }
    const bool bBordo=Estado==ECRVoo::Bordo;
    if (Camera)
    {
        const FRotator Rot(bBordo?-18:(Estado==ECRVoo::Aberto?-13:-23),bBordo?Rumo+24:Rumo,0);
        FVector Alvo=bBordo && Aviao?Aviao->GetActorLocation():P->GetActorLocation()+FVector(0,0,Estado==ECRVoo::Aberto?180:85);
        Camera->SetActorLocationAndRotation(Alvo-Rot.Vector()*(bBordo?2560.:(Estado==ECRVoo::Aberto?860.:670.)),Rot);
        if (PC->GetViewTarget()!=Camera) PC->SetViewTarget(Camera);
    }
    bool bPular=PC->WasInputKeyJustPressed(EKeys::SpaceBar)||PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Bottom);
    if (bBordo && (bPular || PC->WasInputKeyJustPressed(EKeys::F))) ServerSalto(false);
    else if (!bBordo && bPular) ServerSalto(true);
    if (!bBordo && (Envio-=Dt)<=0)
    {
        Envio=.066f;
        ServerComando(float(PC->IsInputKeyDown(EKeys::W))-float(PC->IsInputKeyDown(EKeys::S)),
            float(PC->IsInputKeyDown(EKeys::D))-float(PC->IsInputKeyDown(EKeys::A)),PC->GetControlRotation().Yaw);
    }
}

void UCRVooComponent::TickComponent(float Delta,ELevelTick Tipo,FActorComponentTickFunction* Fn)
{
    Super::TickComponent(Delta,Tipo,Fn);
    auto* P=CastChecked<ACharacter>(GetOwner());
    if (P->HasAuthority() && DadosVoo)
    {
        if (Estado==ECRVoo::Bordo && Aviao)
        {
            Posicao=Aviao->GetActorLocation();
            P->SetActorLocation(Posicao,false,nullptr,ETeleportType::TeleportPhysics);
            const float T=Aviao->Progresso();
            if (T>=1 || (Cast<AAIController>(P->GetController()) && T>=Quando))
            {
                bEjetado=T>=1;
                ServerSalto(false);
            }
        }
        else if (Estado==ECRVoo::Livre || Estado==ECRVoo::Aberto)
        {
            float Restante=FMath::Min(.25f,Delta);
            while (Restante>0 && Estado!=ECRVoo::Solo)
            {
                float D=FMath::Min(.05f,Restante);
                Descer(D);
                Restante-=D;
            }
        }
    }
    if (Estado!=Ultimo) { Ultimo=Estado; Apresentar(); }
    if (Estado!=ECRVoo::Solo && P->IsLocallyControlled() && P->IsPlayerControlled()) AtualizarLocal(Delta);
}

void UCRVooComponent::EndPlay(const EEndPlayReason::Type Motivo)
{
    EncerrarCamera();
    Super::EndPlay(Motivo);
}

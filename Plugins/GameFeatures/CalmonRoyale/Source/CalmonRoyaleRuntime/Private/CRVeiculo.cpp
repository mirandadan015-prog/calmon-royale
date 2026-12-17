#include "CRVeiculo.h"
#include "CRSeis.h"
#include "CRTrajes.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/CapsuleComponent.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Sound/SoundWaveProcedural.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

UCRDianteira::UCRDianteira()
{
    AxleType=EAxleType::Front;WheelRadius=34;WheelWidth=19;MaxSteerAngle=35;
    bAffectedBySteering=true;bAffectedByEngine=false;FrictionForceMultiplier=2.2f;
}
UCRTraseira::UCRTraseira()
{
    AxleType=EAxleType::Rear;WheelRadius=34;WheelWidth=19;MaxSteerAngle=0;
    bAffectedByEngine=true;bAffectedByHandbrake=true;FrictionForceMultiplier=2.3f;
}
ACRVeiculo::ACRVeiculo()
{
    PrimaryActorTick.bCanEverTick=true;bReplicates=true;SetReplicateMovement(true);SetNetCullDistanceSquared(46000.f*46000);
    Casco=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Chassi"));SetRootComponent(Casco);
    Casco->SetCollisionProfileName(TEXT("Vehicle"));Casco->SetCanEverAffectNavigation(false);
    Motor=CreateDefaultSubobject<UAudioComponent>(TEXT("Escapamento"));Motor->SetupAttachment(Casco);Motor->bAutoActivate=false;
}
void ACRVeiculo::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps)const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);DOREPLIFETIME(ACRVeiculo,Tipo);
    DOREPLIFETIME(ACRVeiculo,Pessoas);DOREPLIFETIME(ACRVeiculo,Vida);
}
void ACRVeiculo::BeginPlay()
{
    Super::BeginPlay();if(HasAuthority())Pessoas.SetNum(Moto()?2:4);Visual();
}
void ACRVeiculo::Visual()
{
    if(Tipo<0||Tipo>3)return;
    if(!Rodas.Num())
    {
        static const TCHAR* N[]={TEXT("Compacto"),TEXT("Popular"),TEXT("Picape"),TEXT("Mototaxi")};
        Casco->SetStaticMesh(CR6::Malha(4,N[Tipo]));
        auto* R=CR6::Malha(4,Moto()?TEXT("RodaMoto"):TEXT("Roda"));
        for(int I=0;I<(Moto()?2:4);I++)
        {
            auto* C=NewObject<UStaticMeshComponent>(this);C->SetupAttachment(Casco);C->SetStaticMesh(R);
            C->SetCollisionEnabled(ECollisionEnabled::NoCollision);C->SetCanEverAffectNavigation(false);
            C->SetRelativeLocation(FVector(Moto()?(I?-.72:.72)*100:I<2?131:-134,Moto()?0:I%2?84:-84,-38));C->RegisterComponent();Rodas.Add(C);
        }
        SetActorTickEnabled(false);
    }
    if(Vida<=0&&!Explodiu)
    {
        Explodiu=true;Motor->Stop();SetActorTickEnabled(false);
        if(GetNetMode()!=NM_DedicatedServer)
        {
            auto* Chama=LoadObject<UNiagaraSystem>(nullptr,TEXT("/Game/Effects/Particles/Impacts/NS_ImactSparksCharacter.NS_ImactSparksCharacter"));
            for(int I=0;I<8&&Chama;++I)UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),Chama,GetActorLocation()+FVector(FMath::VRand()*88),FRotator(0,I*45,0),FVector(4));
            auto* Luz=NewObject<UPointLightComponent>(this);Luz->SetupAttachment(Casco);Luz->SetRelativeLocation(FVector(0,0,175));Luz->SetLightColor(FLinearColor(1,.17,.01));Luz->SetIntensity(260000);Luz->SetAttenuationRadius(1200);Luz->RegisterComponent();
        }
        if(HasAuthority())SetLifeSpan(1.1f);
    }
}
void ACRVeiculo::Ocupar()
{
    for(auto& V:Anterior)if(auto* P=V.Get();P&&!Pessoas.Contains(P))
    {
        P->SetActorEnableCollision(true);P->SetActorHiddenInGame(false);P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    }
    Anterior.Reset();bool Ativo=false;
    for(auto& RefP:Pessoas)if(auto* P=RefP.Get();IsValid(P))
    {
        Anterior.Add(P);Ativo=true;
        P->SetActorEnableCollision(false);P->GetCharacterMovement()->DisableMovement();
        P->SetActorHiddenInGame(!Moto());
    }
    SetActorTickEnabled(Ativo);
    if(!Ativo){if(Rodar){Comando(0,0,true);Casco->SetSimulatePhysics(false);}Motor->Stop();if(Rodar){Rodar->SetHandbrakeInput(true);Rodar->SetThrottleInput(0);}return;}
    if(!Rodar&&HasAuthority())
    {
        Casco->SetSimulatePhysics(true);
        Rodar=NewObject<UChaosWheeledVehicleMovementComponent>(this);
        Rodar->SetUpdatedComponent(Casco);Rodar->SetRequiresControllerForInputs(false);
        Rodar->Mass=Moto()?226:Tipo==2?1540:1160;
        Rodar->EngineSetup.MaxTorque=Moto()?106:460;
        auto* Curva=Rodar->EngineSetup.TorqueCurve.GetRichCurve();
        Curva->AddKey(0,.52);Curva->AddKey(1700,1);Curva->AddKey(4500,.72);
        for(int I=0;I<Rodas.Num();I++)
        {
            FChaosWheelSetup& E=Rodar->WheelSetups.AddDefaulted_GetRef();
            E.WheelClass=I<Rodas.Num()/2?UCRDianteira::StaticClass():UCRTraseira::StaticClass();
            E.BoneName=FName(*FString::Printf(TEXT("Roda%d"),I));E.AdditionalOffset=Rodas[I]->GetRelativeLocation();
        }
        Rodar->RegisterComponent();
        Casco->SetCenterOfMass(FVector(0,0,Moto()?-37:-19));
    }
    if(Rodar){if(!Casco->IsSimulatingPhysics())Casco->SetSimulatePhysics(true);Rodar->SetOverrideController(Pessoas[0]?Pessoas[0]->GetController():nullptr);Rodar->SetHandbrakeInput(!Pessoas[0]);}
    if(GetWorld()->AllowAudioPlayback()&&!Motor->IsPlaying())
    {
        auto* Som=NewObject<USoundWaveProcedural>(Motor);Som->SetSampleRate(16000);Som->NumChannels=1;Som->Duration=INDEFINITELY_LOOPING_DURATION;
        FRandomStream Ruido(621);TArray<int16> PCM;float R=0;
        for(int I=0;I<32000;I++){R=.88f*R+.12f*Ruido.FRandRange(-1,1);float F=FMath::Frac(I*(Moto()?.0022f:.0031f)+R*.065f);PCM.Add(int16(11700*R+6100*FMath::Exp(-13*F)-463));}
        Som->OnSoundWaveProceduralUnderflow.BindLambda([PCM](USoundWaveProcedural* Onda,int32){Onda->QueueAudio(reinterpret_cast<const uint8*>(PCM.GetData()),PCM.Num()*2);});
        Som->QueueAudio(reinterpret_cast<uint8*>(PCM.GetData()),PCM.Num()*2);
        Motor->SetSound(Som);Motor->SetVolumeMultiplier(.32f);Motor->Play();
    }
}
ACRVeiculo* ACRVeiculo::Atual(APawn* P)
{
    if(!P)return nullptr;
    return Cast<ACRVeiculo>(P->GetAttachParentActor());
}
bool ACRVeiculo::Usar(ACharacter* P)
{
    if(!HasAuthority()||!IsValid(P))return false;
    int I=Pessoas.IndexOfByKey(P);
    if(I>=0)
    {
        FVector Saida;
        bool Espaco=false;
        for(double Lado:{-1.,1.})for(int Offset:{0,200,-200})
        {
            if(Espaco)break;
            Saida=GetActorLocation()+GetActorRightVector()*Lado*(Moto()?115:192)+GetActorForwardVector()*Offset+FVector(0,0,47);
            if(!GetWorld()->OverlapBlockingTestByChannel(Saida,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeCapsule(38,88),FCollisionQueryParams(SCENE_QUERY_STAT(SairCR),false,P))){Espaco=true;break;}
        }
        if(!Espaco&&Vida>0)return false;
        if(!Espaco)Saida=GetActorLocation()+FVector(0,0,220);
        P->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
        P->SetActorLocationAndRotation(Saida,FRotator(0,GetActorRotation().Yaw,0),false,nullptr,ETeleportType::TeleportPhysics);
        Pessoas[I]=nullptr;Ocupar();ForceNetUpdate();return true;
    }
    if(Vida<=0||Atual(P)||FVector::Dist(P->GetActorLocation(),GetActorLocation())>375)return false;
    I=Pessoas.IndexOfByKey(nullptr);if(I<0)return false;
    Pessoas[I]=P;Ocupar();
    P->AttachToComponent(Casco,FAttachmentTransformRules::SnapToTargetNotIncludingScale);
    P->SetActorRelativeLocation(FVector(Moto()?(I?-51:-9):I<2?36:-64,Moto()?0:I%2?36:-36,Moto()?32:14));
    if(!I)SetOwner(P->GetController());
    ForceNetUpdate();return true;
}
void ACRVeiculo::Comando(float Frente,float Lado,bool Freio)
{
    if(!Rodar||Vida<=0||!FMath::IsFinite(Frente)||!FMath::IsFinite(Lado))return;
    Freando=Freio;
    Acelerador=FMath::Clamp(Frente,-1.f,1.f);Angulo=FMath::Clamp(Lado,-1.f,1.f);
    UltimaOrdem=GetWorld()->GetTimeSeconds();
    Rodar->SetSteeringInput(Angulo);Rodar->SetHandbrakeInput(Freio);
    Rodar->SetThrottleInput(FMath::Max(0.f,Acelerador));Rodar->SetBrakeInput(FMath::Max(0.f,-Acelerador));
    Casco->WakeAllRigidBodies();
}
void ACRVeiculo::Ferir(float Dano)
{
    if(!HasAuthority()||Vida<=0)return;
    Vida=FMath::Max(0.f,Vida-FMath::Max(0.f,Dano));
    if(Vida<=0)
    {
        for(int I=0;I<Pessoas.Num();I++)if(Pessoas[I])Usar(Pessoas[I]);
        if(Casco->IsSimulatingPhysics())Casco->AddImpulse(FVector(0,0,385),NAME_None,true);
        Visual();
    }
    ForceNetUpdate();
}
void ACRVeiculo::Tick(float Dt)
{
    Super::Tick(Dt);if(Vida<=0)return;
    float V=FVector::DotProduct(GetVelocity(),GetActorForwardVector());
    if(HasAuthority()&&Rodar)
    {
        if(GetWorld()->GetTimeSeconds()-UltimaOrdem>.5&&!Freando)Comando(0,0,true);
        // Assistência para chassi rígido sem ossos de roda, na compressão da suspensão.
        FHitResult Chao;
        auto Centro=Casco->GetComponentLocation();
        if(GetWorld()->LineTraceSingleByObjectType(Chao,Centro+FVector(0,0,15),Centro-FVector(0,0,97),
            FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionQueryParams(SCENE_QUERY_STAT(CRSuspensao),false,this)))
        {
            const FVector Vel=Casco->GetPhysicsLinearVelocity();
            double Altura=Centro.Z-Chao.ImpactPoint.Z;
            double Apoio=FMath::Clamp(985.+(69.-Altura)*128.-Vel.Z*18.,0.,3400.);
            if(Altura<75)Casco->AddForce(FVector(0,0,Apoio),NAME_None,true);
            const FVector Dir=GetActorForwardVector(),Lado=GetActorRightVector();
            double Acel=Freando?-V*4.:FMath::Abs(Acelerador)>.05?
                FMath::Clamp((Acelerador*(Acelerador<0?730.:Moto()?2130.:2660.)-V)*1.4,-498.,Moto()?496.:358.):-V*.72;
            Casco->AddForce(Dir*Acel-Lado*FVector::DotProduct(Lado,Vel)*4.2,NAME_None,true);
            auto W0=Casco->GetPhysicsAngularVelocityInRadians();
            Casco->AddTorqueInRadians(FVector(0,0,(Angulo*FMath::Clamp(V/620.,-1.,1.)-W0.Z)*5.2),NAME_None,true);
        }
        if(Moto())
        {
            FVector Correcao=FVector::CrossProduct(GetActorUpVector(),FVector::UpVector);
            FVector W=Casco->GetPhysicsAngularVelocityInRadians();W.Z=0;
            Casco->AddTorqueInRadians(Correcao*185-W*19,NAME_None,true);
        }
    }
    Giro=FMath::Fmod(Giro+V*Dt*1.69f,360.f);
    for(int I=0;I<Rodas.Num();I++)Rodas[I]->SetRelativeRotation(FRotator(-Giro,I<Rodas.Num()/2?Angulo*32:0,0));
    if(Motor->IsPlaying())Motor->SetPitchMultiplier(.83f+FMath::Min(1.5f,FMath::Abs(V)*.00069f+FMath::Abs(Acelerador)*.3f));
}
void ACRVeiculo::Espalhar(UWorld* W)
{
    if(W->GetNetMode()==NM_Client)return;
    int Quant=0;
    const FVector2D Lugares[]={{495,397},{505,397},{-300,-37},{-215,-228},{-89,-125},{-627,-65},{655,790},{-424,-142},{-562,492},{-205,-424},{-650,-564},{-111,506},{176,-41},{336,-161},{723,-158},{428,-346},{876,-810},{333,788},{-72,-834},{836,462},{-301,886},{441,-618},{-830,-119},{674,878},{790,-563},{487,75},{174,389},{883,52},{76,-168},{616,-913},{937,365},{-716,620},{-770,-313},{779,719},{337,552},{-426,169}};
    for(auto XY:Lugares)
    {
        const int Tipo6=Quant==1?3:Quant%4;
        for(int Passo=0;Passo<75;Passo++)
        {
            FVector PT=FVector(XY*100,0)+FRotator(0,Passo*137.,0).Vector()*FMath::Sqrt(double(Passo))*410;
            FHitResult Hit;
            if(!W->LineTraceSingleByObjectType(Hit,PT+FVector(0,0,24000),PT-FVector(0,0,200),FCollisionObjectQueryParams(ECC_WorldStatic))||Hit.ImpactPoint.Z>32)continue;
            PT.Z=Hit.ImpactPoint.Z+74;
            if(W->OverlapBlockingTestByChannel(PT+FVector(0,0,21),FQuat::Identity,ECC_Pawn,FCollisionShape::MakeBox(FVector(248,133,86))))continue;
            FTransform Tr(FRotator::ZeroRotator,PT);
            auto* A=W->SpawnActorDeferred<ACRVeiculo>(StaticClass(),Tr,nullptr,nullptr,ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
            if(A){A->Tipo=Tipo6;A->Vida=A->Moto()?195:450;A->FinishSpawning(Tr);++Quant;}
            break;
        }
    }
    UE_LOG(LogTemp,Display,TEXT("E6 frota=%d"),Quant);
}

#include "CRVoo.h"
#include "CRPontos.h"
#include "CRConfigPartida.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/GameStateBase.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "CRModelo.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWaveProcedural.h"
#include "GameFramework/PlayerController.h"
#include "Misc/AutomationTest.h"

ACRAviao::ACRAviao()
{
    bReplicates=true;
    bAlwaysRelevant=true;
    PrimaryActorTick.bCanEverTick=true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Rota")));
auto Parte=[this](const TCHAR* Nome,FVector Centro)
    {
        auto* P=CreateDefaultSubobject<UStaticMeshComponent>(FName(Nome));
        P->SetupAttachment(RootComponent);
        P->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        P->SetCanEverAffectNavigation(false);
        P->SetCastShadow(false);
        P->SetRelativeLocation(Centro);
        return P;
    };
    Casco=Parte(TEXT("Feira"),FVector::ZeroVector);
    HeliceA=Parte(TEXT("Esquerda"),{349,-352,85});
    HeliceB=Parte(TEXT("Direita"),{349,352,85});
    Motor=CreateDefaultSubobject<UAudioComponent>(TEXT("MotorFeira"));
    Motor->SetupAttachment(RootComponent);
    Motor->bAutoActivate=false;
}

void ACRAviao::BeginPlay()
{
    Super::BeginPlay();
    if(GetNetMode()==NM_DedicatedServer)return;
    Casco->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/CalmonRoyale/Voo/SM_CR_Feira.SM_CR_Feira")));
    auto* Helice=LoadObject<UStaticMesh>(nullptr,TEXT("/CalmonRoyale/Voo/SM_CR_Helice.SM_CR_Helice"));
    HeliceA->SetStaticMesh(Helice);HeliceB->SetStaticMesh(Helice);
    for(auto* Parte:{Casco.Get(),HeliceA.Get(),HeliceB.Get()})CRModelo::Pintar(Parte);
    if(!Casco->GetStaticMesh()||!Helice) UE_LOG(LogTemp,Error,TEXT("CR_R2 Modelo de voo ausente"));
    if(!GetWorld()->AllowAudioPlayback())return;
    auto* Som=NewObject<USoundWaveProcedural>(Motor);
    Som->SetSampleRate(22050); Som->NumChannels=1;
    Som->Duration=INDEFINITELY_LOOPING_DURATION;
    // Pulsos de escape irregulares e ruído de fluxo de ar, sem gravações externas.
    FRandomStream Aleatorio(9801);
    TArray<int16> Amostras;
    Amostras.SetNumUninitialized(22050*2);
    float Fluxo=0;
    for(int I=0;I<Amostras.Num();I++)
    {
        const float T=float(I)/22050;
        Fluxo=.81f*Fluxo+.19f*Aleatorio.FRandRange(-1,1);
        const float P1=FMath::Frac(73.f*T+.10f*FMath::Sin(PI*3*T));
        const float P2=FMath::Frac(74.5f*T+.14f*FMath::Sin(PI*4*T));
        Amostras[I]=int16(7400*(FMath::Exp(-12*P1)+FMath::Exp(-12*P2)-.167f)+11200*Fluxo);
    }
    for(int I=0;I<32;I++) Som->QueueAudio(reinterpret_cast<const uint8*>(Amostras.GetData()),Amostras.Num()*sizeof(int16));
    Motor->SetSound(Som);
    Motor->Play();
}

void ACRAviao::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ACRAviao,Inicio);
    DOREPLIFETIME(ACRAviao,Fim);
    DOREPLIFETIME(ACRAviao,Partida);
    DOREPLIFETIME(ACRAviao,Duracao);
}

// Interseção da reta com o quadrado, com margem para o salto compulsório.
void ACRAviao::Rota(float Angulo,float Desvio,float Altura,FVector& A,FVector& B)
{
    const FVector R=FRotator(0,Angulo,0).Vector();
    const FVector O=FVector(-R.Y,R.X,0)*Desvio+FVector(0,0,Altura);
    double Min=-300000,Max=300000;
    for (int I=0;I<2;++I)
    {
        if (FMath::Abs(R[I])<1.e-7) continue;
        double X=(-93000-O[I])/R[I],Y=(93000-O[I])/R[I];
        Min=FMath::Max(Min,FMath::Min(X,Y));
        Max=FMath::Min(Max,FMath::Max(X,Y));
    }
    A=O+R*Min;
    B=O+R*Max;
}

void ACRAviao::Iniciar(const UCRConfigPartida& Config)
{
    const float Rumo=FMath::FRandRange(-180.f,180.f);
    float Desvio=FMath::FRandRange(-59000.f,59000.f);
    if(UCRPontos::Ativo(GetWorld()))
    {
        if(auto* D=UCRPontos::Dados();D&&D->Menores.Num()&&FMath::FRand()<.65f)
        {
            const FVector Pos=D->Menores[FMath::RandHelper(D->Menores.Num())].Origem();
            const FVector Perp=FRotator(0,Rumo+90,0).Vector();
            Desvio=FMath::Clamp(float(FVector::DotProduct(Pos,Perp)/1.04),-69800.f,69800.f);
        }
    }
    Rota(Rumo,Desvio,Config.AlturaAviao*100,Inicio,Fim);
#if WITH_EDITOR
    if(FParse::Param(FCommandLine::Get(),TEXT("CRRotaTeste")))Rota(0,0,Config.AlturaAviao*100,Inicio,Fim);
#endif
    Partida=GetWorld()->GetGameState()->GetServerWorldTimeSeconds();
    if(UCRPontos::Ativo(GetWorld()))
    {
        Inicio.X*=1.04; Inicio.Y*=1.04; Fim.X*=1.04;Fim.Y*=1.04;
    }
    Duracao=FVector::Distance(Inicio,Fim)/(100*FMath::Max(1.f,Config.VelocidadeAviao));
    SetActorLocationAndRotation(Inicio,(Fim-Inicio).Rotation());
    ForceNetUpdate();
}

float ACRAviao::Progresso() const
{
    auto* GS=GetWorld()->GetGameState();
    if (!GS || Duracao<=0) return 0;
    return FMath::Clamp(float((GS->GetServerWorldTimeSeconds()-Partida)/Duracao),0.f,1.f);
}

void ACRAviao::Tick(float Delta)
{
    Super::Tick(Delta);
if(HeliceA && HeliceB && GetNetMode()!=NM_DedicatedServer)
    {
        const float Angulo=FMath::Fmod(GetWorld()->GetTimeSeconds()*1740,360.f);
        HeliceA->SetRelativeRotation(FRotator(0,0,Angulo));
        HeliceB->SetRelativeRotation(FRotator(0,0,-Angulo+47));
        if(auto* PC=GetWorld()->GetFirstPlayerController())
        {
            FVector Olho;FRotator Rot;
            PC->GetPlayerViewPoint(Olho,Rot);
            Motor->SetVolumeMultiplier(.42f*FMath::Clamp(1.f-float(FVector::Distance(Olho,GetActorLocation()))/25000.f,0.f,1.f));
        }
    }

    if (Duracao>0) SetActorLocationAndRotation(FMath::Lerp(Inicio,Fim,Progresso()),(Fim-Inicio).Rotation());
}

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCRRotas,"Calmon.Rotas",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FCRRotas::RunTest(const FString&)
{
    for (int A=0;A<360;A+=3)
        for (float D:{-59000.f,0.f,59000.f})
        {
            FVector X,Y;
            ACRAviao::Rota(A,D,90000,X,Y);
            if (FMath::Max(X.GetAbs().GetMax(),Y.GetAbs().GetMax())>93001 ||
                FVector::Dist2D(X,Y)<50000 ||
                FMath::PointDistToSegment(FVector(0,0,90000),X,Y)>60000)
                return false;
        }
    return true;
}
#endif

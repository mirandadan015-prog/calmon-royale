#include "CRZona.h"
#include "CRPontos.h"
class UCRTerritorio;
namespace CRCidade { UCRTerritorio* Territorio(UWorld*); }
#include "CRFluxoPartidaComponent.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Net/UnrealNetwork.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/Pawn.h"
#include "System/LyraGameData.h"
#include "LyraGameplayTags.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystemComponent.h"
#include "Misc/AutomationTest.h"

ACRZona::ACRZona()
{
    bAlwaysRelevant=true;
    bReplicates=true;
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.TickInterval=.05f;
    Malha=CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Parede"));
    SetRootComponent(Malha);
    Malha->SetCanEverAffectNavigation(false);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Malha->SetCastShadow(false);
}

void ACRZona::BeginPlay()
{
    Super::BeginPlay();
    Territorio=CRCidade::Territorio(GetWorld());
    if (GetNetMode()!=NM_DedicatedServer && Territorio) CriarParede();
}

void ACRZona::CriarParede()
{
    // Faixas verticais com opacidade interpolada, uma seção e um único material aditivo.
    const float Z[]={-14000,-8100,-8000,8400,8500,8600,22000,22100};
    const float Alpha[]={.04f,.14f,.23f,.19f,.9f,.13f,.04f,.7f};
    TArray<FVector> V;
    TArray<FLinearColor> Cor;
    TArray<int32> Tri;
    constexpr int N=96;
    for (int J=0;J<8;++J)
        for (int I=0;I<N;++I)
        {
            const double A=I*2*PI/N;
            V.Add(FVector(FMath::Cos(A),FMath::Sin(A),Z[J]));
            Cor.Add(FLinearColor(.19f,.28f,1,Alpha[J]));
            const int K=J*N+I,L=J*N+(I+1)%N;
            if (J>0) Tri.Append({K-N,L-N,K,K,L-N,L});
        }
    Malha->CreateMeshSection_LinearColor(0,V,Tri,{}, {},Cor,{},false);
    Malha->SetMaterial(0,Territorio->Parede);
}

void ACRZona::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ACRZona,De);
    DOREPLIFETIME(ACRZona,Para);
    DOREPLIFETIME(ACRZona,Inicio);
    DOREPLIFETIME(ACRZona,Fim);
    DOREPLIFETIME(ACRZona,Etapa);
}

double ACRZona::Agora() const
{
    auto* GS=GetWorld()->GetGameState();
    return GS?GS->GetServerWorldTimeSeconds():0.;
}

FCRCirculo ACRZona::Escolher(FCRCirculo Origem,float NovoRaio,const TArray<FVector2D>& Casas,FRandomStream& R)
{
    FCRCirculo Melhor=Origem;
    Melhor.Raio=FMath::Clamp(NovoRaio,0.f,Origem.Raio);
    const double Max=FMath::Max(0.,double(Origem.Raio-Melhor.Raio)-1.);
    const double RaioDensidade=FMath::Clamp(double(Melhor.Raio)*.6,6000.,30000.);
    double Pontos=-1;
    for (int I=0;I<18;++I)
    {
        const double A=R.FRand()*2*PI;
        FVector2D P=Origem.Centro+FVector2D(FMath::Cos(A),FMath::Sin(A))*(Max*FMath::Sqrt(R.FRand()));
        if (I%3==0 && Casas.Num())
        {
            const FVector2D D=Casas[R.RandRange(0,Casas.Num()-1)]-Origem.Centro;
            P=Origem.Centro+D.GetSafeNormal()*FMath::Min(D.Size(),Max);
        }
        if (FMath::Abs(P.X)>93000 || FMath::Abs(P.Y)>93000) continue;
        int N=0;
        for (const FVector2D& C:Casas)
            N+=(C-P).SizeSquared()<RaioDensidade*RaioDensidade;
        const double Nota=(1+N)*(.5+R.FRand());
        if (Nota>Pontos) { Pontos=Nota; Melhor.Centro=P; }
    }
    return Melhor;
}

void ACRZona::Iniciar(UCRConfigPartida* Config)
{
    if (!HasAuthority() || !Config || Config->FasesZona.IsEmpty() || !Territorio) return;
    Dados=Config;
    Sorteio.GenerateNewSeed();
    Para.Raio=FMath::Max(UCRPontos::Ativo(GetWorld())?141600.f:142600.f,Dados->RaioInicialMetros*100);
    ProximoDano=Agora()+1;
    Proxima();
}

void ACRZona::Proxima()
{
    if (!HasAuthority() || !Dados || !Dados->FasesZona.IsValidIndex(Etapa+1)) return;
    const auto& F=Dados->FasesZona[++Etapa];
    De=Para;
    Para=Escolher(De,F.RaioMetros*100,Territorio->Casas,Sorteio);
    Inicio=Agora()+F.Espera;
    Fim=Inicio+FMath::Max(.1f,F.Fechamento);
    ForceNetUpdate();
}

FCRCirculo ACRZona::Atual() const
{
    const float T=FMath::Clamp(float((Agora()-Inicio)/FMath::Max(.01,Fim-Inicio)),0.f,1.f);
    FCRCirculo C;
    C.Raio=FMath::Lerp(De.Raio,Para.Raio,T);
    C.Centro=FMath::Lerp(De.Centro,Para.Centro,double(T));
    return C;
}

void ACRZona::AplicarDano()
{
    if (!HasAuthority() || !Dados || !Dados->FasesZona.IsValidIndex(Etapa)) return;
    auto* Fluxo=GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
    if (!Fluxo || Fluxo->Fase==ECRFase::Fim) return;
    auto Classe=ULyraGameData::Get().DamageGameplayEffect_SetByCaller.LoadSynchronous();
    if (!Classe) return;
    auto C=Atual();
    for (const auto& J:Fluxo->Lista)
    {
        if(UCRPontos::Ativo(GetWorld()) && Fluxo->Vivos<=1)break;
        if (J.Lugar || !IsValid(J.Estado) || !J.Estado->GetPawn()) continue;
        FVector2D P(J.Estado->GetPawn()->GetActorLocation());
        if (C.Raio>0 && (P-C.Centro).SizeSquared()<=FMath::Square(double(C.Raio))) continue;
        auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(J.Estado);
        if (!ASC) continue;
        auto Contexto=ASC->MakeEffectContext();
        Contexto.AddSourceObject(this);
        auto Efeito=ASC->MakeOutgoingSpec(Classe,1,Contexto);
        if (Efeito.IsValid())
        {
            Efeito.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Damage,Dados->FasesZona[Etapa].DanoPorSegundo);
            ASC->ApplyGameplayEffectSpecToSelf(*Efeito.Data.Get());
        }
    }
}

void ACRZona::Tick(float Dt)
{
    Super::Tick(Dt);
    if (Etapa<0) return;
    const double T=Agora();
    if (HasAuthority() && Dados)
    {
        if (T>=Fim && Etapa+1<Dados->FasesZona.Num()) Proxima();
        if (T>=ProximoDano) {ProximoDano+=1; AplicarDano();}
    }
    auto C=Atual();
    SetActorLocation(FVector(C.Centro,0));
    SetActorScale3D(FVector(FMath::Max(1.f,C.Raio),FMath::Max(1.f,C.Raio),1));
    Malha->SetVisibility(C.Raio>1);
}

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCRTesteZona,"Calmon.Zona.Contencao",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FCRTesteZona::RunTest(const FString&)
{
    FRandomStream R(975);
    for (int Caso=0;Caso<1000;++Caso)
    {
        FCRCirculo A;
        A.Raio=145000;
        for (float Raio:{70000.f,40000.f,20000.f,8000.f,0.f})
        {
            FCRCirculo B=ACRZona::Escolher(A,Raio,{},R);
            if (B.Raio!=Raio || (A.Centro-B.Centro).Size()+B.Raio>A.Raio) return false;
            A=B;
        }
    }
    return true;
}
#endif

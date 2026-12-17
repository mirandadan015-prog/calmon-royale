#include "CRZona.h"
#include "CRTrajes.h"
#include "GameFramework/GameStateBase.h"
#include "TimerManager.h"
namespace CR6
{
struct FTerminal6
{
    TWeakObjectPtr<UWorld> Mundo;
    TArray<TWeakObjectPtr<ACRModelo>> Pessoas;
    TArray<TWeakObjectPtr<UStaticMeshComponent>> Malas;
    TWeakObjectPtr<UStaticMeshComponent> Bus;
    FVector Base=FVector::ZeroVector;
    double Medo=-100,Adiante=0,Antes=-1;
    bool Proximo=false;
    FTimerHandle Timer;
    UStaticMeshComponent* Peca(AActor* Dono,UStaticMesh* M,FVector Local,bool Fixa)
    {
        auto* C=NewObject<UStaticMeshComponent>(Dono);Dono->AddInstanceComponent(C);
        C->SetCanEverAffectNavigation(false);C->SetStaticMesh(M);
        C->SetCollisionProfileName(Fixa?TEXT("BlockAll"):TEXT("NoCollision"));
        C->SetWorldLocation(Local);C->RegisterComponent();return C;
    }
    void Iniciar(UWorld* W)
    {
        Mundo=W;Base=UCRPontos::Dados()->Origem(3);
        auto* Dono=W->SpawnActor<AActor>();
        Peca(Dono,Malha(8,TEXT("Guiche")),Base+FVector(-715,-900,15),true);
        for(int I=0;I<2;++I)Peca(Dono,Malha(5,TEXT("Banco")),Base+FVector(385+I*216,-755,15),true);
        Bus=Peca(Dono,Malha(8,TEXT("Viacao")),Base+FVector(-420,-1730,6),false);
        for(TActorIterator<ACRBairro> It(W);It;++It)
        {
            TInlineComponentArray<Lote*> Grupos(*It);
            for(auto* C:Grupos)if(Chave(C->GetStaticMesh())==TEXT("Onibus"))
                for(int I=C->GetInstanceCount()-1;I>=0;--I)
                {
                    FTransform T;if(C->GetInstanceTransform(I,T,true)&&FVector::Dist2D(Base,T.GetLocation())<2950)C->RemoveInstance(I);
                }
        }
    }
    void Parar()
    {
        for(auto& P:Pessoas)if(P.IsValid())P->Destroy();
        for(auto& M:Malas)if(M.IsValid())M->DestroyComponent();
        Malas.Reset();Pessoas.Reset();Proximo=false;
    }
    void Andar()
    {
        UWorld* W=Mundo.Get();if(!W||!Bus.IsValid()||!W->GetGameState())return;
        auto* Partida=W->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
        auto* PC=W->GetFirstPlayerController();
        APawn* P=PC?PC->GetPawn().Get():nullptr;
        auto* T=P?P->FindComponentByClass<UCRTrajes>():nullptr;
        bool Ativo=T&&T->Catalogo.Num()>=6&&(!Partida||!Partida->Zona||Partida->Zona->Etapa<2)
            &&FVector::DistSquared(Base,P->GetActorLocation())<FMath::Square(16100.);
        if(!Ativo){if(Proximo){Parar();Bus->SetCollisionEnabled(ECollisionEnabled::NoCollision);}Bus->SetVisibility(false);return;}
        if(!Proximo)
        {
            for(int I=0;I<12;++I)
            {
                auto* M=W->SpawnActor<ACRModelo>();M->Vestir(T->Catalogo[I%6],nullptr);
                M->SetActorEnableCollision(false);M->SetActorTickEnabled(false);
                Pessoas.Add(M);
                Malas.Add(I%3!=1?Peca(Bus->GetOwner(),Malha(8,TEXT("Mala")),Base,false):nullptr);
            }
            Proximo=true;
        }
        double Agora=W->GetGameState()->GetServerWorldTimeSeconds();
        double Ciclo=FMath::Fmod(Agora+Adiante,142.);
        bool Fuga=Agora-Medo<9.;
        // Entra alinhado aos separadores e sai de ré pela própria baia.
        double Recuo=Ciclo<26.?FMath::Square(26.-Ciclo)*3.5:Ciclo<86.?0.:FMath::Square(FMath::Min(29.,Ciclo-86.))*3.1;
        FRotator Frente(0,67,0);
        Bus->SetVisibility(Ciclo<114.);
        Bus->SetWorldLocationAndRotation(Base+FVector(-160,-2040,5)-Frente.Vector()*Recuo,Frente);
        if(Recuo<=.1&&Bus->GetCollisionEnabled()==ECollisionEnabled::NoCollision&&
           !W->OverlapAnyTestByObjectType(Bus->GetComponentLocation()+FVector(0,0,160),Frente.Quaternion(),FCollisionObjectQueryParams(ECC_Pawn),FCollisionShape::MakeBox(FVector(615,155,163))))
            {Bus->SetCollisionProfileName(TEXT("BlockAll"));Bus->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);}
        else if(Recuo>.1)Bus->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        if(Antes>Ciclo||(Antes<26&&Ciclo>=26)||(Antes<86&&Ciclo>=86))
            UE_LOG(LogTemp,Display,TEXT("E6 terminal ciclo=%.1f passageiros=%d"),Ciclo,Pessoas.Num());
        Antes=Ciclo;
        for(int I=0;I<Pessoas.Num();I++)
        {
            ACRModelo* M=Pessoas[I].Get();if(!M)continue;
            bool Sentado=I>=5&&I<9,Pagar=I==0,Mostrar=true;
            FVector Pos;double Ang=180,Vel=0;
            const double t=Ciclo-54.-I*2.21;
            if(I<5)
            {
                Pos={-615.,-800.+I*114.+sin(Ciclo+I)*6,15};
                if(t>=0)
                {
                    const FVector A(-614,-800,15),B(255,-662,15),C(194,-1635,6);
                    Pos=FMath::Lerp(A,B,FMath::Clamp(t/7.,0.,1.));Ang=-90;Vel=1;
                    if(t>7.){Pos=FMath::Lerp(B,C,FMath::Clamp((t-7.)/7.,0.,1.));Ang=180;}
                    Mostrar=t<14.5;
                }
                else if(Ciclo>54)Pos.Y-=FMath::Min(I*114.,(Ciclo-54.)*51.);
            }
            else if(Sentado){Pos={346.+(I-5)/2*216.+(I%2==0?77.:0.),-755,15};Ang=0;}
            else
            {
                double L=Ciclo-28.-(I-9)*2.85;
                Mostrar=L>0&&L<90;
                Pos={204.,-1635.+FMath::Clamp(L*154.,0.,1211.),14.};Ang=0;Vel=1;
                if(L>=7.88){Pos.Y+=93*(I-9);Pos.X=235.+490.*sin((L-7.88)*.208);Ang=cos((L-7.88)*.208)>0?-90:90;}
            }
            if(Fuga)
            {
                Sentado=Pagar=false;Vel=1.84;
                Pos=FMath::Lerp(Pos,FVector((I%3-1)*731.,173.,15),FMath::Min(1.,(Agora-Medo)/2.4));Ang=0;
                Pos.Y+=FMath::Max(0.,Agora-Medo-2.4)*463;Mostrar=Mostrar&&Agora-Medo<5.;
            }
            M->SetActorHiddenInGame(!Mostrar);
            if(auto* Mala=Malas[I].Get())
            {
                Mala->SetVisibility(Mostrar);
                Mala->SetWorldLocation(Base+Pos+FRotator(0,Ang,0).RotateVector(FVector(47,-20,0)));
            }
            if(!Mostrar)continue;
            M->SetActorLocationAndRotation(Base+Pos,FRotator(0,Ang,0));
            M->Passageiro(Agora*(Vel>1?14.:Vel>0?7.:2.6)+I,Vel,Sentado,Pagar);
        }
    }
};
static TMap<TWeakObjectPtr<UWorld>,TSharedPtr<FTerminal6>> Balcao;
void Terminal(UWorld* W)
{
    if(!UCRPontos::Ativo(W)||Balcao.Contains(W))return;
    for(auto I=Balcao.CreateIterator();I;++I)if(!I.Key().IsValid())I.RemoveCurrent();
    auto A=MakeShared<FTerminal6>();Balcao.Add(W,A);A->Iniciar(W);
    W->GetTimerManager().SetTimer(A->Timer,FTimerDelegate::CreateSP(A,&FTerminal6::Andar),.066f,true);
}
void Estouro(UWorld* W,FVector Local)
{
    if(auto* A=Balcao.Find(W);A&&FVector::DistSquared(Local,(*A)->Base)<FMath::Square(9500.))
        (*A)->Medo=W->GetGameState()->GetServerWorldTimeSeconds();
}
#if WITH_EDITOR
int VerTerminal(UWorld* W,double Momento)
{
    if(auto* A=Balcao.Find(W))
    {
        auto& T=**A;
        if(Momento>=0){T.Adiante=Momento+142.-W->GetGameState()->GetServerWorldTimeSeconds();T.Andar();}
        return T.Pessoas.Num()+(T.Bus.IsValid()&&T.Bus->IsVisible()?100:0)+(W->GetGameState()->GetServerWorldTimeSeconds()-T.Medo<9?1000:0);
    }
    return -1;
}
#endif
}

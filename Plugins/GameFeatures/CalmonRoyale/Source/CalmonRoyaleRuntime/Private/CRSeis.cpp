#include "CRSeis.h"
#include "CRFluxoPartidaComponent.h"
#include "CRPontos.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "PhysicsEngine/BodySetup.h"
#include "Misc/FileHelper.h"
namespace CR6
{
using Lote=UHierarchicalInstancedStaticMeshComponent;
UStaticMesh* Malha(int Fase,const FString& Nome)
{
    FString K=FString::Printf(TEXT("SM_E6_%d_%s"),Fase,*Nome);
    return LoadObject<UStaticMesh>(nullptr,*(TEXT("/CalmonRoyale/Pontos/")+K+TEXT(".")+K));
}
struct FTeto
{
    TWeakObjectPtr<UStaticMeshComponent> C;
    FVector Centro;
    FVector Raio;
    float Fator=0;
};
static TMap<TWeakObjectPtr<UWorld>,TArray<FTeto>> Tetos;
bool Telhados(APlayerController* PC,float Dt)
{
    if(!PC||!PC->GetPawn())return false;
    auto* Lista=Tetos.Find(PC->GetWorld());if(!Lista)return false;
    bool Sob=false;
    for(auto& T:*Lista)
    {
        if(!T.C.IsValid())continue;
        FVector D=PC->GetPawn()->GetActorLocation()-T.Centro;
        bool Dentro=FMath::Abs(D.X)<T.Raio.X&&FMath::Abs(D.Y)<T.Raio.Y&&D.Z<T.Raio.Z&&D.Z>-110;
        Sob|=Dentro;
        float Antes=T.Fator;
        T.Fator=FMath::FInterpConstantTo(Antes,Dentro?1.f:0.f,Dt,8.f);
        if((Antes<.5f)!=(T.Fator<.5f))
        {
            T.C->SetHiddenInGame(T.Fator>=.5f);
            if(PC->PlayerCameraManager)PC->PlayerCameraManager->StartCameraFade(.19f,0,.18f,FLinearColor(.03,.04,.06),false,false);
        }
    }
    return Sob;
}
static FString Chave(UStaticMesh* M)
{
    FString K;
    GetNameSafe(M).Split(TEXT("_"),nullptr,&K,ESearchCase::CaseSensitive,ESearchDir::FromEnd);
    return K;
}
static Lote* Grupo6(ACRBairro* B,UStaticMesh* M,const TArray<FTransform>& Lista,int Max,int Min=0,bool Col=false)
{
    if(!M||!Lista.Num())return nullptr;
    auto* G=NewObject<Lote>(B);B->AddInstanceComponent(G);G->SetStaticMesh(M);G->SetCastShadow(!Min);
    G->SetCollisionProfileName(Col?TEXT("BlockAll"):TEXT("NoCollision"));G->SetCanEverAffectNavigation(false);
    G->SetGenerateOverlapEvents(false);G->InstanceMinDrawDistance=Min;G->SetCullDistances(Max*85/100,Max);
    G->AddInstances(Lista,false,true,false);G->RegisterComponent();return G;
}
static void Objetos(ACRBairro* B,TArrayView<Lote*> Grupos)
{
    UWorld* W=B->GetWorld();
    const TSet<FString> Trocar={TEXT("Carro"),TEXT("Moto"),TEXT("Bicicleta"),TEXT("Mandacaru"),TEXT("XiqueXique"),TEXT("Cerca"),TEXT("Arame"),TEXT("Banco"),TEXT("Poste"),TEXT("Placa"),TEXT("Quadra"),TEXT("Torre"),TEXT("Cisterna"),TEXT("Feira")};
    int32 Qual=1;FParse::Value(FCommandLine::Get(),TEXT("CRNivel="),Qual);Qual=FMath::Clamp(Qual,0,3);
    TArray<FTransform> Jardins,Bikes,Lixeiras,Parque;
    int N=0;
    for(auto* C:Grupos)
    {
        FString K=Chave(C->GetStaticMesh());
        if(Trocar.Contains(K))
        {
            if(UStaticMesh* M=Malha(5,K))
            {
                C->UnregisterComponent();C->SetStaticMesh(M);C->EmptyOverrideMaterials();C->RegisterComponent();
                if(K!=TEXT("Carro")&&K!=TEXT("Moto"))C->SetCollisionProfileName(TEXT("BlockAll"));
                if(K==TEXT("Mandacaru")||K==TEXT("XiqueXique"))C->SetCullDistances(9700+Qual*2900,13600+Qual*4000);
                if(K==TEXT("Carro")||K==TEXT("Moto"))C->SetCullDistances(9800+Qual*3200,14300+Qual*3900);
            }
        }
        if(K==TEXT("HlodBaixo")||K==TEXT("HlodAlto")){C->SetHiddenInGame(true);continue;}
        if(K==TEXT("Redonda"))
        {
            FTransform T;if(C->GetInstanceTransform(0,T,true))Parque.Add(FTransform(FVector(700,-1300,0))*T);
        }
        if(K==TEXT("Banco")||K==TEXT("Placa"))
        {
            for(int I=0;I<C->GetInstanceCount();++I)
            {
                FTransform T;if(!C->GetInstanceTransform(I,T,true))continue;
                if(I%2==0)Lixeiras.Add(FTransform(FVector(134,10,0))*T);
                if(I%4==1)Bikes.Add(FTransform(FVector(-121,41,0))*T);
            }
        }
        if(!K.StartsWith(TEXT("Casa"))||K.Len()!=5)continue;
        TArray<FTransform> Longe;
        for(int I=0;I<C->GetInstanceCount();++I)
        {
            FTransform T;if(!C->GetInstanceTransform(I,T,true))continue;
            Longe.Add(T);
            if((N++%3)!=0)continue;
            auto Quintal=FTransform(FVector(0,-709,0))*T;
            auto Pt=Quintal.GetLocation()+FVector(0,0,155);
            if(!W->OverlapBlockingTestByChannel(Pt,Quintal.GetRotation(),ECC_Pawn,FCollisionShape::MakeBox(FVector(305,175,128))))Jardins.Add(Quintal);
        }
        Grupo6(B,Malha(5,TEXT("Bairro")+K.Right(1)),Longe,140000,Qual==0?10600:Qual==1?14700:Qual==2?19300:24000);
    }
    Grupo6(B,Malha(5,TEXT("Quintal")),Jardins,19500,0,true);
    Grupo6(B,Malha(5,TEXT("Lixeira")),Lixeiras,10100,0,true);
    Grupo6(B,Malha(5,TEXT("Bicicleta")),Bikes,13400,0,true);
    Grupo6(B,Malha(5,TEXT("Parque")),Parque,17100,0,true);
    UE_LOG(LogTemp,Display,TEXT("E6 bairro=%d quintais=%d bicicletas=%d lixeiras=%d"),B->Indice,Jardins.Num(),Bikes.Num(),Lixeiras.Num());
}
static void Cobrir(ACRBairro* B,Lote* C,FString K)
{
    if(K!=TEXT("Praca")&&K!=TEXT("Redonda")&&K!=TEXT("Rodoviaria"))return;
    auto* Base=Malha(K==TEXT("Rodoviaria")?8:K==TEXT("Redonda")?5:3,K);if(!Base)return;
    C->UnregisterComponent();C->SetStaticMesh(Base);C->EmptyOverrideMaterials();C->RegisterComponent();
    FTransform Tr;if(!C->GetInstanceTransform(0,Tr,true))return;
    auto Teto=[&](int N,double X,double Y,double RX,double RY,double H)
    {
        auto* M=Malha(3,K+TEXT("T")+FString::FromInt(N));if(!M)return;
        auto* T=NewObject<UStaticMeshComponent>(B);B->AddInstanceComponent(T);
        T->SetWorldTransform(Tr);T->SetStaticMesh(M);T->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        T->SetCanEverAffectNavigation(false);T->SetCastHiddenShadow(true);T->RegisterComponent();
        Tetos.FindOrAdd(B->GetWorld()).Add({T,Tr.TransformPosition(FVector(X,Y,0)*100),FVector(RX,RY,H)*100,0});
    };
    if(K==TEXT("Praca"))
    {
        Teto(0,-22,-11,4,4,3);Teto(1,-23,11,4,4,2.7);Teto(2,19,-11,4,4,2.7);Teto(3,0,-11,6,6,4.2);
        Teto(4,-19,0,4,1.7,2.3);Teto(5,19,0,4,1.7,2.3);
    }
    if(K==TEXT("Redonda")){Teto(0,0,0,4.3,4.3,3.5);Teto(1,-6,5,3.1,3.1,3);Teto(2,0,-8,3.1,3.1,3);}
    if(K==TEXT("Rodoviaria"))Teto(0,0,-5,16.8,9.3,3.82);
}
static bool Bloqueia(Lote* C)
{
    UStaticMesh* M=C->GetStaticMesh();auto* B=M?M->GetBodySetup():nullptr;
    return B&&B->AggGeom.GetElementCount()>0&&C->GetCollisionEnabled()!=ECollisionEnabled::NoCollision&&C->GetCollisionResponseToChannel(ECC_Pawn)==ECR_Block;
}
void Montar(UWorld* W)
{
    if(!UCRPontos::Ativo(W)||Tetos.Contains(W))return;
    for(auto It=Tetos.CreateIterator();It;++It)if(!It.Key().IsValid())It.RemoveCurrent();
    Tetos.Add(W);
    TMap<FString,FVector> Medidas={
        {TEXT("Carro"),{184,410,147}},{TEXT("Moto"),{63,194,123}},{TEXT("Bicicleta"),{49,172,107}},
        {TEXT("Banco"),{176,60,88}},{TEXT("Poste"),{26,26,715}},{TEXT("LuzCurva"),{29,29,530}},
        {TEXT("Cerca"),{998,16,142}},{TEXT("Semaforo"),{29,29,423}},{TEXT("Placa"),{18,18,262}},
        {TEXT("Mandacaru"),{49,49,228}},{TEXT("XiqueXique"),{79,79,132}},{TEXT("Palma"),{31,31,293}},
        {TEXT("Umbu"),{54,54,318}},{TEXT("Juazeiro"),{56,56,328}},{TEXT("Algaroba"),{44,44,337}},
        {TEXT("CaixaAberta"),{85,66,62}},{TEXT("Loja"),{12,12,266}}};
    auto* Cubo=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
    TMap<FString,int> Quant,Com,Extra;
    for(TActorIterator<ACRBairro> It(W);It;++It)
    {
        ACRBairro* B=*It;
        TInlineComponentArray<Lote*> Grupos(B);
        Objetos(B,Grupos);
        TArray<FTransform> Formas;
        for(auto* C:Grupos)
        {
            if(C->GetStaticMesh()==Cubo&&C->bHiddenInGame){C->SetCollisionEnabled(ECollisionEnabled::NoCollision);continue;}
            FString K=Chave(C->GetStaticMesh());if(K.IsEmpty())continue;
            Cobrir(B,C,K);
            int Num=C->GetInstanceCount();Quant.FindOrAdd(K)+=Num;
            if(Bloqueia(C))Com.FindOrAdd(K)+=Num;
            auto* Medida=Medidas.Find(K);
            bool Completar=Medida&&!Bloqueia(C);
            if(!Completar&&K!=TEXT("Praca")&&K!=TEXT("Redonda")&&K!=TEXT("Quadra"))continue;
            for(int J=0;J<Num;J++)
            {
                FTransform Tr;if(!C->GetInstanceTransform(J,Tr,true))continue;
                auto Caixa=[&](FVector Centro,FVector Tam,double A=0)
                {Formas.Add(FTransform(FRotator(0,A,0),Centro,Tam*.01)*Tr);};
                if(Completar)
                {
                    FVector Tam=*Medida;
                    if(K==TEXT("Loja")){for(double S:{-340.,340.})Caixa({S,135,132},Tam);}
                    else Caixa({0,0,Tam.Z*.5},Tam);
                    Extra.FindOrAdd(K)++;
                }
                if(K==TEXT("Praca"))
                {
                    for(FVector Qui:{FVector(-2200,-1100,.8),FVector(-2300,1100,.74),FVector(1900,-1100,.74),FVector(0,-1100,1.16)})
                    {
                        for(int N=0;N<8;++N)Caixa(FVector(Qui.X,Qui.Y,174)+FRotator(0,N*45,0).Vector()*368*Qui.Z,{26,26,315*Qui.Z});
                        Caixa({Qui.X,Qui.Y,385*Qui.Z},{807*Qui.Z,807*Qui.Z,33});
                    }
                    for(double X:{-3100.,-1600.,0.,1600.,3100.})for(double Y:{-2100.,2100.,-300.})Caixa({X,Y,186},{18,18,372});
                }
                if(K==TEXT("Redonda"))
                {
                    for(int N=0;N<6;++N)
                    {
                        FVector X=FRotator(0,N*60+10,0).Vector()*2330;
                        Caixa(X+FVector(0,0,220),{20,20,440});Caixa(X+FVector(-70,0,58),{63,63,116});
                    }
                    // O brinquedo atualizado possui colisão própria.
                    Caixa({0,0,367},{659,659,39});Caixa({-600,500,318},{475,475,32});Caixa({0,-800,318},{479,479,32});
                }
                if(K==TEXT("Quadra"))for(double X:{-800.,800.})Caixa({X,0,144},{14,2400,288});
            }
        }
        if(Formas.Num())
        {
            auto* H=NewObject<Lote>(B);B->AddInstanceComponent(H);H->SetStaticMesh(Cubo);H->SetCastShadow(false);H->SetHiddenInGame(true);
            H->SetCanEverAffectNavigation(false);H->SetGenerateOverlapEvents(false);
            H->SetCollisionProfileName(TEXT("BlockAll"));H->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
            H->AddInstances(Formas,false,true,false);H->RegisterComponent();
        }
    }
    Quant.KeySort([](const FString& A,const FString& B){return A<B;});
    for(auto& Par:Quant)UE_LOG(LogTemp,Display,TEXT("E6 COL %s %d nativa=%d adicional=%d"),*Par.Key,Par.Value,Com.FindRef(Par.Key),Extra.FindRef(Par.Key));
}
}
#include "CRTerminal6.inl"

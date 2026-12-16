#include "CRLoot.h"
#include "CRPontos.h"
class UCRTerritorio;
namespace CRCidade { UCRTerritorio* Territorio(UWorld*); }
#include "CRZona.h"
#include "CRConfigPartida.h"
#include "CRFluxoPartidaComponent.h"
#include "Equipment/LyraPickupDefinition.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"
#include "WorldCollision.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "EngineStats.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Materials/MaterialInterface.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

DECLARE_CYCLE_STAT(TEXT("Calmon - Loot"),STAT_CRItens,STATGROUP_Game);

namespace CRMapa
{
FIntPoint Celula(FVector P)
{
    return {int32(FMath::FloorToInt(P.X/2500.)),int32(FMath::FloorToInt(P.Y/2500.))};
}
template<typename T>
void Visitar(const ACRGeradorLoot& G,FVector Origem,float Raio,T Acao)
{
    const int N=FMath::CeilToInt(Raio/2500);
    const auto Centro=Celula(Origem);
    for (int X=-N;X<=N;++X)
        for (int Y=-N;Y<=N;++Y)
            if (const auto* Lista=G.Regioes.Find(Centro+FIntPoint(X,Y)))
                for (int I:*Lista)
                    if (G.Disponivel(I) && FVector::DistSquared(Origem,G.Pontos[I].Local)<Raio*Raio)
                        Acao(I);
}
}

ACRGeradorLoot::ACRGeradorLoot()
{
    bReplicates=true;
    bAlwaysRelevant=true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Raiz")));
    PrimaryActorTick.bCanEverTick=true;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> A(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> B(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    Cubo=A.Object;
    Cilindro=B.Object;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshPlano(TEXT("/Engine/BasicShapes/Plane.Plane"));
    Plano=MeshPlano.Object;
    for (int I=0;I<11;++I)
    {
        auto* ISM=CreateDefaultSubobject<UInstancedStaticMeshComponent>(*FString::Printf(TEXT("Grupo%d"),I));
        ISM->SetupAttachment(RootComponent);
        ISM->SetMobility(EComponentMobility::Movable);
        ISM->SetCastShadow(false);
        ISM->SetCanEverAffectNavigation(false);
        ISM->SetGenerateOverlapEvents(false);
        ISM->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Grupos.Add(ISM);
    }
}
void ACRGeradorLoot::BeginPlay()
{
    Super::BeginPlay();
    Livres.SetNum(11);
    Territorio=CRCidade::Territorio(GetWorld());
    Config=LoadObject<UCRConfigPartida>(nullptr,TEXT("/CalmonRoyale/Experiences/DA_CRPartida.DA_CRPartida"));
    if (GetNetMode()==NM_DedicatedServer || !Territorio || !Territorio->Aura) return;
    const FLinearColor Cores[]={{1,1,1,1},{.04f,1,.21f,1},{.06f,.33f,1,1},{.75f,.04f,1,1}};
    for (int I=0;I<Grupos.Num();++I)
    {
        auto* G=Grupos[I].Get();
        if (I<7)
        {
            UStaticMesh* Modelo=I==int(ECRItem::Colete)?Cilindro.Get():Cubo.Get();
            if (Territorio->Definicoes.IsValidIndex(I)) Modelo=Territorio->Definicoes[I]->DisplayMesh;
            G->SetStaticMesh(Modelo);
            // Os materiais de exposição do ShooterCore não habilitam instâncias.
            // Apenas a representação no chão usa a paleta de Calmon.
            const FLinearColor Tons[]={{.17f,.26f,.36f},{.25f,.34f,.23f},{.39f,.22f,.12f},{.75f,.17f,.09f},{.8f,.56f,.22f},{.42f,.2f,.08f},{.14f,.62f,.33f}};
            auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
            if (Base && Modelo)
            {
                auto* Cor=UMaterialInstanceDynamic::Create(Base,G);
                Cor->SetVectorParameterValue(TEXT("Color"),Tons[I]);
                for (int Slot=0;Slot<G->GetNumMaterials();++Slot) G->SetMaterial(Slot,Cor);
            }
        }
        else
        {
            auto* Material=UMaterialInstanceDynamic::Create(Territorio->Aura,G);
            Material->SetVectorParameterValue(TEXT("Cor"),Cores[I-7]);
            G->SetMaterial(0,Material);
            G->SetStaticMesh(Plano);
        }
        // Reservar antes da primeira região evita recriar o estado de renderização
        // ao exibir o primeiro item de cada tipo.
        TArray<FTransform> Reserva;
        Reserva.Init(FTransform(FQuat::Identity,FVector::ZeroVector,FVector::ZeroVector),I<7?12:24);
        Livres[I]=G->AddInstances(Reserva,true,false,false);
    }
}
void ACRGeradorLoot::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ACRGeradorLoot,Semente);
    DOREPLIFETIME(ACRGeradorLoot,Coletados);
}
void ACRGeradorLoot::Inicializar(UCRConfigPartida* Dados)
{
    if (!HasAuthority()) return;
    Config=Dados;
    Semente=FMath::RandRange(1,MAX_int32-1);
    Gerar();
    ForceNetUpdate();
}
void ACRGeradorLoot::Gerar()
{
    if (!Config || !Territorio || !Semente || !Pontos.IsEmpty()) return;
    FRandomStream R(Semente);
    const int32 Teto=FMath::Clamp(Config->LimiteLoot,0,1500);
    Pontos.Reserve(Teto);
    auto Adicionar=[&](FVector P,bool Especial,int32 IdPiso)
    {
        if (Pontos.Num()>=Teto) return;
        int Valor=R.RandRange(0,99);
        if (Especial) Valor=FMath::Max(Valor,R.RandRange(0,99));
        uint8 Cor=Valor<60?0:Valor<85?1:Valor<97?2:3;
        ECRItem Tipo=ECRItem(R.RandRange(0,6));
        const auto& Pisos=Especial?Territorio->LocaisVerificados:Territorio->PisosVerificados;
        bool bVerificado=Pisos.IsValidIndex(IdPiso) && !Pisos[IdPiso].IsZero() && FVector::Dist2D(P,Pisos[IdPiso])<2.;
        FCRPonto Ponto{bVerificado?Pisos[IdPiso]:P,Tipo,Cor,Especial,bVerificado};
        Regioes.FindOrAdd(CRMapa::Celula(P)).Add(Pontos.Add(Ponto));
        Especiais+=Especial;
    };
    if(UCRPontos::Ativo(GetWorld()) && UCRPontos::Dados())
    {
        // Reserve primeiro uma oportunidade em cada bairro, mesmo com limite pequeno.
        const auto& Fontes=UCRPontos::Dados()->Itens;
        TArray<int> Ordem;
        TSet<int> Vistos;
        for(int K=0;K<Fontes.Num();++K)if(!Vistos.Contains(Fontes[K].Bairro))
        {Ordem.Add(K);Vistos.Add(Fontes[K].Bairro);}
        for(int K=0;K<Fontes.Num();++K)Ordem.AddUnique(K);
        for(int Id:Ordem)
        {
            const auto& I=Fontes[Id];
            FVector P=I.Local+UCRPontos::Dados()->Origem(I.Bairro)+FVector(0,0,3);
            int Total=I.Nivel<0?1:(I.Nivel>0?3:R.RandRange(1,3));
            for(int J=0;J<Total && Pontos.Num()<Teto;++J)
            {
                Adicionar(P+FVector(0,J==0?0:J==1?71:-71,0),I.Nivel>0,-1);
                auto& Q=Pontos.Last();Q.bNoPiso=true;
                if(I.Nivel==2 && J==0 && R.FRand()<.58f){Q.Tipo=ECRItem::Rifle;Q.bSerra=true;Q.Raridade=3;}
                if(I.Nivel==1 && J==0)Q.Tipo=R.FRand()<.55f?ECRItem::Rifle:ECRItem::Colete;
                if(J==2)Q.Tipo=R.FRand()<.5f?ECRItem::Municao:ECRItem::Kit;
            }
        }
    }
    else
    {
    int32 EspecialId=0;
    for (FVector P:Territorio->Locais)
        for (int32 J=0;J<Config->PorPontoEspecial;++J)
        {
            double A=2*PI*J/Config->PorPontoEspecial;
            Adicionar(P+FVector(FMath::Cos(A)*420,FMath::Sin(A)*420,0),true,EspecialId++);
        }
    // Primeiro reserva um ponto por piso, depois sorteia os extras sem ultrapassar o teto.
    TArray<int32> Ordem;
    for (int I=0;I<Territorio->Pisos.Num();++I) Ordem.Add(I);
    for (int I=Ordem.Num()-1;I>0;--I) Ordem.Swap(I,R.RandRange(0,I));
    for (int I:Ordem) Adicionar(Territorio->Pisos[I],false,3*I);
    for (int I:Ordem)
    {
        const int N=R.RandRange(1,FMath::Clamp(Config->MaximoPorCasa,1,3));
        for (int J=1;J<N;++J) Adicionar(Territorio->Pisos[I]+FVector(J==1?90:-90,0,0),false,3*I+J);
    }
    }
    Pool.Reserve(80);
    Candidatos.Reserve(80);
    if (HasAuthority()) Coletados.SetNumZeroed((Pontos.Num()+7)/8);
    UE_LOG(LogTemp,Display,TEXT("CR_LOOT total=%d especiais=%d regioes=%d"),Pontos.Num(),Especiais,Regioes.Num());
}
bool ACRGeradorLoot::Disponivel(int32 I) const
{
    return Pontos.IsValidIndex(I) && Coletados.IsValidIndex(I/8) && !(Coletados[I/8] & (1<<(I%8)));
}
bool ACRGeradorLoot::Ajustar(int32 I)
{
    if (!Disponivel(I)) return false;
    auto& P=Pontos[I];
    if (P.bNoPiso) return true;
    FHitResult H;
    const float D=P.bEspecial?1800:105;
    if (!GetWorld()->LineTraceSingleByObjectType(H,P.Local+FVector(0,0,D),P.Local-FVector(0,0,D),FCollisionObjectQueryParams(ECC_WorldStatic))) return false;
    P.Local=H.ImpactPoint+FVector(0,0,3);
    P.bNoPiso=true;
    return true;
}
int32 ACRGeradorLoot::Perto(FVector Local,float Distancia,bool bSoEquipamento) const
{
    int32 Melhor=INDEX_NONE;
    double Min=Distancia*Distancia;
    CRMapa::Visitar(*this,Local,Distancia,[&](int I)
    {
        if (bSoEquipamento && int32(Pontos[I].Tipo)>2) return;
        double D=FVector::DistSquared(Local,Pontos[I].Local);
        if (D<Min) { Melhor=I; Min=D; }
    });
    return Melhor;
}
bool ACRGeradorLoot::Interagir(APawn* P,bool Passagem)
{
    if (!HasAuthority() || !P || !P->GetController()) return false;
    auto* Bolsa=P->GetController()->FindComponentByClass<UCRBolsaComponent>();
    if (!Bolsa) return false;
    const FVector A=P->GetActorLocation();
    auto Acessivel=[&](FVector B)
    {
        FHitResult H;
        return FVector::DistSquared(A,B)<FMath::Square(245.) &&
            !GetWorld()->LineTraceSingleByObjectType(H,A,B+FVector(0,0,18),FCollisionObjectQueryParams(ECC_WorldStatic));
    };
    if(!Passagem) for (TActorIterator<ACRCaixa> It(GetWorld());It;++It)
        if (Acessivel(It->GetActorLocation()))
        {
            bool bPegou=false;
            for (int I=It->Itens.Num()-1;I>=0;--I)
                if (Bolsa->Guardar(It->Itens[I])) {It->Itens.RemoveAt(I); bPegou=true;}
            if (It->Itens.IsEmpty()) It->Destroy();
            if (bPegou) return true;
        }
    TArray<int32,TInlineAllocator<16>> Lista;
    CRMapa::Visitar(*this,A,260,[&](int I){
        if(Passagem && ((Pontos[I].Tipo!=ECRItem::Municao&&Pontos[I].Tipo!=ECRItem::Kit) || FVector::DistSquared(A,Pontos[I].Local)>FMath::Square(162.)))return;
        Lista.Add(I);
    });
    Lista.Sort([&](int I,int J){return FVector::DistSquared(A,Pontos[I].Local)<FVector::DistSquared(A,Pontos[J].Local);});
    for (int I:Lista)
        if (Ajustar(I) && Acessivel(Pontos[I].Local) && Bolsa->Guardar(FCRItem{Pontos[I].Tipo,-1,-1,nullptr,Pontos[I].bSerra}))
        {
            if(Passagem)UE_LOG(LogTemp,Display,TEXT("CR_E4 automatico tipo=%d id=%d"),int(Pontos[I].Tipo),I);
            Coletados[I/8]|=uint8(1<<(I%8));
            ForceNetUpdate();
            return true;
        }
    return false;
}

int32 ACRGeradorLoot::Exibir(int32 Grupo,const FTransform& Pose)
{
    auto* G=Grupos[Grupo].Get();
    if (Livres[Grupo].IsEmpty()) return G->AddInstance(Pose,true);
    int32 Slot=Livres[Grupo].Pop(EAllowShrinking::No);
    G->UpdateInstanceTransform(Slot,Pose,true,false,true);
    G->MarkRenderInstancesDirty();
    return Slot;
}
void ACRGeradorLoot::Ocultar(int32 Grupo,int32 Slot)
{
    Grupos[Grupo]->UpdateInstanceTransform(Slot,FTransform(FQuat::Identity,FVector::ZeroVector,FVector::ZeroVector),true,false,true);
    Grupos[Grupo]->MarkRenderInstancesDirty();
    Livres[Grupo].Add(Slot);
}
void ACRGeradorLoot::Mostrar(FCRVisual& Visual,int32 I)
{
    const FCRPonto& P=Pontos[I];
    Visual.Indice=I;
    FVector Escala(1);
    if (P.Tipo==ECRItem::Colete) Escala=FVector(.35,.22,.39);
    else if (P.Tipo==ECRItem::Kit) Escala=FVector(.38,.22,.24);
    else if (P.Tipo==ECRItem::Municao) Escala=FVector(.24,.15,.14);
    UStaticMesh* Modelo=Grupos[int32(P.Tipo)]->GetStaticMesh();
    const double Base=Modelo?Modelo->GetBoundingBox().Min.Z*Escala.Z:0;
    Visual.Objeto=Exibir(int32(P.Tipo),FTransform(FQuat::Identity,P.Local-FVector(0,0,Base),Escala));
    Visual.Luz=Exibir(7+P.Raridade,FTransform(FQuat::Identity,P.Local,FVector(.94)));
}
int32 ACRGeradorLoot::Visiveis() const
{
    int N=0;
    for (const auto& V:Pool) N+=V.Indice!=INDEX_NONE;
    return N;
}
void ACRGeradorLoot::ReceberPiso(const FTraceHandle&,FTraceDatum& Resultado)
{
    int32 I=int32(Resultado.UserData);
    if (Disponivel(I) && !Resultado.OutHits.IsEmpty() && !Pontos[I].bNoPiso)
    {
        Pontos[I].Local=Resultado.OutHits[0].ImpactPoint+FVector(0,0,3);
        Pontos[I].bNoPiso=true;
    }
}

void ACRGeradorLoot::Visualizar()
{
    auto* PC=GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->IsLocalController() || !PC->GetPawn()) return;
    FVector A=PC->GetPawn()->GetActorLocation();
    if (A.Z>10000 && Pool.IsEmpty()) return;
    const float R=Config->AlcanceVisualMetros*100;
    if (GetWorld()->GetTimeSeconds()>=ProximaBusca)
    {
        ProximaBusca=GetWorld()->GetTimeSeconds()+.35;
        Candidatos.Reset();
        Cursor=0;
        TSet<int32> Ativos;
        for (auto& V:Pool)
        {
            if (V.Indice<0) continue;
            if (!Disponivel(V.Indice) || FVector::DistSquared(A,Pontos[V.Indice].Local)>FMath::Square(R+500))
            {
                Ocultar(int32(Pontos[V.Indice].Tipo),V.Objeto);
                Ocultar(7+Pontos[V.Indice].Raridade,V.Luz);
                V.Indice=INDEX_NONE;
            }
            else Ativos.Add(V.Indice);
        }
        CRMapa::Visitar(*this,A,R,[&](int I){if (!Ativos.Contains(I)) Candidatos.Add(I);});
        if (Candidatos.Num()>12) Candidatos.Sort([&](int I,int J){return FVector::DistSquared(A,Pontos[I].Local)<FVector::DistSquared(A,Pontos[J].Local);});
        return; // limite de uma etapa de materialização por quadro
    }
    for (int N=0;N<1 && Cursor<Candidatos.Num();++N)
    {
        int I=Candidatos[Cursor++];
        if (!Disponivel(I)) continue;
        if (!Pontos[I].bNoPiso)
        {
            const FVector D(0,0,Pontos[I].bEspecial?1800:105);
            FTraceDelegate Retorno=FTraceDelegate::CreateUObject(this,&ThisClass::ReceberPiso);
            GetWorld()->AsyncLineTraceByObjectType(EAsyncTraceType::Single,Pontos[I].Local+D,Pontos[I].Local-D,
                FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionQueryParams::DefaultQueryParam,&Retorno,uint32(I));
            continue;
        }
        auto* Livre=Pool.FindByPredicate([](const FCRVisual& V){return V.Indice<0;});
        if (!Livre && Pool.Num()>=80) return;
        Mostrar(Livre?*Livre:Pool.AddDefaulted_GetRef(),I);
    }
}
void ACRGeradorLoot::Tick(float Dt)
{
    Super::Tick(Dt);
    SCOPE_CYCLE_COUNTER(STAT_CRItens);
    double T=FPlatformTime::Seconds();
    if (Pontos.IsEmpty() && Semente && !Coletados.IsEmpty()) Gerar();
    if (GetNetMode()!=NM_DedicatedServer && !Pontos.IsEmpty()) Visualizar();
#if WITH_EDITOR
    if (Amostras.Num()<5000 && FParse::Param(FCommandLine::Get(),TEXT("CRPerfil")))
    {
        float Ms=float((FPlatformTime::Seconds()-T)*1000);
        Amostras.Add(Ms);
        if (Ms>1) UE_LOG(LogTemp,Display,TEXT("CR_LOOT pico=%.3f pool=%d cursor=%d fila=%d"),Ms,Pool.Num(),Cursor,Candidatos.Num());
    }
#endif
}

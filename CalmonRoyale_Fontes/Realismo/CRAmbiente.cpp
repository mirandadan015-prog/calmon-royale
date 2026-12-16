#include "Engine/World.h"
#include "EngineUtils.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/Level.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/VolumetricCloudComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "GameFramework/PlayerController.h"
namespace CRAmb
{
template<class T> static T* Obter(UWorld* W)
{
    for(TActorIterator<AActor> I(W);I;++I)
        if(auto* C=I->FindComponentByClass<T>())return C;
    auto* A=W->SpawnActor<AActor>();
    auto* C=NewObject<T>(A);A->SetRootComponent(C);A->AddInstanceComponent(C);
    C->SetMobility(EComponentMobility::Movable);C->RegisterComponent();
    return C;
}
struct FPorta
{
    TWeakObjectPtr<UHierarchicalInstancedStaticMeshComponent> C;
    int Id;
    FTransform Original;
    double Grau;
};
struct FEstado
{
    TArray<FPorta> Portas;
    int32 Ruas=0;
    int32 Passos=0;
    int32 Aberturas=0;
};
static TMap<TWeakObjectPtr<UWorld>,FEstado> Mundos;
void Iniciar(UWorld* W)
{
    if(!W||W->GetNetMode()==NM_DedicatedServer)return;
    Mundos.Add(W);
    bool Alto=FParse::Param(FCommandLine::Get(),TEXT("CRAlto"));
    float Hora=15.5f;FParse::Value(FCommandLine::Get(),TEXT("CRHora="),Hora);Hora=FMath::Clamp(Hora,6.2f,17.8f);
    auto* Sol=Obter<UDirectionalLightComponent>(W);
    Sol->SetMobility(EComponentMobility::Movable);
    Sol->SetWorldRotation(FRotator(-70.*FMath::Cos((Hora-12.)*PI/12.),(15.5-Hora)*15.-14.,0));
    Sol->SetAtmosphereSunLight(true);Sol->SetIntensity(9.8f);
    Sol->SetLightColor(FLinearColor(1,.91f,.78f));
    Sol->SetDynamicShadowDistanceMovableLight(Alto?18000:6300);Sol->SetDynamicShadowCascades(Alto?3:2);
    Obter<USkyAtmosphereComponent>(W);
    auto* Nuvem=Obter<UVolumetricCloudComponent>(W);
    Nuvem->SetLayerBottomAltitude(1.7f);Nuvem->SetLayerHeight(3.8f);
    Nuvem->SetViewSampleCountScale(Alto?.55f:.19f);Nuvem->SetShadowViewSampleCountScale(.15f);
    Nuvem->SetTracingMaxDistance(45.f);
    auto* Luz=Obter<USkyLightComponent>(W);
    Luz->SetMobility(EComponentMobility::Movable);Luz->SetRealTimeCaptureEnabled(false);
    Luz->SetIntensity(1.15f);Luz->RecaptureSky();
    auto* Poeira=Obter<UExponentialHeightFogComponent>(W);
    Poeira->SetFogDensity(.009f);Poeira->SetFogHeightFalloff(.21f);
    Poeira->SetStartDistance(3100.f);Poeira->SetFogInscatteringColor(FLinearColor(.55f,.46f,.31f));
    auto* V=W->SpawnActor<APostProcessVolume>();V->bUnbound=true;V->Priority=70;
    auto& PP=V->Settings;
    PP.bOverride_AutoExposureBias=true;PP.AutoExposureBias=.18f;
    PP.bOverride_AutoExposureSpeedDown=true;PP.AutoExposureSpeedDown=1.3f;
    PP.bOverride_AutoExposureSpeedUp=true;PP.AutoExposureSpeedUp=2.8f;
    PP.bOverride_BloomIntensity=true;PP.BloomIntensity=.16f;
    PP.bOverride_MotionBlurAmount=true;PP.MotionBlurAmount=.085f;
    PP.bOverride_ColorGain=true;PP.ColorGain=FVector4(1.03,1.,.967,1.);
    PP.bOverride_ColorSaturation=true;PP.ColorSaturation=FVector4(1.,1.,1.,.97);
    PP.bOverride_DynamicGlobalIlluminationMethod=true;
    PP.DynamicGlobalIlluminationMethod=Alto?EDynamicGlobalIlluminationMethod::Lumen:EDynamicGlobalIlluminationMethod::None;
    UE_LOG(LogTemp,Display,TEXT("CR_AMBIENTE hora=%.2f nuvem=%s sol=%s"),Hora,*Nuvem->GetName(),*Sol->GetName());
}
void Nivel(ULevel* L,UWorld* W)
{
    auto* E=Mundos.Find(W);if(!L||!E)return;
    TMap<FString,UMaterialInterface*> Mats;
    for(AActor* A:L->Actors)
    {
        if(!IsValid(A))continue;
        if(A->ActorHasTag(TEXT("DetalhesCR")))
        {
            TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Grupos(A);
            for(auto* C:Grupos)if(C->ComponentHasTag(TEXT("PortaCalmon")))
            {
                for(int I=0;I<C->GetInstanceCount();I++)
                {
                    FTransform Tr;C->GetInstanceTransform(I,Tr,true);
                    E->Portas.Add({C,I,Tr,0.});
                }
            }
        }
        if(!A->ActorHasTag(TEXT("CC_E20")))continue;
        TInlineComponentArray<UStaticMeshComponent*> Via(A);
        for(auto* C:Via)
        {
            auto* Ant=C->GetMaterial(0);if(!Ant)continue;
            const auto S=Ant->GetName();
            FString Tipo=S.Contains(TEXT("asfalto"))?TEXT("Asfalto"):S.Contains(TEXT("calcada"))||S.Contains(TEXT("meio"))?TEXT("Cimento"):
                S.Contains(TEXT("pedra"))?TEXT("Pedra"):S.Contains(TEXT("terra"))?TEXT("Terra"):S.Contains(TEXT("cascalho"))?TEXT("Cascalho"):TEXT("");
            if(Tipo.IsEmpty())continue;
            auto*& Mat=Mats.FindOrAdd(Tipo);
            if(!Mat)Mat=LoadObject<UMaterialInterface>(nullptr,*(TEXT("/CalmonRoyale/Arte/M_CR_")+Tipo+TEXT(".M_CR_")+Tipo));
            if(Mat){C->SetMaterial(0,Mat);++E->Ruas;}
        }
    }
}
void Atualizar(UWorld* W)
{
    auto* E=Mundos.Find(W);if(!E)return;
    auto* PC=W->GetFirstPlayerController();APawn* P=PC?PC->GetPawn().Get():nullptr;if(!P)return;
    FVector Local=P->GetActorLocation();
    if(++E->Passos%8==0)
    {
        for(TActorIterator<ACharacter> I(W);I;++I)
            if(!I->IsLocallyControlled()||!I->IsPlayerControlled())
            {
                const bool Distante=FVector::DistSquared(Local,I->GetActorLocation())>FMath::Square(9500.);
                if(W->GetNetMode()==NM_Standalone && I->GetController() && !I->IsPlayerControlled())
                {
                    I->GetCharacterMovement()->SetComponentTickInterval(Distante?.066f:0.f);
                    if(auto* Bot=Cast<AAIController>(I->GetController()))
                    {
                        Bot->SetActorTickInterval(Distante?.075f:0.f);
                        if(auto* IA=Bot->GetBrainComponent())IA->SetComponentTickInterval(Distante?.09f:0.f);
                    }
                }
                TInlineComponentArray<USkeletalMeshComponent*> Partes(*I);
                for(auto* C:Partes)
                {
                    C->bEnableUpdateRateOptimizations=true;
                    if(W->GetNetMode()==NM_Standalone && !I->IsPlayerControlled())
                    {
                        C->SetComponentTickInterval(Distante?.1f:0.f);
                        C->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::OnlyTickMontagesWhenNotRendered;
                    }
                    C->SetCastShadow(FVector::DistSquared(Local,I->GetActorLocation())<FMath::Square(4300.));
                }
            }
    }
    for(int I=E->Portas.Num()-1;I>=0;--I)
    {
        auto& D=E->Portas[I];auto* C=D.C.Get();
        if(!C||!C->IsRegistered()){E->Portas.RemoveAtSwap(I);continue;}
        const double Dist2=FVector::DistSquared(Local,D.Original.GetLocation());
        if(Dist2>FMath::Square(290.)&&D.Grau==0)continue;
        const double Alvo=Dist2<FMath::Square(254.)?88.:0.;
        if(Alvo==D.Grau)continue;
        if(D.Grau==0)++E->Aberturas;
        D.Grau=FMath::FInterpConstantTo(D.Grau,Alvo,.2,160.);
        FTransform T=D.Original;FQuat R=FRotator(0,D.Grau,0).Quaternion();
        FVector Raio=T.TransformVector(FVector(64.5,0,0));
        T.AddToTranslation(R.RotateVector(Raio)-Raio);
        T.SetRotation(R*T.GetRotation());
        C->UpdateInstanceTransform(D.Id,T,true,true,true);
    }
}
#if WITH_EDITOR
bool ConferirPorta(UWorld* W,APawn* P,bool bMover)
{
    auto* E=Mundos.Find(W);if(!E)return false;
    FPorta* Melhor=nullptr;double Dist=1e16;
    for(auto& D:E->Portas)
    {
        if(!D.C.IsValid())continue;
        double R=FVector::DistSquared(P->GetActorLocation(),D.Original.GetLocation());
        if(R<Dist){Dist=R;Melhor=&D;}
    }
    if(!Melhor)return false;
    if(!bMover)
    {
        FTransform Tr;Melhor->C->GetInstanceTransform(Melhor->Id,Tr,true);
        const double Graus=FMath::RadiansToDegrees(Tr.GetRotation().AngularDistance(Melhor->Original.GetRotation()));
        UE_LOG(LogTemp,Display,TEXT("CR_AMBIENTE porta medida=%.1f"),Graus);
        return Graus>80.;
    }
    auto Rot=Melhor->Original.GetRotation();
    P->SetActorLocation(Melhor->Original.GetLocation()+Rot.RotateVector(FVector(0,-173,102)),false,nullptr,ETeleportType::TeleportPhysics);
    if(auto* PC=Cast<APlayerController>(P->GetController()))PC->SetControlRotation(Rot.Rotator()+FRotator(-8,90,0));
    return true;
}
#endif
void Fim(UWorld* W)
{
    if(auto* E=Mundos.Find(W))UE_LOG(LogTemp,Display,TEXT("CR_AMBIENTE superficies=%d portas=%d abertas=%d"),E->Ruas,E->Portas.Num(),E->Aberturas);
    Mundos.Remove(W);
}
}

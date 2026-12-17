#include "Engine/World.h"
#include "CRTrajes.h"
#include "CRPontos.h"
#include "CRFluxoPartidaComponent.h"
#include "GameFramework/GameStateBase.h"
#include "CRVoo.h"
#include "CRLoot.h"
#include "Navigation/PathFollowingComponent.h"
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
#if PLATFORM_WINDOWS
#include "Windows/WindowsHWrapper.h"
#ifdef LoadImage
#undef LoadImage
#endif
#endif
namespace CRAmb
{
static bool AlimentacaoExterna()
{
#if PLATFORM_WINDOWS
    SYSTEM_POWER_STATUS Status{};
    return ::GetSystemPowerStatus(&Status)!=0 && Status.ACLineStatus==1;
#else
    return !FPlatformMisc::IsRunningOnBattery();
#endif
}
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
    TWeakObjectPtr<UDirectionalLightComponent> Dia;
    double Amanhecer=-1,ProxLuz=0;
    int Preset=1;
    FDelegateHandle Cura;
    bool LimiteLido=false;
};
static TMap<TWeakObjectPtr<UWorld>,FEstado> Mundos;
void Iniciar(UWorld* W)
{
    if(!W||W->GetNetMode()==NM_DedicatedServer)return;
    auto& Estado=Mundos.Add(W);
    bool Alto=FParse::Param(FCommandLine::Get(),TEXT("CRAlto"));
    const bool Novo=UCRPontos::Ativo(W);
    // A notificação latente usa um ator reciclável. Só a instância deste mundo perde a chuva verde.
    if(Novo)Estado.Cura=W->AddOnActorSpawnedHandler(FOnActorSpawned::FDelegate::CreateLambda([](AActor* Ator){
        auto* Classe=Ator->GetClass();
        static const FName Nome(TEXT("GCN_Character_Heal_C"));
        if(Classe->GetFName()!=Nome)return;
        auto* Burst=FindFProperty<FStructProperty>(Classe,TEXT("BurstEffects"));
        auto* Lista=Burst?FindFProperty<FArrayProperty>(Burst->Struct,TEXT("BurstParticles")):nullptr;
        if(!Lista)return;
        FScriptArrayHelper Particulas(Lista,Lista->ContainerPtrToValuePtr<void>(Burst->ContainerPtrToValuePtr<void>(Ator)));
        UE_LOG(LogTemp,Display,TEXT("E52 cura: %d emissores locais desativados"),Particulas.Num());
        Particulas.EmptyValues();
    }));
    Estado.Preset=Alto?2:1;
    if(Novo)FParse::Value(FCommandLine::Get(),TEXT("CRNivel="),Estado.Preset);
    Alto=Estado.Preset>=2;
    float Hora=Novo?16.55f:15.5f;FParse::Value(FCommandLine::Get(),TEXT("CRHora="),Hora);Hora=FMath::Clamp(Hora,6.2f,17.8f);
    auto* Sol=Obter<UDirectionalLightComponent>(W);
    Sol->SetMobility(EComponentMobility::Movable);
    Sol->SetWorldRotation(FRotator(-70.*FMath::Cos((Hora-12.)*PI/12.),Novo?-63.:(15.5-Hora)*15.-14.,0));
    Sol->SetAtmosphereSunLight(true);Sol->SetIntensity(Novo?8.4f:9.8f);
    Sol->SetLightColor(Novo?FLinearColor(1,.747f,.506f):FLinearColor(1,.91f,.78f));
    Sol->SetDynamicShadowDistanceMovableLight(Alto?18000:6300);Sol->SetDynamicShadowCascades(Alto?3:2);
    if(Novo)
    {
        Sol->SetLightSourceAngle(Estado.Preset>0?1.32f:.53f);
        if(Estado.Preset>0)Estado.Dia=Sol;
    }
    Obter<USkyAtmosphereComponent>(W);
    auto* Nuvem=Obter<UVolumetricCloudComponent>(W);
    if(Novo)if(auto* Material=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/EngineSky/VolumetricClouds/m_SimpleVolumetricCloud_Inst.m_SimpleVolumetricCloud_Inst")))Nuvem->SetMaterial(Material);
    Nuvem->SetLayerBottomAltitude(Novo?1.13f:1.7f);Nuvem->SetLayerHeight(3.8f);
    Nuvem->SetViewSampleCountScale(Alto?.55f:.19f);Nuvem->SetShadowViewSampleCountScale(.15f);
    Nuvem->SetTracingMaxDistance(45.f);
    auto* Luz=Obter<USkyLightComponent>(W);
    Luz->SetMobility(EComponentMobility::Movable);Luz->SetRealTimeCaptureEnabled(false);
    Luz->SetIntensity(Novo?1.29f:1.15f);Luz->RecaptureSky();
    auto* Poeira=Obter<UExponentialHeightFogComponent>(W);
    Poeira->SetFogDensity(Novo?.009f:.009f);Poeira->SetFogHeightFalloff(Novo?.039f:.21f);
    Poeira->SetStartDistance(3100.f);Poeira->SetFogInscatteringColor(Novo?FLinearColor(.34f,.55f,.77f):FLinearColor(.55f,.46f,.31f));
    auto* V=W->SpawnActor<APostProcessVolume>();V->bUnbound=true;V->Priority=70;
    auto& PP=V->Settings;
    PP.bOverride_AutoExposureBias=true;PP.AutoExposureBias=Novo?-.24f:.18f;
    PP.bOverride_AutoExposureSpeedDown=true;PP.AutoExposureSpeedDown=1.3f;
    PP.bOverride_AutoExposureSpeedUp=true;PP.AutoExposureSpeedUp=2.8f;
    PP.bOverride_BloomIntensity=true;PP.BloomIntensity=.16f;
    PP.bOverride_MotionBlurAmount=true;PP.MotionBlurAmount=.085f;
    PP.bOverride_ColorGain=true;PP.ColorGain=FVector4(1.03,1.,.967,1.);
    PP.bOverride_ColorSaturation=true;PP.ColorSaturation=Novo?FVector4(1.05,1.1,1.22,1.04):FVector4(1.,1.,1.,.97);
    PP.bOverride_DynamicGlobalIlluminationMethod=true;
    if(Novo)
    {
        PP.bOverride_ReflectionMethod=true;
        PP.ReflectionMethod=Estado.Preset>0?EReflectionMethod::Lumen:EReflectionMethod::None;
        PP.bOverride_VignetteIntensity=true;PP.VignetteIntensity=.088f;
        PP.bOverride_SceneFringeIntensity=true;PP.SceneFringeIntensity=0;
        PP.bOverride_AmbientOcclusionIntensity=true;PP.AmbientOcclusionIntensity=.66f;
        PP.bOverride_ColorContrast=true;PP.ColorContrast=FVector4(1.047,1.043,1.036,1.0);
        PP.ColorGain=FVector4(1.06,1.018,.968,1.);
        PP.AutoExposureBias=.075f;
        PP.ColorSaturation=FVector4(1.045,1.1,1.27,1.03);
    }
    PP.DynamicGlobalIlluminationMethod=(Novo?Estado.Preset>0:Alto)?EDynamicGlobalIlluminationMethod::Lumen:EDynamicGlobalIlluminationMethod::None;
    UE_LOG(LogTemp,Display,TEXT("CR_AMBIENTE hora=%.2f nuvem=%s sol=%s"),Hora,*Nuvem->GetName(),*Sol->GetName());
}
void Nivel(ULevel* L,UWorld* W)
{
    auto* E=Mundos.Find(W);if(!L||!E)return;
    TMap<FString,UMaterialInterface*> Mats;
    for(AActor* A:L->Actors)
    {
        if(!IsValid(A))continue;
        if(UCRPontos::Ativo(W)&&A->IsA<ACRBairro>())
        {
            int32 Q=1;FParse::Value(FCommandLine::Get(),TEXT("CRNivel="),Q);Q=FMath::Clamp(Q,0,3);
            const int32 Alcance[]={3100,6400,8400,9800};
            constexpr float Densidade[]={.36f,.64f,.82f,1.f};
            TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Folhas(A);
            for(auto* C:Folhas)
            {
                FString Tipo=GetNameSafe(C->GetStaticMesh());
                if(UCRPontos::Dados()&&UCRPontos::Dados()->Menores.Num())
                {
                    const int AlcanceCasa=Q==0?12200:Q==1?16300:Q==2?20900:25600;
                    if(Tipo.Contains(TEXT("_Hlod")))
                    {
                        C->InstanceMinDrawDistance=AlcanceCasa-1600;
                        C->SetCullDistances(109000,145000);C->SetCastShadow(false);
                    }
                    else if(Tipo.Contains(TEXT("_Casa"))&&!Tipo.EndsWith(TEXT("_Casarao")))
                    {
                        C->SetCullDistances(AlcanceCasa-2400,AlcanceCasa);
                    }
                    else if(Tipo.StartsWith(TEXT("SM_H521_"))||Tipo.StartsWith(TEXT("SM_H522_")))
                    {
                        const bool Plantacao=Tipo.EndsWith(TEXT("_Milho"))||Tipo.EndsWith(TEXT("_Mandioca"))||Tipo.EndsWith(TEXT("_Palmal"));
                        if(Plantacao||Tipo.EndsWith(TEXT("_Macambira")))
                        {
                            C->SetCullDistances(5900+Q*2500,8100+Q*3100);C->SetCastShadow(false);
                        }
                        if(Tipo.EndsWith(TEXT("_Calcada"))||Tipo.EndsWith(TEXT("_Fios"))||Tipo.EndsWith(TEXT("_Poste")))
                        {
                            C->SetCullDistances(7300+Q*1800,9400+Q*2700);C->SetCastShadow(false);
                        }
                    }
                }
                if(Tipo.EndsWith(TEXT("_Capim")))
                {
                    C->SetCastShadow(false);C->SetCullDistances(Alcance[Q]*3/4,Alcance[Q]);
                    C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                    C->bEnableDensityScaling=true;
                    if(auto* D=IConsoleManager::Get().FindConsoleVariable(TEXT("foliage.DensityScale")))D->Set(Densidade[Q],ECVF_SetByGameOverride);
                    C->UpdateDensityScaling();
                    UE_LOG(LogTemp,Display,TEXT("E5 capim nivel=%d alcance=%d densidade=%.2f"),Q,Alcance[Q],Densidade[Q]);
                }
                if(Tipo.EndsWith(TEXT("_Moita")))C->SetCullDistances(5800+Q*1300,8600+Q*1300);
                if(Tipo.EndsWith(TEXT("_Palma"))||Tipo.EndsWith(TEXT("_Umbu"))||Tipo.EndsWith(TEXT("_Juazeiro"))||Tipo.EndsWith(TEXT("_Algaroba")))
                {
                    C->SetCullDistances(18500+Q*4700,24000+Q*6100);
                    C->SetWorldPositionOffsetDisableDistance(4000+Q*1600);
                }
            }
        }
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
    if(auto* Sol=E->Dia.Get();Sol && W->GetGameState() && E->ProxLuz<W->GetTimeSeconds())
    {
        const double Agora=W->GetGameState()->GetServerWorldTimeSeconds();
        const auto* F=W->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
        if(E->Amanhecer<0 || (F&&F->Fase==ECRFase::Saguao))E->Amanhecer=Agora;
        double T=FMath::Clamp((Agora-E->Amanhecer)/510.,0.,1.);
#if WITH_EDITOR
        if(FParse::Param(FCommandLine::Get(),TEXT("E5Entardecer")))T=1;
#endif
        const double Baixo=(.80+.2*T);
        const float Quente=float(Baixo*(.84+.16*T));
        Sol->SetWorldRotation(FRotator(-70+49*Baixo,-63+44*T,0));
        Sol->SetIntensity(9.6f-2.4f*Quente);
        Sol->SetLightColor(FLinearColor(1,.96f-.32f*Quente,.884f-.49f*Quente));
        E->ProxLuz=W->GetTimeSeconds()+.67;
    }
    FVector Local=P->GetActorLocation();
    const bool Novo=UCRPontos::Ativo(W);
    // Somente o lançador e os ensaios em jogo direto solicitam esta opção.
    if(Novo && !E->LimiteLido && W->WorldType==EWorldType::Game && W->GetTimeSeconds()>8 && GEngine)
    {
        E->LimiteLido=true;
        int32 Limite=0;
        if(FParse::Value(FCommandLine::Get(),TEXT("CRQuadros="),Limite)&&Limite>0&&AlimentacaoExterna())
        {
            const float Anterior=GEngine->GetMaxFPS();
            GEngine->SetMaxFPS(float(FMath::Clamp(Limite,30,144)));
            UE_LOG(LogTemp,Display,TEXT("E5 limite do jogo %.2f para %.2f"),Anterior,GEngine->GetMaxFPS());
        }
    }
    if(++E->Passos%(Novo?3:8)==0)
    {
        for(TActorIterator<ACharacter> I(W);I;++I)
            if(!I->IsLocallyControlled()||!I->IsPlayerControlled())
            {
                const double D2=FVector::DistSquared(Local,I->GetActorLocation());
                const bool Distante=D2>FMath::Square(Novo?4700.:8000.);
                auto* T=I->FindComponentByClass<UCRTrajes>();
                bool NaTela=false;
                if(T && IsValid(T->Modelo) && T->Modelo->Ativo && T->Modelo->Ativo->CorpoInteiro)
                {
                    auto* Corpo=T->Modelo->Corpo.Get();
                    NaTela=Corpo->WasRecentlyRendered(.45f);
                    const int Nivel=D2>FMath::Square(11500.)?4:D2>FMath::Square(5500.)?3:D2>FMath::Square(2400.)?2:0;
                    if(Corpo->GetForcedLOD()!=Nivel)Corpo->SetForcedLOD(Nivel);
                    Corpo->SetCastShadow(D2<FMath::Square(4400.));
                    Corpo->SetComponentTickInterval(Distante?(Novo?.19f:.1f):Nivel>1?.05f:0.f);
                    Corpo->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
                }
                if(W->GetNetMode()==NM_Standalone && I->GetController() && !I->IsPlayerControlled())
                {
                    if(Novo)
                    {
                        if(auto* V=I->FindComponentByClass<UCRVooComponent>();V && V->Estado==ECRVoo::Solo)V->SetComponentTickInterval(Distante?.25f:0.f);
                        if(auto* B=I->GetController()->FindComponentByClass<UCRBolsaComponent>())B->SetComponentTickInterval(Distante?.38f:.11f);
                        if(auto* A=Cast<AAIController>(I->GetController()))
                            if(auto* Rota=A->GetPathFollowingComponent())Rota->SetComponentTickInterval(Distante?.135f:0.f);
                        if(T && T->Modelo && T->Modelo->Corpo && !T->Modelo->Acao)
                        {
                            auto* Modelo=T->Modelo.Get();
                            Modelo->SetActorTickInterval(Distante?.16f:0.f);
                            Modelo->Corpo->bEnableUpdateRateOptimizations=true;
                        }
                        I->SetActorTickInterval(Distante?.135f:0.f);
                        I->GetCharacterMovement()->bAlwaysCheckFloor=!Distante;
                        if(T && T->Modelo && T->Modelo->Corpo && !T->Modelo->Acao)
                        {
                            const bool Longo=D2>FMath::Square(20500.);
                            auto* Corpo=T->Modelo->Corpo.Get();
                            if(Longo)Corpo->SetComponentTickInterval(.285f);
                        }
                    }
                    I->GetCharacterMovement()->SetComponentTickInterval(Distante?(Novo?.16f:.075f):0.f);
                    if(auto* Bot=Cast<AAIController>(I->GetController()))
                    {
                        Bot->SetActorTickInterval(Distante?(Novo?.145f:.075f):0.f);
                        if(auto* IA=Bot->GetBrainComponent())IA->SetComponentTickInterval(Distante?(Novo?.19f:.09f):0.f);
                    }
                }
                TInlineComponentArray<USkeletalMeshComponent*> Partes(*I);
                for(auto* C:Partes)
                {
                    C->bEnableUpdateRateOptimizations=true;
                    if(W->GetNetMode()==NM_Standalone && !I->IsPlayerControlled())
                    {
                        C->SetComponentTickInterval(Distante?(Novo?.24f:.1f):0.f);
                        if(Novo && C==I->GetMesh())
                        {
                            int LOD=Distante?3:D2>FMath::Square(1900.)?2:0;
                            if(C->GetForcedLOD()!=LOD)C->SetForcedLOD(LOD);
                        }
                        C->VisibilityBasedAnimTickOption=(NaTela||D2<FMath::Square(3400.))?
                            EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones:EVisibilityBasedAnimTickOption::OnlyTickMontagesWhenNotRendered;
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
    if(auto* E=Mundos.Find(W);E&&E->Cura.IsValid())W->RemoveOnActorSpawnedHandler(E->Cura);
    Mundos.Remove(W);
}
}

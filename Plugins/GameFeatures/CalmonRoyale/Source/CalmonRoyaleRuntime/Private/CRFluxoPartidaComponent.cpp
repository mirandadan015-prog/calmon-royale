#include "CRFluxoPartidaComponent.h"
#include "CRConfigPartida.h"
#include "CRTrajes.h"
#include "CRPainel.h"
#include "CRPontos.h"
#include "CRDanoVisual.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "Misc/PackageName.h"
#include "CRSeis.h"
#include "CRVeiculo.h"
#if WITH_EDITOR
#include "NiagaraSystem.h"
#endif
#include "CRVoo.h"
#include "CRZona.h"
#include "CRLoot.h"
#include "EngineUtils.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystemComponent.h"
#include "Character/LyraHealthComponent.h"
#include "Character/LyraPawnExtensionComponent.h"
#include "GameModes/LyraGameMode.h"
#include "GameModes/LyraExperienceManagerComponent.h"
#include "Teams/LyraTeamSubsystem.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Net/UnrealNetwork.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/Level.h"
#include "Scalability.h"
namespace CRAmb {void Iniciar(UWorld*);void Nivel(ULevel*,UWorld*);void Atualizar(UWorld*);void Fim(UWorld*);}
namespace CRQualidade
{
static void Aplicar(UWorld* Mundo,int Forcar=-1)
{
    if(!Mundo || Mundo->GetNetMode()==NM_DedicatedServer)return;
    int32 Preset=FParse::Param(FCommandLine::Get(),TEXT("CRAlto"))?2:1;
    if(UCRPontos::Ativo(Mundo))FParse::Value(FCommandLine::Get(),TEXT("CRNivel="),Preset);
    Preset=FMath::Clamp(Forcar<0?Preset:Forcar,0,3);
    const bool Alto=Preset>=2;
    auto Q=Scalability::GetQualityLevels();
    Q.SetFromSingleQualityLevel(Preset);
    Q.ResolutionQuality=Alto?83.f:60.f;
    Scalability::SetQualityLevels(Q,true);
    auto Valor=[](const TCHAR* Chave,int32 Nivel)
    {
        if(auto* C=IConsoleManager::Get().FindConsoleVariable(Chave))C->Set(Nivel,ECVF_SetByGameOverride);
    };
    Valor(TEXT("r.Streaming.PoolSize"),Alto?1000:420);
    Valor(TEXT("r.Streaming.LimitPoolSizeToVRAM"),1);
    Valor(TEXT("r.ScreenPercentage"),Alto?83:60);
    Valor(TEXT("r.Shadow.Virtual.Enable"),0);
    Valor(TEXT("r.Shadow.CSM.MaxCascades"),Alto?3:2);
    Valor(TEXT("r.Shadow.MaxCSMResolution"),Alto?2048:1024);
    Valor(TEXT("r.Lumen.HardwareRayTracing"),0);
    Valor(TEXT("r.Lumen.DiffuseIndirect.Allow"),Alto?1:0);
    Valor(TEXT("r.Lumen.Reflections.Allow"),0);
    Valor(TEXT("r.SSR.Quality"),Alto?2:0);
    Valor(TEXT("r.VolumetricFog"),Alto?1:0);
    Valor(TEXT("r.TSR.History.ScreenPercentage"),100);
    Valor(TEXT("r.DistanceFieldAO"),1);
    Valor(TEXT("r.VolumetricCloud"),1);
    Valor(TEXT("r.VolumetricCloud.ViewRaySampleCountMax"),Alto?72:24);
    Valor(TEXT("r.VolumetricCloud.Shadow.ViewRaySampleMaxCount"),Alto?8:3);
    const bool Leve=UCRPontos::Ativo(Mundo)&&!Alto;
    Valor(TEXT("r.AntiAliasingMethod"),Leve?2:4);
    if(Leve)
    {
        Valor(TEXT("r.TemporalAA.Upsampling"),1);
        Valor(TEXT("r.OneFrameThreadLag"),1);
        Valor(TEXT("r.Shadow.DistanceScale"),1);
        Valor(TEXT("r.ViewDistanceScale"),1);
        Valor(TEXT("r.VolumetricCloud.ShadowMap"),0);
        Valor(TEXT("r.SkyAtmosphere.FastSkyLUT"),1);
        Valor(TEXT("r.AmbientOcclusionLevels"),1);
        Valor(TEXT("r.DepthOfFieldQuality"),0);
        Valor(TEXT("r.TemporalAA.Quality"),1);
        Valor(TEXT("r.DistanceFieldAO"),0);
        Valor(TEXT("r.MotionBlurQuality"),0);
        Valor(TEXT("r.Streaming.PoolSize"),370);
        Valor(TEXT("r.BloomQuality"),2);
    }
    Valor(TEXT("r.Streaming.MaxTempMemoryAllowed"),36);
    if(!Alto)
    {
        Valor(TEXT("r.RenderTargetPoolMin"),205);
        Valor(TEXT("r.Streaming.MaxEffectiveScreenSize"),1080);
        Valor(TEXT("r.Shadow.CSM.MaxCascades"),1);
        Valor(TEXT("r.Shadow.MaxCSMResolution"),896);
        Valor(TEXT("r.VolumetricCloud.ViewRaySampleCountMax"),18);
        Valor(TEXT("r.TSR.ShadingRejection.Flickering"),0);
    }
    if(UCRPontos::Ativo(Mundo))
    {
        constexpr int Pool[]={260,440,480,620};
        if(Preset==1)
        {
            // Reserva de residência para as fachadas e envio de mipmaps em lotes pequenos.
            Valor(TEXT("r.Streaming.AmortizeCPUToGPUCopy"),1);
            Valor(TEXT("r.Streaming.MaxNumTexturesToStreamPerFrame"),4);
        }
        constexpr int Resol[]={52,60,72,83};
        auto Real=[](const TCHAR* Nome,float V){if(auto* C=IConsoleManager::Get().FindConsoleVariable(Nome))C->Set(V,ECVF_SetByGameOverride);};
        const bool GI=Preset>0;
        Valor(TEXT("r.ScreenPercentage"),Resol[Preset]);
        Valor(TEXT("r.OneFrameThreadLag"),1);
        // As consultas ao solo para os pés ficam no LOD próximo.
        Valor(TEXT("a.AnimNode.ControlRig.LODThreshold"),Alto?1:0);
        Valor(TEXT("a.URO.Enable"),1);
        Valor(TEXT("a.ParallelAnimEvaluation"),1);
        Valor(TEXT("a.ParallelAnimUpdate"),1);
        Valor(TEXT("a.ParallelAnimInterpolation"),1);
        Valor(TEXT("r.Shadow.Virtual.SMRT.AdaptiveRayCount"),1);
        Valor(TEXT("r.VSync"),0);
        Valor(TEXT("rhi.SyncInterval"),0);
        Valor(TEXT("r.RDG.ParallelExecute"),1);
        Valor(TEXT("r.AllowOcclusionQueries"),1);
        Valor(TEXT("r.Lumen.ScreenProbeGather.SpatialFilterNumPasses"),Alto?3:1);
        Valor(TEXT("r.MeshDrawCommands.DynamicInstancing"),1);
        Valor(TEXT("r.Shadow.Virtual.Cache"),1);
        Valor(TEXT("r.Shadow.Virtual.NonNanite.IncludeInCoarsePages"),Alto?1:0);

        Valor(TEXT("r.Streaming.PoolSize"),Pool[Preset]);
        Valor(TEXT("r.Streaming.MaxEffectiveScreenSize"),GI?1600:1024);
        Valor(TEXT("r.Streaming.MipBias"),GI?0:1);
        Valor(TEXT("r.ShadowQuality"),GI?Preset+2:2);
        Valor(TEXT("r.Shadow.Virtual.Enable"),GI?1:0);
        Valor(TEXT("r.Shadow.Virtual.MaxPhysicalPages"),Preset==3?1536:Preset==2?896:512);
        Real(TEXT("r.Shadow.Virtual.ResolutionLodBiasDirectional"),Preset==3?-.25f:Preset==2?.5f:1.55f);
        Valor(TEXT("r.Shadow.Virtual.SMRT.RayCountDirectional"),Preset==3?6:Preset==2?4:2);
        Valor(TEXT("r.Shadow.Virtual.SMRT.SamplesPerRayDirectional"),Preset==3?6:3);
        Valor(TEXT("r.Lumen.DiffuseIndirect.Allow"),GI?1:0);
        Valor(TEXT("r.Lumen.Reflections.Allow"),GI?1:0);
        Valor(TEXT("r.Lumen.TraceMeshSDFs.Allow"),Alto?1:0);
        Valor(TEXT("r.Lumen.ScreenProbeGather.DownsampleFactor"),Preset==3?16:Preset==2?24:32);
        Valor(TEXT("r.Lumen.ScreenProbeGather.TracingOctahedronResolution"),Preset==3?8:4);
        Valor(TEXT("r.Lumen.Reflections.DownsampleFactor"),Preset==3?1:2);
        Valor(TEXT("r.Lumen.Reflections.ScreenSpaceReconstruction.NumSamples"),Alto?5:3);
        Valor(TEXT("r.LumenScene.Radiosity.ProbeSpacing"),Alto?6:12);
        Real(TEXT("r.LumenScene.SurfaceCache.CardCaptureRefreshFraction"),.035f);
        Valor(TEXT("r.VolumetricCloud"),GI?1:0);
        Valor(TEXT("r.VolumetricCloud.ViewRaySampleCountMax"),Alto?40:12);
        Valor(TEXT("r.AmbientOcclusionLevels"),Alto?2:1);
        Valor(TEXT("r.AntiAliasingMethod"),GI?4:2);
        Valor(TEXT("r.TSR.History.ScreenPercentage"),100);
        Valor(TEXT("r.TSR.History.R11G11B10"),1);
        Valor(TEXT("r.TSR.History.UpdateQuality"),Alto?2:1);
        Valor(TEXT("r.TSR.RejectionAntiAliasingQuality"),Alto?2:1);
        Real(TEXT("r.Tonemapper.Sharpen"),GI?.43f:.25f);
        Real(TEXT("r.ViewDistanceScale"),Preset==0?.59f:Preset==1?.84f:Preset==2?1.f:1.18f);
        auto Ler=[](const TCHAR* K){auto* C=IConsoleManager::Get().FindConsoleVariable(K);return C?C->GetInt():-1;};
        UE_LOG(LogTemp,Display,TEXT("E5 preset=%d GI=%d ref=%d VSM=%d AA=%d tela=%d"),Preset,Ler(TEXT("r.Lumen.DiffuseIndirect.Allow")),Ler(TEXT("r.Lumen.Reflections.Allow")),Ler(TEXT("r.Shadow.Virtual.Enable")),Ler(TEXT("r.AntiAliasingMethod")),Ler(TEXT("r.ScreenPercentage")));
    }
    UE_LOG(LogTemp,Display,TEXT("CR_GRAFICOS nivel=%d pool=%d"),Scalability::GetQualityLevels().TextureQuality,IConsoleManager::Get().FindConsoleVariable(TEXT("r.Streaming.PoolSize"))->GetInt());
}
static void Detalhes(ULevel* Nivel, UWorld* Mundo)
{
    if(!Nivel||!Mundo||!Mundo->IsGameWorld())return;
    CRAmb::Nivel(Nivel,Mundo);
    for(AActor* A:Nivel->Actors)
    {
        if(!IsValid(A)||!A->ActorHasTag(TEXT("CC_E50"))||!A->ActorHasTag(TEXT("CalmonCidade")))continue;
        TInlineComponentArray<UHierarchicalInstancedStaticMeshComponent*> Grupos(A);
        for(auto* C:Grupos)
        {
            int32 Inicio,Fim;
            C->GetCullDistances(Inicio,Fim);
            const int32 Maximo=Fim>0?FMath::Min(Fim,15500):15500;
            if(Fim!=Maximo)C->SetCullDistances(Maximo*4/5,Maximo);
        }
    }
}
}

void CR6::Nivel(UWorld* W,int Valor){CRQualidade::Aplicar(W,Valor);}
namespace CRPartida
{
static void Entrada(APlayerState* PS, bool bBloquear)
{
    if (PS)
        if (auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(PS))
        {
            const auto Tag=FGameplayTag::RequestGameplayTag(TEXT("Gameplay.AbilityInputBlocked"));
            if (bBloquear) ASC->AddLooseGameplayTag(Tag);
            else ASC->RemoveLooseGameplayTag(Tag);
        }
}

static void PausarIA(AController* Controle,bool bPausa)
{
    if (auto* IA=Cast<AAIController>(Controle))
        if (auto* Cerebro=IA->GetBrainComponent())
        {
            if (bPausa && !Cerebro->IsPaused()) Cerebro->PauseLogic(TEXT("Calmon: aguardando a rodada"));
            if (!bPausa && Cerebro->IsPaused()) Cerebro->ResumeLogic(TEXT("Calmon: rodada liberada"));
        }
}

static void Desocupar(AController* C)
{
    if (C)
        if (APawn* P=C->GetPawn())
        {
            C->UnPossess();
            P->Destroy();
        }
}
}

UCRFluxoPartidaComponent::UCRFluxoPartidaComponent(const FObjectInitializer& Init):Super(Init)
{
    SetIsReplicatedByDefault(true);
    PrimaryComponentTick.bCanEverTick=false;
}

void UCRFluxoPartidaComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UCRFluxoPartidaComponent,Fase);
    DOREPLIFETIME(UCRFluxoPartidaComponent,Zona);
    DOREPLIFETIME(UCRFluxoPartidaComponent,Loot);
    DOREPLIFETIME(UCRFluxoPartidaComponent,Vivos);
    DOREPLIFETIME(UCRFluxoPartidaComponent,Limite);
    DOREPLIFETIME(UCRFluxoPartidaComponent,Treino6);
    DOREPLIFETIME(UCRFluxoPartidaComponent,Lista);
}

void UCRFluxoPartidaComponent::BeginPlay()
{
    Super::BeginPlay();
    CRQualidade::Aplicar(GetWorld());
    CR6::Montar(GetWorld());CR6::Terminal(GetWorld());
    if(UCRPontos::Ativo(GetWorld()))ACRVeiculo::Espalhar(GetWorld());
    CRAmb::Iniciar(GetWorld());
    for(auto* Nivel:GetWorld()->GetLevels())CRQualidade::Detalhes(Nivel,GetWorld());
    FWorldDelegates::LevelAddedToWorld.AddWeakLambda(this,[this](ULevel* L,UWorld* W){if(W==GetWorld())CRQualidade::Detalhes(L,W);});
    Config=LoadObject<UCRConfigPartida>(nullptr,TEXT("/CalmonRoyale/Experiences/DA_CRPartida.DA_CRPartida"));
    if (!Config)
    {
        UE_LOG(LogTemp,Error,TEXT("CR_FLUXO Configuracao DA_CRPartida indisponivel."));
        return;
    }
    if (GetNetMode()!=NM_DedicatedServer) bAdaptador=UCRDanoVisual::Conectar();
    TArray<FSoftObjectPath> PacotesCR;
    PacotesCR.Emplace(TEXT("/CalmonRoyale/Experiences/DA_CRTerritorio.DA_CRTerritorio"));
    // Evita compilar os efeitos visuais pela primeira vez durante a queda ou o combate.
    if(UCRPontos::Ativo(GetWorld())&&GetNetMode()!=NM_DedicatedServer)
    {
        for(const TCHAR* Recurso:{
            TEXT("/CalmonRoyale/Pontos/SM_H52_Bau"),
            TEXT("/CalmonRoyale/Voo/SM_CR_Velame"),
            TEXT("/Game/Effects/Particles/Weapons/NS_WeaponFire_MuzzleFlash_Rifle"),
            TEXT("/Game/Effects/Particles/Weapons/NS_WeaponFire_Tracer_Shotgun"),
            TEXT("/Game/Effects/Particles/Weapons/NS_WeaponFire_ShellEject"),
            TEXT("/Game/Effects/Particles/Weapons/NS_WeaponFire_Tracer"),
            TEXT("/Game/Effects/Particles/Weapons/NS_WeaponFire"),
            TEXT("/Game/Effects/Particles/Impacts/NS_ImpactDecals"),
            TEXT("/Game/Effects/Particles/Impacts/NS_DeathCubes"),
            TEXT("/Game/Effects/Particles/Impacts/NS_DamageNumbers"),
            TEXT("/Game/Effects/Camera/Damage/NS_Screen_DamageDirection")})
        {
            FString Caminho=Recurso;
            PacotesCR.Emplace(Caminho+TEXT(".")+FPackageName::GetShortName(Caminho));
        }
        UE_LOG(LogTemp,Display,TEXT("E52 pre-carga visual: %d pacotes"),PacotesCR.Num()-1);
    }
    FStreamableDelegate AoCarregarCR;
#if WITH_EDITOR
    // No jogo pelo editor, o Niagara pode adiar a preparação mesmo com o pacote já na memória.
    if(PacotesCR.Num()>1)AoCarregarCR=FStreamableDelegate::CreateWeakLambda(this,[PacotesCR]()
    {
        int32 IniciadosCR=0;
        for(const auto& CaminhoCR:PacotesCR)
        {
            if(auto* SistemaCR=Cast<UNiagaraSystem>(CaminhoCR.ResolveObject()))
            {
                SistemaCR->EnsureFullyLoaded();
                SistemaCR->PollForCompilationComplete(true);
                ++IniciadosCR;
            }
        }
        UE_LOG(LogTemp,Display,TEXT("E52 Niagara preparado no saguão: %d"),IniciadosCR);
    });
#endif
    PreCarga=UAssetManager::GetStreamableManager().RequestAsyncLoad(PacotesCR,MoveTemp(AoCarregarCR));
    if(UCRPontos::Ativo(GetWorld()))
    {
        Config=DuplicateObject<UCRConfigPartida>(Config,this);
        Config->Participantes=Config->ParticipantesPIE=30;
        Config->AlturaAviao=430;Config->AbrirAcima=150;Config->VelocidadeAviao=54;
        Config->VelocidadeVertical=7.5f;Config->VelocidadeHorizontal=12;
        Config->TempoSaguao=17;Config->PontoSaguao=FVector(-25850,-23100,118);
        Config->RaioInicialMetros=1416;
        Config->LimiteLoot=950;
        Config->FasesZona={{82,66,816,2},{58,54,512,4},{45,49,285,6},{32,41,123,8},{20,29,47,11},{12,19,0,17}};
        Config->BuscaMinima=14;Config->BuscaMaxima=38;Config->DistanciaBuscaMetros=184;
    }
    Capacidade=FMath::Clamp(GetWorld()->WorldType==EWorldType::PIE?Config->ParticipantesPIE:Config->Participantes,2,200);
    GetWorld()->GetTimerManager().SetTimer(Relogio,this,&ThisClass::Atualizar,0.2f,true);
}

void UCRFluxoPartidaComponent::EndPlay(const EEndPlayReason::Type Motivo)
{
    GetWorld()->GetTimerManager().ClearTimer(Relogio);
    if (bAdaptador) {UCRDanoVisual::Desconectar(); bAdaptador=false;}
    CRAmb::Fim(GetWorld());
    FWorldDelegates::LevelAddedToWorld.RemoveAll(this);
    PreCarga.Reset();
    if (Painel) Painel->RemoveFromParent();
    CRPartida::Entrada(LocalBloqueado.Get(),false);
    Super::EndPlay(Motivo);
}

float UCRFluxoPartidaComponent::Restante() const
{
    return FMath::Max(0.f,Limite-CastChecked<AGameStateBase>(GetOwner())->GetServerWorldTimeSeconds());
}

int32 UCRFluxoPartidaComponent::Posicao(const APlayerState* Estado) const
{
    if (Estado)
        for (const auto& J:Lista) if (J.Estado==Estado) return J.Lugar;
    return INDEX_NONE;
}

void UCRFluxoPartidaComponent::Mudar(ECRFase Nova,float Segundos)
{
    check(GetOwner()->HasAuthority());
    Fase=Nova;
    Limite=Segundos>0 ? GetWorld()->GetTimeSeconds()+Segundos : 0;
    GetOwner()->ForceNetUpdate();
    UE_LOG(LogTemp,Display,TEXT("CR_FLUXO %s, %d vivos, %d participantes, %.1f s"),
        *UEnum::GetValueAsString(Fase),Vivos,Lista.Num(),Segundos);
}

void UCRFluxoPartidaComponent::NovoSaguao()
{
    if (IsValid(Loot)) Loot->Destroy();
    Loot=nullptr;
    for (TActorIterator<ACRCaixa> It(GetWorld());It;++It) It->Destroy();
    if (IsValid(Aeronave)) Aeronave->Destroy();
    Aeronave=nullptr;
    for (auto& J:Lista)
    {
        if (!IsValid(J.Estado)) continue;
        AController* C=J.Estado->GetOwningController();
        if (C) if (auto* B=C->FindComponentByClass<UCRBolsaComponent>()) B->Esvaziar(false);
        CRPartida::Desocupar(C);
        if (C && J.Estado->IsABot()) C->Destroy();
    }
    Lista.Reset();
    Vivos=0;
    Mudar(ECRFase::Saguao);
}

bool UCRFluxoPartidaComponent::Inscrever(AController* Controle)
{
    auto* GM=GetWorld()->GetAuthGameMode<ALyraGameMode>();
    auto* PS=Controle?Controle->GetPlayerState<APlayerState>():nullptr;
    if (!GM || !PS || Posicao(PS)!=INDEX_NONE) return false;
    const int32 I=Lista.Num();
    const FVector Destino=Config->PontoSaguao+FVector(180*(I/10),180*(I%10),0);
    auto* Equipes=GetWorld()->GetSubsystem<ULyraTeamSubsystem>();
    // A comparação do Lyra exige dois IDs válidos e distintos para o modo solo.
    TSet<int32> Ocupados;
    for (const auto& J:Lista) if (J.Estado) Ocupados.Add(Equipes->FindTeamFromObject(J.Estado));
    int32 Id=1;
    while (Ocupados.Contains(Id)) ++Id;
    if (!Equipes->ChangeTeamForActor(PS,Id)) return false;
    PS->SetIsOnlyASpectator(false);
    Controle->ResetIgnoreInputFlags();
    if (!Controle->GetPawn()) GM->RestartPlayerAtTransform(Controle,FTransform(Destino));
    auto* Ator=Cast<ACharacter>(Controle->GetPawn());
    if (!Ator) return false;
    if (auto* Ext=ULyraPawnExtensionComponent::FindPawnExtensionComponent(Ator)) Ext->CheckDefaultInitialization();
    if(UCRPontos::Ativo(GetWorld()) && Ator->GetCharacterMovement())
    {
        auto* Mov=Ator->GetCharacterMovement();
        Mov->MaxWalkSpeed=Ator->IsPlayerControlled()?534:756;Mov->MaxWalkSpeedCrouched=310;Mov->JumpZVelocity=388;
        Mov->MaxAcceleration=2900;Mov->BrakingDecelerationWalking=2460;Mov->GroundFriction=6;Mov->GetNavAgentPropertiesRef().bCanCrouch=true;
    }
    Ator->SetActorEnableCollision(false);
    Ator->SetActorLocation(Destino,false,nullptr,ETeleportType::TeleportPhysics);
    Ator->GetCharacterMovement()->StopMovementImmediately();
    Ator->GetCharacterMovement()->DisableMovement();
    CRPartida::PausarIA(Controle,true);
    if (auto* Vida=Ator->FindComponentByClass<ULyraHealthComponent>())
    {
        Vida->OnDeathStarted.AddUniqueDynamic(this,&ThisClass::AoMorrer);
#if WITH_EDITOR
        Vida->OnHealthChanged.AddUniqueDynamic(this,&ThisClass::MedirDano);
#endif
    }
    auto* B=Controle->FindComponentByClass<UCRBolsaComponent>();
    if (!B) { B=NewObject<UCRBolsaComponent>(Controle); B->RegisterComponent(); }
    B->Preparar();
    if(!Ator->FindComponentByClass<UCRTrajes>())
    {
        auto* Trajes=NewObject<UCRTrajes>(Ator);Trajes->RegisterComponent();
    }
    Lista.AddDefaulted_GetRef().Estado=PS;
    ++Vivos;
    Ator->ForceNetUpdate();
    return true;
}

void UCRFluxoPartidaComponent::Preencher()
{
    for (auto It=GetWorld()->GetPlayerControllerIterator();It;++It)
    {
        auto* PC=It->Get();
        if (!PC || !PC->PlayerState || Posicao(PC->PlayerState)!=INDEX_NONE) continue;
        if (Lista.Num()>=Capacidade)
        {
            const int32 I=Lista.IndexOfByPredicate([](const FCRParticipante& J){return J.Estado && J.Estado->IsABot();});
            if (I==INDEX_NONE) { CRPartida::Desocupar(PC); continue; }
            auto* C=Lista[I].Estado->GetOwningController();
            Lista.RemoveAt(I);
            --Vivos;
            CRPartida::Desocupar(C);
            if (C) C->Destroy();
        }
        Inscrever(PC);
    }
    if (!Lista.Num()) return;
    if (!Limite) Mudar(ECRFase::Saguao,Config->TempoSaguao);
    if (Lista.Num()>=Capacidade) return;
    auto* GM=GetWorld()->GetAuthGameMode<ALyraGameMode>();
    auto* Classe=Config->ClasseBot.LoadSynchronous();
    if (!Classe || !GM) return;
    FActorSpawnParameters Params;
    Params.ObjectFlags|=RF_Transient;
    Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    // Distribui a criação dos bots para evitar um pico no início do PIE.
    for (int32 N=0;N<3 && Lista.Num()<Capacidade;++N)
    {
        auto* C=GetWorld()->SpawnActor<AAIController>(Classe,FVector::ZeroVector,FRotator::ZeroRotator,Params);
        if (!C) return;
        if (C->PlayerState) C->PlayerState->SetPlayerName(FString::Printf(TEXT("Calmon %02d"),Lista.Num()+1));
        GM->GenericPlayerInitialization(C);
        if (!Inscrever(C)) { C->Destroy(); return; }
    }
}

void UCRFluxoPartidaComponent::MedirDano(ULyraHealthComponent* Vida,float Antes,float Depois,AActor* Autor)
{
    if (Depois>=Antes || !Autor || !Vida || !GetOwner()->HasAuthority()) return;
    auto* P=Cast<APawn>(Vida->GetOwner());
    auto* PS=Cast<APlayerState>(Autor);
    if (auto* A=Cast<APawn>(Autor)) PS=A->GetPlayerState();
    if (auto* C=Cast<AController>(Autor)) PS=C->PlayerState;
    if (!PS && Autor->GetInstigator()) PS=Autor->GetInstigator()->GetPlayerState();
    if (P && PS && PS->IsABot() && PS!=P->GetPlayerState()) ++AcertosBots;
}
void UCRFluxoPartidaComponent::AoMorrer(AActor* Ator)
{
    if (!GetOwner()->HasAuthority() || Fase==ECRFase::Fim || Fase==ECRFase::Saguao) return;
    for (int32 I=0;I<Lista.Num();++I)
        if (Lista[I].Estado && Lista[I].Estado->GetPawn()==Ator) { RegistrarSaida(I); return; }
}

void UCRFluxoPartidaComponent::RegistrarSaida(int32 I)
{
    if (Lista[I].Lugar || Vivos<1) return;
    APawn* P=IsValid(Lista[I].Estado)?Lista[I].Estado->GetPawn():nullptr;
    auto* V=P?P->FindComponentByClass<UCRVooComponent>():nullptr;
    UE_LOG(LogTemp,Display,TEXT("CR_SAIDA indice=%d estado=%d local=%s"),I,V?int32(V->Estado):-1,P?*P->GetActorLocation().ToCompactString():TEXT("sem pawn"));
    Lista[I].Lugar=Vivos--;
    if (P && P->GetController())
        if (auto* B=P->GetController()->FindComponentByClass<UCRBolsaComponent>()) B->Esvaziar(true);
    if (IsValid(Lista[I].Estado) && !Lista[I].Estado->IsABot()) Lista[I].Estado->SetIsOnlyASpectator(true);
    GetOwner()->ForceNetUpdate();
}

void UCRFluxoPartidaComponent::Encerrar()
{
    for (auto& J:Lista)
        if (!J.Lugar && J.Estado)
        {
            J.Lugar=1;
            CRPartida::PausarIA(J.Estado->GetOwningController(),true);
            if (auto* P=Cast<ACharacter>(J.Estado->GetPawn()))
                P->GetCharacterMovement()->DisableMovement();
        }
    if (IsValid(Zona)) Zona->Destroy();
    Zona=nullptr;
    Mudar(ECRFase::Fim,Config->TempoResultado);
}

void UCRFluxoPartidaComponent::AtualizarPainel()
{
    APlayerController* PC=GetWorld()->GetFirstPlayerController();
    if (!PC || !PC->IsLocalPlayerController() || !PC->PlayerState) return;
    if (!Painel && PC->GetLocalPlayer())
    {
        Painel=CreateWidget<UCRPainel>(PC,UCRPainel::StaticClass());
        if (Painel) {Painel->SetVisibility(ESlateVisibility::HitTestInvisible); if(UCRPontos::Ativo(GetWorld()))Painel->AddToViewport(1500);else Painel->AddToPlayerScreen(60);}
    }
    if (Painel) Painel->Atualizar(*this);
    const auto* V=PC->GetPawn()?PC->GetPawn()->FindComponentByClass<UCRVooComponent>():nullptr;
    bool bLivre=(!Painel||!Painel->Aberto)&&(Treino6||(V && V->Estado==ECRVoo::Solo && Fase!=ECRFase::Fim && Fase!=ECRFase::Saguao));
    APlayerState* Bloquear=(!bLivre || Posicao(PC->PlayerState)!=0)?PC->PlayerState.Get():nullptr;
    if (LocalBloqueado.Get()!=Bloquear)
    {
        CRPartida::Entrada(LocalBloqueado.Get(),false);
        LocalBloqueado=Bloquear;
        CRPartida::Entrada(Bloquear,true);
    }
}

void UCRFluxoPartidaComponent::Atualizar()
{
    CRAmb::Atualizar(GetWorld());
    DosarBots();
    if (GetNetMode()!=NM_DedicatedServer) AtualizarPainel();
    if (!GetOwner()->HasAuthority()) return;
    if (!bPronto)
    {
        auto* XP=GetOwner()->FindComponentByClass<ULyraExperienceManagerComponent>();
        if (!XP || !XP->IsExperienceLoaded()) return;
        bPronto=true;
        NovoSaguao();
    }
    if (Fase==ECRFase::Fim)
    {
        if (Restante()<=0) NovoSaguao();
        return;
    }
    for (int32 I=Lista.Num()-1;I>=0;--I)
    {
        auto* PS=Lista[I].Estado.Get();
        if (Lista[I].Lugar)
        {
            if (IsValid(PS) && PS->GetPawn())
            {
                auto* H=PS->GetPawn()->FindComponentByClass<ULyraHealthComponent>();
                if (H && !H->IsDeadOrDying()) CRPartida::Desocupar(PS->GetOwningController());
            }
            continue;
        }
        if (!IsValid(PS) || !PS->GetOwningController() || !PS->GetPawn())
        {
            if (Fase==ECRFase::Saguao) { Lista.RemoveAt(I); --Vivos; }
            else RegistrarSaida(I);
        }
    }
    if (Fase==ECRFase::Saguao)
    {
        Preencher();
        for (auto& J:Lista)
            if (J.Estado && J.Estado->IsABot()) CRPartida::PausarIA(J.Estado->GetOwningController(),true);
        if(UCRPontos::Ativo(GetWorld()))
        {
            static const bool Exigir6=!FString(FCommandLine::Get()).Contains(TEXT("-CRRealismo="))||FString(FCommandLine::Get()).Contains(TEXT("E6_Rede"))||FString(FCommandLine::Get()).Contains(TEXT("E6_F6"))||FString(FCommandLine::Get()).Contains(TEXT("E6_Integrado"));
            if(Exigir6)for(const auto& J:Lista)if(J.Estado&&!J.Estado->IsABot()&&J.Estado->GetPawn())
                if(auto* T=J.Estado->GetPawn()->FindComponentByClass<UCRTrajes>();!T||!T->Pronto6)
                {Limite=GetWorld()->GetTimeSeconds()+Config->TempoSaguao;return;}
        }
        const FString Args6(FCommandLine::Get());
        if(UCRPontos::Ativo(GetWorld())&&Vivos==Capacidade&&Limite&&
            (!Args6.Contains(TEXT("-CRRealismo="))||Args6.Contains(TEXT("E6_Rede"))||Args6.Contains(TEXT("E6_F7"))||Args6.Contains(TEXT("E6_Integrado"))))
        {
            if(!Treino6)Treinar6(true);
            if(Restante()>0){Praticar6();return;}
            Treinar6(false);
        }
        if (Vivos==Capacidade && Limite && Restante()<=0) IniciarVoo();
        return;
    }
    for (auto It=GetWorld()->GetPlayerControllerIterator();It;++It)
        if (auto* PC=It->Get(); PC && PC->PlayerState && PC->GetPawn() && Posicao(PC->PlayerState)==INDEX_NONE)
            CRPartida::Desocupar(PC);
    if (Vivos<=1) { Encerrar(); return; }
    if (Fase==ECRFase::Aviao || Fase==ECRFase::Queda) AcompanharVoo();
}

#include "CRPatio6.inl"
void UCRFluxoPartidaComponent::IniciarVoo()
{
    Aeronave=GetWorld()->SpawnActor<ACRAviao>();
    if (!Aeronave) return;
    Aeronave->Iniciar(*Config);
    Mudar(ECRFase::Aviao,Aeronave->Duracao);
    Loot=GetWorld()->SpawnActor<ACRGeradorLoot>();
    if (Loot) Loot->Inicializar(Config);
    Zona=GetWorld()->SpawnActor<ACRZona>();
    if (Zona) Zona->Iniciar(Config);
    int32 I=0;
    for (auto& J:Lista)
        if (J.Estado && J.Estado->GetPawn())
        {
            auto* V=NewObject<UCRVooComponent>(J.Estado->GetPawn());
            V->RegisterComponent();
            V->Embarcar(Aeronave,Config,I++);
        }
}

void UCRFluxoPartidaComponent::AcompanharVoo()
{
    int32 Bordo=0,Ar=0;
    for (auto& J:Lista)
        if (!J.Lugar && J.Estado && J.Estado->GetPawn())
            if (auto* V=J.Estado->GetPawn()->FindComponentByClass<UCRVooComponent>())
            {
                Bordo+=V->Estado==ECRVoo::Bordo;
                Ar+=V->Estado!=ECRVoo::Solo;
            }
    if (!Bordo && Fase==ECRFase::Aviao)
    {
        if (Aeronave) Aeronave->SetLifeSpan(2);
        Mudar(ECRFase::Queda);
    }
    if (!Ar && Fase==ECRFase::Queda)
    {
        Mudar(ECRFase::Combate);
        // Cada bot já iniciou a busca ao tocar o chão.
    }
}

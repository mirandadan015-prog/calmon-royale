#include "CRTrajes.h"
#include "CRSeis.h"
#include "Misc/App.h"
#include "GameFramework/PlayerInput.h"
#include "Rendering/DrawElements.h"
#include "CRPontos.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Animation/AnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CRFluxoPartidaComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/ChildActorComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"
#include "Cosmetics/LyraCharacterPartTypes.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Net/UnrealNetwork.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"

namespace CRModa
{
static bool Ensaio()
{
#if WITH_EDITOR
    return FParse::Param(FCommandLine::Get(),TEXT("CRProvaRoupa")) || FString(FCommandLine::Get()).Contains(TEXT("-CRRealismo="));
#else
    return false;
#endif
}
static FString Slot(){return Ensaio()?TEXT("CR_Teste_GuardaRoupa"):TEXT("CR_GuardaRoupa");}
static ECRFase Fase(UWorld* W)
{
    auto* G=W->GetGameState();auto* F=G?G->FindComponentByClass<UCRFluxoPartidaComponent>():nullptr;
    return F?F->Fase:ECRFase::Fim;
}
static UCRSkinDefinition* Dados(int Id)
{
    FString Nome=FString::Printf(TEXT("DA_CR_Traje_%02d"),Id);
    return LoadObject<UCRSkinDefinition>(nullptr,*(TEXT("/CalmonRoyale/Trajes/")+Nome+TEXT(".")+Nome),nullptr,LOAD_NoWarn);
}
static FLinearColor Cor(int N)
{
    const TCHAR* T[]={TEXT("EAF0F4"),TEXT("66D58E"),TEXT("58B7FF"),TEXT("C690FE"),TEXT("FFCA57")};
    return FLinearColor::FromSRGBColor(FColor::FromHex(T[FMath::Clamp(N,0,4)]));
}
static FString Raro(int N)
{
    const TCHAR* T[]={TEXT("COMUM"),TEXT("INCOMUM"),TEXT("RARO"),TEXT("ÉPICO"),TEXT("LENDÁRIO")};
    return T[FMath::Clamp(N,0,4)];
}
}
#include "EngineUtils.h"
#include "CRVeiculo.h"
#include "CRMovimento6.inl"
void UCRTrajes::Veiculo_Implementation()
{
    auto* P=Cast<ACharacter>(GetOwner());if(!P||(P->IsHidden()&&!ACRVeiculo::Atual(P)))return;
    auto* V=P->FindComponentByClass<UCRVooComponent>();
    if(!V||V->Estado!=ECRVoo::Solo)return;
    if(auto* A=ACRVeiculo::Atual(P)){A->Usar(P);return;}
    ACRVeiculo* Prox=nullptr;double Dist=375;
    for(TActorIterator<ACRVeiculo> It(GetWorld());It;++It)
    {
        double D=FVector::Distance(P->GetActorLocation(),It->GetActorLocation());
        if(It->Vida>0&&D<Dist){Prox=*It;Dist=D;}
    }
    if(Prox)Prox->Usar(P);
}
void UCRTrajes::Acelerar_Implementation(float Frente,float Lado,bool Freio)
{
    if(auto* A=ACRVeiculo::Atual(Cast<APawn>(GetOwner()));A&&A->Pessoas.Num()&&A->Pessoas[0]==GetOwner())A->Comando(Frente,Lado,Freio);
}
ACRModelo::ACRModelo()
{
    PrimaryActorTick.bCanEverTick=true;PrimaryActorTick.bStartWithTickEnabled=false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Raiz")));
    Corpo=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Corpo"));
    Roupa=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Roupa"));
    Rosto=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Rosto"));
    Pose=CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("Gesto"));
    for(USkinnedMeshComponent* C:TArray<USkinnedMeshComponent*>{Corpo.Get(),Roupa.Get(),Rosto.Get(),Pose.Get()})
    {
        C->SetupAttachment(GetRootComponent());
        C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        C->SetGenerateOverlapEvents(false);C->SetCanEverAffectNavigation(false);
    }
    Pose->SetVisibility(false);Pose->SetComponentTickEnabled(false);
}
void ACRModelo::Vestir(UCRSkinDefinition* S,USkeletalMeshComponent* Base)
{
    if(!S||(!S->CorpoInteiro&&(!S->Corpo||!S->Conjunto)))return;
    if(Ativo==S&&Guia==Base)return;
    Encerrar();
    Ativo6=false;Pose->SetVisibility(false);Corpo->SetVisibility(true);
    if(Base&&Cast<ACharacter>(Base->GetOwner()))
    {
        PrimaryActorTick.TickGroup=TG_PostPhysics;
        AddTickPrerequisiteComponent(Base);Pose->AddTickPrerequisiteActor(this);
        SetActorTickEnabled(true);
    }
    Corpo->SetLeaderPoseComponent(nullptr,true);Roupa->SetLeaderPoseComponent(nullptr,true);
    Corpo->SetAnimInstanceClass(nullptr);Corpo->EmptyOverrideMaterials();Pose->EmptyOverrideMaterials();
    if(S->CorpoInteiro)
    {
        Ativo=S;Guia=Base;
        Rosto->SetSkeletalMesh(nullptr);Roupa->SetSkeletalMesh(nullptr);
        Corpo->SetSkeletalMesh(S->CorpoInteiro);
        if(!Base)Corpo->AttachToComponent(GetRootComponent(),FAttachmentTransformRules::SnapToTargetNotIncludingScale);
        if(Base&&S->AnimBP)
        {
            Corpo->AttachToComponent(Base,FAttachmentTransformRules::SnapToTargetNotIncludingScale);
            Corpo->AddTickPrerequisiteComponent(Base);
            Corpo->SetAnimInstanceClass(S->AnimBP);
        }
        return;
    }
    Corpo->AttachToComponent(GetRootComponent(),FAttachmentTransformRules::SnapToTargetNotIncludingScale);
    Ativo=S;Guia=Base;Corpo->SetSkeletalMesh(S->Corpo);Roupa->SetSkeletalMesh(S->Conjunto);
    Corpo->SetLeaderPoseComponent(Base,true);
    Roupa->SetLeaderPoseComponent(Base?Base:Corpo.Get(),true);
    Roupa->SetCastShadow(false);Corpo->SetDisablePostProcessBlueprint(true);
    for(int I=0;I<S->Materiais.Num();I++)
    {
        if(!S->Materiais[I])continue;
        UMaterialInterface* Fonte=S->Materiais[I].Get();
        if(UCRPontos::Ativo(GetWorld()))
        {
            const FString Nome=I==5?TEXT("MI5_RoupaMetal"):(I==2||I==4)?TEXT("MI5_RoupaCouro"):TEXT("MI5_RoupaTecido");
            if(auto* Novo=LoadObject<UMaterialInterface>(nullptr,*(TEXT("/CalmonRoyale/Visual/")+Nome+TEXT(".")+Nome)))Fonte=Novo;
        }
        auto* M=UMaterialInstanceDynamic::Create(Fonte,this);
        if(S->Cores.IsValidIndex(I))M->SetVectorParameterValue(TEXT("Tinta"),S->Cores[I]);
        Roupa->SetMaterial(I,M);
    }
    Rosto->SetSkeletalMesh(nullptr);
    if(!S->CabecaMetaHuman.IsNull())
    {
        Rosto->SetSkeletalMesh(S->CabecaMetaHuman.LoadSynchronous());
        Rosto->SetForcedLOD(FMath::Max(3,S->LODCabeca)+1);
        Rosto->SetLeaderPoseComponent(Base?Base:Corpo.Get(),true);
        Corpo->HideBoneByName(TEXT("head"),EPhysBodyOp::PBO_None);
    }
    else Corpo->UnHideBoneByName(TEXT("head"));
}
void ACRModelo::Encerrar()
{
    if(!Acao)return;
    Acao=0;Ativo6=false;SetActorTickEnabled(Guia&&Cast<ACharacter>(Guia->GetOwner()));
    Pose->SetVisibility(false);Pose->SetComponentTickEnabled(false);
    Corpo->SetVisibility(true);if(Ativo&&!Ativo->CorpoInteiro)Roupa->SetLeaderPoseComponent(Guia?Guia.Get():Corpo.Get(),true);
}
void ACRModelo::Gesto(int Id)
{
    if(!Ativo||Id<1||Id>2)return;
    Tempo=0;Acao=Id;Pose->SetSkinnedAssetAndUpdate(Corpo->GetSkeletalMeshAsset());
    Pose->SetComponentTickEnabled(true);Pose->SetVisibility(true);Corpo->SetVisibility(false);
    if(!Ativo->CorpoInteiro)Roupa->SetLeaderPoseComponent(Pose,true);
    SetActorTickEnabled(true);
}
void ACRModelo::Tick(float Dt)
{
    Super::Tick(Dt);
    if(!Acao){Mover(Dt);return;}
    Tempo+=Dt;
    if(Tempo>3.2f || (Guia&&Guia->GetOwner()->GetVelocity().SizeSquared()>6400) || CRModa::Fase(GetWorld())==ECRFase::Aviao){Encerrar();return;}
    const float A=FMath::Sin(Tempo*7.854f),B=FMath::Cos(Tempo*7.854f);
    const float K=FMath::Clamp(FMath::Min(Tempo,3.2f-Tempo)*5.f,0.f,1.f);
    const bool Festa=Acao==1;
    const auto& Ref=Corpo->GetSkeletalMeshAsset()->GetRefSkeleton();
    TArray<FTransform> Comp;
    for(int I=0;I<Ref.GetRawBoneNum();I++)
    {
        auto Tr=Ref.GetRefBonePose()[I];int Pai=Ref.GetParentIndex(I);
        if(Pai>=0)Tr*=Comp[Pai];
        const FName N=Ref.GetBoneName(I);
        auto Girar=[&](FVector Eixo,float Ang){Tr.SetRotation(FQuat(Eixo,FMath::DegreesToRadians(Ang*K))*Tr.GetRotation());};
        bool Mudar=false;
        if(N==TEXT("pelvis"))
        {
            Tr.AddToTranslation(FVector(0,Festa?0:A*8,Festa?FMath::Max(0.f,A)*8:-2+2*B)*K);
            Girar(FVector::UpVector,Festa?A*6:A*14);Mudar=true;
        }
        if(N==TEXT("spine_03")){Girar(FVector::ForwardVector,A*(Festa?6:11));Mudar=true;}
        for(int S:{-1,1})
        {
            if(N==(S<0?TEXT("upperarm_l"):TEXT("upperarm_r"))){Girar(FVector::RightVector,S*(Festa?108+14*A:-20+9*B));Girar(FVector::UpVector,S*(Festa?-8:-27));Mudar=true;}
            if(N==(S<0?TEXT("lowerarm_l"):TEXT("lowerarm_r"))){Girar(FVector::ForwardVector,Festa?19:48-S*A*9);Mudar=true;}
            if(N==(S<0?TEXT("thigh_l"):TEXT("thigh_r"))){Girar(FVector::ForwardVector,Festa?3:S*B*15);Mudar=true;}
            if(N==(S<0?TEXT("calf_l"):TEXT("calf_r"))){Girar(FVector::ForwardVector,Festa?-6:-17*FMath::Max(0.f,S*B));Mudar=true;}
        }
        if(Mudar)Pose->SetBoneTransformByName(N,Tr,EBoneSpaces::ComponentSpace);
        Comp.Add(Tr);
    }
    Pose->MarkRefreshTransformDirty();
}
UCRTrajes::UCRTrajes()
{
    PrimaryComponentTick.bCanEverTick=true;SetIsReplicatedByDefault(true);
}
void UCRTrajes::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UCRTrajes,Escolha);DOREPLIFETIME(UCRTrajes,Deitado);DOREPLIFETIME(UCRTrajes,Pronto6);
}
void UCRTrajes::BeginPlay()
{
    Super::BeginPlay();
    for(const TCHAR* Id:{TEXT("Base"),TEXT("Pistolinha"),TEXT("Terno"),TEXT("Verde"),TEXT("Vaqueiro"),TEXT("Guardiao"),TEXT("Noturno"),TEXT("Piloto"),TEXT("Elite")})
    {
        FString Nome=FString(TEXT("DA_CR_Personagem_"))+Id;
        FString Caminho=FString(TEXT("/CalmonRoyale/IA/"))+Id+TEXT("/")+Nome;
        if(auto* D=LoadObject<UCRSkinDefinition>(nullptr,*(Caminho+TEXT(".")+Nome),nullptr,LOAD_NoWarn|LOAD_Quiet))
            if(D->CorpoInteiro&&D->AnimBP)
            {
                if(FString(Id)==TEXT("Vaqueiro"))D->Nome=FText::FromString(TEXT("Vaqueiro do Sertão (IA)"));
                Catalogo.Add(D);
            }
    }
    Novos=Catalogo.Num();
    for(int I=0;I<8;I++)Catalogo.Add(CRModa::Dados(I));
    if(auto* P=Cast<ACharacter>(GetOwner());P&&P->HasAuthority() && !P->IsPlayerControlled())
        Escolha=Novos?FMath::Max(0,FMath::RandRange(-2,Novos-1)):FMath::RandRange(0,7);
    Aplicar();
    Instalar();
}
void UCRTrajes::EndPlay(const EEndPlayReason::Type Motivo)
{
    Fechar();Super::EndPlay(Motivo);
}
void UCRTrajes::Instalar()
{
    auto* P=Cast<ACharacter>(GetOwner());if(!P)return;
    if(!Instalado&&P->HasAuthority()&&P->GetController())
    {
        // Os componentes de cosméticos do Lyra expõem as operações via UFUNCTION no módulo do jogo.
        UClass* Ctrl=FindObject<UClass>(nullptr,TEXT("/Script/LyraGame.LyraControllerComponent_CharacterParts"));
        UClass* Peao=FindObject<UClass>(nullptr,TEXT("/Script/LyraGame.LyraPawnComponent_CharacterParts"));
        auto* Dono=P->GetController();
        if(!Ctrl||!Peao||!P->GetComponentByClass(Peao))return;
        auto* C=Dono->GetComponentByClass(Ctrl);
        if(!C){C=NewObject<UActorComponent>(Dono,Ctrl);C->RegisterComponent();}
        auto* Tirar=C->FindFunction(TEXT("RemoveAllCharacterParts"));
        auto* Por=C->FindFunction(TEXT("AddCharacterPart"));
        if(!Tirar||!Por)return;
        C->ProcessEvent(Tirar,nullptr);
        struct FArgs { FLyraCharacterPart Part; } Args;
        Args.Part.PartClass=ACRModelo::StaticClass();
        C->ProcessEvent(Por,&Args);
        Instalado=true;
    }
    if(GetNetMode()==NM_DedicatedServer){SetComponentTickEnabled(false);return;}
    if(!IsValid(Modelo))
    {
        TInlineComponentArray<UChildActorComponent*> Partes(P);
        for(auto* C:Partes)
            if(auto* A=Cast<ACRModelo>(C->GetChildActor()))
            {
                Modelo=A;Aplicar();
                if(CRModa::Ensaio())UE_LOG(LogTemp,Display,TEXT("CR_ROUPA Lyra %s id=%d"),*P->GetName(),Escolha);
                break;
            }
    }
}
void UCRTrajes::Aplicar()
{
    auto* P=Cast<ACharacter>(GetOwner());
    if(!P||!Catalogo.IsValidIndex(Escolha)||!Catalogo[Escolha])return;
    auto* Escolhido=Catalogo[Escolha].Get();
    if(auto* Cap=P->GetCapsuleComponent())
    {
        if(!MeiaBase)
        {
            MeiaBase=Cap->GetUnscaledCapsuleHalfHeight();RaioBase=Cap->GetUnscaledCapsuleRadius();
            OrigemMalha=P->GetMesh()->GetRelativeLocation();
            Olho=P->BaseEyeHeight;Agacha=P->GetCharacterMovement()->GetCrouchedHalfHeight();
        }
        const float Esc=Escolhido->CorpoInteiro?FMath::Clamp(Escolhido->Altura/180.f,.83f,1.f):1.f;
        const float Meio=MeiaBase*Esc;
        const float Raio=RaioBase*(Escolhido->Altura<155.f?.93f:Esc);
        if(!P->bIsCrouched && !FMath::IsNearlyEqual(Meio,Cap->GetUnscaledCapsuleHalfHeight()))
        {
            const float Delta=Meio-Cap->GetUnscaledCapsuleHalfHeight();
            Cap->SetCapsuleSize(Raio,Meio,true);
            if(P->HasAuthority())P->AddActorWorldOffset(FVector(0,0,Delta),false,nullptr,ETeleportType::TeleportPhysics);
            P->GetMesh()->SetRelativeLocation(OrigemMalha+FVector(0,0,MeiaBase-Meio));
            P->CacheInitialMeshOffset(P->GetMesh()->GetRelativeLocation(),P->GetMesh()->GetRelativeRotation());
            P->GetCharacterMovement()->SetCrouchedHalfHeight(Agacha*Esc);P->BaseEyeHeight=Olho*Esc;
        }
    }
    if(IsValid(Modelo))Modelo->Vestir(Escolhido,P->GetMesh());
}
void UCRTrajes::Selecionar_Implementation(uint8 Id)
{
    if(CRModa::Fase(GetWorld())!=ECRFase::Saguao || !Catalogo.IsValidIndex(Id)||!Catalogo[Id])return;
    Escolha=Id;Aplicar();GetOwner()->ForceNetUpdate();
}
void UCRTrajes::PedirGesto_Implementation(uint8 Id)
{
    auto F=CRModa::Fase(GetWorld());
    if(Id<1||Id>2||(F!=ECRFase::Saguao&&F!=ECRFase::Combate) || GetOwner()->GetVelocity().SizeSquared()>6400)return;
    float Agora=GetWorld()->GetTimeSeconds();
    if(Agora-Ultimo<1.f)return;
    Ultimo=Agora;MostrarGesto(Id);
}
void UCRTrajes::MostrarGesto_Implementation(uint8 Id)
{
    if(IsValid(Modelo))Modelo->Gesto(Id);
}
void UCRTrajes::Postura_Implementation(bool Baixa,bool Deitar,bool Sprint)
{
    auto* P=Cast<ACharacter>(GetOwner());if(!P||!UCRPontos::Ativo(GetWorld()))return;
    auto* V=P->FindComponentByClass<UCRVooComponent>();if(V&&V->Estado!=ECRVoo::Solo)return;
    Deitado=Baixa&&Deitar;
    auto* Mov=P->GetCharacterMovement();
    Mov->MaxWalkSpeed=Sprint?756:534;Mov->MaxWalkSpeedCrouched=Deitado?120:310;
    Mov->SetCrouchedHalfHeight(Deitado?FMath::Max(36.f,P->GetCapsuleComponent()->GetScaledCapsuleRadius()):FMath::Max(45.f,Agacha));
    if(Baixa)P->Crouch();else P->UnCrouch();
}
void UCRTrajes::TickComponent(float Dt,ELevelTick Tipo,FActorComponentTickFunction* Tick)
{
    Super::TickComponent(Dt,Tipo,Tick);
    auto* P=Cast<ACharacter>(GetOwner());if(!P)return;
    if(!IsValid(Modelo))Instalar();
    auto* PC=Cast<APlayerController>(P->GetController());
    if(!PC || !PC->IsLocalController())
    {
        if(MenuAtual)Fechar();
        if(P->HasAuthority()&&P->GetController()&&GetWorld()->GetGameState())
        {
            auto* Fluxo6=GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
            if(Fluxo6&&Fluxo6->Treino6)
            {
                SetComponentTickInterval(0.f);
                int I=Fluxo6->Lista.IndexOfByPredicate([P](const FCRParticipante& J){return J.Estado==P->GetPlayerState();});
                if(I!=INDEX_NONE)
                {
                    double T=36.-Fluxo6->Restante();
                    FVector Onde(110400-530+(I/10)*522+218*sin(T+I),400+(I%10-4.5)*302+112*cos(T*2+I),507);
                    FVector D=Onde-P->GetActorLocation();
                    P->AddMovementInput(D.GetSafeNormal2D(),FMath::Min(.58,D.Size2D()/224.),true);
                }
                return;
            }
        }
        SetComponentTickInterval(.45f);return;
    }
    if(PrimaryComponentTick.TickInterval>0.f)SetComponentTickInterval(0.f);
    auto F=CRModa::Fase(GetWorld());
    if(!Carregou && F==ECRFase::Saguao)
    {
        Carregou=true;
        if(UGameplayStatics::DoesSaveGameExist(CRModa::Slot(),0))
        {
            if(auto* Salvo=Cast<UCRGuardaRoupaSave>(UGameplayStatics::LoadGameFromSlot(CRModa::Slot(),0)))
            {
                int Id=Salvo->Codigo.IsNone()?(Salvo->Traje<8?Novos+Salvo->Traje:0):Catalogo.IndexOfByPredicate([Salvo](UCRSkinDefinition* D){return D&&D->GetFName()==Salvo->Codigo;});
                if(!Catalogo.IsValidIndex(Id)||!Catalogo[Id])Id=0;
                if(Salvo->Codigo.IsNone()&&Catalogo[Id])
                {
                    const auto Backup=CRModa::Slot()+TEXT("_Etapa2");
                    if(UGameplayStatics::DoesSaveGameExist(Backup,0)||UGameplayStatics::SaveGameToSlot(Salvo,Backup,0))
                    {
                        Salvo->Traje=Id;Salvo->Codigo=Catalogo[Id]->GetFName();
                        UGameplayStatics::SaveGameToSlot(Salvo,CRModa::Slot(),0);
                        UE_LOG(LogTemp,Display,TEXT("CR_IA save convertido para %s"),*Salvo->Codigo.ToString());
                    }
                }
                Selecionar(Id);
            }
        }
    }
    if(UCRPontos::Ativo(GetWorld())&&Carregou)
    {
        if(!Perfil6)
        {
            Perfil6=Cast<UCRPerfil6>(UGameplayStatics::LoadGameFromSlot(CRModa::Ensaio()?TEXT("CR_PerfilEnsaios6"):TEXT("CR_Perfil6"),0));
            if(!Perfil6){Perfil6=NewObject<UCRPerfil6>(this);FParse::Value(FCommandLine::Get(),TEXT("CRNivel="),Perfil6->Nivel);}
            if(!CRModa::Ensaio()){FApp::SetVolumeMultiplier(Perfil6->Volume);CR6::Nivel(GetWorld(),Perfil6->Nivel);}
        }
        bool Exibir=!CRModa::Ensaio()||FString(FCommandLine::Get()).Contains(TEXT("E6_F6"))||FString(FCommandLine::Get()).Contains(TEXT("E6_Integrado"));
        if(F==ECRFase::Saguao&&Modelo&&!Chamou6&&Exibir){Chamou6=true;Lobby6(0);}
        if(MenuAtual==6)
        {
            if(F!=ECRFase::Saguao){Fechar();return;}
            if(Previa)Previa->AddActorWorldRotation(FRotator(0,Dt*(Tela6==1||Tela6==2?26:4),0));
            if(Previa)Previa->Passageiro(GetWorld()->GetTimeSeconds()*2,0,false,false);
            if(PC->GetViewTarget()!=Camera&&Camera)PC->SetViewTarget(Camera);
            return;
        }
        if(!CRModa::Ensaio()&&PC->PlayerInput)PC->PlayerInput->SetMouseSensitivity(.07f*Perfil6->Sensibilidade);
    }
    if((MenuAtual==1&&F!=ECRFase::Saguao)||(MenuAtual==2&&F!=ECRFase::Saguao&&F!=ECRFase::Combate))Fechar();
    if(PC->WasInputKeyJustPressed(EKeys::G)&&F==ECRFase::Saguao)
    {
        if(MenuAtual==1)Fechar();else Menu(1);
    }
    if(PC->WasInputKeyJustPressed(EKeys::J)&&(F==ECRFase::Combate||F==ECRFase::Saguao))
    {
        if(MenuAtual==2)Fechar();else Menu(2);
    }
    if(!MenuAtual&&UCRPontos::Ativo(GetWorld()))
    {
        if(PC->WasInputKeyJustPressed(EKeys::F))Veiculo();
        if(ACRVeiculo::Atual(P))
        {
            if((Envio6-=Dt)<=0&&!FParse::Param(FCommandLine::Get(),TEXT("E6Teste")))
            {
                Envio6=.04f;
                Acelerar(float(PC->IsInputKeyDown(EKeys::W))-float(PC->IsInputKeyDown(EKeys::S)),
                    float(PC->IsInputKeyDown(EKeys::D))-float(PC->IsInputKeyDown(EKeys::A)),PC->IsInputKeyDown(EKeys::SpaceBar));
            }
            return;
        }
        bool Ctrl=PC->WasInputKeyJustPressed(EKeys::LeftControl)||PC->WasInputKeyJustPressed(EKeys::C);
        bool Z6=PC->WasInputKeyJustPressed(EKeys::Z),Rapido=PC->IsInputKeyDown(EKeys::LeftShift);
        if(Perfil6&&Perfil6->Trocar)Swap(Ctrl,Z6);
        if(Ctrl||Z6||Rapido!=Correndo6)
        {
            Correndo6=Rapido;
            Postura(Z6?!Deitado:Ctrl?!P->bIsCrouched:P->bIsCrouched,Z6?!Deitado:!Ctrl&&Deitado,Rapido);
        }
    }
    if(!MenuAtual)return;
    if(PC->WasInputKeyJustPressed(EKeys::Escape)){Fechar();return;}
    if(MenuAtual==1)
    {
        if(IsValid(Previa))Previa->AddActorWorldRotation(FRotator(0,Dt*24.,0));
        if(PC->WasInputKeyJustPressed(EKeys::Right))Ver((Destaque+1)%Catalogo.Num());
        if(PC->WasInputKeyJustPressed(EKeys::Left))Ver((Destaque+Catalogo.Num()-1)%Catalogo.Num());
        if(PC->WasInputKeyJustPressed(EKeys::Enter))Equipar();
    }
    else if(PC->WasInputKeyJustPressed(EKeys::One)||PC->WasInputKeyJustPressed(EKeys::Two))
    {
        PedirGesto(PC->WasInputKeyJustPressed(EKeys::One)?1:2);Fechar();
    }
}
void UCRTrajes::Ver(int Id)
{
    if(!Catalogo.IsValidIndex(Id)||!Catalogo[Id])return;
    Destaque=Id;
    if(IsValid(Previa))
    {
        Previa->SetActorRotation(FRotator(0,87,0));
        Previa->Vestir(Catalogo[Id],nullptr);
        if(IsValid(Camera))Previa->SetActorLocation(Camera->GetActorLocation()+FVector(436,52,-111+(178.-Catalogo[Id]->Altura)*.46));
    }
}
bool UCRTrajes::Equipar()
{
    if(MenuAtual!=1||CRModa::Fase(GetWorld())!=ECRFase::Saguao)return false;
    auto* Save=NewObject<UCRGuardaRoupaSave>();
    Save->Traje=Destaque;Save->Codigo=Catalogo[Destaque]->GetFName();Selecionar(Destaque);
    bool Ok=UGameplayStatics::SaveGameToSlot(Save,CRModa::Slot(),0);
    Fechar();
    if(!Ok)return false;
    auto* Lido=Cast<UCRGuardaRoupaSave>(UGameplayStatics::LoadGameFromSlot(CRModa::Slot(),0));
    return Lido&&Lido->Traje==Destaque&&Lido->Codigo==Catalogo[Destaque]->GetFName();
}
void UCRTrajes::Fechar()
{
    if(!MenuAtual)return;
    MenuAtual=0;
    if(auto* GV=GetWorld()->GetGameViewport();GV&&Janela.IsValid())GV->RemoveViewportWidgetContent(Janela.ToSharedRef());
    Janela.Reset();
    if(auto* PC=Cast<APlayerController>(CastChecked<APawn>(GetOwner())->GetController()))
    {
        if(IsValid(Camera)&&PC->GetViewTarget()==Camera)PC->SetViewTarget(Voltar.IsValid()?Voltar.Get():GetOwner());
        PC->SetInputMode(FInputModeGameOnly());
        PC->SetShowMouseCursor(Cursor);
    }
    if(IsValid(Camera))Camera->Destroy();
    if(IsValid(Previa))Previa->Destroy();
    Camera=nullptr;Previa=nullptr;
}
// O painel mantém a navegação, a ordem e o foco dos controles do menu.
class SCRPlacaRoupa : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SCRPlacaRoupa) {}
        SLATE_DEFAULT_SLOT(FArguments,Content)
    SLATE_END_ARGS()
    void Construct(const FArguments& Args){ChildSlot.Padding(24)[Args._Content.Widget];}
    virtual int32 OnPaint(const FPaintArgs& Args,const FGeometry& G,const FSlateRect& R,FSlateWindowElementList& O,int32 L,const FWidgetStyle& Style,bool Enabled)const override
    {
        const FVector2f D(G.GetLocalSize());
        TArray<FSlateGradientStop> Cor;
        Cor.Emplace(FVector2f(0,0),FLinearColor(.008f,.016f,.024f,.76f));
        Cor.Emplace(FVector2f(0,D.Y*.46f),FLinearColor(.012f,.022f,.035f,.48f));
        Cor.Emplace(FVector2f(0,D.Y),FLinearColor(.006f,.014f,.022f,.86f));
        FSlateDrawElement::MakeGradient(O,L,G.ToPaintGeometry(),Cor,Orient_Vertical);
        const FLinearColor Ouro=FLinearColor::FromSRGBColor(FColor(232,181,58));
        FSlateDrawElement::MakeLines(O,L+1,G.ToPaintGeometry(),TArray<FVector2f>{{0,36},{16,1},{D.X-2,1}},ESlateDrawEffect::None,Ouro,true,1.6f);
        FSlateDrawElement::MakeLines(O,L+1,G.ToPaintGeometry(),TArray<FVector2f>{{1,D.Y-1},{D.X-16,D.Y-1},{D.X,D.Y-36}},ESlateDrawEffect::None,Ouro,true,1.4f);
        return SCompoundWidget::OnPaint(Args,G,R,O,L+2,Style,Enabled);
    }
};

#include "CRLobby6.inl"
void UCRTrajes::Menu(int Modo)
{
    auto* P=CastChecked<ACharacter>(GetOwner());
    auto* PC=Cast<APlayerController>(P->GetController());
    auto* W=GetWorld();auto* GV=W->GetGameViewport();
    if(!PC||!PC->IsLocalController()||!GV||Catalogo.Num()<8)return;
    for(UCRSkinDefinition* D:Catalogo)if(!D)return;
    Fechar();MenuAtual=Modo;Cursor=PC->bShowMouseCursor;
    if(Modo==1)
    {
        Voltar=PC->GetViewTarget();
        FVector Centro=P->GetActorLocation()+FVector(0,0,1350);
        Camera=W->SpawnActor<ACameraActor>(Centro+FVector(-436,-52,111),FRotator(-2,0,0));
        Camera->GetCameraComponent()->SetConstraintAspectRatio(false);
        Camera->GetCameraComponent()->SetFieldOfView(59);
        Previa=W->SpawnActor<ACRModelo>(Centro,FRotator(0,87,0));
        auto* Luz=NewObject<UPointLightComponent>(Camera);
        Luz->SetupAttachment(Camera->GetRootComponent());
        if(UCRPontos::Ativo(W))
        {
            auto* Forma=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
            auto* Parede=LoadObject<UMaterialInterface>(nullptr,TEXT("/CalmonRoyale/Arte/Cores/MI_CR_Metal_202B34.MI_CR_Metal_202B34"));
            auto* BaseCor=LoadObject<UMaterialInterface>(nullptr,TEXT("/CalmonRoyale/Arte/Cores/MI_CR_Reboco_E5A43C.MI_CR_Reboco_E5A43C"));
            auto* Disco=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
            auto& PP=Camera->GetCameraComponent()->PostProcessSettings;
            PP.bOverride_AutoExposureBias=true;PP.AutoExposureBias=-3.02f;
            PP.bOverride_AutoExposureSpeedUp=true;PP.AutoExposureSpeedUp=26.f;
            PP.bOverride_AutoExposureSpeedDown=true;PP.AutoExposureSpeedDown=26.f;
            PP.bOverride_BloomIntensity=true;PP.BloomIntensity=.07f;
            auto* LuzBorda=NewObject<UPointLightComponent>(Camera);LuzBorda->SetupAttachment(Camera->GetRootComponent());
            LuzBorda->SetRelativeLocation(FVector(501,132,66));LuzBorda->SetIntensity(2200);
            LuzBorda->SetLightColor(FLinearColor(1.f,.66f,.34f));LuzBorda->SetAttenuationRadius(245);
            LuzBorda->SetCastShadows(false);LuzBorda->RegisterComponent();
            for(int I=0;I<4;I++)
            {
                auto* Suporte=NewObject<UStaticMeshComponent>(Camera);Suporte->SetupAttachment(Camera->GetRootComponent());
                Suporte->SetStaticMesh(I==1||I==3?Disco:Forma);Suporte->SetMaterial(0,I==1?BaseCor:Parede);
                Suporte->SetWorldScale3D(I==0?FVector(.1,12,7):I==1?FVector(1.75,1.75,.042):I==3?FVector(1.71,1.71,.047):FVector(10,12,.1));
                Suporte->SetRelativeLocation(I==0?FVector(642,0,0):I==1?FVector(440,52,-98.05):I==3?FVector(440,52,-98.):FVector(448,0,-107));
                Suporte->SetCollisionEnabled(ECollisionEnabled::NoCollision);Suporte->SetCastShadow(false);
                Suporte->SetRelativeRotation(FRotator(2,0,0));Suporte->RegisterComponent();
            }
        }
        Luz->SetRelativeLocation(FVector(205,-58,110));Luz->SetIntensity(UCRPontos::Ativo(W)?8700.f:4200.f);
        Luz->SetAttenuationRadius(540);Luz->SetCastShadows(false);Luz->RegisterComponent();
        Ver(Escolha);
        PC->SetViewTarget(Camera);
    }
    TWeakObjectPtr<UCRTrajes> Seguro(this);
    auto Fonte=[](int T){return FCoreStyle::GetDefaultFontStyle("Bold",T);};
    const FLinearColor Areia=FLinearColor::FromSRGBColor(FColor(232,181,58)),Tinta(.011f,.022f,.035f,.71f);
    TSharedRef<SVerticalBox> Lista=SNew(SVerticalBox);
    Lista->AddSlot().AutoHeight().Padding(0,0,0,5)[SNew(STextBlock).Text(FText::FromString(TEXT("  /    C A L M O N    R O Y A L E"))).Font(Fonte(11)).ColorAndOpacity(Areia)];
    Lista->AddSlot().AutoHeight().Padding(0,0,0,13)[SNew(STextBlock).Text(FText::FromString(Modo==1?TEXT("Guarda-Roupa"):TEXT("Gestos"))).Font(Fonte(24)).ColorAndOpacity(FLinearColor::White)];
    TSharedRef<SVerticalBox> Opcoes=SNew(SVerticalBox);
    const float AlturaMenu=FMath::Clamp(GV->Viewport->GetSizeXY().Y*.59f,220.f,575.f);
    Lista->AddSlot().AutoHeight()[SNew(SBox).MaxDesiredHeight(AlturaMenu)[SNew(SScrollBox)+SScrollBox::Slot()[Opcoes]]];
    for(int I=0;I<(Modo==1?Catalogo.Num():2);I++)
    {
        if(Modo==1 && (I==0||I==4||I==Novos))
        {
            FString Sec=I==Novos?TEXT("CLÁSSICOS"):I==0?TEXT("PERSONAGENS"):TEXT("SKINS DO BASE");
            Opcoes->AddSlot().AutoHeight().Padding(3,6,0,1)[SNew(STextBlock).Text(FText::FromString(Sec)).Font(Fonte(10)).ColorAndOpacity(Areia)];
        }
        FLinearColor Cor=Modo==1?CRModa::Cor(int(Catalogo[I]->Raridade)):Areia;
        FString Nome=Modo==1?Catalogo[I]->Nome.ToString():I==0?TEXT("1   Comemoração"):TEXT("2   Forró");
        Opcoes->AddSlot().AutoHeight().Padding(0,1)
        [
            SNew(SButton).IsFocusable(false).ContentPadding(FMargin(12,4))
            .ButtonColorAndOpacity_Lambda([Seguro,I](){return Seguro.IsValid()&&Seguro->MenuAtual==1&&Seguro->Destaque==I?FLinearColor(.34f,.226f,.046f,.77f):FLinearColor(.024f,.042f,.055f,.54f);})
            .OnClicked_Lambda([Seguro,I](){
                if(auto* T=Seguro.Get())
                {
                    if(T->MenuAtual==1)T->Ver(I);
                    else{T->PedirGesto(I+1);T->Fechar();}
                }
                return FReply::Handled();
            })
            [SNew(STextBlock).Text(FText::FromString(Nome)).ColorAndOpacity(Cor).Font(Fonte(13))]
        ];
    }
    if(Modo==1)
    {
        Lista->AddSlot().AutoHeight().Padding(0,12,0,12)
        [SNew(STextBlock).Font(Fonte(11)).Text_Lambda([Seguro](){
            auto* T=Seguro.Get();if(!T)return FText::GetEmpty();
            auto* D=T->Catalogo[T->Destaque].Get();
            return FText::FromString(CRModa::Raro(int(D->Raridade))+TEXT("   /   ")+D->Pecas.FindRef(TEXT("Colete")));
        }).ColorAndOpacity_Lambda([Seguro](){auto* T=Seguro.Get();return T?CRModa::Cor(int(T->Catalogo[T->Destaque]->Raridade)):FLinearColor::White;})];
        Lista->AddSlot().AutoHeight()
        [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Areia).Padding(1.5f)
         [SNew(SButton).IsFocusable(false).ButtonColorAndOpacity(FLinearColor(.16f,.112f,.04f)).ContentPadding(FMargin(15,9)).HAlign(HAlign_Center)
         .OnClicked_Lambda([Seguro](){if(auto* T=Seguro.Get())T->Equipar();return FReply::Handled();})
         [SNew(STextBlock).Text(FText::FromString(TEXT("Equipar    [Enter]"))).ColorAndOpacity(Areia).Font(Fonte(14))]]];
    }
    Lista->AddSlot().AutoHeight().Padding(0,6,0,0)[SNew(SButton).IsFocusable(false).HAlign(HAlign_Center).ButtonColorAndOpacity(Tinta).ContentPadding(7)
        .OnClicked_Lambda([Seguro](){if(auto* T=Seguro.Get())T->Fechar();return FReply::Handled();})
        [SNew(STextBlock).Text(FText::FromString(Modo==1?TEXT("Voltar   [G]"):TEXT("Voltar   [J]"))).ColorAndOpacity(FLinearColor::White).Font(Fonte(12))]];
    Janela=SNew(SOverlay)
        +SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(FMath::Max(48.f,GV->Viewport->GetSizeXY().X*.032f),0)
        [SNew(SBox).WidthOverride(355)[SNew(SCRPlacaRoupa)[Lista]]];
    GV->AddViewportWidgetContent(Janela.ToSharedRef(),100);
    FInputModeGameAndUI M;M.SetHideCursorDuringCapture(false);M.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    PC->SetInputMode(M);PC->SetShowMouseCursor(true);
}

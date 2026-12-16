#include "CRTrajes.h"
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
    if(!S||!S->Corpo||!S->Conjunto)return;
    if(Ativo==S&&Guia==Base)return;
    Encerrar();
    Ativo=S;Guia=Base;Corpo->SetSkeletalMesh(S->Corpo);Roupa->SetSkeletalMesh(S->Conjunto);
    Corpo->SetLeaderPoseComponent(Base,true);
    Roupa->SetLeaderPoseComponent(Base?Base:Corpo.Get(),true);
    Roupa->SetCastShadow(false);Corpo->SetDisablePostProcessBlueprint(true);
    for(int I=0;I<S->Materiais.Num();I++)
    {
        if(!S->Materiais[I])continue;
        auto* M=UMaterialInstanceDynamic::Create(S->Materiais[I],this);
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
    Acao=0;SetActorTickEnabled(false);
    Pose->SetVisibility(false);Pose->SetComponentTickEnabled(false);
    Corpo->SetVisibility(true);Roupa->SetLeaderPoseComponent(Guia?Guia.Get():Corpo.Get(),true);
}
void ACRModelo::Gesto(int Id)
{
    if(!Ativo||Id<1||Id>2)return;
    Tempo=0;Acao=Id;Pose->SetSkinnedAssetAndUpdate(Ativo->Corpo);
    Pose->SetComponentTickEnabled(true);Pose->SetVisibility(true);Corpo->SetVisibility(false);
    Roupa->SetLeaderPoseComponent(Pose,true);SetActorTickEnabled(true);
}
void ACRModelo::Tick(float Dt)
{
    Super::Tick(Dt);
    if(!Acao)return;
    Tempo+=Dt;
    if(Tempo>3.2f || (Guia&&Guia->GetOwner()->GetVelocity().SizeSquared()>6400) || CRModa::Fase(GetWorld())==ECRFase::Aviao){Encerrar();return;}
    const float A=FMath::Sin(Tempo*7.854f),B=FMath::Cos(Tempo*7.854f);
    const float K=FMath::Clamp(FMath::Min(Tempo,3.2f-Tempo)*5.f,0.f,1.f);
    const bool Festa=Acao==1;
    const auto& Ref=Ativo->Corpo->GetRefSkeleton();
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
    DOREPLIFETIME(UCRTrajes,Escolha);
}
void UCRTrajes::BeginPlay()
{
    Super::BeginPlay();
    for(int I=0;I<8;I++)Catalogo.Add(CRModa::Dados(I));
    if(auto* P=Cast<ACharacter>(GetOwner());P&&P->HasAuthority() && !P->IsPlayerControlled())Escolha=FMath::RandRange(0,7);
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
    if(P&&IsValid(Modelo)&&Catalogo.IsValidIndex(Escolha))Modelo->Vestir(Catalogo[Escolha],P->GetMesh());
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
void UCRTrajes::TickComponent(float Dt,ELevelTick Tipo,FActorComponentTickFunction* Tick)
{
    Super::TickComponent(Dt,Tipo,Tick);
    auto* P=Cast<ACharacter>(GetOwner());if(!P)return;
    if(!IsValid(Modelo))Instalar();
    auto* PC=Cast<APlayerController>(P->GetController());
    if(!PC || !PC->IsLocalController())
    {
        if(MenuAtual)Fechar();
        SetComponentTickInterval(.45f);return;
    }
    if(PrimaryComponentTick.TickInterval>0.f)SetComponentTickInterval(0.f);
    auto F=CRModa::Fase(GetWorld());
    if(!Carregou && F==ECRFase::Saguao)
    {
        Carregou=true;
        if(auto* Salvo=Cast<UCRGuardaRoupaSave>(UGameplayStatics::LoadGameFromSlot(CRModa::Slot(),0)))
            if(Salvo->Traje<8)Selecionar(Salvo->Traje);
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
    if(!MenuAtual)return;
    if(PC->WasInputKeyJustPressed(EKeys::Escape)){Fechar();return;}
    if(MenuAtual==1)
    {
        if(IsValid(Previa))Previa->AddActorWorldRotation(FRotator(0,Dt*24.,0));
        if(PC->WasInputKeyJustPressed(EKeys::Right))Ver((Destaque+1)%8);
        if(PC->WasInputKeyJustPressed(EKeys::Left))Ver((Destaque+7)%8);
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
    }
}
bool UCRTrajes::Equipar()
{
    if(MenuAtual!=1||CRModa::Fase(GetWorld())!=ECRFase::Saguao)return false;
    auto* Save=NewObject<UCRGuardaRoupaSave>();
    Save->Traje=Destaque;Selecionar(Destaque);
    bool Ok=UGameplayStatics::SaveGameToSlot(Save,CRModa::Slot(),0);
    Fechar();
    if(!Ok)return false;
    auto* Lido=Cast<UCRGuardaRoupaSave>(UGameplayStatics::LoadGameFromSlot(CRModa::Slot(),0));
    return Lido&&Lido->Traje==Destaque;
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
void UCRTrajes::Menu(int Modo)
{
    auto* P=CastChecked<ACharacter>(GetOwner());
    auto* PC=Cast<APlayerController>(P->GetController());
    auto* W=GetWorld();auto* GV=W->GetGameViewport();
    if(!PC||!PC->IsLocalController()||!GV||Catalogo.Num()!=8)return;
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
        Luz->SetRelativeLocation(FVector(205,-58,110));Luz->SetIntensity(4200.f);
        Luz->SetAttenuationRadius(540);Luz->SetCastShadows(false);Luz->RegisterComponent();
        Ver(Escolha);
        PC->SetViewTarget(Camera);
    }
    TWeakObjectPtr<UCRTrajes> Seguro(this);
    auto Fonte=[](int T){return FCoreStyle::GetDefaultFontStyle("Bold",T);};
    const FLinearColor Areia(.99f,.72f,.25f),Tinta(.011f,.028f,.043f,.97f);
    TSharedRef<SVerticalBox> Lista=SNew(SVerticalBox);
    Lista->AddSlot().AutoHeight().Padding(0,0,0,5)[SNew(STextBlock).Text(FText::FromString(TEXT("CALMON   /   ROYALE"))).Font(Fonte(11)).ColorAndOpacity(Areia)];
    Lista->AddSlot().AutoHeight().Padding(0,0,0,13)[SNew(STextBlock).Text(FText::FromString(Modo==1?TEXT("Guarda-Roupa"):TEXT("Gestos"))).Font(Fonte(24)).ColorAndOpacity(FLinearColor::White)];
    for(int I=0;I<(Modo==1?8:2);I++)
    {
        FLinearColor Cor=Modo==1?CRModa::Cor(int(Catalogo[I]->Raridade)):Areia;
        FString Nome=Modo==1?Catalogo[I]->Nome.ToString():I==0?TEXT("1   Comemoração"):TEXT("2   Forró");
        Lista->AddSlot().AutoHeight().Padding(0,2)
        [
            SNew(SButton).IsFocusable(false).ContentPadding(FMargin(12,7))
            .ButtonColorAndOpacity_Lambda([Seguro,I](){return Seguro.IsValid()&&Seguro->MenuAtual==1&&Seguro->Destaque==I?FLinearColor(.12f,.27f,.29f):FLinearColor(.028f,.058f,.08f);})
            .OnClicked_Lambda([Seguro,I](){
                if(auto* T=Seguro.Get())
                {
                    if(T->MenuAtual==1)T->Ver(I);
                    else{T->PedirGesto(I+1);T->Fechar();}
                }
                return FReply::Handled();
            })
            [SNew(STextBlock).Text(FText::FromString(Nome)).ColorAndOpacity(Cor).Font(Fonte(14))]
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
        [SNew(SButton).IsFocusable(false).ButtonColorAndOpacity(FLinearColor(.15f,.43f,.4f)).ContentPadding(FMargin(15,9)).HAlign(HAlign_Center)
         .OnClicked_Lambda([Seguro](){if(auto* T=Seguro.Get())T->Equipar();return FReply::Handled();})
         [SNew(STextBlock).Text(FText::FromString(TEXT("Equipar    [Enter]"))).ColorAndOpacity(Areia).Font(Fonte(14))]];
    }
    Lista->AddSlot().AutoHeight().Padding(0,6,0,0)[SNew(SButton).IsFocusable(false).HAlign(HAlign_Center).ButtonColorAndOpacity(Tinta).ContentPadding(7)
        .OnClicked_Lambda([Seguro](){if(auto* T=Seguro.Get())T->Fechar();return FReply::Handled();})
        [SNew(STextBlock).Text(FText::FromString(Modo==1?TEXT("Voltar   [G]"):TEXT("Voltar   [J]"))).ColorAndOpacity(FLinearColor::White).Font(Fonte(12))]];
    Janela=SNew(SOverlay)
        +SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(48,0)
        [SNew(SBox).WidthOverride(355)[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Tinta).Padding(24)[Lista]]];
    GV->AddViewportWidgetContent(Janela.ToSharedRef(),100);
    FInputModeGameAndUI M;M.SetHideCursorDuringCapture(false);M.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    PC->SetInputMode(M);PC->SetShowMouseCursor(true);
}

#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Input/SSlider.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerInput.h"
#include "Misc/App.h"
namespace CR6
{
void Nivel(UWorld* W,int Nivel);
static FString SlotPerfil(){return CRModa::Ensaio()?TEXT("CR_PerfilEnsaios6"):TEXT("CR_Perfil6");}
void Resultado(APlayerController* PC,int Lugar)
{
    if(!PC||!PC->IsLocalController()||Lugar<1||Lugar>30)return;
    auto* D=Cast<UCRPerfil6>(UGameplayStatics::LoadGameFromSlot(SlotPerfil(),0));
    if(!D)return;
    D->Partidas++;D->Vitorias+=Lugar==1;D->Melhor=D->Melhor?FMath::Min(Lugar,D->Melhor):Lugar;
    UGameplayStatics::SaveGameToSlot(D,SlotPerfil(),0);
}
bool NomeOk(FString Nome)
{
    Nome.TrimStartAndEndInline();if(Nome.Len()<3||Nome.Len()>16)return false;
    FString Filtro;
    for(TCHAR C:Nome)
    {
        if(!FChar::IsAlnum(C)&&C!=' '&&C!='_'&&C!='-')return false;
        if(FChar::IsAlnum(C))Filtro.AppendChar(FChar::ToLower(C));
    }
    if(Filtro.Len()<3)return false;
    for(const TCHAR* X:{TEXT("porra"),TEXT("merda"),TEXT("caralho"),TEXT("puta"),TEXT("foda"),TEXT("fodase"),TEXT("buceta"),TEXT("viado"),TEXT("cacete")})if(Filtro.Contains(X))return false;
    return true;
}
}
void UCRTrajes::Salvar6()
{
    if(Perfil6)UGameplayStatics::SaveGameToSlot(Perfil6,CR6::SlotPerfil(),0);
}
void UCRTrajes::Confirmar6_Implementation(const FString& Nome)
{
    auto* P=CastChecked<APawn>(GetOwner());
    if(CRModa::Fase(GetWorld())!=ECRFase::Saguao||!CR6::NomeOk(Nome))return;
    if(auto* GM=GetWorld()->GetAuthGameMode())GM->ChangeName(P->GetController(),Nome,false);
    Pronto6=true;P->ForceNetUpdate();
}
void UCRTrajes::Jogar6()
{
    if(!Perfil6||!CR6::NomeOk(Perfil6->Nome))return;
    auto* Save=NewObject<UCRGuardaRoupaSave>();Save->Traje=Destaque;Save->Codigo=Catalogo[Destaque]->GetFName();
    UGameplayStatics::SaveGameToSlot(Save,CRModa::Slot(),0);
    Selecionar(Destaque);Salvar6();Confirmar6(Perfil6->Nome);Fechar();
    UE_LOG(LogTemp,Display,TEXT("E6 Solo pronto, escolha=%d"),Destaque);
}
void UCRTrajes::Lobby6(int Tela)
{
    auto* PC=Cast<APlayerController>(CastChecked<APawn>(GetOwner())->GetController());
    auto* W=GetWorld();auto* GV=W->GetGameViewport();
    if(!PC||!PC->IsLocalController()||!GV||!Perfil6||!Modelo||!Catalogo.Num())return;
    if(MenuAtual!=6)
    {
        Fechar();Voltar=PC->GetViewTarget();Cursor=PC->bShowMouseCursor;MenuAtual=6;Destaque=Escolha;
        FVector Palco(-33000,-4510,3);
        FHitResult Piso6;
        if(W->LineTraceSingleByObjectType(Piso6,Palco+FVector(0,0,76),Palco-FVector(0,0,80),FCollisionObjectQueryParams(ECC_WorldStatic)))Palco.Z=Piso6.ImpactPoint.Z;
        // A calçada decorativa da praça fica acima do plano físico.
        Palco.Z=FMath::Max(Palco.Z,16.);
        Camera=W->SpawnActor<ACameraActor>(Palco+FVector(390,0,105),FRotator(-2,180,0));
        Camera->GetCameraComponent()->bConstrainAspectRatio=false;
        Camera->GetCameraComponent()->SetFieldOfView(57);
        Previa=W->SpawnActor<ACRModelo>(Palco,FRotator(0,-102,0));
        auto* Luz=NewObject<UPointLightComponent>(Camera);Luz->SetupAttachment(Camera->GetRootComponent());
        Luz->SetRelativeLocation({487,120,88});Luz->SetIntensity(3600);Luz->SetAttenuationRadius(280);Luz->SetCastShadows(false);
        Luz->SetLightColor(FLinearColor(1,.65,.32));Luz->RegisterComponent();
        auto* Frente6=NewObject<UPointLightComponent>(Camera);Frente6->SetupAttachment(Camera->GetRootComponent());
        Frente6->SetRelativeLocation({219,-94,63});Frente6->SetIntensity(10500);Frente6->SetAttenuationRadius(390);
        Frente6->SetCastShadows(false);Frente6->SetLightColor(FLinearColor(1,.89,.76));Frente6->RegisterComponent();
        PC->SetViewTarget(Camera);
    }
    if(Janela.IsValid())GV->RemoveViewportWidgetContent(Janela.ToSharedRef());
    if(!Catalogo.IsValidIndex(Destaque))Destaque=0;
    Previa->Vestir(Catalogo[Destaque],nullptr);Tela6=Tela;
    const FLinearColor Ouro=FLinearColor::FromSRGBColor(FColor(246,190,69)),Branco(.98,.97,.91),Noite(.009,.021,.037,.94),Cinza(.61,.72,.8);
    auto Texto=[](FString S,int Tam,FLinearColor Cor)
    {
        return SNew(STextBlock).Text(FText::FromString(S)).Font(FCoreStyle::GetDefaultFontStyle("Bold",Tam)).ColorAndOpacity(Cor);
    };
    TWeakObjectPtr<UCRTrajes> Ref(this);
    auto Botao=[=](FString T,int Acao6,bool Aceso=false)
    {
        return SNew(SButton).ContentPadding(FMargin(18,12)).ButtonColorAndOpacity(Aceso?FLinearColor(.72,.48,.12):Noite)
        .OnClicked_Lambda([Ref,Acao6](){
            auto* U=Ref.Get();if(!U)return FReply::Handled();
            auto* Dados=U->Perfil6.Get();
            if(Acao6==10)U->Jogar6();
            else if(Acao6==11)
            {
                FString N=U->Campo6->GetText().ToString().TrimStartAndEnd();
                U->Invalido6=!CR6::NomeOk(N);
                if(!U->Invalido6){Dados->Nome=N;U->Salvar6();}
                U->Lobby6(U->Invalido6?3:0);
            }
            else if(Acao6>=30){U->Destaque=Acao6-30;U->Lobby6(U->Tela6);}
            else if(Acao6>=20)
            {
                Dados->Nivel=Acao6-20;CR6::Nivel(U->GetWorld(),Dados->Nivel);U->Salvar6();U->Lobby6(4);
            }
            else if(Acao6==12){Dados->Trocar=!Dados->Trocar;U->Salvar6();U->Lobby6(4);}
            else U->Lobby6(Acao6);
            return FReply::Handled();
        })[Texto(T,Aceso?18:16,Aceso?Ouro:Branco)];
    };
    auto Esq=SNew(SVerticalBox);auto Dir=SNew(SVerticalBox);
    Esq->AddSlot().AutoHeight()[Texto(TEXT("M I G U E L   C A L M O N    /    B A"),11,Ouro)];
    Esq->AddSlot().AutoHeight().Padding(0,6,0,0)[Texto(TEXT("CALMON"),42,Branco)];
    Esq->AddSlot().AutoHeight().Padding(0,-8,0,29)[Texto(TEXT("ROYALE"),42,Ouro)];
    Esq->AddSlot().AutoHeight().Padding(0,0,0,20)[Texto(Perfil6->Nome,23,Branco)];
    const TCHAR* Telas[]={TEXT("Partida"),TEXT("Personagens"),TEXT("Guarda-Roupa"),TEXT("Editar nome"),TEXT("Configurações"),TEXT("Perfil")};
    for(int I=0;I<6;I++)Esq->AddSlot().AutoHeight().Padding(0,3)[Botao(Telas[I],I,Tela==I)];
    Dir->AddSlot().AutoHeight().Padding(0,0,0,21)[Texto(Telas[Tela],24,Ouro)];
    if(Tela==0)
    {
        Dir->AddSlot().AutoHeight()[Texto(TEXT("SOLO     /     30 PARTICIPANTES"),15,Branco)];
        Dir->AddSlot().AutoHeight().Padding(0,16)[Texto(TEXT("Cidade e zona rural\n2 × 2 km   •   7 marcos históricos"),15,Cinza)];
        Dir->AddSlot().AutoHeight().Padding(0,16)[Texto(Catalogo[Destaque]->Nome.ToString(),16,Branco)];
    }
    if(Tela==1||Tela==2)
    {
        const TCHAR* Frases[]={TEXT("Conhece cada rua do centro."),TEXT("Pequeno no tamanho, rápido nas decisões."),TEXT("Elegância no meio da disputa."),TEXT("Veste as cores das serras."),TEXT("Do sertão para as ruas de Calmon."),TEXT("Vigia as trilhas do Cruzeiro.")};
        for(int I=Tela==1?0:Novos;I<(Tela==1?Novos:Catalogo.Num());I++)Dir->AddSlot().AutoHeight().Padding(0,2)[Botao(Catalogo[I]->Nome.ToString(),30+I,I==Destaque)];
        if(Destaque<6)Dir->AddSlot().AutoHeight().Padding(0,15)[Texto(Frases[Destaque],12,Cinza)];
    }
    if(Tela==3)
    {
        Dir->AddSlot().AutoHeight()[Texto(TEXT("Use de 3 a 16 caracteres"),14,Branco)];
        Dir->AddSlot().AutoHeight().Padding(0,18)[SAssignNew(Campo6,SEditableTextBox).Text(FText::FromString(Perfil6->Nome)).Font(FCoreStyle::GetDefaultFontStyle("Bold",19))];
        if(Invalido6)Dir->AddSlot().AutoHeight()[Texto(TEXT("Escolha outro nome"),14,Ouro)];
        Dir->AddSlot().AutoHeight().Padding(0,12)[Botao(TEXT("Salvar nome"),11,true)];
    }
    if(Tela==4)
    {
        int N=0;for(const TCHAR* Nivel:{TEXT("Baixo"),TEXT("Médio"),TEXT("Alto"),TEXT("Épico")})
        {
            Dir->AddSlot().AutoHeight().Padding(0,2)[Botao(Nivel,N+20,N==Perfil6->Nivel)];++N;
        }
        for(int J=0;J<2;J++)
        {
            Dir->AddSlot().AutoHeight().Padding(0,14,0,6)[Texto(J?TEXT("Volume do jogo"):TEXT("Sensibilidade do mouse"),14,Branco)];
            Dir->AddSlot().AutoHeight()[SNew(SSlider).Value(J?Perfil6->Volume:(Perfil6->Sensibilidade-.3f)/1.7f)
                .SliderHandleColor(Ouro).OnValueChanged_Lambda([Ref,J](float X){
                    if(auto* U=Ref.Get())
                    {
                        if(J){U->Perfil6->Volume=X;FApp::SetVolumeMultiplier(X);}
                        else U->Perfil6->Sensibilidade=.3f+1.7f*X;
                    }
                }).OnMouseCaptureEnd_Lambda([Ref](){if(auto* U=Ref.Get())U->Salvar6();})];
        }
        Dir->AddSlot().AutoHeight().Padding(0,18,0,7)[Botao(Perfil6->Trocar?TEXT("Agachar Z   /   Deitar C"):TEXT("Agachar C   /   Deitar Z"),12)];
        Dir->AddSlot().AutoHeight()[Texto(TEXT("WASD  Mover     Shift  Correr\nF  Veículo     M  Mapa     J  Gestos"),13,Cinza)];
    }
    if(Tela==5)Dir->AddSlot().AutoHeight()[Texto(FString::Printf(TEXT("Partidas    %d\n\nVitórias    %d\n\nEliminações    %d\n\nMelhor posição    %d"),Perfil6->Partidas,Perfil6->Vitorias,Perfil6->Eliminacoes,Perfil6->Melhor),17,Branco)];
    Dir->AddSlot().AutoHeight().Padding(0,27,0,0)[Botao(TEXT("JOGAR      /      SOLO   ›"),10,true)];
    auto Card=[&](TSharedRef<SVerticalBox> Box,float Tam){return SNew(SBox).WidthOverride(Tam)[SNew(SBorder).Padding(0).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(.006,.016,.031,.66))[SNew(SCRPlacaRoupa)[Box]]];};
    Janela=SNew(SScaleBox).Stretch(EStretch::ScaleToFit)[SNew(SBox).WidthOverride(1500).HeightOverride(840)
        [SNew(SOverlay)
        +SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(49,0)[Card(Esq,335)]
        +SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Center).Padding(49,0)[Card(Dir,369)]]];
    GV->AddViewportWidgetContent(Janela.ToSharedRef(),4200);
    PC->SetShowMouseCursor(true);PC->SetInputMode(FInputModeUIOnly());
}

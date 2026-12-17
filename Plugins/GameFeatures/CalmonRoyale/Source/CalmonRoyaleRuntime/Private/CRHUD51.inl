// Calmon Royale. Componentes vetoriais desenhados em coordenadas locais, sem atlas externo.
#include "Inventory/LyraInventoryItemDefinition.h"
#include "Equipment/LyraQuickBarComponent.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Messages/LyraVerbMessage.h"
#include "UObject/UObjectIterator.h"

namespace CRBolsa
{
    ULyraQuickBarComponent* Barra(AActor*);
    int32 Valor(ULyraInventoryItemInstance*,bool,int32);
}
namespace CRInterface
{
enum class EMarca : uint8 { Serra,Chave,Kit,Mao,Mais,Capacete,Colete,Mochila,Pistola,Fuzil,Escopeta,Precisao,Zona,Outro };
using V=FVector2D;
using C=FLinearColor;
struct FArte
{
    const FGeometry& G;
    FSlateWindowElementList& Out;
    int32& L;
    double S;
    const FSlateBrush* Branco;
    FSlateResourceHandle Handle;
    TSharedRef<FSlateFontMeasure> Medida;
    TArray<FSlateVertex> Vert;
    TArray<SlateIndex> Ind;
    C Ouro=C::FromSRGBColor(FColor(232,181,58)), Neve=C(.99,.976,.91), Cinza=C(.78,.77,.70,.65);
    FArte(const FGeometry& Ge,FSlateWindowElementList& O,int32& Layer)
     :G(Ge),Out(O),L(Layer),S(FMath::Min(double(Ge.GetLocalSize().X)/1672.,double(Ge.GetLocalSize().Y)/941.)),
      Branco(FCoreStyle::Get().GetBrush("WhiteBrush")),Handle(FSlateApplication::Get().GetRenderer()->GetResourceHandle(*Branco)),
      Medida(FSlateApplication::Get().GetRenderer()->GetFontMeasureService())
    {
        Vert.Reserve(320);Ind.Reserve(480);
    }
    void Ponto(V P,C Cor)
    {
        Vert.Add(FSlateVertex::Make(G.GetAccumulatedRenderTransform(),FVector2f(P*S),FVector2f(.5f,.5f),Cor.ToFColor(true)));
    }
    void Q(V A,V B,V D,V E,C Cima,C Baixo)
    {
        int J=Vert.Num();Ponto(A,Cima);Ponto(B,Cima);Ponto(D,Baixo);Ponto(E,Baixo);
        for(int I:{0,1,2,0,2,3})Ind.Add(SlateIndex(J+I));
    }
    void Plano(double X,double Y,double W,double H,double Ch,C Cor)
    {
        Q({X+Ch,Y},{X+W,Y},{X+W-Ch,Y+H},{X,Y+H},Cor,Cor);
    }
    void Sombra(double X,double Y,double W,double H,double Ch,float Op=.6f)
    {
        const C A(.006,.009,.013,Op*.42),B(.007,.01,.014,Op),D(.008,.01,.013,Op*.76);
        Q({X+Ch,Y},{X+W,Y},{X+W-Ch*.62,Y+H*.62},{X+Ch*.38,Y+H*.62},A,B);
        Q({X+Ch*.38,Y+H*.62},{X+W-Ch*.62,Y+H*.62},{X+W-Ch,Y+H},{X,Y+H},B,D);
    }
    void Suave(double X,double Y,double W,double H,float Op)
    {
        // Radial suave e transparente no perímetro.
        int J=Vert.Num();Ponto({X,Y},C(.004,.007,.009,Op));
        for(int I=0;I<=24;I++)
        {
            double T=I*PI/12.;
            Ponto({X+W*FMath::Cos(T),Y+H*FMath::Sin(T)},C(.004,.007,.009,0));
            if(I){Ind.Add(J);Ind.Add(J+I);Ind.Add(J+I+1);}
        }
    }
    void Enviar()
    {
        if(Ind.Num())FSlateDrawElement::MakeCustomVerts(Out,L++,Handle,Vert,Ind,nullptr,0,0);
        Vert.Reset();Ind.Reset();
    }
    void Traco(std::initializer_list<V> Ps,C Cor,float Esp=1.4f)
    {
        TArray<FVector2f> T;T.Reserve(int32(Ps.size()));
        for(auto P:Ps)T.Add(FVector2f(P*S));
        FSlateDrawElement::MakeLines(Out,L,G.ToPaintGeometry(),T,ESlateDrawEffect::None,Cor,true,float(Esp*S));
    }
    void Letra(const FString& T,double X,double Y,int Pt,C Cor,double Ancora=0,int Esp=0,double Max=0)
    {
        FSlateFontInfo Fonte=FCoreStyle::GetDefaultFontStyle("Bold",FMath::Max(7,FMath::RoundToInt(Pt*S)));
        Fonte.LetterSpacing=Esp;
        V D=Medida->Measure(T,Fonte);
        if(Max>0&&D.X>Max*S)
        {
            Fonte.Size=FMath::Max(7,FMath::FloorToInt(Fonte.Size*Max*S/D.X));
            D=Medida->Measure(T,Fonte);
        }
        V A=V(X,Y)*S-V(D.X*Ancora,D.Y*.5);
        auto Texto=[&](V P,C Tinta,int Capa)
        {
            FSlateDrawElement::MakeText(Out,Capa,G.ToPaintGeometry(FVector2f(D+V(3,2)),FSlateLayoutTransform(FVector2f(P))),T,Fonte,ESlateDrawEffect::None,Tinta);
        };
        Texto(A+V(.6,1.25)*S,C(0,0,0,.76),L);Texto(A,Cor,L+1);
    }
    void Icone(EMarca Tipo,double X,double Y,double W,double H,C Cor)
    {
        auto p=[&](double x,double y){return V(X+W*x/24.,Y+H*y/24.);};
        auto b=[&](double x,double y,double w,double h,double ch=0.)
        {Plano(X+W*x/24.,Y+H*y/24.,W*w/24.,H*h/24.,ch*W/24.,Cor);};
        auto t=[&](std::initializer_list<V> P,float esp=1.6f)
        {
            TArray<FVector2f> A;for(V I:P)A.Add(FVector2f(p(I.X,I.Y)*S));
            FSlateDrawElement::MakeLines(Out,L+1,G.ToPaintGeometry(),A,ESlateDrawEffect::None,Cor,true,float(esp*S));
        };
        auto q=[&](V A,V B,V D,V E){Q(p(A.X,A.Y),p(B.X,B.Y),p(D.X,D.Y),p(E.X,E.Y),Cor,Cor);};
        switch(Tipo)
        {
        case EMarca::Serra:
            q({0,21},{6,10},{11,21},{0,21});q({12,21},{7,9},{12,1},{17,9});q({13,21},{18,10},{24,21},{13,21});
            Q(p(10.5,10),p(12,7),p(13.5,10),p(12,13),C(.09,.054,.01),C(.09,.054,.01));break;
        case EMarca::Chave:
            t({{12,12},{11,7},{15,3},{20,4},{22,8},{18,13},{13,13},{6,21},{3,21},{3,17},{12,9}},2.3);
            t({{6,15},{9,18}},2.3);break;
        case EMarca::Kit:
            t({{8,7},{8,4},{9,3},{15,3},{16,4},{16,7}},2);
            b(1,7,22,5);b(1,12,6,6);b(17,12,6,6);b(1,18,22,4);
            Plano(X+W*7/24,Y+H*10/24,W*10/24,H*9/24,0,C(.015,.024,.023,.88));
            b(10.7,10,2.6,9);b(7.6,13,8.8,2.7);break;
        case EMarca::Mao:
            q({6,10},{21,10},{18,21},{10,22});b(7,4,2.5,10);b(11,1,2.5,13);b(15,3,2.4,11);
            q({19,7},{21.5,7},{20,15},{18,14});q({1,11},{3,10},{11,16},{9,20});break;
        case EMarca::Mais:b(9,1,6,22);b(1,9,22,6);break;
        case EMarca::Capacete:
            q({2,14},{5,7},{18,7},{21,15});q({5,7},{10,4},{15,4},{18,7});
            q({2,14},{20,14},{23,17},{1,16});t({{7,17},{14,21},{20,21},{20,17}},1.7);break;
        case EMarca::Colete:
            q({5,2},{9,2},{10,9},{4,11});q({15,2},{19,2},{20,11},{14,9});
            q({4,9},{20,9},{22,21},{2,21});b(4,20,16,2);
            b(8,7,8,3);break;
        case EMarca::Mochila:
            t({{9,5},{9,2},{15,2},{15,5}},1.7);
            t({{4,21},{4,10},{6,6},{9,5},{15,5},{18,6},{20,10},{20,21},{18,22},{6,22},{4,21}},2.1);
            t({{4,13},{2,14},{2,20},{4,20}},1.5);t({{20,13},{22,14},{22,20},{20,20}},1.5);
            t({{7,20},{7,14},{17,14},{17,20},{7,20}},1.4);t({{8,10},{16,10}},2);t({{9,16},{15,16}},1.3);break;
        // Pictogramas abstratos dos itens do inventário.
        case EMarca::Pistola:b(5,5,15,6,1);b(5,10,5,11,1.6);t({{10,15},{13,15},{14,10}},1.2);break;
        case EMarca::Escopeta:b(1,11,7,7,1.5);b(6,9,10,5);b(12,7,12,2.7);b(14,10,6,2.3);break;
        case EMarca::Fuzil:case EMarca::Precisao:
            q({0,17},{1,9},{8,8},{7,13});b(7,7,9,6);b(15,8,9,2.1);b(7,12,3,7,1);
            q({11,12},{13,12},{15,19},{12,20});
            if(Tipo==EMarca::Precisao){b(8,3,7,2.2);b(10,5,2,3);}else b(8,5,3,2);break;
        case EMarca::Zona:t({{12,2},{22,12},{12,22},{2,12},{12,2}},2);break;
        default:t({{6,5},{18,19}},2);t({{18,5},{6,19}},2);break;
        }
    }
};
static EMarca Item(ULyraInventoryItemInstance* I)
{
    if(!I)return EMarca::Outro;
    FString Nome=GetNameSafe(I->GetItemDef().GetGCPtr().Get());
    if(Nome.Contains(TEXT("Pistol")))return EMarca::Pistola;
    if(Nome.Contains(TEXT("Shotgun"))||Nome.Contains(TEXT("Escopeta")))return EMarca::Escopeta;
    if(Nome.Contains(TEXT("Rifle")))return EMarca::Fuzil;
    return EMarca::Outro;
}
static APlayerState* Jogador(UObject* O)
{
    if(auto* P=Cast<APawn>(O))return P->GetPlayerState();
    if(auto* Control=Cast<AController>(O))return Control->PlayerState;
    return Cast<APlayerState>(O);
}
}
struct FCRVisor51
{
    using Ico=CRInterface::EMarca;
    struct FAviso { FString De,Para;Ico Tipo;double Hora; };
    struct FPosicao { Ico Tipo=Ico::Outro;FString Nome,Carga; };
    TArray<FAviso> Avisos;
    FPosicao Itens[3];
    FGameplayMessageListenerHandle Escuta;
    TWeakObjectPtr<UWorld> Mundo;
    int32 Vida=0,Total=0,Kits=0,Ativo=-1;
    bool Colete=false,TemBolsa=false;
    double Inspecao=0;
    int Tentativas=0;
    TWeakObjectPtr<UUserWidget> Mira;
    ESlateVisibility VisOriginal=ESlateVisibility::HitTestInvisible;
    bool OcultouMira=false;
    ECRFase Ultima=ECRFase::Fim;
    FString Fase,Vivos,Tempo,Zona,Distancia;
    ~FCRVisor51(){if(Escuta.IsValid())Escuta.Unregister();}
    void Evento(FGameplayTag Canal,const FLyraVerbMessage& Msg)
    {
        auto* W=Mundo.Get();if(!W)return;
        auto* A=CRInterface::Jogador(Msg.Instigator.Get());auto* B=CRInterface::Jogador(Msg.Target.Get());
        if(!B||B->GetWorld()!=W||!A||A==B)return;
        if(auto* Dono6=Cast<APlayerController>(A->GetOwningController());Dono6&&Dono6->IsLocalController()&&Dono6->GetPawn())
            if(auto* T=Dono6->GetPawn()->FindComponentByClass<UCRTrajes>();T&&T->Perfil6){++T->Perfil6->Eliminacoes;T->Salvar6();}
        Ico Tipo=Ico::Outro;
        if(auto* Controle=A->GetOwningController())
        {
            if(auto* Barra=CRBolsa::Barra(Controle))
            {
                auto Slots=Barra->GetSlots();int Indice=Barra->GetActiveSlotIndex();
                if(Slots.IsValidIndex(Indice))Tipo=CRInterface::Item(Slots[Indice]);
                if(auto* Bolsa=Controle->FindComponentByClass<UCRBolsaComponent>();Bolsa&&Indice>=0&&Indice<3&&(Bolsa->Serra&(1<<Indice)))Tipo=Ico::Precisao;
            }
        }
        auto NomeCurto=[](APlayerState* PS)
        {
            if(auto* Dono=Cast<APlayerController>(PS->GetOwningController());Dono&&Dono->IsLocalController())return PS->GetPlayerName().Left(16);
            auto Nome=PS->GetPlayerName();int32 Traco=0;
            if(Nome.FindLastChar(TCHAR('-'),Traco)&&Traco>0&&Nome.Len()-Traco>12)Nome.LeftInline(Traco);
            return Nome.Left(14);
        };
        Avisos.Insert(FAviso{NomeCurto(A),NomeCurto(B),Tipo,W->GetTimeSeconds()},0);
        if(Avisos.Num()>3)Avisos.SetNum(3);
#if WITH_EDITOR
        UE_LOG(LogTemp,Display,TEXT("E51 feed %s / %d / %s"),*Avisos[0].De,int(Tipo),*Avisos[0].Para);
#endif
    }
    void Atualizar(APlayerController* PC,const UCRFluxoPartidaComponent& F)
    {
        auto* W=PC->GetWorld();const double Agora=W->GetTimeSeconds();
        if(!Escuta.IsValid())
        {
            Mundo=W;
            Escuta=UGameplayMessageSubsystem::Get(PC).RegisterListener<FLyraVerbMessage>(
                FGameplayTag::RequestGameplayTag(TEXT("Lyra.Elimination.Message")),
                [this](FGameplayTag Canal,const FLyraVerbMessage& Msg){Evento(Canal,Msg);});
        }
        if(Ultima!=F.Fase)
        {
            if(F.Fase==ECRFase::Saguao){Avisos.Reset();Tentativas=0;Inspecao=0;}
            if(F.Fase==ECRFase::Fim)CR6::Resultado(PC,F.Posicao(PC->PlayerState));
            Ultima=F.Fase;
        }
        // Só os widgets de informação substituídos. Preserva a mira, as entradas e os menus do Lyra.
        if(Tentativas<4&&Agora>=Inspecao)
        {
            Inspecao=Agora+2.;++Tentativas;
            for(TObjectIterator<UUserWidget> It;It;++It)
            {
                if(It->IsTemplate()||It->GetWorld()!=W||It->GetOwningPlayer()!=PC)continue;
                FString Nome=It->GetClass()->GetName();
                if(Nome==TEXT("W_WeaponReticleHost_C"))Mira=*It;
                if(Nome==TEXT("W_Healthbar_C")||Nome==TEXT("W_QuickBar_C")||Nome==TEXT("W_WeaponAmmoAndName_C")||
                   Nome==TEXT("W_GrenadeCooldown_C")||Nome==TEXT("W_EliminationFeed_C")||Nome.StartsWith(TEXT("W_AmmoCounter_")))
                    It->SetVisibility(ESlateVisibility::Collapsed);
            }
        }
        const bool PosPartida=F.Fase==ECRFase::Fim||F.Posicao(PC->PlayerState)>1;
        if(Mira.IsValid()&&PosPartida!=OcultouMira)
        {
            if(PosPartida)VisOriginal=Mira->GetVisibility();
            Mira->SetVisibility(PosPartida?ESlateVisibility::Collapsed:VisOriginal);
            OcultouMira=PosPartida;
        }
        const TCHAR* Nomes[]={TEXT("Saguão"),TEXT("Avião da Feira"),TEXT("Queda"),TEXT("Combate"),TEXT("Combate")};
        Fase=F.Treino6?TEXT("Treino"):Nomes[int32(F.Fase)];
        if(F.Fase==ECRFase::Aviao&&PC->GetPawn())
            if(auto* Voo=PC->GetPawn()->FindComponentByClass<UCRVooComponent>();Voo&&Voo->Estado!=ECRVoo::Bordo)Fase=TEXT("Queda");
        Vivos=FString::Printf(TEXT("%d %s"),F.Vivos,F.Vivos==1?TEXT("vivo"):TEXT("vivos"));
        Tempo.Reset();Zona.Reset();Distancia.Reset();
        if(F.Limite>0&&F.Fase!=ECRFase::Fim)Tempo=FString::Printf(TEXT("%s %ds"),F.Fase==ECRFase::Saguao?TEXT("Início em"):TEXT("Restam"),FMath::CeilToInt(F.Restante()));
        auto* P=PC->GetPawn().Get();
        bool Fora=F.Posicao(PC->PlayerState)>1;
        if(auto* H=P?P->FindComponentByClass<ULyraHealthComponent>():nullptr)
        {
            Vida=FMath::Max(0,FMath::CeilToInt(H->GetHealth()));Total=FMath::RoundToInt(H->GetMaxHealth());
        }
        if(Fora)Vida=0;
        auto* B=PC->FindComponentByClass<UCRBolsaComponent>();Kits=B?B->Kits:0;Colete=B&&B->bColete;TemBolsa=Kits>0||Colete;
        if(auto* Barra=CRBolsa::Barra(PC))
        {
            auto Slots=Barra->GetSlots();Ativo=Barra->GetActiveSlotIndex();
            for(int Id=0;Id<3;++Id)
            {
                auto& R=Itens[Id];R=FPosicao();
                auto* Obj=Slots.IsValidIndex(Id)?Slots[Id]:nullptr;if(!IsValid(Obj))continue;
                TemBolsa=true;
                R.Tipo=(B&&(B->Serra&(1<<Id)))?Ico::Precisao:CRInterface::Item(Obj);
                R.Nome=R.Tipo==Ico::Precisao?TEXT("SERRA"):R.Tipo==Ico::Pistola?TEXT("PISTOLA"):R.Tipo==Ico::Escopeta?TEXT("ESCOPETA"):R.Tipo==Ico::Fuzil?TEXT("FUZIL"):TEXT("ITEM");
                R.Carga=FString::Printf(TEXT("%d / %d"),CRBolsa::Valor(Obj,false,-1),CRBolsa::Valor(Obj,true,-1));
            }
        }
        if(auto* Z=F.Zona.Get();IsValid(Z)&&Z->Etapa>=0&&P&&!Fora)
        {
            FVector2D Alvo=Z->Para.Centro-FVector2D(P->GetActorLocation());
            double Grau=FMath::RadiansToDegrees(FMath::Atan2(Alvo.Y,Alvo.X))-PC->GetControlRotation().Yaw;
            const TCHAR* Setas[]={TEXT("↑"),TEXT("↗"),TEXT("→"),TEXT("↘"),TEXT("↓"),TEXT("↙"),TEXT("←"),TEXT("↖")};
            int D=FMath::Max(0,FMath::CeilToInt((Alvo.Size()-Z->Para.Raio)/100));
            bool Espera=Z->Agora()<Z->Inicio;
            int Seg=FMath::Max(0,FMath::CeilToInt((Espera?Z->Inicio:Z->Fim)-Z->Agora()));
            Zona=FString::Printf(TEXT("Zona %d   %s %ds"),Z->Etapa+1,Espera?TEXT("fecha em"):TEXT("fechando"),Seg);
            Distancia=FString::Printf(TEXT("%s %d m"),D?Setas[FMath::RoundToInt(FRotator::ClampAxis(Grau)/45.)%8]:TEXT("Na zona"),D);
        }
        if(F.Fase!=ECRFase::Fim&&!Fora)Avisos.RemoveAll([Agora](const FAviso& A){return Agora-A.Hora>8.;});
    }
    void Pintar(CRInterface::FArte& A,const UCRFluxoPartidaComponent& F,bool Fora,bool Fim)const
    {
        using V=FVector2D;using C=FLinearColor;
        const double W=A.G.GetLocalSize().X/A.S,H=A.G.GetLocalSize().Y/A.S;
        const double X=W*.031,Y=H*.033,R=W-X,B=H*.951;
        C Ouro=A.Ouro,Neve=A.Neve,Inativo(.76,.73,.66,.58);
        bool Sala=F.Fase==ECRFase::Saguao;
        const double Largo=F.Fase==ECRFase::Aviao?249:218;
        double Esq=R-Largo;
        double Altura=142+(Tempo.IsEmpty()?0:26)+(Zona.IsEmpty()?0:52);
        A.Suave(X+105,Y+14,253,71,.19);
        A.Suave(R-72,Y+Altura*.46,270,Altura*1.08,.39);
        A.Suave(R-134,Y+Altura*.49,220,Altura*.97,.22);
        A.Suave(W*.47,B-16,389,82,.52);
        A.Suave(R-196,B-17,398,90,.43);
        A.Enviar();
        A.Icone(Ico::Serra,X,Y,38,24,Ouro);
        A.Traco({{X+54,Y-1},{X+54,Y+25}},Neve,1.45);
        A.Letra(TEXT("CALMON ROYALE"),X+72,Y+12,14,Neve,0,67);
        A.Plano(Esq,Y+3,20,33,16,Ouro);
        A.Letra(Fase+TEXT("   •"),R-76,Y+17,15,Neve,1,0,Largo-94);
        A.Letra(Vivos,R,Y+17,16,Ouro,1,0,69);
        A.Traco({{Esq+19,Y+39},{R,Y+39}},Neve);
        double T=Y+62;
        auto Atalho=[&](Ico Simbolo,const TCHAR* Tecla,const FString& Acao)
        {
            A.Icone(Simbolo,Esq+30,T-11,22,22,Neve);
            A.Letra(Tecla,Esq+78,T,12,Neve);
            A.Letra(Acao,Esq+111,T,12,Neve,0,0,Largo-111);
            T+=28;
        };
        if(F.Treino6)Atalho(Ico::Colete,TEXT("∞"),TEXT("Sem dano"));
        else if(Sala)Atalho(Ico::Colete,TEXT("[G]"),TEXT("Guarda-Roupa"));
        else Atalho(Ico::Chave,TEXT("[E]"),TEXT("Pegar ou abrir"));
        if(F.Treino6)Atalho(Ico::Kit,TEXT("1–3"),TEXT("Armas"));
        else Atalho(Ico::Kit,TEXT("[H]"),FString::Printf(TEXT("Kit x%d"),Kits));
        Atalho(Ico::Mao,TEXT("[J]"),TEXT("Gestos"));
        A.Traco({{Esq+19,T-1},{R,T-1}},A.Cinza,1.6);
        if(!Tempo.IsEmpty()){A.Letra(Tempo,R,T+16,12,Neve,1);T+=26;}
        if(!Zona.IsEmpty())
        {
            A.Letra(Zona,R,T+16,12,Ouro,1);
            A.Letra(Distancia,R,T+42,12,Neve,1);
        }
        double Centro=W*.465,Inicio=Centro-262;
        A.Icone(Ico::Mais,Inicio,B-34,25,25,Neve);
        A.Letra(FString::FromInt(Vida),Inicio+43,B-23,19,Neve);
        A.Letra(FString::Printf(TEXT("/ %d"),Total),Inicio+103,B-25,13,A.Cinza);
        A.Plano(Inicio+43,B-12,317,6,3,C(.8,.8,.74,.35));
        if(Vida>0&&Total>0)A.Plano(Inicio+43,B-12,FMath::Max(4.,317.*FMath::Clamp(double(Vida)/Total,0.,1.)),6,3,Vida*4<=Total?Ouro:Neve);
        A.Traco({{Inicio+382,B-4},{Inicio+389,B-39}},Neve);
        A.Icone(Ico::Capacete,Inicio+405,B-36,31,29,Inativo);
        A.Icone(Ico::Colete,Inicio+452,B-36,29,29,Colete?Ouro:Inativo);
        A.Icone(Ico::Mochila,Inicio+496,B-37,30,31,Inativo);
        const double SlotsX=R-478;
        for(int I=0;I<3;++I)
        {
            const double U=SlotsX+I*138,V0=B-45;
            auto& Item=Itens[I];bool Vazio=Item.Nome.IsEmpty(),Selecionado=!Vazio&&Ativo==I;
            A.Sombra(U,V0,145,46,21,Selecionado?.79f:.65f);
            A.Traco({{U+3,V0+46},{U,V0+43},{U+20,V0+3},{U+24,V0},{U+142,V0},{U+145,V0+3},{U+125,V0+43},{U+121,V0+46},{U+3,V0+46}},Selecionado?Ouro:Neve,Selecionado?2.3f:1.2f);
            A.Plano(U+22,V0+12,22,21,1.6,Ouro);
            if(Selecionado)A.Plano(U+21,V0+43,97,2,1,Ouro);
            if(!Vazio)A.Icone(Item.Tipo,U+49,V0+10,33,23,Selecionado?Ouro:Neve);
        }
        A.Traco({{R-47,B-42},{R-47,B-7}},Neve,1.35);
        A.Icone(Ico::Mochila,R-33,B-43,33,37,TemBolsa?Ouro:Neve);
        A.Enviar();A.L+=2;
        for(int I=0;I<3;++I)
        {
            const double U=SlotsX+I*138;
            auto& Item=Itens[I];
            A.Letra(FString::FromInt(I+1),U+33,B-23,12,C(.018,.012,.007),.5);
            if(Item.Nome.IsEmpty())A.Letra(TEXT("VAZIO"),U+87,B-23,11,Neve,.5,33);
            else
            {
                A.Letra(Item.Nome,U+107,B-31,9,Ativo==I?Ouro:Neve,.5,0,47);
                A.Letra(Item.Carga,U+106,B-15,9,Neve,.5,0,45);
            }
        }
        for(int I=0;I<Avisos.Num()&&I<((Fora||Fim)?1:3);++I)
        {
            auto& Av=Avisos[I];double T0=B-36-I*36;
            A.Sombra(X,T0,308,31,15,.76);A.Plano(X,T0,20,31,15,Ouro);
            A.Enviar();
            A.Letra(Av.De,X+29,T0+15,12,Neve,0,0,99);
            A.Icone(Av.Tipo,X+133,T0+4,48,22,Neve);
            A.Letra(Av.Para,X+199,T0+15,12,Neve,0,0,93);
            A.Enviar();
        }
        A.L+=2;
    }
};

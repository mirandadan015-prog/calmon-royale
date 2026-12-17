#include "CRPontos.h"
#include "CRTrajes.h"
#include "CRVoo.h"
#include "CRVeiculo.h"
#include "EngineUtils.h"
#include "CRConfigPartida.h"
#include "Character/LyraHealthComponent.h"
#include "GameFramework/GameStateBase.h"
#include "Engine/Texture2D.h"
#include "Rendering/DrawElements.h"
#include "Rendering/SlateRenderer.h"
#include "Framework/Application/SlateApplication.h"
#include "Fonts/FontMeasure.h"
#include "Engine/GameViewportClient.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "InputCoreTypes.h"
#include "CRHUD51.inl"
#include "CRRota6.inl"

void UCRPainel::AbrirMapa(bool Mostrar)
{
    if(Mostrar==Aberto)return;
    auto* PC=GetOwningPlayer();if(!PC)return;
    Aberto=Mostrar;PC->bShowMouseCursor=Mostrar;
    PC->SetIgnoreLookInput(Mostrar);
    if(Mostrar)
    {
        FInputModeGameAndUI M;M.SetHideCursorDuringCapture(false).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PC->SetInputMode(M);
    }
    else PC->SetInputMode(FInputModeGameOnly());
}
void UCRPainel::Marcar(FVector2D UV)
{
    if(UV.GetAbsMax()>1.)return;
    Alvo=UV*100000.;Marcado=true;Caminho6.Reset();Proxima6=0;
    UE_LOG(LogTemp,Display,TEXT("CR_E4 marcou %s"),*Alvo.ToString());
}
void UCRPainel::LerTeclas()
{
    auto* PC=GetOwningPlayer();if(!PC||!Partida)return;
    const auto& F=*Partida;
    if(auto* P=PC->GetPawn().Get())if(auto* Roupas=P->FindComponentByClass<UCRTrajes>();Roupas&&Roupas->MenuAtual)return;
    if(F.Fase==ECRFase::Fim)AbrirMapa(false);
    else if(PC->WasInputKeyJustPressed(EKeys::M))AbrirMapa(!Aberto);
    if(Aberto)
    {
        if(PC->WasInputKeyJustPressed(EKeys::RightMouseButton))Marcado=false;
        if(PC->WasInputKeyJustPressed(EKeys::LeftMouseButton))
        {
            float X,Y;
            if(PC->GetMousePosition(X,Y))
            {
                int W,H;PC->GetViewportSize(W,H);
                if(W>0&&H>0)Marcar((FVector2D(X,Y)-FVector2D(W*.427,H*.507))/FMath::Min(H*.418,W*.393));
            }
        }
    }
}
void UCRPainel::Navegar(const UCRFluxoPartidaComponent& F)
{
    auto* P=GetOwningPlayerPawn();auto* PC=GetOwningPlayer();if(!P||!PC)return;
    if(!Carta)
    {
        Carta=UCRPontos::Dados();if(!Carta)return;
        Partida=GetWorld()->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
        Fundo.SetResourceObject(Carta->Carta);Fundo.ImageSize=FVector2f(1024,1024);
        Fundo.DrawAs=ESlateBrushDrawType::Image;
        ForceVolatile(true);
    }
    if(F.Fase==ECRFase::Fim)AbrirMapa(false);
    auto* V=P->FindComponentByClass<UCRVooComponent>();
    auto* C=F.Config.Get();
    if(Marcado&&(!V||V->Estado==ECRVoo::Solo)&&!F.Treino6)
    {
        FVector2D Aqui6(P->GetActorLocation());
        if(GetWorld()->GetTimeSeconds()>=Proxima6&&(Proxima6==0||(Origem6-Aqui6).Size()>880.))
        {
            Origem6=Aqui6;Proxima6=GetWorld()->GetTimeSeconds()+.58;
            CRRota::Trajeto(Aqui6,Alvo,Caminho6);
        }
    }
    int Proximo=-1;
    if(V && V->Estado!=ECRVoo::Solo && C)
    {
        bool Bordo=V->Estado==ECRVoo::Bordo;
        FVector Origem=Bordo&&V->Aviao?V->Aviao->GetActorLocation():P->GetActorLocation();
        if(Bordo)Origem.Z-=420;
        double Frente=double(PC->IsInputKeyDown(EKeys::W))-double(PC->IsInputKeyDown(EKeys::S));
        double Giro=double(PC->IsInputKeyDown(EKeys::D))-double(PC->IsInputKeyDown(EKeys::A));
        double Piso=0;
        for(int Rep=0;Rep<2;++Rep)
        {
            FVector B=Origem;
            double R=V->Rumo,Vel=V->Queda;
            bool Aberta=V->Estado==ECRVoo::Aberto;
            for(int I=0;I<220&&B.Z>Piso+90;++I)
            {
                if(B.Z-Piso<=90+C->AbrirAcima*100)Aberta=true;
                Vel=Aberta?C->VelocidadeVertical*100:FMath::Min((Frente<0?21.:Frente>.5?C->TerminalMergulho:C->TerminalLivre)*100.,Vel+294.);
                double Dt=FMath::Min(.2,(B.Z-Piso-90)/FMath::Max(Vel,1.));
                if(Aberta)R+=Giro*Dt*C->GiroGraus;
                else R+=Giro*93.*Dt;
                const FRotator Y(0,R,0);
                B+=(Y.Vector()*(Aberta?100.*C->VelocidadeHorizontal:double(UCRVooComponent::Horizontal(Frente))))*Dt;
                B.Z-=Vel*Dt;
                B.X=FMath::Clamp(B.X,-99700.,99700.);B.Y=FMath::Clamp(B.Y,-99700.,99700.);
            }
            Pouso=FVector2D(B);
            if(!Rep)
            {
                FHitResult H;
                if(!GetWorld()->LineTraceSingleByObjectType(H,FVector(B.X,B.Y,9700),FVector(B.X,B.Y,-220),FCollisionObjectQueryParams(ECC_WorldStatic))||H.ImpactPoint.Z<90)break;
                Piso=H.ImpactPoint.Z;
            }
        }
    }
    else if(F.Fase!=ECRFase::Saguao)
    {
        for(int I=0;I<Carta->Lugares.Num();++I)
        {
            auto Pos=P->GetActorLocation()-Carta->Origem(I);
            if(Pos.Size2D()<(I==5?5080:I==4?7200:4150) || (I==4 && Pos.Y>0 && Pos.Y<20000 && FMath::Abs(Pos.X)<2000)){Proximo=I;break;}
        }
    }
    if(Proximo!=LocalAtual){LocalAtual=Proximo;Ate=GetWorld()->GetTimeSeconds()+2.;}
}
int32 UCRPainel::NativePaint(const FPaintArgs& Args,const FGeometry& G,const FSlateRect& Culling,FSlateWindowElementList& Out,int32 Layer,const FWidgetStyle& Style,bool Enabled)const
{
    Layer=Super::NativePaint(Args,G,Culling,Out,Layer,Style,Enabled);
    auto* P=GetOwningPlayerPawn();auto* PC=GetOwningPlayer();
    if(!Carta||!Partida||!PC||!Carta->Carta)return Layer;
    if(auto* Roupas=P?P->FindComponentByClass<UCRTrajes>():nullptr;Roupas&&Roupas->MenuAtual)return Layer;
    using D=FVector2D;
    using Cor=FLinearColor;
    using Draw=FSlateDrawElement;
    const D Size=G.GetLocalSize();double W=Size.X,H=Size.Y;
    if(W<2||H<2)return Layer;
    CRInterface::FArte Arte(G,Out,Layer);
    const double U=Arte.S;
    if(Visor51&&!Aberto)
    {
        const int Lugar=Partida->Posicao(PC->PlayerState);
        const bool Fim=Partida->Fase==ECRFase::Fim;
        Visor51->Pintar(Arte,*Partida,Lugar>1,Fim);
        if(Fim||Lugar>1||!P)return Layer+1;
    }
    if(!P)return Layer+1;
    auto Renderer=FSlateApplication::Get().GetRenderer();auto Fontes=Renderer->GetFontMeasureService();
    constexpr auto E=ESlateDrawEffect::None;
    const Cor Noite(.009f,.023f,.038f,.92f),Branco(1,1,.961f),Amarelo=Arte.Ouro,Azul(.016f,.35f,1),Agua(.18f,1,.78f);


    auto Linha=[&](D A,D B,Cor C,float L=2){Draw::MakeLines(Out,Layer,G.ToPaintGeometry(),TArray<FVector2f>{FVector2f(A),FVector2f(B)},E,C,true,L);};
    auto Txt=[&](const FString& T,D A,int Pt,Cor C,bool Placa=false)
    {
        auto Font=FCoreStyle::GetDefaultFontStyle("Bold",Pt);
        D Dim=Fontes->Measure(T,Font);
        auto Write=[&](D Pos,Cor Tinta){Draw::MakeText(Out,Layer,G.ToPaintGeometry(FVector2f(Dim+D(4,4)),FSlateLayoutTransform(FVector2f(Pos))),T,Font,E,Tinta);};
        D Ponto=A-Dim*.5;
        if(Placa)
        {
            Arte.Sombra((Ponto.X-11)/U,(Ponto.Y-3)/U,(Dim.X+22)/U,(Dim.Y+6)/U,8,.85f);Arte.Enviar();
        }
        else Write(Ponto+D(1,1),Cor::Black);
        ++Layer;Write(Ponto,C);
    };
    auto* V=P->FindComponentByClass<UCRVooComponent>();
    if(Partida->Treino6&&!Aberto)
    {
        Txt(TEXT("PÁTIO DE MIGUEL CALMON"),D(W*.103,H*.108),14,Amarelo,true);
        Txt(TEXT("Munição ilimitada"),D(W*.103,H*.147),12,Branco,true);
        return Layer+1;
    }
    const bool Voo=V&&V->Estado!=ECRVoo::Solo;
    const bool Bordo=Voo && V->Estado==ECRVoo::Bordo;
    auto* Z=Partida->Zona.Get();
    const double Grau=FRotator::ClampAxis((Voo?V->Rumo:PC->GetControlRotation().Yaw)+90.);
    D Eu=Bordo&&V->Aviao?D(V->Aviao->GetActorLocation()):D(P->GetActorLocation());
    const bool M=Aberto;
    const double R=M?FMath::Min(H*.418,W*.393):FMath::Clamp(H*.105,73.,121.);
    D Centro=M?D(W*.427,H*.507):D(R+W*.033,R+H*.097);
    const double Zoom=R/(M?100000.:Voo?49000.:22500.);
    const double Ang=M?0.:Grau;
    auto Projetar=[&](D A){return Centro+((M?A:A-Eu)*Zoom).GetRotated(-Ang);};
    auto Dentro=[&](D A){return M?(A-Centro).GetAbsMax()<=R+.01:(A-Centro).Size()<=R;};
    ++Layer;
    if(M)
    {
        Arte.Sombra(0,0,W/U,H/U,0,.97f);
        Arte.Sombra(W*.769/U,H*.085/U,W*.187/U,H*.83/U,29,.88f);
        Arte.Plano((Centro.X-R-2)/U,(Centro.Y-R-2)/U,(2*R+4)/U,(2*R+4)/U,0,Amarelo);
        Arte.Plano(W*.79/U,H*.135/U,14,36,11,Amarelo);Arte.Enviar();
        Txt(TEXT("M I G U E L    C A L M O N     /     B A"),D(Centro.X,H*.047),16,Amarelo);
        Txt(TEXT("OpenStreetMap © colaboradores    •    2 km × 2 km"),D(Centro.X,H*.959),10,Branco);
    }
    ++Layer;
    TArray<FSlateVertex> Vs;TArray<SlateIndex> Is;
    auto Add=[&](D A)
    {
        D UV=(M?A/Zoom:A.GetRotated(Ang)/Zoom+Eu)/200000.+D(.5,.5);
        Vs.Add(FSlateVertex::Make(G.GetAccumulatedRenderTransform(),FVector2f(A+Centro),FVector2f(UV),FColor::White));
    };
    Add(D(0,0));int Seg=M?4:72;
    for(int I=0;I<Seg;++I)
    {
        Add(M?D(I==0||I==3?-R:R,I<2?-R:R):D(R,0).GetRotated(I*360./Seg));
        Is.Add(0);Is.Add(I+1);Is.Add((I+1)%Seg+1);
    }
    Draw::MakeCustomVerts(Out,Layer,Renderer->GetResourceHandle(Fundo),Vs,Is,nullptr,0,0);
    ++Layer;
    auto Circ=[&](D C,double Raio,Cor Tinta,float Esp,bool Clip=false)
    {
        if(Raio<.1)return;
        const double Dist=(C-Centro).Size();
        if(Clip && FMath::Abs(Raio-Dist)>R*1.45)return;
        TArray<FVector2f> LinhaC;
        auto Flush=[&](){if(LinhaC.Num()>1)Draw::MakeLines(Out,Layer,G.ToPaintGeometry(),LinhaC,E,Tinta,true,Esp);LinhaC.Reset();};
        int K=FMath::Clamp(int(Raio*.72),24,300);
        for(int I=0;I<=K;++I)
        {
            D A=C+D(Raio,0).GetRotated(I*360./K);
            if(!Clip||Dentro(A))LinhaC.Add(FVector2f(A));else Flush();
        }
        Flush();
    };
    if(M)
    {
        for(int I=1;I<6;++I)
        {
            double N=I*R/3-R;
            Linha(Centro+D(-R,N),Centro+D(R,N),Cor(.95f,.96f,.82f,.16f),1);
            Linha(Centro+D(N,-R),Centro+D(N,R),Cor(.95f,.96f,.82f,.16f),1);
        }
        Txt(TEXT("R. Otonio V. Velozo"),Projetar(D(-51300,-57400)),9,Branco);
        Txt(TEXT("R. Benjamin Constant"),Projetar(D(-56100,-300)),9,Branco);
        Txt(TEXT("R. Secunda Rosa Santos"),Projetar(D(-79900,6600)),9,Branco);
        Txt(TEXT("R. da Saudade"),Projetar(D(-78900,17000)),9,Branco);
        Txt(TEXT("R. Serafim Barreto"),Projetar(D(8500,-29200)),9,Branco);
    }
    if(IsValid(Z)&&Z->Etapa>=0)
    {
        auto A=Z->Atual();
        Circ(Projetar(A.Centro),A.Raio*Zoom,Branco,3,true);
        Circ(Projetar(Z->Para.Centro),Z->Para.Raio*Zoom,Azul,3.8f,true);
    }
    if(Voo&&IsValid(V->Aviao))
    {
        D A=Projetar(D(V->Aviao->Inicio)),B=Projetar(D(V->Aviao->Fim));
        for(int I=0;I<90;I+=2)
        {
            D Trecho=FMath::Lerp(A,B,I/90.),Q=FMath::Lerp(A,B,(I+1)/90.);
            if(Dentro(Trecho)&&Dentro(Q))Linha(Trecho,Q,Amarelo,3);
        }
        auto Av=Projetar(D(V->Aviao->GetActorLocation()));
        if(Dentro(Av))Circ(Av,11,Amarelo,3);
    }
    TArray<D,TInlineAllocator<12>> Rotulos;
    for(int I=0;I<Carta->Lugares.Num();++I)
    {
        auto A=Projetar(D(Carta->Origem(I)));if(!Dentro(A))continue;
        D Delta=A-Centro;
        Circ(A,M?6:4,Agua,3);
        FString Nome=Carta->Lugares[I].Nome;
        if(M && Carta->Lugares[I].Confianca.Equals(TEXT("A confirmar"),ESearchCase::IgnoreCase))Nome+=TEXT(" *");
        auto T=A+D(0,M?(I==6?-42:-24):Delta.Y>0?24:-24);
        if(M)
        {
            const D Offset[]={D(0,-22),D(35,-21),D(-18,27),D(71,3),D(0,24),D(-6,23),D(0,-39)};
            if(I<UE_ARRAY_COUNT(Offset))T=A+Offset[I];
            if(I==3||I==6)Linha(A,T,Amarelo,1.f);
            Rotulos.Add(T);if(I==6)Rotulos.Add(T+D(0,20));
        }
        if(!M){if((T-Centro).Size()<27)T.Y=Centro.Y+(T.Y<Centro.Y?-30:30);T.X=FMath::Clamp(T.X,Centro.X-R*.56,Centro.X+R*.56);T.Y=FMath::Clamp(T.Y,Centro.Y-R*.75,Centro.Y+R*.75);}
        Txt(Nome,T,M?14:9,Branco,true);
        if(M&&I==6)Txt(TEXT("Praça Genésio César"),T+D(0,20),10,Amarelo,true);
    }
    if(M)for(const auto& PontoMenor:Carta->Menores)
    {
        const auto A=Projetar(D(PontoMenor.Origem()));
        if(!Dentro(A))continue;
        Circ(A,3.6,Amarelo,2);
        bool Pronto=false;
        for(double Dy:{-14.,15.,-31.,32.,48.,-48.,67.,-67.,85.,-85.})
        {
            for(double Dx:{0.,42.,-42.,72.,-72.})
            {
                D Q(FMath::Clamp(A.X+Dx,Centro.X-R+49.,Centro.X+R-49.),A.Y+Dy);
                if(FMath::Abs(Q.Y-Centro.Y)>R-13.)continue;
                if(Rotulos.ContainsByPredicate([&](D L){return FMath::Abs(L.X-Q.X)<92.&&FMath::Abs(L.Y-Q.Y)<19.;}))continue;
                if((A-Q).Size()>23.)Linha(A,Q,Amarelo,1.f);
                Txt(PontoMenor.Nome,Q,10,Branco,true);Rotulos.Add(Q);Pronto=true;break;
            }
            if(Pronto)break;
        }
    }
    auto Tracejar=[&](D De,D Para,Cor Tinta,double& Fio)
    {
        D A=Projetar(De),B=Projetar(Para);
        double T=(B-A).Size();
        if(T<.001)return;
        D Eixo=(B-A)/T;
        for(double I=-Fio;I<T;I+=16.)
        {
            D U6=A+Eixo*FMath::Max(I,0.),V6=A+Eixo*FMath::Min(I+10.,T);
            if(I+10.<=0.||!Dentro(U6)||!Dentro(V6))continue;
            Linha(U6,V6,Cor(.012,.015,.019,1),M?9.f:7.f);Linha(U6,V6,Tinta,M?5.5f:4.2f);
        }
        Fio=FMath::Fmod(Fio+T,13.);
    };
    if(Marcado)
    {
        D De=Eu;double Fio6=0,Metros=0;
        const Cor LinhaOuro6(1.f,.755f,.014f,1.f);
        if(!Voo)for(const auto& No6:Caminho6)
        {
            Tracejar(De,No6,LinhaOuro6,Fio6);Metros+=(No6-De).Size()*.01;De=No6;
        }
        Tracejar(De,Alvo,LinhaOuro6,Fio6);Metros+=(Alvo-De).Size()*.01;
        Txt(FString::Printf(TEXT("%s   %d m"),Voo?TEXT("DIRETO"):Caminho6.Num()?TEXT("ROTA"):TEXT("DIRETO"),int32(FMath::RoundToInt(Metros))),Centro+D(0,R+(M?19.:52.)),12,Amarelo,true);
    }
    if(IsValid(Z)&&Z->Etapa>=0)
    {
        auto Seguro=Z->Atual();
        D Centro6=Seguro.Centro,Dir=(Centro6-Eu).GetSafeNormal();
        if((Centro6-Eu).Size()>Seguro.Raio&&Seguro.Raio>0)
        {
            double Fio=0;
            Tracejar(Eu,Centro6-Dir*FMath::Max(0.,Seguro.Raio-380.),Agua,Fio);
            if(!M)
            {
                D Eixo=Dir.GetRotated(-Ang),Seta=Centro+Eixo*(R-5.);
                for(int Lado:{-1,1})Linha(Seta,Seta-Eixo.GetRotated(Lado*29.)*16,Agua,4);
            }
        }
    }
    auto Pino=[&](D Mundo,Cor C,const TCHAR* Nome)
    {
        D A=Projetar(Mundo);
        if(!M&&!Dentro(A))A=Centro+(A-Centro).GetSafeNormal()*(R-9.);
        Circ(A,10,Noite,6);Circ(A,9,C,3.2f);
        Linha(A-D(4,0),A+D(4,0),C,2.5f);Linha(A-D(0,4),A+D(0,4),C,2.5f);
        if(M)
        {
            for(double Dy:{23.,-25.,51.,-52.,81.,-81.,110.,-110.})
            {
                D Q(FMath::Clamp(A.X,Centro.X-R+42.,Centro.X+R-42.),A.Y+Dy);
                if(FMath::Abs(Q.Y-Centro.Y)>R-14.)continue;
                if(Rotulos.ContainsByPredicate([&](D L){return FMath::Abs(L.X-Q.X)<128. && FMath::Abs(L.Y-Q.Y)<24.;}))continue;
                Txt(Nome,Q,10,C,true);Rotulos.Add(Q);break;
            }
        }
    };
    if(!M)for(TActorIterator<ACRVeiculo> It(PC->GetWorld());It;++It)
    {
        D Q6=Projetar(D(It->GetActorLocation()));
        if(It->Vida>0&&Dentro(Q6))
        {
            Circ(Q6,4,Noite,3);Linha(Q6-D(3,2),Q6+D(3,2),Amarelo,3);
            if(!ACRVeiculo::Atual(P)&&FVector::Dist(P->GetActorLocation(),It->GetActorLocation())<375)
                Txt(TEXT("F   Entrar"),D(W*.5,H*.71),15,Branco,true);
        }
    }
    if(ACRVeiculo::Atual(P))Txt(TEXT("WASD   Dirigir    •    Espaço   Frear    •    F   Sair"),D(W*.5,H*.75),14,Amarelo,true);
    if(!M&&!Voo&&PC->PlayerState)Txt(PC->PlayerState->GetPlayerName().Left(16),D(W*.5,H-62),10,Branco,true);
    if(Voo)Pino(Pouso,Agua,TEXT("POUSO"));
    if(Marcado)Pino(Alvo,Amarelo,TEXT("DESTINO"));
    D Pos=Projetar(Eu);
    for(int J=0;J<2;++J)
    {
        auto Ponta=Pos+D(0,-12).GetRotated(Grau-Ang);
        for(int K:{-1,1})Linha(Ponta,Pos+D(K*8.,7).GetRotated(Grau-Ang),J?Branco:Noite,J?4:7);
    }
    if(M)
    {
        double X=W*.862;
        Txt(TEXT("CALMON ROYALE"),D(X,H*.164),19,Amarelo);
        Txt(TEXT("ZONA ATUAL"),D(X,H*.278),12,Branco);Linha(D(X-36,H*.303),D(X+36,H*.303),Branco,3);
        Txt(TEXT("PRÓXIMA ZONA"),D(X,H*.358),12,Branco);Linha(D(X-36,H*.382),D(X+36,H*.382),Azul,4);
        if(Voo){Txt(TEXT("ROTA DO AVIÃO"),D(X,H*.448),11,Amarelo);Txt(TEXT("POUSO ESTIMADO"),D(X,H*.493),11,Agua);}
        Txt(TEXT("CLIQUE   Marcar"),D(X,H*.622),12,Amarelo);
        Txt(TEXT("Direito   Limpar"),D(X,H*.669),11,Branco);
        Txt(TEXT("M   Voltar"),D(X,H*.737),13,Agua,true);
        if(Carta->Lugares.ContainsByPredicate([](const FCRLocal& Lugar){return Lugar.Confianca.Equals(TEXT("A confirmar"),ESearchCase::IgnoreCase);}))Txt(TEXT("* A confirmar"),D(X,H*.867),10,Branco);
        return Layer+1;
    }
    Circ(Centro,R+2,Noite,4);Circ(Centro,R+1,Amarelo,1.65f);
    Txt(TEXT("N"),Centro+D(0,-R).GetRotated(-Grau),11,Amarelo,true);
    Txt(Voo?TEXT("M   Mapa   /   Pouso em verde"):TEXT("M   Mapa"),Centro+D(0,R+24),10,Branco,true);
    const double Passo=FMath::Min(3.86,W*.00196);
    const double Top=H*.033;
    Arte.Sombra((W*.5-Passo*60)/U,Top/U,Passo*120/U,47/U,15,.56f);Arte.Enviar();
    Linha(D(W*.5-Passo*54,Top),D(W*.5+Passo*54,Top),Amarelo,1.25);
    const TCHAR* Rosa[]={TEXT("N"),TEXT("NE"),TEXT("L"),TEXT("SE"),TEXT("S"),TEXT("SO"),TEXT("O"),TEXT("NO")};
    for(int I=0;I<360;I+=5)
    {
        double Dg=FRotator::NormalizeAxis(I-Grau);if(FMath::Abs(Dg)>56)continue;
        double X=W*.5+Dg*Passo;
        Linha(D(X,Top+2),D(X,Top+(I%15?7:14)),Branco,1);
        if(!(I%15)&&FMath::Abs(Dg)>8)Txt(I%45?FString::FromInt(I):FString(Rosa[I/45]),D(X,Top+27),I%45?9:11,Branco);
    }
    Txt(FString::Printf(TEXT("%03d°"),int32(FMath::RoundToInt(Grau)%360)),D(W*.5,Top+27),14,Amarelo,true);
    if(Marcado)
    {
        D Delta=Alvo-Eu;
        double Dir=FMath::RadiansToDegrees(FMath::Atan2(Delta.Y,Delta.X))+90;
        double X=W*.5+Passo*FMath::Clamp(FRotator::NormalizeAxis(Dir-Grau),-57.,57.);
        Txt(FString::Printf(TEXT("◆  %d m"),int(Delta.Size()/100)),D(X,Top+63),11,Amarelo,true);
    }
    if(LocalAtual>=0&&GetWorld()->GetTimeSeconds()<Ate)
        Txt(Carta->Lugares[LocalAtual].Titulo(),D(W*.5,H*.205),26,Branco,true);
            if(Voo&&!Bordo)Txt(FString::Printf(TEXT("ALTURA  %d m"),FMath::Max(0,int(V->Altura/100))),D(W*.5,H*.82),15,Branco,true);
        if(Voo)Txt(FString::Printf(TEXT("POUSO  ~%d m     %s"),int((Pouso-Eu).Size()/100),Bordo?TEXT("ESPAÇO   Saltar"):V->Estado==ECRVoo::Livre?TEXT("ESPAÇO   Abrir"):TEXT("A / D   Virar")),D(W*.5,H*.855),13,Agua,true);
    else if(!Visor51)if(auto* B=PC->FindComponentByClass<UCRBolsaComponent>())
    {
        Txt(B->bColete?TEXT("COLETE ATIVO"):TEXT("SEM COLETE"),D(W*.5,H-37),10,B->bColete?Agua:Branco,true);
    }
    return Layer+1;
}

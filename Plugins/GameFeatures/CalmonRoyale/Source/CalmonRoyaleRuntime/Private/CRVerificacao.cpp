#if WITH_EDITOR
#include "CRFluxoPartidaComponent.h"
#include "Editor.h"
#include "PlayInEditorDataTypes.h"
#include "Settings/LevelEditorPlaySettings.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Character/LyraHealthComponent.h"
#include "Engine/AssetManager.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Containers/Ticker.h"
#include "Teams/LyraTeamSubsystem.h"
#include "CRPainel.h"
#include "CRVoo.h"
#include "CRZona.h"
#include "CRLoot.h"
#include "EngineUtils.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "NavMesh/RecastNavMesh.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "System/LyraGameData.h"
#include "LyraGameplayTags.h"
#include "ProceduralMeshComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Abilities/GameplayAbility.h"

// Executado apenas quando o editor foi aberto explicitamente para este teste.
namespace CRTeste
{
bool Preparar();
bool Catalogar();
int Navegacao();
bool PrepararItens();
struct FCenario
{
    int32 Etapa=0, Passo=0;
    double Inicio=0, UltimoAviso=0;
    float Marco=0;
    bool bEncerrando=false,bSaltou=false,bAbriu=false,bCamera=false,bLivre=false,bMergulho=false;
    int32 QtdeSolo=-1, LugarEsperado=30;
    TSet<int32> Pousos, Aberturas, FasesVistas;
    float VidaInicial=0;
    int32 IndiceTeste=-1, MaiorBusca=0, MaiorColeta=0, MaiorVisao=0, MaiorFuga=0;
    double MaiorAvanco=0;
    TWeakObjectPtr<ACRCaixa> Bau;
    bool bEjecaoVista=false, bManualVista=false, bClienteEmSolo=false;
    TWeakObjectPtr<APlayerState> Cliente;
    TWeakObjectPtr<APawn> PersonagemInicial;
    TWeakObjectPtr<APlayerState> Anfitriao;

    bool Fim(bool bOk, const TCHAR* Detalhe)
    {
        UE_LOG(LogTemp,Display,TEXT("CR_TEST %s etapa=%d %s"),bOk?TEXT("PASS"):TEXT("FAIL"),Etapa,Detalhe);
        if (GEditor->IsPlaySessionInProgress()) GEditor->RequestEndPlayMap();
        bEncerrando=true;
        return true;
    }

    bool Atualizar(float)
    {
        if (!GIsRunning || !GEditor) return true;
        if (bEncerrando)
        {
            if (GEditor->IsPlaySessionInProgress()) return true;
            FPlatformMisc::RequestExit(false);
            return false;
        }
        const double Agora=FPlatformTime::Seconds();
        if (!Inicio)
        {
            if (Etapa==5 && FParse::Param(FCommandLine::Get(),TEXT("CRSoNav")))
            {
                const int Nav=Navegacao();
                if (Nav==0) return true;
                if (Nav<0) return Fim(false,TEXT("Geracao de navegacao"));
                if (FParse::Param(FCommandLine::Get(),TEXT("CRSoNav"))) return Fim(true,TEXT("Navegacao"));
            }
            Inicio=Agora;
            if (!Etapa) return Fim(Preparar(),TEXT("Preparacao de ativos"));
            const FPrimaryAssetId Id(FPrimaryAssetType(TEXT("LyraExperienceDefinition")),TEXT("B_Calmon_BattleRoyale"));
            if (!UAssetManager::Get().GetPrimaryAssetPath(Id).IsValid()) return Fim(false,TEXT("ID da experiencia ausente"));
            if (!GEditor->GetEditorWorldContext().World()->GetMapName().Contains(TEXT("L_MiguelCalmon"))) return Fim(false,TEXT("Mapa incorreto"));
            for (int A=0;A<360;A+=3)
                for (float D:{-59000.f,0.f,59000.f})
                {
                    FVector X,Y;
                    ACRAviao::Rota(A,D,90000,X,Y);
                    if (FMath::Max(X.GetAbs().GetMax(),Y.GetAbs().GetMax())>93001 || FVector::Dist2D(X,Y)<50000 ||
                        FMath::PointDistToSegment(FVector(0,0,90000),X,Y)>60000) return Fim(false,TEXT("Geometria da rota"));
                }
            UE_LOG(LogTemp,Display,TEXT("CR_PIE 360 rotas validadas"));
            if (Etapa>=3 && !Catalogar()) return Fim(false,TEXT("Catalogo CC_E30"));
            if (Etapa>=4 && !PrepararItens()) return Fim(false,TEXT("Dados do loot"));
            if (Etapa>=3)
            {
                FRandomStream R(973);
                for (int I=0;I<1000;++I)
                {
                    FCRCirculo A;
                    A.Raio=145000;
                    for (float Raio:{70000.f,40000.f,20000.f,8000.f,0.f})
                    {
                        auto B=ACRZona::Escolher(A,Raio,{},R);
                        if ((B.Centro-A.Centro).Size()+B.Raio>A.Raio || B.Raio!=Raio) return Fim(false,TEXT("Contencao invalida"));
                        A=B;
                    }
                }
                UE_LOG(LogTemp,Display,TEXT("CR_PIE 5000 circulos contidos"));
            }
            auto* Ajustes=NewObject<ULevelEditorPlaySettings>();
            Ajustes->SetPlayNetMode(PIE_ListenServer);
            Ajustes->SetPlayNumberOfClients(2);
            Ajustes->SetRunUnderOneProcess(true);
            Ajustes->bLaunchSeparateServer=false;
            Ajustes->NewWindowWidth=720;
            Ajustes->NewWindowHeight=405;
            Ajustes->SetClientWindowSize(FIntPoint(720,405));
            FRequestPlaySessionParams P;
            P.EditorPlaySettings=Ajustes;
            P.bAllowOnlineSubsystem=false;
            P.AdditionalUrlOptions=TEXT("?Experience=B_Calmon_BattleRoyale");
            GEditor->RequestPlaySession(P);
            UE_LOG(LogTemp,Display,TEXT("CR_PIE requisitado: Listen Server, 2 jogadores"));
            return true;
        }
        if (Agora-Inicio>300) return Fim(false,TEXT("Tempo esgotado"));
        UWorld* S=nullptr;
        UWorld* C=nullptr;
        for (const auto& Contexto : GEngine->GetWorldContexts())
        {
            UWorld* W=Contexto.World();
            if (Contexto.WorldType!=EWorldType::PIE || !W || !W->GetGameState()) continue;
            if (W->GetNetMode()==NM_ListenServer) S=W;
            if (W->GetNetMode()==NM_Client) C=W;
        }
        auto* Serv=S?S->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>():nullptr;
        auto* Rem=C?C->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>():nullptr;
        if (Agora-UltimoAviso>8)
        {
            UltimoAviso=Agora;
            UE_LOG(LogTemp,Display,TEXT("CR_PIE passo=%d mundos=%d/%d vivos=%d/%d fase=%d/%d"),Passo,!!S,!!C,Serv?Serv->Vivos:-1,Rem?Rem->Vivos:-1,Serv?int32(Serv->Fase):-1,Rem?int32(Rem->Fase):-1);
        }
        if (!Serv || !Rem || !C->GetFirstPlayerController()) return true;
        if (Etapa>5) return Fim(false,TEXT("Cenario ainda nao registrado"));
        if (Passo==0)
        {
            if (Serv->Fase!=ECRFase::Saguao) return Fim(false,TEXT("Saguao nao validado antes da partida"));
            if (Serv->Vivos!=30 || Rem->Vivos!=30 || !Serv->Painel || !Rem->Painel) return true;
            auto* Equipes=S->GetSubsystem<ULyraTeamSubsystem>();
            TSet<int32> IDs;
            int32 Bots=0;
            for (auto& J:Serv->Lista)
            {
                if (!J.Estado || !J.Estado->GetPawn()) return true;
                auto* Heroi=Cast<ACharacter>(J.Estado->GetPawn());
                if (!Heroi || Heroi->GetCharacterMovement()->MovementMode!=MOVE_None || Heroi->GetActorLocation().X<=100800)
                    return Fim(false,TEXT("Participante solto ou fora do saguao"));
                IDs.Add(Equipes->FindTeamFromObject(J.Estado));
                if (J.Estado->IsABot()) ++Bots;
                else if (J.Estado->GetOwner()==S->GetFirstPlayerController()) Anfitriao=J.Estado;
                else Cliente=J.Estado;
                if (auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(J.Estado))
                    for (const auto& Spec:ASC->GetActivatableAbilities())
                        if (GetNameSafe(Spec.Ability).Contains(TEXT("AutoRespawn"))) return Fim(false,TEXT("AutoRespawn presente"));
            }
            if (!Cliente.IsValid() || !Anfitriao.IsValid() || Bots!=28) return true;
            if (IDs.Num()!=30 || IDs.Contains(INDEX_NONE) || !Equipes->CanCauseDamage(Anfitriao.Get(),Cliente.Get(),false)) return Fim(false,TEXT("Equipes nao exclusivas"));
            UE_LOG(LogTemp,Display,TEXT("CR_PIE 2 humanos, 28 bots, 30 IDs solo, HUD local e remoto"));
            ++Passo;
        }
        if (Etapa==5)
        {
            auto* Nav=FNavigationSystem::GetCurrent<UNavigationSystemV1>(S);
            auto* Recast=Nav?Cast<ARecastNavMesh>(Nav->GetDefaultNavDataInstance(FNavigationSystem::DontCreate)):nullptr;
            if (!Recast || Recast->GetRuntimeGenerationMode()!=ERuntimeGenerationType::DynamicModifiersOnly)
                return Fim(false,TEXT("Dados Recast ausentes no PIE"));
            if (Passo==1)
            {
                Serv->Limite=S->GetTimeSeconds()+80;
                Serv->Loot=S->SpawnActor<ACRGeradorLoot>();
                Serv->Loot->Inicializar(Serv->Config);
                Serv->Zona=S->SpawnActor<ACRZona>();
                Serv->Zona->Iniciar(Serv->Config);
                if (!Serv->Loot->Territorio || Serv->Loot->Territorio->Locais.IsEmpty()) return Fim(false,TEXT("Catalogo"));
                auto P=Serv->Loot->Territorio->Locais.Last();
                Anfitriao->GetPawn()->SetActorLocation(P+FVector(0,0,150));
                Cliente->GetPawn()->SetActorLocation(P+FVector(200,0,150));
                Marco=S->GetTimeSeconds();
                ++Passo;
            }
            auto* G=Serv->Loot.Get();
            if (Passo==2 && S->GetTimeSeconds()-Marco>5)
            {
                // Cenário de navegação isolado. Posiciona os bots já no solo em torno
                // de pontos reais do catálogo e mantém o voo no cenário 2.
                int Quantos=0;
                int Alvos=0;
                for (auto& J:Serv->Lista)
                {
                    if (!J.Estado || !J.Estado->IsABot() || !J.Estado->GetPawn()) continue;
                    auto* IA=Cast<AAIController>(J.Estado->GetOwningController());
                    if (!IA) continue;
                    auto* P=Cast<ACharacter>(IA->GetPawn());
                    auto* B=IA->FindComponentByClass<UCRBolsaComponent>();
                    if (!P || !B) continue;
                    const int Primeiro=G->Especiais-Serv->Config->PorPontoEspecial;
                    int I=Primeiro+(Quantos%Serv->Config->PorPontoEspecial);
                    if (Quantos>=6) I=(Quantos*3)%G->Especiais;
                    if (!G->Ajustar(I)) continue;
                    FNavLocation Pos;
                    if (!Nav->ProjectPointToNavigation(G->Pontos[I].Local,Pos,FVector(250,250,600))) continue;
                    P->SetActorLocation(Pos.Location+FVector(0,0,100),false,nullptr,ETeleportType::TeleportPhysics);
                    P->SetActorEnableCollision(true);
                    P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
                    if (Quantos<2)
                    {
                        B->Esvaziar(false);
                        G->Pontos[I].Tipo=Quantos?ECRItem::Pistola:ECRItem::Rifle;
                    }
                    if (Quantos==2) G->Pontos[I].Tipo=ECRItem::Kit;
                    if (Quantos>=2 && Quantos<6 && B->Armas()==0) B->Guardar({ECRItem::Rifle});
                    Serv->IniciarBot(IA);
                    if (B->BuscaAte-S->GetTimeSeconds()>=29.9 && B->BuscaAte-S->GetTimeSeconds()<=60.1) ++Alvos;
                    ++Quantos;
                }
                UE_LOG(LogTemp,Display,TEXT("CR_BOT nav tiles=%d bots no solo=%d janelas=%d"),Recast->GetNumActiveTiles(),Quantos,Alvos);
                if (Quantos<3 || Alvos!=Quantos) return Fim(false,TEXT("NavMesh ou arvore"));
                Serv->Fase=ECRFase::Combate;
                Serv->Limite=0;
                Marco=S->GetTimeSeconds();
                ++Passo;
            }
            if (Passo<3) return true;
            int Coletas=0,Visao=0,Movimentos=0,Buscas=0;
            for (auto& J:Serv->Lista)
            {
                auto* IA=J.Estado?Cast<AAIController>(J.Estado->GetOwningController()):nullptr;
                if (!IA) continue;
                auto* B=IA->FindComponentByClass<UCRBolsaComponent>();
                if (!B) continue;
                Coletas+=B->Coletas;
                Visao+=B->AlvosVisiveis;
                Movimentos+=B->IdasZona;
                Buscas+=(B->AlvoLoot!=INDEX_NONE);
                if (B->IdasZona>0 && IA->GetPawn())
                    MaiorAvanco=FMath::Max(MaiorAvanco,FVector::Dist2D(IA->GetPawn()->GetActorLocation(),B->OrigemZona));
            }
            MaiorBusca=FMath::Max(MaiorBusca,Buscas);
            MaiorColeta=FMath::Max(MaiorColeta,Coletas);
            MaiorVisao=FMath::Max(MaiorVisao,Visao);
            MaiorFuga=FMath::Max(MaiorFuga,Movimentos);
            if (Passo==3 && S->GetTimeSeconds()-Marco>9)
            {
                auto* Z=Serv->Zona.Get();
                Z->Inicio=Z->Agora()-1;
                Z->Fim=Z->Agora()+50;
                Z->Para.Centro=FVector2D(G->Territorio->Locais.Last())+FVector2D(4800,0);
                Z->Para.Raio=1600;
                Z->ForceNetUpdate();
                ++Passo;
            }
            if (Agora-UltimoAviso<.01 || S->GetTimeSeconds()-Marco>25)
                UE_LOG(LogTemp,Display,TEXT("CR_BOT busca=%d coleta=%d visao=%d fuga=%d deslocamento=%.0f acertos=%d"),
                    MaiorBusca,MaiorColeta,MaiorVisao,MaiorFuga,MaiorAvanco,Serv->AcertosBots);
            if (S->GetTimeSeconds()-Marco>25)
                return Fim(MaiorColeta>0 && MaiorVisao>0 && MaiorFuga>0 && MaiorAvanco>100 && Serv->AcertosBots>0,TEXT("Recast, arvore, busca, zona e combate"));
            return true;
        }
        if (Etapa==4)
        {
            auto* PC=S->GetFirstPlayerController();
            auto* B=PC->FindComponentByClass<UCRBolsaComponent>();
            auto* Outro=Cliente.IsValid()?Cliente->GetOwningController():nullptr;
            auto* BC=Outro?Outro->FindComponentByClass<UCRBolsaComponent>():nullptr;
            auto* BR=C->GetFirstPlayerController()->FindComponentByClass<UCRBolsaComponent>();
            if (!B || !BC || !BR || !PC->GetPawn()) return true;
            auto* H=PC->GetPawn()->FindComponentByClass<ULyraHealthComponent>();
            if (Passo==1)
            {
                Serv->Limite=S->GetTimeSeconds()+75;
                Serv->Loot=S->SpawnActor<ACRGeradorLoot>();
                Serv->Loot->Inicializar(Serv->Config);
                PC->ConsoleCommand(TEXT("stat game"));
                auto* G=Serv->Loot.Get();
                if (G->Pontos.Num()!=1500 || G->Especiais!=102) return Fim(false,TEXT("Distribuicao"));
                if (!B->Guardar({ECRItem::Pistola}) || !B->Guardar({ECRItem::Rifle}) || !B->Guardar({ECRItem::Escopeta}) ||
                    B->Armas()!=3 || B->Guardar({ECRItem::Pistola}) || !B->Guardar({ECRItem::Municao}))
                    return Fim(false,TEXT("Inventario e QuickBar"));
                if (!B->Guardar({ECRItem::Colete}) || !B->Guardar({ECRItem::Kit}) || !B->Guardar({ECRItem::Kit}))
                    return Fim(false,TEXT("Kit e colete"));
                Marco=S->GetTimeSeconds();
                ++Passo;
            }
            if (Passo==2 && S->GetTimeSeconds()-Marco>3 && Rem->Loot && Rem->Loot->Pontos.Num()==1500)
            {
                auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(PC->PlayerState);
                auto Spec=ASC->MakeOutgoingSpec(ULyraGameData::Get().DamageGameplayEffect_SetByCaller.LoadSynchronous(),1,ASC->MakeEffectContext());
                Spec.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Damage,80);
                VidaInicial=H->GetHealth();
                ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
                UE_LOG(LogTemp,Display,TEXT("CR_LOOT colete antes=%.1f depois=%.1f slots=%d"),VidaInicial,H->GetHealth(),B->Armas());
                if (!FMath::IsNearlyEqual(VidaInicial-H->GetHealth(),56.f,.01f)) return Fim(false,TEXT("Colete"));
                B->ServerInteragir(true);
                Marco=S->GetTimeSeconds();
                ++Passo;
            }
            if (Passo==3 && S->GetTimeSeconds()-Marco>5.4)
            {
                UE_LOG(LogTemp,Display,TEXT("CR_LOOT apos kit=%.1f kits=%d"),H->GetHealth(),B->Kits);
                if (!FMath::IsNearlyEqual(H->GetHealth(),VidaInicial-6.f,.2f) || B->Kits!=1 || !B->Guardar({ECRItem::Cura}))
                    return Fim(false,TEXT("Cura"));
                Bau=B->Esvaziar(true);
                if (!Bau.IsValid() || Bau->Itens.Num()!=5 || B->Armas()!=0) return Fim(false,TEXT("Deposito no bau"));
                Outro->GetPawn()->SetActorLocation(Bau->GetActorLocation()+FVector(0,0,80));
                BR->ServerInteragir(false);
                Marco=S->GetTimeSeconds();
                ++Passo;
            }
            if (Passo==4 && S->GetTimeSeconds()-Marco>1)
            {
                UE_LOG(LogTemp,Display,TEXT("CR_LOOT caixa cliente slots=%d kits=%d colete=%d"),BC->Armas(),BR->Kits,BR->bColete);
                if (BC->Armas()!=3 || !BR->bColete || BR->Kits!=1 || Bau.IsValid()) return Fim(false,TEXT("Coleta remota do bau"));
                auto* G=Serv->Loot.Get();
                double D=1e15;
                for (int I=G->Especiais;I<G->Pontos.Num();++I)
                    if (G->Pontos[I].Tipo==ECRItem::Kit && G->Pontos[I].Local.SizeSquared()<D)
                    {IndiceTeste=I; D=G->Pontos[I].Local.SizeSquared();}
                if (IndiceTeste<0) return Fim(false,TEXT("Sem kit"));
                PC->GetPawn()->SetActorLocation(G->Pontos[IndiceTeste].Local+FVector(0,0,99));
                Marco=S->GetTimeSeconds();
                ++Passo;
            }
            if (Passo==5 && S->GetTimeSeconds()-Marco>5)
            {
                auto* G=Serv->Loot.Get();
                if (!G->Ajustar(IndiceTeste) || !G->Visiveis())
                {
                    if (S->GetTimeSeconds()-Marco>25) return Fim(false,TEXT("Trace do piso acessivel"));
                    return true;
                }
                if (!G->Interagir(PC->GetPawn()) || G->Disponivel(IndiceTeste)) return Fim(false,TEXT("Coleta no piso"));
                Marco=S->GetTimeSeconds();
                ++Passo;
            }
            if (Passo==6 && S->GetTimeSeconds()-Marco>1)
            {
                auto* G=Serv->Loot.Get();
                auto Tempos=G->Amostras;
                if (Tempos.IsEmpty()) return Fim(false,TEXT("Perfil vazio"));
                Tempos.Sort();
                float Pico=Tempos.Last(), P95=Tempos[Tempos.Num()*95/100];
                UE_LOG(LogTemp,Display,TEXT("CR_LOOT amostras=%d p95=%.4f ms max=%.4f ms visiveis=%d"),Tempos.Num(),P95,Pico,G->Visiveis());
                return Fim(!Rem->Loot->Disponivel(IndiceTeste) && B->Kits==1 && Pico<2.f,TEXT("Limite, trace, inventario, GAS, caixa, replicacao e custo do gerador"));
            }
            return true;
        }
        if (Etapa==3)
        {
            if (!Anfitriao.IsValid() || !Anfitriao->GetPawn()) return Fim(false,TEXT("Sem anfitriao"));
            auto* H=Anfitriao->GetPawn()->FindComponentByClass<ULyraHealthComponent>();
            if (!H) return Fim(false,TEXT("Vida ausente"));
            if (Passo==1)
            {
                auto* Ajuste=DuplicateObject<UCRConfigPartida>(Serv->Config,Serv);
                if (Ajuste->FasesZona.Num()!=5) return Fim(false,TEXT("Configuracao das fases"));
                for (auto& F:Ajuste->FasesZona) {F.Espera=.6f; F.Fechamento=1.1f;}
                Serv->Limite=S->GetTimeSeconds()+45;
                Serv->Zona=S->SpawnActor<ACRZona>();
                Serv->Zona->Iniciar(Ajuste);
                VidaInicial=H->GetHealth();
                Serv->Zona->AplicarDano();
                if (H->GetHealth()!=VidaInicial) return Fim(false,TEXT("Dano indevido na zona inicial"));
                ++Passo;
            }
            if (Rem->Zona && Rem->Zona->Etapa>=0)
            {
                auto* Z=Rem->Zona.Get();
                FasesVistas.Add(Z->Etapa);
                if ((Z->De.Centro-Z->Para.Centro).Size()+Z->Para.Raio>Z->De.Raio+.01) return Fim(false,TEXT("Circulo invalido no cliente"));
                if (Z->Etapa==4 && Z->Agora()>Z->Fim+.3 && Serv->Zona->Atual().Raio<1)
                {
                    UE_LOG(LogTemp,Display,TEXT("CR_PIE zona fases=%d vida=%.1f antes=%.1f secoes=%d"),FasesVistas.Num(),H->GetHealth(),VidaInicial,Z->Malha->GetNumSections());
                    return Fim(FasesVistas.Num()==5 && H->GetHealth()<VidaInicial && H->GetHealth()>0 && Z->Malha->GetNumSections()==1,TEXT("Zona, dano GAS e replicacao"));
                }
            }
            return true;
        }
        if (Passo==1 && Serv->Fase!=ECRFase::Saguao)
        {
            APawn* P=C->GetFirstPlayerController()->GetPawn();
            auto* V=P?P->FindComponentByClass<UCRVooComponent>():nullptr;
            auto* VS=Cliente.IsValid() && Cliente->GetPawn()?Cliente->GetPawn()->FindComponentByClass<UCRVooComponent>():nullptr;
            if (V && VS)
            {
                if (V->Estado==ECRVoo::Bordo && V->Aviao && V->Aviao->Progresso()>.35f && !bSaltou)
                {
                    bCamera=V->Camera!=nullptr;
                    V->ServerSalto(false);
                    bSaltou=true;
                }
                if (V->Estado==ECRVoo::Livre)
                {
                    bLivre=true;
                    V->ServerComando(1,0,V->Rumo);
                    bMergulho|=VS->Queda>5000;
                    if (!bAbriu && VS->Altura>12500 && VS->Altura<18500) { V->ServerSalto(true); bAbriu=true; }
                }
            }
            int32 Solo=0,Auto=0,Bordo=0;
            bool Ejetou=false;
            for (auto& J:Serv->Lista)
                if (J.Estado && J.Estado->GetPawn())
                    if (auto* Comp=J.Estado->GetPawn()->FindComponentByClass<UCRVooComponent>())
                    {
                        if (Comp->Estado==ECRVoo::Solo)
                        {
                            ++Solo;
                            if (!Pousos.Contains(Comp->Indice))
                            {
                                auto* Heroi=Cast<ACharacter>(J.Estado->GetPawn());
                                auto* Vida=Heroi?Heroi->FindComponentByClass<ULyraHealthComponent>():nullptr;
                                if (!Vida || Vida->IsDeadOrDying() || !Heroi->GetCharacterMovement()->IsComponentTickEnabled() || !Heroi->GetActorEnableCollision())
                                    return Fim(false,TEXT("Pouso sem controle, colisao ou vida"));
                                Pousos.Add(Comp->Indice);
                                if (Comp->bAutomatico) Aberturas.Add(Comp->Indice);
                            }
                        }
                        if (Comp->Estado==ECRVoo::Bordo) ++Bordo;
                        if (Comp->bAutomatico) ++Auto;
                        if (J.Estado==Anfitriao.Get()) Ejetou=Comp->bEjetado;
                    }
            bEjecaoVista|=Ejetou;
            bManualVista|=VS && VS->Estado==ECRVoo::Aberto && !VS->bAutomatico && V && V->Estado==ECRVoo::Aberto && V->Cobertura!=nullptr;
            bClienteEmSolo|=VS && VS->Estado==ECRVoo::Solo && V && V->Estado==ECRVoo::Solo && V->Camera==nullptr;
            if (Solo!=QtdeSolo || Agora-UltimoAviso<.01)
            {
                QtdeSolo=Solo;
                UE_LOG(LogTemp,Display,TEXT("CR_PIE voo bordo=%d solo=%d auto=%d cliente=%d/%d z=%.0f altura=%.0f manual=%d camera=%d ejetou=%d"),
                    Bordo,Solo,Auto,V?int32(V->Estado):-1,VS?int32(VS->Estado):-1,P?P->GetActorLocation().Z:0.,VS?VS->Altura:0,bAbriu,bCamera,Ejetou);
            }
            if (Serv->Fase==ECRFase::Combate && Rem->Fase==ECRFase::Combate && bClienteEmSolo)
            {
                UE_LOG(LogTemp,Display,TEXT("CR_PIE pousos distintos=%d automaticas=%d manual=%d camera=%d ejeção=%d"),Pousos.Num(),Aberturas.Num(),bManualVista,bCamera,bEjecaoVista);
                if (!bSaltou || !bLivre || !bAbriu || !bCamera || !bManualVista || !bEjecaoVista || Aberturas.Num()!=29 || Pousos.Num()!=30)
                    return Fim(false,TEXT("Falha no salto, abertura ou pouso"));
                if (Etapa==2)
                {
                    return Fim(true,TEXT("Voo, salto remoto, abertura manual e automatica, ejecao e 30 pousos"));
                }
            }
            else return true;
        }
        if (Passo==1 && Serv->Fase==ECRFase::Combate && Rem->Fase==ECRFase::Combate)
        {
            if (!Cliente.IsValid() || !Cliente->GetPawn()) return Fim(false,TEXT("Cliente sem pawn"));
            auto* Vida=Cliente->GetPawn()->FindComponentByClass<ULyraHealthComponent>();
            if (!Vida) return Fim(false,TEXT("Sem componente de vida"));
            LugarEsperado=Serv->Vivos;
            PersonagemInicial=Cliente->GetPawn();
            Vida->DamageSelfDestruct();
            Marco=S->GetTimeSeconds();
            ++Passo;
        }
        if (Passo==2 && S->GetTimeSeconds()-Marco>6)
        {
            auto* Corpo=Cliente.IsValid()?Cliente->GetPawn():nullptr;
            auto* Vida=Corpo?Corpo->FindComponentByClass<ULyraHealthComponent>():nullptr;
            const int32 PosRemota=Rem->Posicao(C->GetFirstPlayerController()->PlayerState);
            UE_LOG(LogTemp,Display,TEXT("CR_PIE cliente=%d corpo=%s morte=%d vivos=%d posicao=%d local=%d"),Cliente.IsValid(),*GetNameSafe(Corpo),Vida?int32(Vida->GetDeathState()):-1,Rem->Vivos,PosRemota,Serv->Posicao(Cliente.Get()));
            if (!Cliente.IsValid() || (Corpo && (PersonagemInicial.Get()!=Corpo || !Vida || !Vida->IsDeadOrDying())) || Rem->Vivos>=LugarEsperado || PosRemota!=LugarEsperado)
                return Fim(false,TEXT("Falha em eliminacao, posicao ou bloqueio de respawn"));
            for (auto& J:Serv->Lista)
                if (J.Estado && J.Estado->IsABot() && J.Estado->GetPawn())
                    if (auto* H=J.Estado->GetPawn()->FindComponentByClass<ULyraHealthComponent>()) H->DamageSelfDestruct();
            ++Passo;
        }
        if (Passo==3 && Rem->Fase==ECRFase::Fim && Serv->Fase==ECRFase::Fim)
        {
            if (Rem->Vivos!=1 || Serv->Posicao(Anfitriao.Get())!=1 || Rem->Posicao(C->GetFirstPlayerController()->PlayerState)!=LugarEsperado)
                return Fim(false,TEXT("Vitoria ou classificacao divergente"));
            Marco=S->GetTimeSeconds();
            ++Passo;
        }
        if (Passo==4 && Rem->Fase==ECRFase::Saguao && Serv->Fase==ECRFase::Saguao && Rem->Vivos==30 && Serv->Vivos==30 && Cliente.IsValid() && Cliente->GetPawn() && Cliente->GetPawn()!=PersonagemInicial.Get())
            return Fim(S->GetTimeSeconds()-Marco>=9,TEXT("Saguao, rede, eliminacoes, fim e segunda rodada"));
        return true;
    }
};

void Registrar()
{
    auto Cenario=MakeShared<FCenario>();
    if (!FParse::Param(FCommandLine::Get(),TEXT("CRPreparar")) &&
        !FParse::Value(FCommandLine::Get(),TEXT("CRTeste="),Cenario->Etapa)) return;
    FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([Cenario](float D){return Cenario->Atualizar(D);}),0.1f);
}
}
#endif

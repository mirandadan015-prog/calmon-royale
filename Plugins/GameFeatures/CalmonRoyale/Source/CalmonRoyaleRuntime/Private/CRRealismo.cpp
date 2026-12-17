#if WITH_EDITOR
#include "CRFluxoPartidaComponent.h"
#include "Equipment/LyraQuickBarComponent.h"
namespace CRBolsa { ULyraQuickBarComponent* Barra(AActor*); }
#include "CRVoo.h"
#include "CRLoot.h"
#include "CRSeis.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Kismet/GameplayStatics.h"
#include "CRVeiculo.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CRZona.h"
#include "CRPainel.h"
#include "CRPontos.h"
#include "Camera/CameraActor.h"
#include "RenderTimer.h"
#include "Components/TextRenderComponent.h"
#include "Camera/CameraComponent.h"
#include "NavigationSystem.h"
#include "NavMesh/RecastNavMesh.h"
#include "EngineUtils.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "CRTrajes.h"
#include "Engine/SkeletalMesh.h"
namespace CRModa { bool Montar(); }
#include "Editor.h"
#include "FileHelpers.h"
#include "Containers/Ticker.h"
#include "PlayInEditorDataTypes.h"
#include "Settings/LevelEditorPlaySettings.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/Character.h"
#include "Character/LyraHealthComponent.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystemComponent.h"
#include "System/LyraGameData.h"
#include "LyraGameplayTags.h"
#include "WorldPartition/WorldPartition.h"
#include "WorldPartition/RuntimeHashSet/WorldPartitionRuntimeHashSet.h"
#include "WorldPartition/HLOD/HLODLayer.h"
#include "DynamicRHI.h"
#include "RHIStats.h"
#include "UnrealClient.h"
#include "Slate/SceneViewport.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/SWindow.h"
#include "ImageUtils.h"
#include "Misc/FileHelper.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"

namespace CRAmb { bool ConferirPorta(UWorld*,APawn*,bool); }
#include "Components/CapsuleComponent.h"
#include "CRPoses.inl"
namespace CRCidade { bool Arte(UWorld*); bool Montar(UWorld*); bool PontosPCG(); }
namespace CRRealismo
{
bool Importar(const FString&,const FString&,bool);
bool Grade(UWorld* W)
{
    auto* WP=W->GetWorldPartition();
    auto* H=WP?Cast<UWorldPartitionRuntimeHashSet>(WP->RuntimeHash.Get()):nullptr;
    auto* L=LoadObject<UHLODLayer>(nullptr,TEXT("/CalmonRoyale/Cidade/V1/Lotes/HLOD_CC_Instancias.HLOD_CC_Instancias"));
    if (!H || !L || H->GetRuntimePartitionNames().IsEmpty()) return false;
    auto Nome=H->GetRuntimePartitionNames()[0];
    for (auto Nivel:H->GetHLODSetupNames(Nome))
    {
        auto Camadas=H->GetHLODSetupLayers(Nome,Nivel);
        for (auto* C:Camadas)
        {
            UE_LOG(LogTemp,Display,TEXT("CR_R2 Grade %s %s %s"),*Nome.ToString(),*Nivel.ToString(),*GetNameSafe(C));
        }
        if (!Camadas.ContainsByPredicate([](const UHLODLayer* C){return C && C->GetName().Contains(TEXT("Instanced"));})) continue;
        if (Camadas.Contains(L)) return true;
        Camadas.Add(L);
        if (!H->SetHLODSetupLayers(Nome,Nivel,Camadas) || !H->IsValidHLODLayer(NAME_None,FSoftObjectPath(L))) return false;
        W->MarkPackageDirty();
        return UEditorLoadingAndSavingUtils::SaveMap(W,W->GetOutermost()->GetName());
    }
    return false;
}

void Texturas()
{
    TArray<FAssetData> Lista;
    auto& Reg=FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get();
    Reg.GetAssetsByPath(TEXT("/CalmonRoyale"),Lista,true);
    for (auto& Asset:Lista)
    {
        if (Asset.AssetClassPath!=UTexture2D::StaticClass()->GetClassPathName()) continue;
        if (auto* T=Cast<UTexture2D>(Asset.GetAsset()))
            UE_LOG(LogTemp,Display,TEXT("CR_R2 textura %s %dx%d bias=%d"),*T->GetName(),(int)T->Source.GetSizeX(),(int)T->Source.GetSizeY(),(int32)T->LODBias);
    }
}

struct FEnsaio
{
    FString Parte,Rotulo;
    int TesteKits=0;float TesteVida=0;
    double Trecho=0;
    uint64 Primeiro=0;
    FCRCirculo AntDe,AntPara;
    double AntInicio=0,AntFim=0;
    void Registrar(const TCHAR* S,int32 Vivos)
    {
        const double Agora=FPlatformTime::Seconds();
        FRHIMemoryStats M;RHIGetMemoryStats(M);
        if(Trecho>0)UE_LOG(LogTemp,Display,TEXT("E5 trecho %s vivos=%d fps=%.2f MiB=%.1f"),S,Vivos,(GFrameCounter-Primeiro)/(Agora-Trecho),M.UsedLocal/1048576.);
        Trecho=Agora;Primeiro=GFrameCounter;TRACE_BOOKMARK(TEXT("Calmon %s"),S);
    }
    double Pior=0,Ultimo=0;
    TArray<double> Tempos;
    void Quadro()
    {
        double Agora=FPlatformTime::Seconds();
        if(Passo==11&&Ultimo>0){Pior=FMath::Max(Pior,Agora-Ultimo);Tempos.Add(Agora-Ultimo);}
        Ultimo=Agora;
    }
    int Passo=0;
    int Prova=0;
    TWeakObjectPtr<ACameraActor> Olho;
    int AntesAuto=-1;
    double GT=0,RT=0;
    int FramesTeste=0;
    TSet<int32> Tentados;
    int Repeticoes=0;
    TWeakObjectPtr<ACRVeiculo> VeicTeste,BikeTeste;
    TWeakObjectPtr<UStaticMeshComponent> Vitrine6;
    int Etapa6=0;
    FVector BaseCar=FVector::ZeroVector;
    CRPoses::FSerie Serie;
    double T0=0, Inicio=0, Anterior=0;
    uint64 Frame=0, Pico=0;
    float Vida=0;
    bool Saindo=false;
    TWeakObjectPtr<APlayerState> Alvo;
    bool Fim(bool Ok,const TCHAR* Msg)
    {
        UE_LOG(LogTemp,Display,TEXT("CR_R2 %s parte=%s passo=%d %s"),Ok?TEXT("PASS"):TEXT("FAIL"),*Parte,Passo,Msg);
        if(GEditor&&GEditor->IsPlaySessionInProgress()) GEditor->RequestEndPlayMap();
        Saindo=true;
        return true;
    }
    void Foto(const TCHAR* Nome)
    {
        FString Dest=FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Prints")/((Rotulo.IsEmpty()?Parte:Rotulo)+TEXT("_")+Nome+TEXT(".png")));
        bool Salvo=false;
        for(const auto& C:GEngine->GetWorldContexts())
        {
            if((C.WorldType!=EWorldType::PIE&&C.WorldType!=EWorldType::Game)||!C.World()||!C.World()->GetGameViewport())continue;
            auto Tela=C.World()->GetGameViewport()->GetWindow();
            if(!Tela.IsValid())continue;
            TArray<FColor> Pixels;FIntVector Tamanho;
            if(FSlateApplication::Get().TakeScreenshot(Tela.ToSharedRef(),Pixels,Tamanho)&&Tamanho.X>0&&Tamanho.Y>0&&Pixels.Num()==Tamanho.X*Tamanho.Y)
            {
                for(FColor& Cor:Pixels)Cor.A=255;
                TArray64<uint8> Png;
                FImageUtils::PNGCompressImageArray(Tamanho.X,Tamanho.Y,TArrayView64<const FColor>(Pixels.GetData(),Pixels.Num()),Png);
                Salvo=FFileHelper::SaveArrayToFile(Png,*Dest);
                if(Salvo)UE_LOG(LogTemp,Display,TEXT("CR_R2 janela do jogo %dx%d"),Tamanho.X,Tamanho.Y);
            }
            if(Salvo)break;
        }
        if(!Salvo)FScreenshotRequest::RequestScreenshot(Dest,true,false,false,FIntRect(),true);
        UE_LOG(LogTemp,Display,TEXT("CR_R2 foto %s"),*Dest);
        Anterior=FPlatformTime::Seconds();
    }
    bool Tick(float)
    {
        const bool Jogo=Parte==TEXT("E4_Jogo")||Parte==TEXT("E4_Tempo");
        if (!GIsRunning || (!GEditor&&!Jogo)) return true;
        if (Saindo)
        {
            if (GEditor&&GEditor->IsPlaySessionInProgress()) return true;
            FPlatformMisc::RequestExit(false);
            return false;
        }
        const double Agora=FPlatformTime::Seconds();
        if(Parte==TEXT("E4_Nav"))
        {
            auto* W=GEditor->GetEditorWorldContext().World();
            if(!W||!UCRPontos::Ativo(W))return Fim(false,TEXT("Mapa"));
            if(!T0)T0=Agora;
            auto* N=FNavigationSystem::GetCurrent<UNavigationSystemV1>(W);
            if(!N||Agora-T0>180)return Fim(false,TEXT("Navegacao"));
            if(Agora-T0<4 || N->IsNavigationBuildingLocked(ENavigationBuildLock::AsyncLoadLock))return true;
            if(!Passo)
            {
                for(TActorIterator<ANavMeshBoundsVolume> It(W);It;++It)
                {
                    N->OnNavigationBoundsUpdated(*It);
                    UE_LOG(LogTemp,Display,TEXT("CR_E4 bounds=%s"),*It->GetComponentsBoundingBox(true).GetSize().ToCompactString());
                }
                ++Passo;Anterior=Agora;return true;
            }
            if(Agora-Anterior<1.3)return true;
            auto* R=Cast<ARecastNavMesh>(N->GetDefaultNavDataInstance(FNavigationSystem::Create));
            if(!R)return Fim(false,TEXT("Recast"));
            if(Passo==1)
            {
                if(!CRMapa::Campo(W))return Fim(false,TEXT("Material do campo"));
                N->ProcessPendingOctreeUpdates();N->Build();++Passo;Anterior=Agora;return true;
            }
            if(N->IsNavigationBuildInProgress())return true;
            int Ok=0;
            auto* D=UCRPontos::Dados();
            if(!D)return Fim(false,TEXT("Dados"));
            for(int I=0;I<D->Lugares.Num();++I)
            {
                FVector Centro=D->Origem(I)+FVector(0,I==4?450:780,100*D->Lugares[I].Altitude+100);
                FNavLocation Nav;
                bool P=N->ProjectPointToNavigation(Centro,Nav,FVector(680,680,520),R);
                if(P)++Ok;
                UE_LOG(LogTemp,Display,TEXT("CR_E4 ponto=%d nav=%d xy=%s"),I,P,*Nav.Location.ToCompactString());
            }
            UE_LOG(LogTemp,Display,TEXT("CR_E4 tiles=%d confirmados=%d"),R->GetNumActiveTiles(),Ok);
            if(D->Destinos.Num())
            {
                int Passagens=0;
                for(int I=0;I<D->Destinos.Num();++I)
                {
                    FNavLocation A1,A2;
                    FVector X=D->Destinos[I]+FVector(0,0,105),Y=X+FVector(0,I==0?1300:600,0);
                    bool Livre=N->ProjectPointToNavigation(X,A1,FVector(150,150,240),R)&&
                               N->ProjectPointToNavigation(Y,A2,FVector(280,280,240),R);
                    if(Livre)
                    {
                        FPathFindingQuery Busca(R,*R,A1.Location,A2.Location);
                        Busca.SetAllowPartialPaths(false);
                        Livre=N->TestPathSync(Busca);
                    }
                    if(I==0)
                    {
                        FHitResult Impacto;
                        Livre=Livre&&!W->SweepSingleByObjectType(Impacto,X,Y,FQuat::Identity,FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionShape::MakeCapsule(37.f,84.f));
                    }
                    if(Livre)++Passagens;
                    UE_LOG(LogTemp,Display,TEXT("E52 rota=%d livre=%d"),I,Livre);
                }
                if(Passagens!=5)return Fim(false,TEXT("Rotas extras ou porteira"));
            }
            if(!R->GetNumActiveTiles())return Fim(false,TEXT("Sem navmesh"));
            for(TActorIterator<ACRBairro> I(W);I;++I)if(I->Indice==0)
            {
                TInlineComponentArray<UTextRenderComponent*> Letras(*I);
                for(auto* Letra:Letras)
                {
                    double Y=Letra->GetRelativeLocation().Y;
                    if(Y>63 && Y<99)
                    {
                        Letra->Modify();
                        Letra->SetTextRenderColor(Y>65?FColor(26,40,58):FColor(58,85,106));
                        Letra->SetWorldSize(72);
                    }
                }
            }
            return Fim(UEditorLoadingAndSavingUtils::SaveMap(W,TEXT("/CalmonRoyale/Maps/L_Calmon_Pontos")) && Ok==D->Lugares.Num(),TEXT("Navmesh"));
        }
        if(Jogo&&!T0)T0=Agora;
        if (!T0)
        {
            UWorld* M=GEditor->GetEditorWorldContext().World();
            if(Parte.StartsWith(TEXT("E5_G")))
            {
                auto* Dados=UCRPontos::Dados();if(!Dados)return Fim(false,TEXT("Sem coordenadas"));
                const TCHAR* Nomes[]={TEXT("PORTAL DA CIDADE"),TEXT("IGREJA MATRIZ"),TEXT("CASARÃO DO ARROZ"),TEXT("RODOVIÁRIA"),TEXT("CRUZEIRO"),TEXT("PRAÇA LAURO DE FREITAS"),TEXT("PRAÇA REDONDA")};
                for(int32 I=0;I<Dados->Lugares.Num();I++)if(Dados->Lugares[I].Titulo()!=Nomes[I])return Fim(false,TEXT("Acentos"));
                int Fase=FCString::Atoi(*Parte.Mid(4));
                if(!CRMapa::AtualizarVisual(M,Fase))return Fim(false,TEXT("Atualização visual"));
                if(Fase>=600)return Fim(true,TEXT("Malhas Etapa 6"));
                if(Fase>=85)
                {
                    if(Dados->Lugares.Num()!=7||Dados->Lugares[6].Titulo()!=Nomes[6])return Fim(false,TEXT("Praça Redonda"));
                    Parte=TEXT("E4_Nav");T0=0;Passo=0;return true;
                }
                return Fim(true,TEXT("Visual e acentuação"));
            }
            if(Parte==TEXT("E4_Arte"))return Fim(CRMapa::Acabamento(M),TEXT("Fachadas"));
            if(Parte==TEXT("E4_Gerar"))return Fim(CRMapa::Montar(),TEXT("Mapa de seis pontos"));
            if(!M || !(Parte.StartsWith(TEXT("E4_"))?UCRPontos::Ativo(M):M->GetMapName().Contains(TEXT("L_MiguelCalmon")))) return Fim(false,TEXT("Mapa incorreto"));
            T0=Agora;
            if(Parte==TEXT("Grade")) return Fim(Importar(TEXT("Feira.json"),TEXT("Voo"),false) && Grade(M),TEXT("HLOD e modelos"));
            if(Parte==TEXT("Pacote"))return Fim(Importar(TEXT("Feira.json"),TEXT("Voo"),false),TEXT("Modelos"));
            if(Parte==TEXT("MontarB"))return Fim(CRCidade::Montar(M),TEXT("Cidade V2"));
            if(Parte==TEXT("B") && !FPaths::FileExists(FPaths::ProjectDir()/TEXT("Plugins/GameFeatures/CalmonRoyale/Content/Cidade/V2/PCG_Caatinga.uasset")) && !CRCidade::PontosPCG())return Fim(false,TEXT("PCG"));
            if(Parte==TEXT("MontarC"))return Fim(Importar(TEXT("Sertao.json"),TEXT("Kit"),true) && CRCidade::Arte(M),TEXT("Kit de rua"));
            if(Parte==TEXT("MontarD"))return Fim(CRModa::Montar(),TEXT("Trajes"));
            if(Parte==TEXT("IA2")||Parte==TEXT("IA3")||Parte==TEXT("IA4"))return Fim(CRIA::Preparar(FCString::Atoi(*Parte.Right(1))),TEXT("Personagens"));
            if(Parte==TEXT("E3_03")&&!CRIA::Preparar(3))return Fim(false,TEXT("LOD"));
            if(Parte==TEXT("E3_04")&&!CRIA::Preparar(4))return Fim(false,TEXT("Guarda-Roupa"));
            Texturas();
            auto* A=NewObject<ULevelEditorPlaySettings>();
            A->SetPlayNetMode((Parte==TEXT("RedeD")||Parte==TEXT("E3_Rede")||Parte==TEXT("E4_Rede"))?PIE_ListenServer:PIE_Standalone);
            A->SetPlayNumberOfClients((Parte==TEXT("RedeD")||Parte==TEXT("E3_Rede")||Parte==TEXT("E4_Rede"))?2:1);
            A->SetRunUnderOneProcess(true);
            A->NewWindowWidth=1920; A->NewWindowHeight=1112;
            A->SetClientWindowSize(FIntPoint(1920,1112));
            if((Parte==TEXT("RedeD")||Parte==TEXT("E3_Rede")||Parte==TEXT("E4_Rede"))){A->NewWindowWidth=800;A->NewWindowHeight=520;A->SetClientWindowSize(FIntPoint(800,520));}
            FRequestPlaySessionParams P;
            P.EditorPlaySettings=A;
            P.bAllowOnlineSubsystem=false;
            GEditor->RequestPlaySession(P);
            UE_LOG(LogTemp,Display,TEXT("CR_R2 PIE solicitado %s"),*Parte);
            return true;
        }
        if(Agora-T0>(Parte==TEXT("E4_Tempo")?810.:390.)) return Fim(false,TEXT("Tempo esgotado"));
        if((Parte==TEXT("RedeD")||Parte==TEXT("E3_Rede")||Parte==TEXT("E4_Rede")))
        {
            if(Agora-T0>230)return Fim(false,TEXT("Tempo de rede"));
            UWorld* Serv=nullptr;UWorld* Cli=nullptr;
            for(const auto& C:GEngine->GetWorldContexts())if(C.WorldType==EWorldType::PIE&&C.World())
            {
                if(C.World()->GetNetMode()==NM_ListenServer)Serv=C.World();
                if(C.World()->GetNetMode()==NM_Client)Cli=C.World();
            }
            if(!Serv||!Cli||!Serv->GetGameState()||!Cli->GetGameState())return true;
            auto* FC=Cli->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
            auto* FS=Serv->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
            if(!FC||!FS||FC->Fase!=ECRFase::Saguao)return true;
            auto* PC1=Cli->GetFirstPlayerController();auto* PC2=Serv->GetFirstPlayerController();
            if(!PC1||!PC2||!PC1->GetPawn()||!PC2->GetPawn()||!PC1->PlayerState||!PC2->PlayerState)return true;
            auto* Um=PC1->GetPawn()->FindComponentByClass<UCRTrajes>();
            auto* Dois=PC2->GetPawn()->FindComponentByClass<UCRTrajes>();
            if(!Um||!Dois||!Um->Carregou||!Dois->Carregou)return true;
            auto Remoto=[](UWorld* Mundo,int Id)->UCRTrajes*
            {
                for(auto& PS:Mundo->GetGameState()->PlayerArray)
                    if(PS&&PS->GetPlayerId()==Id&&PS->GetPawn())return PS->GetPawn()->FindComponentByClass<UCRTrajes>();
                return nullptr;
            };
            auto* R1=Remoto(Serv,PC1->PlayerState->GetPlayerId());auto* R2=Remoto(Cli,PC2->PlayerState->GetPlayerId());
            if(!R1||!R2||!IsValid(R1->Modelo)||!IsValid(R2->Modelo)||R1==Dois||R2==Um)return true;
            if(!Passo)
            {
                FS->Limite+=15.f;Um->Selecionar(4);Dois->Selecionar(2);++Passo;Anterior=Agora;
                if(Rotulo==TEXT("E6_Rede")){Um->Confirmar6(TEXT("Jogador_A"));Dois->Confirmar6(TEXT("Jogador_B"));}
                UE_LOG(LogTemp,Display,TEXT("CR_ROUPA Rede duas escolhas enviadas"));
                return true;
            }
            if(Agora-Anterior>16)return Fim(false,TEXT("Replica ausente"));
            if(R1->Escolha==4&&R2->Escolha==2&&R1->Modelo->Ativo==R1->Catalogo[4]&&R2->Modelo->Ativo==R2->Catalogo[2])
            {
                UE_LOG(LogTemp,Display,TEXT("CR_ROUPA cliente recebeu %s e servidor recebeu %s"),*R2->Modelo->Ativo->Nome.ToString(),*R1->Modelo->Ativo->Nome.ToString());
                if(Rotulo==TEXT("E6_Rede"))
                {
                    if(!FS->Treino6||!FC->Treino6||!R1->Pronto6||!Dois->Pronto6||FC->Lista.Num()!=30)return true;
                    if(PC1->PlayerState->GetPlayerName()!=TEXT("Jogador_A")||PC2->PlayerState->GetPlayerName()!=TEXT("Jogador_B"))return true;
                    UE_LOG(LogTemp,Display,TEXT("E6 dois nomes, patio e 30 participantes em servidor e cliente"));
                }
                return Fim(true,TEXT("Skins em dois mundos"));
            }
            return true;
        }
        UWorld* W=nullptr;
        for(const auto& C:GEngine->GetWorldContexts())
            if(C.WorldType==(Jogo?EWorldType::Game:EWorldType::PIE) && C.World() && C.World()->GetGameState()) W=C.World();
        if(!W || !W->GetGameViewport() || !W->GetGameViewport()->Viewport) return true;
        auto* View=W->GetGameViewport()->Viewport;
        int32 AlturaHUD=1080;
        FParse::Value(FCommandLine::Get(),TEXT("CRAlturaHUD="),AlturaHUD);
        const FIntPoint Resolucao(AlturaHUD*16/9,AlturaHUD);
        if(View->GetSizeXY().X>0 && View->GetSizeXY()!=Resolucao)View->SetFixedViewportSize(Resolucao.X,Resolucao.Y);
        auto* F=W->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
        auto* PC=W->GetFirstPlayerController();
        APawn* P=PC?PC->GetPawn():nullptr;
        if(Parte==TEXT("E4_Tempo"))
        {
            if(!F||!PC||!PC->PlayerState||!F->Config||(!F->Limite&&F->Fase==ECRFase::Saguao))return true;
            if(!Passo && F->Fase==ECRFase::Saguao && F->Lista.Num()==30)
            {
                ++Passo;
                UE_LOG(LogTemp,Display,TEXT("E4_TESTE natural 30 participantes"));
            }
            if(Passo==1 && F->Fase==ECRFase::Aviao && P)
            {
                if(auto* Voo=P->FindComponentByClass<UCRVooComponent>();Voo&&Voo->Aviao&&Voo->Aviao->Progresso()>.33f)
                {
                    Inicio=W->GetTimeSeconds();
                    UE_LOG(LogTemp,Display,TEXT("E4_TESTE partida tempo=%.2f rota=%.2f"),Inicio,Voo->Aviao->Duracao);
                    Voo->ServerSalto(false);
                    Prova=-1;++Passo;
                }
            }
            if(Passo==2 && F->Zona && Prova!=F->Zona->Etapa)
            {
                Prova=F->Zona->Etapa;auto J=F->Zona->Atual();
                UE_LOG(LogTemp,Display,TEXT("E4_TESTE natural zona=%d raio=%.2f t=%.2f vivos=%d"),Prova+1,J.Raio*.01,W->GetTimeSeconds(),F->Vivos);
                if(Prova==1&&F->Painel&&P)
                {
                    F->Painel->AbrirMapa(true);Anterior=Agora;
                }
            }
            if(Passo==2&&F->Painel&&F->Painel->Aberto&&Agora-Anterior>.8)
            {
                Foto(TEXT("Zonas"));F->Painel->AbrirMapa(false);
            }
            if(Passo==2 && F->Fase==ECRFase::Fim)
            {
                UE_LOG(LogTemp,Display,TEXT("E4_TESTE natural fim t=%.2f vivos=%d lugar=%d disputas=%d"),W->GetTimeSeconds(),F->Vivos,F->Posicao(PC->PlayerState),F->AcertosBots);
                if((Rotulo.StartsWith(TEXT("E51_"))||Rotulo.StartsWith(TEXT("E52_")))){++Passo;Anterior=Agora;return true;}
                Foto(TEXT("Resultado"));++Passo;
            }
            if(Passo==3&&(Rotulo.StartsWith(TEXT("E51_"))||Rotulo.StartsWith(TEXT("E52_")))&&Agora-Anterior>.7)
            {
                Foto(TEXT("Resultado"));++Passo;
            }
            if((Passo==3||Passo==4)&&Agora-Anterior>1.2)return Fim(F->Vivos==1,TEXT("Rodada sem imunidade ou eliminacoes forcadas"));
            return true;
        }
        if(Jogo&&F&&F->Fase==ECRFase::Fim&&Passo<21)return Fim(false,TEXT("Fim fora da sequência de teste"));
        if(!F||!P||!PC->PlayerState||!F->Config) return true;
        auto* V=P->FindComponentByClass<UCRVooComponent>();
        auto* H=P->FindComponentByClass<ULyraHealthComponent>();
        auto* B=PC->FindComponentByClass<UCRBolsaComponent>();
        auto* Z=F->Zona.Get();
        if(!H||!B) return true;
        if(Parte==TEXT("E3_02")||Parte==TEXT("E3_03"))
        {
            int R=Serie.Rodar(W,PC,F,Agora,[this](const TCHAR* N){Foto(N);});
            if(R)return Fim(R>0,TEXT("Poses Lyra"));
            return true;
        }
        const double Desde=Agora-Anterior;
        #include "CRTeste6.inl"
        const bool Pontos=Parte==TEXT("E4_05")||Parte==TEXT("E4_Final")||Jogo;
        if(Parte==TEXT("E4_Gestos"))
        {
            if(F->Fase!=ECRFase::Saguao||F->Lista.Num()!=30||(F->Restante()>11.&&Passo==0))return true;
            auto* T=P->FindComponentByClass<UCRTrajes>();
            if(!T||!T->Modelo||!T->Modelo->Ativo)return true;
            if(!Passo){F->Limite+=22;T->Menu(2);Anterior=Agora;++Passo;return true;}
            if(Desde<.82)return true;
            if(Passo==1)
            {
                if(T->MenuAtual!=2)return Fim(false,TEXT("Menu de gestos"));
                Foto(TEXT("Menu"));++Passo;return true;
            }
            if(Passo==2||Passo==4)
            {
                if(Passo==2)T->Fechar();
                T->PedirGesto(Passo/2);++Passo;Anterior=Agora;return true;
            }
            if(Passo==3||Passo==5)
            {
                if(T->Modelo->Acao!=Passo/2)return Fim(false,TEXT("Gesto não iniciado"));
                Foto(Passo==3?TEXT("Festa"):TEXT("Forro"));++Passo;return true;
            }
            if(Desde<3.3)return true;
            return Fim(T->Modelo->Acao==0&&T->MenuAtual==0,TEXT("Gestos e retorno"));
        }
        if(Parte==TEXT("E4_Vistas"))
        {
            if(F->Lista.Num()!=30||F->Fase!=ECRFase::Saguao||!F->Painel)return true;
            F->Limite=W->GetTimeSeconds()+190;
            if(!Olho.IsValid())
            {
                Olho=W->SpawnActor<ACameraActor>();PC->SetViewTarget(Olho.Get());
                Olho->GetCameraComponent()->bConstrainAspectRatio=false;
                Anterior=Agora;
            }
            if(!Olho.IsValid())return Fim(false,TEXT("Camera"));
            if(PC->GetViewTarget()!=Olho.Get())PC->SetViewTarget(Olho.Get());
            if(Rotulo.StartsWith(TEXT("E52_")))
            {
                TArray<FString> Linhas,Col;
                if(!FFileHelper::LoadFileToStringArray(Linhas,*(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Etapa52/Vistas.txt"))))return Fim(false,TEXT("Vistas.txt"));
                int32 Id=Passo/2;
                if(!Linhas.IsValidIndex(Id))return Desde>1.2?Fim(Id>0,TEXT("Vistas E52")):true;
                Linhas[Id].ParseIntoArrayWS(Col);
                if(Col.Num()!=8)return Fim(false,TEXT("Coordenadas de camera"));
                if(Passo%2==0)
                {
                    auto Num=[&](int J){return FCString::Atod(*Col[J]);};
                    FVector A(Num(1),Num(2),Num(3)),AlvoFoto(Num(4),Num(5),Num(6));
                    if(Col[0]==TEXT("Caixa"))W->SpawnActor<ACRCaixa>(AlvoFoto*100,FRotator::ZeroRotator);
                    Olho->SetActorLocationAndRotation(A*100,(AlvoFoto-A).Rotation());
                    Olho->GetCameraComponent()->SetFieldOfView(Num(7));
                    P->SetActorLocation(FVector(AlvoFoto.X,AlvoFoto.Y,-99)*100,false,nullptr,ETeleportType::TeleportPhysics);
                    ++Passo;Anterior=Agora;
                }
                else if(Desde>(Id?3.3:7.))
                {
                    FString Dest=FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Prints")/(Rotulo+TEXT("_")+Col[0]+TEXT(".png")));
                    FScreenshotRequest::RequestScreenshot(Dest,false,false,false,FIntRect(),true);
                    UE_LOG(LogTemp,Display,TEXT("E52 vista %s"),*Col[0]);++Passo;Anterior=Agora;
                }
                return true;
            }
            static const FVector De[]={{-5.5,27,2.15},{-13,23,2.06},{-1,36,5.61},{25.5,13.7,2.04},{-6,364,41},{1,35,76},{0,150,130},{-6,22,2.1},{9,15,3.2},{-10,35,6.12},{0,25,3},{8.6,50,52},{7.6,14,2.2},{-3,23,3.5},{0,27,3.21}};
            static const FVector Para[]={{0,0,4.63},{-7,-1,7.24},{0,0,4.57},{1,-4,2.6},{0,-30,11},{0,0,0},{0,-63,16},{0,0,4.8},{0,-2,2.8},{-9,0,6.8},{0,0,4.8},{8.6,-7,0},{8.6,-7,2.35},{-4,0,7.4},{0,0,4.55}};
            static const float FOV[]={52,81,61,82,42,57,70,75,92,61,73,64,77,72,78};
            static const int Bairros[]={0,1,2,3,4,5,4,0,3,1,2,6,6,1,2};
            static const TCHAR* Nome[]={TEXT("01_Portal"),TEXT("02_Igreja"),TEXT("03_Casarao"),TEXT("04_Rodoviaria"),TEXT("05_Cruzeiro"),TEXT("06_Praca"),TEXT("07_Serra"),TEXT("08_Placa"),TEXT("09_Terminal"),TEXT("10_Matriz"),TEXT("11_Portao"),TEXT("12_Aerea"),TEXT("13_Coreto"),TEXT("14_Igreja"),TEXT("15_Casarao")};
            int I=Passo/2;
            if(I>=UE_ARRAY_COUNT(De))return Desde>1.2?Fim(true,TEXT("Vistas dos sete locais")):true;
            if(Passo%2==0)
            {
                auto* D=UCRPontos::Dados();
                Olho->SetActorLocationAndRotation(D->Origem(Bairros[I])+De[I]*100,(Para[I]-De[I]).Rotation());
                Olho->GetCameraComponent()->SetFieldOfView(FOV[I]);++Passo;Anterior=Agora;
                P->SetActorLocation(D->Origem(Bairros[I])+FVector(0,0,-9900),false,nullptr,ETeleportType::TeleportPhysics);
            }
            else if(Desde>(I==0?6.:2.85))
            {
                FString Dest=FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Prints")/((Rotulo.IsEmpty()?Parte:Rotulo)+TEXT("_")+Nome[I]+TEXT(".png")));
                FScreenshotRequest::RequestScreenshot(Dest,false,false,false,FIntRect(),true);
                UE_LOG(LogTemp,Display,TEXT("E4_TESTE vista %s"),Nome[I]);++Passo;Anterior=Agora;
            }
            return true;
        }
        if((Parte==TEXT("E3_04")||Parte==TEXT("E4_Roupas")) && F->Fase==ECRFase::Saguao)
        {
            auto* T=P->FindComponentByClass<UCRTrajes>();
            if(!T || !T->Modelo || F->Lista.Num()<30)return true;
            if(!Prova)
            {
                if(F->Restante()>12)return true;
                if(T->Novos<6||T->Catalogo.Num()!=T->Novos+8)return Fim(false,TEXT("Lista incompleta"));
                TSet<FString> Titulos;
                for(auto& Peca:T->Catalogo)if(Peca)Titulos.Add(Peca->Nome.ToString());
                UE_LOG(LogTemp,Display,TEXT("E5 nomes unicos %d"),Titulos.Num());
                if(Titulos.Num()!=T->Catalogo.Num())return Fim(false,TEXT("Nome duplicado"));
                F->Limite+=100.f;
                int Total=0,Base=0;
                TSet<int> IDs;
                for(auto& J:F->Lista)if(J.Estado && J.Estado->GetPawn() && J.Estado->IsABot())
                {
                    auto* Bot=J.Estado->GetPawn()->FindComponentByClass<UCRTrajes>();
                    if(!Bot||!Bot->Modelo||!Bot->Modelo->Ativo||!Bot->Modelo->Ativo->CorpoInteiro)return Fim(false,TEXT("Bot sem novo corpo"));
                    ++Total;Base+=(Bot->Escolha==0);IDs.Add(Bot->Escolha);
                }
                UE_LOG(LogTemp,Display,TEXT("E3_TESTE novos=%d classicos=8 bots=%d base=%d variedade=%d escolha=%d"),T->Novos,Total,Base,IDs.Num(),T->Escolha);
                if(Total!=29||IDs.Num()<2)return Fim(false,TEXT("Bots"));
                T->Menu(1);if(!T->Previa)return Fim(false,TEXT("Sem previa"));
                T->Ver(0);Prova=1;Anterior=Agora;return true;
            }
            if(Prova<=T->Novos*3)
            {
                int I=(Prova-1)/3;int Vista=(Prova-1)%3;
                T->Previa->SetActorRotation(FRotator(0,Vista==0?90:Vista==1?270:119,0));
                if(Desde<(Vista==2?1.12:1.04))return true;
                auto* D=T->Catalogo[I].Get();
                if(!D || T->Previa->Ativo!=D || T->Previa->Corpo->GetSkeletalMeshAsset()!=D->CorpoInteiro)return Fim(false,TEXT("Corpo trocado"));
                FString Id=D->GetName();Id.RemoveFromStart(TEXT("DA_CR_Personagem_"));
                Foto(*FString::Printf(TEXT("%02d_%s_%s"),I,*Id,Vista==0?TEXT("Frente"):Vista==1?TEXT("Costas"):TEXT("Corrida")));
                if(Vista==1)
                {
                    auto* Fonte=NewObject<USkeletalMeshComponent>(T->Previa);
                    Fonte->SetupAttachment(T->Previa->GetRootComponent());
                    Fonte->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr,TEXT("/Game/Characters/Heroes/Mannequin/Meshes/SKM_Manny.SKM_Manny")));
                    Fonte->SetCollisionEnabled(ECollisionEnabled::NoCollision);Fonte->SetVisibility(false,false);
                    Fonte->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
                    Fonte->RegisterComponent();
                    auto* Clip=LoadObject<UAnimSequence>(nullptr,TEXT("/Game/Characters/Heroes/Mannequin/Animations/Locomotion/Unarmed/MM_Unarmed_Jog_Fwd.MM_Unarmed_Jog_Fwd"));
                    Fonte->PlayAnimation(Clip,true);T->Previa->Vestir(D,Fonte);
                }
                if(Vista==2)
                {
                    if(!T->Previa->Corpo->GetAnimInstance())return Fim(false,TEXT("Sem animacao"));
                    T->Selecionar(I);
                    auto* Cap=CastChecked<ACharacter>(P)->GetCapsuleComponent();
                    const float MeiaCapsula=Cap->GetUnscaledCapsuleHalfHeight();
                    UE_LOG(LogTemp,Display,TEXT("E3_TESTE corpo=%s metade=%.1f raio=%.1f olho=%.1f"),*Id,MeiaCapsula,Cap->GetUnscaledCapsuleRadius(),P->BaseEyeHeight);
                    if(I==1&&MeiaCapsula>=89)return Fim(false,TEXT("Capsula"));
                    if(I+1<T->Novos)T->Ver(I+1);
                }
                Prova++;return true;
            }
            if(Prova==T->Novos*3+1)
            {
                for(int I=T->Novos;I<T->Catalogo.Num();I++)
                {
                    T->Ver(I);
                    if(!T->Previa->Ativo || !T->Previa->Ativo->Conjunto)return Fim(false,TEXT("Classico"));
                }
                T->Ver(1);
                if(!T->Equipar()||T->Escolha!=1)return Fim(false,TEXT("SaveGame"));
                Prova++;Anterior=Agora;return true;
            }
            if(Desde>1.5)return Fim(true,TEXT("Guarda-Roupa, bots e SaveGame"));
            return true;
        }
        if(!Passo && Parte==TEXT("D") && F->Fase==ECRFase::Saguao && F->Limite>0)
        {
            auto* T=P->FindComponentByClass<UCRTrajes>();
            if(!T||!IsValid(T->Modelo))
            {
                if(F->Restante()<8)return Fim(false,TEXT("Sem Character Part"));
                return true;
            }
            if(!Prova)
            {
                if(F->Lista.Num()<30||F->Restante()>12.f)return true;
                F->Limite+=16.f;
                T->Menu(1);
                if(!T->Previa)return Fim(false,TEXT("Sem previa"));
                for(int I=0;I<8;I++)
                {
                    T->Ver(I);auto* D=T->Catalogo[I].Get();
                    if(!D||D->Pecas.Num()!=5||!D->Conjunto||T->Previa->Ativo!=D||D->Corpo->GetSkeleton()!=D->Conjunto->GetSkeleton())return Fim(false,TEXT("Traje invalido"));
                }
                UE_LOG(LogTemp,Display,TEXT("CR_ROUPA 8 esqueletos e 40 campos de pecas"));
                T->Ver(0);Prova=1;Anterior=Agora;return true;
            }
            if(Prova==1&&Desde>1.2){Foto(TEXT("08_GuardaRoupa"));Prova++;return true;}
            if(Prova==2&&Desde>.65){T->Ver(1);Prova=50;Anterior=Agora;return true;}
            if(Prova>=50&&Prova<=59)
            {
                if(Desde<.7)return true;
                const int Outros[]={1,2,3,5,6};
                int I=(Prova-50)/2;
                if(Prova%2==0){Foto(*FString::Printf(TEXT("14_Traje_%02d"),Outros[I]));Prova++;return true;}
                if(I<4){T->Ver(Outros[I+1]);Prova++;}else {T->Ver(4);Prova=3;}
                Anterior=Agora;return true;
            }
            if(Prova==3&&Desde>.8){Foto(TEXT("09_Baiana"));Prova++;return true;}
            if(Prova==4&&Desde>.65){T->Ver(7);Prova++;Anterior=Agora;return true;}
            if(Prova==5&&Desde>.75){Foto(TEXT("10_Prata"));Prova++;return true;}
            if(Prova==6&&Desde>.65)
            {
                if(!T->Equipar()||T->Escolha!=7 || T->Modelo->Ativo!=T->Catalogo[7])return Fim(false,TEXT("Equipar ou SaveGame"));
                T->Menu(2);Prova++;Anterior=Agora;return true;
            }
            if(Prova==7&&Desde>.6){Foto(TEXT("11_Gestos"));Prova++;return true;}
            if(Prova==8&&Desde>.55){T->Fechar();T->PedirGesto(1);Prova++;Anterior=Agora;return true;}
            if(Prova==9&&Desde>.65){if(T->Modelo->Acao!=1)return Fim(false,TEXT("Comemorar"));Foto(TEXT("12_Festa"));Prova++;return true;}
            if(Prova==10&&Desde>.75){T->PedirGesto(2);Prova++;Anterior=Agora;return true;}
            if(Prova==11&&Desde>.65){if(T->Modelo->Acao!=2)return Fim(false,TEXT("Forro"));Foto(TEXT("13_Forro"));Prova++;return true;}
            if(Prova<12 || Desde<.65)return true;
            if(F->Lista.Num()==30 && F->Restante()<=8)
            {
                int Vestidos=0;TSet<uint8> Diferentes;
                for(auto& J:F->Lista)if(J.Estado&&J.Estado->GetPawn())
                    if(auto* Traje=J.Estado->GetPawn()->FindComponentByClass<UCRTrajes>())
                        if(IsValid(Traje->Modelo)&&Traje->Modelo->Ativo){Vestidos++;Diferentes.Add(Traje->Escolha);}
                UE_LOG(LogTemp,Display,TEXT("CR_ROUPA equipar save emotes OK modelos=%d variedade=%d"),Vestidos,Diferentes.Num());
                if(Vestidos!=30||Diferentes.Num()<2)return Fim(false,TEXT("Modelos"));
            }
        }
        if(Pontos&&!Passo&&F->Lista.Num()==30&&F->Fase==ECRFase::Saguao&&Prova==0)
        {
            auto* D=UCRPontos::Dados();if(!D||!D->Carta)return Fim(false,TEXT("DA ausente"));
            static const FVector Entradas[]={{0,11,.0},{0,3,.82},{-10.6,3,.32},{.91,4,.15},{0,6,54},{1,6,0}};
            for(int Id:{1,2,3})
            {
                FVector A=D->Origem(Id)+Entradas[Id]*100+FVector(0,0,100);
                FVector B1=A-FVector(0,690,0);
                FHitResult H1;
                bool Livre=!W->SweepSingleByObjectType(H1,A,B1,FQuat::Identity,FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionShape::MakeCapsule(37.f,84.f));
                UE_LOG(LogTemp,Display,TEXT("E4_TESTE entrada %d livre=%d obstaculo=%s"),Id,Livre,*GetNameSafe(H1.GetComponent()));
                if(!Livre)return Fim(false,TEXT("Entrada bloqueada"));
                if(Id==3)
                {
                    FVector Desvio(-182,0,0);
                    if(W->SweepSingleByObjectType(H1,A+Desvio,B1+Desvio,FQuat::Identity,FCollisionObjectQueryParams(ECC_WorldStatic),FCollisionShape::MakeCapsule(37.f,84.f)))
                        return Fim(false,TEXT("Outro acesso do terminal"));
                    UE_LOG(LogTemp,Display,TEXT("E4_TESTE passagem bilateral no terminal livre"));
                }
            }
            Prova=-5;
        }
        if(!Passo && F->Lista.Num()==30 && F->Fase==ECRFase::Saguao && F->Restante()<=8)
        {
            int Bots=0;
            for(auto& I:F->Lista) if(I.Estado && I.Estado->IsABot()) ++Bots;
            if(Bots!=29) return Fim(false,TEXT("Quantidade de bots"));
            if(Parte==TEXT("C") || Parte==TEXT("D") || Parte==TEXT("E3_05")||Pontos)
            {
                int Qt=0;
                for(auto& J:F->Lista)if(J.Estado)
                    if(auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(J.Estado.Get()))
                    {
                        ASC->AddLooseGameplayTag(FGameplayTag::RequestGameplayTag(TEXT("Gameplay.DamageImmunity")));
                        ++Qt;
                    }
                UE_LOG(LogTemp,Display,TEXT("CR_R2 apenas ensaio de carga com imunidade para %d"),Qt);
            }
            if(Pontos)Prova=0;
            Foto(TEXT("00_Saguao")); ++Passo;
            if((Rotulo.StartsWith(TEXT("E51_"))||Rotulo.StartsWith(TEXT("E52_")))&&AlturaHUD!=1080)
            {
                if(View->GetSizeXY()!=Resolucao)return Fim(false,TEXT("Dimensões incorretas"));
                return Fim(true,TEXT("Escala do HUD"));
            }
        }
        if(!V) return true;
        if(Passo==1 && V->Estado==ECRVoo::Bordo && V->Aviao && V->Aviao->Progresso()<.02)
        {
            auto* Nave=V->Aviao.Get();
            ACRAviao::Rota(0,0,F->Config->AlturaAviao*100,Nave->Inicio,Nave->Fim);
            Nave->Duracao=1860.f/F->Config->VelocidadeAviao;
            if(Pontos){Nave->Inicio.X=-96400;Nave->Fim.X=96400;Nave->Inicio.Y=Nave->Fim.Y=-6300;Nave->Duracao=1928.f/F->Config->VelocidadeAviao;PC->SetControlRotation(FRotator(0,0,0));}
            V->Rumo=0;
        }
        if(Passo==1 && V->Estado==ECRVoo::Bordo && V->Aviao && V->Aviao->Progresso()>.15)
        {
            Vida=H->GetHealth();
            if(FParse::Param(FCommandLine::Get(),TEXT("CRPerfil5")))
            {
                PC->ConsoleCommand(TEXT("stat unit"));PC->ConsoleCommand(TEXT("stat gpu"));PC->ConsoleCommand(TEXT("stat RHI"));
                Registrar(TEXT("Inicio"),F->Vivos);
            }
            Foto(TEXT("01_Aviao")); ++Passo;
        }
        else if(Pontos&&Passo==2&&Prova==0&&F->Painel&&Desde>.44)
        {
            F->Painel->AbrirMapa(true);++Prova;Anterior=Agora;
        }
        else if(Pontos&&Passo==2&&Prova==1&&Desde>.53)
        {
            F->Painel->Marcar(FVector2D(.356,.26));Foto(TEXT("01_Mapa"));++Prova;
        }
        else if(Pontos&&Passo==2&&Prova==2&&Desde>.57)
        {
            if(!F->Painel->Aberto||!F->Painel->Marcado)return Fim(false,TEXT("Mapa M"));
            Foto(TEXT("01_Marcado"));F->Painel->AbrirMapa(false);++Prova;
        }
        else if(Passo==2 && (!Pontos||Prova==3)&& V->Estado==ECRVoo::Bordo && V->Aviao && V->Aviao->Progresso()>.31)
        {
            if(Trecho)Registrar(TEXT("Aviao"),F->Vivos);
            V->ServerSalto(false); ++Passo; Anterior=Agora;
        }
        else if(Passo==3 && V->Estado==ECRVoo::Livre && Desde>1.3)
        {
            Foto(TEXT("02_Salto")); ++Passo;
        }
        else if(Passo==4 && V->Estado==ECRVoo::Aberto)
        {
            UE_LOG(LogTemp,Display,TEXT("CR_R2 abertura auto=%d altura=%.2f m"),V->bAutomatico,V->Altura/100);
            if(!V->bAutomatico || V->Altura>F->Config->AbrirAcima*100+20 || V->Altura<(F->Config->AbrirAcima-22)*100) return Fim(false,TEXT("Abertura"));
            Anterior=Agora; ++Passo;
        }
        else if(Passo==5 && Desde>2)
        {
            Foto(TEXT("03_Paraquedas")); ++Passo;
        }
        else if(Passo==6 && V->Estado==ECRVoo::Solo)
        {
            UE_LOG(LogTemp,Display,TEXT("CR_R2 pouso vida=%.1f/%.1f local=%s"),H->GetHealth(),Vida,*P->GetActorLocation().ToCompactString());
            if(H->GetHealth()<Vida) return Fim(false,TEXT("Dano no pouso"));
            Anterior=Agora; ++Passo;
        }
        else if(Passo==7 && Desde>1.2)
        {
            Foto(TEXT("04_Pouso")); ++Passo;
        }
        else if(Passo==8 && Desde>2)
        {
            FHitResult Hit;
            const FVector Base=Pontos?UCRPontos::Dados()->Origem(5)+FVector(1100,2450,0):FVector(1250,-1750,0);
            if(!W->LineTraceSingleByObjectType(Hit,Base+FVector(0,0,30000),Base-FVector(0,0,100000),FCollisionObjectQueryParams(ECC_WorldStatic))) return true;
            UE_LOG(LogTemp,Display,TEXT("CR_R2 piso %s %s"),*GetNameSafe(Hit.GetActor()),*Hit.ImpactPoint.ToCompactString());
            P->SetActorLocation(Hit.ImpactPoint+FVector(0,0,112),false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(Pontos?FRotator(-12,-111,0):FRotator(-14,35,0)); Anterior=Agora; ++Passo;
        }
        else if(Pontos&&Passo==9&&Desde>.72&&Prova==3)
        {
            Foto(TEXT("04_Minimapa"));++Prova;
        }
        else if(Passo==9 && Desde>6)
        {
            if(Trecho)Registrar(TEXT("SaltoPousoPraca"),F->Vivos);
            Foto(TEXT("05_Centro")); ++Passo;
        }
        else if(Passo==10 && Desde>1.5)
        {
            Inicio=Agora; Frame=GFrameCounter; ++Passo;
        }
        else if(Passo==31 && Desde>1.3)
        {
            if(!CRAmb::ConferirPorta(W,P,false))return Fim(false,TEXT("Porta fechada"));
            Foto(TEXT("07_Entrada"));++Passo;
        }
        else if(Passo==32 && Desde>1.4)return Fim(true,TEXT("Centro e porta"));
        else if(Passo==11)
        {
            FRHIMemoryStats Mem;
            RHIGetMemoryStats(Mem);
            Pico=FMath::Max(Pico,Mem.UsedLocal);
            if(Pontos)
            {
                GT+=FPlatformTime::ToMilliseconds(GGameThreadTime);
                RT+=FPlatformTime::ToMilliseconds(GRenderThreadTime);
                ++FramesTeste;
            }
            if(Agora-Inicio<10.) return true;
            if(Tempos.Num())
            {
                Tempos.Sort();
                UE_LOG(LogTemp,Display,TEXT("E5 quadros=%d minimo=%.2f p1=%.2f"),Tempos.Num(),1./Pior,1./Tempos[int(.99*(Tempos.Num()-1))]);
            }
            if(Pontos&&GEngine)UE_LOG(LogTemp,Display,TEXT("E5 teto=%.2f"),GEngine->GetMaxTickRate(1.f/60.f));
            if(Pontos)UE_LOG(LogTemp,Display,TEXT("CR_E4 medias jogo=%.3fms render=%.3fms"),GT/FramesTeste,RT/FramesTeste);
            auto* Pool=IConsoleManager::Get().FindConsoleVariable(TEXT("r.Streaming.PoolSize"));
            auto* Percent=IConsoleManager::Get().FindConsoleVariable(TEXT("r.ScreenPercentage"));
            auto Tamanho=W->GetGameViewport()->Viewport->GetSizeXY();
            UE_LOG(LogTemp,Display,TEXT("CR_R2 MEDIDA %s %dx%d frames=%lld segundos=%.2f fps=%.2f picoMiB=%.1f orcamentoMiB=%.1f pool=%d tela=%.1f vivos=%d centro=%s"),
                *Parte,Tamanho.X,Tamanho.Y,(long long)(GFrameCounter-Frame),Agora-Inicio,(GFrameCounter-Frame)/(Agora-Inicio),Pico/1048576.,Mem.BudgetLocal/1048576.,Pool?Pool->GetInt():-1,Percent?Percent->GetFloat():-1.f,F->Vivos,*P->GetActorLocation().ToCompactString());
            if(!Trecho){PC->ConsoleCommand(TEXT("stat RHI"));}
            Anterior=Agora; ++Passo;
        }
        else if(Passo==12 && Desde>1)
        {
            Foto(TEXT("06_RHI")); ++Passo;
            if(Trecho && Z)
            {
                Registrar(TEXT("Praca"),F->Vivos);
                P->SetActorLocation(UCRPontos::Dados()->Origem(2)+FVector(0,-270,128),false,nullptr,ETeleportType::TeleportPhysics);
                PC->SetControlRotation(FRotator(-9,95,0));Passo=41;Anterior=Agora;
            }
        }
        else if(Passo==41&&Desde>4)
        {
            Registrar(TEXT("Casarao"),F->Vivos);Foto(TEXT("Interior"));
            P->SetActorLocation(UCRPontos::Dados()->Origem(5)+FVector(1100,2450,113),false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(FRotator(-10,-111,0));
            AntDe=Z->De;AntPara=Z->Para;AntInicio=Z->Inicio;AntFim=Z->Fim;
            Z->De.Centro=Z->Para.Centro=FVector2D(P->GetActorLocation());Z->De.Raio=Z->Para.Raio=2500;
            Z->Inicio=Z->Agora()+120;Z->Fim=Z->Inicio+20;
            ++Passo;Anterior=Agora;
        }
        else if(Passo==42&&Desde>4)
        {
            Registrar(TEXT("Final30"),F->Vivos);Foto(TEXT("Final30"));
            Z->De=AntDe;Z->Para=AntPara;Z->Inicio=AntInicio;Z->Fim=AntFim;
            PC->ConsoleCommand(TEXT("stat unit"));PC->ConsoleCommand(TEXT("stat gpu"));++Passo;Anterior=Agora;
        }
        else if(Passo==43&&Desde>1)
        {
            PC->ConsoleCommand(TEXT("viewmode shadercomplexity"));++Passo;Anterior=Agora;
        }
        else if(Passo==44&&Desde>2)
        {
            Foto(TEXT("Complexidade"));++Passo;Anterior=Agora;
        }
        else if(Passo==45&&Desde>1)
        {
            PC->ConsoleCommand(TEXT("viewmode quadoverdraw"));++Passo;Anterior=Agora;
        }
        else if(Passo==46&&Desde>2)
        {
            Foto(TEXT("Sobreposicao"));++Passo;Anterior=Agora;
        }
        else if(Passo==47&&Desde>1)
        {
            PC->ConsoleCommand(TEXT("viewmode lit"));Passo=13;Anterior=Agora;
        }
        else if(Passo==13 && Desde>1)
        {
            PC->ConsoleCommand(TEXT("stat RHI"));
            if(Rotulo.StartsWith(TEXT("E51_Medir"))||Rotulo.StartsWith(TEXT("E52_Medir"))||Rotulo.StartsWith(TEXT("E6_Medir")))return Fim(true,TEXT("FPS do HUD"));
            if(Parte==TEXT("C") || Parte==TEXT("D"))
            {
                if(F->Vivos!=30)return Fim(false,TEXT("Amostra sem 30 vivos"));
                if(!CRAmb::ConferirPorta(W,P,true))return Fim(false,TEXT("Porta ausente"));
                Passo=31;Anterior=Agora;return true;
            }
            if(Parte==TEXT("E3_05")||Pontos)
            {
                if(F->Vivos!=30)return Fim(false,TEXT("30 vivos"));
                int Qt=0;
                for(auto& J:F->Lista)if(J.Estado)
                    if(auto* ASC=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(J.Estado.Get()))
                    {
                        ASC->RemoveLooseGameplayTag(FGameplayTag::RequestGameplayTag(TEXT("Gameplay.DamageImmunity")));
                        ++Qt;
                    }
                UE_LOG(LogTemp,Display,TEXT("E3_TESTE dano restaurado em %d"),Qt);
            }
            if(Parte!=TEXT("A") && Parte!=TEXT("Final") && Parte!=TEXT("E3_05") && !Pontos) return Fim(true,TEXT("Amostra de 10 segundos"));
            ++Passo;
        }
        else if(Pontos&&Passo==15&&Prova==4&&F->Loot&&Desde>1.3)
        {
            auto* L=F->Loot.Get();
            for(int I=0;I<L->Pontos.Num();++I)if(L->Disponivel(I)&&L->Pontos[I].Tipo==ECRItem::Municao)
            {
                P->SetActorLocation(L->Pontos[I].Local+FVector(0,0,95),false,nullptr,ETeleportType::TeleportPhysics);
                ++Prova;Anterior=Agora;break;
            }
        }
        else if((Passo==14||Passo==15) && Desde>1.4 && F->Loot)
        {
            auto* L=F->Loot.Get();
            int Id=-1;
            double Dist=1.e15;
            for(int I=0;I<L->Pontos.Num();I++)
            {
                auto& Q=L->Pontos[I];
                if((Passo==14?Q.Tipo>ECRItem::Escopeta:Q.Tipo!=ECRItem::Kit) || !L->Disponivel(I)||Tentados.Contains(I)) continue;
                double D=Q.Local.SizeSquared2D();
                if(D<Dist && L->Ajustar(I))
                {
                    FVector LocalItem=Q.Local;
                    FHitResult Obstrucao;
                    if(W->LineTraceSingleByObjectType(Obstrucao,LocalItem+FVector(0,0,98),LocalItem+FVector(0,0,18),FCollisionObjectQueryParams(ECC_WorldStatic)))continue;
                    Dist=D;Id=I;
                }
            }
            if(Id<0)return Fim(false,TEXT("Item ausente"));
            int Antes=Passo==14?B->Armas():B->Kits;
            P->SetActorLocation(L->Pontos[Id].Local+FVector(0,0,98),false,nullptr,ETeleportType::TeleportPhysics);
            if(Pontos&&Passo==15)
            {
                if(AntesAuto<0)
                {
                    AntesAuto=Antes;Anterior=Agora;
                    UE_LOG(LogTemp,Display,TEXT("E4_TESTE kit automatico inicial=%d"),AntesAuto);
                    return true;
                }
                Antes=AntesAuto;
            }
            else B->ServerInteragir(false);
            if((Passo==14?B->Armas():B->Kits)<=Antes)
            {
                Tentados.Add(Id);Anterior=Agora;
                UE_LOG(LogTemp,Display,TEXT("CR_R2 manter verificacao da coleta, outro ponto apos %d"),Id);
                if(++Repeticoes>7)return Fim(false,TEXT("Coleta no piso"));
                return true;
            }
            Repeticoes=0;Tentados.Reset();
            UE_LOG(LogTemp,Display,TEXT("CR_R2 coleta id=%d armas=%d kits=%d"),Id,B->Armas(),B->Kits);
            Foto(Passo==14?TEXT("07_Coleta"):TEXT("08_Kit")); ++Passo;
            if(Pontos&&Passo==16)
            {
                // Desacopla a prova de dano da disputa pelo item. Usa terreno com piso e sem bot próximo.
                for(int I=0;I<8;++I)
                {
                    FVector XY=FRotator(0,45*I,0).Vector()*63100.;
                    bool Livre=true;
                    for(const auto& J:F->Lista)if(J.Estado&&J.Estado->IsABot()&&J.Estado->GetPawn()&&
                        FVector::DistSquared2D(J.Estado->GetPawn()->GetActorLocation(),XY)<FMath::Square(12800.))Livre=false;
                    FHitResult Hit;
                    if(Livre && W->LineTraceSingleByObjectType(Hit,XY+FVector(0,0,12000),XY-FVector(0,0,300),FCollisionObjectQueryParams(ECC_WorldStatic))&&Hit.ImpactPoint.Z<30)
                    {
                        P->SetActorLocation(Hit.ImpactPoint+FVector(0,0,111),false,nullptr,ETeleportType::TeleportPhysics);break;
                    }
                }
            }
        }
        else if(Passo==16 && Desde>2 && Z && F->Fase==ECRFase::Combate)
        {
            if((Rotulo.StartsWith(TEXT("E51_"))||Rotulo.StartsWith(TEXT("E52_"))))
            {
                Foto(TEXT("Combate"));
                for(auto Tipo:{ECRItem::Rifle,ECRItem::Pistola,ECRItem::Escopeta})
                    if(B->Armas()<3)B->Guardar(FCRItem{Tipo});
                if(!B->bColete)B->Guardar(FCRItem{ECRItem::Colete});
                auto* Barra=CRBolsa::Barra(PC);
                if(!Barra||B->Armas()<2||!B->bColete)return Fim(false,TEXT("Itens do HUD"));
                int32 Escolha=Barra->GetActiveSlotIndex()==0?1:0;
                Barra->ProcessEvent(Barra->FindFunctionChecked(TEXT("SetActiveSlotIndex")),&Escolha);
                if(Barra->GetActiveSlotIndex()!=Escolha)return Fim(false,TEXT("Troca de slot"));
                UE_LOG(LogTemp,Display,TEXT("E51 itens=%d ativo=%d colete=%d kits=%d"),B->Armas(),Escolha,B->bColete,B->Kits);
            }
            Vida=H->GetHealth();
            Z->De=Z->Atual(); Z->Para.Centro=FVector2D(6000,0)+FVector2D(P->GetActorLocation());
            Z->Para.Raio=4700; Z->Inicio=Z->Agora(); Z->Fim=Z->Inicio+4;
            UE_LOG(LogTemp,Display,TEXT("E5 teste zona etapa=%d vida=%.1f"),Z->Etapa,Vida);
            ++Passo;
        }
        else if(Passo==17 && Z && Z->Atual().Raio<=4701 && H->GetHealth()<Vida)
        {
            UE_LOG(LogTemp,Display,TEXT("CR_R2 zona %.1f para %.1f"),Vida,H->GetHealth());
            Foto(TEXT("09_Zona"));
            Z->De.Centro=Z->Para.Centro=FVector2D(P->GetActorLocation());
            ++Passo;
            if((Rotulo.StartsWith(TEXT("E51_"))||Rotulo.StartsWith(TEXT("E52_"))))
            {
                TesteKits=B->Kits;TesteVida=H->GetHealth();B->ServerInteragir(true);
                Passo=61;Anterior=Agora;
            }
        }
        else if(Passo==61&&Desde>1.5)
        {
            UE_LOG(LogTemp,Display,TEXT("E51 kit=%d para %d vida=%.1f para %.1f"),TesteKits,B->Kits,TesteVida,H->GetHealth());
            if(B->Kits!=TesteKits-1||H->GetHealth()<=TesteVida)return Fim(false,TEXT("Kit"));
            Foto(TEXT("Itens"));Passo=18;
        }
        else if(Passo==18 && Desde>1.6)
        {
            for(auto& I:F->Lista) if(!I.Lugar && I.Estado && I.Estado->IsABot() && I.Estado->GetPawn())
            {
                auto* A=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(PC->PlayerState);
                auto* D=UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(I.Estado);
                if(!A||!D) continue;
                auto Spec=A->MakeOutgoingSpec(ULyraGameData::Get().DamageGameplayEffect_SetByCaller.LoadSynchronous(),1,A->MakeEffectContext());
                if(!Spec.IsValid()) continue;
                Spec.Data->SetSetByCallerMagnitude(LyraGameplayTags::SetByCaller_Damage,1000);
                Alvo=I.Estado;A->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(),D);
                ++Passo;break;
            }
        }
        else if(Passo==19 && Desde>2.32 && Alvo.IsValid() && F->Posicao(Alvo.Get())>1)
        {
            Foto(TEXT("10_Eliminacao"));++Passo;
        }
        else if(Passo==20 && Desde>1.8)
        {
            for(auto& I:F->Lista) if(!I.Lugar && I.Estado && I.Estado->IsABot() && I.Estado->GetPawn())
                if(auto* Hp=I.Estado->GetPawn()->FindComponentByClass<ULyraHealthComponent>())Hp->DamageSelfDestruct();
            ++Passo;
        }
        else if(Passo==21 && F->Fase==ECRFase::Fim && F->Posicao(PC->PlayerState)==1 && F->Restante()<8)
        {
            Foto(TEXT("11_Vitoria"));++Passo;
        }
        else if(Passo==22 && Desde>2) return Fim(true,Jogo?TEXT("Fluxo completo em jogo com 29 bots"):TEXT("Fluxo completo em PIE com 29 bots"));
        return true;
    }
};
void Registrar()
{
    auto Ensaio=MakeShared<FEnsaio>();
    if(!FParse::Value(FCommandLine::Get(),TEXT("CRRealismo="),Ensaio->Parte)) return;
    FParse::Value(FCommandLine::Get(),TEXT("E5Rotulo="),Ensaio->Rotulo);
    FCoreDelegates::OnEndFrame.AddLambda([Ensaio](){Ensaio->Quadro();});
    FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([Ensaio](float D){return Ensaio->Tick(D);}),Ensaio->Rotulo==TEXT("E6_Integrado")?0.f:0.08f);
}
}
#endif

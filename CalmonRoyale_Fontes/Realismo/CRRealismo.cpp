#if WITH_EDITOR
#include "CRFluxoPartidaComponent.h"
#include "CRVoo.h"
#include "CRLoot.h"
#include "CRZona.h"
#include "CRPainel.h"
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
    FString Parte;
    int Passo=0;
    int Prova=0;
    double T0=0, Inicio=0, Anterior=0;
    uint64 Frame=0, Pico=0;
    float Vida=0;
    bool Saindo=false;
    TWeakObjectPtr<APlayerState> Alvo;
    bool Fim(bool Ok,const TCHAR* Msg)
    {
        UE_LOG(LogTemp,Display,TEXT("CR_R2 %s parte=%s passo=%d %s"),Ok?TEXT("PASS"):TEXT("FAIL"),*Parte,Passo,Msg);
        if(GEditor->IsPlaySessionInProgress()) GEditor->RequestEndPlayMap();
        Saindo=true;
        return true;
    }
    void Foto(const TCHAR* Nome)
    {
        FString Dest=FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("CalmonRoyale_Fontes/Prints")/(Parte+TEXT("_")+Nome+TEXT(".png")));
        bool Salvo=false;
        for(const auto& C:GEngine->GetWorldContexts())
        {
            if(C.WorldType!=EWorldType::PIE||!C.World()||!C.World()->GetGameViewport())continue;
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
        if (!GIsRunning || !GEditor) return true;
        if (Saindo)
        {
            if (GEditor->IsPlaySessionInProgress()) return true;
            FPlatformMisc::RequestExit(false);
            return false;
        }
        const double Agora=FPlatformTime::Seconds();
        if (!T0)
        {
            UWorld* M=GEditor->GetEditorWorldContext().World();
            if(!M || !M->GetMapName().Contains(TEXT("L_MiguelCalmon"))) return Fim(false,TEXT("Mapa incorreto"));
            T0=Agora;
            if(Parte==TEXT("Grade")) return Fim(Importar(TEXT("Feira.json"),TEXT("Voo"),false) && Grade(M),TEXT("HLOD e modelos"));
            if(Parte==TEXT("Pacote"))return Fim(Importar(TEXT("Feira.json"),TEXT("Voo"),false),TEXT("Modelos"));
            if(Parte==TEXT("MontarB"))return Fim(CRCidade::Montar(M),TEXT("Cidade V2"));
            if(Parte==TEXT("B") && !FPaths::FileExists(FPaths::ProjectDir()/TEXT("Plugins/GameFeatures/CalmonRoyale/Content/Cidade/V2/PCG_Caatinga.uasset")) && !CRCidade::PontosPCG())return Fim(false,TEXT("PCG"));
            if(Parte==TEXT("MontarC"))return Fim(Importar(TEXT("Sertao.json"),TEXT("Kit"),true) && CRCidade::Arte(M),TEXT("Kit de rua"));
            if(Parte==TEXT("MontarD"))return Fim(CRModa::Montar(),TEXT("Trajes"));
            Texturas();
            auto* A=NewObject<ULevelEditorPlaySettings>();
            A->SetPlayNetMode(Parte==TEXT("RedeD")?PIE_ListenServer:PIE_Standalone);
            A->SetPlayNumberOfClients(Parte==TEXT("RedeD")?2:1);
            A->SetRunUnderOneProcess(true);
            A->NewWindowWidth=1920; A->NewWindowHeight=1112;
            A->SetClientWindowSize(FIntPoint(1920,1112));
            if(Parte==TEXT("RedeD")){A->NewWindowWidth=800;A->NewWindowHeight=520;A->SetClientWindowSize(FIntPoint(800,520));}
            FRequestPlaySessionParams P;
            P.EditorPlaySettings=A;
            P.bAllowOnlineSubsystem=false;
            GEditor->RequestPlaySession(P);
            UE_LOG(LogTemp,Display,TEXT("CR_R2 PIE solicitado %s"),*Parte);
            return true;
        }
        if(Agora-T0>390) return Fim(false,TEXT("Tempo esgotado"));
        if(Parte==TEXT("RedeD"))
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
                UE_LOG(LogTemp,Display,TEXT("CR_ROUPA Rede duas escolhas enviadas"));
                return true;
            }
            if(Agora-Anterior>16)return Fim(false,TEXT("Replica ausente"));
            if(R1->Escolha==4&&R2->Escolha==2&&R1->Modelo->Ativo==R1->Catalogo[4]&&R2->Modelo->Ativo==R2->Catalogo[2])
            {
                UE_LOG(LogTemp,Display,TEXT("CR_ROUPA cliente recebeu %s e servidor recebeu %s"),*R2->Modelo->Ativo->Nome.ToString(),*R1->Modelo->Ativo->Nome.ToString());
                return Fim(true,TEXT("Skins em dois mundos"));
            }
            return true;
        }
        UWorld* W=nullptr;
        for(const auto& C:GEngine->GetWorldContexts())
            if(C.WorldType==EWorldType::PIE && C.World() && C.World()->GetGameState()) W=C.World();
        if(!W || !W->GetGameViewport() || !W->GetGameViewport()->Viewport) return true;
        auto* View=W->GetGameViewport()->Viewport;
        if(View->GetSizeXY().X>0 && View->GetSizeXY()!=FIntPoint(1920,1080))View->SetFixedViewportSize(1920,1080);
        auto* F=W->GetGameState()->FindComponentByClass<UCRFluxoPartidaComponent>();
        auto* PC=W->GetFirstPlayerController();
        APawn* P=PC?PC->GetPawn():nullptr;
        if(!F||!P||!PC->PlayerState||!F->Config) return true;
        auto* V=P->FindComponentByClass<UCRVooComponent>();
        auto* H=P->FindComponentByClass<ULyraHealthComponent>();
        auto* B=PC->FindComponentByClass<UCRBolsaComponent>();
        auto* Z=F->Zona.Get();
        if(!H||!B) return true;
        const double Desde=Agora-Anterior;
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
        if(!Passo && F->Lista.Num()==30 && F->Fase==ECRFase::Saguao && F->Restante()<=8)
        {
            int Bots=0;
            for(auto& I:F->Lista) if(I.Estado && I.Estado->IsABot()) ++Bots;
            if(Bots!=29) return Fim(false,TEXT("Quantidade de bots"));
            if(Parte==TEXT("C") || Parte==TEXT("D"))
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
            Foto(TEXT("00_Saguao")); ++Passo;
        }
        if(!V) return true;
        if(Passo==1 && V->Estado==ECRVoo::Bordo && V->Aviao && V->Aviao->Progresso()<.02)
        {
            auto* Nave=V->Aviao.Get();
            ACRAviao::Rota(0,0,F->Config->AlturaAviao*100,Nave->Inicio,Nave->Fim);
            Nave->Duracao=1860.f/F->Config->VelocidadeAviao;
            V->Rumo=0;
        }
        if(Passo==1 && V->Estado==ECRVoo::Bordo && V->Aviao && V->Aviao->Progresso()>.15)
        {
            Vida=H->GetHealth();
            Foto(TEXT("01_Aviao")); ++Passo;
        }
        else if(Passo==2 && V->Estado==ECRVoo::Bordo && V->Aviao && V->Aviao->Progresso()>.31)
        {
            V->ServerSalto(false); ++Passo; Anterior=Agora;
        }
        else if(Passo==3 && V->Estado==ECRVoo::Livre && Desde>1.3)
        {
            Foto(TEXT("02_Salto")); ++Passo;
        }
        else if(Passo==4 && V->Estado==ECRVoo::Aberto)
        {
            UE_LOG(LogTemp,Display,TEXT("CR_R2 abertura auto=%d altura=%.2f m"),V->bAutomatico,V->Altura/100);
            if(!V->bAutomatico || V->Altura>12010 || V->Altura<9500) return Fim(false,TEXT("Abertura"));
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
            if(!W->LineTraceSingleByObjectType(Hit,FVector(1250,-1750,30000),FVector(1250,-1750,-100000),FCollisionObjectQueryParams(ECC_WorldStatic))) return true;
            UE_LOG(LogTemp,Display,TEXT("CR_R2 piso %s %s"),*GetNameSafe(Hit.GetActor()),*Hit.ImpactPoint.ToCompactString());
            P->SetActorLocation(Hit.ImpactPoint+FVector(0,0,112),false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(FRotator(-14,35,0)); Anterior=Agora; ++Passo;
        }
        else if(Passo==9 && Desde>6)
        {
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
            if(Agora-Inicio<10.) return true;
            auto* Pool=IConsoleManager::Get().FindConsoleVariable(TEXT("r.Streaming.PoolSize"));
            auto* Percent=IConsoleManager::Get().FindConsoleVariable(TEXT("r.ScreenPercentage"));
            auto Tamanho=W->GetGameViewport()->Viewport->GetSizeXY();
            UE_LOG(LogTemp,Display,TEXT("CR_R2 MEDIDA %s %dx%d frames=%lld segundos=%.2f fps=%.2f picoMiB=%.1f orcamentoMiB=%.1f pool=%d tela=%.1f vivos=%d centro=%s"),
                *Parte,Tamanho.X,Tamanho.Y,(long long)(GFrameCounter-Frame),Agora-Inicio,(GFrameCounter-Frame)/(Agora-Inicio),Pico/1048576.,Mem.BudgetLocal/1048576.,Pool?Pool->GetInt():-1,Percent?Percent->GetFloat():-1.f,F->Vivos,*P->GetActorLocation().ToCompactString());
            PC->ConsoleCommand(TEXT("stat RHI")); Anterior=Agora; ++Passo;
        }
        else if(Passo==12 && Desde>1)
        {
            Foto(TEXT("06_RHI")); ++Passo;
        }
        else if(Passo==13 && Desde>1)
        {
            PC->ConsoleCommand(TEXT("stat RHI"));
            if(Parte==TEXT("C") || Parte==TEXT("D"))
            {
                if(F->Vivos!=30)return Fim(false,TEXT("Amostra sem 30 vivos"));
                if(!CRAmb::ConferirPorta(W,P,true))return Fim(false,TEXT("Porta ausente"));
                Passo=31;Anterior=Agora;return true;
            }
            if(Parte!=TEXT("A") && Parte!=TEXT("Final")) return Fim(true,TEXT("Amostra de 10 segundos"));
            ++Passo;
        }
        else if((Passo==14||Passo==15) && Desde>1.4 && F->Loot)
        {
            auto* L=F->Loot.Get();
            int Id=-1;
            double Dist=1.e15;
            for(int I=0;I<L->Pontos.Num();I++)
            {
                auto& Q=L->Pontos[I];
                if((Passo==14?Q.Tipo>ECRItem::Escopeta:Q.Tipo!=ECRItem::Kit) || !L->Disponivel(I)) continue;
                double D=Q.Local.SizeSquared2D();
                if(D<Dist && L->Ajustar(I)){Dist=D;Id=I;}
            }
            if(Id<0)return Fim(false,TEXT("Item ausente"));
            int Antes=Passo==14?B->Armas():B->Kits;
            P->SetActorLocation(L->Pontos[Id].Local+FVector(0,0,98),false,nullptr,ETeleportType::TeleportPhysics);
            B->ServerInteragir(false);
            if((Passo==14?B->Armas():B->Kits)<=Antes) return Fim(false,TEXT("Coleta no piso"));
            UE_LOG(LogTemp,Display,TEXT("CR_R2 coleta id=%d armas=%d kits=%d"),Id,B->Armas(),B->Kits);
            Foto(Passo==14?TEXT("07_Coleta"):TEXT("08_Kit")); ++Passo;
        }
        else if(Passo==16 && Desde>2 && Z && F->Fase==ECRFase::Combate)
        {
            Vida=H->GetHealth();
            Z->De=Z->Atual(); Z->Para.Centro=FVector2D(6000,0)+FVector2D(P->GetActorLocation());
            Z->Para.Raio=4700; Z->Inicio=Z->Agora(); Z->Fim=Z->Inicio+4;
            ++Passo;
        }
        else if(Passo==17 && Z && Z->Atual().Raio<=4701 && H->GetHealth()<Vida)
        {
            UE_LOG(LogTemp,Display,TEXT("CR_R2 zona %.1f para %.1f"),Vida,H->GetHealth());
            Foto(TEXT("09_Zona"));
            Z->Para.Centro=FVector2D(P->GetActorLocation());
            ++Passo;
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
        else if(Passo==19 && Alvo.IsValid() && F->Posicao(Alvo.Get())>1)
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
        else if(Passo==22 && Desde>2) return Fim(true,TEXT("Fluxo completo em PIE com 29 bots"));
        return true;
    }
};
void Registrar()
{
    auto Ensaio=MakeShared<FEnsaio>();
    if(!FParse::Value(FCommandLine::Get(),TEXT("CRRealismo="),Ensaio->Parte)) return;
    FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([Ensaio](float D){return Ensaio->Tick(D);}),0.08f);
}
}
#endif

#if WITH_EDITOR
#include "CRFluxoPartidaComponent.h"
#include "CRVoo.h"
#include "CRLoot.h"
#include "CRZona.h"
#include "CRPainel.h"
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
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"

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
        FScreenshotRequest::RequestScreenshot(Dest,true,false,false,FIntRect(),true);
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
            Texturas();
            auto* A=NewObject<ULevelEditorPlaySettings>();
            A->SetPlayNetMode(PIE_Standalone);
            A->SetPlayNumberOfClients(1);
            A->SetRunUnderOneProcess(true);
            A->NewWindowWidth=1920; A->NewWindowHeight=1112;
            A->SetClientWindowSize(FIntPoint(1920,1112));
            FRequestPlaySessionParams P;
            P.EditorPlaySettings=A;
            P.bAllowOnlineSubsystem=false;
            GEditor->RequestPlaySession(P);
            UE_LOG(LogTemp,Display,TEXT("CR_R2 PIE solicitado %s"),*Parte);
            return true;
        }
        if(Agora-T0>390) return Fim(false,TEXT("Tempo esgotado"));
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
        if(!Passo && F->Lista.Num()==30 && F->Fase==ECRFase::Saguao && F->Restante()<=8)
        {
            int Bots=0;
            for(auto& I:F->Lista) if(I.Estado && I.Estado->IsABot()) ++Bots;
            if(Bots!=29) return Fim(false,TEXT("Quantidade de bots"));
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
            if(Parte!=TEXT("A")) return Fim(true,TEXT("Amostra de 10 segundos"));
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

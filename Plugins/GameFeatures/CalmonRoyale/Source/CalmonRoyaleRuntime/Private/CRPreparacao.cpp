#if WITH_EDITOR
#include "CRFluxoPartidaComponent.h"
#include "CRConfigPartida.h"
#include "CRZona.h"
#include "AbilitySystem/LyraAbilitySet.h"
#include "UObject/UnrealType.h"
#include "GameModes/LyraExperienceDefinition.h"
#include "Character/LyraPawnData.h"
#include "GameModes/LyraExperienceActionSet.h"
#include "GameModes/LyraGameState.h"
#include "GameFeatureAction_AddComponents.h"
#include "GameFeatureData.h"
#include "Engine/AssetManagerTypes.h"
#include "Editor.h"
#include "Engine/Blueprint.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Subsystems/EditorAssetSubsystem.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/Package.h"

namespace CRTeste
{
bool Preparar()
{
    auto* Assets=GEditor->GetEditorSubsystem<UEditorAssetSubsystem>();
    auto* Feature=LoadObject<UGameFeatureData>(nullptr,TEXT("/CalmonRoyale/CalmonRoyale.CalmonRoyale"));
    UClass* Tipo=FindObject<UClass>(nullptr,TEXT("/Script/LyraGame.LyraExperienceDefinition"));
    UClass* Conjunto=FindObject<UClass>(nullptr,TEXT("/Script/LyraGame.LyraExperienceActionSet"));
    if (!Assets || !Feature || !Tipo || !Conjunto) return false;
    const FString Nome=TEXT("/CalmonRoyale/Experiences/B_Calmon_BattleRoyale");
    const FString Config=TEXT("/CalmonRoyale/Experiences/DA_CRPartida");

    if (!Assets->DoesAssetExist(Config))
    {
        UPackage* Pacote=CreatePackage(*Config);
        auto* Dados=NewObject<UCRConfigPartida>(Pacote,TEXT("DA_CRPartida"),RF_Public|RF_Standalone|RF_Transactional);
        FAssetRegistryModule::AssetCreated(Dados);
        Dados->MarkPackageDirty();
        if (!Assets->SaveLoadedAsset(Dados,false)) return false;
    }
    // O original e seus três conjuntos de ações permanecem em ShooterCore.
    if (!Assets->DoesAssetExist(Nome))
    {
        auto* BP=Cast<UBlueprint>(Assets->DuplicateAsset(TEXT("/ShooterCore/Experiences/B_ShooterGame_Elimination"),Nome));
        if (!BP || !BP->GeneratedClass || BP->ParentClass!=Tipo) return false;
        auto* XP=static_cast<ULyraExperienceDefinition*>(BP->GeneratedClass->GetDefaultObject());
        if (!XP->DefaultPawnData || XP->ActionSets.Num()<3) return false;
        BP->Modify();
        XP->Modify();
        UGameFeatureAction_AddComponents* Add=nullptr;
        for (UGameFeatureAction* Acao:XP->Actions)
            if (auto* Lista=Cast<UGameFeatureAction_AddComponents>(Acao))
                if (Lista->ComponentList.ContainsByPredicate([](const FGameFeatureComponentEntry& E){
                    return E.ComponentClass.ToString().Contains(TEXT("B_PickRandomCharacter"));
                })) Add=Lista;
        if (!Add) return false;
        Add->Modify();
        Add->ComponentList.RemoveAll([](const FGameFeatureComponentEntry& E){
            return !E.ComponentClass.ToString().Contains(TEXT("B_PickRandomCharacter"));
        });
        auto& Fluxo=Add->ComponentList.AddDefaulted_GetRef();
        Fluxo.ActorClass=ALyraGameState::StaticClass();
        Fluxo.ComponentClass=UCRFluxoPartidaComponent::StaticClass();
        Fluxo.bClientComponent=true;
        Fluxo.bServerComponent=true;
        XP->Actions.Reset();
        XP->Actions.Add(Add);
        XP->GameFeaturesToEnable.AddUnique(TEXT("ShooterCore"));
        XP->GameFeaturesToEnable.AddUnique(TEXT("CalmonRoyale"));
        BP->MarkPackageDirty();
        FKismetEditorUtilities::CompileBlueprint(BP);
        if (BP->Status==BS_Error || !Assets->SaveLoadedAsset(BP,false)) return false;
    }
    // Em modo solo não há aliados. Manter as placas exibiria posições de adversários.
    const FString Local=TEXT("/CalmonRoyale/Experiences/LAS_Calmon_Solo");
    UObject* Regras=Assets->DoesAssetExist(Local) ? Assets->LoadAsset(Local) :
        Assets->DuplicateAsset(TEXT("/ShooterCore/Experiences/LAS_ShooterGame_StandardComponents"),Local);
    if (!Regras || !Regras->IsA(Conjunto)) return false;
    auto* Solo=static_cast<ULyraExperienceActionSet*>(Regras);
    Solo->Modify();
    for (UGameFeatureAction* Acao:Solo->Actions)
        if (auto* Add=Cast<UGameFeatureAction_AddComponents>(Acao))
        {
            Add->Modify();
            Add->ComponentList.RemoveAll([](const FGameFeatureComponentEntry& E){
                return E.ComponentClass.ToString().Contains(TEXT("/Game/UI/Indicators/Nameplate"));
            });
        }
    Solo->MarkPackageDirty();
    if (!Assets->SaveLoadedAsset(Solo,false)) return false;
    auto* Dest=Cast<UBlueprint>(Assets->LoadAsset(Nome));
    if (!Dest || !Dest->GeneratedClass || Dest->ParentClass!=Tipo) return false;
    auto* DadosXP=static_cast<ULyraExperienceDefinition*>(Dest->GeneratedClass->GetDefaultObject());
    // O saguão já controla o movimento. A animação de entrada do modo original
    // exige que o controller remoto exista antes da primeira replicação do pawn.
    const FString KitNome=TEXT("/CalmonRoyale/Experiences/AbilitySet_CRHero");
    const FString HeroNome=TEXT("/CalmonRoyale/Experiences/HeroData_CR");
    auto* KitObjeto=Assets->DoesAssetExist(KitNome)?Assets->LoadAsset(KitNome):
        Assets->DuplicateAsset(TEXT("/ShooterCore/Game/AbilitySet_ShooterHero"),KitNome);
    auto* HeroObjeto=Assets->DoesAssetExist(HeroNome)?Assets->LoadAsset(HeroNome):
        Assets->DuplicateAsset(TEXT("/ShooterCore/Game/HeroData_ShooterGame"),HeroNome);
    if (!KitObjeto || !HeroObjeto || !HeroObjeto->IsA(ULyraPawnData::StaticClass())) return false;
    auto* Hero=static_cast<ULyraPawnData*>(HeroObjeto);
    auto* Kit=static_cast<ULyraAbilitySet*>(KitObjeto);
    auto* Lista=FindFProperty<FArrayProperty>(Kit->GetClass(),TEXT("GrantedGameplayAbilities"));
    auto* Entrada=Lista?CastField<FStructProperty>(Lista->Inner):nullptr;
    auto* Campo=Entrada?FindFProperty<FClassProperty>(Entrada->Struct,TEXT("Ability")):nullptr;
    if (!Campo || Hero->AbilitySets.IsEmpty()) return false;
    Kit->Modify();
    FScriptArrayHelper Concedidas(Lista,Lista->ContainerPtrToValuePtr<void>(Kit));
    for (int I=Concedidas.Num()-1;I>=0;--I)
    {
        auto* Classe=Campo->GetObjectPropertyValue_InContainer(Concedidas.GetRawPtr(I));
        if (Classe && Classe->GetName()==TEXT("GA_SpawnEffect_C"))
        {
            Concedidas.RemoveValues(I,1);
            UE_LOG(LogTemp,Display,TEXT("CR_PIE entrada gerenciada pelo saguao"));
        }
    }
    Hero->Modify();
    for (auto& Set:Hero->AbilitySets)
        if (Set && Set->GetName()==TEXT("AbilitySet_ShooterHero")) Set=Kit;
    if (!Hero->AbilitySets.Contains(Kit)) return false;
    Kit->MarkPackageDirty();
    Hero->MarkPackageDirty();
    if (!Assets->SaveLoadedAsset(Kit,false) || !Assets->SaveLoadedAsset(Hero,false)) return false;
    Dest->Modify();
    DadosXP->Modify();
    DadosXP->DefaultPawnData=Hero;
    for (auto& Conj:DadosXP->ActionSets)
        if (Conj && Conj->GetName()==TEXT("LAS_ShooterGame_StandardComponents")) Conj=Solo;
    if (!DadosXP->ActionSets.Contains(Solo) || DadosXP->Actions.Num()!=1) return false;
    Dest->MarkPackageDirty();
    FKismetEditorUtilities::CompileBlueprint(Dest);
    if (Dest->Status==BS_Error || !Assets->SaveLoadedAsset(Dest,false)) return false;
    Feature->Modify();
    auto& Tipos=Feature->GetPrimaryAssetTypesToScan();
    auto Incluir=[&Tipos](UClass* Classe,bool bBlueprint)
    {
        FDirectoryPath Pasta;
        Pasta.Path=TEXT("/CalmonRoyale/Experiences");
        auto* Encontrado=Tipos.FindByPredicate([Classe](const FPrimaryAssetTypeInfo& T){return T.PrimaryAssetType==Classe->GetFName();});
        if (!Encontrado)
        {
            FPrimaryAssetTypeInfo Novo(Classe->GetFName(),Classe,bBlueprint,false,{Pasta},{});
            Novo.Rules.CookRule=EPrimaryAssetCookRule::AlwaysCook;
            Tipos.Add(MoveTemp(Novo));
        }
        else
        {
            const auto& Leitura=static_cast<const FPrimaryAssetTypeInfo&>(*Encontrado);
            if (!Leitura.GetDirectories().ContainsByPredicate([&Pasta](const FDirectoryPath& D){return D.Path==Pasta.Path;}))
                Encontrado->GetDirectories().Add(Pasta);
        }
    };
    Incluir(Tipo,true);
    Incluir(Conjunto,false);
    Incluir(UCRConfigPartida::StaticClass(),false);
    Incluir(UCRTerritorio::StaticClass(),false);
    Feature->MarkPackageDirty();
    return Assets->SaveLoadedAsset(Feature,false);
}
}
#endif

using UnrealBuildTool;

public class CalmonRoyaleRuntime : ModuleRules
{
    public CalmonRoyaleRuntime(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine", "LyraGame", "ModularGameplay", "ModularGameplayActors",
            "GameplayAbilities", "GameplayTasks", "ProceduralMeshComponent", "GameplayTags", "CommonUser", "UMG"
        });
        PrivateDependencyModuleNames.AddRange(new[] {
            "Json", "Slate", "SlateCore", "AIModule", "NavigationSystem", "InputCore", "EnhancedInput",
            "NetCore", "GameplayMessageRuntime", "GameFeatures", "CommonLoadingScreen", "DeveloperSettings"
        });
        if (Target.bBuildEditor)
            PrivateDependencyModuleNames.AddRange(new[] { "UnrealEd", "Niagara", "AssetRegistry", "Kismet", "RHI", "RenderCore", "MeshDescription", "StaticMeshDescription", "DataLayerEditor", "Water", "Landscape", "ImageCore", "PCG", "SkeletalMeshDescription", "AnimationCore", "AnimGraph", "AnimGraphRuntime", "BlueprintGraph", "IKRig", "IKRigDeveloper", "IKRigEditor", "AssetTools", "KismetCompiler", "SkeletalMeshEditor" });
    }
}

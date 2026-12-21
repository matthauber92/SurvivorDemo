using UnrealBuildTool;

public class SurvivorLobby : ModuleRules
{
    public SurvivorLobby(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new[] { "CoreOnline", "Core", "CoreUObject", "Engine", "InputCore", "Slate", "SlateCore" });
        AddEngineThirdPartyPrivateStaticDependencies(target, "Steamworks");
    }
}

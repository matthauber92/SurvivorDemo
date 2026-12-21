using UnrealBuildTool;

public class GameAPI : ModuleRules
{
    public GameAPI(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "HTTP" });
        PrivateDependencyModuleNames.AddRange(new[] { "Json", "Slate", "SlateCore", "InputCore" });
    }
}

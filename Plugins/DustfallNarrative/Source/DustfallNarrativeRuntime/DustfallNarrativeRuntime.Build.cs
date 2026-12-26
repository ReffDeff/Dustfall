using UnrealBuildTool;

public class DustfallNarrativeRuntime : ModuleRules
{
    public DustfallNarrativeRuntime(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.Add("Core");
    }
}

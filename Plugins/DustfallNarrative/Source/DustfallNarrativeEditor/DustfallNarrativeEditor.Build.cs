using UnrealBuildTool;

public class DustfallNarrativeEditor : ModuleRules
{
    public DustfallNarrativeEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new[] { "Core", "DustfallNarrativeRuntime" });
    }
}

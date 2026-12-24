using UnrealBuildTool;
public class DustfallTarget : TargetRules {
 public DustfallTarget(TargetInfo Target):base(Target) {
 Type=TargetType.Game;
 DefaultBuildSettings=BuildSettingsVersion.Latest;
 IncludeOrderVersion=EngineIncludeOrderVersion.Latest;
 ExtraModuleNames.Add("Dustfall");
 }
}

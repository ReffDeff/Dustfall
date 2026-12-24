using UnrealBuildTool;
public class DustfallEditorTarget : TargetRules {
 public DustfallEditorTarget(TargetInfo Target):base(Target) {
 Type=TargetType.Editor;
 DefaultBuildSettings=BuildSettingsVersion.Latest;
 IncludeOrderVersion=EngineIncludeOrderVersion.Latest;
 ExtraModuleNames.Add("Dustfall");
 }
}

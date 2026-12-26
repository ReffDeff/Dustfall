using UnrealBuildTool;
public class Dustfall : ModuleRules {
 public Dustfall(ReadOnlyTargetRules Target):base(Target) {
 if(Target.bBuildEditor) PrivateDependencyModuleNames.AddRange(new string[]{"UMGEditor","UnrealEd","Kismet","AssetRegistry"});
 PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;
 PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","InputCore","UMG","Slate","SlateCore"});
 }
}


// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.IO;

public class exadigitUE5 : ModuleRules
{
    public exadigitUE5(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // Derive the project directory
        string ProjectDir = Path.GetFullPath(Path.Combine(ModuleDirectory, "../../"));

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "UsdRuntimeToolkit"
        });

        // Uncomment if you are using Slate UI
        PrivateDependencyModuleNames.AddRange(new string[] {
             //"Slate", "SlateCore",
             "HTTP",
             "Json",
             "JsonUtilities",
             // Spawn Actor in Editor
             "UnrealEd",
             "AnimGraphRuntime"
         });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");
        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true

        PublicIncludePaths.AddRange(
            new string[]
            {
                Path.Combine(ProjectDir, "Plugins", "UsdRuntimeToolkit", "Source", "UsdRuntimeToolkit", "Public")
            }
        );
    }
}

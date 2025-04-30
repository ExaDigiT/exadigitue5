// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class exadigitUE5 : ModuleRules
{
	public exadigitUE5(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",});

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		// Uncomment if you are using Slate UI
        PrivateDependencyModuleNames.AddRange(new string[] {
         //"Slate", "SlateCore",
         "Json",
         "JsonUtilities",
         // Spawn Actor in Editor
         "UnrealEd",
         "AnimGraphRuntime",
         });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");
		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true

        PrivateDependencyModuleNames.Add("HTTP");
	}
}

using UnrealBuildTool;
using System.IO;

public class UsdRuntimeToolkit : ModuleRules
{
    public UsdRuntimeToolkit(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(
            new string[] {
                Path.Combine(EngineDirectory, "Plugins", "Importers", "USDImporter", "Source", "USDStage", "Public"),
                Path.Combine(EngineDirectory, "Plugins", "Importers", "USDImporter", "Source", "USDUtilities", "Public"), // New addition
                Path.Combine(ModuleDirectory, "Public")
            }
        );

        PrivateIncludePaths.AddRange(
            new string[] {
                Path.Combine(ModuleDirectory, "Private")
            }
        );

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine",
                "InputCore",
                "UnrealUSDWrapper",
                "USDStage",
                "USDUtilities" // New addition
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "Slate",
                "SlateCore"
            }
        );
    }
}

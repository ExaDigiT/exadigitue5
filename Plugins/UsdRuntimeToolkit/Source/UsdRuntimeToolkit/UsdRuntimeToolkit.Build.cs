// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.IO;

public class UsdRuntimeToolkit : ModuleRules
{
    public UsdRuntimeToolkit(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(
            new string[] {
                Path.Combine(EngineDirectory, "Plugins", "Importers", "USDImporter", "Source", "ThirdParty", "USD", "include"),
                Path.Combine(ModuleDirectory, "Public")
            }
            );

        PublicAdditionalLibraries.AddRange(
            new string[] {
                Path.Combine(EngineDirectory, "Plugins", "Importers", "USDImporter", "Source", "ThirdParty", "USD", "lib", "usd_usd.lib"),
                Path.Combine(EngineDirectory, "Plugins", "Importers", "USDImporter", "Source", "ThirdParty", "USD", "lib", "usd_sdf.lib"),
                Path.Combine(EngineDirectory, "Plugins", "Importers", "USDImporter", "Source", "ThirdParty", "USD", "lib", "usd_usdGeom.lib"),
                Path.Combine(EngineDirectory, "Plugins", "Importers", "USDImporter", "Source", "ThirdParty", "USD", "lib", "usd_ar.lib"),
                Path.Combine(EngineDirectory, "Plugins", "Importers", "USDImporter", "Source", "ThirdParty", "USD", "lib", "usd_pcp.lib"),
            }
        );

        PrivateIncludePaths.AddRange(
            new string[] {
				// ... add other private include paths required here ...
			}
            );


        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "Boost",
                "IntelTBB",
                "Python3",
                "UnrealUSDWrapper"
            }
            );


        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "CoreUObject",
                "Engine",
                "Slate",
                "SlateCore"
            }
            );


        DynamicallyLoadedModuleNames.AddRange(
            new string[]
            {
				// ... add any modules that your module loads dynamically here ...
			}
            );
    }
}

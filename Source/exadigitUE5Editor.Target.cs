// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class exadigitUE5EditorTarget : TargetRules
{
	public exadigitUE5EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V2;

		ExtraModuleNames.AddRange( new string[] { "exadigitUE5" } );
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_1;
    }
}

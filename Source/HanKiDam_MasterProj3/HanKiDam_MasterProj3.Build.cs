// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class HanKiDam_MasterProj3 : ModuleRules
{
	public HanKiDam_MasterProj3(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}

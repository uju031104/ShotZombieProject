// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ZombiePractice : ModuleRules
{
	public ZombiePractice(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "UMG" });

        PublicIncludePaths.AddRange(new string[] { "ZombiePractice" });
    }
}

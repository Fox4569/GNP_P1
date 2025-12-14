// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GNP_P1 : ModuleRules
{
	public GNP_P1(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"CableComponent",
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"GNP_P1",
			"GNP_P1/Variant_Horror",
			"GNP_P1/Variant_Horror/UI",
			"GNP_P1/Variant_Shooter",
			"GNP_P1/Variant_Shooter/AI",
			"GNP_P1/Variant_Shooter/UI",
			"GNP_P1/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}

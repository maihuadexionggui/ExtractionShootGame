// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ExtractionShooter : ModuleRules
{
	public ExtractionShooter(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
            "Niagara"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"ExtractionShooter",
			"ExtractionShooter/Variant_Platforming",
			"ExtractionShooter/Variant_Platforming/Animation",
			"ExtractionShooter/Variant_Combat",
			"ExtractionShooter/Variant_Combat/AI",
			"ExtractionShooter/Variant_Combat/Animation",
			"ExtractionShooter/Variant_Combat/Gameplay",
			"ExtractionShooter/Variant_Combat/Interfaces",
			"ExtractionShooter/Variant_Combat/UI",
			"ExtractionShooter/Variant_SideScrolling",
			"ExtractionShooter/Variant_SideScrolling/AI",
			"ExtractionShooter/Variant_SideScrolling/Gameplay",
			"ExtractionShooter/Variant_SideScrolling/Interfaces",
			"ExtractionShooter/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}

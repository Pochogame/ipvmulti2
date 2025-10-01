// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Ipvmulti2 : ModuleRules
{
	public Ipvmulti2(ReadOnlyTargetRules Target) : base(Target)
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
			"OnlineSubsystemSteam",
			"OnlineSubsystem"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Ipvmulti2",
			"Ipvmulti2/Variant_Platforming",
			"Ipvmulti2/Variant_Platforming/Animation",
			"Ipvmulti2/Variant_Combat",
			"Ipvmulti2/Variant_Combat/AI",
			"Ipvmulti2/Variant_Combat/Animation",
			"Ipvmulti2/Variant_Combat/Gameplay",
			"Ipvmulti2/Variant_Combat/Interfaces",
			"Ipvmulti2/Variant_Combat/UI",
			"Ipvmulti2/Variant_SideScrolling",
			"Ipvmulti2/Variant_SideScrolling/AI",
			"Ipvmulti2/Variant_SideScrolling/Gameplay",
			"Ipvmulti2/Variant_SideScrolling/Interfaces",
			"Ipvmulti2/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}

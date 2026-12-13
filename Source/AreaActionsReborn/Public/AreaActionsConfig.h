#pragma once

#include "CoreMinimal.h"
#include "Configuration/ModConfiguration.h"
#include "AreaActionsConfig.generated.h"

class UConfigPropertyBool;
class UGameInstance;

// The mod's page in Mods -> Area Actions Reborn, built in C++ without an editor asset: SML's own property classes bring the widgets
UCLASS()
class AREAACTIONSREBORN_API UAreaActionsConfig : public UModConfiguration
{
	GENERATED_BODY()

public:
	UAreaActionsConfig();

	// Builds the tree of properties on the class default object, before SML registers the configuration and reads its file
	static void Build();

	// "Check for updates" as the player set it; on when the configuration is not registered
	static bool CheckForUpdates(const UObject* WorldContext);

	// The setting's property, or null when the configuration is not registered
	static UConfigPropertyBool* GetCheckForUpdates(const UGameInstance* GameInstance);

	// Test runs only: the setting's value in this game, not saved. bAsMenu: the change is announced as the mod menu does (its listeners
	// run), without the save that follows it there
	static void SetCheckForUpdatesForTest(const UObject* WorldContext, bool bValue, bool bAsMenu = false);
};

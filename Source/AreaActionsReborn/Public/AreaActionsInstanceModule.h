#pragma once

#include "CoreMinimal.h"
#include "Module/GameInstanceModule.h"
#include "AreaActionsInstanceModule.generated.h"

// The mod's game instance root. Pure C++: bRootModule is set here and there is no Blueprint child (a flagged child as well would be a
// second root, which SML stops with a Fatal error).
UCLASS()
class AREAACTIONSREBORN_API UAreaActionsInstanceModule : public UGameInstanceModule
{
	GENERATED_BODY()

public:
	UAreaActionsInstanceModule();
	virtual void DispatchLifecycleEvent(ELifecyclePhase Phase) override;

	// Phases seen in this process, one bit per ELifecyclePhase value (the test mode checks them)
	static uint8 PhasesSeen;

private:
	// "Check for updates" changed in the mod menu: the shared file of the author's mods gets it at once (UPDATE_NOTICE_PROTOCOL.md)
	UFUNCTION()
	void OnCheckForUpdatesChanged();

	// A number of the settings page "Limits" changed in the mod menu: it counts from now on
	UFUNCTION()
	void OnLimitsChanged();

	UPROPERTY()
	TObjectPtr<class UConfigPropertyBool> CheckForUpdates;
};

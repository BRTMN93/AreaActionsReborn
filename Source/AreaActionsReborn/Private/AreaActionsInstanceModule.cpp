#include "AreaActionsInstanceModule.h"
#include "AreaActionsConfig.h"
#include "AreaActionsLog.h"
#include "AreaActionsRCO.h"
#include "AreaActionsTests.h"

uint8 UAreaActionsInstanceModule::PhasesSeen = 0;

UAreaActionsInstanceModule::UAreaActionsInstanceModule()
{
	bRootModule = true;
	RemoteCallObjects.Add(UAreaActionsRCO::StaticClass());
	// SML registers it in INITIALIZATION
	ModConfigurations.Add(UAreaActionsConfig::StaticClass());
}

void UAreaActionsInstanceModule::DispatchLifecycleEvent(ELifecyclePhase Phase)
{
	// The settings need their properties before SML registers them and reads their file
	if (Phase == ELifecyclePhase::INITIALIZATION)
	{
		UAreaActionsConfig::Build();
	}
	// SML registers the module's arrays (the RCO, the settings) in here
	Super::DispatchLifecycleEvent(Phase);
	PhasesSeen |= 1 << static_cast<uint8>(Phase);
	UE_LOG(LogAreaActionsCpp, Display, TEXT("Instance module %s"), *LifecyclePhaseToString(Phase));
#if AA_WITH_TESTS
	if (Phase == ELifecyclePhase::POST_INITIALIZATION)
	{
		FAreaActionsTests::JoinFromCommandLine();
		FAreaActionsTests::KeepFocusFromCommandLine();
	}
#endif
}

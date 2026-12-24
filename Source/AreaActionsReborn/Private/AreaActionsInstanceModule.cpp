#include "AreaActionsInstanceModule.h"
#include "AreaActionsConfig.h"
#include "AreaActionsLog.h"
#include "AreaActionsRCO.h"
#include "AreaActionsSimpleActions.h"
#include "AreaActionsTests.h"
#include "AreaActionsUpdateCheck.h"
#include "Configuration/Properties/ConfigPropertyBool.h"
#include "Configuration/Properties/ConfigPropertySection.h"
#include "UObject/UObjectIterator.h"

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
	if (Phase == ELifecyclePhase::POST_INITIALIZATION)
	{
		UAreaActionSelectDismantle::HookDismantle();
		UAreaActionsConfig::ApplyLimits(GetGameInstance());
		const UConfigPropertySection* Limits = UAreaActionsConfig::GetLimits(GetGameInstance());
		if (Limits)
		{
			for (const TPair<FString, TObjectPtr<UConfigProperty>>& Limit : Limits->SectionProperties)
			{
				Limit.Value->OnPropertyValueChanged.AddDynamic(this, &UAreaActionsInstanceModule::OnLimitsChanged);
			}
		}
	}
	// The setting goes into the shared file of the author's mods at the start and at each change, so another mod that checks first never
	// reads an old value (a test run writes its own file). A dedicated server never checks.
	if (Phase == ELifecyclePhase::POST_INITIALIZATION && !IsRunningDedicatedServer())
	{
		CheckForUpdates = UAreaActionsConfig::GetCheckForUpdates(GetGameInstance());
		if (CheckForUpdates)
		{
			CheckForUpdates->OnPropertyValueChanged.AddDynamic(this, &UAreaActionsInstanceModule::OnCheckForUpdatesChanged);
			AreaActionsUpdateCheck::SwitchedOff(AreaActionsUpdateCheck::OwnMod, !CheckForUpdates->Value, TEXT("at the start"));
		}
		else
		{
			UE_LOG(LogAreaActionsCpp, Warning, TEXT("Update check: the setting Check for updates not found, the shared file gets it at the check only"));
		}
	}
#if AA_WITH_TESTS
	if (Phase == ELifecyclePhase::POST_INITIALIZATION)
	{
		FAreaActionsTests::JoinFromCommandLine();
		FAreaActionsTests::KeepFocusFromCommandLine();
	}
#endif
}

void UAreaActionsInstanceModule::OnLimitsChanged()
{
	UAreaActionsConfig::ApplyLimits(GetGameInstance());
	for (TObjectIterator<UAreaActionsRCO> It; It; ++It)
	{
		It->TakeLimits();
	}
	UE_LOG(LogAreaActionsCpp, Display, TEXT("Limits changed: %s"), *UAreaActionsConfig::DescribeLimits());
}

void UAreaActionsInstanceModule::OnCheckForUpdatesChanged()
{
	if (CheckForUpdates)
	{
		AreaActionsUpdateCheck::SwitchedOff(AreaActionsUpdateCheck::OwnMod, !CheckForUpdates->Value, TEXT("the setting changed"));
	}
}

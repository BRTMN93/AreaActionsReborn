#include "AreaActionsConfig.h"
#include "AreaActionsLog.h"
#include "Configuration/ConfigManager.h"
#include "Configuration/Properties/ConfigPropertyBool.h"
#include "Configuration/Properties/ConfigPropertyFloat.h"
#include "Configuration/Properties/ConfigPropertyInteger.h"
#include "Configuration/Properties/ConfigPropertySection.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"

namespace
{
	const FConfigId ModConfigId{ TEXT("AreaActionsReborn"), TEXT("") };
	const TCHAR* const CheckKey = TEXT("CheckForUpdates");

	const TCHAR* const LimitsKey = TEXT("Limits");

	// One of the mod's console variables as a number of the settings page. The variable holds Scale times the number (metres to cm)
	struct FLimit
	{
		const TCHAR* Key;
		const TCHAR* Name;
		const TCHAR* Tip;
		double Default;
		double Min;
		double Max;
		double Scale = 1.0;
		bool bFloat = false;
	};

	const FLimit LimitTable[] = {
		{ TEXT("ServerBudgetMs"), TEXT("Time per frame (ms)"), TEXT("How long the game that runs the actions works on them in each frame, for all players together. More: actions end sooner, "
			"the frame rate drops more while they run. 0: one building per frame."), 2.0, 0.0, 1000.0, 1.0, true },
		{ TEXT("MaxSpawnPerRequest"), TEXT("Most buildings of one Copy or Fill"), TEXT("A Copy or Fill that would build more is refused before anything changes."), 10000, 1, 1000000 },
		{ TEXT("DismantleActorsPerFrame"), TEXT("Machines dismantled per frame"), TEXT("The most machines, belts and other buildings with a function that one Mass Dismantle takes down in a frame; "
			"foundations and walls do not count. 0: only the time per frame counts."), 25, 0, 100000 },
		{ TEXT("MaxCorners"), TEXT("Most corners of an area"), TEXT("An action on an area with more corners is refused."), 256, 3, 100000 },
		{ TEXT("MaxDistance"), TEXT("Farthest area (m)"), TEXT("How far the nearest corner of an area may be from the player, in metres. 0: no limit, which the whole map mode needs."), 0, 0, 100000, 100.0 },
		{ TEXT("MaxContainerDistance"), TEXT("Farthest container (m)"), TEXT("How far from the player a container may stand, in metres, to pay the build cost of a Copy or Fill."), 10000, 0, 100000, 100.0 },
		{ TEXT("PreviewHolograms"), TEXT("Holograms in a preview"), TEXT("The most copies the preview of Copy and Fill shows as the game's own holograms, on your own screen; the rest are simple shapes. "
			"Less: the preview comes sooner."), 300, 0, 10000 },
	};

	// SML's Blueprint child of the property class, which has the widget; the bare class when it is missing (the value still works)
	template <typename T>
	T* MakeProperty(UObject* Outer, const TCHAR* Blueprint)
	{
		const FString Path = FString::Printf(TEXT("/SML/Interface/UI/Menu/Mods/ConfigProperties/%s.%s_C"), Blueprint, Blueprint);
		UClass* Class = LoadClass<T>(nullptr, *Path);
		if (!Class)
		{
			UE_LOG(LogAreaActionsCpp, Warning, TEXT("settings: %s not found, the property has no widget"), *Path);
			Class = T::StaticClass();
		}
		T* Property = NewObject<T>(Outer, Class);
		// Changed from the pause menu too: the value is read at each load
		Property->bRequiresWorldReload = false;
		return Property;
	}

	UConfigPropertyBool* CheckProperty(const UObject* WorldContext)
	{
		const UWorld* World = WorldContext ? WorldContext->GetWorld() : nullptr;
		return UAreaActionsConfig::GetCheckForUpdates(World ? World->GetGameInstance() : nullptr);
	}
}

UConfigPropertyBool* UAreaActionsConfig::GetCheckForUpdates(const UGameInstance* GameInstance)
{
	const UConfigManager* Manager = GameInstance ? GameInstance->GetSubsystem<UConfigManager>() : nullptr;
	const UConfigPropertySection* Root = Manager ? Manager->GetConfigurationRootSection(ModConfigId) : nullptr;
	return Root ? Cast<UConfigPropertyBool>(Root->SectionProperties.FindRef(CheckKey)) : nullptr;
}

UAreaActionsConfig::UAreaActionsConfig()
{
	ConfigId = ModConfigId;
	DisplayName = FText::FromString(TEXT("Area Actions Reborn"));
	Description = FText::FromString(TEXT("Select an area and run an action on everything in it"));
}

void UAreaActionsConfig::Build()
{
	UAreaActionsConfig* Defaults = GetMutableDefault<UAreaActionsConfig>();
	if (Defaults->RootSection)
	{
		return;
	}
	UConfigPropertySection* Section = MakeProperty<UConfigPropertySection>(Defaults, TEXT("BP_ConfigPropertySection"));
	UConfigPropertyBool* Updates = MakeProperty<UConfigPropertyBool>(Section, TEXT("BP_ConfigPropertyBool"));
	Updates->DisplayName = FText::FromString(TEXT("Check for updates"));
	Updates->Tooltip = FText::FromString(TEXT("After loading a save, ask ficsit.app once for the newest versions of this author's mods you have, and show one window when "
		"there are newer ones. The question holds nothing about you or your save; like any website, ficsit.app sees your IP address. Off: no question and no window."));
	Updates->DefaultValue = true;
	Updates->Value = true;
	Section->SectionProperties.Add(CheckKey, Updates);
	UConfigPropertySection* Page = MakeProperty<UConfigPropertySection>(Section, TEXT("BP_ConfigPropertySection"));
	Page->DisplayName = FText::FromString(TEXT("Limits"));
	Page->Tooltip = FText::FromString(TEXT("What one action may do and how much time it gets. In multiplayer the host's or the dedicated server's own settings count, "
		"not those of the players who join. A value set in the console or in Engine.ini goes before the one here."));
	for (const FLimit& Limit : LimitTable)
	{
		UConfigProperty* Property = nullptr;
		if (Limit.bFloat)
		{
			UConfigPropertyFloat* Number = MakeProperty<UConfigPropertyFloat>(Page, TEXT("BP_ConfigPropertyFloat"));
			Number->DefaultValue = Number->Value = static_cast<float>(Limit.Default);
			Property = Number;
		}
		else
		{
			UConfigPropertyInteger* Number = MakeProperty<UConfigPropertyInteger>(Page, TEXT("BP_ConfigPropertyInteger"));
			Number->DefaultValue = Number->Value = static_cast<int32>(Limit.Default);
			Property = Number;
		}
		Property->DisplayName = FText::FromString(Limit.Name);
		Property->Tooltip = FText::FromString(Limit.Tip);
		Page->SectionProperties.Add(Limit.Key, Property);
	}
	Section->SectionProperties.Add(LimitsKey, Page);
	Defaults->RootSection = Section;
}

UConfigPropertySection* UAreaActionsConfig::GetLimits(const UGameInstance* GameInstance)
{
	const UConfigManager* Manager = GameInstance ? GameInstance->GetSubsystem<UConfigManager>() : nullptr;
	const UConfigPropertySection* Root = Manager ? Manager->GetConfigurationRootSection(ModConfigId) : nullptr;
	return Root ? Cast<UConfigPropertySection>(Root->SectionProperties.FindRef(LimitsKey)) : nullptr;
}

void UAreaActionsConfig::ApplyLimits(const UGameInstance* GameInstance)
{
	const UConfigPropertySection* Page = GetLimits(GameInstance);
	if (!Page)
	{
		UE_LOG(LogAreaActionsCpp, Warning, TEXT("settings: no page of limits, the console variables keep their values"));
		return;
	}
	for (const FLimit& Limit : LimitTable)
	{
		const UConfigProperty* Property = Page->SectionProperties.FindRef(Limit.Key);
		const UConfigPropertyFloat* Float = Cast<UConfigPropertyFloat>(Property);
		const UConfigPropertyInteger* Integer = Cast<UConfigPropertyInteger>(Property);
		IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(*(FString(TEXT("AreaActions.")) + Limit.Key));
		if (!Variable || !(Float || Integer))
		{
			UE_LOG(LogAreaActionsCpp, Error, TEXT("settings: no variable or number %s"), Limit.Key);
			continue;
		}
		// The file can be edited by hand: out of range is the nearest allowed, no number is the default
		const double Asked = Float ? Float->Value : Integer->Value;
		const double Value = (FMath::IsFinite(Asked) ? FMath::Clamp(Asked, Limit.Min, Limit.Max) : Limit.Default) * Limit.Scale;
		// Lower than Engine.ini, the command line and the console, whose values stay
		if ((Variable->GetFlags() & ECVF_SetByMask) <= ECVF_SetByGameSetting)
		{
			Variable->Set(*FString::SanitizeFloat(Value, 0), ECVF_SetByGameSetting);
		}
	}
}

FString UAreaActionsConfig::DescribeLimits()
{
	FString Text;
	for (const FLimit& Limit : LimitTable)
	{
		const IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(*(FString(TEXT("AreaActions.")) + Limit.Key));
		Text += FString::Printf(TEXT("%s%s=%s"), Text.IsEmpty() ? TEXT("") : TEXT(" "), Limit.Key, Variable ? *FString::SanitizeFloat(Variable->GetFloat(), 0) : TEXT("?"));
	}
	return Text;
}

bool UAreaActionsConfig::CheckForUpdates(const UObject* WorldContext)
{
	const UConfigPropertyBool* Property = CheckProperty(WorldContext);
	return !Property || Property->Value;
}

void UAreaActionsConfig::SetCheckForUpdatesForTest(const UObject* WorldContext, bool bValue, bool bAsMenu)
{
	if (UConfigPropertyBool* Property = CheckProperty(WorldContext))
	{
		Property->Value = bValue;
		if (bAsMenu)
		{
			Property->OnPropertyValueChanged.Broadcast();
		}
	}
}

#include "AreaActionsConfig.h"
#include "AreaActionsLog.h"
#include "Configuration/ConfigManager.h"
#include "Configuration/Properties/ConfigPropertyBool.h"
#include "Configuration/Properties/ConfigPropertySection.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

namespace
{
	const FConfigId ModConfigId{ TEXT("AreaActionsReborn"), TEXT("") };
	const TCHAR* const CheckKey = TEXT("CheckForUpdates");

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
	Defaults->RootSection = Section;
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

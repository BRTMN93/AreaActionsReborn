#include "AreaActionsPopupBase.h"
#include "AreaActionBase.h"
#include "AreaActionsEquipment.h"
#include "AreaActionsLog.h"
#include "AreaActionsTutorialSubsystem.h"
#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Engine/GameInstance.h"
#include "Engine/Texture2D.h"
#include "GameFramework/Character.h"
#include "HAL/PlatformProcess.h"
#include "ImageUtils.h"
#include "Interfaces/IPluginManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "ModLoading/ModLoadingLibrary.h"

#define LOCTEXT_NAMESPACE "AreaActions"

namespace
{
	enum EMark { MarkFly, MarkHelp, MarkStates, MarkActions, MarkCount };
	// The Blueprint lists that say which help steps point at which part, in EMark order
	const TCHAR* const MarkLists[MarkCount] = { TEXT("FlyMessagesIdx"), TEXT("HelpToSeeAgainMessagesIdx"), TEXT("AreaBuildMessagesIdx"), TEXT("ActionsMessagesIdx") };

	// The only addresses the mod opens: the author's Discord profile and the mod's public Trello board
	const TCHAR* const DiscordUrl = TEXT("https://discord.com/users/156876867691872256");
	const TCHAR* const TrelloUrl = TEXT("https://trello.com/b/ZQ3dgqzF/area-actions-reborn");

	void OpenLink(const TCHAR* Url)
	{
		UAreaActionsPopupBase::LastLink = Url;
		FString Test, Error;
		const bool bOpen = !IsRunningDedicatedServer() && !FParse::Value(FCommandLine::Get(), TEXT("AATest="), Test);
		// The shell takes the player's browser for https; LaunchURL on Windows takes the one set for http, so it is only the fallback
		if (bOpen && !FPlatformProcess::LaunchFileInDefaultExternalApplication(Url, nullptr, ELaunchVerb::Open, false))
		{
			FPlatformProcess::LaunchURL(Url, nullptr, &Error);
		}
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Menu: link %s, %s%s"), Url, bOpen ? TEXT("opened in the browser") : TEXT("no browser opened (test mode or server)"), *Error);
	}

	// A white brand icon from the mod's Resources, as it comes. Only the window's image holds it, so it loads again for the next window
	UTexture2D* LoadIcon(const TCHAR* File)
	{
		const TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("AreaActionsReborn"));
		UTexture2D* Icon = Plugin ? FImageUtils::ImportFileAsTexture2D(Plugin->GetBaseDir() / TEXT("Resources") / File) : nullptr;
		if (!Icon)
		{
			UE_LOG(LogAreaActionsCpp, Warning, TEXT("Menu: no icon %s"), File);
		}
		return Icon;
	}

	template <typename TValue, typename TInner>
	TArray<TValue> ReadArray(const UObject* Object, const TCHAR* Name, TFunctionRef<TValue(const TInner*, const void*)> Read)
	{
		TArray<TValue> Out;
		const FArrayProperty* Property = Object ? FindFProperty<FArrayProperty>(Object->GetClass(), Name) : nullptr;
		const TInner* Inner = Property ? CastField<TInner>(Property->Inner) : nullptr;
		if (!Inner)
		{
			return Out;
		}
		FScriptArrayHelper Array(Property, Property->ContainerPtrToValuePtr<void>(Object));
		for (int32 Index = 0; Index < Array.Num(); ++Index)
		{
			Out.Add(Read(Inner, Array.GetRawPtr(Index)));
		}
		return Out;
	}

	FText ReadText(const UObject* Object, const TCHAR* Name)
	{
		const FTextProperty* Property = Object ? FindFProperty<FTextProperty>(Object->GetClass(), Name) : nullptr;
		return Property ? Property->GetPropertyValue_InContainer(Object) : FText::GetEmpty();
	}

	// Defaults_C.StateToTitle / StateToDescription: the selection modes' texts
	FText StateText(const TCHAR* Map, uint8 State)
	{
		const UClass* Defaults = LoadClass<UObject>(nullptr, TEXT("/AreaActionsReborn/Equipment/AreaActions/Defaults.Defaults_C"));
		const UObject* Object = Defaults ? Defaults->GetDefaultObject() : nullptr;
		const FMapProperty* Property = Object ? FindFProperty<FMapProperty>(Object->GetClass(), Map) : nullptr;
		if (!Property || !CastField<FTextProperty>(Property->ValueProp))
		{
			return FText::GetEmpty();
		}
		FScriptMapHelper Helper(Property, Property->ContainerPtrToValuePtr<void>(Object));
		for (FScriptMapHelper::FIterator It(Helper); It; ++It)
		{
			if (*Helper.GetKeyPtr(It) == State)
			{
				return *reinterpret_cast<const FText*>(Helper.GetValuePtr(It));
			}
		}
		return FText::GetEmpty();
	}
}

FString UAreaActionsPopupBase::LastLink;

void UAreaActionsPopupBase::DiscordClicked()
{
	OpenLink(DiscordUrl);
}

void UAreaActionsPopupBase::TrelloClicked()
{
	OpenLink(TrelloUrl);
}

UButton* UAreaActionsPopupBase::AddLink(UVerticalBox* Footer, FName Name, const FText& Ask, const FText& Word, const FText& Tip, const TCHAR* IconFile)
{
	UWidgetTree* Tree = WidgetTree;
	UHorizontalBox* Line = Tree->ConstructWidget<UHorizontalBox>();
	UTextBlock* AskText = AreaActionsUI::MakeText(Tree, Ask, 12.0f, TEXT("Default"), FLinearColor(0.79f, 0.79f, 0.78f, 1.0f));
	AskText->SetAutoWrapText(false);
	UHorizontalBoxSlot* AskSlot = Line->AddChildToHorizontalBox(AskText);
	AskSlot->SetVerticalAlignment(VAlign_Center);
	AskSlot->SetPadding(FMargin(0.0f, 0.0f, 8.0f, 0.0f));
	UButton* Link = Tree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
	FButtonStyle Style;
	Style.SetNormal(FSlateRoundedBoxBrush(AreaActionsUI::Dark, 3.0f));
	Style.SetHovered(FSlateRoundedBoxBrush(AreaActionsUI::Dark * 2.0f, 3.0f));
	Style.SetPressed(FSlateRoundedBoxBrush(AreaActionsUI::Orange, 3.0f));
	Style.SetNormalPadding(FMargin(8.0f, 3.0f));
	Style.SetPressedPadding(FMargin(8.0f, 3.0f));
	Link->SetStyle(Style);
	Link->SetCursor(EMouseCursor::Hand);
	Link->SetToolTipText(Tip);
	UHorizontalBox* Content = Tree->ConstructWidget<UHorizontalBox>();
	if (UTexture2D* Icon = LoadIcon(IconFile))
	{
		constexpr double Height = 16.0;
		FSlateBrush Brush;
		Brush.SetResourceObject(Icon);
		Brush.ImageSize = FVector2D(Height * Icon->GetSizeX() / FMath::Max(1, Icon->GetSizeY()), Height);
		UImage* Image = Tree->ConstructWidget<UImage>(UImage::StaticClass(), *(Name.ToString() + TEXT("Icon")));
		Image->SetBrush(Brush);
		UHorizontalBoxSlot* IconSlot = Content->AddChildToHorizontalBox(Image);
		IconSlot->SetVerticalAlignment(VAlign_Center);
		IconSlot->SetPadding(FMargin(0.0f, 0.0f, 6.0f, 0.0f));
	}
	UTextBlock* WordText = AreaActionsUI::MakeText(Tree, Word, 12.0f);
	WordText->SetAutoWrapText(false);
	Content->AddChildToHorizontalBox(WordText)->SetVerticalAlignment(VAlign_Center);
	Link->AddChild(Content);
	Line->AddChildToHorizontalBox(Link)->SetVerticalAlignment(VAlign_Center);
	UVerticalBoxSlot* LineSlot = Footer->AddChildToVerticalBox(Line);
	LineSlot->SetHorizontalAlignment(HAlign_Right);
	LineSlot->SetPadding(FMargin(0.0f, 4.0f, 0.0f, 0.0f));
	return Link;
}

FText UAreaActionsPopupBase::GetTitle() const
{
	FString Version;
	const UGameInstance* Instance = GetGameInstance();
	FModInfo Info;
	if (UModLoadingLibrary* Mods = Instance ? Instance->GetSubsystem<UModLoadingLibrary>() : nullptr; Mods && Mods->GetLoadedModInfo(TEXT("AreaActionsReborn"), Info))
	{
		Version = Info.Version.ToString();
	}
	return FText::Format(LOCTEXT("PopupTitle", "Area Actions v{Version}"), FFormatNamedArguments{ { TEXT("Version"), FText::FromString(Version) } });
}

UWidget* UAreaActionsPopupBase::BuildContent()
{
	UWidgetTree* Tree = WidgetTree;
	auto Mark = [Tree](UWidget* Content)
	{
		UBorder* Border = Tree->ConstructWidget<UBorder>();
		Border->SetPadding(FMargin(4.0f));
		Border->SetBrush(FSlateNoResource());
		Border->SetContent(Content);
		return Border;
	};
	UVerticalBox* Root = Tree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("MenuRoot"));

	// Fly and Help
	UHorizontalBox* Top = Tree->ConstructWidget<UHorizontalBox>();
	FlyWidget = AreaActionsUI::MakeButton(Tree, TEXT("FlyButton"), FText::GetEmpty(), this, GET_FUNCTION_NAME_CHECKED(UAreaActionsPopupBase, FlyClicked));
	UWidget* Help = AreaActionsUI::MakeButton(Tree, TEXT("HelpButton"), LOCTEXT("Help", "Help"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionsPopupBase, HelpClicked));
	UBorder* FlyMark = Mark(FlyWidget);
	UBorder* HelpMark = Mark(Help);
	Top->AddChildToHorizontalBox(FlyMark);
	Top->AddChildToHorizontalBox(Tree->ConstructWidget<USpacer>())->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	Top->AddChildToHorizontalBox(HelpMark);
	Root->AddChildToVerticalBox(Top)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 8.0f));

	// The selection modes and the actions, side by side
	UHorizontalBox* Columns = Tree->ConstructWidget<UHorizontalBox>();
	UVerticalBox* States = nullptr;
	UVerticalBox* Actions = nullptr;
	UVerticalBox* StatesColumn = Tree->ConstructWidget<UVerticalBox>();
	StatesColumn->AddChildToVerticalBox(AreaActionsUI::MakeHeading(Tree, LOCTEXT("SelectionHeading", "Area selection")));
	if (UUserWidget* Scroll = AreaActionsUI::MakeScroll(Tree, States))
	{
		StatesColumn->AddChildToVerticalBox(Scroll)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	}
	UVerticalBox* ActionsColumn = Tree->ConstructWidget<UVerticalBox>();
	ActionsColumn->AddChildToVerticalBox(AreaActionsUI::MakeHeading(Tree, LOCTEXT("ActionsHeading", "Actions")));
	if (UUserWidget* Scroll = AreaActionsUI::MakeScroll(Tree, Actions))
	{
		ActionsColumn->AddChildToVerticalBox(Scroll)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	}
	UBorder* StatesMark = Mark(StatesColumn);
	UBorder* ActionsMark = Mark(ActionsColumn);
	UHorizontalBoxSlot* LeftSlot = Columns->AddChildToHorizontalBox(StatesMark);
	LeftSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	LeftSlot->SetPadding(FMargin(0.0f, 0.0f, 10.0f, 0.0f));
	Columns->AddChildToHorizontalBox(ActionsMark)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	Root->AddChildToVerticalBox(Columns)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	Marks = { FlyMark, HelpMark, StatesMark, ActionsMark };

	// Selection modes: the Blueprint dispatcher's enum, all but its last value (the original hid it too)
	const FMulticastDelegateProperty* StateDispatcher = FindFProperty<FMulticastDelegateProperty>(GetClass(), TEXT("BuildStatusSelected"));
	const FProperty* StateParam = StateDispatcher && StateDispatcher->SignatureFunction ? CastField<FProperty>(StateDispatcher->SignatureFunction->ChildProperties) : nullptr;
	const UEnum* Enum = nullptr;
	if (const FByteProperty* ByteParam = CastField<FByteProperty>(StateParam))
	{
		Enum = ByteParam->Enum;
	}
	else if (const FEnumProperty* EnumParam = CastField<FEnumProperty>(StateParam))
	{
		Enum = EnumParam->GetEnum();
	}
	if (!Enum)
	{
		UE_LOG(LogAreaActionsCpp, Error, TEXT("%s: no BuildStatusSelected(enum)"), *GetClass()->GetName());
	}
	for (int32 Index = 0; Enum && States && Index < Enum->NumEnums() - 1; ++Index)
	{
		const FString Name = Enum->GetNameStringByIndex(Index);
		// Nor the modes that set the area's bottom (6) and top (7): the area gets both by itself and its walls are dragged
		if (Name.EndsWith(TEXT("NewEnumerator15")) || Name.EndsWith(TEXT("NewEnumerator6")) || Name.EndsWith(TEXT("NewEnumerator7")))
		{
			continue;
		}
		const uint8 Value = static_cast<uint8>(Enum->GetValueByIndex(Index));
		UUserWidget* Button = AreaActionsUI::MakeListButton(Tree, *FString::Printf(TEXT("State_%d"), Value), StateText(TEXT("StateToTitle"), Value),
			StateText(TEXT("StateToDescription"), Value), nullptr, States, this, GET_FUNCTION_NAME_CHECKED(UAreaActionsPopupBase, StateClicked));
		if (Button)
		{
			States->AddChildToVerticalBox(Button);
			StateButtons.Add(Button, Value);
		}
	}

	// Actions: the world module's list, each with its Blueprint's Title and Description
	TArray<TSubclassOf<AAreaActionBase>> Available;
	if (AAreaActionsEquipment* Tool = Cast<AAreaActionsEquipment>(mInteractObject))
	{
		Tool->GetAvailableActions(Available);
	}
	for (const TSubclassOf<AAreaActionBase>& Class : Available)
	{
		const UObject* Default = Class ? Class->GetDefaultObject() : nullptr;
		UUserWidget* Button = Default && Actions ? AreaActionsUI::MakeListButton(Tree, *(TEXT("Action_") + Class->GetName()), ReadText(Default, TEXT("Title")),
			ReadText(Default, TEXT("Description")), nullptr, Actions, this, GET_FUNCTION_NAME_CHECKED(UAreaActionsPopupBase, ActionClicked)) : nullptr;
		if (Button)
		{
			Actions->AddChildToVerticalBox(Button);
			ActionButtons.Add(Button, Class.Get());
		}
	}

	// The help: one step at a time under the lists, with the part it is about outlined. The size of the game's popup text: the longest step
	// and all of the mod's own actions fit into the window without scrolling
	constexpr float HelpFont = 12.0f;
	TutorialBox = Tree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("TutorialWidget"));
	TutorialBox->SetBrush(FSlateRoundedBoxBrush(AreaActionsUI::Darker, 0.0f, AreaActionsUI::Orange, 2.0f));
	TutorialBox->SetPadding(FMargin(14.0f, 6.0f));
	UVerticalBox* Steps = Tree->ConstructWidget<UVerticalBox>();
	TutorialTextBlock = AreaActionsUI::MakeText(Tree, FText::GetEmpty(), HelpFont, TEXT("Default"), FLinearColor::White, TEXT("TutorialText"));
	// Every step's text lies unseen under the shown one: the window keeps the height of the longest, the buttons stay under the mouse.
	// Transparent, not hidden: a hidden text is not laid out, so it never wraps
	UOverlay* Texts = Tree->ConstructWidget<UOverlay>();
	for (const FText& Message : ReadArray<FText, FTextProperty>(this, TEXT("HelpMessages"), [](const FTextProperty* Inner, const void* Value) { return Inner->GetPropertyValue(Value); }))
	{
		UTextBlock* Room = AreaActionsUI::MakeText(Tree, Message, HelpFont, TEXT("Default"), FLinearColor::Transparent);
		Room->SetVisibility(ESlateVisibility::HitTestInvisible);
		Texts->AddChildToOverlay(Room)->SetHorizontalAlignment(HAlign_Fill);
	}
	Texts->AddChildToOverlay(TutorialTextBlock)->SetHorizontalAlignment(HAlign_Fill);
	Steps->AddChildToVerticalBox(Texts)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 6.0f));
	UHorizontalBox* StepButtons = Tree->ConstructWidget<UHorizontalBox>();
	StepButtons->AddChildToHorizontalBox(Tree->ConstructWidget<USpacer>())->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	PrevWidget = AreaActionsUI::MakeButton(Tree, TEXT("TutorialPrev"), LOCTEXT("HelpPrevious", "Previous"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionsPopupBase, PrevClicked));
	NextWidget = AreaActionsUI::MakeButton(Tree, TEXT("TutorialNext"), FText::GetEmpty(), this, GET_FUNCTION_NAME_CHECKED(UAreaActionsPopupBase, NextClicked), true);
	StepButtons->AddChildToHorizontalBox(PrevWidget)->SetPadding(FMargin(0.0f, 0.0f, 8.0f, 0.0f));
	StepButtons->AddChildToHorizontalBox(NextWidget);
	Steps->AddChildToVerticalBox(StepButtons);
	TutorialBox->SetContent(Steps);
	TutorialBox->SetVisibility(ESlateVisibility::Collapsed);
	Root->AddChildToVerticalBox(TutorialBox)->SetPadding(FMargin(0.0f, 6.0f, 0.0f, 0.0f));

	// Between the lists and the links, while the help's own frame is not there
	LinksLine = AreaActionsUI::MakeLine(Tree, TEXT("LinksLine"));
	Root->AddChildToVerticalBox(LinksLine)->SetPadding(FMargin(4.0f, 4.0f, 4.0f, 4.0f));

	// Bottom right, under the lists and the help
	UVerticalBox* Footer = Tree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Links"));
	AddLink(Footer, TEXT("DiscordLink"), LOCTEXT("DiscordAsk", "Bug report or idea? Find me on"), INVTEXT("Discord"), LOCTEXT("DiscordTip", "Opens the author's Discord profile in your browser"),
		TEXT("Discord-Symbol-White.png"))->OnClicked.AddDynamic(this, &UAreaActionsPopupBase::DiscordClicked);
	AddLink(Footer, TEXT("TrelloLink"), LOCTEXT("TrelloAsk", "Follow Area Actions Reborn's progress on"), INVTEXT("Trello"), LOCTEXT("TrelloTip", "Opens the mod's Trello board in your browser"),
		TEXT("Trello_icon.png"))->OnClicked.AddDynamic(this, &UAreaActionsPopupBase::TrelloClicked);
	UVerticalBoxSlot* FooterSlot = Root->AddChildToVerticalBox(Footer);
	FooterSlot->SetHorizontalAlignment(HAlign_Right);
	FooterSlot->SetPadding(FMargin(0.0f, 6.0f, 4.0f, 0.0f));

	UpdateFlyText();
	UpdateTutorial();
	return Root;
}

void UAreaActionsPopupBase::Broadcast(FName Dispatcher, TFunctionRef<void(FProperty*, void*)> SetParam)
{
	FMulticastDelegateProperty* Property = FindFProperty<FMulticastDelegateProperty>(GetClass(), Dispatcher);
	UFunction* Signature = Property ? Property->SignatureFunction : nullptr;
	FProperty* Param = Signature ? CastField<FProperty>(Signature->ChildProperties) : nullptr;
	if (!Param)
	{
		UE_LOG(LogAreaActionsCpp, Error, TEXT("%s: no dispatcher %s with a parameter"), *GetClass()->GetName(), *Dispatcher.ToString());
		return;
	}
	TArray<uint8> Params;
	Params.SetNumZeroed(Signature->ParmsSize);
	SetParam(Param, Params.GetData());
	Property->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this)->ProcessMulticastDelegate<UObject>(Params.GetData());
}

void UAreaActionsPopupBase::StateClicked(int32 Index, UUserWidget* Button)
{
	const uint8* Value = StateButtons.Find(Button);
	if (!Value || bActed)
	{
		return;
	}
	bActed = true;
	UE_LOG(LogAreaActionsCpp, Display, TEXT("Menu: selection mode %d"), *Value);
	bHasResult = true;
	Broadcast(TEXT("BuildStatusSelected"), [Value](FProperty* Param, void* Params)
	{
		if (const FEnumProperty* Enum = CastField<FEnumProperty>(Param))
		{
			Enum->GetUnderlyingProperty()->SetIntPropertyValue(Enum->ContainerPtrToValuePtr<void>(Params), static_cast<int64>(*Value));
		}
		else if (FNumericProperty* Number = CastField<FNumericProperty>(Param))
		{
			Number->SetIntPropertyValue(Number->ContainerPtrToValuePtr<void>(Params), static_cast<int64>(*Value));
		}
	});
}

void UAreaActionsPopupBase::ActionClicked(int32 Index, UUserWidget* Button)
{
	const TObjectPtr<UClass>* Class = ActionButtons.Find(Button);
	if (!Class || bActed)
	{
		return;
	}
	bActed = true;
	UE_LOG(LogAreaActionsCpp, Display, TEXT("Menu: action %s"), *GetNameSafe(*Class));
	bHasResult = true;
	UClass* Value = *Class;
	Broadcast(TEXT("ActionSelected"), [Value](FProperty* Param, void* Params)
	{
		if (FObjectPropertyBase* Object = CastField<FObjectPropertyBase>(Param))
		{
			Object->SetObjectPropertyValue_InContainer(Params, Value);
		}
	});
}

void UAreaActionsPopupBase::FlyClicked()
{
	if (AAreaActionsEquipment* Tool = Cast<AAreaActionsEquipment>(mInteractObject))
	{
		Tool->ToggleFlying();
	}
	UpdateFlyText();
}

void UAreaActionsPopupBase::UpdateFlyText()
{
	const APlayerController* Player = GetOwningPlayer();
	const ACharacter* Character = Player ? Cast<ACharacter>(Player->GetPawn()) : nullptr;
	AreaActionsUI::SetButtonText(FlyWidget, Character && AAreaActionsEquipment::IsFlying(Character) ? LOCTEXT("FlyOff", "Disable flying") : LOCTEXT("FlyOn", "Enable flying"));
}

void UAreaActionsPopupBase::HelpClicked()
{
	ShowHelp();
}

void UAreaActionsPopupBase::ShowHelp()
{
	TutorialStep = 0;
	UpdateTutorial();
}

void UAreaActionsPopupBase::PrevClicked()
{
	if (TutorialStep > 0)
	{
		--TutorialStep;
		UpdateTutorial();
	}
}

void UAreaActionsPopupBase::NextClicked()
{
	const TArray<FText> Messages = ReadArray<FText, FTextProperty>(this, TEXT("HelpMessages"), [](const FTextProperty* Inner, const void* Value) { return Inner->GetPropertyValue(Value); });
	if (TutorialStep == INDEX_NONE)
	{
		return;
	}
	if (Messages.IsValidIndex(TutorialStep + 1))
	{
		++TutorialStep;
		UpdateTutorial();
		return;
	}
	// Done: the help does not show by itself again (the player's settings file)
	TutorialStep = INDEX_NONE;
	UpdateTutorial();
	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(this, AAreaActionsTutorialSubsystem::StaticClass(), Found);
	if (AAreaActionsTutorialSubsystem* Tutorial = Found.IsEmpty() ? nullptr : Cast<AAreaActionsTutorialSubsystem>(Found[0]))
	{
		Tutorial->HelpDone();
	}
}

void UAreaActionsPopupBase::UpdateTutorial()
{
	const TArray<FText> Messages = ReadArray<FText, FTextProperty>(this, TEXT("HelpMessages"), [](const FTextProperty* Inner, const void* Value) { return Inner->GetPropertyValue(Value); });
	const bool bShown = Messages.IsValidIndex(TutorialStep);
	if (TutorialBox)
	{
		TutorialBox->SetVisibility(bShown ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
	if (LinksLine)
	{
		LinksLine->SetVisibility(bShown ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}
	if (TutorialTextBlock)
	{
		TutorialTextBlock->SetText(bShown ? Messages[TutorialStep] : FText::GetEmpty());
	}
	AreaActionsUI::SetButtonText(NextWidget, TutorialStep == Messages.Num() - 1 ? ReadText(this, TEXT("DoneText")) : ReadText(this, TEXT("NextText")));
	AreaActionsUI::SetButtonEnabled(PrevWidget, TutorialStep > 0);
	for (int32 Index = 0; Index < Marks.Num() && Index < MarkCount; ++Index)
	{
		const TArray<int32> Steps = ReadArray<int32, FIntProperty>(this, MarkLists[Index], [](const FIntProperty* Inner, const void* Value) { return Inner->GetPropertyValue(Value); });
		const bool bMarked = bShown && Steps.Contains(TutorialStep);
		if (Marks[Index])
		{
			if (bMarked)
			{
				Marks[Index]->SetBrush(FSlateRoundedBoxBrush(FLinearColor::Transparent, 0.0f, AreaActionsUI::Orange, 2.0f));
			}
			else
			{
				Marks[Index]->SetBrush(FSlateNoResource());
			}
		}
	}
}

#undef LOCTEXT_NAMESPACE

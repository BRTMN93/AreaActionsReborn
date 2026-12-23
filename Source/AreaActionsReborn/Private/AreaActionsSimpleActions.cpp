#include "AreaActionsSimpleActions.h"
#include "AreaActionsLog.h"
#include "AreaActionsRCO.h"
#include "AreaActionsEquipment.h"
#include "AreaActionsServerSubsystem.h"
#include "Equipment/FGBuildGun.h"
#include "Equipment/FGBuildGunDismantle.h"
#include "FGLightweightBuildableSubsystem.h"
#include "TimerManager.h"
#include "FGCharacterPlayer.h"
#include "FGInventoryComponent.h"
#include "Buildables/FGBuildable.h"
#include "FGRecipe.h"
#include "Resources/FGItemDescriptor.h"

#define LOCTEXT_NAMESPACE "AreaActions"

namespace
{
	// "3 Constructors, 2 Assemblers"
	FText CountsText(const FAreaActionsResult& Result)
	{
		TArray<FString> Parts;
		for (const FAreaActionsClassCount& Entry : Result.Counts)
		{
			FText Name = FText::FromString(GetNameSafe(Entry.Class));
			const FTextProperty* DisplayName = Entry.Class ? FindFProperty<FTextProperty>(Entry.Class, TEXT("mDisplayName")) : nullptr;
			if (DisplayName)
			{
				Name = DisplayName->GetPropertyValue_InContainer(Entry.Class->GetDefaultObject());
			}
			Parts.Add(FText::Format(LOCTEXT("ClassCount", "{count} {machine}s"), FFormatNamedArguments{ { TEXT("count"), Entry.Count }, { TEXT("machine"), Name } }).ToString());
		}
		return FText::FromString(FString::Join(Parts, TEXT(", ")));
	}

	// The sentences on the return crates: none without a crate, where they stand, and the items no crate could take
	FText CratesText(const FAreaActionsResult& Result)
	{
		TArray<FText> Parts;
		const FFormatNamedArguments Arguments{ { TEXT("Crates"), Result.Crates }, { TEXT("Away"), Result.CratesAway }, { TEXT("Lost"), Result.Lost } };
		if (Result.Crates > 0 && Result.CratesAway == 0)
		{
			Parts.Add(FText::Format(LOCTEXT("CratesNear", "The items are in {Crates} {Crates}|plural(one=crate,other=crates) next to you."), Arguments));
		}
		else if (Result.Crates > 0)
		{
			Parts.Add(FText::Format(LOCTEXT("CratesAway", "The items are in {Crates} {Crates}|plural(one=crate,other=crates); {Away} could not be placed next to you and {Away}|plural(one=stands,other=stand) by the buildings."), Arguments));
		}
		if (Result.Lost > 0)
		{
			Parts.Add(FText::Format(LOCTEXT("CratesLost", "{Lost} items were lost: no crate could be placed."), Arguments));
		}
		return FText::Join(FText::FromString(TEXT(" ")), Parts);
	}

	// "3 Iron Plate, 1 Concrete"
	FText MissingText(const FAreaActionsResult& Result)
	{
		TArray<FString> Parts;
		for (const FAreaActionsClassCount& Entry : Result.Missing)
		{
			Parts.Add(FString::Printf(TEXT("%d %s"), Entry.Count, *UFGItemDescriptor::GetItemName(TSubclassOf<UFGItemDescriptor>(Entry.Class)).ToString()));
		}
		return FText::FromString(FString::Join(Parts, TEXT(", ")));
	}

	// "{Message} {Crates}", without a trailing space when there is nothing about crates
	FText WithCrates(const FText& Message, const FAreaActionsResult& Result)
	{
		const FText Crates = CratesText(Result);
		return Crates.IsEmpty() ? Message : FText::Format(LOCTEXT("WithCrates", "{0} {1}"), Message, Crates);
	}
}

void UAreaActionSetRecipe::Start()
{
	AAreaActionBase* Shell = GetShell();
	UUserWidget* Window = Shell->OpenWindow(Shell->ParamsWidgetClass);
	if (!AAreaActionBase::BindWindowEvent(Window, TEXT("OnRecipeSelected"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionSetRecipe, Selected))
		|| !AAreaActionBase::BindWindowEvent(Window, TEXT("WidgetCanceled"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionSetRecipe, Canceled)))
	{
		Shell->Finish();
	}
}

void UAreaActionSetRecipe::Selected(TSubclassOf<UFGRecipe> InRecipe)
{
	AAreaActionBase* Shell = GetActiveShell();
	UAreaActionsRCO* Rco = Shell ? Shell->GetRco() : nullptr;
	if (!Rco)
	{
		return;
	}
	const int32 Id = Shell->BeginRequest();
	if (Id != INDEX_NONE)
	{
		Recipe = InRecipe;
		Rco->ServerSetRecipe(Id, Shell->GetArea(), InRecipe);
	}
}

void UAreaActionSetRecipe::Canceled()
{
	if (AAreaActionBase* Shell = GetActiveShell())
	{
		Shell->Finish();
	}
}

void UAreaActionSetRecipe::OnResult(const FAreaActionsResult& Result)
{
	AAreaActionBase* Shell = GetShell();
	if (Shell->ShowFailure(Result.Code))
	{
		return;
	}
	const FText RecipeName = UFGRecipe::GetRecipeName(Recipe);
	switch (Result.Code)
	{
	case EAreaActionsResultCode::NothingInArea:
		Shell->ShowMessage(LOCTEXT("RecipeFailTitle", "Couldn't set recipe!"),
			FText::Format(LOCTEXT("RecipeNoMachine", "No machine in the area accepts {recipe}"), FFormatNamedArguments{ { TEXT("recipe"), RecipeName } }));
		break;
	case EAreaActionsResultCode::AlreadySet:
		Shell->ShowMessage(LOCTEXT("RecipeAlreadyTitle", "Recipes already set"),
			FText::Format(LOCTEXT("RecipeAlready", "All machines in the area already use {recipe}"), FFormatNamedArguments{ { TEXT("recipe"), RecipeName } }));
		break;
	default:
	{
		FText Message = FText::Format(LOCTEXT("RecipeSet", "Set recipe to {recipe} for {machines}"), FFormatNamedArguments{ { TEXT("recipe"), RecipeName }, { TEXT("machines"), CountsText(Result) } });
		if (Result.Items > 0)
		{
			Message = FText::Format(LOCTEXT("RecipeItems", "{message}. {items} items were taken from the machines."),
				FFormatNamedArguments{ { TEXT("message"), Message }, { TEXT("items"), Result.Items } });
		}
		Shell->ShowMessage(LOCTEXT("RecipeSetTitle", "Recipes set!"), WithCrates(Message, Result));
	}
	}
}

void UAreaActionClearInventories::Start()
{
	AAreaActionBase* Shell = GetShell();
	if (!Shell->OpenChoice(LOCTEXT("ClearConfirmTitle", "Confirm Clear Inventories"),
		LOCTEXT("ClearAsk", "Clear ALL the inventories in the selected area? The items can be deleted or moved to a crate next to you."),
		LOCTEXT("ClearDelete", "Delete items"), LOCTEXT("ClearToCrate", "Move to crate"),
		this, GET_FUNCTION_NAME_CHECKED(UAreaActionClearInventories, Delete), GET_FUNCTION_NAME_CHECKED(UAreaActionClearInventories, ToCrate)))
	{
		Shell->Finish();
	}
}

void UAreaActionClearInventories::Delete()
{
	Send(false);
}

void UAreaActionClearInventories::ToCrate()
{
	Send(true);
}

void UAreaActionClearInventories::Send(bool bInToCrate)
{
	AAreaActionBase* Shell = GetActiveShell();
	if (UAreaActionsRCO* Rco = Shell ? Shell->GetRco() : nullptr)
	{
		if (const int32 Id = Shell->BeginRequest(); Id != INDEX_NONE)
		{
			bToCrate = bInToCrate;
			Rco->ServerClearInventories(Id, Shell->GetArea(), bInToCrate);
		}
	}
}
void UAreaActionClearInventories::OnResult(const FAreaActionsResult& Result)
{
	AAreaActionBase* Shell = GetShell();
	if (!Shell->ShowFailure(Result.Code))
	{
		FNumberFormattingOptions OneDecimal;
		OneDecimal.MaximumFractionalDigits = 1;
		const FFormatNamedArguments Arguments{ { TEXT("Count"), Result.Buildings }, { TEXT("ItemReturnCount"), Result.Items },
			{ TEXT("Fluid"), FText::AsNumber(Result.Fluid / 1000.0, &OneDecimal) } };
		FText Message = bToCrate
			? WithCrates(FText::Format(LOCTEXT("ClearedToCrate", "Cleared {Count} buildings taking a total of {ItemReturnCount} items."), Arguments), Result)
			: FText::Format(LOCTEXT("Cleared", "Cleared {Count} buildings deleting a total of {ItemReturnCount} items."), Arguments);
		if (Result.Fluid > 0)
		{
			// Fluids are shown apart, in m3 as the game shows them; they never go into the crate
			Message = FText::Format(LOCTEXT("ClearedFluid", "{Message} {Fluid} m³ of fluids were deleted."),
				FFormatNamedArguments{ { TEXT("Message"), Message }, { TEXT("Fluid"), Arguments[TEXT("Fluid")] } });
		}
		Shell->ShowMessage(LOCTEXT("ClearTitle", "Clear complete"), Message);
	}
}

void UAreaActionMassDismantle::Start()
{
	AAreaActionBase* Shell = GetShell();
	// "No Build Cost" as the game reads it for this player; the server reads it again for itself
	const AFGCharacterPlayer* Character = Cast<AFGCharacterPlayer>(Shell->GetEquipment() ? Shell->GetEquipment()->GetInstigator() : nullptr);
	const UFGInventoryComponent* Inventory = Character ? Character->GetInventory() : nullptr;
	bool bOpened;
	if (Inventory && Inventory->GetNoBuildCost())
	{
		// With "No Build Cost" the game gives back no build cost, only what the buildings hold
		bOpened = Shell->OpenChoice(LOCTEXT("DismantleConfirmTitle", "Confirm Mass Dismantle"),
			LOCTEXT("DismantleAskNoCost", "Dismantle everything in the selected area? \"No Build Cost\" is on, so the buildings' cost does not come back: only what they hold goes to crates next to you."),
			{ { LOCTEXT("DismantleOk", "OK"), GET_FUNCTION_NAME_CHECKED(UAreaActionMassDismantle, ToCrate) },
				{ LOCTEXT("DismantleCancel", "Cancel"), GET_FUNCTION_NAME_CHECKED(UAreaActionMassDismantle, Cancel) } }, this);
	}
	else
	{
		bOpened = Shell->OpenChoice(LOCTEXT("DismantleConfirmTitle", "Confirm Mass Dismantle"),
			LOCTEXT("DismantleAsk3", "Dismantle everything in the selected area? The refund goes to crates next to you: all of it, the build cost only (with power shards and somersloops, without what machines and containers hold), or none."),
			{ { LOCTEXT("DismantleToCrate", "Refund to crate"), GET_FUNCTION_NAME_CHECKED(UAreaActionMassDismantle, ToCrate) },
				{ LOCTEXT("DismantleNoRefund", "No refund"), GET_FUNCTION_NAME_CHECKED(UAreaActionMassDismantle, NoRefund) },
				{ LOCTEXT("DismantleCostOnly", "Cost only"), GET_FUNCTION_NAME_CHECKED(UAreaActionMassDismantle, CostOnly) } }, this);
	}
	if (!bOpened)
	{
		Shell->Finish();
	}
}

void UAreaActionMassDismantle::ToCrate()
{
	Send(EAreaActionsDismantleRefund::All);
}

void UAreaActionMassDismantle::NoRefund()
{
	Send(EAreaActionsDismantleRefund::None);
}

void UAreaActionMassDismantle::CostOnly()
{
	Send(EAreaActionsDismantleRefund::CostOnly);
}

void UAreaActionMassDismantle::Cancel()
{
	// Nothing to send: the question's Cancel answer ends the action (AAreaActionBase::OpenChoice)
}

void UAreaActionMassDismantle::Send(EAreaActionsDismantleRefund InRefund)
{
	AAreaActionBase* Shell = GetActiveShell();
	if (UAreaActionsRCO* Rco = Shell ? Shell->GetRco() : nullptr)
	{
		if (const int32 Id = Shell->BeginRequest(); Id != INDEX_NONE)
		{
			bToCrate = InRefund != EAreaActionsDismantleRefund::None;
			Rco->ServerDismantle(Id, Shell->GetArea(), InRefund);
		}
	}
}

void UAreaActionMassDismantle::OnResult(const FAreaActionsResult& Result)
{
	AAreaActionBase* Shell = GetShell();
	if (Shell->ShowFailure(Result.Code))
	{
		return;
	}
	FNumberFormattingOptions OneDecimal;
	OneDecimal.MaximumFractionalDigits = 1;
	const FFormatNamedArguments Arguments{ { TEXT("Count"), Result.Buildings }, { TEXT("Items"), Result.Items }, { TEXT("Skipped"), Result.Skipped },
		{ TEXT("Fluid"), FText::AsNumber(Result.Fluid / 1000.0, &OneDecimal) } };
	const FText Skipped = Result.Skipped > 0
		? FText::Format(LOCTEXT("DismantleSkipped", "{Skipped} {Skipped}|plural(one=building,other=buildings) the game does not let you dismantle {Skipped}|plural(one=was,other=were) left."), Arguments)
		: FText::GetEmpty();
	if (Result.Code == EAreaActionsResultCode::NothingInArea)
	{
		const FText Nothing = LOCTEXT("DismantleNothing", "Nothing in the area could be dismantled.");
		Shell->ShowMessage(LOCTEXT("DismantleFailTitle", "Couldn't dismantle!"), Skipped.IsEmpty() ? Nothing : FText::Format(LOCTEXT("WithSkipped", "{0} {1}"), Nothing, Skipped));
		return;
	}
	TArray<FText> Parts{ FText::Format(LOCTEXT("Dismantled", "Dismantled {Count} buildings."), Arguments) };
	if (bToCrate)
	{
		Parts.Add(FText::Format(LOCTEXT("DismantleRefund", "{Items} items were refunded."), Arguments));
		if (const FText Crates = CratesText(Result); !Crates.IsEmpty())
		{
			Parts.Add(Crates);
		}
		if (Result.Fluid > 0)
		{
			Parts.Add(FText::Format(LOCTEXT("DismantleFluid", "{Fluid} m³ of fluids were lost."), Arguments));
		}
	}
	else
	{
		Parts.Add(LOCTEXT("DismantleNoRefundDone", "Nothing was refunded."));
	}
	if (!Skipped.IsEmpty())
	{
		Parts.Add(Skipped);
	}
	Shell->ShowMessage(LOCTEXT("DismantleTitle", "Dismantle complete"), FText::Join(FText::FromString(TEXT(" ")), Parts));
}

void UAreaActionUndoDismantle::Start()
{
	AAreaActionBase* Shell = GetShell();
	if (!Shell->OpenChoice(LOCTEXT("UndoTitle", "Undo Mass Dismantle"),
		LOCTEXT("UndoAsk", "Put everything your last Mass Dismantle took down back in place, with its settings, connections and contents? What the refund gave you is taken from its crates and your inventory."),
		{ { LOCTEXT("UndoOk", "Undo"), GET_FUNCTION_NAME_CHECKED(UAreaActionUndoDismantle, Undo) },
			{ LOCTEXT("DismantleCancel", "Cancel"), GET_FUNCTION_NAME_CHECKED(UAreaActionUndoDismantle, Cancel) } }, this))
	{
		Shell->Finish();
	}
}

void UAreaActionUndoDismantle::Undo()
{
	AAreaActionBase* Shell = GetActiveShell();
	if (UAreaActionsRCO* Rco = Shell ? Shell->GetRco() : nullptr)
	{
		if (const int32 Id = Shell->BeginRequest(); Id != INDEX_NONE)
		{
			Rco->ServerUndoDismantle(Id);
		}
	}
}

void UAreaActionUndoDismantle::Cancel()
{
	// Nothing to send: the question's Cancel answer ends the action (AAreaActionBase::OpenChoice)
}

void UAreaActionUndoDismantle::OnResult(const FAreaActionsResult& Result)
{
	AAreaActionBase* Shell = GetShell();
	if (Shell->ShowFailure(Result.Code))
	{
		return;
	}
	const FText FailTitle = LOCTEXT("UndoFailTitle", "Couldn't undo!");
	if (Result.Code == EAreaActionsResultCode::NothingToUndo)
	{
		Shell->ShowMessage(FailTitle, LOCTEXT("UndoNothing", "Nothing to undo. Only your last Mass Dismantle since the game was loaded can be undone."));
		return;
	}
	if (Result.Code == EAreaActionsResultCode::MissingItems)
	{
		Shell->ShowMessage(FailTitle, FText::Format(LOCTEXT("UndoMissing", "Items are missing from the refund crates and your inventory: {0}. Nothing was changed."), MissingText(Result)));
		return;
	}
	const FFormatNamedArguments Arguments{ { TEXT("Count"), Result.Buildings }, { TEXT("Items"), Result.Items }, { TEXT("Skipped"), Result.Skipped } };
	FText Message = FText::Format(LOCTEXT("Undone", "{Count} {Count}|plural(one=building is,other=buildings are) back. {Items} items were taken."), Arguments);
	if (Result.Skipped > 0)
	{
		Message = FText::Format(LOCTEXT("WithSkipped", "{0} {1}"), Message,
			FText::Format(LOCTEXT("UndoSkipped", "{Skipped} {Skipped}|plural(one=building,other=buildings) could not be put back: the place is taken, or the game refused."), Arguments));
	}
	Shell->ShowMessage(LOCTEXT("UndoneTitle", "Dismantle undone"), Message);
}

// Of a frame, for gathering and marking (ms)
static constexpr double SelectSliceMs = 5.0;

struct UAreaActionSelectDismantle::FMarking
{
	TWeakObjectPtr<AFGCharacterPlayer> Player;
	TArray<AreaActionsBuildings::FSnapshot> Buildings;
	int32 Next = 0;
	int32 Marked = 0;
	int32 Refused = 0;
	// In the game's selection at the end of the last slice
	int32 Selected = 0;
	double Started = 0.0;
	double MaxMs = 0.0;
	// When a building was last added to the whole selection, and how long that took (s)
	double Whole = 0.0;
	double WholeTook = 0.0;
	bool bOut = false;
};

void UAreaActionSelectDismantle::Start()
{
	Gather();
}

void UAreaActionSelectDismantle::Gather()
{
	TOptional<FAreaActionsModTime> ModTime(InPlace);
	AAreaActionBase* Shell = GetActiveShell();
	if (!Shell)
	{
		return;
	}
	const APlayerController* Owner = Cast<APlayerController>(Shell->GetOwner());
	AFGCharacterPlayer* Player = Owner ? Cast<AFGCharacterPlayer>(Owner->GetPawn()) : nullptr;
	if (!Player || !Player->CanEquipBuildGunForDismantle())
	{
		Shell->ShowMessage(LOCTEXT("SelectNoneTitle", "Couldn't select"), LOCTEXT("SelectNoGun", "The Build Gun cannot be taken out now."));
		return;
	}
	if (!Collector.Step(Shell->GetWorld(), Shell->GetArea(), Buildings, FPlatformTime::Seconds() + SelectSliceMs / 1000.0))
	{
		Shell->GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &UAreaActionSelectDismantle::Gather));
		return;
	}
	if (Buildings.IsEmpty())
	{
		Shell->ShowMessage(LOCTEXT("SelectNoneTitle", "Couldn't select"), LOCTEXT("NoBuildings", "No buildings in the area"));
		return;
	}
	TSharedRef<FMarking> Marking = MakeShared<FMarking>();
	Marking->Player = Player;
	Marking->Buildings = MoveTemp(Buildings);
	Marking->Started = FPlatformTime::Seconds();
	UWorld* World = Shell->GetWorld();
	TSharedRef<TFunction<void()>> Step = MakeShared<TFunction<void()>>();
	*Step = [World, Marking, Weak = TWeakPtr<TFunction<void()>>(Step)]()
	{
		if (Mark(*Marking))
		{
			World->GetTimerManager().SetTimerForNextTick([Step = Weak.Pin()]() { (*Step)(); });
		}
	};
	World->GetTimerManager().SetTimerForNextTick([Step]() { (*Step)(); });
	// The game's own key for the dismantle mode: it puts the tool away, which ends this action
	ModTime.Reset();
	const double Start = FPlatformTime::Seconds();
	Player->HotKeyDismantle();
	UE_LOG(LogAreaActionsCpp, Display, TEXT("Select for Dismantle: the game's key for the dismantle mode took %.1f ms"), (FPlatformTime::Seconds() - Start) * 1000.0);
}

UFGBuildGunStateDismantle* UAreaActionSelectDismantle::GetState(const AFGCharacterPlayer* Player)
{
	AFGBuildGun* Gun = Player && Player->IsBuildGunEquipped() ? Player->GetBuildGun() : nullptr;
	return Gun && Gun->IsInState(EBuildGunState::BGS_DISMANTLE) ? Cast<UFGBuildGunStateDismantle>(Gun->GetCurrentState()) : nullptr;
}

int32 UAreaActionSelectDismantle::GetLimit(const UFGBuildGunStateDismantle* State)
{
	return State ? State->GetMaxNumPendingDismantleActors() : 0;
}

int32 UAreaActionSelectDismantle::GetSelected(const UFGBuildGunStateDismantle* State)
{
	return State ? State->GetNumPendingDismantleActors(false) : 0;
}

bool UAreaActionSelectDismantle::Mark(FMarking& Marking)
{
	FAreaActionsModTime ModTime;
	AFGCharacterPlayer* Player = Marking.Player.Get();
	UFGBuildGunStateDismantle* State = GetState(Player);
	const double Start = FPlatformTime::Seconds();
	if (!State)
	{
		// The Build Gun comes out over a few frames (a client's through its server); put away again, the marking is over
		return Player && !Marking.bOut && Start - Marking.Started < 5.0;
	}
	if (!Marking.bOut)
	{
		Marking.bOut = true;
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Select for Dismantle: the Build Gun is out after %.2f s, its limit %d, %d buildings to mark"), Start - Marking.Started, GetLimit(State), Marking.Buildings.Num());
		// The whole area, and by hand as many more as the game allows. The game sets its own limit again when the mode begins
		State->mCurrentMultiDismantleLimit += Marking.Buildings.Num();
	}
	else if (Marking.Selected > 0 && GetSelected(State) == 0)
	{
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Select for Dismantle: the selection was dismantled or cleared, %d of %d marked"), Marking.Marked, Marking.Buildings.Num());
		return false;
	}
	AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(Player->GetWorld());
	const auto MarkNext = [&Marking, State, Lightweights](const TSet<const AActor*>& Held)
	{
		const AreaActionsBuildings::FSnapshot& Building = Marking.Buildings[Marking.Next++];
		AFGBuildable* Actor = Building.Actor.Get();
		if (Building.LightweightIndex != INDEX_NONE)
		{
			// The game's own stand-in actor, which its dismantle mode selects too when the player points at a lightweight building
			FRuntimeBuildableInstanceData* Data = Lightweights ? Lightweights->GetRuntimeDataForBuildableClassAndIndex(Building.Class, Building.LightweightIndex) : nullptr;
			bool bSpawned = false;
			const FInstanceToTemporaryBuildable* StandIn = Data && Data->IsValid() && Data->Transform.Equals(Building.Transform, 0.01)
				? Lightweights->FindOrSpawnBuildableForRuntimeData(Building.Class, Data, Building.LightweightIndex, bSpawned) : nullptr;
			Actor = StandIn ? StandIn->Buildable.Get() : nullptr;
		}
		const int32 Before = GetSelected(State);
		if (IsValid(Actor) && !Held.Contains(Actor) && !Actor->GetIsDismantled() && State->CanDismantleActor(Actor))
		{
			State->AddPendingDismantleActor(Actor);
		}
		const bool bMarked = GetSelected(State) > Before;
		(bMarked ? Marking.Marked : Marking.Refused)++;
		return bMarked;
	};
	// The game counts the refund of its whole selection again with every building added: thousands would take minutes. So a slice adds its
	// buildings to a list of their own, without telling the HUD, and one to the whole as long as that takes at most a tenth of the time. A
	// client's game asks the server each time: about 200 a second at most, far from the connection's limit of calls not confirmed yet
	const int32 Most = Player->IsNetMode(NM_Client) ? FMath::Max(1, FMath::RoundToInt32(200.0 * FMath::Min(0.1f, Player->GetWorld()->GetDeltaSeconds()))) : MAX_int32;
	TArray<TObjectPtr<AActor>>& Pending = State->mPendingDismantleActors;
	TArray<TObjectPtr<AActor>> All = MoveTemp(Pending);
	TSet<const AActor*> Held;
	Held.Reserve(All.Num());
	for (const TObjectPtr<AActor>& Each : All)
	{
		Held.Add(Each.Get());
	}
	const bool bNoBroadcast = State->mDisablePeekDismantleRefundsBroadcast;
	State->mDisablePeekDismantleRefundsBroadcast = true;
	for (int32 Count = 1; Count <= Most && Marking.Next + 1 < Marking.Buildings.Num() && FPlatformTime::Seconds() < Start + SelectSliceMs / 1000.0; ++Count)
	{
		Pending.Reset();
		if (MarkNext(Held))
		{
			All.Append(Pending);
			for (const TObjectPtr<AActor>& Each : Pending)
			{
				Held.Add(Each.Get());
			}
		}
	}
	State->mDisablePeekDismantleRefundsBroadcast = bNoBroadcast;
	Pending = MoveTemp(All);
	const double WholeStart = FPlatformTime::Seconds();
	// A client's game sends the whole selection to the server with it: twice a second at most
	const double Between = FMath::Max(10.0 * Marking.WholeTook, Player->IsNetMode(NM_Client) ? 0.5 : 0.0);
	if (Marking.Next + 1 >= Marking.Buildings.Num() || WholeStart - Marking.Whole > Between)
	{
		const bool bWhole = Marking.Next < Marking.Buildings.Num() && MarkNext(Held);
		if (!bWhole && Marking.Next >= Marking.Buildings.Num())
		{
			State->UpdatePeekDismantleRefunds(Player->GetInventory() && Player->GetInventory()->GetNoBuildCost());
			State->OnPendingDismantleActorsChanged.Broadcast();
		}
		Marking.Whole = FPlatformTime::Seconds();
		Marking.WholeTook = Marking.Whole - WholeStart;
	}
	Marking.Selected = GetSelected(State);
	Marking.MaxMs = FMath::Max(Marking.MaxMs, (FPlatformTime::Seconds() - Start) * 1000.0);
	if (Marking.Next < Marking.Buildings.Num())
	{
		return true;
	}
	UE_LOG(LogAreaActionsCpp, Display, TEXT("Select for Dismantle: %d of %d marked, %d refused, %d in the selection, limit %d, longest slice %.2f ms"), Marking.Marked, Marking.Buildings.Num(),
		Marking.Refused, GetSelected(State), GetLimit(State), Marking.MaxMs);
	return false;
}

void UAreaActionSetStationMode::Start()
{
	AAreaActionBase* Shell = GetShell();
	if (!Shell->OpenChoice(LOCTEXT("StationTitle", "Set Station Load/Unload"), LOCTEXT("StationAsk", "What should the stations in the area do?"),
		LOCTEXT("Load", "Load"), LOCTEXT("Unload", "Unload"),
		this, GET_FUNCTION_NAME_CHECKED(UAreaActionSetStationMode, Load), GET_FUNCTION_NAME_CHECKED(UAreaActionSetStationMode, Unload)))
	{
		Shell->Finish();
	}
}
void UAreaActionSetStationMode::Load()
{
	Send(true);
}

void UAreaActionSetStationMode::Unload()
{
	Send(false);
}

void UAreaActionSetStationMode::Send(bool bInLoad)
{
	AAreaActionBase* Shell = GetActiveShell();
	if (UAreaActionsRCO* Rco = Shell ? Shell->GetRco() : nullptr)
	{
		if (const int32 Id = Shell->BeginRequest(); Id != INDEX_NONE)
		{
			bLoad = bInLoad;
			Rco->ServerSetStationMode(Id, Shell->GetArea(), bInLoad);
		}
	}
}

void UAreaActionSetStationMode::OnResult(const FAreaActionsResult& Result)
{
	AAreaActionBase* Shell = GetShell();
	if (Shell->ShowFailure(Result.Code))
	{
		return;
	}
	if (Result.Code == EAreaActionsResultCode::NothingInArea)
	{
		Shell->ShowMessage(LOCTEXT("StationFailTitle", "Couldn't set stations!"), LOCTEXT("NoStations", "No stations in the area."));
		return;
	}
	Shell->ShowMessage(LOCTEXT("StationSetTitle", "Stations set!"), FText::Format(LOCTEXT("StationSet", "Set {machines} to {loadstring}"),
		FFormatNamedArguments{ { TEXT("machines"), CountsText(Result) }, { TEXT("loadstring"), bLoad ? LOCTEXT("Load", "Load") : LOCTEXT("Unload", "Unload") } }));
}

#undef LOCTEXT_NAMESPACE

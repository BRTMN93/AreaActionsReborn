#include "AreaActionsCopy.h"
#include "AreaActionsServerSubsystem.h"
#include "AreaActionsWindows.h"
#include "AkComponent.h"
#include "AreaActionsEquipment.h"
#include "AreaActionsJobs.h"
#include "AreaActionsLog.h"
#include "AreaActionsSettings.h"

static const TCHAR* UseBuildCostKey = TEXT("UseBuildCost");
static const TCHAR* ContainerDistanceKey = TEXT("ContainerDistance");
#include "AreaActionsRCO.h"
#include "FGBlueprintFunctionLibrary.h"
#include "Misc/ScopeExit.h"
#include "TimerManager.h"
#include "UI/FGPopupWidget.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "FGFactorySettings.h"
#include "HAL/IConsoleManager.h"
#include "Hologram/FGHologram.h"
#include "Resources/FGItemDescriptor.h"

#define LOCTEXT_NAMESPACE "AreaActions"

int32 AAreaActionsPreview::LiveGhosts = 0;

// The player's game gathers an area's buildings this long a frame before the Copy or Fill window opens
static constexpr double GatherSliceMs = 5.0;
// ... and spends this long a frame on the preview's ghosts
static constexpr double PreviewSliceMs = 8.0;

static TAutoConsoleVariable<int32> CVarPreviewHolograms(TEXT("AreaActions.PreviewHolograms"), 300,
	TEXT("Most copies the Copy and Fill preview shows as the game's own holograms (each is an actor); the rest are instanced meshes"));

namespace
{
	template <typename T>
	T* StructParam(UFunction* Function, uint8* Params, const TCHAR* Name)
	{
		const FStructProperty* Property = FindFProperty<FStructProperty>(Function, Name);
		return Property && Property->Struct == TBaseStructure<T>::Get() ? Property->ContainerPtrToValuePtr<T>(Params) : nullptr;
	}


	// The original's Remap0To1AndNegative: the cell the click is in, counted as the window counts copies
	int32 Remap(int32 Cells)
	{
		return Cells > 0 ? Cells + 1 : Cells - 1;
	}

	bool SamePlace(const AreaActionsBuildings::FSnapshot& A, const AreaActionsBuildings::FSnapshot& B)
	{
		return A.Class == B.Class && FVector::Dist(A.Transform.GetLocation(), B.Transform.GetLocation()) <= 1.0;
	}

	// The hologram material takes its colour from the custom depth stencil, which only the protected SetMaterialState sets; the public
	// SetPlacementMaterialState skips a state equal to the current one, and a fresh hologram's state is already HMS_OK. Never instantiated.
	struct FHologramAccess : AFGHologram
	{
		static void SetState(AFGHologram* Hologram, EHologramMaterialState State) { (Hologram->*(&FHologramAccess::SetMaterialState))(State); }
		static uint8 GetStencil(const AFGHologram* Hologram, EHologramMaterialState State) { return (Hologram->*(&FHologramAccess::GetStencilForHologramMaterialState))(State); }
	};
}

uint8 AAreaActionsPreview::GetValidStencil()
{
	return FHologramAccess::GetStencil(GetDefault<AFGHologram>(), EHologramMaterialState::HMS_OK);
}

AAreaActionsPreview::AAreaActionsPreview()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void AAreaActionsPreview::Begin()
{
	for (int32 Index = 0; Index < Holograms.Num(); ++Index)
	{
		Spare.FindOrAdd(HologramSources[Index]).Add(Holograms[Index]);
	}
	Holograms.Reset();
	HologramSources.Reset();
	for (const TPair<TObjectPtr<UStaticMesh>, TObjectPtr<UInstancedStaticMeshComponent>>& Entry : Meshes)
	{
		if (Entry.Value)
		{
			Entry.Value->ClearInstances();
		}
	}
	LiveGhosts -= Ghosts;
	Ghosts = 0;
	Next = 0;
}

bool AAreaActionsPreview::Show(const TArray<AreaActionsBuildings::FSnapshot>& Buildings, const TArray<AreaActionsBuildings::FPlanned>& Copies, double EndTime)
{
	const UFGFactorySettings* Settings = UFGFactorySettings::Get();
	UMaterialInterface* Material = Settings ? Settings->mDefaultValidPlacementMaterial.Get() : nullptr;
	const uint8 Stencil = GetValidStencil();
	const int32 MaxHolograms = FMath::Max(0, CVarPreviewHolograms.GetValueOnGameThread());
	const APlayerController* Player = GetOwner() ? Cast<APlayerController>(GetOwner()->GetOwner()) : nullptr;
	APawn* Pawn = Player ? Player->GetPawn() : nullptr;
	while (Next < Copies.Num())
	{
		if (FPlatformTime::Seconds() > EndTime)
		{
			return false;
		}
		const AreaActionsBuildings::FPlanned& Copy = Copies[Next++];
		const AreaActionsBuildings::FSnapshot& Source = Buildings[Copy.Source];
		++Ghosts;
		++LiveGhosts;
		if (TArray<TWeakObjectPtr<AFGHologram>>* Old = Holograms.Num() < MaxHolograms ? Spare.Find(Copy.Source) : nullptr)
		{
			AFGHologram* Kept = nullptr;
			while (!Kept && !Old->IsEmpty())
			{
				Kept = Old->Pop(EAllowShrinking::No).Get();
			}
			if (Kept)
			{
				Kept->SetActorTransform(Copy.Transform);
				Holograms.Add(Kept);
				HologramSources.Add(Copy.Source);
				continue;
			}
		}
		// The game's hologram shows the class at its defaults: a building with data of its own (a beam's length, a pole's height, a belt's
		// course) keeps the meshes
		const bool bShaped = Source.Wiring && (Source.Wiring->bConnector || !Source.Wiring->Properties.IsEmpty());
		const TSubclassOf<UFGRecipe> Recipe = Holograms.Num() < MaxHolograms && !Source.TypeData.IsValid() && !bShaped ? AreaActionsBuildings::GetRecipe(GetWorld(), Source) : nullptr;
		AFGHologram* Hologram = Recipe ? AFGHologram::SpawnHologramFromRecipe(Recipe, this, Copy.Transform.GetLocation(), Pawn) : nullptr;
		if (Hologram && !Hologram->GetHologramChildren().IsEmpty())
		{
			// Only the build gun places a composite hologram's children: the copy takes the meshes
			for (AFGHologram* Child : Hologram->GetHologramChildren())
			{
				if (IsValid(Child))
				{
					Child->Destroy();
				}
			}
			Hologram->Destroy();
			Hologram = nullptr;
		}
		if (Hologram)
		{
			// Only this player's: not sent to clients from a host, nothing hits it or overlaps it
			Hologram->SetReplicates(false);
			GetWorld()->RemoveNetworkActor(Hologram);
			Hologram->SetActorEnableCollision(false);
			Hologram->SetActorTransform(Copy.Transform);
			// Nothing moves it: the build gun's updates and placement checks stay off
			Hologram->SetActorTickEnabled(false);
			FHologramAccess::SetState(Hologram, EHologramMaterialState::HMS_OK);
			// The game gives a hologram the build gun's loop sound; a preview is silent
			TInlineComponentArray<UAkComponent*> Sounds(Hologram);
			for (UAkComponent* Sound : Sounds)
			{
				Sound->Stop();
			}
			Holograms.Add(Hologram);
			HologramSources.Add(Copy.Source);
			continue;
		}
		TArray<TPair<UStaticMesh*, FTransform>>* Own = Parts.Find(Copy.Source);
		if (!Own)
		{
			Own = &Parts.Add(Copy.Source);
			AreaActionsBuildings::GetMeshes(GetWorld(), Source, *Own);
		}
		// A building without meshes of its own (ladder, foundation passthrough, vehicle path, elevator, blueprint designer) has no box
		// either, in the world or on its class default, so its copy shows nothing
		for (const TPair<UStaticMesh*, FTransform>& Part : *Own)
		{
			TObjectPtr<UInstancedStaticMeshComponent>& Component = Meshes.FindOrAdd(Part.Key);
			if (!Component)
			{
				Component = NewObject<UInstancedStaticMeshComponent>(this);
				Component->SetStaticMesh(Part.Key);
				Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				Component->SetCastShadow(false);
				// The colour of the build gun's valid hologram (see FHologramAccess)
				Component->SetRenderCustomDepth(true);
				Component->SetCustomDepthStencilValue(Stencil);
				for (int32 Slot = 0; Material && Slot < Component->GetNumMaterials(); ++Slot)
				{
					Component->SetMaterial(Slot, Material);
				}
				Component->SetupAttachment(RootComponent);
				Component->RegisterComponent();
			}
			Component->AddInstance(Part.Value * FTransform(Copy.Turn * Source.Transform.GetRotation(), Copy.Transform.GetLocation(), Copy.Transform.GetScale3D()), true);
		}
	}
	while (!Spare.IsEmpty())
	{
		TArray<TWeakObjectPtr<AFGHologram>>& Old = Spare.CreateIterator().Value();
		while (!Old.IsEmpty())
		{
			if (FPlatformTime::Seconds() > EndTime)
			{
				return false;
			}
			if (AFGHologram* Hologram = Old.Pop(EAllowShrinking::No).Get())
			{
				Hologram->Destroy();
			}
		}
		Spare.CreateIterator().RemoveCurrent();
	}
	return true;
}

void AAreaActionsPreview::Clear()
{
	FAreaActionsModTime ModTime;
	Begin();
	for (const TPair<TObjectPtr<UStaticMesh>, TObjectPtr<UInstancedStaticMeshComponent>>& Entry : Meshes)
	{
		if (Entry.Value)
		{
			Entry.Value->DestroyComponent();
		}
	}
	Meshes.Reset();
	Parts.Reset();
	for (const TPair<int32, TArray<TWeakObjectPtr<AFGHologram>>>& Old : Spare)
	{
		for (const TWeakObjectPtr<AFGHologram>& Hologram : Old.Value)
		{
			if (Hologram.IsValid())
			{
				Hologram->Destroy();
			}
		}
	}
	Spare.Reset();
}

void AAreaActionsPreview::EndPlay(const EEndPlayReason::Type Reason)
{
	Clear();
	Super::EndPlay(Reason);
}

void UAreaActionPlaceCopies::Start()
{
	GatherStarted = FPlatformTime::Seconds();
	Gather();
}

void UAreaActionPlaceCopies::Gather()
{
	FAreaActionsModTime ModTime;
	AAreaActionBase* Shell = GetActiveShell();
	if (!Shell)
	{
		return;
	}
	// A whole save in one frame stopped the player's game, and a host's clients with it, for a noticeable time
	const double SliceStart = FPlatformTime::Seconds();
	const double EndTime = SliceStart + GatherSliceMs / 1000.0;
	if (!bCollected)
	{
		bCollected = Collector.Step(Shell->GetWorld(), Shell->GetArea(), Buildings, EndTime);
	}
	// The server leaves out what leads out of the area; so does the preview
	bLinked = bLinked || (bCollected && Linker.Step(Shell->GetArea(), Buildings, EndTime));
	const bool bDone = bLinked && FrameBuilder.Step(Buildings, EndTime);
	++GatherFrames;
	GatherMaxMs = FMath::Max(GatherMaxMs, (FPlatformTime::Seconds() - SliceStart) * 1000.0);
	Shell->GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, bDone ? &UAreaActionPlaceCopies::Open : &UAreaActionPlaceCopies::Gather));
}

void UAreaActionPlaceCopies::Open()
{
	FAreaActionsModTime ModTime;
	AAreaActionBase* Shell = GetActiveShell();
	if (!Shell)
	{
		return;
	}
	const double OpenStart = FPlatformTime::Seconds();
	ON_SCOPE_EXIT
	{
		OpenMs = (FPlatformTime::Seconds() - OpenStart) * 1000.0;
		UE_LOG(LogAreaActionsCpp, Display, TEXT("%s gathered %d buildings in %d frames, longest slice %.2f ms; window after %.2f s, opening it %.2f ms"), *GetClass()->GetName(),
			Buildings.Num(), GatherFrames, GatherMaxMs, FPlatformTime::Seconds() - GatherStarted, OpenMs);
	};
	if (Buildings.IsEmpty())
	{
		Shell->ShowMessage(IsFill() ? LOCTEXT("FillNoneTitle", "Couldn't fill") : LOCTEXT("CopyNoneTitle", "Couldn't copy"), LOCTEXT("NoBuildings", "No buildings in the area"));
		return;
	}
	Frame = FrameBuilder.Frame;
	// The action shows the area's axes above its buildings (Fill's ramp arrows), as the original's InitLocationAndRotation
	Shell->SetActorLocationAndRotation(FVector(Frame.Position.X, Frame.Position.Y, Frame.MaxZ + 200.0), FRotator(0.0, Frame.Yaw, 0.0));
	// The window reads the settings actor when it is made: the player's own settings go into it first
	LoadSettings();
	Window = Shell->OpenWindow(Shell->ParamsWidgetClass);
	if (!Window || !BindWindow() || !AAreaActionBase::BindWindowEvent(Window, TEXT("WidgetCanceled"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionPlaceCopies, Canceled)))
	{
		Shell->Finish();
		return;
	}
	const AActor* Settings = UAreaActionsPlaceWindow::FindSettings(GetShell());
	const FBoolProperty* UseCost = Settings ? FindFProperty<FBoolProperty>(Settings->GetClass(), TEXT("UseBuildCost")) : nullptr;
	if (UAreaActionsPlaceWindow* Place = Cast<UAreaActionsPlaceWindow>(Window); Place && UseCost)
	{
		Place->SetUseCost(UseCost->GetPropertyValue_InContainer(Settings));
	}
	UE_LOG(LogAreaActionsCpp, Display, TEXT("%s: %d buildings, reference %s, yaw %.2f, pattern %s"), *GetClass()->GetName(), Buildings.Num(), *Frame.Position.ToString(), Frame.Yaw,
		*Frame.PatternSize.ToString());
	Opened();
}

void UAreaActionPlaceCopies::ShowNote(const FText& Title, const FText& Text)
{
	// The game's popup without ending the action. The window keeps the mouse and the keyboard, also under a popup, whose Confirm and Escape
	// then do nothing: it hides until the popup is closed and comes back for other numbers
	const AAreaActionBase* Shell = GetShell();
	if (APlayerController* Player = Shell ? Cast<APlayerController>(Shell->GetOwner()) : nullptr)
	{
		UE_LOG(LogAreaActionsCpp, Display, TEXT("%s note '%s': %s"), *GetClass()->GetName(), *Title.ToString(), *Text.ToString());
		bNoteOpen = true;
		// The window comes back with the note's end: no pick in the world goes on behind it
		SetWindowFlag(TEXT("IsSelectingPasteTo"), false);
		if (UAreaActionsPlaceWindow* Place = Cast<UAreaActionsPlaceWindow>(Window))
		{
			Place->HideForPick();
		}
		FPopupClosed Closed;
		Closed.BindUFunction(this, GET_FUNCTION_NAME_CHECKED(UAreaActionPlaceCopies, NoteClosed));
		UFGBlueprintFunctionLibrary::AddPopupWithCloseDelegate(Player, Title, Text, Closed, PID_OK);
	}
}

void UAreaActionPlaceCopies::NoteClosed(bool bConfirmed)
{
	// The game gives the mouse back to the world after this call: the window takes it a frame later
	if (AAreaActionBase* Shell = GetActiveShell())
	{
		Shell->GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			bNoteOpen = false;
			if (GetActiveShell())
			{
				ShowWindow();
			}
		}));
	}
}

FText UAreaActionPlaceCopies::AlreadyThereText() const
{
	return IsFill() ? LOCTEXT("FillAlreadyThere", "Nothing would be built: the same buildings already stand in every place. Change the copies, the gap or the ramp, or use \"Fill to location\".")
		: LOCTEXT("CopyAlreadyThere", "Nothing would be built: the same buildings already stand in every place. Change the offset or use \"Paste to location\".");
}

void UAreaActionPlaceCopies::ShowPreview(const FAreaActionsPlacement& Placement, bool bPressed)
{
	FAreaActionsModTime ModTime;
	AAreaActionBase* Shell = GetActiveShell();
	if (!Shell || bSent)
	{
		return;
	}
	bPreviewPressed = bPressed;
	const UAreaActionsRCO* Rco = Shell->GetRco();
	const int32 Limit = Shell->IsNetMode(NM_Client) && Rco && Rco->MaxSpawn > 0 ? Rco->MaxSpawn : AreaActionsJobs::GetMaxSpawn();
	AreaActionsBuildings::Plan(Buildings, Frame, Placement, Limit, Planned);
	// Over the limit the server refuses the request: the plan as it is says so, without reading the standing buildings
	if (Planned.Num() > Limit)
	{
		bPreviewBusy = false;
		if (Preview)
		{
			Preview->Clear();
		}
		UE_LOG(LogAreaActionsCpp, Display, TEXT("%s preview: over %d copies"), *GetClass()->GetName(), Limit);
		if (bPressed)
		{
			ShowNote(LOCTEXT("PreviewTooManyTitle", "Too many to preview"),
				FText::Format(LOCTEXT("PreviewTooMany", "More than {Limit} buildings asked, at most {Limit} at once."), FFormatNamedArguments{ { TEXT("Limit"), Limit } }));
		}
		return;
	}
	if (!Preview)
	{
		FActorSpawnParameters Parameters;
		Parameters.Owner = Shell;
		Preview = Shell->GetWorld()->SpawnActor<AAreaActionsPreview>(Parameters);
	}
	Duplicates = AreaActionsBuildings::FDuplicates();
	bDuplicatesDropped = false;
	bPreviewBusy = Preview != nullptr;
	StepPreview();
}

void UAreaActionPlaceCopies::StepPreview()
{
	FAreaActionsModTime ModTime;
	AAreaActionBase* Shell = GetActiveShell();
	if (!Shell || !bPreviewBusy || !Preview)
	{
		return;
	}
	const double EndTime = FPlatformTime::Seconds() + PreviewSliceMs / 1000.0;
	if (!bDuplicatesDropped && Duplicates.Step(Shell->GetWorld(), Buildings, Planned, Copies, nullptr, EndTime))
	{
		bDuplicatesDropped = true;
		Preview->Begin();
		if (bPreviewPressed && Copies.IsEmpty() && !Planned.IsEmpty())
		{
			ShowNote(LOCTEXT("PreviewNoneTitle", "Nothing to preview"), AlreadyThereText());
		}
	}
	if (bDuplicatesDropped && Preview->Show(Buildings, Copies, EndTime))
	{
		bPreviewBusy = false;
		UE_LOG(LogAreaActionsCpp, Display, TEXT("%s preview: %d ghosts, %d of them holograms"), *GetClass()->GetName(), Preview->GetGhosts(), Preview->GetHolograms());
		return;
	}
	// One step a frame, also when a new preview began while this one was under way
	Shell->GetWorldTimerManager().ClearTimer(PreviewTimer);
	PreviewTimer = Shell->GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &UAreaActionPlaceCopies::StepPreview));
}

void UAreaActionPlaceCopies::Send(const FAreaActionsPlacement& Placement, bool bUseCost)
{
	FAreaActionsModTime ModTime;
	AAreaActionBase* Shell = GetActiveShell();
	UAreaActionsRCO* Rco = Shell ? Shell->GetRco() : nullptr;
	if (!Rco)
	{
		return;
	}
	const int32 Id = Shell->BeginRequest();
	if (Id == INDEX_NONE)
	{
		return;
	}
	// The ghosts go: the copies themselves come
	bSent = true;
	bPreviewBusy = false;
	if (Preview)
	{
		Preview->Clear();
	}
	AActor* Settings = UAreaActionsPlaceWindow::FindSettings(GetShell());
	float Distance = 0.0f;
	if (Settings)
	{
		if (const FBoolProperty* UseCost = FindFProperty<FBoolProperty>(Settings->GetClass(), TEXT("UseBuildCost")))
		{
			UseCost->SetPropertyValue_InContainer(Settings, bUseCost);
		}
		if (const FDoubleProperty* Property = FindFProperty<FDoubleProperty>(Settings->GetClass(), TEXT("ContainerDistance")))
		{
			Distance = static_cast<float>(Property->GetPropertyValue_InContainer(Settings));
		}
	}
	AreaActionsSettings::SetBool(UseBuildCostKey, bUseCost);
	AreaActionsSettings::SetDouble(ContainerDistanceKey, Distance);
	Rco->ServerPlaceCopies(Id, Shell->GetArea(), Placement, bUseCost, Distance);
}

void UAreaActionPlaceCopies::LoadSettings() const
{
	AActor* Settings = UAreaActionsPlaceWindow::FindSettings(GetShell());
	if (!Settings)
	{
		return;
	}
	// Without a file the settings actor's own defaults stay (the original's)
	if (const FBoolProperty* UseCost = FindFProperty<FBoolProperty>(Settings->GetClass(), TEXT("UseBuildCost")))
	{
		UseCost->SetPropertyValue_InContainer(Settings, AreaActionsSettings::GetBool(UseBuildCostKey, UseCost->GetPropertyValue_InContainer(Settings)));
	}
	if (const FDoubleProperty* Property = FindFProperty<FDoubleProperty>(Settings->GetClass(), TEXT("ContainerDistance")))
	{
		Property->SetPropertyValue_InContainer(Settings, FMath::Max(0.0, AreaActionsSettings::GetDouble(ContainerDistanceKey, Property->GetPropertyValue_InContainer(Settings))));
	}
}

void UAreaActionPlaceCopies::Canceled()
{
	FAreaActionsModTime ModTime;
	if (AAreaActionBase* Shell = GetActiveShell())
	{
		End();
		Shell->Finish();
	}
}

void UAreaActionPlaceCopies::End()
{
	FAreaActionsModTime ModTime;
	bPreviewBusy = false;
	if (Preview)
	{
		Preview->Destroy();
		Preview = nullptr;
	}
}

void UAreaActionPlaceCopies::OnResult(const FAreaActionsResult& Result)
{
	FAreaActionsModTime ModTime;
	AAreaActionBase* Shell = GetShell();
	if (Shell->ShowFailure(Result.Code))
	{
		return;
	}
	const bool bFill = IsFill();
	const FText Failed = bFill ? LOCTEXT("FillNoneTitle", "Couldn't fill") : LOCTEXT("CopyNoneTitle", "Couldn't copy");
	switch (Result.Code)
	{
	case EAreaActionsResultCode::Ok:
	{
		FString Text = FText::Format(bFill ? LOCTEXT("Filled", "Filled with {Count} buildings.") : LOCTEXT("Copied", "Copied {Count} buildings."),
			FFormatNamedArguments{ { TEXT("Count"), Result.Buildings } }).ToString();
		if (Result.SkippedConnections > 0)
		{
			Text += TEXT("\n") + FText::Format(LOCTEXT("SkippedConnections", "Belts, pipes, tracks and wires left out because they lead out of the copy: {Count}."),
				FFormatNamedArguments{ { TEXT("Count"), Result.SkippedConnections } }).ToString();
		}
		if (Result.SkippedLimited > 0)
		{
			Text += TEXT("\n") + FText::Format(LOCTEXT("SkippedLimited", "Buildings left out because the game limits them: {Count}."),
				FFormatNamedArguments{ { TEXT("Count"), Result.SkippedLimited } }).ToString();
		}
		Shell->ShowMessage(bFill ? LOCTEXT("FillDone", "Fill complete") : LOCTEXT("CopyDone", "Copy complete"), FText::FromString(Text));
		return;
	}
	case EAreaActionsResultCode::NothingInArea:
		Shell->ShowMessage(Failed, LOCTEXT("NoBuildings", "No buildings in the area"));
		return;
	case EAreaActionsResultCode::AlreadySet:
		Shell->ShowMessage(Failed, AlreadyThereText());
		return;
	case EAreaActionsResultCode::MissingItems:
	{
		// "Missing: 3 Iron Plates, 1 Concrete", as the original
		TArray<FString> Parts;
		for (const FAreaActionsClassCount& Entry : Result.Missing)
		{
			const TSubclassOf<UFGItemDescriptor> Item(Entry.Class.Get());
			Parts.Add(FString::Printf(TEXT("%d %s%s"), Entry.Count, *UFGItemDescriptor::GetItemName(Item).ToString(), Entry.Count > 1 ? TEXT("s") : TEXT("")));
		}
		Shell->ShowMessage(bFill ? LOCTEXT("FillMissingTitle", "Not enough materials to fill") : LOCTEXT("CopyMissingTitle", "Not enough materials to copy"),
			FText::FromString(TEXT("Missing: ") + FString::Join(Parts, TEXT(", "))));
		return;
	}
	case EAreaActionsResultCode::TooMany:
		Shell->ShowMessage(Failed, FText::Format(LOCTEXT("TooMany", "{Asked} buildings asked, at most {Limit} at once."),
			FFormatNamedArguments{ { TEXT("Asked"), Result.Buildings }, { TEXT("Limit"), Result.Items } }));
		return;
	default:
		Shell->ShowMessage(Failed, LOCTEXT("Unexpected", "The server gave an unexpected answer."));
	}
}

void UAreaActionPlaceCopies::ShowWindow()
{
	APlayerController* Player = Cast<APlayerController>(GetShell()->GetOwner());
	// A pick in the world can end with a note: the window comes back when that is closed
	if (!Window || !Player || bNoteOpen)
	{
		return;
	}
	Window->SetVisibility(ESlateVisibility::Visible);
	UWidgetBlueprintLibrary::SetInputMode_UIOnlyEx(Player, Window, EMouseLockMode::DoNotLock, false);
	Player->SetShowMouseCursor(true);
}

bool UAreaActionPlaceCopies::GetWindowFlag(const TCHAR* Name) const
{
	const FBoolProperty* Flag = Window ? FindFProperty<FBoolProperty>(Window->GetClass(), Name) : nullptr;
	return Flag && Flag->GetPropertyValue_InContainer(Window);
}

void UAreaActionPlaceCopies::SetWindowFlag(const TCHAR* Name, bool bValue)
{
	if (const FBoolProperty* Flag = Window ? FindFProperty<FBoolProperty>(Window->GetClass(), Name) : nullptr)
	{
		Flag->SetPropertyValue_InContainer(Window, bValue);
	}
}

bool UAreaActionPlaceCopies::CallWindow(FName Name, TFunctionRef<bool(UFunction*, uint8*)> SetParams, TFunctionRef<void(UFunction*, const uint8*)> ReadParams)
{
	UFunction* Function = Window ? Window->FindFunction(Name) : nullptr;
	if (!Function)
	{
		UE_LOG(LogAreaActionsCpp, Error, TEXT("%s: the window %s has no %s"), *GetClass()->GetName(), *GetNameSafe(Window), *Name.ToString());
		return false;
	}
	uint8* Params = static_cast<uint8*>(FMemory_Alloca(FMath::Max<int32>(1, Function->ParmsSize)));
	FMemory::Memzero(Params, FMath::Max<int32>(1, Function->ParmsSize));
	for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
	{
		It->InitializeValue_InContainer(Params);
	}
	const bool bSet = SetParams(Function, Params);
	if (bSet)
	{
		Window->ProcessEvent(Function, Params);
		ReadParams(Function, Params);
	}
	else
	{
		UE_LOG(LogAreaActionsCpp, Error, TEXT("%s: %s.%s has other parameters"), *GetClass()->GetName(), *GetNameSafe(Window), *Name.ToString());
	}
	for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
	{
		It->DestroyValue_InContainer(Params);
	}
	return bSet;
}

bool UAreaActionCopy::BindWindow()
{
	return AAreaActionBase::BindWindowEvent(Window, TEXT("OkClicked"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionCopy, Ok))
		&& AAreaActionBase::BindWindowEvent(Window, TEXT("Preview"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionCopy, PreviewClicked));
}

void UAreaActionCopy::Opened()
{
	// The first copy stands beside what is built in the area, along the area's X axis: with an offset of 0 every copy falls onto its original
	// (1 cm: a box is rarely a whole number of metres to the last digit)
	const double Beside = FMath::Max(1.0, FMath::CeilToDouble((Frame.Width - 1.0) / 100.0));
	CallWindow(TEXT("SetData"), [Beside](UFunction* Function, uint8* Params)
	{
		FVector* Delta = StructParam<FVector>(Function, Params, TEXT("Delta"));
		if (Delta)
		{
			*Delta = FVector(Beside, 0.0, 0.0);
		}
		return Delta != nullptr;
	}, [](UFunction*, const uint8*) {});
}

FAreaActionsPlacement UAreaActionCopy::MakePlacement(const FVector& Delta, const FRotator& DeltaRotation) const
{
	FAreaActionsPlacement Placement;
	Placement.Delta = Delta;
	Placement.Yaw = DeltaRotation.Yaw;
	Placement.RotationCenter = RotationCenter;
	return Placement;
}

void UAreaActionCopy::Ok(FVector Delta, FRotator DeltaRotation, bool UseCost)
{
	Send(MakePlacement(Delta, DeltaRotation), UseCost);
}

void UAreaActionCopy::PreviewClicked(FVector Delta, FRotator DeltaRotation)
{
	bPreviewing = true;
	PreviewDelta = Delta;
	PreviewRotation = DeltaRotation;
	ShowPreview(MakePlacement(Delta, DeltaRotation));
}

void UAreaActionCopy::OnClick(bool bRight)
{
	AAreaActionBase* Shell = GetActiveShell();
	AAreaActionsEquipment* Tool = Shell ? Shell->GetEquipment() : nullptr;
	if (!Tool)
	{
		return;
	}
	UWorld* World = Shell->GetWorld();
	FHitResult Hit;
	if (GetWindowFlag(TEXT("IsSelectingPasteTo")))
	{
		if (Tool->RaycastMouse(Hit))
		{
			AreaActionsBuildings::FSnapshot Target;
			const bool bBuilding = AreaActionsBuildings::FromHit(World, Hit, Target);
			FVector Point = Hit.Location;
			FBox Box;
			if (bBuilding && AreaActionsBuildings::GetLocalBox(Target, Box))
			{
				// The original's ActorZOffset: onto the top of the building hit
				Point.Z = Box.TransformBy(Target.Transform).Max.Z;
			}
			const FRotator Axes(0.0, Frame.Yaw, 0.0);
			const FVector Delta = Axes.UnrotateVector(Point - Frame.Position).GridSnap(1.0);
			FRotator Rotation = PreviewRotation;
			CallWindow(TEXT("GetData"), [](UFunction*, uint8*) { return true; }, [&Rotation](UFunction* Function, const uint8* Params)
			{
				if (const FRotator* Value = StructParam<FRotator>(Function, const_cast<uint8*>(Params), TEXT("DeltaRotation")))
				{
					Rotation = *Value;
				}
			});
			if (bBuilding)
			{
				Rotation = FRotator(0.0, FMath::RoundToDouble((Target.Transform.Rotator() - Axes).GetNormalized().Yaw * 100.0) / 100.0, 0.0);
			}
			CallWindow(TEXT("SetData"), [&Delta, &Rotation](UFunction* Function, uint8* Params)
			{
				FVector* DeltaParam = StructParam<FVector>(Function, Params, TEXT("Delta"));
				FRotator* RotationParam = StructParam<FRotator>(Function, Params, TEXT("DeltaRotation"));
				if (!DeltaParam || !RotationParam)
				{
					return false;
				}
				// The window shows metres
				*DeltaParam = Delta / 100.0;
				*RotationParam = Rotation;
				return true;
			}, [](UFunction*, const uint8*) {});
			PreviewClicked(Delta, Rotation);
		}
		ShowWindow();
		SetWindowFlag(TEXT("IsSelectingPasteTo"), false);
		return;
	}
	if (GetWindowFlag(TEXT("IsSelectingRotationPoint")))
	{
		AreaActionsBuildings::FSnapshot Target;
		if (Tool->RaycastMouse(Hit))
		{
			if (RotationMarker && Hit.GetActor() == RotationMarker)
			{
				RotationCenter = FVector::ZeroVector;
				RotationMarker->Destroy();
				RotationMarker = nullptr;
			}
			else if (AreaActionsBuildings::FromHit(World, Hit, Target)
				&& Buildings.ContainsByPredicate([&Target](const AreaActionsBuildings::FSnapshot& Each) { return SamePlace(Each, Target); }))
			{
				// The original's SnapToActor: the building's corner or middle nearest to the click
				TArray<FVector> Points;
				AreaActionsBuildings::GetCorners(Target, Points);
				Points.Add(Target.Transform.GetLocation());
				const FVector At = Hit.Location;
				Points.Sort([&At](const FVector& A, const FVector& B) { return FVector::DistSquared(A, At) < FVector::DistSquared(B, At); });
				RotationCenter = Points[0] - Frame.Position;
				if (RotationMarker)
				{
					RotationMarker->Destroy();
				}
				FActorSpawnParameters Parameters;
				Parameters.Owner = Shell;
				Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
				UClass* MarkerClass = LoadClass<AActor>(nullptr, TEXT("/AreaActionsReborn/Actions/Copy/CopyRotationCenter.CopyRotationCenter_C"));
				RotationMarker = MarkerClass ? World->SpawnActor<AActor>(MarkerClass, FTransform(Points[0]), Parameters) : nullptr;
				if (bPreviewing)
				{
					PreviewClicked(PreviewDelta, PreviewRotation);
				}
			}
		}
		ShowWindow();
		SetWindowFlag(TEXT("IsSelectingRotationPoint"), false);
		return;
	}
	ShowWindow();
}

void UAreaActionCopy::End()
{
	Super::End();
	if (RotationMarker)
	{
		RotationMarker->Destroy();
		RotationMarker = nullptr;
	}
}

void UAreaActionFill::Opened()
{
	UpdateRamp();
}

bool UAreaActionFill::BindWindow()
{
	return AAreaActionBase::BindWindowEvent(Window, TEXT("OkClicked"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionFill, Ok))
		&& AAreaActionBase::BindWindowEvent(Window, TEXT("Preview"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionFill, PreviewClicked))
		&& AAreaActionBase::BindWindowEvent(Window, TEXT("UpdateIndicatorRamp"), this, GET_FUNCTION_NAME_CHECKED(UAreaActionFill, UpdateRamp));
}

FAreaActionsPlacement UAreaActionFill::MakePlacement(const FVector& Border, const FIntVector& Amount, const FVector& Ramp)
{
	FAreaActionsPlacement Placement;
	Placement.bFill = true;
	Placement.Border = Border;
	Placement.Amount = Amount;
	Placement.Ramp = FVector2D(Ramp.X, Ramp.Y);
	return Placement;
}

void UAreaActionFill::Ok(FVector Border, FIntVector Amount, FVector Ramp, bool UseCost)
{
	Send(MakePlacement(Border, Amount, Ramp), UseCost);
}

void UAreaActionFill::PreviewClicked(FVector Border, FIntVector Amount, FVector Ramp)
{
	// The fields' own change (the click took the focus from one) is shown with it
	bFieldsChanged = false;
	ShownFields = MakeTuple(Border, Amount, Ramp);
	ShowPreview(MakePlacement(Border, Amount, Ramp));
}

bool UAreaActionFill::GetData(FVector& Border, FIntVector& Amount, FVector& Ramp)
{
	bool bRead = false;
	CallWindow(TEXT("GetData"), [](UFunction*, uint8*) { return true; }, [&](UFunction* Function, const uint8* Params)
	{
		uint8* Raw = const_cast<uint8*>(Params);
		const FVector* BorderValue = StructParam<FVector>(Function, Raw, TEXT("Border"));
		const FIntVector* AmountValue = StructParam<FIntVector>(Function, Raw, TEXT("Amount"));
		const FVector* RampValue = StructParam<FVector>(Function, Raw, TEXT("Ramp"));
		if (BorderValue && AmountValue && RampValue)
		{
			Border = *BorderValue;
			Amount = *AmountValue;
			Ramp = *RampValue;
			bRead = true;
		}
	});
	return bRead;
}

void UAreaActionFill::OnClick(bool bRight)
{
	AAreaActionBase* Shell = GetActiveShell();
	AAreaActionsEquipment* Tool = Shell ? Shell->GetEquipment() : nullptr;
	if (!Tool)
	{
		return;
	}
	FHitResult Hit;
	FVector Border, Ramp;
	FIntVector Amount;
	if (GetWindowFlag(TEXT("IsSelectingFillTo")) && Tool->RaycastMouse(Hit) && GetData(Border, Amount, Ramp))
	{
		// The cell of the pattern's grid the click is in, along the area's axes
		const FVector Local = FRotator(0.0, Frame.Yaw, 0.0).UnrotateVector(Hit.Location - Frame.Position);
		const FVector Pitch = Frame.PatternSize + Border;
		auto Cells = [](double Distance, double Step) { return FMath::Abs(Step) < 1.0 ? 0 : static_cast<int32>(FMath::Clamp(Distance / Step, -1.0e6, 1.0e6)); };
		const FIntVector Picked(Remap(Cells(Local.X, Pitch.X)), Remap(Cells(Local.Y, Pitch.Y)), Amount.Z);
		CallWindow(TEXT("SetData"), [&Picked](UFunction* Function, uint8* Params)
		{
			FIntVector* Value = StructParam<FIntVector>(Function, Params, TEXT("Amount"));
			if (Value)
			{
				*Value = Picked;
			}
			return Value != nullptr;
		}, [](UFunction*, const uint8*) {});
		PreviewClicked(Border, Picked, Ramp);
	}
	if (GetWindowFlag(TEXT("IsSelectingFillTo")))
	{
		SetWindowFlag(TEXT("IsSelectingFillTo"), false);
	}
	ShowWindow();
}

void UAreaActionFill::PreviewFields()
{
	FVector Border, Ramp;
	FIntVector Amount;
	// A field that changes no place (the distance of the containers) leaves the preview alone
	if (bFieldsChanged && GetActiveShell() && GetData(Border, Amount, Ramp) && ShownFields != MakeTuple(Border, Amount, Ramp))
	{
		ShownFields = MakeTuple(Border, Amount, Ramp);
		ShowPreview(MakePlacement(Border, Amount, Ramp), false);
	}
	bFieldsChanged = false;
}

void UAreaActionFill::UpdateRamp()
{
	AAreaActionBase* Shell = GetActiveShell();
	FVector Border, Ramp;
	FIntVector Amount;
	if (!Shell || !GetData(Border, Amount, Ramp))
	{
		return;
	}
	// The original's UpdateRamp: the arrows lean by the ramp's angle over one pattern, towards the side the copies go
	const double AngleX = FMath::RadiansToDegrees(FMath::Atan(Ramp.X / FMath::Max(1.0, Frame.PatternSize.X)));
	const double AngleY = FMath::RadiansToDegrees(FMath::Atan(Ramp.Y / FMath::Max(1.0, Frame.PatternSize.Y)));
	if (!bFieldsChanged)
	{
		bFieldsChanged = true;
		Shell->GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &UAreaActionFill::PreviewFields));
	}
	TInlineComponentArray<USceneComponent*> Components(Shell);
	for (USceneComponent* Component : Components)
	{
		if (Component->GetFName() == TEXT("XArrow"))
		{
			Component->SetRelativeRotation(FRotator(Amount.X >= 0 ? AngleX - 90.0 : 90.0 - AngleX, 0.0, 0.0));
		}
		else if (Component->GetFName() == TEXT("YArrow"))
		{
			Component->SetRelativeRotation(FRotator(0.0, 0.0, Amount.Y >= 0 ? 90.0 - AngleY : AngleY - 90.0));
		}
	}
}

#undef LOCTEXT_NAMESPACE

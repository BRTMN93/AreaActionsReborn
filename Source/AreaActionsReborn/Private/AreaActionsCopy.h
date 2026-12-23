#pragma once

#include "CoreMinimal.h"
#include "AreaActionBase.h"
#include "AreaActionsBuildings.h"
#include "GameFramework/Actor.h"
#include "AreaActionsCopy.generated.h"

class AFGHologram;
class UInstancedStaticMeshComponent;
class UStaticMesh;

// The preview of Copy and Fill on the player's machine: ghosts, not buildings. The first AreaActions.PreviewHolograms copies are the game's
// own holograms (as the build gun shows them); the rest, and buildings whose hologram cannot show their data (a beam's
// length) or has children, are instanced meshes in the game's valid placement material. Nothing of it is
// saved or replicated.
UCLASS(NotPlaceable, Transient)
class AREAACTIONSREBORN_API AAreaActionsPreview : public AActor
{
	GENERATED_BODY()

public:
	AAreaActionsPreview();

	// Other copies than before, a slice a frame: Begin, then Show each frame until it returns true. A hologram moves to a new place of its
	// building; the ones no copy took go at the end
	void Begin();
	bool Show(const TArray<AreaActionsBuildings::FSnapshot>& Buildings, const TArray<AreaActionsBuildings::FPlanned>& Copies, double EndTime);
	void Clear();
	int32 GetGhosts() const { return Ghosts; }
	int32 GetHolograms() const { return Holograms.Num(); }

	// Ghosts of all previews in this process (the test mode counts them)
	static int32 LiveGhosts;
	// The custom depth stencil of the game's valid hologram, which gives it its colour
	static uint8 GetValidStencil();

protected:
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	UPROPERTY()
	TMap<TObjectPtr<UStaticMesh>, TObjectPtr<UInstancedStaticMeshComponent>> Meshes;
	UPROPERTY()
	TArray<TObjectPtr<AFGHologram>> Holograms;
	// The building each of them shows, and the ones of the copies before, by building
	TArray<int32> HologramSources;
	TMap<int32, TArray<TWeakObjectPtr<AFGHologram>>> Spare;
	// Each building's meshes, read once; Meshes keeps them loaded
	TMap<int32, TArray<TPair<UStaticMesh*, FTransform>>> Parts;
	// The next copy to show
	int32 Next = 0;
	int32 Ghosts = 0;
};

// Copy and Fill on the player's machine: the window's numbers become a placement; the preview and the server turn it into the same places
// from the buildings each finds in the area (AreaActionsBuildings)
UCLASS(Abstract)
class AREAACTIONSREBORN_API UAreaActionPlaceCopies : public UAreaAction
{
	GENERATED_BODY()

public:
	virtual void Start() override;
	virtual void OnResult(const FAreaActionsResult& Result) override;
	virtual void End() override;

	UFUNCTION()
	void Canceled();

	// For the test mode
	UUserWidget* GetWindow() const { return Window; }
	const AAreaActionsPreview* GetPreview() const { return Preview; }
	const AreaActionsBuildings::FFrame& GetFrame() const { return Frame; }
	// The longest frame slice of gathering the area's buildings and the time the window took to open (ms)
	double GetGatherMaxMs() const { return GatherMaxMs; }
	double GetOpenMs() const { return OpenMs; }
	// The same plan as the server's, also without the copies onto equal buildings, shown over the next frames. bPressed: the player asked
	// for it (Preview, a pick in the world), so a popup says why nothing shows; a changed field only takes the ghosts away
	void ShowPreview(const FAreaActionsPlacement& Placement, bool bPressed = true);
	bool IsPreviewBusy() const { return bPreviewBusy; }
	void Send(const FAreaActionsPlacement& Placement, bool bUseCost);

protected:
	virtual bool IsFill() const { return false; }
	// The window's own events; true when they are bound
	virtual bool BindWindow() { return false; }
	// The window is open and bound
	virtual void Opened() {}
	// The window again after a pick in the world, with the mouse for the window
	void ShowWindow();
	bool GetWindowFlag(const TCHAR* Name) const;
	void SetWindowFlag(const TCHAR* Name, bool bValue);
	// Calls a function of the window by name with parameters set by name; false when it has not got them
	bool CallWindow(FName Function, TFunctionRef<bool(UFunction*, uint8*)> SetParams, TFunctionRef<void(UFunction*, const uint8*)> ReadParams);
	// The player's settings file into that actor (Send writes them back)
	void LoadSettings() const;

	TArray<AreaActionsBuildings::FSnapshot> Buildings;
	AreaActionsBuildings::FFrame Frame;

	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> Window;
	// The request is on its way: a field's late change shows no more ghosts
	bool bSent = false;

private:
	// The next slice of the preview asked for last
	void StepPreview();
	// A popup in place of the window, which comes back when it is closed
	void ShowNote(const FText& Title, const FText& Text);
	UFUNCTION()
	void NoteClosed(bool bConfirmed);
	bool bNoteOpen = false;
	// Why a placement whose copies all fall onto equal buildings builds nothing
	FText AlreadyThereText() const;

	// The area's buildings and their frame, a slice a frame; then the window opens a frame later
	void Gather();
	void Open();

	AreaActionsBuildings::FCollector Collector;
	AreaActionsBuildings::FLinker Linker;
	bool bLinked = false;
	AreaActionsBuildings::FFrameBuilder FrameBuilder;
	bool bCollected = false;
	double GatherStarted = 0.0;
	double GatherMaxMs = 0.0;
	double OpenMs = 0.0;
	int32 GatherFrames = 0;
	UPROPERTY(Transient)
	TObjectPtr<AAreaActionsPreview> Preview;
	TArray<AreaActionsBuildings::FPlanned> Planned;
	TArray<AreaActionsBuildings::FPlanned> Copies;
	AreaActionsBuildings::FDuplicates Duplicates;
	bool bPreviewBusy = false;
	bool bPreviewPressed = false;
	bool bDuplicatesDropped = false;
	FTimerHandle PreviewTimer;
};

UCLASS()
class AREAACTIONSREBORN_API UAreaActionCopy : public UAreaActionPlaceCopies
{
	GENERATED_BODY()

public:
	virtual void OnClick(bool bRight) override;
	virtual void End() override;

	// Widget_Copy's OkClicked(Delta, DeltaRotation, UseCost) and Preview(Delta, DeltaRotation), Delta in cm
	UFUNCTION()
	void Ok(FVector Delta, FRotator DeltaRotation, bool UseCost);
	UFUNCTION()
	void PreviewClicked(FVector Delta, FRotator DeltaRotation);

	FAreaActionsPlacement MakePlacement(const FVector& Delta, const FRotator& DeltaRotation) const;

protected:
	virtual bool BindWindow() override;
	virtual void Opened() override;

private:
	// The rotation centre from the reference point, picked on a building of the area
	FVector RotationCenter = FVector::ZeroVector;
	UPROPERTY(Transient)
	TObjectPtr<AActor> RotationMarker;
	bool bPreviewing = false;
	FVector PreviewDelta = FVector::ZeroVector;
	FRotator PreviewRotation = FRotator::ZeroRotator;
};

UCLASS()
class AREAACTIONSREBORN_API UAreaActionFill : public UAreaActionPlaceCopies
{
	GENERATED_BODY()

public:
	virtual void OnClick(bool bRight) override;

	// Widget_Fill's OkClicked(Border, Amount, Ramp, UseCost), Preview(Border, Amount, Ramp) and UpdateIndicatorRamp(); Border and Ramp in cm
	UFUNCTION()
	void Ok(FVector Border, FIntVector Amount, FVector Ramp, bool UseCost);
	UFUNCTION()
	void PreviewClicked(FVector Border, FIntVector Amount, FVector Ramp);
	UFUNCTION()
	void UpdateRamp();

	static FAreaActionsPlacement MakePlacement(const FVector& Border, const FIntVector& Amount, const FVector& Ramp);

protected:
	virtual bool IsFill() const override { return true; }
	virtual bool BindWindow() override;
	virtual void Opened() override;

private:
	// The preview follows the fields: once in the next frame, however many of them changed
	void PreviewFields();
	bool bFieldsChanged = false;
	// What the last preview without a click was made of
	TOptional<TTuple<FVector, FIntVector, FVector>> ShownFields;
	// Widget_Fill.GetData(); false when the window has not got it
	bool GetData(FVector& Border, FIntVector& Amount, FVector& Ramp);
};

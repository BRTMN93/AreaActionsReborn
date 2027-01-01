#pragma once

#include "CoreMinimal.h"
#include "AreaActionBase.h"
#include "AreaActionsBuildings.h"
#include "AreaActionsSimpleActions.generated.h"

struct FDismantleLightweightBundle;
class AFGCharacterPlayer;
class UFGBuildGunStateDismantle;
class UFGRecipe;
class UUserWidget;

// The recipe list (Widget_SetRecipe), then the request; the result names the machines changed per class
UCLASS()
class AREAACTIONSREBORN_API UAreaActionSetRecipe : public UAreaAction
{
	GENERATED_BODY()

public:
	virtual void Start() override;
	virtual void OnResult(const FAreaActionsResult& Result) override;

	// Widget_SetRecipe.OnRecipeSelected(Recipe)
	UFUNCTION()
	void Selected(TSubclassOf<UFGRecipe> InRecipe);
	// Widget_SetRecipe.WidgetCanceled()
	UFUNCTION()
	void Canceled();

private:
	TSubclassOf<UFGRecipe> Recipe;
};

// The clock speed's window, then the request; with too few power shards a question ("As far as they go" or Cancel) and, on the first answer,
// the request again. The result names the buildings changed per class, those that had the speed and the shards moved
UCLASS()
class AREAACTIONSREBORN_API UAreaActionSetClock : public UAreaAction
{
	GENERATED_BODY()

public:
	virtual void Start() override;
	virtual void OnResult(const FAreaActionsResult& Result) override;

	UFUNCTION()
	void Selected(double InPercent);
	UFUNCTION()
	void Canceled();
	UFUNCTION()
	void AsFarAsShardsGo();
	UFUNCTION()
	void Cancel();

private:
	void Send(bool bAsFarAsShardsGo);
	double Percent = 100.0;
};

// "Delete items" or "Move to crate", then the request; closing the window cancels
UCLASS()
class AREAACTIONSREBORN_API UAreaActionClearInventories : public UAreaAction
{
	GENERATED_BODY()

public:
	virtual void Start() override;
	virtual void OnResult(const FAreaActionsResult& Result) override;

	UFUNCTION()
	void Delete();
	UFUNCTION()
	void ToCrate();

private:
	void Send(bool bInToCrate);
	bool bToCrate = false;
};

// "Refund to crate", "No refund" or "Cost only" (with "No Build Cost": OK or Cancel), then the request; closing the window cancels. The result names the buildings, the refund, the crates
// and what the game did not let anyone dismantle
UCLASS()
class AREAACTIONSREBORN_API UAreaActionMassDismantle : public UAreaAction
{
	GENERATED_BODY()

public:
	virtual void Start() override;
	virtual void OnResult(const FAreaActionsResult& Result) override;

	UFUNCTION()
	void ToCrate();
	UFUNCTION()
	void NoRefund();
	UFUNCTION()
	void CostOnly();
	UFUNCTION()
	void Cancel();

private:
	void Send(EAreaActionsDismantleRefund InRefund);
	bool bToCrate = false;
};

// "Undo" or "Cancel", then the request; the result names the buildings back or the items that lack
UCLASS()
class AREAACTIONSREBORN_API UAreaActionUndoDismantle : public UAreaAction
{
	GENERATED_BODY()

public:
	// The server knows what to undo
	virtual bool NeedsArea() const override { return false; }
	virtual void Start() override;
	virtual void OnResult(const FAreaActionsResult& Result) override;

	UFUNCTION()
	void Undo();
	UFUNCTION()
	void Cancel();
};

// The area's buildings into the selection of the Build Gun's dismantle mode, on the player's own machine: the dismantling, its refund and its
// checks on the server are the game's. The tool goes out of the player's hands for the Build Gun, and this action with it, so the marking
// goes on without either
UCLASS()
class AREAACTIONSREBORN_API UAreaActionSelectDismantle : public UAreaAction
{
	GENERATED_BODY()

public:
	virtual void Start() override;

	// The game's limit of one selection in this mode, and what is selected now (for the test mode)
	static int32 GetLimit(const UFGBuildGunStateDismantle* State);
	static int32 GetSelected(const UFGBuildGunStateDismantle* State);
	// The test mode: one building more in the selection, as by the player's hand
	static void SelectForTest(UFGBuildGunStateDismantle* State, AActor* Actor);
	// As the game's own dismantling of a selection asks the server
	static void DismantleForTest(UFGBuildGunStateDismantle* State, const TArray<FDismantleLightweightBundle>& Bundles);
	// The player's Build Gun when it is out and in its dismantle mode, else null
	static UFGBuildGunStateDismantle* GetState(const AFGCharacterPlayer* Player);
	// The server takes a big selection of any player down over many frames; the game alone does it in one
	static void HookDismantle();

private:
	// The buildings of the area, a slice a frame
	void Gather();
	struct FMarking;
	// The next slice of the marking, once the Build Gun is out; false when it is over
	static bool Mark(FMarking& Marking);
	static void TellLimit(const FMarking& Marking);
	class FTakeDown;
	// False: the game does it itself (few buildings)
	static bool TakeDownInSlices(UFGBuildGunStateDismantle* State, const TArray<AActor*>& Actors, const TArray<FDismantleLightweightBundle>& Bundles);

	AreaActionsBuildings::FCollector Collector;
	TArray<AreaActionsBuildings::FSnapshot> Buildings;
};

// "Load" or "Unload", then the request; closing the window cancels
UCLASS()
class AREAACTIONSREBORN_API UAreaActionSetStationMode : public UAreaAction
{
	GENERATED_BODY()

public:
	virtual void Start() override;
	virtual void OnResult(const FAreaActionsResult& Result) override;

	UFUNCTION()
	void Load();
	UFUNCTION()
	void Unload();

private:
	void Send(bool bInLoad);
	bool bLoad = false;
};

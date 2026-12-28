#pragma once

#include "CoreMinimal.h"
#include "AreaActionsTypes.h"
#include "Equipment/FGEquipment.h"
#include "AreaActionsEquipment.generated.h"

class AAreaActionBase;
class AFGBuildable;
class UFGRecipe;
class IInputProcessor;
class UAreaActionsRCO;
class UMaterialInterface;
class FAreaActionsAimDepth;
namespace AreaActionsBuildings { struct FSnapshot; struct FHeights; }

// Parent of the tool Blueprint Equip_AreaActions. Functions here keep the name and the pins of the Blueprint functions they replace, so
// the Blueprint's call nodes bind to them once the Blueprint's own version is removed.
UCLASS(Abstract)
class AREAACTIONSREBORN_API AAreaActionsEquipment : public AFGEquipment
{
	GENERATED_BODY()

public:
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

	// The Blueprint's WasEquipped and WasUnEquipped make and remove the tool's windows, indicators and input mode. The game calls both for
	// every player's tool, also on the server and on the other clients: there only the game's own part runs, the Blueprint's is skipped.
	// Their Tick runs only for a tool this game's own player holds. A WasEquipped that came before the character was the local one is
	// made up for on the next tick.
	virtual void ProcessEvent(UFunction* Function, void* Parameters) override;

	// The Blueprint's InitOnServer(Action) is a "Run on Server" event that spawns the action's actor of the class it is given. The action
	// with its windows belongs to the player's own game and the server takes no class from a client, so here the event runs where it is
	// called and never goes over the network; one that still arrives from a client is dropped (ProcessEvent).
	virtual int32 GetFunctionCallspace(UFunction* Function, FFrame* Stack) override;

	// The 8 corners of the building's box in the world: its clearance box, or without one, the bounds of its class default and of its
	// lightweight instance meshes. Empty for classes the copy skips that have no clearance (as the original did).
	UFUNCTION(BlueprintCallable, Category = "Area Actions")
	void GetActorCorners(AFGBuildable* Buildable, TArray<FVector>& Corners);

	// The same box in the building's local space; false when there is none
	static bool GetLocalBox(const AFGBuildable* Buildable, FBox& OutBox);

	// The actions in the tool's menu: the world module's list (both on the server and on clients)
	UFUNCTION(BlueprintCallable, Category = "Area Actions")
	void GetAvailableActions(TArray<TSubclassOf<AAreaActionBase>>& Actions);

	// The building under the mouse becomes the area: its 4 corners and its height, actors and lightweights alike (the original's
	// SelectBuilding missed lightweights)
	UFUNCTION(BlueprintCallable, Category = "Area Actions")
	void SelectBuilding();

	// The Blueprint's RaycastMouseWithRange past the tool's own indicators, or with bCorners only past its walls; false when nothing is
	// in range
	bool RaycastMouse(FHitResult& Out, bool bCorners = false);

	// The mouse wheel turned by Delta notches: with a wall of the area under the mouse the nearer height limit moves by 1 m a notch, up or
	// down with the wheel, and goes on moving when it has passed the mouse. False when the wheel is not the tool's (no wall there, a window open, an action running): then the game gets it
	bool WheelOnWall(float Delta);

	// The selection as a request carries it, read from the Blueprint's CornerLocations, MinZ and MaxZ; false when they are missing
	bool GetArea(FAreaActionsArea& Out) const;

	// The menu's "Enable flying" / "Disable flying": the local player's character flies or walks, the server's copy too
	void ToggleFlying();
	// Flying on or off for one character, where it is called (the client for its own moves, the server for the moves it takes)
	static void ApplyFlying(ACharacter* Character, bool bFly);
	static bool IsFlying(const ACharacter* Character);

	// The middle mouse button: the Build Gun takes the recipe of the building under the mouse (actor or lightweight) and goes into the hand
	void SampleBuilding();

	// The corners in order around the area, so its walls never cross; true when the order changed
	bool OrderCorners();
	// The recipe that builds the building's class: the one it was built with when the player has it, otherwise one of the Build Gun's
	static TSubclassOf<UFGRecipe> FindBuildRecipe(UWorld* World, const AreaActionsBuildings::FSnapshot& Building, TSubclassOf<UObject> BuildGun);

protected:
	virtual void WasEquipped_Implementation() override;

private:
	// The Blueprint's WasEquipped ran here (the tool is this game's own player's), so its WasUnEquipped has to run as well
	bool bEquippedLocally = false;
	// A WasEquipped came while the character was not yet the local one, and no WasUnEquipped after it
	bool bEquipPending = false;
	// The Blueprint's WasEquipped runs late: the game's own part of it has run already
	bool bSkipNativeEquip = false;
	bool bRejectLogged = false;

	// --- The aim in the corner mode ---
	// What a left click does, read once a frame after the camera has moved and shown to the player: a thin marker where a pillar will
	// stand, or the pillar that will go in another colour. The click does what was shown

	struct FAim
	{
		// A pillar goes to Hit.Location
		bool bPlace = false;
		// The corner whose pillar is under the crosshair: it goes
		int32 Corner = INDEX_NONE;
		FHitResult Hit;
	};
	FAim Aim;
	FDelegateHandle AimHandle;
	UPROPERTY(Transient)
	TObjectPtr<AActor> Marker;
	// The marker's size before it is scaled
	FVector MarkerSize = FVector::OneVector;
	// The pillar in the other colour, and the material it had
	TWeakObjectPtr<AActor> Lit;
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> PillarMaterial;
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> RemoveMaterial;

	// No window, action or photo mode has the mouse
	bool HasMouse() const;
	bool IsCornerMode() const;
	// The Blueprint's CornerIndicators or AreaWalls
	const TArray<AActor*>& GetIndicators(const TCHAR* Name) const;
	// The nearest collision along the ray, without the tool's own indicators
	bool TraceSurface(const FVector& From, const FVector& Along, double Range, FHitResult& Out) const;
	// How far behind the collision (before it: less than 0) the picture of a frame shows the surface: a building's collision is only
	// roughly what the player sees
	struct FAimShift
	{
		FVector From = FVector::ZeroVector;
		FVector Along = FVector::ForwardVector;
		double Seen = 0.0;
		double By = 0.0;
		// The collision it was measured from
		TWeakObjectPtr<UPrimitiveComponent> Component;
		int32 Item = INDEX_NONE;
		// The building in the picture where a ray hits nothing at all
		TWeakObjectPtr<AActor> Alone;
	};
	FAimShift Shift;
	TSharedPtr<FAreaActionsAimDepth, ESPMode::ThreadSafe> AimDepth;
	void ReadShift(double Range);
	// The surface the player sees along the ray
	bool SeeSurface(const FVector& From, const FVector& Along, double Range, FHitResult& Out);
	FAim ReadAim();
	void ShowAim(const FAim& Show);
	void WatchAim(bool bWatch);
	void ClickCorner(const FAim& At);

	// --- The area's height ---
	// Three corners give the area a bottom and a top: the lowest and highest point of the buildings in it. The player moves either by
	// dragging a wall or with the wheel over it; a limit moved by hand stays when the corners change, the other is read again.

	// The left mouse button went down on a wall. Moving the mouse now drags a height limit; without a move it is a click when the button
	// comes up, with the aim it had going down
	struct FWallPress
	{
		UFunction* Click = nullptr;
		FAim Aim;
		double Pitch = 0.0;
		// The distance along the ground from the camera to the wall, and the height the mouse pointed at there
		double Distance = 0.0;
		double Height = 0.0;
		// The limit it moves and where that was
		double Limit = 0.0;
		bool bTop = false;
		bool bMoved = false;
	};
	FWallPress Press;
	// The wheel's last turn over a wall: its time, the camera's place and direction, the notches not used yet, the limit it moves and where
	// that starts when the area has none there
	struct FWheelTurn
	{
		double At = 0.0;
		FVector From = FVector::ZeroVector;
		FVector Direction = FVector::ZeroVector;
		double Rest = 0.0;
		double Limit = 0.0;
		bool bTop = false;
	};
	FWheelTurn Turn;
	// The menu's action, chosen while the heights were being read: it starts when they are known
	UPROPERTY(Transient)
	TObjectPtr<UClass> WaitingAction;
	// The menu it was chosen in: closed, it takes the choice with it
	TWeakObjectPtr<UObject> WaitingMenu;
	// The heights being read, over several frames
	TSharedPtr<AreaActionsBuildings::FHeights> Heights;
	// SelectBuilding ran in this click: the area has the building's own height
	bool bBuildingSelected = false;
	// The wheel comes here before the game sees it
	TSharedPtr<IInputProcessor> Wheel;

	APlayerController* GetPlayer() const;
	UAreaActionsRCO* GetPlayerRco() const;
	// The area has walls to move, and the tool has the mouse
	bool CanMoveLimits() const;
	// The point of the area's wall under the mouse, at most this far away; false when there is none or something else (a corner, a building) is before it
	bool AimAtWall(FVector& Out, double Range = TNumericLimits<double>::Max());
	// Whether a point of a wall is nearer the top limit than the bottom one; Limit is that limit's height (the point's own when there is
	// no limit yet)
	bool IsNearTop(double Z, double& Limit) const;
	// The height the camera points at, at this distance along the ground
	double AimHeight(double Distance) const;
	void MoveLimit(bool bTop, double Z);
	// The left click: At in the corner mode, the Blueprint's click in the others; then what follows from changed corners
	void Click(UFunction* Function, void* Parameters, const FAim& At);
	bool PressWall(UFunction* Function);
	void UpdatePress();
	void UpdateTurn();
	void StartWaitingAction();
	// Reads the heights for the corners as they are now, a part per frame
	void StartHeights();
	void StepHeights();
	// After the tool was put away in the middle of it
	void ReadUnreadHeights();
	void SetLimits(double Low, double High);
	// The Blueprint draws each limit as a plane over the whole map, solid to other tools' traces; the walls show the height already
	void RemovePlanes();
	void ForgetMoved();
	void WatchWheel(bool bWatch);
};

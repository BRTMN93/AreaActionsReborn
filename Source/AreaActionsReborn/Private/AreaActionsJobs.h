#pragma once

#include "CoreMinimal.h"
#include "AreaActionsServerSubsystem.h"

class UFGRecipe;

// The server jobs of the simple actions. The RCO has checked the request before it makes one.
namespace AreaActionsUndo
{
	class FRecord;
}

namespace AreaActionsJobs
{
	// Manufacturers whose class the recipe lists get it; their solid items go to return crates at the player, fluids are lost,
	// machines that already use the recipe are left alone
	TUniquePtr<FAreaActionsJob> MakeSetRecipe(TSubclassOf<UFGRecipe> Recipe);
	// Every inventory of the buildings and crates in the area, except the power shard and somersloop slots; with bToCrate the solid
	// items go to return crates at the player, fluids are lost
	TUniquePtr<FAreaActionsJob> MakeClearInventories(bool bToCrate);
	// Truck stations (docking stations) and freight platforms
	TUniquePtr<FAreaActionsJob> MakeSetStationMode(bool bLoad);
	// The clock speeds the game's slider knows (%)
	constexpr float MinClock = 1.0f;
	constexpr float MaxClock = 250.0f;
	// One clock speed for every building in the area with the game's clock speed slider. Power shards above 100% come from the player's
	// inventory, the ones in the building count; those no longer needed go back there, or to a return crate at the player. Too few shards:
	// nothing changes, unless bAsFarAsShardsGo: then as many buildings as possible get the speed and the others 100% at most
	TUniquePtr<FAreaActionsJob> MakeSetClock(float Percent, bool bAsFarAsShardsGo);
	// Copy and Fill: copies of the area's buildings where the placement puts them, except onto an equal building; with bUseCost the build
	// cost comes from the player's inventory, then the storage containers within ContainerDistance cm of the player, then the dimensional
	// depot: the whole cost must be there at the start (else nothing is built), each copy is paid in the frame it is built
	TUniquePtr<FAreaActionsJob> MakePlaceCopies(const FAreaActionsPlacement& Placement, bool bUseCost, double ContainerDistance);
	// MassDismantle: every building, lightweight and crate in the area the game lets anyone dismantle; the refund goes into return crates
	// at the player, fluids are lost
	TUniquePtr<FAreaActionsJob> MakeDismantle(EAreaActionsDismantleRefund Refund);
	// The player's last MassDismantle undone: everything back as it was, for what its refund gave
	TUniquePtr<FAreaActionsJob> MakeUndoDismantle(const TSharedRef<AreaActionsUndo::FRecord>& Record);
	// The test mode: 1 = return crates find no room next to the player, 2 = no crate can be placed at all (for the messages); 0 = off
	void SetCratesFailForTest(int32 Mode);
	// The test mode: every Nth copy of a Copy or Fill counts as refused by the game (a refused copy costs nothing); 0 = off
	void SetRefuseCopiesForTest(int32 EveryNth);
	// Most copies one request may build (AreaActions.MaxSpawnPerRequest)
	int32 GetMaxSpawn();
}

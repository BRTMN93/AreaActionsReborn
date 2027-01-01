#pragma once

#include "CoreMinimal.h"
#include "AreaActionsTypes.generated.h"

// The selected area: a polygon in XY and a height range. Comes from the client, so the server checks it before any use.
USTRUCT(BlueprintType)
struct AREAACTIONSREBORN_API FAreaActionsArea
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	TArray<FVector2D> Polygon;

	// No limit is sent as -/+UE_BIG_NUMBER
	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	double MinZ = -UE_BIG_NUMBER;

	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	double MaxZ = UE_BIG_NUMBER;

	// The original's rule: the point is in the polygon (ray casting, edges as the original counted them) and MinZ <= Z <= MaxZ
	bool Contains(const FVector& Point) const;
};

UENUM(BlueprintType)
enum class EAreaActionsResultCode : uint8
{
	Ok,
	// The server refused the request (bad data, no tool in hand); the world did not change
	Rejected,
	// The player already has an action running
	Busy,
	// Nothing in the area the action works on
	NothingInArea,
	// Every building the action works on already has the asked state (SetRecipe); Copy and Fill: every copy would stand on an equal building
	AlreadySet,
	// Copy and Fill: the player has not got the build cost; Missing lists what lacks, nothing was built or taken
	MissingItems,
	// Copy and Fill: more buildings than AreaActions.MaxSpawnPerRequest; Buildings is the count asked, Items the limit
	TooMany,
	// Undo dismantle: the player has dismantled nothing since the world was loaded, or has undone it
	NothingToUndo,
	// SetClock: the player's inventory lacks power shards; ShardsTaken is what the whole area needs, ShardsHave what the player has
	MissingShards,
	// SetClock: above 100% before the game has unlocked overclocking
	Locked,
};

// What MassDismantle gives back
UENUM(BlueprintType)
enum class EAreaActionsDismantleRefund : uint8
{
	// Nothing
	None,
	// The game's refund: the build cost (none with "No Build Cost") and what the buildings hold
	All,
	// The build cost and the buildings' upgrades (power shards, somersloops), without what machines and containers hold; refused with
	// "No Build Cost", where there is no build cost
	CostOnly,
};

USTRUCT(BlueprintType)
struct AREAACTIONSREBORN_API FAreaActionsClassCount
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	TObjectPtr<UClass> Class = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Count = 0;
};

// The server's answer. Kept small: an RPC carries at most 64 KB, so the counts per class stop at MaxCounts.
USTRUCT(BlueprintType)
struct AREAACTIONSREBORN_API FAreaActionsResult
{
	GENERATED_BODY()

	static constexpr int32 MaxCounts = 32;

	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	EAreaActionsResultCode Code = EAreaActionsResultCode::Ok;

	// Buildings the action changed
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Buildings = 0;

	// Solid items the action moved or removed
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Items = 0;

	// Fluids the action removed, in the game's inventory units (1000 per m3)
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Fluid = 0;

	// Return crates made; CratesAway of them stand where the last changed building was, not at the player
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Crates = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 CratesAway = 0;

	// Solid items that should have gone into a crate but no crate could be placed
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Lost = 0;

	// MassDismantle: buildings the game does not let anyone dismantle (CanDismantle), left standing. Its undo: buildings that did not come
	// back (their place is taken)
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Skipped = 0;

	// Copy, Fill: belts, pipes, tracks and wires left out because they lead out of the copy, and buildings the game limits (HUB, Space
	// Elevator, extractors), of the pattern
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 SkippedConnections = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 SkippedLimited = 0;

	// SetClock: buildings that ran at the asked clock speed before; of Buildings, the ones that got 100% for want of shards
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Already = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 Capped = 0;

	// SetClock: power shards out of the player's inventory, and back into it or a crate
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 ShardsTaken = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 ShardsGiven = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	int32 ShardsHave = 0;

	// Changed buildings per class
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	TArray<FAreaActionsClassCount> Counts;

	// Items missing for the build cost (Copy, Fill) or for an undo, at most MaxCounts kinds
	UPROPERTY(BlueprintReadOnly, Category = "Area Actions")
	TArray<FAreaActionsClassCount> Missing;

	void AddCount(UClass* Class);
};

// Where Copy and Fill put the copies: the player's numbers, not transforms. Both sides turn them into transforms with the same code
// (AreaActionsBuildings), from the buildings each side finds in the area; the server checks every number before use.
USTRUCT(BlueprintType)
struct AREAACTIONSREBORN_API FAreaActionsPlacement
{
	GENERATED_BODY()

	// Fill (a grid of copies) instead of Copy (one copy moved and turned)
	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	bool bFill = false;

	// Copy: the move in cm, along the area's own axes (its most common building rotation)
	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	FVector Delta = FVector::ZeroVector;

	// Copy: the turn around Z in degrees, round the rotation centre
	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	double Yaw = 0.0;

	// Copy: the rotation centre in cm from the area's reference point (the middle of the buildings, at their lowest point), world axes
	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	FVector RotationCenter = FVector::ZeroVector;

	// Fill: the gap between copies in cm, per axis of the area
	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	FVector Border = FVector::ZeroVector;

	// Fill: copies per axis, the pattern itself included; negative fills the other way
	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	FIntVector Amount = FIntVector(1, 1, 1);

	// Fill: the rise in cm per step along X and along Y
	UPROPERTY(BlueprintReadWrite, Category = "Area Actions")
	FVector2D Ramp = FVector2D::ZeroVector;
};

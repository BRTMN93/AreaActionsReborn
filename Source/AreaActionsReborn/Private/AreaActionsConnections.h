#pragma once

#include "CoreMinimal.h"
#include "Components/SplineComponent.h"
#include "Templates/SubclassOf.h"
#include "UObject/ObjectKey.h"

class AActor;
class AFGBuildable;
class AFGBuildableBlueprintDesigner;
class UFGItemDescriptor;
struct FAreaActionsArea;
struct FElevatorFloorStopInfo;

// What joins buildings: belts, lifts, pipes, hypertubes, tracks and wires, and the links between any two buildings. Copy and Fill read it
// from the pattern and build it again between the copies.
namespace AreaActionsBuildings
{
	struct FSnapshot;
	struct FPlanned;

	enum class ELink : uint8
	{
		// UFGFactoryConnectionComponent, UFGPipeConnectionComponentBase (pipes and hypertubes), UFGRailroadTrackConnectionComponent
		Belt,
		Pipe,
		Track,
		// UFGTrainPlatformConnection: one platform to the next
		Platform,
		// A wire's end (Own is "0" or "1") at a UFGCircuitConnectionComponent
		Power,
		// A reference a signal keeps (Own is the property) to a track's connection
		Signal,
		// A switch control to the track connection it turns
		Switch,
		// A train platform to the track it stands on, a building of its own that belongs to the platform
		OwnTrack,
		// A floor or wall hole a lift or a pipe goes through (Own is the connection the hole holds, bTop its side)
		Hole,
		// The belt a throughput monitor hangs on
		Snapped,
		// A vehicle path's or a truck station's node (Own is the property)
		PathNode,
		// A Personnel Elevator's floor stop to the elevator
		Elevator
	};

	// One end of a building at another building. Components are found by name: the copy has the class of its source
	struct FLink
	{
		ELink Kind = ELink::Belt;
		FName Own;
		TWeakObjectPtr<AActor> Other;
		// Undo: Other, also after it is gone
		FObjectKey OtherKey;
		FName OtherName;
		// Other's index in the buildings collected, or none when it is not one of them (FLinker)
		int32 OtherIndex = INDEX_NONE;
		bool bTop = false;
		// Power: the wires at that connection, this one with them. They may be more than it takes now
		int32 Wires = 0;
	};

	// One saved property of the building, as the game would save it
	struct FSavedProperty
	{
		FName Name;
		TArray<uint8> Bytes;
	};

	// What a building needs beyond its class, place and recipe to stand joined to others
	struct FWiring
	{
		// It only joins others (a belt, lift, pipe, hypertube, track or wire): copied when none of its ends leads out of the copy
		bool bConnector = false;
		// Its shape is a spline: the actor itself never turns, the points do
		bool bSpline = false;
		TArray<FSplinePointData> Spline;
		// Where a connector's two ends are in the world
		FVector Ends[2] = { FVector::ZeroVector, FVector::ZeroVector };
		// An end that is joined to nothing, or to something this side does not know, has no link; bEndJoined says which
		FName EndNames[2];
		TArray<FSavedProperty> Properties;
		TArray<FLink> Links;
		// The power connections that take more wires than the class's do: another mod raised it on this building
		TMap<FName, int32> MaxWires;
		// A floor stop's name and icon, which its elevator keeps
		TSharedPtr<FElevatorFloorStopInfo> FloorStop;
		// What one like it costs, by its length or thickness: read with the shape, the actor may be gone when it is asked for
		TMap<TSubclassOf<UFGItemDescriptor>, int32> Cost;
	};

	// Belts, lifts, pipes, hypertubes, tracks, wires, vehicle paths
	bool IsConnector(const UClass* Class);
	// A train platform's own track: a part of it, copied with it and not counted
	bool IsPlatformTrack(const AFGBuildable* Actor);
	// A platform's track or a vehicle path's node, which the game makes with them: no result counts it
	bool IsPart(const AFGBuildable* Actor);
	// Where a standing connector's two ends are in the world; untouched for any other building
	void GetEnds(const AFGBuildable* Actor, FVector (&Out)[2]);
	// The shape and the ends of an actor; none when it has nothing the copy must carry
	TSharedPtr<FWiring> ReadWiring(AFGBuildable* Actor);

	// Finds which building each link leads to and leaves out the connectors that lead out of the copy, a part per call; true when done
	struct FLinker
	{
		// Belts, pipes and wires left out: those collected that lead out, and those from outside at a copied building; each counted once
		int32 SkippedConnections = 0;
		// Buildings left out because the game limits them (IsLimited), without their parts
		int32 SkippedLimited = 0;

		bool Step(const FAreaActionsArea& Area, TArray<FSnapshot>& Buildings, double EndTime);

	private:
		TMap<const AActor*, int32> Index;
		// The tracks that belong to a copied platform
		TSet<const AActor*> PlatformTracks;
		TSet<const AActor*> Outside;
		int32 IndexCursor = 0;
		int32 LinkCursor = 0;
		int32 OutsideCursor = 0;
		bool bLeftOut = false;
	};

	// The copies built so far, by grid cell and source building
	struct FBuilt
	{
		TMap<uint64, TWeakObjectPtr<AFGBuildable>> Actors;
		// Copies planned onto another copy of the same plan (overlapping cells of a Fill), and that other one
		TMap<uint64, uint64> Twins;
		// Links that lead out of the buildings built are joined to what stands there (Undo); a copy leaves them alone
		bool bJoinStanding = false;
		// Undo: a new actor's own settings, before its shape and its construction
		TFunction<void(AFGBuildable* Actor, int32 Source)> Configure;
		// Undo: the Blueprint Designer the building stood in, or null
		TFunction<AFGBuildableBlueprintDesigner*(int32 Source)> Designer;

		static uint64 Key(int32 Cell, int32 Source) { return static_cast<uint64>(static_cast<uint32>(Cell)) << 32 | static_cast<uint32>(Source); }
		AFGBuildable* Find(int32 Cell, int32 Source) const
		{
			const uint64 Own = Key(Cell, Source);
			const uint64* Twin = Twins.Find(Own);
			return Actors.FindRef(Twin ? *Twin : Own).Get();
		}
	};

	// The order copies are built in: buildings, tracks, the platforms on them, belts and pipes, then wires, signals and switches
	int32 GetPhase(const FSnapshot& Building);
	// The shape, before the actor's construction
	void ApplyShape(AFGBuildable* Actor, const FWiring& Wiring, const FQuat& Turn);
	// Finishes an actor spawned deferred with its links to the copies that stand already: belts, pipes and tracks before its BeginPlay,
	// as the build gun does, the rest after it
	void FinishLinked(AFGBuildable* Actor, const FTransform& Transform, const FSnapshot& Source, const FPlanned& Copy, const FBuilt& Built);
}

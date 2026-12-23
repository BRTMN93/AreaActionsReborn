#pragma once

#include "CoreMinimal.h"
#include "AreaActionsBuildings.h"
#include "FGInventoryComponent.h"
#include "FGTrainDockingRules.h"
#include "UObject/GCObject.h"
#include "UObject/ObjectKey.h"

class AFGCrate;
class AFGDroneStationInfo;
class AFGDroneVehicle;
class AFGTrain;
class AFGWheeledVehicleIdentifier;

// What one MassDismantle took down, kept until its player undoes it, dismantles again or leaves the world: every building as it stood
// (place, settings, contents, links) and what its refund put into the crates.
namespace AreaActionsUndo
{
	// An object a setting names: an asset or class, or an actor of the world or a part of one (Part is its name)
	struct FReference
	{
		UObject* Asset = nullptr;
		FObjectKey Key;
		TWeakObjectPtr<AActor> Actor;
		FName Part;
	};

	// One property as the game saves it; objects are written as numbers in the building's References
	struct FSetting
	{
		FName Name;
		TArray<uint8> Bytes;
		// It names something in the world: read again when everything stands
		bool bWorld = false;
	};

	// The settings of a component
	struct FPart
	{
		FName Name;
		TArray<FSetting> Settings;
	};

	struct FContents
	{
		FName Name;
		// Its number among the actor's inventories, for one without a lasting name
		int32 Number = 0;
		TArray<TPair<int32, FInventoryStack>> Stacks;
	};

	// What a building needs beyond its snapshot to be as it was
	struct FState
	{
		TArray<FSetting> Settings;
		TArray<FPart> Parts;
		TArray<FReference> References;
		TArray<FContents> Inventories;
		// The fluid at each of its pipe connections
		TArray<TPair<FName, TSubclassOf<UFGItemDescriptor>>> Fluids;
		// The Blueprint Designer it stood in
		FReference Designer;
		float Potential = 1.0f;
		float Boost = 1.0f;
		// A station's name
		FText Name;
		FReference LinkedPortal;
		// A Drone Port's drone, the port it flies to and those that fly to it
		TSubclassOf<AFGDroneVehicle> Drone;
		TWeakObjectPtr<AFGDroneVehicle> DroneActor;
		bool bDroneGone = false;
		TArray<FContents> DroneInventories;
		FReference DroneTarget;
		TArray<FReference> DroneSources;
		// What the refund put into the crates: the build cost and, apart from it, the contents
		AreaActionsBuildings::FItemCounts Cost;
		AreaActionsBuildings::FItemCounts Contents;
	};

	// A crate that lay in the area
	struct FLooseCrate
	{
		FVector Location = FVector::ZeroVector;
		bool bDeath = false;
		TArray<FInventoryStack> Stacks;
		AreaActionsBuildings::FItemCounts Contents;
	};

	// A train's timetable with a stop at a dismantled station
	struct FTimetable
	{
		struct FStop
		{
			// The station's identifier, and the station
			FObjectKey Identifier;
			FObjectKey Station;
			FTrainDockingRuleSet Rules;
		};
		TWeakObjectPtr<AFGTrain> Train;
		TArray<FStop> Stops;
	};

	// A truck's route with a dismantled node in it
	struct FRoute
	{
		TWeakObjectPtr<AFGWheeledVehicleIdentifier> Vehicle;
		TArray<FGuid> Nodes;
		bool bAutopilot = false;
	};

	class FRecord : public FGCObject
	{
	public:
		// By the same index
		TArray<AreaActionsBuildings::FSnapshot> Buildings;
		TArray<FState> States;
		TArray<FLooseCrate> LooseCrates;
		TArray<FTimetable> Timetables;
		TArray<FRoute> Routes;
		// The refund's crates
		TArray<TWeakObjectPtr<AFGCrate>> Crates;

		// Before the first building goes: the timetables of every train
		void ReadTimetables(UWorld* World);
		// ... and the routes of every truck
		void ReadRoutes(UWorld* World);
		// Before the first building goes: how the actor and all that goes with it is joined to others
		void ReadLinks(AFGBuildable* Actor);
		// Right before the actor goes: its place, settings and contents. Its index, none for one the game makes itself
		int32 Add(AFGBuildable* Actor);
		int32 AddLightweight(const AreaActionsBuildings::FSnapshot& Building);
		void AddLooseCrate(const AFGCrate* Crate);
		// After the last building: the switches that went with their tracks, which building each link leads to
		void Finish();

		// The settings into a new actor before its construction. Built gives the actor a building of the record is now
		void ConfigureBefore(AFGBuildable* Actor, int32 Index, const AreaActionsBuildings::FBuilt& Built) const;
		// The rest right after its BeginPlay; returns the solid items put back into it
		AreaActionsBuildings::FItemCounts ConfigureAfter(AFGBuildable* Actor, int32 Index, const AreaActionsBuildings::FBuilt& Built) const;
		// When all stand: what names other buildings
		void Connect(AFGBuildable* Actor, int32 Index, const AreaActionsBuildings::FBuilt& Built) const;
		// A moment later, when the game has made its pipe networks: their fluids
		void FillPipes(UWorld* World, const AreaActionsBuildings::FBuilt& Built) const;
		// The stops at the stations that are back, each behind the nearest earlier stop that is still there
		void RestoreTimetables(const AreaActionsBuildings::FBuilt& Built) const;
		// The same for the nodes in the trucks' routes, which the game takes out with a node
		void RestoreRoutes(UWorld* World, const AreaActionsBuildings::FBuilt& Built) const;
		// The Blueprint Designer it stood in, or null
		AFGBuildableBlueprintDesigner* FindDesigner(int32 Index, const AreaActionsBuildings::FBuilt& Built) const;
		bool IsInDesigner(int32 Index) const;
		// It names buildings of the record in its settings, so it is built after them
		bool NeedsOthers(int32 Index) const;
		void ForEachNamed(int32 Index, TFunctionRef<void(int32 Other)> Do) const;
		// What an extractor stood on, or null
		AActor* FindResource(int32 Index) const;

		virtual void AddReferencedObjects(FReferenceCollector& Collector) override;
		virtual FString GetReferencerName() const override { return TEXT("AreaActionsUndo::FRecord"); }

	private:
		AActor* Resolve(const FReference& Reference, const AreaActionsBuildings::FBuilt& Built) const;
		void KeepAll(const UStruct* Struct, const void* Data);

		// The snapshots read before the first building went
		TMap<FObjectKey, AreaActionsBuildings::FSnapshot> Read;
		// Those whose own links are read, not only their snapshots
		TSet<FObjectKey> Walked;
		// And their settings that name others: the game clears them as those go (the HUB's burners)
		TMap<FObjectKey, TPair<TArray<FSetting>, TArray<FReference>>> Early;
		TMap<FObjectKey, int32> Index;
		// The path nodes read, by what routes call them
		TMap<FGuid, FObjectKey> Nodes;
		// Classes and assets the record names
		TSet<TObjectPtr<UObject>> Keep;
	};
}

#include "AreaActionsJobs.h"
#include "AreaActionsBuildings.h"
#include "AreaActionsLog.h"
#include "AreaActionsRCO.h"
#include "AreaActionsUndo.h"
#include "GameFramework/PlayerState.h"
#include "Buildables/FGBuildableStorage.h"
#include "FGBuildableSubsystem.h"
#include "FGCentralStorageSubsystem.h"
#include "HAL/IConsoleManager.h"
#include "Buildables/FGBuildableAutomatedWorkBench.h"
#include "Buildables/FGBuildableDockingStation.h"
#include "Buildables/FGBuildableDroneStation.h"
#include "Buildables/FGBuildableFrackingExtractor.h"
#include "FGBuildablePowerBooster.h"
#include "Buildables/FGBuildableHubTerminal.h"
#include "Buildables/FGBuildableManufacturer.h"
#include "Buildables/FGBuildableTrainPlatformCargo.h"
#include "FGCharacterPlayer.h"
#include "FGCrate.h"
#include "FGDroneVehicle.h"
#include "FGInventoryComponent.h"
#include "EngineUtils.h"
#include "Algo/Count.h"
#include "Algo/StableSort.h"
#include "Buildables/FGBuildableSpaceElevator.h"
#include "Buildables/FGBuildableTradingPost.h"
#include "Buildables/FGBuildableWire.h"
#include "FGCircuitConnectionComponent.h"
#include "FGLightweightBuildableSubsystem.h"
#include "FGItemPickup_Spawnable.h"
#include "FGRecipe.h"
#include "Resources/FGExtractableResourceInterface.h"
#include "Resources/FGEquipmentDescriptor.h"
#include "Resources/FGItemDescriptor.h"
#include "Resources/FGPowerShardDescriptor.h"

static TAutoConsoleVariable<int32> CVarMaxSpawnPerRequest(TEXT("AreaActions.MaxSpawnPerRequest"), 10000,
	TEXT("Most buildings one Copy or Fill may build; a larger request is refused before anything changes"));

// The game starts a dismantle effect for each building actor one frame later, at about 2 ms each: outside the time budget, which sees
// the dismantling alone (measured: 80 to 100 a frame made frames of 150 to 200 ms)
static TAutoConsoleVariable<int32> CVarDismantleActorsPerFrame(TEXT("AreaActions.DismantleActorsPerFrame"), 25,
	TEXT("Most building actors one MassDismantle takes down in a frame (lightweight buildings do not count); 0 = the time budget alone"));

namespace
{
	struct FTaken
	{
		int32 Solids = 0;
		// Liquids and gases, in inventory units (1000 per m3)
		int32 Fluid = 0;
	};

	// The return crates of one job. Stacks go in the moment they leave a building, as they are (their item state too), so a save made
	// while the job runs finds every item either still in its building or in a crate. A crate takes at most MaxStacks stacks
	// (a crate's limit). At the end the crates are packed again: as few crates as the stacks need, each item type whole in one crate and
	// the stacks sorted by type; only a type with more than MaxStacks stacks of its own spans crates.
	class FReturnCrates
	{
	public:
		// 200 stacks keep a crate's window and the replication of its inventory small: about four Industrial Storage Containers
		static constexpr int32 MaxStacks = 200;

		explicit FReturnCrates(const TCHAR* InJob) : Job(InJob) {}

		// A solid stack into the current crate or a new one next to the player; when the player left or there is no room there, where
		// Fallback is (the building the items came from), rather than lose them. Returns the items placed; the rest is counted as lost,
		// unless the caller keeps it (bKeepsRest)
		int32 Add(UWorld* World, const FInventoryStack& Stack, AFGCharacterPlayer* Player, const FVector& Fallback, bool bKeepsRest = false)
		{
			LastWorld = World;
			LastPlayer = Player;
			LastFallback = Fallback;
			FInventoryStack Left = Stack;
			while (Left.HasItems())
			{
				if (AFGCrate* Crate = Current.Get())
				{
					Crate->SetAllowAddingItems(true);
					const int32 Added = Crate->GetInventory()->AddStack(Left, true);
					Crate->SetAllowAddingItems(false);
					Left.NumItems -= Added;
					Items += Added;
					if (Added > 0)
					{
						continue;
					}
				}
				// A crate that took nothing would be followed by another forever
				if (!Spawn(World, Left, Player, Fallback))
				{
					Lost += bKeepsRest ? 0 : Left.NumItems;
					return Stack.NumItems - Left.NumItems;
				}
			}
			return Stack.NumItems;
		}

		// Packs the crates again, shrinks them to the stacks they hold; the counts go into the result
		void Finish(FAreaActionsResult& Result)
		{
			Repack();
			for (const TWeakObjectPtr<AFGCrate>& Weak : All)
			{
				UFGInventoryComponent* Inventory = Weak.IsValid() ? Weak->GetInventory() : nullptr;
				if (!Inventory)
				{
					continue;
				}
				// Only the empty slots after the last stack go: a player may have taken items from the middle meanwhile
				int32 Used = 0;
				for (int32 Index = 0; Index < Inventory->GetSizeLinear(); ++Index)
				{
					Used = Inventory->IsSomethingOnIndex(Index) ? Index + 1 : Used;
				}
				if (Used > 0 && Used < Inventory->GetSizeLinear())
				{
					Weak->SetAllowAddingItems(true);
					Inventory->Resize(Used);
					Weak->SetAllowAddingItems(false);
				}
			}
			Away = Algo::CountIf(All, [this](const TWeakObjectPtr<AFGCrate>& Weak) { return AwayCrates.Contains(Weak); });
			Result.Crates = All.Num();
			Result.CratesAway = Away;
			Result.Lost = Lost;
			if (Lost > 0)
			{
				UE_LOG(LogAreaActionsCpp, Error, TEXT("%s could not place a crate: %d items lost"), Job, Lost);
			}
			if (!All.IsEmpty())
			{
				UE_LOG(LogAreaActionsCpp, Display, TEXT("%s crates %d (%d away from the player) with %d items"), Job, All.Num(), Away, Items);
			}
		}

		const TArray<TWeakObjectPtr<AFGCrate>>& GetCrates() const { return All; }

		// The test mode's failures (for the messages): 1 = no room next to the player, 2 = no crate anywhere
		static int32 FailForTest;

	private:
		// All stacks out of the crates and back in by first-fit-decreasing: a type's whole crates first, then the rest of each type,
		// the largest first, into the first crate with room for all of it. Item states stay (stacks with a state are moved as they are)
		void Repack()
		{
			// A crate emptied meanwhile (by a player, or by the job itself) is gone
			All.RemoveAll([](const TWeakObjectPtr<AFGCrate>& Weak) { return !Weak.IsValid(); });
			TArray<AFGCrate*> Crates;
			TMap<UClass*, TArray<FInventoryStack>> ByType;
			for (const TWeakObjectPtr<AFGCrate>& Weak : All)
			{
				AFGCrate* Crate = Weak.Get();
				UFGInventoryComponent* Inventory = Crate ? Crate->GetInventory() : nullptr;
				if (!Inventory)
				{
					continue;
				}
				Crates.Add(Crate);
				TArray<FInventoryStack> Stacks;
				Inventory->GetInventoryStacks(Stacks);
				for (const FInventoryStack& Stack : Stacks)
				{
					if (Stack.HasItems())
					{
						ByType.FindOrAdd(Stack.Item.GetItemClass()).Add(Stack);
					}
				}
				Crate->SetAllowAddingItems(true);
				Inventory->Empty();
				Inventory->Resize(MaxStacks);
				Crate->SetAllowAddingItems(false);
			}
			if (Crates.IsEmpty())
			{
				return;
			}
			ByType.KeySort([](const UClass& A, const UClass& B) { return A.GetName() < B.GetName(); });
			TArray<TArray<FInventoryStack>> Bins;
			TArray<TArray<FInventoryStack>> Rests;
			for (TPair<UClass*, TArray<FInventoryStack>>& Entry : ByType)
			{
				TArray<FInventoryStack> Stacks = MergeStacks(Entry.Key, Entry.Value);
				while (Stacks.Num() >= MaxStacks)
				{
					Bins.Emplace(Stacks.GetData(), MaxStacks);
					Stacks.RemoveAt(0, MaxStacks, EAllowShrinking::No);
				}
				if (!Stacks.IsEmpty())
				{
					Rests.Add(MoveTemp(Stacks));
				}
			}
			const int32 WholeBins = Bins.Num();
			Rests.StableSort([](const TArray<FInventoryStack>& A, const TArray<FInventoryStack>& B) { return A.Num() > B.Num(); });
			for (TArray<FInventoryStack>& Rest : Rests)
			{
				int32 Into = INDEX_NONE;
				for (int32 Index = WholeBins; Index < Bins.Num() && Into == INDEX_NONE; ++Index)
				{
					Into = Bins[Index].Num() + Rest.Num() <= MaxStacks ? Index : INDEX_NONE;
				}
				if (Into == INDEX_NONE)
				{
					Bins.Emplace();
					Into = Bins.Num() - 1;
				}
				Bins[Into].Append(Rest);
			}
			TArray<TWeakObjectPtr<AFGCrate>> Kept;
			for (int32 Index = 0; Index < Bins.Num(); ++Index)
			{
				TArray<FInventoryStack>& Bin = Bins[Index];
				Bin.StableSort([](const FInventoryStack& A, const FInventoryStack& B) { return GetNameSafe(A.Item.GetItemClass()) < GetNameSafe(B.Item.GetItemClass()); });
				AFGCrate* Crate = Index < Crates.Num() ? Crates[Index] : nullptr;
				int32 From = 0;
				if (!Crate)
				{
					bool bAway = false;
					Crate = NewCrate(LastWorld.Get(), Bin[0], LastPlayer.Get(), LastFallback, bAway);
					if (!Crate)
					{
						// No crate beyond the ones there were: the stacks go wherever the kept crates have room. They always fit, the old
						// crates held them all before and merging only lowers the number of stacks; anything left would be lost
						for (FInventoryStack Stack : Bin)
						{
							for (int32 Other = 0; Other < Crates.Num() && Stack.HasItems(); ++Other)
							{
								Crates[Other]->SetAllowAddingItems(true);
								Stack.NumItems -= Crates[Other]->GetInventory()->AddStack(Stack, true);
								Crates[Other]->SetAllowAddingItems(false);
							}
							Lost += Stack.NumItems;
							Items -= Stack.NumItems;
						}
						continue;
					}
					From = 1;
					if (bAway)
					{
						AwayCrates.Add(Crate);
					}
				}
				Crate->SetAllowAddingItems(true);
				Crate->GetInventory()->Resize(MaxStacks);
				for (int32 Stack = From; Stack < Bin.Num(); ++Stack)
				{
					const int32 Added = Crate->GetInventory()->AddStack(Bin[Stack], true);
					Lost += Bin[Stack].NumItems - Added;
					Items -= Bin[Stack].NumItems - Added;
				}
				Crate->SetAllowAddingItems(false);
				Kept.Add(Crate);
			}
			for (int32 Index = Bins.Num(); Index < Crates.Num(); ++Index)
			{
				Crates[Index]->Destroy();
			}
			All = MoveTemp(Kept);
			Current = nullptr;
		}

		// A type's stacks without an item state as full stacks of its stack size; stacks with a state stay as they are
		static TArray<FInventoryStack> MergeStacks(UClass* Type, const TArray<FInventoryStack>& Stacks)
		{
			TArray<FInventoryStack> Out;
			int32 Count = 0;
			for (const FInventoryStack& Stack : Stacks)
			{
				if (Stack.Item.HasState())
				{
					Out.Add(Stack);
				}
				else
				{
					Count += Stack.NumItems;
				}
			}
			const int32 Size = FMath::Max(1, UFGItemDescriptor::GetStackSize(TSubclassOf<UFGItemDescriptor>(Type)));
			for (; Count > 0; Count -= Size)
			{
				Out.Emplace(FMath::Min(Count, Size), TSubclassOf<UFGItemDescriptor>(Type));
			}
			return Out;
		}

		// A crate with First in it next to the player, or by Fallback when there is no room there; rows of five, 1.5 m apart, so the
		// game does not have to look for room for each
		AFGCrate* NewCrate(UWorld* World, const FInventoryStack& First, AFGCharacterPlayer* Player, const FVector& Fallback, bool& bAway)
		{
			if (!World || FailForTest == 2)
			{
				return nullptr;
			}
			FSpawnInventoryCrateParameters Parameters;
			Parameters.bAllowCrateMerging = false;
			if (Player)
			{
				Parameters.ActorsToIgnore.Add(Player);
			}
			static constexpr int32 Columns[] = { 0, 1, -1, 2, -2 };
			const int32 Place = All.Num() + Extra++;
			const FVector Offset(Columns[Place % 5] * 150.0, (Place / 5 + 1) * 150.0, 0.0);
			AFGCrate* Crate = Player && FailForTest != 1 ? AFGItemPickup_Spawnable::SpawnInventoryCrate(World, { First }, Player->GetActorLocation() + Offset, Parameters) : nullptr;
			bAway = false;
			if (!Crate)
			{
				Crate = AFGItemPickup_Spawnable::SpawnInventoryCrate(World, { First }, Fallback + Offset, Parameters);
				bAway = true;
			}
			if (Crate && (!Crate->GetInventory() || Crate->GetInventory()->GetNumItems(nullptr) != First.NumItems))
			{
				Crate->Destroy();
				return nullptr;
			}
			return Crate;
		}

		// Takes what the new crate holds out of Left; false when there is no crate or it took nothing
		bool Spawn(UWorld* World, FInventoryStack& Left, AFGCharacterPlayer* Player, const FVector& Fallback)
		{
			// The first stack within its stack size, the rest goes in after the crate has room
			FInventoryStack First = Left;
			First.NumItems = FMath::Min(Left.NumItems, FMath::Max(1, UFGItemDescriptor::GetStackSize(Left.Item.GetItemClass())));
			bool bAway = false;
			AFGCrate* Crate = NewCrate(World, First, Player, Fallback, bAway);
			if (!Crate)
			{
				return false;
			}
			if (bAway)
			{
				AwayCrates.Add(Crate);
			}
			Items += First.NumItems;
			Left.NumItems -= First.NumItems;
			Crate->SetAllowAddingItems(true);
			Crate->GetInventory()->Resize(MaxStacks);
			Crate->SetAllowAddingItems(false);
			Current = Crate;
			All.Add(Crate);
			return true;
		}

		const TCHAR* Job;
		TWeakObjectPtr<AFGCrate> Current;
		TArray<TWeakObjectPtr<AFGCrate>> All;
		TSet<TWeakObjectPtr<AFGCrate>> AwayCrates;
		// Where the last stack came from, for crates the packing at the end needs beyond the ones there are
		TWeakObjectPtr<UWorld> LastWorld;
		TWeakObjectPtr<AFGCharacterPlayer> LastPlayer;
		FVector LastFallback = FVector::ZeroVector;
		int32 Extra = 0;
		int32 Items = 0;
		int32 Lost = 0;
		int32 Away = 0;
	};

	int32 FReturnCrates::FailForTest = 0;

	// AreaActionsJobs::SetRefuseCopiesForTest
	int32 RefuseCopiesForTest = 0;

	// Counts the inventory's contents and empties it; the solid stacks go into Crates when it is given (fluids cannot go into a crate)
	FTaken TakeAll(UFGInventoryComponent* Inventory, FReturnCrates* Crates, AFGCharacterPlayer* Player, const AActor* From)
	{
		TArray<FInventoryStack> Stacks;
		Inventory->GetInventoryStacks(Stacks);
		FTaken Taken;
		for (const FInventoryStack& Stack : Stacks)
		{
			if (!Stack.HasItems())
			{
				continue;
			}
			if (UFGItemDescriptor::GetForm(Stack.Item.GetItemClass()) != EResourceForm::RF_SOLID)
			{
				Taken.Fluid += Stack.NumItems;
				continue;
			}
			Taken.Solids += Stack.NumItems;
			if (Crates)
			{
				Crates->Add(From->GetWorld(), Stack, Player, From->GetActorLocation());
			}
		}
		Inventory->Empty();
		return Taken;
	}

	class FSetRecipeJob final : public FAreaActionsJob
	{
	public:
		explicit FSetRecipeJob(TSubclassOf<UFGRecipe> InRecipe) : Recipe(InRecipe)
		{
			for (const TSubclassOf<UObject>& Class : UFGRecipe::GetProducedIn(Recipe))
			{
				ProducedIn.Add(Class.Get());
			}
		}

		virtual const TCHAR* GetName() const override { return TEXT("SetRecipe"); }

		// The original's test: the machine's own class is in the recipe's list
		virtual bool Matches(const AActor* Actor) const override
		{
			return Actor->IsA<AFGBuildableManufacturer>() && ProducedIn.Contains(Actor->GetClass());
		}

		virtual void Apply(AActor* Actor) override
		{
			AFGBuildableManufacturer* Machine = CastChecked<AFGBuildableManufacturer>(Actor);
			if (Machine->GetCurrentRecipe() == Recipe)
			{
				++AlreadySet;
				return;
			}
			for (UFGInventoryComponent* Inventory : { Machine->GetInputInventory(), Machine->GetOutputInventory() })
			{
				if (Inventory)
				{
					Result.Items += TakeAll(Inventory, &Crates, GetPresentCharacter(), Machine).Solids;
				}
			}
			Machine->SetRecipe(Recipe);
			++Result.Buildings;
			Result.AddCount(Machine->GetClass());
		}

		virtual void Finish(UWorld* World) override
		{
			if (Result.Buildings == 0 && AlreadySet > 0)
			{
				Result.Code = EAreaActionsResultCode::AlreadySet;
			}
			FAreaActionsJob::Finish(World);
			Crates.Finish(Result);
		}

	private:
		TSubclassOf<UFGRecipe> Recipe;
		TArray<UClass*> ProducedIn;
		FReturnCrates Crates{ TEXT("SetRecipe") };
		int32 AlreadySet = 0;
	};

	class FClearInventoriesJob final : public FAreaActionsJob
	{
	public:
		explicit FClearInventoriesJob(bool bInToCrate) : bToCrate(bInToCrate) {}

		virtual const TCHAR* GetName() const override { return TEXT("ClearInventories"); }
		virtual bool Matches(const AActor* Actor) const override { return Actor->FindComponentByClass<UFGInventoryComponent>() != nullptr; }
		virtual bool WantsCrates() const override { return true; }

		virtual void Apply(AActor* Actor) override
		{
			// Power shards and somersloops are upgrades, not contents
			const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Actor);
			const UFGInventoryComponent* Upgrades = Factory ? Factory->GetPotentialInventory() : nullptr;
			TInlineComponentArray<UFGInventoryComponent*> Inventories(Actor);
			FTaken Taken;
			for (UFGInventoryComponent* Inventory : Inventories)
			{
				if (Inventory && Inventory != Upgrades)
				{
					const FTaken One = TakeAll(Inventory, bToCrate ? &Crates : nullptr, GetPresentCharacter(), Actor);
					Taken.Solids += One.Solids;
					Taken.Fluid += One.Fluid;
				}
			}
			// Only buildings something was taken from count, as the player sees it
			if (Taken.Solids > 0 || Taken.Fluid > 0)
			{
				Result.Items += Taken.Solids;
				Result.Fluid += Taken.Fluid;
				++Result.Buildings;
				Result.AddCount(Actor->GetClass());
			}
		}

		virtual void Finish(UWorld* World) override
		{
			FAreaActionsJob::Finish(World);
			Crates.Finish(Result);
		}

	private:
		bool bToCrate;
		FReturnCrates Crates{ TEXT("ClearInventories") };
	};

	class FSetStationModeJob final : public FAreaActionsJob
	{
	public:
		explicit FSetStationModeJob(bool bInLoad) : bLoad(bInLoad) {}

		virtual const TCHAR* GetName() const override { return TEXT("SetStationMode"); }

		virtual bool Matches(const AActor* Actor) const override
		{
			return Actor->IsA<AFGBuildableDockingStation>() || Actor->IsA<AFGBuildableTrainPlatformCargo>();
		}

		virtual void Apply(AActor* Actor) override
		{
			if (AFGBuildableDockingStation* Station = Cast<AFGBuildableDockingStation>(Actor))
			{
				Station->SetIsInLoadMode(bLoad);
			}
			else
			{
				CastChecked<AFGBuildableTrainPlatformCargo>(Actor)->SetIsInLoadMode(bLoad);
			}
			// The game's own windows change the mode in the player's game as well; a change made here reaches the clients only when the
			// building is woken up for the network (a Freight Platform kept its old mode in a client's game)
			Actor->ForceNetUpdate();
			++Result.Buildings;
			Result.AddCount(Actor->GetClass());
		}

	private:
		bool bLoad;
	};

	// One clock speed for all. First every building is looked at, then the plan says who gets shards, then the buildings that give shards
	// back go before those that need some. Each building is changed whole in one frame, and a shard is at any moment in a building, the
	// player's inventory or a crate, so a save, a death or a player who leaves in the middle loses none
	class FSetClockJob final : public FAreaActionsJob
	{
	public:
		FSetClockJob(float Percent, bool bInAsFarAsShardsGo)
			: Target(Percent / 100.0f), bAsFarAsShardsGo(bInAsFarAsShardsGo), Shard(LoadClass<UFGPowerShardDescriptor>(nullptr,
				TEXT("/Game/FactoryGame/Resource/Environment/Crystal/Desc_CrystalShard.Desc_CrystalShard_C"))) {}

		virtual const TCHAR* GetName() const override { return TEXT("SetClock"); }

		virtual bool Matches(const AActor* Actor) const override
		{
			const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Actor);
			// The game says these can change theirs, but their windows have no clock speed panel
			return Factory && !Factory->GetIsDismantled() && Factory->GetCanChangePotential() && !Factory->IsA<AFGBuildableDroneStation>() && !Factory->IsA<AFGBuildableFrackingExtractor>()
				&& !Factory->IsA<AFGBuildablePowerBooster>() && !Factory->IsA<AFGBuildableAutomatedWorkBench>();
		}

		// The first look: how many shards the building lacks for the speed, or has too many (negative)
		virtual void Apply(AActor* Actor) override
		{
			AFGBuildableFactory* Factory = CastChecked<AFGBuildableFactory>(Actor);
			FEntry Entry;
			Entry.Factory = Factory;
			Entry.Shards = ShardSlots(Factory).Num();
			Entry.Lacks = Lacking(Factory, GoalOf(Factory, Target));
			Entries.Add(Entry);
		}

		virtual bool Step(UWorld* World, double EndTime) override
		{
			if (!bPlanned)
			{
				if (!FAreaActionsJob::Step(World, EndTime))
				{
					return false;
				}
				bPlanned = true;
				if (!Plan())
				{
					Entries.Reset();
				}
			}
			while (Next < Entries.Num())
			{
				const FEntry& Entry = Entries[Next++];
				// A dismantled building stays for a moment after its shards were refunded
				if (AFGBuildableFactory* Factory = Entry.Factory.Get(); Factory && !Factory->GetIsDismantled())
				{
					Set(Factory, Entry.bCapped);
				}
				if (FPlatformTime::Seconds() > EndTime)
				{
					return Next >= Entries.Num();
				}
			}
			return true;
		}

		virtual void Finish(UWorld* World) override
		{
			if (Result.Code == EAreaActionsResultCode::Ok && Result.Buildings == 0 && Result.Skipped == 0 && Result.Already > 0 && Result.ShardsGiven == 0)
			{
				Result.Code = EAreaActionsResultCode::AlreadySet;
			}
			// Shards that came back are a result too, when no building changed its speed
			if (Result.Code != EAreaActionsResultCode::Ok || Result.Already + Result.Skipped == 0)
			{
				FAreaActionsJob::Finish(World);
			}
			Crates.Finish(Result);
		}

	private:
		struct FEntry
		{
			TWeakObjectPtr<AFGBuildableFactory> Factory;
			int32 Shards = 0;
			int32 Lacks = 0;
			bool bCapped = false;
		};

		// Half a step of the window's field (0.0001%)
		static constexpr float Tolerance = 5.0e-7f;

		// The building's slots with an overclocking shard in them (a somersloop is of the other kind)
		static TArray<int32> ShardSlots(const AFGBuildableFactory* Factory)
		{
			TArray<int32> Slots;
			const UFGInventoryComponent* Inventory = Factory->GetPotentialInventory();
			for (int32 Slot = 0; Inventory && Slot < Inventory->GetSizeLinear(); ++Slot)
			{
				if (BoostIn(Inventory, Slot) > 0.0f)
				{
					Slots.Add(Slot);
				}
			}
			return Slots;
		}

		static float BoostIn(const UFGInventoryComponent* Inventory, int32 Slot)
		{
			FInventoryStack Stack;
			const TSubclassOf<UFGPowerShardDescriptor> Kind = Inventory->GetStackFromIndex(Slot, Stack) && Stack.HasItems() ? TSubclassOf<UFGPowerShardDescriptor>(Stack.Item.GetItemClass().Get()) : nullptr;
			return Kind && UFGPowerShardDescriptor::GetPowerShardType(Kind) == EPowerShardType::PST_Overclock ? UFGPowerShardDescriptor::GetBoostValue(Kind) * Stack.NumItems : 0.0f;
		}

		// The speed the shards in the building allow
		static float Allowed(const AFGBuildableFactory* Factory)
		{
			float Sum = Factory->GetMaxPotential();
			for (const int32 Slot : ShardSlots(Factory))
			{
				Sum += BoostIn(Factory->GetPotentialInventory(), Slot);
			}
			return Sum;
		}

		TArray<int32> FreeSlots(const AFGBuildableFactory* Factory) const
		{
			TArray<int32> Slots;
			const UFGInventoryComponent* Inventory = Factory->GetPotentialInventory();
			for (int32 Slot = 0; Inventory && Slot < Inventory->GetSizeLinear(); ++Slot)
			{
				if (!Inventory->IsSomethingOnIndex(Slot) && Inventory->IsItemAllowed(Shard, Slot))
				{
					Slots.Add(Slot);
				}
			}
			return Slots;
		}

		// The asked speed as far as this building can go: its own least speed, and its slots full of shards
		float GoalOf(const AFGBuildableFactory* Factory, float Want) const
		{
			const float Most = FMath::Max(Factory->GetMaxPotential(), Want > Factory->GetMaxPotential() ? Allowed(Factory) + FreeSlots(Factory).Num() * UFGPowerShardDescriptor::GetBoostValue(Shard) : 0.0f);
			return FMath::Clamp(Want, FMath::Min(Factory->GetCurrentMinPotential(), Most), Most);
		}

		// Shards to put in for the speed, or (negative) to take out
		int32 Lacking(const AFGBuildableFactory* Factory, float Goal) const
		{
			const float Now = Allowed(Factory);
			if (Now < Goal - Tolerance)
			{
				return FMath::CeilToInt32((Goal - Tolerance - Now) / FMath::Max(0.01f, UFGPowerShardDescriptor::GetBoostValue(Shard)));
			}
			return -TooMany(Factory, Goal).Num();
		}

		// The slots whose shards the speed does not need, the last first
		static TArray<int32> TooMany(const AFGBuildableFactory* Factory, float Goal)
		{
			float Now = Allowed(Factory);
			TArray<int32> Out;
			const TArray<int32> Slots = ShardSlots(Factory);
			for (int32 Index = Slots.Num() - 1; Index >= 0; --Index)
			{
				const float Boost = BoostIn(Factory->GetPotentialInventory(), Slots[Index]);
				if (Now - Boost >= Goal - Tolerance)
				{
					Now -= Boost;
					Out.Add(Slots[Index]);
				}
			}
			return Out;
		}

		// The player who gives and gets shards: connected and alive (a dead one's inventory is on its way into the death crate)
		AFGCharacterPlayer* GetTrader() const
		{
			AFGCharacterPlayer* Player = GetPresentCharacter();
			return Player && Player->IsAliveAndWell() && Player->GetInventory() ? Player : nullptr;
		}

		// Who gets shards, and the order; false: too few, nothing may change
		bool Plan()
		{
			const AFGCharacterPlayer* Player = GetTrader();
			const int32 Have = Player ? Player->GetInventory()->GetNumItems(Shard) : 0;
			int32 Needs = 0, Pool = Have;
			for (const FEntry& Entry : Entries)
			{
				Needs += Entry.Lacks;
				Pool += FMath::Max(0, -Entry.Lacks);
			}
			if (Needs > Have)
			{
				if (!bAsFarAsShardsGo)
				{
					Result.Code = EAreaActionsResultCode::MissingShards;
					Result.ShardsTaken = Needs;
					Result.ShardsHave = Have;
					return false;
				}
				// The ones that lack least first; one that cannot be paid: the last gives its shards to the others and runs at 100% at most
				Entries.StableSort([](const FEntry& A, const FEntry& B) { return A.Lacks < B.Lacks; });
				int32 Last = Entries.Num();
				for (int32 Index = 0; Index < Last;)
				{
					if (Entries[Index].Lacks <= Pool)
					{
						Pool -= FMath::Max(0, Entries[Index++].Lacks);
					}
					else
					{
						FEntry& Gives = Entries[--Last];
						Gives.bCapped = true;
						Gives.Lacks = -Gives.Shards;
						Pool += Gives.Shards;
					}
				}
			}
			Entries.StableSort([](const FEntry& A, const FEntry& B) { return A.Lacks < B.Lacks; });
			return true;
		}

		void Set(AFGBuildableFactory* Factory, bool bCapped)
		{
			const float Goal = GoalOf(Factory, bCapped ? FMath::Min(Target, Factory->GetMaxPotential()) : Target);
			// Read again: a player may have changed the building since the plan
			if (const int32 Lacks = Lacking(Factory, Goal); Lacks > 0 && !PutShards(Factory, Lacks))
			{
				++Result.Skipped;
				return;
			}
			if (FMath::IsNearlyEqual(Factory->GetPendingPotential(), Goal, Tolerance))
			{
				// 100% is not what the player asked for when the shards ran out
				++(bCapped ? Result.Skipped : Result.Already);
			}
			else
			{
				Factory->SetPendingPotential(Goal);
				++Result.Buildings;
				Result.Capped += bCapped ? 1 : 0;
				Result.AddCount(Factory->GetClass());
			}
			// After the speed: shards taken out under a speed that needs them make the game lower it by itself
			TakeShards(Factory, Goal);
			Factory->ForceNetUpdate();
		}

		// All of them or none
		bool PutShards(AFGBuildableFactory* Factory, int32 Count)
		{
			AFGCharacterPlayer* Player = GetTrader();
			const TArray<int32> Free = FreeSlots(Factory);
			if (!Player || Free.Num() < Count)
			{
				return false;
			}
			// This job's own crates first: shards that found no room in the inventory a moment ago
			TArray<UFGInventoryComponent*> Sources;
			for (const TWeakObjectPtr<AFGCrate>& Crate : Crates.GetCrates())
			{
				if (Crate.IsValid() && Crate->GetInventory())
				{
					Sources.Add(Crate->GetInventory());
				}
			}
			Sources.Add(Player->GetInventory());
			int32 Here = 0;
			for (const UFGInventoryComponent* Source : Sources)
			{
				Here += Source->GetNumItems(Shard);
			}
			if (Here < Count)
			{
				return false;
			}
			for (int32 Index = 0; Index < Count; ++Index)
			{
				UFGInventoryComponent** Source = Sources.FindByPredicate([this](const UFGInventoryComponent* Each) { return Each->GetNumItems(Shard) > 0; });
				if (!Source || Factory->GetPotentialInventory()->AddStackToIndex(Free[Index], FInventoryStack(1, Shard), false) != 1)
				{
					return false;
				}
				(*Source)->Remove(Shard, 1);
				++Result.ShardsTaken;
			}
			return true;
		}

		// A shard with nowhere to go stays in the building
		void TakeShards(AFGBuildableFactory* Factory, float Goal)
		{
			AFGCharacterPlayer* Player = GetTrader();
			if (!Player)
			{
				return;
			}
			for (const int32 Slot : TooMany(Factory, Goal))
			{
				FInventoryStack Stack;
				Factory->GetPotentialInventory()->GetStackFromIndex(Slot, Stack);
				int32 Gone = Player->GetInventory()->AddStack(Stack, true);
				if (Gone < Stack.NumItems)
				{
					FInventoryStack Rest = Stack;
					Rest.NumItems -= Gone;
					Gone += Crates.Add(Factory->GetWorld(), Rest, Player, Factory->GetActorLocation(), true);
				}
				if (Gone > 0)
				{
					Factory->GetPotentialInventory()->RemoveFromIndex(Slot, Gone);
					Result.ShardsGiven += Gone;
				}
			}
		}

		// 1.0 = 100%
		float Target;
		bool bAsFarAsShardsGo;
		// shortcut: only the game's own shard is taken from the player; a mod's shards already in a building count with their own value
		TSubclassOf<UFGPowerShardDescriptor> Shard;
		TArray<FEntry> Entries;
		bool bPlanned = false;
		int32 Next = 0;
		FReturnCrates Crates{ TEXT("SetClock") };
	};

	// The build cost's sources in the order the player's items go first
	class FCostSources
	{
	public:
		FCostSources(UWorld* World, AFGCharacterPlayer* Player, double Distance)
		{
			if (Player && Player->GetInventory())
			{
				Inventories.Add(Player->GetInventory());
			}
			if (Player && Distance > 0.0)
			{
				const FVector At = Player->GetActorLocation();
				TArray<AFGBuildableStorage*> Storages;
				if (const AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(World))
				{
					Buildables->GetTypedBuildable<AFGBuildableStorage>(Storages);
				}
				Storages.RemoveAll([&At, Distance](AFGBuildableStorage* Storage)
				{
					return !IsValid(Storage) || !Storage->GetStorageInventory() || FVector::Dist(Storage->GetActorLocation(), At) > Distance;
				});
				// The nearest first, so a container farther away keeps its items when a nearer one has enough
				Storages.Sort([&At](const AFGBuildableStorage& A, const AFGBuildableStorage& B) { return FVector::DistSquared(A.GetActorLocation(), At) < FVector::DistSquared(B.GetActorLocation(), At); });
				for (AFGBuildableStorage* Storage : Storages)
				{
					Inventories.Add(Storage->GetStorageInventory());
				}
			}
			Depot = AFGCentralStorageSubsystem::Get(World);
		}

		// Undo: the crates the refund went into, then the player's inventory
		FCostSources(const TArray<TWeakObjectPtr<AFGCrate>>& Crates, AFGCharacterPlayer* Player)
		{
			for (const TWeakObjectPtr<AFGCrate>& Crate : Crates)
			{
				if (Crate.IsValid() && Crate->GetInventory())
				{
					Inventories.Add(Crate->GetInventory());
				}
			}
			if (Player && Player->GetInventory())
			{
				Inventories.Add(Player->GetInventory());
				Own = Player->GetInventory();
			}
		}

		// Stops counting at Enough: a copy's cost is asked for every copy, and the player's own inventory usually covers it
		int32 Count(TSubclassOf<UFGItemDescriptor> Item, int64 Enough = MAX_int64) const
		{
			int64 Total = 0;
			for (const TWeakObjectPtr<UFGInventoryComponent>& Inventory : Inventories)
			{
				if (Total >= Enough)
				{
					break;
				}
				Total += Inventory.IsValid() ? Inventory->GetNumItems(Item) : 0;
			}
			if (Total < Enough && Depot.IsValid())
			{
				Total += Depot->GetNumItemsFromCentralStorage(Item);
			}
			return static_cast<int32>(FMath::Min<int64>(Total, MAX_int32));
		}

		bool Has(const AreaActionsBuildings::FItemCounts& Cost) const
		{
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Cost)
			{
				if (Count(Entry.Key, Entry.Value) < Entry.Value)
				{
					return false;
				}
			}
			return true;
		}

		// Returns what was taken
		int32 Take(TSubclassOf<UFGItemDescriptor> Item, int32 Amount)
		{
			const int32 Want = Amount;
			for (const TWeakObjectPtr<UFGInventoryComponent>& Inventory : Inventories)
			{
				if (Amount == 0)
				{
					break;
				}
				const int32 Here = Inventory.IsValid() ? FMath::Min(Amount, Inventory->GetNumItems(Item)) : 0;
				if (Here > 0)
				{
					Inventory->Remove(Item, Here);
					Amount -= Here;
				}
			}
			if (Amount > 0 && Depot.IsValid())
			{
				Amount -= Depot->TryRemoveItemsFromCentralStorage(Item, Amount);
			}
			if (Amount > 0)
			{
				UE_LOG(LogAreaActionsCpp, Error, TEXT("The cost: %d %s counted but not found when taken"), Amount, *GetNameSafe(Item));
			}
			return Want - Amount;
		}

		// A slot whose very item is to go back into a building
		struct FPick
		{
			TWeakObjectPtr<UFGInventoryComponent> Inventory;
			int32 Slot = 0;
			int32 Num = 0;
			TSubclassOf<UFGItemDescriptor> Item;
		};

		// The first slot not picked yet with as many of Want's item, in the crates or in the player's own inventory (bOwn): with the same state
		// (bSame), or whatever its state is. Its item goes into Out, the slot into Picks
		bool Pick(const FInventoryStack& Want, bool bOwn, bool bSame, TArray<FPick>& Picks, FInventoryItem& Out) const
		{
			const TSubclassOf<UFGItemDescriptor> Item = Want.Item.GetItemClass();
			for (const TWeakObjectPtr<UFGInventoryComponent>& Inventory : Inventories)
			{
				if (!Inventory.IsValid() || (Inventory == Own) != bOwn || Inventory->GetNumItems(Item) < Want.NumItems)
				{
					continue;
				}
				for (int32 Slot = 0; Slot < Inventory->GetSizeLinear(); ++Slot)
				{
					FInventoryStack Stack;
					if (!Inventory->GetStackFromIndex(Slot, Stack) || Stack.Item.GetItemClass() != Item || Stack.NumItems < Want.NumItems
						|| (bSame && !SameState(Stack.Item, Want.Item))
						|| Picks.ContainsByPredicate([&Inventory, Slot](const FPick& Each) { return Each.Slot == Slot && Each.Inventory == Inventory; }))
					{
						continue;
					}
					Picks.Add({ Inventory, Slot, Want.NumItems, Item });
					Out = Stack.Item;
					return true;
				}
			}
			return false;
		}

	private:
		static bool SameState(const FInventoryItem& A, const FInventoryItem& B)
		{
			return A.HasState() == B.HasState() && (!A.HasState() || A.GetItemState().Identical(B.GetItemState()));
		}

		// Weak: the sources live as long as the job, over many frames, and a player who leaves takes the character's inventory along
		TArray<TWeakObjectPtr<UFGInventoryComponent>> Inventories;
		// Undo: the player's, among Inventories
		TWeakObjectPtr<UFGInventoryComponent> Own;
		TWeakObjectPtr<AFGCentralStorageSubsystem> Depot;
	};

	class FPlaceCopiesJob final : public FAreaActionsJob
	{
	public:
		FPlaceCopiesJob(const FAreaActionsPlacement& InPlacement, bool bInUseCost, double InDistance)
			: Placement(InPlacement), bUseCost(bInUseCost), ContainerDistance(InDistance) {}

		virtual const TCHAR* GetName() const override { return Placement.bFill ? TEXT("Fill") : TEXT("Copy"); }
		virtual int32 GetItems() const override { return Copies.Num(); }

		virtual bool Step(UWorld* World, double EndTime) override
		{
			if (!bCollected)
			{
				if (!Collector.Step(World, Area, Buildings, EndTime))
				{
					return false;
				}
				bCollected = true;
			}
			if (!bLinked)
			{
				if (!Linker.Step(Area, Buildings, EndTime))
				{
					return false;
				}
				bLinked = true;
				Result.SkippedConnections = Linker.SkippedConnections;
				Result.SkippedLimited = Linker.SkippedLimited;
				if (!CheckCount())
				{
					return true;
				}
			}
			if (!bPlanned)
			{
				// The frame reads every building's box: a part per slice as the collection
				if (!FrameBuilder.Step(Buildings, EndTime))
				{
					return false;
				}
				bPlanned = true;
				if (!Prepare(World))
				{
					return true;
				}
			}
			while (Next < Copies.Num())
			{
				const AreaActionsBuildings::FPlanned& Copy = Copies[Next++];
				const AreaActionsBuildings::FSnapshot& Source = Buildings[Copy.Source];
				// A copy is paid in the frame it is built, so a save made while the job runs holds as many copies as cost was
				// taken. The whole cost was there at the start; what a player used meanwhile leaves its copy unbuilt
				const AreaActionsBuildings::FItemCounts* Cost = Sources ? &SourceCosts[Copy.Source] : nullptr;
				// The test mode can have every Nth copy refused, as the game refuses a copy it cannot place; a refused copy costs nothing
				const bool bRefused = RefuseCopiesForTest > 0 && Next % RefuseCopiesForTest == 0;
				if (Cost && !Sources->Has(*Cost))
				{
					++Unpaid;
				}
				else if (!bRefused && AreaActionsBuildings::Spawn(World, Source, Copy.Transform, &Copy, &Built))
				{
					if (!AreaActionsBuildings::IsPart(Source.Actor.Get()))
					{
						++Result.Buildings;
						Result.AddCount(Source.Class);
					}
					if (Cost)
					{
						for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : *Cost)
						{
							Result.Items += Sources->Take(Entry.Key, Entry.Value);
						}
					}
				}
				else
				{
					++Failed;
				}
				if (FPlatformTime::Seconds() > EndTime)
				{
					return Next >= Copies.Num();
				}
			}
			return true;
		}

		virtual void Finish(UWorld* World) override
		{
			// Nothing in the area to copy; copies that all stand already have a code of their own (Prepare)
			if (Result.Code == EAreaActionsResultCode::Ok && Result.Buildings == 0 && bNoSource)
			{
				Result.Code = EAreaActionsResultCode::NothingInArea;
			}
			if (Failed > 0)
			{
				UE_LOG(LogAreaActionsCpp, Warning, TEXT("%s: the game refused %d copies, they cost nothing"), GetName(), Failed);
			}
			// shortcut: the result says only how many were built, not that items went missing during the job; add a message when players ask
			if (Unpaid > 0)
			{
				UE_LOG(LogAreaActionsCpp, Warning, TEXT("%s: %d copies not built, their cost was used up while the job ran"), GetName(), Unpaid);
			}
		}

	private:
		// The copies asked for, before anything is planned; false when there is nothing to copy or too much
		bool CheckCount()
		{
			const int32 SourceCount = Algo::CountIf(Buildings, [](const AreaActionsBuildings::FSnapshot& Building) { return !Building.bIgnored; });
			if (SourceCount == 0)
			{
				bNoSource = true;
				return false;
			}
			// The count before the plan, in doubles: a request can ask for more than an int holds
			double Asked = SourceCount;
			if (Placement.bFill)
			{
				Asked *= FMath::Max(1.0, static_cast<double>(FMath::Abs(Placement.Amount.X)) * FMath::Abs(Placement.Amount.Y) * FMath::Abs(Placement.Amount.Z)) - 1.0;
				if (Placement.Amount.X == 0 || Placement.Amount.Y == 0 || Placement.Amount.Z == 0)
				{
					Asked = 0.0;
				}
			}
			const int32 Limit = AreaActionsJobs::GetMaxSpawn();
			if (Asked > Limit)
			{
				Result.Code = EAreaActionsResultCode::TooMany;
				Result.Buildings = static_cast<int32>(FMath::Min<double>(Asked, MAX_int32));
				Result.Items = Limit;
				return false;
			}
			return true;
		}

		// Plans the copies, drops those onto an equal building, checks and takes the cost; false when nothing is to be built
		bool Prepare(UWorld* World)
		{
			TArray<AreaActionsBuildings::FPlanned> Planned;
			AreaActionsBuildings::Plan(Buildings, FrameBuilder.Frame, Placement, AreaActionsJobs::GetMaxSpawn(), Planned);
			// The request's numbers are each in range, but a Fill's gap times its count is not: every copy must stand where the corners
			// of an area may be, with the same margin the request check gives a Copy's move
			constexpr double MaxPlacement = 2.0e6;
			for (const AreaActionsBuildings::FPlanned& Copy : Planned)
			{
				const FVector At = Copy.Transform.GetLocation();
				if (!(At.GetAbsMax() <= MaxPlacement))
				{
					const AFGCharacterPlayer* Player = Character.Get();
					UE_LOG(LogAreaActionsCpp, Warning, TEXT("reject %s %s: placement out of range, a copy at %s"),
						Player && Player->GetPlayerState() ? *Player->GetPlayerState()->GetPlayerName() : TEXT("<no player>"), GetName(), *At.ToString());
					++UAreaActionsRCO::RejectCount;
					Result.Code = EAreaActionsResultCode::Rejected;
					return false;
				}
			}
			// shortcut: DropDuplicates walks every standing building of the copied classes in this one frame (it keeps only those in the
			// copies' box); fine to some 140k buildings (BigSave), split it when bigger saves show long frames
			AreaActionsBuildings::DropDuplicates(World, Buildings, Planned, Copies, &Built);
			if (Copies.IsEmpty() && !Planned.IsEmpty())
			{
				Result.Code = EAreaActionsResultCode::AlreadySet;
				return false;
			}
			// What joins buildings comes after the buildings it joins
			Algo::StableSortBy(Copies, [this](const AreaActionsBuildings::FPlanned& Copy) { return AreaActionsBuildings::GetPhase(Buildings[Copy.Source]); });
			const AFGCharacterPlayer* Player = Character.Get();
			const UFGInventoryComponent* Inventory = Player ? Player->GetInventory() : nullptr;
			if (Copies.IsEmpty() || !bUseCost || (Inventory && Inventory->GetNoBuildCost()))
			{
				return !Copies.IsEmpty();
			}
			// Each source building's cost once; the copies are paid one by one as they are built
			SourceCosts.SetNum(Buildings.Num());
			TBitArray<> Priced(false, Buildings.Num());
			AreaActionsBuildings::FItemCounts Cost;
			for (const AreaActionsBuildings::FPlanned& Copy : Copies)
			{
				if (!Priced[Copy.Source])
				{
					Priced[Copy.Source] = true;
					AreaActionsBuildings::AddCost(World, Buildings[Copy.Source], SourceCosts[Copy.Source]);
				}
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : SourceCosts[Copy.Source])
				{
					Cost.FindOrAdd(Entry.Key) += Entry.Value;
				}
			}
			Sources = MakeUnique<FCostSources>(World, GetPresentCharacter(), ContainerDistance);
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Cost)
			{
				if (const int32 Have = Sources->Count(Entry.Key); Have < Entry.Value && Result.Missing.Num() < FAreaActionsResult::MaxCounts)
				{
					Result.Missing.Add({ Entry.Key.Get(), Entry.Value - Have });
				}
			}
			if (!Result.Missing.IsEmpty())
			{
				Result.Code = EAreaActionsResultCode::MissingItems;
				Copies.Reset();
				return false;
			}
			return true;
		}

		FAreaActionsPlacement Placement;
		bool bUseCost;
		double ContainerDistance;
		AreaActionsBuildings::FCollector Collector;
		TArray<AreaActionsBuildings::FSnapshot> Buildings;
		AreaActionsBuildings::FLinker Linker;
		bool bLinked = false;
		AreaActionsBuildings::FBuilt Built;
		AreaActionsBuildings::FFrameBuilder FrameBuilder;
		bool bPlanned = false;
		TArray<AreaActionsBuildings::FPlanned> Copies;
		// With a cost: where it comes from and each source building's cost (by index in Buildings)
		TUniquePtr<FCostSources> Sources;
		TArray<AreaActionsBuildings::FItemCounts> SourceCosts;
		int32 Next = 0;
		int32 Failed = 0;
		int32 Unpaid = 0;
		bool bNoSource = false;
	};

	// MassDismantle by the game's own rules: every building, lightweight and crate in the area; CanDismantle decides for
	// actors (a lightweight has no actor to ask), an
	// actor's refund is its GetDismantleRefund (build cost and contents, the contents only with No Build Cost), a lightweight's comes from
	// its class. With a refund it goes into the return crates as each building goes; fluids are lost. CostOnly: the build cost and
	// the upgrades in the buildings' potential inventories (power shards, somersloops), without the rest of what they and crates hold.
	class FDismantleJob final : public FAreaActionsJob
	{
	public:
		explicit FDismantleJob(EAreaActionsDismantleRefund InRefund)
			: bToCrate(InRefund != EAreaActionsDismantleRefund::None), bCostOnly(InRefund == EAreaActionsDismantleRefund::CostOnly) {}

		virtual const TCHAR* GetName() const override { return TEXT("MassDismantle"); }
		virtual int32 GetItems() const override { return FoundCrates.Num() + Buildings.Num(); }

		virtual bool Step(UWorld* World, double EndTime) override
		{
			if (!bCollected)
			{
				if (!bStarted)
				{
					bStarted = true;
					// Crates are not buildables; the crates this job makes come later and are not among them
					for (TActorIterator<AFGCrate> It(World); It; ++It)
					{
						if (IsValid(*It) && Area.Contains(It->GetActorLocation()))
						{
							FoundCrates.Add(*It);
						}
					}
					const AFGCharacterPlayer* Player = Character.Get();
					const UFGInventoryComponent* Inventory = Player ? Player->GetInventory() : nullptr;
					bNoCost = Inventory && Inventory->GetNoBuildCost();
				}
				if (!Collector.Step(World, Area, Buildings, EndTime))
				{
					return false;
				}
				bCollected = true;
				Record->ReadTimetables(World);
				Record->ReadRoutes(World);
			}
			// How everything is joined, before the first of it goes
			while (ReadNext < Buildings.Num())
			{
				if (AFGBuildable* Actor = Buildings[ReadNext++].Actor.Get())
				{
					Record->ReadLinks(Actor);
				}
				if (FPlatformTime::Seconds() > EndTime)
				{
					return false;
				}
			}
			SliceActors = 0;
			const int32 Total = FoundCrates.Num() + Buildings.Num();
			while (Next < Total)
			{
				const int32 Index = Next++;
				if (Index < FoundCrates.Num())
				{
					TakeCrate(World, FoundCrates[Index].Get());
				}
				else if (const AreaActionsBuildings::FSnapshot& Building = Buildings[Index - FoundCrates.Num()]; Building.LightweightIndex != INDEX_NONE)
				{
					DismantleLightweight(World, Building);
				}
				else
				{
					DismantleActor(World, Building.Actor.Get());
				}
				if (SliceEnds(EndTime))
				{
					return false;
				}
			}
			return Sweep(World, EndTime);
		}

		virtual void Finish(UWorld* World) override
		{
			FAreaActionsJob::Finish(World);
			// What the game still refuses after the last sweep stays; each counted once
			TMap<TSubclassOf<UObject>, int32> Left;
			for (const TWeakObjectPtr<AFGBuildable>& Weak : Refused)
			{
				if (Weak.IsValid() && !Weak->GetIsDismantled())
				{
					++Result.Skipped;
					Left.FindOrAdd(Weak->GetClass())++;
				}
			}
			Crates.Finish(Result);
			if (AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(World); Server && Result.Buildings > 0)
			{
				const int32 Before = Record->Buildings.Num();
				Record->Finish();
				// The switches the game took down with their tracks
				for (int32 Each = Before; Each < Record->Buildings.Num(); ++Each)
				{
					if (Record->Buildings[Each].Class->IsChildOf<AFGBuildableRailroadSwitchControl>())
					{
						Result.AddCount(Record->Buildings[Each].Class);
						++Result.Buildings;
					}
				}
				Record->Crates = Crates.GetCrates();
				Server->KeepUndo(Rco.Get(), Record);
			}
			// For a check by hand: what was dismantled per class and the refund split into build cost and contents
			const auto Text = [](const auto& Counts)
			{
				TArray<FString> Parts;
				for (const auto& Entry : Counts)
				{
					if (Entry.Value != 0)
					{
						Parts.Add(FString::Printf(TEXT("%s %d"), *GetNameSafe(Entry.Key.Get()), Entry.Value));
					}
				}
				Parts.Sort();
				return FString::Join(Parts, TEXT(", "));
			};
			UE_LOG(LogAreaActionsCpp, Display, TEXT("MassDismantle buildings: %s"), *Text(Classes));
			UE_LOG(LogAreaActionsCpp, Display, TEXT("MassDismantle refund cost: %s"), *Text(RefundCost));
			UE_LOG(LogAreaActionsCpp, Display, TEXT("MassDismantle refund contents: %s"), *Text(RefundContents));
			UE_LOG(LogAreaActionsCpp, Display, TEXT("MassDismantle sweeps %d, left because the game refuses: %s"), Sweeps, *Text(Left));
		}

	private:
		// After the first pass the area is collected again and what is still there is dismantled, until a sweep finds nothing more the
		// game lets go (at most MaxSweeps). The game refuses some buildings while another one hangs on them (a pole under a belt, a
		// part of a bigger building) and a dismantled actor stays about 0.4 s, so each sweep waits SweepWait first
		bool Sweep(UWorld* World, double EndTime)
		{
			static constexpr int32 MaxSweeps = 5;
			static constexpr double SweepWait = 0.6;
			while (true)
			{
				if (!bSweeping)
				{
					if (Sweeps >= MaxSweeps)
					{
						return true;
					}
					if (SweepFrom == 0.0)
					{
						SweepFrom = FPlatformTime::Seconds() + SweepWait;
					}
					if (FPlatformTime::Seconds() < SweepFrom)
					{
						return false;
					}
					bSweeping = true;
					bSwept = false;
					SweepCollector = AreaActionsBuildings::FCollector();
					SweepBuildings.Reset();
					SweepNext = 0;
					SweepBefore = Result.Buildings;
					++Sweeps;
				}
				if (!bSwept)
				{
					if (!SweepCollector.Step(World, Area, SweepBuildings, EndTime))
					{
						return false;
					}
					bSwept = true;
				}
				while (SweepNext < SweepBuildings.Num())
				{
					const AreaActionsBuildings::FSnapshot& Building = SweepBuildings[SweepNext++];
					if (Building.LightweightIndex != INDEX_NONE)
					{
						DismantleLightweight(World, Building);
					}
					else
					{
						DismantleActor(World, Building.Actor.Get());
					}
					if (SliceEnds(EndTime))
					{
						return false;
					}
				}
				bSweeping = false;
				SweepFrom = 0.0;
				if (Result.Buildings == SweepBefore)
				{
					return true;
				}
			}
		}

		// Solid stacks into a log tally
		static void Tally(AreaActionsBuildings::FItemCounts& Out, const TArray<FInventoryStack>& Stacks, int32 Sign = 1)
		{
			for (const FInventoryStack& Stack : Stacks)
			{
				if (Stack.HasItems() && UFGItemDescriptor::GetForm(Stack.Item.GetItemClass()) == EResourceForm::RF_SOLID)
				{
					Out.FindOrAdd(Stack.Item.GetItemClass()) += Sign * Stack.NumItems;
				}
			}
		}

		// Returns what reached the crates
		AreaActionsBuildings::FItemCounts Refund(UWorld* World, const TArray<FInventoryStack>& Stacks, const FVector& From)
		{
			AreaActionsBuildings::FItemCounts Placed;
			for (const FInventoryStack& Stack : Stacks)
			{
				if (!Stack.HasItems())
				{
					continue;
				}
				if (UFGItemDescriptor::GetForm(Stack.Item.GetItemClass()) != EResourceForm::RF_SOLID)
				{
					Result.Fluid += Stack.NumItems;
					continue;
				}
				// Only what reached a crate was refunded; the rest is in the result's Lost
				const int32 Added = Crates.Add(World, Stack, GetPresentCharacter(), From);
				Result.Items += Added;
				Placed.FindOrAdd(Stack.Item.GetItemClass()) += Added;
			}
			return Placed;
		}

		void TakeCrate(UWorld* World, AFGCrate* Crate)
		{
			if (!IsValid(Crate))
			{
				return;
			}
			Record->AddLooseCrate(Crate);
			if (bToCrate && !bCostOnly && Crate->GetInventory())
			{
				TArray<FInventoryStack> Stacks;
				Crate->GetInventory()->GetInventoryStacks(Stacks);
				Tally(RefundContents, Stacks);
				Record->LooseCrates.Last().Contents = Refund(World, Stacks, Crate->GetActorLocation());
			}
			Classes.FindOrAdd(Crate->GetClass())++;
			Result.AddCount(Crate->GetClass());
			++Result.Buildings;
			Crate->Destroy();
		}

		// The actor and what the game dismantles along with it: GetChildDismantleActors and the wires on its power connections, which the
		// game destroys with it, so they are refunded first
		void DismantleActor(UWorld* World, AFGBuildable* Actor)
		{
			if (!IsValid(Actor) || Actor->GetIsDismantled() || Done.Contains(Actor))
			{
				return;
			}
			if (!IFGDismantleInterface::Execute_CanDismantle(Actor))
			{
				// Asked again by the next sweep; Finish counts what is still refused
				Refused.Add(Actor);
				return;
			}
			// A child may have children of its own: a truck station's node has the paths that lead to it
			TArray<AActor*> Children;
			IFGDismantleInterface::Execute_GetChildDismantleActors(Actor, Children);
			TArray<AFGBuildableWire*> First;
			TInlineComponentArray<UFGCircuitConnectionComponent*> Connections(Actor);
			for (const UFGCircuitConnectionComponent* Connection : Connections)
			{
				TArray<AFGBuildableWire*> Wires;
				Connection->GetWires(Wires);
				First.Append(Wires);
			}
			for (AFGBuildableWire* Each : First)
			{
				if (IsValid(Each) && !Each->GetIsDismantled() && !Done.Contains(Each) && IFGDismantleInterface::Execute_CanDismantle(Each))
				{
					DismantleOne(World, Each);
				}
			}
			const int32 Recorded = DismantleOne(World, Actor);
			for (AActor* Child : Children)
			{
				if (AFGBuildable* Buildable = Cast<AFGBuildable>(Child))
				{
					DismantleActor(World, Buildable);
				}
				else if (IsValid(Child) && Child->Implements<UFGDismantleInterface>() && !Done.Contains(Child))
				{
					if (IFGDismantleInterface::Execute_CanDismantle(Child))
					{
						DismantleOne(World, Child, Recorded);
					}
					else
					{
						++Result.Skipped;
					}
				}
			}
		}

		// The time budget, or enough building actors for one frame (CVarDismantleActorsPerFrame)
		bool SliceEnds(double EndTime) const
		{
			const int32 Most = CVarDismantleActorsPerFrame.GetValueOnGameThread();
			return FPlatformTime::Seconds() > EndTime || (Most > 0 && SliceActors >= Most);
		}

		// Returns the building's index in the record. Parent is that of the building it goes with: a drone is kept as a part of its port
		int32 DismantleOne(UWorld* World, AActor* Actor, int32 Parent = INDEX_NONE)
		{
			++SliceActors;
			Done.Add(Actor);
			AFGBuildable* Building = Cast<AFGBuildable>(Actor);
			const int32 Recorded = Building ? Record->Add(Building) : Actor->IsA<AFGDroneVehicle>() ? Parent : INDEX_NONE;
			if (Recorded != INDEX_NONE && !Building)
			{
				Record->States[Recorded].bDroneGone = true;
			}
			if (bToCrate)
			{
				TArray<FInventoryStack> Stacks, Contents;
				IFGDismantleInterface::Execute_GetDismantleRefund(Actor, Stacks, bNoCost);
				IFGDismantleInterface::Execute_GetDismantleRefund(Actor, Contents, true);
				Tally(RefundCost, Stacks);
				Tally(RefundCost, Contents, -1);
				AreaActionsBuildings::FItemCounts Held;
				if (bCostOnly)
				{
					// The refund less the contents, and the upgrades back, as stacks of their own (they carry no state)
					AreaActionsBuildings::FItemCounts Cost;
					Tally(Cost, Stacks);
					Tally(Cost, Contents, -1);
					TArray<FInventoryStack> Upgrades;
					if (const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Actor); Factory && Factory->GetPotentialInventory())
					{
						Factory->GetPotentialInventory()->GetInventoryStacks(Upgrades);
					}
					Tally(RefundContents, Upgrades);
					Tally(Held, Upgrades);
					Stacks.Reset();
					for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Item : Cost)
					{
						if (Item.Value > 0)
						{
							Stacks.Emplace(Item.Value, Item.Key);
						}
					}
					Stacks.Append(Upgrades);
				}
				else
				{
					Tally(RefundContents, Contents);
					Tally(Held, Contents);
				}
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Placed : Refund(World, Stacks, Actor->GetActorLocation()))
				{
					if (Recorded != INDEX_NONE)
					{
						const int32 Contained = FMath::Min(Placed.Value, Held.FindRef(Placed.Key));
						Record->States[Recorded].Contents.FindOrAdd(Placed.Key) += Contained;
						Record->States[Recorded].Cost.FindOrAdd(Placed.Key) += Placed.Value - Contained;
					}
				}
			}
			Classes.FindOrAdd(Actor->GetClass())++;
			// A part of another building (a pipe's flow indicator, a platform's track, a path's node, a port's drone) is not counted, here and in Undo
			if (Building && Recorded != INDEX_NONE && !AreaActionsBuildings::IsPart(Building))
			{
				Result.AddCount(Actor->GetClass());
				++Result.Buildings;
			}
			IFGDismantleInterface::Execute_Dismantle(Actor);
			return Recorded;
		}

		void DismantleLightweight(UWorld* World, const AreaActionsBuildings::FSnapshot& Building)
		{
			AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World);
			const FRuntimeBuildableInstanceData* Data = Lightweights ? Lightweights->GetRuntimeDataForBuildableClassAndIndex(Building.Class, Building.LightweightIndex) : nullptr;
			// The slot may have been freed and filled with another building since the collection
			if (!Data || !Data->IsValid() || !Data->Transform.Equals(Building.Transform, 0.01))
			{
				return;
			}
			const int32 Recorded = Record->AddLightweight(Building);
			if (bToCrate && !bNoCost)
			{
				TArray<FInventoryStack> Stacks;
				Building.Class->GetDefaultObject<AFGBuildable>()->GetLightweightBuildableDismantleRefundReturns(World, AreaActionsBuildings::GetRecipe(World, Building), Data->TypeSpecificData, Stacks);
				Tally(RefundCost, Stacks);
				Record->States[Recorded].Cost = Refund(World, Stacks, Building.Transform.GetLocation());
			}
			Classes.FindOrAdd(Building.Class)++;
			Result.AddCount(Building.Class);
			++Result.Buildings;
			Lightweights->RemoveByInstanceIndex(Building.Class, Building.LightweightIndex);
		}

		bool bToCrate;
		bool bCostOnly;
		bool bNoCost = false;
		bool bStarted = false;
		AreaActionsBuildings::FCollector Collector;
		TArray<AreaActionsBuildings::FSnapshot> Buildings;
		TArray<TWeakObjectPtr<AFGCrate>> FoundCrates;
		TSet<TWeakObjectPtr<AActor>> Done;
		int32 Next = 0;
		TSet<TWeakObjectPtr<AFGBuildable>> Refused;
		// The sweeps after the first pass
		AreaActionsBuildings::FCollector SweepCollector;
		TArray<AreaActionsBuildings::FSnapshot> SweepBuildings;
		int32 SweepNext = 0;
		int32 SweepBefore = 0;
		int32 Sweeps = 0;
		// Building actors dismantled in the slice that is running
		int32 SliceActors = 0;
		double SweepFrom = 0.0;
		bool bSweeping = false;
		bool bSwept = false;
		// The log of the refund (Finish)
		TMap<TSubclassOf<UObject>, int32> Classes;
		AreaActionsBuildings::FItemCounts RefundCost;
		AreaActionsBuildings::FItemCounts RefundContents;
		FReturnCrates Crates{ TEXT("MassDismantle") };
		// For Undo
		TSharedRef<AreaActionsUndo::FRecord> Record = MakeShared<AreaActionsUndo::FRecord>();
		int32 ReadNext = 0;
	};

	// Puts back what the player's last MassDismantle took down: each building at its place with its settings, contents and links. A
	// building costs what its refund put into the crates (its contents as far as they go back into it), taken from those crates, then from
	// the player's inventory, in the frame it is built. All of it must be there at the start, else nothing is built and the record stays
	class FUndoDismantleJob final : public FAreaActionsJob
	{
	public:
		explicit FUndoDismantleJob(const TSharedRef<AreaActionsUndo::FRecord>& InRecord) : Record(InRecord) {}

		virtual const TCHAR* GetName() const override { return TEXT("UndoDismantle"); }
		virtual int32 GetItems() const override { return Order.Num(); }

		virtual bool Step(UWorld* World, double EndTime) override
		{
			if (!bPlanned)
			{
				bPlanned = true;
				Plan(World);
			}
			if (!bPrepared)
			{
				if (!Duplicates.Step(World, Record->Buildings, Planned, Order, &Built, EndTime))
				{
					return false;
				}
				bPrepared = true;
				if (!Prepare(World))
				{
					return true;
				}
			}
			while (Next < Order.Num())
			{
				Build(World, Order[Next++]);
				if (FPlatformTime::Seconds() > EndTime)
				{
					return false;
				}
			}
			while (NextCrate < Record->LooseCrates.Num())
			{
				PutCrate(World, Record->LooseCrates[NextCrate++]);
				if (FPlatformTime::Seconds() > EndTime)
				{
					return false;
				}
			}
			while (NextConnect < Order.Num())
			{
				const int32 Which = Order[NextConnect++].Source;
				if (AFGBuildable* Actor = Built.Find(0, Which))
				{
					Record->Connect(Actor, Which, Built);
				}
				if (FPlatformTime::Seconds() > EndTime)
				{
					return false;
				}
			}
			// The game makes the pipes' networks in its own tick
			static constexpr double NetworkWait = 0.5;
			if (ReadyAt == 0.0)
			{
				ReadyAt = World->GetTimeSeconds() + NetworkWait;
			}
			if (World->GetTimeSeconds() < ReadyAt)
			{
				return false;
			}
			Record->FillPipes(World, Built);
			Record->RestoreTimetables(Built);
			Record->RestoreRoutes(World, Built);
			return true;
		}

		virtual void Finish(UWorld* World) override
		{
			if (Result.Code != EAreaActionsResultCode::Ok)
			{
				return;
			}
			Result.Skipped = Record->Buildings.Num() - Restored + CratesLeft;
			if (Result.Skipped > 0)
			{
				UE_LOG(LogAreaActionsCpp, Warning, TEXT("Undo: %d buildings not back: %d stand already or have no room, %d refused by the game, %d without their items, %d crates"), Result.Skipped,
					Record->Buildings.Num() - Order.Num(), Failed, Unpaid, CratesLeft);
			}
			if (Result.Buildings == 0)
			{
				// Nothing came back: the player may make room and ask again
				return;
			}
			for (const TWeakObjectPtr<AFGCrate>& Crate : Record->Crates)
			{
				if (Crate.IsValid() && Crate->GetInventory() && Crate->GetInventory()->IsEmpty())
				{
					Crate->Destroy();
				}
			}
			if (AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(World))
			{
				Server->DropUndo(Record);
			}
		}

	private:
		// What is to come back
		void Plan(UWorld* World)
		{
			const TArray<AreaActionsBuildings::FSnapshot>& Buildings = Record->Buildings;
			TBitArray<> Left(false, Buildings.Num());
			for (int32 Which = 0; Which < Buildings.Num(); ++Which)
			{
				// One HUB and one Space Elevator: the player may have built a new one since. Its parts stay away with it
				const UClass* Class = Buildings[Which].Class;
				if (AreaActionsBuildings::IsSingleInstance(Class) && StandsAlready(World, Class))
				{
					Left[Which] = true;
					Record->ForEachNamed(Which, [&Left](int32 Part) { Left[Part] = true; });
				}
				else if (const IFGExtractableResourceInterface* Node = Cast<IFGExtractableResourceInterface>(Record->FindResource(Which)); Node && Node->IsOccupied())
				{
					Left[Which] = true;
				}
			}
			for (int32 Which = 0; Which < Buildings.Num(); ++Which)
			{
				if (!Left[Which])
				{
					Planned.Add({ Which, Buildings[Which].Transform });
				}
			}
			Built.bJoinStanding = true;
			Built.Configure = [this](AFGBuildable* Actor, int32 Which) { Record->ConfigureBefore(Actor, Which, Built); };
			Built.Designer = [this](int32 Which) { return Record->FindDesigner(Which, Built); };
			Duplicates.bStandingOnly = true;
		}

		// The places still free, in building order, and the cost; false when nothing is to be built
		bool Prepare(UWorld* World)
		{
			TArray<int32> Phases;
			Phases.SetNumZeroed(Record->Buildings.Num());
			for (const AreaActionsBuildings::FPlanned& Each : Order)
			{
				Phases[Each.Source] = AreaActionsBuildings::GetPhase(Record->Buildings[Each.Source]) * 3 + (Record->IsInDesigner(Each.Source) ? 2 : Record->NeedsOthers(Each.Source) ? 1 : 0);
			}
			Algo::StableSortBy(Order, [&Phases](const AreaActionsBuildings::FPlanned& Each) { return Phases[Each.Source]; });
			AFGCharacterPlayer* Player = GetPresentCharacter();
			bNoCost = Player && Player->GetInventory() && Player->GetInventory()->GetNoBuildCost();
			Sources = MakeUnique<FCostSources>(Record->Crates, Player);
			AreaActionsBuildings::FItemCounts Cost;
			auto Add = [&Cost](const AreaActionsBuildings::FItemCounts& More)
			{
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : More)
				{
					Cost.FindOrAdd(Entry.Key) += Entry.Value;
				}
			};
			for (const AreaActionsBuildings::FPlanned& Each : Order)
			{
				Add(PriceOf(Each.Source));
			}
			for (const AreaActionsUndo::FLooseCrate& Crate : Record->LooseCrates)
			{
				Add(Crate.Contents);
			}
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Cost)
			{
				if (const int32 Have = Sources->Count(Entry.Key); Have < Entry.Value && Result.Missing.Num() < FAreaActionsResult::MaxCounts)
				{
					Result.Missing.Add({ Entry.Key.Get(), Entry.Value - Have });
				}
			}
			if (!Result.Missing.IsEmpty())
			{
				Result.Code = EAreaActionsResultCode::MissingItems;
				Order.Reset();
				return false;
			}
			return true;
		}

		static bool StandsAlready(UWorld* World, const UClass* Class)
		{
			for (const UClass* Kind : { static_cast<const UClass*>(AFGBuildableTradingPost::StaticClass()), static_cast<const UClass*>(AFGBuildableHubTerminal::StaticClass()),
				static_cast<const UClass*>(AFGBuildableSpaceElevator::StaticClass()) })
			{
				for (TActorIterator<AFGBuildable> It(World, const_cast<UClass*>(Kind)); Class->IsChildOf(Kind) && It; ++It)
				{
					if (IsValid(*It) && !It->GetIsDismantled())
					{
						return true;
					}
				}
			}
			return false;
		}

		// The build cost and the contents
		AreaActionsBuildings::FItemCounts PriceOf(int32 Which) const
		{
			const AreaActionsUndo::FState& State = Record->States[Which];
			AreaActionsBuildings::FItemCounts Price = State.Contents;
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : State.Cost)
			{
				Price.FindOrAdd(Entry.Key) += bNoCost ? 0 : Entry.Value;
			}
			return Price;
		}

		// An item with a state of its own (a weapon's magazine, a chainsaw's fuel) goes back as it lies in the crate or the inventory now: the
		// player may have used it since. Each stack takes the state of one slot, first the slots nothing has changed in, and any slot of the
		// crates before the player's own weapons; Pay takes those very slots. Contents that did not go into the crates (Paid has none of them) come back as they were
		TArray<FCostSources::FPick> PickStates(const TArray<FInventoryStack*>& Stacks, const AreaActionsBuildings::FItemCounts& Paid) const
		{
			TArray<FCostSources::FPick> Picks;
			AreaActionsBuildings::FItemCounts Left = Paid;
			TArray<FInventoryStack*> Open = Stacks.FilterByPredicate([](const FInventoryStack* Stack)
			{
				return Stack->Item.HasState() || (Stack->Item.GetItemClass() && Stack->Item.GetItemClass()->IsChildOf<UFGEquipmentDescriptor>());
			});
			for (int32 Pass = 0; Pass < 4; ++Pass)
			{
				Open.RemoveAll([this, bOwn = Pass >= 2, bSame = Pass % 2 == 0, &Picks, &Left](FInventoryStack* Stack)
				{
					int32* Here = Left.Find(Stack->Item.GetItemClass());
					FInventoryItem Item;
					if (!Here || *Here < Stack->NumItems || !Sources->Pick(*Stack, bOwn, bSame, Picks, Item))
					{
						return false;
					}
					*Here -= Stack->NumItems;
					Stack->Item = Item;
					return true;
				});
			}
			return Picks;
		}

		// Of the contents given back only what is in the building again, the picked slots before anything else
		void Pay(const AreaActionsBuildings::FItemCounts& Cost, AreaActionsBuildings::FItemCounts Contents, const AreaActionsBuildings::FItemCounts& Put, const TArray<FCostSources::FPick>& Picks)
		{
			for (TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Contents)
			{
				Entry.Value = FMath::Min(Entry.Value, Put.FindRef(Entry.Key));
			}
			for (const FCostSources::FPick& Pick : Picks)
			{
				int32* Amount = Contents.Find(Pick.Item);
				if (Amount && *Amount >= Pick.Num && Pick.Inventory.IsValid())
				{
					Pick.Inventory->RemoveFromIndex(Pick.Slot, Pick.Num);
					*Amount -= Pick.Num;
					Result.Items += Pick.Num;
				}
			}
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Cost)
			{
				Result.Items += bNoCost || Entry.Value <= 0 ? 0 : Sources->Take(Entry.Key, Entry.Value);
			}
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Contents)
			{
				Result.Items += Entry.Value > 0 ? Sources->Take(Entry.Key, Entry.Value) : 0;
			}
		}

		void Build(UWorld* World, const AreaActionsBuildings::FPlanned& Each)
		{
			AreaActionsUndo::FState& State = Record->States[Each.Source];
			if (!Sources->Has(PriceOf(Each.Source)))
			{
				++Unpaid;
				return;
			}
			if (!AreaActionsBuildings::Spawn(World, Record->Buildings[Each.Source], Each.Transform, &Each, &Built))
			{
				++Failed;
				return;
			}
			++Restored;
			AFGBuildable* Actor = Built.Find(0, Each.Source);
			if (!AreaActionsBuildings::IsPart(Actor))
			{
				++Result.Buildings;
				Result.AddCount(Record->Buildings[Each.Source].Class);
			}
			TArray<FInventoryStack*> Stacks;
			for (TArray<AreaActionsUndo::FContents>* Inventories : { &State.Inventories, &State.DroneInventories })
			{
				for (AreaActionsUndo::FContents& Contents : *Inventories)
				{
					for (TPair<int32, FInventoryStack>& Entry : Contents.Stacks)
					{
						Stacks.Add(&Entry.Value);
					}
				}
			}
			const TArray<FCostSources::FPick> Picks = PickStates(Stacks, State.Contents);
			Pay(State.Cost, State.Contents, Actor ? Record->ConfigureAfter(Actor, Each.Source, Built) : AreaActionsBuildings::FItemCounts(), Picks);
		}

		void PutCrate(UWorld* World, const AreaActionsUndo::FLooseCrate& Loose)
		{
			if (Loose.Stacks.IsEmpty())
			{
				return;
			}
			if (!Sources->Has(Loose.Contents))
			{
				++CratesLeft;
				return;
			}
			TArray<FInventoryStack> Stacks = Loose.Stacks;
			TArray<FInventoryStack*> Each;
			for (FInventoryStack& Stack : Stacks)
			{
				Each.Add(&Stack);
			}
			const TArray<FCostSources::FPick> Picks = PickStates(Each, Loose.Contents);
			FSpawnInventoryCrateParameters Parameters;
			Parameters.bAllowCrateMerging = false;
			Parameters.CrateType = Loose.bDeath ? EFGCrateType::CT_DeathCrate : EFGCrateType::CT_DismantleCrate;
			AFGCrate* Crate = AFGItemPickup_Spawnable::SpawnInventoryCrate(World, Stacks, Loose.Location, Parameters);
			AreaActionsBuildings::FItemCounts Put;
			for (const FInventoryStack& Stack : Loose.Stacks)
			{
				if (Crate && Crate->GetInventory() && !Put.Contains(Stack.Item.GetItemClass()))
				{
					Put.Add(Stack.Item.GetItemClass(), Crate->GetInventory()->GetNumItems(Stack.Item.GetItemClass()));
				}
			}
			CratesLeft += Crate ? 0 : 1;
			if (Crate)
			{
				++Result.Buildings;
				Result.AddCount(Crate->GetClass());
			}
			Pay({}, Loose.Contents, Put, Picks);
		}

		TSharedRef<AreaActionsUndo::FRecord> Record;
		bool bPlanned = false;
		bool bPrepared = false;
		TArray<AreaActionsBuildings::FPlanned> Planned;
		AreaActionsBuildings::FDuplicates Duplicates;
		int32 CratesLeft = 0;
		bool bNoCost = false;
		AreaActionsBuildings::FBuilt Built;
		TArray<AreaActionsBuildings::FPlanned> Order;
		TUniquePtr<FCostSources> Sources;
		int32 Next = 0;
		int32 NextCrate = 0;
		int32 NextConnect = 0;
		double ReadyAt = 0.0;
		int32 Restored = 0;
		int32 Failed = 0;
		int32 Unpaid = 0;
	};
}

TUniquePtr<FAreaActionsJob> AreaActionsJobs::MakeUndoDismantle(const TSharedRef<AreaActionsUndo::FRecord>& Record)
{
	return MakeUnique<FUndoDismantleJob>(Record);
}

TUniquePtr<FAreaActionsJob> AreaActionsJobs::MakeDismantle(EAreaActionsDismantleRefund Refund)
{
	return MakeUnique<FDismantleJob>(Refund);
}

void AreaActionsJobs::SetCratesFailForTest(int32 Mode)
{
	FReturnCrates::FailForTest = Mode;
}

void AreaActionsJobs::SetRefuseCopiesForTest(int32 EveryNth)
{
	RefuseCopiesForTest = EveryNth;
}

TUniquePtr<FAreaActionsJob> AreaActionsJobs::MakeSetRecipe(TSubclassOf<UFGRecipe> Recipe)
{
	return MakeUnique<FSetRecipeJob>(Recipe);
}

TUniquePtr<FAreaActionsJob> AreaActionsJobs::MakeClearInventories(bool bToCrate)
{
	return MakeUnique<FClearInventoriesJob>(bToCrate);
}

TUniquePtr<FAreaActionsJob> AreaActionsJobs::MakeSetStationMode(bool bLoad)
{
	return MakeUnique<FSetStationModeJob>(bLoad);
}

TUniquePtr<FAreaActionsJob> AreaActionsJobs::MakeSetClock(float Percent, bool bAsFarAsShardsGo)
{
	return MakeUnique<FSetClockJob>(Percent, bAsFarAsShardsGo);
}

TUniquePtr<FAreaActionsJob> AreaActionsJobs::MakePlaceCopies(const FAreaActionsPlacement& Placement, bool bUseCost, double ContainerDistance)
{
	return MakeUnique<FPlaceCopiesJob>(Placement, bUseCost, ContainerDistance);
}

int32 AreaActionsJobs::GetMaxSpawn()
{
	return FMath::Max(1, CVarMaxSpawnPerRequest.GetValueOnGameThread());
}

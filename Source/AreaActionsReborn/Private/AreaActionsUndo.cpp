#include "AreaActionsUndo.h"
#include "AreaActionsLog.h"
#include "Buildables/FGBuildable.h"
#include "Buildables/FGBuildableBlueprintDesigner.h"
#include "Buildables/FGBuildableDockingStation.h"
#include "Buildables/FGBuildableDroneStation.h"
#include "Buildables/FGBuildableFactory.h"
#include "Buildables/FGBuildableGeneratorGeoThermal.h"
#include "Buildables/FGBuildableManufacturer.h"
#include "FGBuildablePipelineFlowIndicator.h"
#include "Buildables/FGBuildablePortalBase.h"
#include "Buildables/FGBuildableRailroadSignal.h"
#include "Buildables/FGBuildableRailroadStation.h"
#include "Buildables/FGBuildableRailroadSwitchControl.h"
#include "Buildables/FGBuildableRailroadTrack.h"
#include "Buildables/FGBuildableResourceExtractorBase.h"
#include "Buildables/FGBuildableWire.h"
#include "FGCircuitConnectionComponent.h"
#include "FGCrate.h"
#include "FGDismantleInterface.h"
#include "FGDroneStationInfo.h"
#include "FGDroneVehicle.h"
#include "FGPipeConnectionComponent.h"
#include "FGPipeSubsystem.h"
#include "FGPowerInfoComponent.h"
#include "FGRailroadSubsystem.h"
#include "FGRailroadTimeTable.h"
#include "FGRailroadTrackConnectionComponent.h"
#include "FGSaveInterface.h"
#include "FGTrain.h"
#include "FGTrainStationIdentifier.h"
#include "Net/NetPushModelHelpers.h"
#include "Net/UnrealNetwork.h"
#include "Resources/FGExtractableResourceInterface.h"
#include "Resources/FGItemDescriptor.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"
#include "WheeledVehicles/FGDockingStationIdentifier.h"
#include "WheeledVehicles/FGVehiclePathNode.h"
#include "WheeledVehicles/FGVehiclePathSegment.h"
#include "WheeledVehicles/FGVehicleSubsystem.h"
#include "WheeledVehicles/FGWheeledVehicle.h"
#include "WheeledVehicles/FGWheeledVehicleIdentifier.h"

namespace AreaActionsUndo
{
	using namespace AreaActionsBuildings;

	namespace
	{
		// Saved properties that are not settings: what the game works out again for a new building, what the snapshot and its links carry, what
		// has a setter of its own (ConfigureAfter), and whoever was docked, on board or on the way
		bool IsLeftOut(FName Name)
		{
			static const TSet<FName> Names = {
				TEXT("mBuiltWithRecipe"), TEXT("mCustomizationData"), TEXT("mColorSlot"), TEXT("mBlueprintProxy"), TEXT("mBlueprintDesigner"), TEXT("mBuildables"),
				TEXT("mConveyorChainActor"), TEXT("mTrackGraphID"), TEXT("mFlowIndicator"), TEXT("mWireInstances"), TEXT("mCachedLength"), TEXT("mSplineData"),
				TEXT("mSnappedPassthroughs"), TEXT("mSnappedSplineBuildable"), TEXT("mRailroadTrack"),
				TEXT("mStartNode"), TEXT("mEndNode"), TEXT("mSplinePoints"), TEXT("mArrivingConnections"), TEXT("mLeavingConnections"), TEXT("mPathNetworkID"), TEXT("mPathBlocks"),
				TEXT("mOwningConnection"), TEXT("mGuardedConnections"), TEXT("mObservedConnections"), TEXT("mControlledConnections"), TEXT("mControlledConnection_DEPRECATED"),
				TEXT("mCurrentRecipe"), TEXT("mCurrentPotential"), TEXT("mPendingPotential"), TEXT("mCurrentProductionBoost"), TEXT("mPendingProductionBoost"), TEXT("mIsProducing"),
				TEXT("mDockedActor"), TEXT("mHasDockedActor"), TEXT("mIsLoadUnloading"), TEXT("mLoadUnloadCycleProgress"), TEXT("mVehicleTracking"), TEXT("mDockingPathNode"),
				TEXT("mStationIdentifier"), TEXT("mDockedRailroadVehicle"), TEXT("mStationDockingMaster"), TEXT("mSavedDockingStatus"), TEXT("mShouldExecuteLoadOrUnload"),
				TEXT("mDockedPlatformList"), TEXT("mCurrentDockedWithRuleSet"), TEXT("mDockingLocomotive"), TEXT("mCurrentDockForDuration"),
				TEXT("mInfo"), TEXT("mStationDrone"), TEXT("mDockedDrone"), TEXT("mRecentlyDockedDrone"), TEXT("mDroneDockingQueue"), TEXT("mItemTransferringStage"),
				TEXT("mElevatorCabin"), TEXT("mFloorStopInfos"), TEXT("mCharactersInElevator"), TEXT("mAllPawnsInElevator"), TEXT("mLinkedPortal"), TEXT("mSpaceElevatorTimerHandle") };
			return Names.Contains(Name);
		}

		// The game takes a switch down with the tracks it turns and a node with its last path, without asking and without a refund
		bool IsTakenByGame(const UClass* Class)
		{
			return Class->IsChildOf<AFGBuildableRailroadSwitchControl>() || Class->IsChildOf<AFGVehiclePathNode>();
		}

		FReference MakeReference(UObject* Object)
		{
			FReference Out;
			AActor* Owner = Cast<AActor>(Object);
			Owner = Owner || !Object ? Owner : Object->GetTypedOuter<AActor>();
			if (!Owner || Owner->IsTemplate())
			{
				Out.Asset = Object;
				return Out;
			}
			Out.Key = FObjectKey(Owner);
			Out.Actor = Owner;
			Out.Part = Object == Owner ? NAME_None : Object->GetFName();
			return Out;
		}

		// Reads and writes properties as the game's save does, with objects as numbers in References
		class FSettingArchive final : public FObjectAndNameAsStringProxyArchive
		{
		public:
			FSettingArchive(FArchive& Inner, TArray<FReference>& InWrite) : FObjectAndNameAsStringProxyArchive(Inner, false), Write(&InWrite) { ArIsSaveGame = true; }
			FSettingArchive(FArchive& Inner, const TArray<FReference>& InRead, TFunctionRef<AActor*(const FReference&)> InResolve)
				: FObjectAndNameAsStringProxyArchive(Inner, false), Read(&InRead), Resolve(InResolve) { ArIsSaveGame = true; }

			using FObjectAndNameAsStringProxyArchive::operator<<;
			virtual FArchive& operator<<(UObject*& Object) override
			{
				int32 Number = INDEX_NONE;
				if (Write && IsValid(Object))
				{
					Number = Write->Add(MakeReference(Object));
					bWorld |= !(*Write)[Number].Asset;
				}
				InnerArchive << Number;
				if (Read)
				{
					const FReference* Reference = Read->IsValidIndex(Number) ? &(*Read)[Number] : nullptr;
					AActor* Actor = Reference && !Reference->Asset ? (*Resolve)(*Reference) : nullptr;
					Object = !Reference ? nullptr : Reference->Asset ? Reference->Asset : !Actor || Reference->Part.IsNone() ? Actor : FindObjectFast<UObject>(Actor, Reference->Part);
				}
				return *this;
			}
			virtual FArchive& operator<<(FObjectPtr& Object) override
			{
				UObject* Raw = Read ? nullptr : Object.Get();
				*this << Raw;
				if (Read)
				{
					Object = Raw;
				}
				return *this;
			}
			virtual FArchive& operator<<(FWeakObjectPtr& Object) override
			{
				UObject* Raw = Read ? nullptr : Object.Get();
				*this << Raw;
				if (Read)
				{
					Object = Raw;
				}
				return *this;
			}

			bool bWorld = false;

		private:
			TArray<FReference>* Write = nullptr;
			const TArray<FReference>* Read = nullptr;
			TOptional<TFunctionRef<AActor*(const FReference&)>> Resolve;
		};

		void SaveSettings(UObject* Object, const AActor* Self, TArray<FSetting>& Out, TArray<FReference>& References)
		{
			// A connection's own state is the game's to work out; only the fluid in it is contents
			const bool bConnection = Object->IsA<UFGConnectionComponent>();
			for (TFieldIterator<FProperty> It(Object->GetClass()); It; ++It)
			{
				if (!It->HasAnyPropertyFlags(CPF_SaveGame) || IsLeftOut(It->GetFName()) || (bConnection && It->GetFName() != TEXT("mFluidBox")))
				{
					continue;
				}
				// Its own parts are made with it, and so is a building the game does not save (the HUB's locker): it makes a new one each time
				if (const FObjectPropertyBase* Single = CastField<FObjectPropertyBase>(*It))
				{
					UObject* Value = Single->GetObjectPropertyValue_InContainer(Object);
					if (Value && (Value == Self || Value->IsIn(Self) || (Value->IsA<AFGBuildable>() && !IFGSaveInterface::Execute_ShouldSave(Value))))
					{
						continue;
					}
				}
				FSetting& Setting = Out.AddDefaulted_GetRef();
				Setting.Name = It->GetFName();
				FMemoryWriter Writer(Setting.Bytes);
				FSettingArchive Archive(Writer, References);
				for (int32 Each = 0; Each < It->ArrayDim; ++Each)
				{
					It->SerializeItem(FStructuredArchiveFromArchive(Archive).GetSlot(), It->ContainerPtrToValuePtr<void>(Object, Each));
				}
				Setting.bWorld = Archive.bWorld;
			}
		}

		void LoadSetting(UObject* Object, const FSetting& Setting, const TArray<FReference>& References, TFunctionRef<AActor*(const FReference&)> Resolve)
		{
			const FProperty* Property = Object->GetClass()->FindPropertyByName(Setting.Name);
			if (!Property)
			{
				return;
			}
			FMemoryReader Reader(Setting.Bytes);
			FSettingArchive Archive(Reader, References, Resolve);
			for (int32 Each = 0; Each < Property->ArrayDim; ++Each)
			{
				Property->SerializeItem(FStructuredArchiveFromArchive(Archive).GetSlot(), Property->ContainerPtrToValuePtr<void>(Object, Each));
			}
			if (Property->HasAnyPropertyFlags(CPF_Net))
			{
				UNetPushModelHelpers::MarkPropertyDirty(Object, Setting.Name);
			}
		}

		bool HasSettings(const UActorComponent* Component)
		{
			return Component->IsA<UFGConnectionComponent>() ? Component->GetClass()->FindPropertyByName(TEXT("mFluidBox")) != nullptr
				: Component->Implements<UFGSaveInterface>() && !Component->IsA<UFGInventoryComponent>() && !Component->IsA<UFGPowerInfoComponent>();
		}

		void ReadInventories(const AActor* Actor, TArray<FContents>& Out)
		{
			TInlineComponentArray<UFGInventoryComponent*> Inventories(Actor);
			for (int32 Number = 0; Number < Inventories.Num(); ++Number)
			{
				FContents Contents{ Inventories[Number]->GetFName(), Number };
				for (int32 Slot = 0; Slot < Inventories[Number]->GetSizeLinear(); ++Slot)
				{
					FInventoryStack Stack;
					if (Inventories[Number]->GetStackFromIndex(Slot, Stack) && Stack.HasItems())
					{
						Contents.Stacks.Emplace(Slot, Stack);
					}
				}
				if (!Contents.Stacks.IsEmpty())
				{
					Out.Add(MoveTemp(Contents));
				}
			}
		}

		// Returns the solid items put in
		void FillInventories(const AActor* Actor, const TArray<FContents>& From, const UFGInventoryComponent* Only, const UFGInventoryComponent* Except, FItemCounts& Put)
		{
			TInlineComponentArray<UFGInventoryComponent*> Inventories(Actor);
			for (const FContents& Contents : From)
			{
				UFGInventoryComponent* const* Named = Inventories.FindByPredicate([&Contents](const UFGInventoryComponent* Each) { return Each->GetFName() == Contents.Name; });
				UFGInventoryComponent* Inventory = Named ? *Named : Inventories.IsValidIndex(Contents.Number) ? Inventories[Contents.Number] : nullptr;
				if (!Inventory || (Only && Inventory != Only) || (Except && Inventory == Except))
				{
					continue;
				}
				if (const int32 Size = Contents.Stacks.Last().Key + 1; Inventory->GetSizeLinear() < Size)
				{
					Inventory->Resize(Size);
				}
				for (const TPair<int32, FInventoryStack>& Entry : Contents.Stacks)
				{
					const int32 Added = Inventory->AddStackToIndex(Entry.Key, Entry.Value, true);
					if (Added < Entry.Value.NumItems)
					{
						UE_LOG(LogAreaActionsCpp, Warning, TEXT("%s: %s took %d of %d %s back"), *Actor->GetName(), *Inventory->GetName(), Added, Entry.Value.NumItems,
							*GetNameSafe(Entry.Value.Item.GetItemClass()));
					}
					if (Added > 0 && UFGItemDescriptor::GetForm(Entry.Value.Item.GetItemClass()) == EResourceForm::RF_SOLID)
					{
						Put.FindOrAdd(Entry.Value.Item.GetItemClass()) += Added;
					}
				}
			}
		}

		FText GetStationName(const AFGBuildable* Actor)
		{
			if (const AFGBuildableRailroadStation* Train = Cast<AFGBuildableRailroadStation>(Actor))
			{
				return Train->GetStationIdentifier() ? Train->GetStationIdentifier()->GetStationName() : FText::GetEmpty();
			}
			if (const AFGBuildableDockingStation* Truck = Cast<AFGBuildableDockingStation>(Actor))
			{
				return Truck->GetStationIdentifier() ? Truck->GetStationIdentifier()->GetStationName() : FText::GetEmpty();
			}
			const AFGBuildableDroneStation* Drone = Cast<AFGBuildableDroneStation>(Actor);
			return Drone && Drone->GetInfo() ? FText::FromString(IFGBuildingTagInterface::Execute_GetBuildingTag(Drone->GetInfo())) : FText::GetEmpty();
		}

		void SetStationName(const AFGBuildable* Actor, const FText& Name)
		{
			if (Name.IsEmpty() || GetStationName(Actor).EqualTo(Name))
			{
				return;
			}
			if (const AFGBuildableRailroadStation* Train = Cast<AFGBuildableRailroadStation>(Actor); Train && Train->GetStationIdentifier())
			{
				Train->GetStationIdentifier()->SetStationName(Name);
			}
			else if (const AFGBuildableDockingStation* Truck = Cast<AFGBuildableDockingStation>(Actor); Truck && Truck->GetStationIdentifier())
			{
				Truck->GetStationIdentifier()->SetStationName(Name);
			}
			else if (const AFGBuildableDroneStation* Drone = Cast<AFGBuildableDroneStation>(Actor); Drone && Drone->GetInfo())
			{
				IFGBuildingTagInterface::Execute_SetBuildingTag(Drone->GetInfo(), Name.ToString());
			}
		}
	}

	void FRecord::ReadTimetables(UWorld* World)
	{
		const AFGRailroadSubsystem* Railroad = AFGRailroadSubsystem::Get(World);
		TArray<AFGTrain*> Trains;
		if (Railroad)
		{
			Railroad->GetAllTrains(Trains);
		}
		for (AFGTrain* Train : Trains)
		{
			const AFGRailroadTimeTable* Table = IsValid(Train) ? Train->GetTimeTable() : nullptr;
			if (!Table || Table->GetNumStops() == 0)
			{
				continue;
			}
			TArray<FTimeTableStop> Stops;
			Table->GetStops(Stops);
			FTimetable& Entry = Timetables.AddDefaulted_GetRef();
			Entry.Train = Train;
			for (const FTimeTableStop& Stop : Stops)
			{
				Entry.Stops.Add({ FObjectKey(Stop.Station), FObjectKey(Stop.Station ? Stop.Station->GetStation() : nullptr), Stop.DockingRuleSet });
			}
		}
	}

	void FRecord::ReadRoutes(UWorld* World)
	{
		if (const AFGVehicleSubsystem* Vehicles = AFGVehicleSubsystem::Get(World))
		{
			for (AFGWheeledVehicleIdentifier* Vehicle : Vehicles->GetAllVehicles())
			{
				if (IsValid(Vehicle) && !Vehicle->GetVehicleRoute().IsEmpty())
				{
					Routes.Add({ Vehicle, Vehicle->GetVehicleRoute(), Vehicle->IsAutopilotEnabled() });
				}
			}
		}
	}

	void FRecord::ReadLinks(AFGBuildable* Actor)
	{
		bool bWalked = false;
		Walked.Add(Actor, &bWalked);
		if (bWalked)
		{
			return;
		}
		auto ReadOne = [this](AActor* Each)
		{
			AFGBuildable* Building = Cast<AFGBuildable>(Each);
			// Those the game does not save it makes itself (the HUB's calendar), as a pipe its flow indicator
			if (!IsValid(Building) || Building->GetIsDismantled() || Building->IsA<AFGBuildablePipelineFlowIndicator>() || Read.Contains(Building)
				|| !IFGSaveInterface::Execute_ShouldSave(Building))
			{
				return;
			}
			FSnapshot Snapshot;
			FromActor(Building, Snapshot);
			Snapshot.bIgnored = false;
			Snapshot.Wiring = ReadWiring(Building);
			for (int32 Link = 0; Snapshot.Wiring && Link < Snapshot.Wiring->Links.Num(); ++Link)
			{
				Snapshot.Wiring->Links[Link].OtherKey = FObjectKey(Snapshot.Wiring->Links[Link].Other.Get());
			}
			Read.Add(Building, MoveTemp(Snapshot));
			if (const AFGVehiclePathNode* Node = Cast<AFGVehiclePathNode>(Building))
			{
				Nodes.Add(Node->GetPathNodeGUID(), FObjectKey(Node));
			}
			TPair<TArray<FSetting>, TArray<FReference>> Named;
			SaveSettings(Building, Building, Named.Key, Named.Value);
			// One the game takes down itself never comes to Add: all its settings are read here
			Named.Key.RemoveAll([bAll = IsTakenByGame(Building->GetClass())](const FSetting& Setting) { return !bAll && !Setting.bWorld; });
			if (!Named.Key.IsEmpty())
			{
				for (const FReference& Reference : Named.Value)
				{
					Keep.Add(Reference.Asset);
				}
				Early.Add(Building, MoveTemp(Named));
			}
		};
		ReadOne(Actor);
		// What goes with it, and what goes with that
		TArray<AActor*> Children;
		IFGDismantleInterface::Execute_GetChildDismantleActors(Actor, Children);
		for (AActor* Child : Children)
		{
			if (AFGBuildable* Building = Cast<AFGBuildable>(Child))
			{
				ReadLinks(Building);
			}
		}
		TArray<AActor*> Others;
		if (const AFGVehiclePathSegment* Path = Cast<AFGVehiclePathSegment>(Actor))
		{
			Others.Append({ Path->GetStartNode(), Path->GetEndNode() });
		}
		TInlineComponentArray<UFGConnectionComponent*> Connections(Actor);
		for (const UFGConnectionComponent* Each : Connections)
		{
			if (const UFGCircuitConnectionComponent* Power = Cast<UFGCircuitConnectionComponent>(Each))
			{
				TArray<AFGBuildableWire*> Wires;
				Power->GetWires(Wires);
				Others.Append(Wires);
			}
			else if (const UFGRailroadTrackConnectionComponent* Track = Cast<UFGRailroadTrackConnectionComponent>(Each))
			{
				Others.Append({ Track->GetFacingSignal(), Track->GetTrailingSignal(), Track->GetSwitchControl() });
			}
		}
		for (AActor* Other : Others)
		{
			ReadOne(Other);
		}
	}

	int32 FRecord::Add(AFGBuildable* Actor)
	{
		ReadLinks(Actor);
		FSnapshot* Known = Read.Find(Actor);
		if (!Known)
		{
			return INDEX_NONE;
		}
		// The links are those from before the job, the rest is as it is now
		const TSharedPtr<FWiring> Wiring = Known->Wiring;
		FSnapshot& Building = Buildings.AddDefaulted_GetRef();
		FromActor(Actor, Building);
		Building.bIgnored = false;
		Building.Wiring = Wiring;
		KeepAll(FFactoryCustomizationData::StaticStruct(), &Building.Customization);
		Keep.Append({ Building.Class.Get(), Building.BuiltWith.Get(), Building.MachineRecipe.Get() });
		for (const FSplitterSortRule& Rule : Building.SortRules)
		{
			Keep.Add(Rule.ItemClass.Get());
		}
		FState& State = States.AddDefaulted_GetRef();
		// The numbers in the early settings are places in their references: those stay first
		const TPair<TArray<FSetting>, TArray<FReference>>* Named = Early.Find(Actor);
		State.References = Named ? Named->Value : TArray<FReference>();
		SaveSettings(Actor, Actor, State.Settings, State.References);
		for (int32 Each = 0; Named && Each < Named->Key.Num(); ++Each)
		{
			const FSetting& Setting = Named->Key[Each];
			State.Settings.RemoveAll([&Setting](const FSetting& Late) { return Late.Name == Setting.Name; });
			State.Settings.Add(Setting);
		}
		State.Designer = MakeReference(Actor->GetBlueprintDesigner());
		TInlineComponentArray<UActorComponent*> Components(Actor);
		for (UActorComponent* Component : Components)
		{
			if (HasSettings(Component))
			{
				FPart Part{ Component->GetFName() };
				SaveSettings(Component, Actor, Part.Settings, State.References);
				if (!Part.Settings.IsEmpty())
				{
					State.Parts.Add(MoveTemp(Part));
				}
			}
			if (const UFGPipeConnectionComponent* Pipe = Cast<UFGPipeConnectionComponent>(Component); Pipe && Pipe->GetFluidDescriptor())
			{
				State.Fluids.Emplace(Pipe->GetFName(), Pipe->GetFluidDescriptor());
				Keep.Add(Pipe->GetFluidDescriptor().Get());
			}
		}
		ReadInventories(Actor, State.Inventories);
		if (const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Actor))
		{
			State.Potential = Factory->GetPendingPotential();
			State.Boost = Factory->GetPendingProductionBoost();
		}
		State.Name = GetStationName(Actor);
		if (const AFGBuildablePortalBase* Portal = Cast<AFGBuildablePortalBase>(Actor))
		{
			static const FObjectPropertyBase* Linked = FindFProperty<FObjectPropertyBase>(AFGBuildablePortalBase::StaticClass(), TEXT("mLinkedPortal"));
			State.LinkedPortal = MakeReference(Linked ? Linked->GetObjectPropertyValue_InContainer(Portal) : nullptr);
		}
		if (const AFGBuildableDroneStation* Port = Cast<AFGBuildableDroneStation>(Actor))
		{
			if (const AFGDroneVehicle* Drone = Port->GetStationDrone())
			{
				State.Drone = Drone->GetClass();
				State.DroneActor = MakeWeakObjectPtr(const_cast<AFGDroneVehicle*>(Drone));
				ReadInventories(Drone, State.DroneInventories);
			}
			if (const AFGDroneStationInfo* Info = Port->GetInfo())
			{
				State.DroneTarget = MakeReference(Info->GetPairedStation() ? Info->GetPairedStation()->GetStation() : nullptr);
				for (const AFGDroneStationInfo* Other : Info->GetConnectedStations())
				{
					if (Other && Other->GetPairedStation() == Info)
					{
						State.DroneSources.Add(MakeReference(Other->GetStation()));
					}
				}
			}
		}
		Keep.Add(State.Drone.Get());
		for (const FReference& Reference : State.References)
		{
			Keep.Add(Reference.Asset);
		}
		for (const TArray<FContents>* Inventories : { &State.Inventories, &State.DroneInventories })
		{
			for (const FContents& Contents : *Inventories)
			{
				for (const TPair<int32, FInventoryStack>& Entry : Contents.Stacks)
				{
					Keep.Add(Entry.Value.Item.GetItemClass().Get());
				}
			}
		}
		return Index.Add(Actor, Buildings.Num() - 1);
	}

	int32 FRecord::AddLightweight(const FSnapshot& Building)
	{
		KeepAll(FFactoryCustomizationData::StaticStruct(), &Building.Customization);
		Keep.Append({ Building.Class.Get(), Building.BuiltWith.Get() });
		Buildings.Add_GetRef(Building).bIgnored = false;
		States.AddDefaulted();
		return Buildings.Num() - 1;
	}

	void FRecord::AddLooseCrate(const AFGCrate* Crate)
	{
		FLooseCrate& Loose = LooseCrates.AddDefaulted_GetRef();
		Loose.Location = Crate->GetActorLocation();
		Loose.bDeath = Crate->GetCrateType() == EFGCrateType::CT_DeathCrate;
		if (const UFGInventoryComponent* Inventory = const_cast<AFGCrate*>(Crate)->GetInventory())
		{
			Inventory->GetInventoryStacks(Loose.Stacks);
		}
		Loose.Stacks.RemoveAll([](const FInventoryStack& Stack) { return !Stack.HasItems(); });
		for (const FInventoryStack& Stack : Loose.Stacks)
		{
			Keep.Add(Stack.Item.GetItemClass().Get());
		}
	}

	void FRecord::Finish()
	{
		for (TPair<FObjectKey, FSnapshot>& Entry : Read)
		{
			const AFGBuildable* Actor = Entry.Value.Actor.Get();
			if (IsTakenByGame(Entry.Value.Class) && !Index.Contains(Entry.Key) && (!Actor || Actor->GetIsDismantled()))
			{
				Keep.Append({ Entry.Value.Class.Get(), Entry.Value.BuiltWith.Get() });
				KeepAll(FFactoryCustomizationData::StaticStruct(), &Entry.Value.Customization);
				Index.Add(Entry.Key, Buildings.Add(MoveTemp(Entry.Value)));
				FState& State = States.AddDefaulted_GetRef();
				if (TPair<TArray<FSetting>, TArray<FReference>>* Named = Early.Find(Entry.Key))
				{
					State.Settings = MoveTemp(Named->Key);
					State.References = MoveTemp(Named->Value);
				}
			}
		}
		Read.Empty();
		Early.Empty();
		Walked.Empty();
		for (FState& State : States)
		{
			// Of the contents only what an inventory takes back is paid for: what lay on a belt stays in the crate
			AreaActionsBuildings::FItemCounts Holds;
			for (const TArray<FContents>* Inventories : { &State.Inventories, &State.DroneInventories })
			{
				for (const FContents& Each : *Inventories)
				{
					for (const TPair<int32, FInventoryStack>& Entry : Each.Stacks)
					{
						Holds.FindOrAdd(Entry.Value.Item.GetItemClass()) += Entry.Value.NumItems;
					}
				}
			}
			for (TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : State.Contents)
			{
				Entry.Value = FMath::Min(Entry.Value, Holds.FindRef(Entry.Key));
			}
			// A drone that stayed is not made again
			State.Drone = State.bDroneGone || !State.DroneActor.IsValid() ? State.Drone : nullptr;
		}
		// The snapshot's pointer to its actor ends with the actor; its key stays
		for (FSnapshot& Building : Buildings)
		{
			Building.Actor = nullptr;
			for (int32 Each = 0; Building.Wiring && Each < Building.Wiring->Links.Num(); ++Each)
			{
				FLink& Link = Building.Wiring->Links[Each];
				const int32* Found = Index.Find(Link.OtherKey);
				Link.OtherIndex = Found ? *Found : INDEX_NONE;
			}
		}
		Routes.RemoveAll([this](const FRoute& Route)
		{
			return !Route.Nodes.ContainsByPredicate([this](const FGuid& Node) { const FObjectKey* Known = Nodes.Find(Node); return Known && Index.Contains(*Known); });
		});
		Timetables.RemoveAll([this](const FTimetable& Table) { return !Table.Stops.ContainsByPredicate([this](const FTimetable::FStop& Stop) { return Index.Contains(Stop.Station); }); });
		for (const FTimetable& Table : Timetables)
		{
			for (const FTimetable::FStop& Stop : Table.Stops)
			{
				KeepAll(FTrainDockingRuleSet::StaticStruct(), &Stop.Rules);
			}
		}
	}

	AActor* FRecord::Resolve(const FReference& Reference, const FBuilt& Built) const
	{
		const int32* Found = Index.Find(Reference.Key);
		return Found ? Built.Find(0, *Found) : Reference.Actor.Get();
	}

	AFGBuildableBlueprintDesigner* FRecord::FindDesigner(int32 Which, const FBuilt& Built) const
	{
		return Cast<AFGBuildableBlueprintDesigner>(Resolve(States[Which].Designer, Built));
	}

	bool FRecord::IsInDesigner(int32 Which) const
	{
		return Index.Contains(States[Which].Designer.Key);
	}

	bool FRecord::NeedsOthers(int32 Which) const
	{
		return States[Which].References.ContainsByPredicate([this](const FReference& Reference) { return Index.Contains(Reference.Key); });
	}

	void FRecord::ForEachNamed(int32 Which, TFunctionRef<void(int32)> Do) const
	{
		for (const FReference& Reference : States[Which].References)
		{
			if (const int32* Found = Index.Find(Reference.Key))
			{
				Do(*Found);
			}
		}
	}

	AActor* FRecord::FindResource(int32 Which) const
	{
		if (!IsLimited(Buildings[Which].Class))
		{
			return nullptr;
		}
		const FReference* Found = States[Which].References.FindByPredicate([](const FReference& Reference) { return Reference.Actor.IsValid() && Reference.Actor->Implements<UFGExtractableResourceInterface>(); });
		return Found ? Found->Actor.Get() : nullptr;
	}

	void FRecord::ConfigureBefore(AFGBuildable* Actor, int32 Which, const FBuilt& Built) const
	{
		const FState& State = States[Which];
		auto Find = [this, &Built](const FReference& Reference) { return Resolve(Reference, Built); };
		for (const FSetting& Setting : State.Settings)
		{
			LoadSetting(Actor, Setting, State.References, Find);
		}
		for (const FPart& Part : State.Parts)
		{
			if (UActorComponent* Component = FindObjectFast<UActorComponent>(Actor, Part.Name))
			{
				for (const FSetting& Setting : Part.Settings)
				{
					LoadSetting(Component, Setting, State.References, Find);
				}
			}
		}
		// Through the game's own function, which also tells the node
		if (AFGBuildableResourceExtractorBase* Extractor = Cast<AFGBuildableResourceExtractorBase>(Actor); Extractor && Extractor->GetExtractableResource().GetObject())
		{
			Extractor->SetExtractableResource(Extractor->GetExtractableResource());
		}
		else if (AFGBuildableGeneratorGeoThermal* Geyser = Cast<AFGBuildableGeneratorGeoThermal>(Actor))
		{
			static const FObjectPropertyBase* Resource = FindFProperty<FObjectPropertyBase>(AFGBuildableGeneratorGeoThermal::StaticClass(), TEXT("mExtractableResource"));
			if (UObject* Node = Resource ? Resource->GetObjectPropertyValue_InContainer(Geyser) : nullptr)
			{
				Geyser->SetExtractableResource(TScriptInterface<IFGExtractableResourceInterface>(Node));
			}
		}
	}

	FItemCounts FRecord::ConfigureAfter(AFGBuildable* Actor, int32 Which, const FBuilt& Built) const
	{
		const FState& State = States[Which];
		auto Find = [this, &Built](const FReference& Reference) { return Resolve(Reference, Built); };
		// Setting the recipe starts the machine's work anew, and a Blueprint's components did not exist before the construction
		for (const FSetting& Setting : State.Settings)
		{
			// ... and a vehicle path has looked for its ground again, which is not there far from every player
			if ((Actor->IsA<AFGBuildableManufacturer>() && (Setting.Name == TEXT("mCurrentManufacturingProgress") || Setting.Name == TEXT("mCurrentRecipeRemnants")))
				|| (Actor->IsA<AFGVehiclePathSegment>() && (Setting.Name == TEXT("mValidationData") || Setting.Name == TEXT("mPathValidationDataDirty"))))
			{
				LoadSetting(Actor, Setting, State.References, Find);
			}
		}
		for (const FPart& Part : State.Parts)
		{
			UActorComponent* Component = FindObjectFast<UActorComponent>(Actor, Part.Name);
			for (int32 Each = 0; Component && !Component->HasAnyFlags(RF_DefaultSubObject) && Each < Part.Settings.Num(); ++Each)
			{
				LoadSetting(Component, Part.Settings[Each], State.References, Find);
			}
		}
		FItemCounts Put;
		// The upgrades first: they decide how fast the machine may run
		AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Actor);
		const UFGInventoryComponent* Upgrades = Factory ? Factory->GetPotentialInventory() : nullptr;
		if (Upgrades)
		{
			FillInventories(Actor, State.Inventories, Upgrades, nullptr, Put);
		}
		FillInventories(Actor, State.Inventories, nullptr, Upgrades, Put);
		if (Factory && Factory->GetPendingPotential() != State.Potential)
		{
			Factory->SetPendingPotential(State.Potential);
		}
		if (Factory && Factory->GetPendingProductionBoost() != State.Boost)
		{
			Factory->SetPendingProductionBoost(State.Boost);
		}
		SetStationName(Actor, State.Name);
		if (AFGBuildableDroneStation* Port = Cast<AFGBuildableDroneStation>(Actor); Port && State.Drone)
		{
			const FTransform Place(Port->GetActorQuat(), Port->GetDroneDockingLocation());
			FActorSpawnParameters Parameters;
			Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			if (AFGDroneVehicle* Drone = Port->GetWorld()->SpawnActor<AFGDroneVehicle>(State.Drone, Place, Parameters))
			{
				Port->SetStationDrone(Drone);
				FillInventories(Drone, State.DroneInventories, nullptr, nullptr, Put);
			}
		}
		return Put;
	}

	void FRecord::Connect(AFGBuildable* Actor, int32 Which, const FBuilt& Built) const
	{
		const FState& State = States[Which];
		auto Find = [this, &Built](const FReference& Reference) { return Resolve(Reference, Built); };
		for (const FSetting& Setting : State.Settings)
		{
			if (Setting.bWorld)
			{
				// What the record does not know and the building has made anew itself stays (a mod's helper actor)
				const FObjectPropertyBase* Single = FindFProperty<FObjectPropertyBase>(Actor->GetClass(), Setting.Name);
				UObject* Own = Single ? Single->GetObjectPropertyValue_InContainer(Actor) : nullptr;
				LoadSetting(Actor, Setting, State.References, Find);
				if (IsValid(Own) && !Single->GetObjectPropertyValue_InContainer(Actor))
				{
					Single->SetObjectPropertyValue_InContainer(Actor, Own);
				}
			}
		}
		SetStationName(Actor, State.Name);
		if (AFGBuildablePortalBase* Portal = Cast<AFGBuildablePortalBase>(Actor))
		{
			// One the player has linked anew since keeps its new link
			if (AFGBuildablePortalBase* Other = Cast<AFGBuildablePortalBase>(Resolve(State.LinkedPortal, Built)); Other && (!Other->GetLinkedPortal() || Other->GetLinkedPortal()->GetIsDismantled()))
			{
				Portal->MakeLinkToPortal(Other);
			}
		}
		if (const AFGBuildableDroneStation* Port = Cast<AFGBuildableDroneStation>(Actor); Port && Port->GetInfo())
		{
			if (const AFGBuildableDroneStation* Target = Cast<AFGBuildableDroneStation>(Resolve(State.DroneTarget, Built)); Target && Target->GetInfo())
			{
				Port->GetInfo()->PairStation(Target->GetInfo());
			}
			for (const FReference& Reference : State.DroneSources)
			{
				// One the player has paired anew since keeps its new target
				const AFGBuildableDroneStation* Source = Cast<AFGBuildableDroneStation>(Resolve(Reference, Built));
				if (Source && Source->GetInfo() && !Source->GetInfo()->GetPairedStation())
				{
					Source->GetInfo()->PairStation(Port->GetInfo());
				}
			}
		}
		Actor->ForceNetUpdate();
	}

	void FRecord::FillPipes(UWorld* World, const FBuilt& Built) const
	{
		AFGPipeSubsystem* Pipes = AFGPipeSubsystem::Get(World);
		for (int32 Which = 0; Pipes && Which < States.Num(); ++Which)
		{
			AFGBuildable* Actor = States[Which].Fluids.IsEmpty() ? nullptr : Built.Find(0, Which);
			for (int32 Each = 0; Actor && Each < States[Which].Fluids.Num(); ++Each)
			{
				const UFGPipeConnectionComponent* Connection = FindObjectFast<UFGPipeConnectionComponent>(Actor, States[Which].Fluids[Each].Key);
				if (Connection && Connection->GetPipeNetworkID() != INDEX_NONE && !Connection->GetFluidDescriptor())
				{
					Pipes->TrySetNetworkFluidDescriptor(Connection->GetPipeNetworkID(), States[Which].Fluids[Each].Value);
				}
			}
		}
	}

	void FRecord::RestoreTimetables(const FBuilt& Built) const
	{
		for (const FTimetable& Table : Timetables)
		{
			AFGTrain* Train = Table.Train.Get();
			AFGRailroadTimeTable* Live = !Train ? nullptr : Train->GetTimeTable() ? Train->GetTimeTable() : Train->NewTimeTable();
			if (!Live)
			{
				continue;
			}
			TArray<FTimeTableStop> Stops;
			Live->GetStops(Stops);
			const AFGTrainStationIdentifier* Heading = Stops.IsValidIndex(Live->GetCurrentStop()) ? Stops[Live->GetCurrentStop()].Station : nullptr;
			Stops.RemoveAll([](const FTimeTableStop& Stop) { return !IsValid(Stop.Station) || !Stop.Station->GetStation() || Stop.Station->GetStation()->GetIsDismantled(); });
			// Behind Last: the place of the nearest earlier stop of the old table that is in the new one
			int32 Last = INDEX_NONE;
			int32 Back = 0;
			for (const FTimetable::FStop& Old : Table.Stops)
			{
				const int32* Found = Index.Find(Old.Station);
				if (!Found)
				{
					for (int32 Each = Last + 1; Each < Stops.Num(); ++Each)
					{
						if (FObjectKey(Stops[Each].Station) == Old.Identifier)
						{
							Last = Each;
							break;
						}
					}
					continue;
				}
				const AFGBuildableRailroadStation* Station = Cast<AFGBuildableRailroadStation>(Built.Find(0, *Found));
				// The player may have built the station again and added its stop since
				int32 Already = Last + 1;
				while (Station && Already < Stops.Num() && Stops[Already].Station != Station->GetStationIdentifier())
				{
					++Already;
				}
				if (Station && Already < Stops.Num())
				{
					Last = Already;
				}
				else if (Station && Station->GetStationIdentifier() && Stops.Num() < Live->GetMaxNumStops())
				{
					FTimeTableStop Stop;
					Stop.Station = Station->GetStationIdentifier();
					Stop.DockingRuleSet = Old.Rules;
					Stops.Insert(Stop, ++Last);
					++Back;
				}
			}
			if (Back > 0)
			{
				const bool bSet = Live->SetStops(Stops);
				if (const int32 Current = Stops.IndexOfByPredicate([Heading](const FTimeTableStop& Stop) { return Stop.Station == Heading; }); Heading && Current != INDEX_NONE)
				{
					Live->SetCurrentStop(Current);
				}
				UE_LOG(LogAreaActionsCpp, Display, TEXT("Undo: %d stops back in the timetable of %s, %d in all, taken %d"), Back, *Train->GetName(), Stops.Num(), bSet);
			}
		}
	}

	void FRecord::RestoreRoutes(UWorld* World, const FBuilt& Built) const
	{
		for (const FRoute& Route : Routes)
		{
			AFGWheeledVehicleIdentifier* Vehicle = Route.Vehicle.Get();
			if (!Vehicle)
			{
				continue;
			}
			TArray<FGuid> Now = Vehicle->GetVehicleRoute();
			// A route the player has made anew since, without a node of the old one, stays as it is
			if (!Now.IsEmpty() && !Now.ContainsByPredicate([&Route](const FGuid& Node) { return Route.Nodes.Contains(Node); }))
			{
				continue;
			}
			int32 Target = Vehicle->GetCurrentTargetWaypointIndex();
			// Behind Last: the place of the nearest earlier node of the old route that is in the new one
			int32 Last = INDEX_NONE;
			int32 Back = 0;
			for (const FGuid& Node : Route.Nodes)
			{
				int32 At = Last + 1;
				while (At < Now.Num() && Now[At] != Node)
				{
					++At;
				}
				if (At < Now.Num())
				{
					Last = At;
					continue;
				}
				const FObjectKey* Known = Nodes.Find(Node);
				const int32* Found = Known ? Index.Find(*Known) : nullptr;
				const AFGVehiclePathNode* Actor = Found ? Cast<AFGVehiclePathNode>(Built.Find(0, *Found)) : nullptr;
				if (Actor && Actor->GetPathNodeGUID() == Node)
				{
					Now.Insert(Node, ++Last);
					Target += Target >= Last && Now.Num() > 1 ? 1 : 0;
					++Back;
				}
			}
			if (Back > 0)
			{
				Vehicle->SetVehicleRoute(Now);
				if (Now.IsValidIndex(Target))
				{
					Vehicle->SetCurrentTargetWaypoint(Target);
				}
				// The game turns the autopilot off when the path under the truck is gone; not on again under a driver
				const AFGWheeledVehicle* Truck = Vehicle->GetOwnerVehicle();
				if (Route.bAutopilot && !Vehicle->IsAutopilotEnabled() && !(Truck && Truck->GetDriver()) && Vehicle->CanEnableAutopilot())
				{
					Vehicle->SetAutopilotEnabled(true);
				}
				UE_LOG(LogAreaActionsCpp, Display, TEXT("Undo: %d nodes back in the route of %s, %d in all"), Back, *Vehicle->GetName(), Now.Num());
			}
		}
	}

	void FRecord::KeepAll(const UStruct* Struct, const void* Data)
	{
		for (TPropertyValueIterator<FObjectPropertyBase> It(Struct, Data); It; ++It)
		{
			Keep.Add(It.Key()->GetObjectPropertyValue(It.Value()));
		}
	}

	void FRecord::AddReferencedObjects(FReferenceCollector& Collector)
	{
		Collector.AddReferencedObjects(Keep);
		// An item's own state may name more
		auto AddStates = [&Collector](FInventoryStack& Stack)
		{
			if (Stack.Item.HasState())
			{
				Collector.AddPropertyReferencesWithStructARO(FInventoryStack::StaticStruct(), &Stack);
			}
		};
		for (FState& State : States)
		{
			for (TArray<FContents>* Inventories : { &State.Inventories, &State.DroneInventories })
			{
				for (FContents& Contents : *Inventories)
				{
					for (TPair<int32, FInventoryStack>& Entry : Contents.Stacks)
					{
						AddStates(Entry.Value);
					}
				}
			}
		}
		for (FLooseCrate& Crate : LooseCrates)
		{
			for (FInventoryStack& Stack : Crate.Stacks)
			{
				AddStates(Stack);
			}
		}
	}
}

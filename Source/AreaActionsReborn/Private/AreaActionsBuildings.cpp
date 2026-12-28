#include "AreaActionsBuildings.h"
#include "AbstractInstanceManager.h"
#include "AreaActionsEquipment.h"
#include "AreaActionsLog.h"
#include "Buildables/FGBuildable.h"
#include "Buildables/FGBuildableBlueprintDesigner.h"
#include "Buildables/FGBuildableCalendar.h"
#include "Buildables/FGBuildableConveyorBase.h"
#include "Buildables/FGBuildableGenerator.h"
#include "Buildables/FGBuildableGeneratorGeoThermal.h"
#include "Buildables/FGBuildableHubTerminal.h"
#include "Buildables/FGBuildableManufacturer.h"
#include "Buildables/FGBuildablePipeBase.h"
#include "Buildables/FGBuildablePipeHyper.h"
#include "Buildables/FGBuildablePipeHyperAttachment.h"
#include "Buildables/FGBuildablePole.h"
#include "Buildables/FGBuildablePoleStackable.h"
#include "Buildables/FGBuildableRailroadSwitchControl.h"
#include "Buildables/FGBuildableRailroadTrack.h"
#include "Buildables/FGBuildableResourceExtractor.h"
#include "Buildables/FGBuildableResourceExtractorBase.h"
#include "Buildables/FGBuildableSpaceElevator.h"
#include "Buildables/FGBuildableTradingPost.h"
#include "Buildables/FGBuildableWire.h"
#include "Buildables/FGPipeHyperStart.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "EngineUtils.h"
#include "FGBuildableBeam.h"
#include "FGBuildablePipelineFlowIndicator.h"
#include "FGBuildableSubsystem.h"
#include "FGLightweightBuildableSubsystem.h"
#include "FGRecipe.h"
#include "FGSplineBuildableInterface.h"
#include "InstanceData.h"
#include "Net/NetPushModelHelpers.h"
#include "Resources/FGBuildingDescriptor.h"

namespace AreaActionsBuildings
{
	namespace
	{
		// Places closer than this are the same place (cm, degrees)
		constexpr double SameDistance = 1.0;
		constexpr double SameDegrees = 0.1;
		constexpr double CellSize = 50.0;

		FIntVector Cell(const FVector& At)
		{
			return FIntVector(FMath::FloorToInt32(At.X / CellSize), FMath::FloorToInt32(At.Y / CellSize), FMath::FloorToInt32(At.Z / CellSize));
		}

		// Half metres, as the original's RoundTo0HalfOr1
		double RoundHalf(double Value)
		{
			return FMath::RoundHalfFromZero(Value * 2.0) / 2.0;
		}

		// The buildings others keep as parts of their own and make themselves: a HUB's terminal, bench, storage, burners, locker ...,
		// a Blueprint Designer's storage (the copy makes it with the designer, MakeDesignerStorage). From the members the game saves and replicates: a part's
		// parent pointer is neither, only game code sets it
		TSet<const AActor*> PartsOfOthers(UWorld* World)
		{
			TSet<const AActor*> Out;
			for (TActorIterator<AFGBuildableTradingPost> It(World); It; ++It)
			{
				Out.Append({ It->mStorage.Get(), It->mHubTerminal.Get(), It->mWorkBench.Get(), It->mLocker.Get(), It->mPioneerPotty.Get(), It->mCalendar.Get(), It->mMiniGame.Get() });
				for (const AFGBuildableGenerator* Each : It->mGenerators)
				{
					Out.Add(Each);
				}
			}
			// Private to the designer, read as the game saves it
			static const FObjectPropertyBase* DesignerStorage = FindFProperty<FObjectPropertyBase>(AFGBuildableBlueprintDesigner::StaticClass(), TEXT("mStorage"));
			for (TActorIterator<AFGBuildableBlueprintDesigner> It(World); DesignerStorage && It; ++It)
			{
				Out.Add(Cast<AActor>(DesignerStorage->GetObjectPropertyValue_InContainer(*It)));
			}
			return Out;
		}

		void FromLightweight(TSubclassOf<AFGBuildable> Class, int32 Index, const FRuntimeBuildableInstanceData& Data, FSnapshot& Out)
		{
			Out.Class = Class;
			Out.Transform = Data.Transform;
			Out.BuiltWith = Data.BuiltWithRecipe;
			Out.Customization = Data.CustomizationData;
			Out.TypeData = Data.TypeSpecificData;
			Out.LightweightIndex = Index;
			Out.bIgnored = ShouldIgnore(Class);
		}

		const FBuildableBeamLightweightData* BeamData(const FSnapshot& Building)
		{
			return Building.TypeData.IsValid() && Building.TypeData.GetStruct() == FBuildableBeamLightweightData::StaticStruct()
				? static_cast<const FBuildableBeamLightweightData*>(Building.TypeData.GetStructValueRaw()) : nullptr;
		}
	}

	void FromActor(AFGBuildable* Actor, FSnapshot& Out, const TSet<const AActor*>& Parts)
	{
		Out.Class = Actor->GetClass();
		Out.Transform = Actor->GetActorTransform();
		Out.BuiltWith = Actor->GetBuiltWithRecipe();
		Out.Customization = Actor->GetCustomizationData_Native();
		Out.Actor = Actor;
		if (IsLightweightClass(Out.Class))
		{
			// One in a Blueprint Designer is an actor, its copy outside is not
			Out.TypeData = Actor->GetLightweightTypeSpecificData();
		}
		// A part of an ignored building is ignored with it (the HUB's bench, storage and burners are buildings of their own), and so is a
		// part its building makes itself (a copied Blueprint Designer makes its own storage)
		const AActor* Parent = Actor->GetParentBuildableActor();
		Out.bIgnored = ShouldIgnore(Out.Class) || (Parent && ShouldIgnore(Parent->GetClass())) || Parts.Contains(Actor);
		if (const AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(Actor))
		{
			Out.MachineRecipe = Machine->GetCurrentRecipe();
		}
		if (const AFGBuildableSplitterSmart* Splitter = Cast<AFGBuildableSplitterSmart>(Actor))
		{
			Out.SortRules = Splitter->GetSortRules();
		}
	}

	bool IsSingleInstance(const UClass* Class)
	{
		// The game allows one of each; its Build Gun refuses a second, a spawned copy would not be refused
		return Class && (Class->IsChildOf<AFGBuildableTradingPost>() || Class->IsChildOf<AFGBuildableHubTerminal>() || Class->IsChildOf<AFGBuildableSpaceElevator>());
	}

	bool IsLimited(const UClass* Class)
	{
		return IsSingleInstance(Class) || (Class && (Class->IsChildOf<AFGBuildableResourceExtractorBase>() || Class->IsChildOf<AFGBuildableGeneratorGeoThermal>()));
	}

	bool ShouldIgnore(const UClass* Class)
	{
		return IsLimited(Class) || (Class && Class->IsChildOf<AFGBuildablePipelineFlowIndicator>());
	}

	bool IsOutOfFrame(const UClass* Class)
	{
		static const UClass* const Skipped[] = { AFGBuildableConveyorBase::StaticClass(), AFGBuildableWire::StaticClass(), AFGBuildableRailroadTrack::StaticClass(),
			AFGBuildableRailroadSwitchControl::StaticClass(), AFGBuildablePole::StaticClass(), AFGBuildablePipeBase::StaticClass(), AFGBuildablePipeHyper::StaticClass(),
			AFGBuildablePoleStackable::StaticClass(), AFGPipeHyperStart::StaticClass(), AFGBuildableResourceExtractor::StaticClass(),
			AFGBuildablePipeHyperAttachment::StaticClass() };
		for (const UClass* Each : Skipped)
		{
			if (Class && Class->IsChildOf(Each))
			{
				return true;
			}
		}
		return ShouldIgnore(Class);
	}

	bool IsLightweightClass(const UClass* Class)
	{
		const AFGBuildable* Default = Class ? Class->GetDefaultObject<AFGBuildable>() : nullptr;
		return Default && Default->ManagedByLightweightBuildableSubsystem() && Default->GetLightweightInstanceData();
	}

	bool GetLocalBox(const FSnapshot& Building, FBox& Out)
	{
		if (const AFGBuildable* Actor = Building.Actor.Get())
		{
			return AAreaActionsEquipment::GetLocalBox(Actor, Out);
		}
		Out.Init();
		const AFGBuildable* Default = Building.Class ? Building.Class->GetDefaultObject<AFGBuildable>() : nullptr;
		if (!Default)
		{
			return false;
		}
		if (const FBuildableBeamLightweightData* Beam = BeamData(Building); Beam && Default->IsA<AFGBuildableBeam>())
		{
			// A beam's box grows with its length; the class default has none
			TArray<FFGClearanceData> Clearance;
			static_cast<const AFGBuildableBeam*>(Default)->GetBeamClearanceData(Clearance, Beam->BeamLength);
			for (const FFGClearanceData& Each : Clearance)
			{
				Out += Each.ClearanceBox.TransformBy(Each.RelativeTransform);
			}
			if (Out.IsValid)
			{
				return true;
			}
		}
		Out = Default->GetCombinedClearanceBox();
		if (Out.IsValid)
		{
			return true;
		}
		if (const UAbstractInstanceDataObject* Data = Default->GetLightweightInstanceData())
		{
			for (const FInstanceData& Instance : Data->GetInstanceData())
			{
				if (Instance.StaticMesh)
				{
					Out += Instance.StaticMesh->GetBoundingBox().TransformBy(Instance.RelativeTransform);
				}
			}
		}
		return Out.IsValid != 0;
	}

	UClass* ClassFromHit(UWorld* World, const FHitResult& Hit)
	{
		if (const AFGBuildable* Actor = Cast<AFGBuildable>(Hit.GetActor()))
		{
			return Actor->GetClass();
		}
		AAbstractInstanceManager* Manager = AAbstractInstanceManager::GetInstanceManager(World);
		FInstanceHandle Handle;
		if (!Manager || !Manager->ResolveHit(Hit, Handle))
		{
			return nullptr;
		}
		if (const AFGBuildable* Owner = Cast<AFGBuildable>(AAbstractInstanceManager::GetOwnerByHandle(Handle)))
		{
			return Owner->GetClass();
		}
		FLightweightBuildableInstanceRef Ref;
		return AFGLightweightBuildableSubsystem::ResolveLightweightInstance(Handle, Ref) ? Ref.GetBuildableClass().Get() : nullptr;
	}

	bool FromHit(UWorld* World, const FHitResult& Hit, FSnapshot& Out)
	{
		if (AFGBuildable* Actor = Cast<AFGBuildable>(Hit.GetActor()))
		{
			FromActor(Actor, Out, PartsOfOthers(World));
			return true;
		}
		AAbstractInstanceManager* Manager = AAbstractInstanceManager::GetInstanceManager(World);
		FInstanceHandle Handle;
		if (!Manager || !Manager->ResolveHit(Hit, Handle))
		{
			return false;
		}
		if (AFGBuildable* Owner = Cast<AFGBuildable>(AAbstractInstanceManager::GetOwnerByHandle(Handle)))
		{
			FromActor(Owner, Out, PartsOfOthers(World));
			return true;
		}
		FLightweightBuildableInstanceRef Ref;
		if (!AFGLightweightBuildableSubsystem::ResolveLightweightInstance(Handle, Ref) || !Ref.GetBuildableClass())
		{
			return false;
		}
		Out = FSnapshot();
		Out.Class = Ref.GetBuildableClass();
		Out.Transform = Ref.GetBuildableTransform();
		Out.BuiltWith = Ref.GetBuiltWithRecipe();
		if (const FFGDynamicStruct* TypeData = Ref.GetTypeSpecificData())
		{
			Out.TypeData = *TypeData;
		}
		if (const FFactoryCustomizationData* Customization = Ref.GetCustomizationData())
		{
			Out.Customization = *Customization;
		}
		Out.bIgnored = ShouldIgnore(Out.Class);
		return true;
	}

	void GetCorners(const FSnapshot& Building, TArray<FVector>& Out)
	{
		Out.Reset();
		FBox Box;
		if (!GetLocalBox(Building, Box))
		{
			return;
		}
		const FVector Center = Box.GetCenter();
		const FVector Extent = Box.GetExtent();
		for (int32 Index = 0; Index < 8; ++Index)
		{
			const int32 Gray = Index ^ (Index >> 1);
			const FVector Sign((Gray & 1) ? -1.0 : 1.0, (Gray & 2) ? -1.0 : 1.0, (Gray & 4) ? -1.0 : 1.0);
			Out.Add(Building.Transform.TransformPosition(Center + Extent * Sign));
		}
	}

	bool FCollector::Step(UWorld* World, const FAreaActionsArea& Area, TArray<FSnapshot>& Out, double EndTime)
	{
		int32 Seen = 0;
		auto TimeUp = [&Seen, EndTime]() { return (++Seen & 255) == 0 && FPlatformTime::Seconds() > EndTime; };
		if (!bActorsDone)
		{
			AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(World);
			// shortcut: a cursor over the live list (as the simple actions); a building removed meanwhile can hide one entry
			static const TArray<AFGBuildable*> None;
			const TArray<AFGBuildable*>& All = Buildables ? Buildables->GetAllBuildablesRef() : None;
			// Read again in every slice: nothing of it is kept over frames
			const TSet<const AActor*> Parts = PartsOfOthers(World);
			while (ActorCursor < All.Num())
			{
				AFGBuildable* Actor = All[ActorCursor++];
				if (IsValid(Actor) && !Actor->GetIsLightweightTemporary() && Area.Contains(Actor->GetActorLocation()))
				{
					FromActor(Actor, Out.AddDefaulted_GetRef(), Parts);
				}
				if (TimeUp())
				{
					return false;
				}
			}
			bActorsDone = true;
		}
		AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World);
		if (!Lightweights)
		{
			return true;
		}
		const TMap<TSubclassOf<AFGBuildable>, TArray<FRuntimeBuildableInstanceData>>& Instances = Lightweights->GetAllLightweightBuildableInstances();
		if (!bClassesRead)
		{
			Instances.GetKeys(Classes);
			bClassesRead = true;
		}
		while (ClassCursor < Classes.Num())
		{
			const TArray<FRuntimeBuildableInstanceData>* Array = Instances.Find(Classes[ClassCursor]);
			while (Array && IndexCursor < Array->Num())
			{
				const int32 Index = IndexCursor++;
				const FRuntimeBuildableInstanceData& Data = (*Array)[Index];
				if (Data.IsValid() && Area.Contains(Data.Transform.GetLocation()))
				{
					FromLightweight(Classes[ClassCursor], Index, Data, Out.AddDefaulted_GetRef());
				}
				if (TimeUp())
				{
					return false;
				}
			}
			++ClassCursor;
			IndexCursor = 0;
		}
		return true;
	}

	void CollectAll(UWorld* World, const FAreaActionsArea& Area, TArray<FSnapshot>& Out)
	{
		FCollector Collector;
		while (!Collector.Step(World, Area, Out, TNumericLimits<double>::Max()))
		{
		}
	}

	void GetHeights(UWorld* World, const FSnapshot& Building, double& Low, double& High)
	{
		Low = High = Building.Transform.GetLocation().Z;
		auto Add = [&Low, &High](double Z)
		{
			Low = FMath::Min(Low, Z);
			High = FMath::Max(High, Z);
		};
		TArray<FVector> Corners;
		GetCorners(Building, Corners);
		for (const FVector& Corner : Corners)
		{
			Add(Corner.Z);
		}
		if (Corners.IsEmpty())
		{
			TArray<TPair<UStaticMesh*, FTransform>> Meshes;
			GetMeshes(World, Building, Meshes);
			for (const TPair<UStaticMesh*, FTransform>& Mesh : Meshes)
			{
				const FBox Box = Mesh.Key->GetBoundingBox().TransformBy(Mesh.Value * Building.Transform);
				Add(Box.Min.Z);
				Add(Box.Max.Z);
			}
		}
	}

	bool FHeights::Step(UWorld* World, double EndTime)
	{
		while (true)
		{
			while (Cursor < Found.Num())
			{
				const FSnapshot& Building = Found[Cursor++];
				// Not an actor dismantled since it was found
				if (Building.LightweightIndex != INDEX_NONE || Building.Actor.IsValid())
				{
					double Bottom, Top;
					GetHeights(World, Building, Bottom, Top);
					Low = FMath::Min(Low, Bottom);
					High = FMath::Max(High, Top);
					++Buildings;
				}
				if ((Cursor & 15) == 0 && FPlatformTime::Seconds() > EndTime)
				{
					return false;
				}
			}
			if (bCollected)
			{
				return true;
			}
			Found.Reset();
			Cursor = 0;
			bCollected = Collector.Step(World, Area, Found, EndTime);
			if (!bCollected)
			{
				return false;
			}
		}
	}

	bool FFrameBuilder::Step(const TArray<FSnapshot>& Buildings, double EndTime)
	{
		int32 Seen = 0;
		auto TimeUp = [&Seen, EndTime]() { return (++Seen & 63) == 0 && FPlatformTime::Seconds() > EndTime; };
		auto Corner = [](const FSnapshot& Building, const FBox& Box, int32 Index)
		{
			return Building.Transform.TransformPosition(FVector(Index & 1 ? Box.Max.X : Box.Min.X, Index & 2 ? Box.Max.Y : Box.Min.Y, Index & 4 ? Box.Max.Z : Box.Min.Z));
		};
		if (!bFrameChecked)
		{
			bFrameChecked = true;
			bOnlyOutOfFrame = !Buildings.ContainsByPredicate([](const FSnapshot& Building) { return !Building.bIgnored && !IsOutOfFrame(Building.Class); });
		}
		auto InFrame = [this](const FSnapshot& Building) { return !Building.bIgnored && (bOnlyOutOfFrame || !IsOutOfFrame(Building.Class)); };
		if (!bBoxesDone)
		{
			// The middle of the places (the original's AreaCenter), every building counted; the lowest and highest corner and the most common
			// rotation of the buildings the copy takes, first counted wins a tie
			while (Cursor < Buildings.Num())
			{
				const FSnapshot& Building = Buildings[Cursor++];
				Places += FVector2D(Building.Transform.GetLocation());
				FBox& Box = Boxes.Add_GetRef(FBox(ForceInit));
				const bool bCounts = InFrame(Building);
				if (bCounts && GetLocalBox(Building, Box))
				{
					for (int32 Index = 0; Index < 8; ++Index)
					{
						const double Z = Corner(Building, Box, Index).Z;
						MinZ = FMath::Min(MinZ, Z);
						MaxZ = FMath::Max(MaxZ, Z);
					}
				}
				else
				{
					Box.Init();
				}
				if (bCounts)
				{
					++Yaws.FindOrAdd(FMath::RoundToInt64(Building.Transform.Rotator().Yaw * 100.0));
				}
				if (TimeUp())
				{
					return false;
				}
			}
			bBoxesDone = true;
			Cursor = 0;
			if (Buildings.IsEmpty())
			{
				return true;
			}
			if (MinZ > MaxZ)
			{
				for (const FSnapshot& Building : Buildings)
				{
					MinZ = FMath::Min(MinZ, Building.Transform.GetLocation().Z);
					MaxZ = FMath::Max(MaxZ, Building.Transform.GetLocation().Z);
				}
			}
			int32 Best = 0;
			for (const TPair<int64, int32>& Entry : Yaws)
			{
				if (Entry.Value > Best)
				{
					Best = Entry.Value;
					Frame.Yaw = FMath::Fmod(Entry.Key / 100.0, 90.0);
				}
			}
			Frame.Position = FVector(Places.GetCenter(), MinZ);
			Frame.MaxZ = MaxZ;
		}
		// The pattern's size along the area's axes (Fill)
		const FRotator Axes(0.0, Frame.Yaw, 0.0);
		while (Cursor < Buildings.Num())
		{
			const int32 Building = Cursor++;
			if (Boxes[Building].IsValid)
			{
				for (int32 Index = 0; Index < 8; ++Index)
				{
					Extent += FVector2D(Axes.UnrotateVector(Corner(Buildings[Building], Boxes[Building], Index) - Frame.Position));
				}
			}
			if (TimeUp())
			{
				return false;
			}
		}
		if (Extent.bIsValid)
		{
			Frame.Width = Extent.Max.X - Extent.Min.X;
			Frame.PatternSize = FVector(RoundHalf((Extent.Max.X - Extent.Min.X) / 100.0), RoundHalf((Extent.Max.Y - Extent.Min.Y) / 100.0), RoundHalf((MaxZ - MinZ) / 100.0)) * 100.0;
		}
		return true;
	}

	void FillSteps(int32 Amount, TArray<int32>& Out)
	{
		Out.Reset();
		// The original's AutoForExclusiveEnd(0, Amount): 0 .. Amount-1 up, Amount+1 .. 0 down
		const int32 First = Amount > 0 ? 0 : Amount + 1;
		const int32 Last = Amount > 0 ? Amount - 1 : 0;
		for (int32 Step = First; Step <= Last; ++Step)
		{
			Out.Add(Step);
		}
	}

	void Plan(const TArray<FSnapshot>& Buildings, const FFrame& Frame, const FAreaActionsPlacement& Placement, int64 Limit, TArray<FPlanned>& Out)
	{
		Out.Reset();
		const FQuat Axes(FRotator(0.0, Frame.Yaw, 0.0));
		auto Add = [&Out, Limit](int32 Source, const FTransform& Transform, const FQuat& Turn, int32 Cell)
		{
			if (Out.Num() <= Limit)
			{
				Out.Add({ Source, Transform, Turn, Cell });
			}
		};
		// The buildings to copy, found once: Fill's loops below must not walk the ignored ones (belts, pipes) again for every cell, and
		// with nothing to copy no copy would ever reach the limit that ends them
		TArray<int32> Sources;
		for (int32 Index = 0; Index < Buildings.Num(); ++Index)
		{
			if (!Buildings[Index].bIgnored)
			{
				Sources.Add(Index);
			}
		}
		if (Sources.IsEmpty())
		{
			return;
		}
		if (!Placement.bFill)
		{
			const FVector Pivot = Frame.Position + Placement.RotationCenter;
			const FVector Move = Axes.RotateVector(Placement.Delta);
			const FQuat Turn(FRotator(0.0, Placement.Yaw, 0.0));
			for (const int32 Index : Sources)
			{
				const FSnapshot& Building = Buildings[Index];
				FTransform Copy = Building.Transform;
				Copy.SetLocation(Pivot + Move + Turn.RotateVector(Building.Transform.GetLocation() - Pivot));
				// A belt's actor never turns, the points of its spline do (ApplyShape)
				if (!Building.Wiring || !Building.Wiring->bSpline)
				{
					Copy.SetRotation(Turn * Building.Transform.GetRotation());
				}
				Add(Index, Copy, Turn, 0);
			}
			return;
		}
		TArray<int32> StepsX, StepsY, StepsZ;
		FillSteps(Placement.Amount.X, StepsX);
		FillSteps(Placement.Amount.Y, StepsY);
		FillSteps(Placement.Amount.Z, StepsZ);
		// A count of 0 asks for nothing; without this the two other loops would still run in full around an empty one
		if (StepsX.IsEmpty() || StepsY.IsEmpty() || StepsZ.IsEmpty())
		{
			return;
		}
		const FVector Pitch = Frame.PatternSize + Placement.Border;
		int32 Cell = 0;
		for (const int32 X : StepsX)
		{
			for (const int32 Y : StepsY)
			{
				for (const int32 Z : StepsZ)
				{
					if (X == 0 && Y == 0 && Z == 0)
					{
						continue;
					}
					FVector Offset = Pitch * FVector(X, Y, Z);
					Offset.Z += FMath::Abs(X) * Placement.Ramp.X + FMath::Abs(Y) * Placement.Ramp.Y;
					const FVector Move = Axes.RotateVector(Offset);
					++Cell;
					for (const int32 Index : Sources)
					{
						FTransform Copy = Buildings[Index].Transform;
						Copy.AddToTranslation(Move);
						Add(Index, Copy, FQuat::Identity, Cell);
					}
					if (Out.Num() > Limit)
					{
						return;
					}
				}
			}
		}
	}

	void DropDuplicates(UWorld* World, const TArray<FSnapshot>& Buildings, const TArray<FPlanned>& Planned, TArray<FPlanned>& Out, FBuilt* Standing)
	{
		FDuplicates().Step(World, Buildings, Planned, Out, Standing, MAX_dbl);
	}

	bool FDuplicates::Step(UWorld* World, const TArray<FSnapshot>& Buildings, const TArray<FPlanned>& Planned, TArray<FPlanned>& Out, FBuilt* Standing, double EndTime)
	{
		if (!bRead)
		{
			Out.Reset();
		}
		if (Planned.IsEmpty())
		{
			return true;
		}
		auto PlaceOf = [&Buildings](const FPlanned& Copy)
		{
			FPlace Place{ Copy.Transform };
			const FSnapshot& Source = Buildings[Copy.Source];
			for (int32 End = 0; End < 2 && Source.Wiring && Source.Wiring->bConnector; ++End)
			{
				Place.Ends[End] = Copy.Transform.GetLocation() + Copy.Turn.RotateVector(Source.Wiring->Ends[End] - Source.Transform.GetLocation());
			}
			Place.Twin = FBuilt::Key(Copy.Cell, Copy.Source);
			return Place;
		};
		// Only the standing buildings of the copied classes near the copies count: a whole save of foundations is not read into the map
		TSet<UClass*> Classes;
		FBox Near(ForceInit);
		for (int32 Each = 0; !bRead && Each < Planned.Num(); ++Each)
		{
			Classes.Add(Buildings[Planned[Each].Source].Class);
			Near += Planned[Each].Transform.GetLocation();
		}
		Near = Near.ExpandBy(2.0 * CellSize);
		// A connector is looked up by the middle of its ends: a wire's two plugs may come in either order
		auto At = [](const UClass* Class, const FPlace& Place) { return IsConnector(Class) ? (Place.Ends[0] + Place.Ends[1]) / 2.0 : Place.Transform.GetLocation(); };
		auto Add = [this, &At](const UClass* Class, const FPlace& Place)
		{
			Places.FindOrAdd(Class).Add(Cell(At(Class, Place)), Place);
		};
		auto IsSame = [](const UClass* Class, const FPlace& A, const FPlace& B)
		{
			if (IsConnector(Class))
			{
				return (FVector::Dist(A.Ends[0], B.Ends[0]) <= SameDistance && FVector::Dist(A.Ends[1], B.Ends[1]) <= SameDistance)
					|| (Class->IsChildOf<AFGBuildableWire>() && FVector::Dist(A.Ends[0], B.Ends[1]) <= SameDistance && FVector::Dist(A.Ends[1], B.Ends[0]) <= SameDistance);
			}
			return FVector::Dist(A.Transform.GetLocation(), B.Transform.GetLocation()) <= SameDistance
				&& FMath::RadiansToDegrees(A.Transform.GetRotation().AngularDistance(B.Transform.GetRotation())) <= SameDegrees;
		};
		auto FindSame = [this, &At, &IsSame](const UClass* Class, const FPlace& Place) -> const FPlace*
		{
			const TMultiMap<FIntVector, FPlace>* OfClass = Places.Find(Class);
			if (!OfClass)
			{
				return nullptr;
			}
			const FIntVector Center = Cell(At(Class, Place));
			TArray<const FPlace*> Found;
			for (int32 X = -1; X <= 1; ++X)
			{
				for (int32 Y = -1; Y <= 1; ++Y)
				{
					for (int32 Z = -1; Z <= 1; ++Z)
					{
						Found.Reset();
						OfClass->MultiFindPointer(Center + FIntVector(X, Y, Z), Found);
						for (const FPlace* Other : Found)
						{
							if (IsSame(Class, *Other, Place))
							{
								return Other;
							}
						}
					}
				}
			}
			return nullptr;
		};
		if (AFGBuildableSubsystem* Buildables = bRead ? nullptr : AFGBuildableSubsystem::Get(World))
		{
			for (AFGBuildable* Actor : Buildables->GetAllBuildablesRef())
			{
				// One taken down stays for its effect, the Space Elevator for seconds
				if (IsValid(Actor) && !Actor->GetIsDismantled() && Classes.Contains(Actor->GetClass()) && Near.IsInsideOrOn(Actor->GetActorLocation()))
				{
					FPlace Place{ Actor->GetActorTransform() };
					Place.Actor = Actor;
					GetEnds(Actor, Place.Ends);
					Add(Actor->GetClass(), Place);
				}
			}
		}
		if (AFGLightweightBuildableSubsystem* Lightweights = bRead ? nullptr : AFGLightweightBuildableSubsystem::Get(World))
		{
			for (const TPair<TSubclassOf<AFGBuildable>, TArray<FRuntimeBuildableInstanceData>>& Entry : Lightweights->GetAllLightweightBuildableInstances())
			{
				if (!Classes.Contains(Entry.Key.Get()))
				{
					continue;
				}
				for (const FRuntimeBuildableInstanceData& Data : Entry.Value)
				{
					if (Data.IsValid() && Near.IsInsideOrOn(Data.Transform.GetLocation()))
					{
						Add(Entry.Key.Get(), FPlace{ Data.Transform });
					}
				}
			}
		}
		bRead = true;
		while (Cursor < Planned.Num())
		{
			const FPlanned& Copy = Planned[Cursor++];
			UClass* Class = Buildings[Copy.Source].Class;
			const FPlace Place = PlaceOf(Copy);
			const FPlace* Same = FindSame(Class, Place);
			if (!Same)
			{
				if (!bStandingOnly)
				{
					Add(Class, Place);
				}
				Out.Add(Copy);
			}
			else if (Standing && Same->Actor.IsValid())
			{
				Standing->Actors.Add(Place.Twin, Same->Actor);
			}
			else if (Standing && !bStandingOnly && Buildings[Copy.Source].Wiring)
			{
				Standing->Twins.Add(Place.Twin, Same->Twin);
			}
			if ((Cursor & 63) == 0 && Cursor < Planned.Num() && FPlatformTime::Seconds() > EndTime)
			{
				return false;
			}
		}
		return true;
	}

	TSubclassOf<UFGRecipe> GetRecipe(UWorld* World, const FSnapshot& Building)
	{
		if (Building.BuiltWith)
		{
			return Building.BuiltWith;
		}
		AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World);
		return Lightweights ? Lightweights->GetBuiltWithRecipeForBuildableClass(Building.Class) : nullptr;
	}

	void AddCost(UWorld* World, const FSnapshot& Building, FItemCounts& InOut)
	{
		const TSubclassOf<UFGRecipe> Recipe = GetRecipe(World, Building);
		if (!Recipe)
		{
			return;
		}
		// A belt, pipe, track, wire, ladder or floor hole costs by its size, as it was charged and is refunded
		if (Building.Wiring && (Building.Wiring->bConnector || !Building.Wiring->Cost.IsEmpty()))
		{
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Building.Wiring->Cost)
			{
				InOut.FindOrAdd(Entry.Key) += Entry.Value;
			}
			return;
		}
		int32 Times = 1;
		if (const FBuildableBeamLightweightData* Beam = BeamData(Building))
		{
			if (const AFGBuildableBeam* Default = Cast<AFGBuildableBeam>(Building.Class->GetDefaultObject()))
			{
				Times = FMath::Max(1, Default->GetDismantleReturnsMultiplierForBeam(Beam->BeamLength));
			}
		}
		for (const FItemAmount& Ingredient : UFGRecipe::GetIngredients(World, Recipe))
		{
			InOut.FindOrAdd(Ingredient.ItemClass) += Ingredient.Amount * Times;
		}
		// The storage the copy builds with a Blueprint Designer (MakeDesignerStorage), as the game's hologram charges it with the designer
		if (const AFGBuildableBlueprintDesigner* Designer = Cast<AFGBuildableBlueprintDesigner>(Building.Class->GetDefaultObject()); Designer && Designer->mDefaultStorageRecipe)
		{
			for (const FItemAmount& Ingredient : UFGRecipe::GetIngredients(World, Designer->mDefaultStorageRecipe))
			{
				InOut.FindOrAdd(Ingredient.ItemClass) += Ingredient.Amount;
			}
		}
	}

	bool Spawn(UWorld* World, const FSnapshot& Building, const FTransform& Transform, const FPlanned* Copy, FBuilt* Built)
	{
		const TSubclassOf<UFGRecipe> Recipe = GetRecipe(World, Building);
		AFGBuildableBlueprintDesigner* Inside = Copy && Built && Built->Designer ? Built->Designer(Copy->Source) : nullptr;
		if (!Inside && IsLightweightClass(Building.Class))
		{
			AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World);
			if (!Lightweights || !Recipe)
			{
				return false;
			}
			FRuntimeBuildableInstanceData Data;
			Data.Transform = Transform;
			Data.CustomizationData = Building.Customization;
			Data.BuiltWithRecipe = Recipe;
			Data.TypeSpecificData = Building.TypeData;
			return Lightweights->AddFromBuildableInstanceData(Building.Class, Data) != INDEX_NONE;
		}
		AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(World);
		AFGBuildable* Actor = Buildables ? Buildables->BeginSpawnBuildable(Building.Class, Transform) : nullptr;
		if (!Actor)
		{
			return false;
		}
		Actor->SetBuiltWithRecipe(Recipe);
		Actor->SetCustomizationData_Native(Building.Customization);
		if (Inside)
		{
			// As the game does it, before the BeginPlay: there the building learns that it stays an actor
			Actor->SetInsideBlueprintDesigner(Inside);
			Inside->OnBuildableConstructedInsideDesigner(Actor);
		}
		if (Copy && Built && Built->Configure)
		{
			Built->Configure(Actor, Copy->Source);
		}
		if (Building.Wiring && Copy && Built)
		{
			ApplyShape(Actor, *Building.Wiring, Copy->Turn);
			FinishLinked(Actor, Transform, Building, *Copy, *Built);
		}
		else
		{
			Actor->FinishSpawning(Transform);
		}
		// Refused by the game or by its links: nothing is paid for it
		if (!IsValid(Actor))
		{
			return false;
		}
		if (AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(Actor); Machine && Building.MachineRecipe)
		{
			Machine->SetRecipe(Building.MachineRecipe);
		}
		if (AFGBuildableSplitterSmart* Splitter = Cast<AFGBuildableSplitterSmart>(Actor); Splitter && Building.SortRules.Num() > 0)
		{
			Splitter->SetSortRules(Building.SortRules);
		}
		// A designer without its storage would fail where the game reads it: refused, so nothing is paid for it
		if (AFGBuildableBlueprintDesigner* Designer = Cast<AFGBuildableBlueprintDesigner>(Actor); Designer && !MakeDesignerStorage(Designer, Cast<AFGBuildableBlueprintDesigner>(Building.Actor.Get())))
		{
			Designer->Destroy();
			return false;
		}
		if (Copy && Built)
		{
			Built->Actors.Add(FBuilt::Key(Copy->Cell, Copy->Source), Actor);
		}
		return true;
	}

	AFGBuildable* MakeDesignerStorage(AFGBuildableBlueprintDesigner* Designer, const AFGBuildableBlueprintDesigner* Model)
	{
		// Private to the designer; the game saves and replicates it
		static const FObjectPropertyBase* StorageProperty = FindFProperty<FObjectPropertyBase>(AFGBuildableBlueprintDesigner::StaticClass(), TEXT("mStorage"));
		static const FObjectPropertyBase* PlaceProperty = FindFProperty<FObjectPropertyBase>(AFGBuildableBlueprintDesigner::StaticClass(), TEXT("mStorageLocation"));
		AFGBuildableSubsystem* Buildables = Designer ? AFGBuildableSubsystem::Get(Designer->GetWorld()) : nullptr;
		if (!Buildables || !StorageProperty)
		{
			return nullptr;
		}
		if (AFGBuildable* Standing = Cast<AFGBuildable>(StorageProperty->GetObjectPropertyValue_InContainer(Designer)))
		{
			return Standing;
		}
		TSubclassOf<UFGRecipe> Recipe = Designer->mDefaultStorageRecipe;
		UClass* Class = nullptr;
		FTransform Place;
		if (const AFGBuildable* ModelStorage = Model ? Cast<AFGBuildable>(StorageProperty->GetObjectPropertyValue_InContainer(Model)) : nullptr)
		{
			Class = ModelStorage->GetClass();
			Recipe = ModelStorage->GetBuiltWithRecipe() ? ModelStorage->GetBuiltWithRecipe() : Recipe;
			Place = ModelStorage->GetActorTransform().GetRelativeTransform(Model->GetActorTransform()) * Designer->GetActorTransform();
		}
		else if (const USceneComponent* Component = PlaceProperty ? Cast<USceneComponent>(PlaceProperty->GetObjectPropertyValue_InContainer(Designer)) : nullptr; Component && Recipe)
		{
			const TArray<FItemAmount> Products = UFGRecipe::GetProducts(Recipe);
			Class = Products.IsEmpty() ? nullptr : UFGBuildingDescriptor::GetBuildableClass(TSubclassOf<UFGBuildingDescriptor>(Products[0].ItemClass)).Get();
			Place = Component->GetComponentTransform();
		}
		AFGBuildable* Storage = Class && Class->IsChildOf<AFGBuildable>() ? Buildables->BeginSpawnBuildable(Class, Place) : nullptr;
		if (!Storage)
		{
			UE_LOG(LogAreaActionsCpp, Warning, TEXT("%s: no storage made (class %s, recipe %s)"), *Designer->GetName(), *GetNameSafe(Class), *GetNameSafe(Recipe));
			return nullptr;
		}
		Storage->SetBuiltWithRecipe(Recipe);
		Storage->FinishSpawning(Place);
		StorageProperty->SetObjectPropertyValue_InContainer(Designer, Storage);
		UNetPushModelHelpers::MarkPropertyDirty(Designer, TEXT("mStorage"));
		return Storage;
	}

	void GetMeshes(UWorld* World, const FSnapshot& Building, TArray<TPair<UStaticMesh*, FTransform>>& Out)
	{
		Out.Reset();
		auto AddHandle = [&Out, &Building](const FInstanceHandle* Handle)
		{
			const UInstancedStaticMeshComponent* Component = Handle ? Handle->GetInstanceComponent() : nullptr;
			if (Component && Component->GetStaticMesh())
			{
				Out.Emplace(Component->GetStaticMesh(), Handle->GetWorldTransform().GetRelativeTransform(Building.Transform));
			}
		};
		if (const AFGBuildable* Actor = Building.Actor.Get())
		{
			// The game bends a belt's instances in the shader: straight pieces along the spline show its course
			const IFGSplineBuildableInterface* Spline = IsConnector(Building.Class) ? Cast<IFGSplineBuildableInterface>(Actor) : nullptr;
			const USplineComponent* Course = Spline ? Spline->GetSplineComponent() : nullptr;
			if (Course && Spline->GetSplineMesh() && Spline->GetMeshLength() > 1.0f)
			{
				const double Length = Course->GetSplineLength();
				const int32 Pieces = FMath::Clamp(FMath::RoundToInt32(Length / Spline->GetMeshLength()), 1, 200);
				for (int32 Piece = 0; Piece < Pieces; ++Piece)
				{
					const FVector From = Course->GetLocationAtDistanceAlongSpline(Length * Piece / Pieces, ESplineCoordinateSpace::Local);
					const FVector To = Course->GetLocationAtDistanceAlongSpline(Length * (Piece + 1) / Pieces, ESplineCoordinateSpace::Local);
					Out.Emplace(Spline->GetSplineMesh(), FTransform((To - From).Rotation(), From, FVector(FVector::Dist(From, To) / Spline->GetMeshLength(), 1.0, 1.0)));
				}
				return;
			}
			for (const FInstanceHandlePtr& Handle : Actor->GetLightweightInstanceHandles().HandleArray)
			{
				AddHandle(Handle.Get());
			}
			TInlineComponentArray<UStaticMeshComponent*> Meshes(Actor);
			for (const UStaticMeshComponent* Mesh : Meshes)
			{
				if (Mesh && Mesh->GetStaticMesh() && Mesh->IsVisible() && !Mesh->IsA<UInstancedStaticMeshComponent>())
				{
					Out.Emplace(Mesh->GetStaticMesh(), Mesh->GetComponentTransform().GetRelativeTransform(Building.Transform));
				}
			}
			return;
		}
		AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World);
		const FRuntimeBuildableInstanceData* Data = Lightweights ? Lightweights->GetRuntimeDataForBuildableClassAndIndex(Building.Class, Building.LightweightIndex) : nullptr;
		if (Data)
		{
			for (const FInstanceOwnerHandlePtr& Handle : Data->Handles)
			{
				AddHandle(Handle.Get());
			}
		}
	}
}

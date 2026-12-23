#include "AreaActionsConnections.h"
#include "AreaActionsBuildings.h"
#include "AreaActionsLog.h"
#include "Algo/ForEach.h"
#include "Buildables/FGBuildable.h"
#include "Buildables/FGBuildableConveyorBase.h"
#include "Buildables/FGBuildableConveyorLift.h"
#include "Buildables/FGBuildablePassthrough.h"
#include "Buildables/FGBuildablePassthroughBase.h"
#include "Buildables/FGBuildablePipeBase.h"
#include "Buildables/FGBuildablePipelinePump.h"
#include "Buildables/FGBuildablePole.h"
#include "Buildables/FGBuildableRailroadSignal.h"
#include "Buildables/FGBuildableRailroadSwitchControl.h"
#include "Buildables/FGBuildableRailroadTrack.h"
#include "Buildables/FGBuildableSplineSnappedBase.h"
#include "Buildables/FGBuildableTrainPlatform.h"
#include "Buildables/FGBuildableWallPassthrough.h"
#include "Buildables/FGBuildableWire.h"
#include "FGBuildablePolePipe.h"
#include "FGCircuitConnectionComponent.h"
#include "FGFactoryConnectionComponent.h"
#include "FGPipeConnectionComponent.h"
#include "FGRailroadTrackConnectionComponent.h"
#include "FGSplineBuildableInterface.h"
#include "FGTrainPlatformConnection.h"
#include "Buildables/FGBuildableDockingStation.h"
#include "Buildables/FGBuildableElevator.h"
#include "Buildables/FGBuildableElevatorFloorStop.h"
#include "Buildables/FGBuildableLadder.h"
#include "FGElevatorCabin.h"
#include "FGElevatorTypes.h"
#include "FGInventoryComponent.h"
#include "Net/UnrealNetwork.h"
#include "WheeledVehicles/FGVehiclePathNode.h"
#include "WheeledVehicles/FGVehiclePathSegment.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"

namespace AreaActionsBuildings
{
	namespace
	{
		const TCHAR* const SignalLinks[] = { TEXT("mOwningConnection"), TEXT("mGuardedConnections"), TEXT("mObservedConnections") };

		// The saved properties that give a class its shape or its setting as a joint; most are private to the game's classes
		void GetShapeProperties(const UClass* Class, TArray<FName>& Out)
		{
			struct FEntry
			{
				const UClass* Class;
				TArray<FName> Names;
			};
			static const TArray<FEntry> Entries = {
				{ AFGBuildableConveyorLift::StaticClass(), { TEXT("mTopTransform"), TEXT("mIsReversed"), TEXT("mIsBeltUsingInputRotation"), TEXT("mInputMeshDisplayMode"), TEXT("mOutputMeshDisplayMode") } },
				{ AFGBuildablePole::StaticClass(), { TEXT("mHeight"), TEXT("mSelectedPoleVersion") } },
				{ AFGBuildablePolePipe::StaticClass(), { TEXT("mVerticalAngle") } },
				{ AFGBuildablePassthroughBase::StaticClass(), { TEXT("mSnappedBuildingThickness") } },
				{ AFGBuildableWallPassthrough::StaticClass(), { TEXT("mPassthroughDepth") } },
				{ AFGBuildableLadder::StaticClass(), { TEXT("mNumSegments") } },
				{ AFGBuildableElevator::StaticClass(), { TEXT("mHeight") } },
				{ AFGVehiclePathSegment::StaticClass(), { TEXT("mIsLegacyPath") } },
				{ AFGBuildablePipelinePump::StaticClass(), { TEXT("mUserFlowLimit") } },
				{ AFGBuildableRailroadSignal::StaticClass(), { TEXT("mIsBiDirectional"), TEXT("mIsLeftHanded") } },
				{ AFGBuildableRailroadSwitchControl::StaticClass(), { TEXT("mSwitchData") } },
				{ AFGBuildableTrainPlatform::StaticClass(), { TEXT("mIsOrientationReversed") } },
				{ AFGBuildableSplineSnappedBase::StaticClass(), { TEXT("mOffsetAlongConveyor") } } };
			for (const FEntry& Entry : Entries)
			{
				if (Class->IsChildOf(Entry.Class))
				{
					Out.Append(Entry.Names);
				}
			}
		}

		void SaveProperties(const AFGBuildable* Actor, TArray<FSavedProperty>& Out)
		{
			TArray<FName> Names;
			GetShapeProperties(Actor->GetClass(), Names);
			for (const FName Name : Names)
			{
				const FProperty* Property = Actor->GetClass()->FindPropertyByName(Name);
				if (!Property)
				{
					continue;
				}
				FSavedProperty& Saved = Out.AddDefaulted_GetRef();
				Saved.Name = Name;
				FMemoryWriter Writer(Saved.Bytes);
				FObjectAndNameAsStringProxyArchive Archive(Writer, false);
				Property->SerializeItem(FStructuredArchiveFromArchive(Archive).GetSlot(), Property->ContainerPtrToValuePtr<void>(const_cast<AFGBuildable*>(Actor)));
			}
		}

		void LoadProperties(AFGBuildable* Actor, const TArray<FSavedProperty>& Properties)
		{
			for (const FSavedProperty& Saved : Properties)
			{
				if (const FProperty* Property = Actor->GetClass()->FindPropertyByName(Saved.Name))
				{
					FMemoryReader Reader(Saved.Bytes);
					FObjectAndNameAsStringProxyArchive Archive(Reader, true);
					Property->SerializeItem(FStructuredArchiveFromArchive(Archive).GetSlot(), Property->ContainerPtrToValuePtr<void>(Actor));
				}
			}
		}

		const FObjectPropertyBase* PlatformTrackProperty()
		{
			static const FObjectPropertyBase* Property = FindFProperty<FObjectPropertyBase>(AFGBuildableTrainPlatform::StaticClass(), TEXT("mRailroadTrack"));
			return Property;
		}

		// The track a train platform stands on
		AFGBuildableRailroadTrack* TrackOf(const AActor* Platform)
		{
			return Platform && Platform->IsA<AFGBuildableTrainPlatform>() ? Cast<AFGBuildableRailroadTrack>(PlatformTrackProperty()->GetObjectPropertyValue_InContainer(Platform)) : nullptr;
		}

		const FObjectPropertyBase* NodeProperty(const AActor* Actor, FName Name)
		{
			return FindFProperty<FObjectPropertyBase>(Actor->GetClass(), Name);
		}

		void AddNode(TArray<FLink>& Out, const AFGBuildable* Actor, FName Name)
		{
			const FObjectPropertyBase* Property = NodeProperty(Actor, Name);
			if (AActor* Node = Property ? Cast<AActor>(Property->GetObjectPropertyValue_InContainer(Actor)) : nullptr)
			{
				FLink& Link = Out.AddDefaulted_GetRef();
				Link.Kind = ELink::PathNode;
				Link.Own = Name;
				Link.Other = Node;
			}
		}

		template<class T>
		T* FindNamed(const AActor* Actor, FName Name)
		{
			return Actor ? FindObjectFast<T>(const_cast<AActor*>(Actor), Name) : nullptr;
		}

		const FIntProperty* MaxWiresProperty()
		{
			static const FIntProperty* Property = FindFProperty<FIntProperty>(UFGCircuitConnectionComponent::StaticClass(), TEXT("mMaxNumConnectionLinks"));
			return Property;
		}

		int32 GetMaxWires(const UFGCircuitConnectionComponent* Plug)
		{
			return Plug && MaxWiresProperty() ? MaxWiresProperty()->GetPropertyValue_InContainer(Plug) : 0;
		}

		void AddLink(TArray<FLink>& Out, ELink Kind, FName Own, const UActorComponent* Other)
		{
			if (Other && Other->GetOwner())
			{
				FLink& Link = Out.AddDefaulted_GetRef();
				Link.Kind = Kind;
				Link.Own = Own;
				Link.Other = Other->GetOwner();
				Link.OtherName = Other->GetFName();
			}
		}

		// The game keeps the other side of a belt's connection on the server only; a client finds it by its place
		const UFGFactoryConnectionComponent* OtherSide(const UFGFactoryConnectionComponent* Connection)
		{
			if (Connection->GetConnection() || !Connection->IsConnected())
			{
				return Connection->GetConnection();
			}
			TArray<UFGFactoryConnectionComponent*> Near;
			UFGFactoryConnectionComponent::FindAllOverlappingConnections(Near, Connection->GetWorld(), Connection->GetComponentLocation(), 100.0f, EFactoryConnectionDirection::FCD_ANY);
			const UFGFactoryConnectionComponent* Best = nullptr;
			for (const UFGFactoryConnectionComponent* Each : Near)
			{
				if (Each && Each->GetOwner() != Connection->GetOwner() && Each->IsConnected() && (!Best
					|| FVector::DistSquared(Each->GetComponentLocation(), Connection->GetComponentLocation()) < FVector::DistSquared(Best->GetComponentLocation(), Connection->GetComponentLocation())))
				{
					Best = Each;
				}
			}
			return Best;
		}

		void ReadComponentLinks(const AActor* Actor, TArray<FLink>& Out)
		{
			TInlineComponentArray<UFGConnectionComponent*> Connections(Actor);
			for (const UFGConnectionComponent* Each : Connections)
			{
				if (const UFGFactoryConnectionComponent* Belt = Cast<UFGFactoryConnectionComponent>(Each))
				{
					AddLink(Out, ELink::Belt, Each->GetFName(), OtherSide(Belt));
				}
				else if (const UFGPipeConnectionComponentBase* Pipe = Cast<UFGPipeConnectionComponentBase>(Each))
				{
					AddLink(Out, ELink::Pipe, Each->GetFName(), Pipe->GetConnection());
				}
				else if (const UFGRailroadTrackConnectionComponent* Track = Cast<UFGRailroadTrackConnectionComponent>(Each))
				{
					for (const UFGRailroadTrackConnectionComponent* Other : Track->GetConnections())
					{
						AddLink(Out, ELink::Track, Each->GetFName(), Other);
					}
				}
				else if (const UFGTrainPlatformConnection* Platform = Cast<UFGTrainPlatformConnection>(Each))
				{
					AddLink(Out, ELink::Platform, Each->GetFName(), Platform->GetConnectedTo());
				}
			}
		}

		void ReadHoles(const AFGBuildable* Actor, TArray<AFGBuildablePassthrough*> Holes, TArray<FLink>& Out)
		{
			for (AFGBuildablePassthrough* Hole : Holes)
			{
				for (const bool bTop : { true, false })
				{
					const UFGConnectionComponent* Held = !Hole ? nullptr : bTop ? Hole->GetTopSnappedConnection<UFGConnectionComponent>() : Hole->GetBottomSnappedConnection<UFGConnectionComponent>();
					if (Held && Held->GetOwner() == Actor)
					{
						FLink& Link = Out.AddDefaulted_GetRef();
						Link.Kind = ELink::Hole;
						Link.Own = Held->GetFName();
						Link.Other = Hole;
						Link.bTop = bTop;
					}
				}
			}
		}

		bool Join(UFGConnectionComponent* Own, UFGConnectionComponent* Other, ELink Kind)
		{
			if (Kind == ELink::Belt)
			{
				UFGFactoryConnectionComponent* A = Cast<UFGFactoryConnectionComponent>(Own);
				UFGFactoryConnectionComponent* B = Cast<UFGFactoryConnectionComponent>(Other);
				// The game stops on a connection that is taken
				if (A && B && !A->GetConnection() && !B->GetConnection())
				{
					// A belt's own ends have no direction before its BeginPlay, and the game refuses to connect one without
					if (A->GetDirection() == EFactoryConnectionDirection::FCD_ANY)
					{
						A->SetDirection(B->GetCompatibleSnapDirection());
					}
					A->SetConnection(B);
				}
				return A && B && A->GetConnection() == B;
			}
			if (Kind == ELink::Pipe)
			{
				UFGPipeConnectionComponentBase* A = Cast<UFGPipeConnectionComponentBase>(Own);
				UFGPipeConnectionComponentBase* B = Cast<UFGPipeConnectionComponentBase>(Other);
				if (A && B && !A->GetConnection() && !B->GetConnection())
				{
					A->SetConnection(B);
					return true;
				}
				return A && A->GetConnection() == B;
			}
			if (Kind == ELink::Track)
			{
				UFGRailroadTrackConnectionComponent* A = Cast<UFGRailroadTrackConnectionComponent>(Own);
				UFGRailroadTrackConnectionComponent* B = Cast<UFGRailroadTrackConnectionComponent>(Other);
				if (A && B && !A->GetConnections().Contains(B))
				{
					A->AddConnection(B);
				}
				return A && A->GetConnections().Contains(B);
			}
			if (Kind == ELink::Platform)
			{
				UFGTrainPlatformConnection* A = Cast<UFGTrainPlatformConnection>(Own);
				UFGTrainPlatformConnection* B = Cast<UFGTrainPlatformConnection>(Other);
				if (A && B && !A->GetConnectedTo() && !B->GetConnectedTo())
				{
					// Unlike the other kinds this sets one side only
					A->AttachToConnection(B);
					B->AttachToConnection(A);
				}
				return A && A->GetConnectedTo() == B;
			}
			return false;
		}

		// What the game does for an elevator's stops when the elevator begins play, for one that comes after it: the power, the name and
		// icon, and the cabin that waits there
		void SettleStop(AFGBuildableElevator* Elevator, AFGBuildableElevatorFloorStop* Stop, const FElevatorFloorStopInfo& Info)
		{
			Elevator->ConnectFloorStopPower(Stop);
			Elevator->SetNameOfFloorStop(Stop, Info.FloorName);
			Elevator->SetIconForFloorStop(Stop, Info.IconId);
			Elevator->SetIconColorForFloorStop(Stop, Info.IconColor);
			Elevator->SetLastEditedByForFloorStop(Stop, Info.LastEditedBy);
			static const FObjectPropertyBase* Current = FindFProperty<FObjectPropertyBase>(AFGBuildableElevator::StaticClass(), TEXT("mCurrentFloorStop"));
			static const FEnumProperty* State = FindFProperty<FEnumProperty>(AFGBuildableElevator::StaticClass(), TEXT("mElevatorState"));
			EElevatorState* Now = State ? State->ContainerPtrToValuePtr<EElevatorState>(Elevator) : nullptr;
			if (!Now || !Current)
			{
				return;
			}
			// An elevator that waits stands at the height the game keeps for its cabin. One that has no state yet, or was given a stop at
			// another height here, takes the nearest of the stops it has by now; one on its way is left alone
			AFGBuildableElevatorFloorStop* Old = Elevator->GetCurrentFloorStop();
			const float Height = Elevator->GetCurrentHeightOfCabin();
			const bool bWaits = *Now == EElevatorState::EES_IdleAtFloor && (!IsValid(Old) || !FMath::IsNearlyEqual(static_cast<float>(Elevator->GetFloorStopInfoFromFloorStop(Old).Height), Height, 1.0f));
			const FElevatorFloorStopInfo Nearest = Elevator->GetFloorStopInfoNearestHeight(Height, false, EElevatorDirection::EED_Any);
			if ((*Now != EElevatorState::EES_NONE && !bWaits) || !Nearest.FloorStop || Nearest.FloorStop == Old)
			{
				return;
			}
			if (IsValid(Old))
			{
				Old->ElevatorUpdateStateAtThisStop(EElevatorState::EES_NONE);
			}
			Current->SetObjectPropertyValue_InContainer(Elevator, Nearest.FloorStop);
			*Now = EElevatorState::EES_IdleAtFloor;
			UNetPushModelHelpers::MarkPropertyDirty(Elevator, State->GetFName());
			Nearest.FloorStop->ElevatorUpdateStateAtThisStop(EElevatorState::EES_IdleAtFloor);
			if (Elevator->GetElevatorCabin())
			{
				Elevator->GetElevatorCabin()->TeleportToFloorStop(Nearest);
			}
		}
	}

	bool IsConnector(const UClass* Class)
	{
		return Class && (Class->IsChildOf<AFGBuildableConveyorBase>() || Class->IsChildOf<AFGBuildablePipeBase>() || Class->IsChildOf<AFGBuildableRailroadTrack>()
			|| Class->IsChildOf<AFGBuildableWire>() || Class->IsChildOf<AFGVehiclePathSegment>());
	}

	namespace
	{
		// The connections at a connector's ends; none for a wire, which keeps their places itself
		void GetEndComponents(const AFGBuildable* Actor, const UFGConnectionComponent* (&Out)[2])
		{
			if (const AFGBuildableConveyorBase* Belt = Cast<AFGBuildableConveyorBase>(Actor))
			{
				Out[0] = Belt->GetConnection0();
				Out[1] = Belt->GetConnection1();
			}
			else if (const IFGSplineBuildableInterface* Spline = IsConnector(Actor->GetClass()) ? Cast<IFGSplineBuildableInterface>(Actor) : nullptr)
			{
				Out[0] = Spline->GetSplineConnection0();
				Out[1] = Spline->GetSplineConnection1();
			}
		}
	}

	void GetEnds(const AFGBuildable* Actor, FVector (&Out)[2])
	{
		if (const AFGVehiclePathSegment* Path = Cast<AFGVehiclePathSegment>(Actor))
		{
			Out[0] = Path->GetStartNode() ? Path->GetStartNode()->GetActorLocation() : Path->GetActorLocation();
			Out[1] = Path->GetEndNode() ? Path->GetEndNode()->GetActorLocation() : Path->GetActorLocation();
			return;
		}
		const AFGBuildableWire* Wire = Cast<AFGBuildableWire>(Actor);
		const UFGConnectionComponent* Ends[2] = { nullptr, nullptr };
		GetEndComponents(Actor, Ends);
		for (int32 End = 0; End < 2; ++End)
		{
			Out[End] = Wire ? Wire->GetConnectionLocation(End) : Ends[End] ? Ends[End]->GetComponentLocation() : Out[End];
		}
	}

	bool IsPlatformTrack(const AFGBuildable* Actor)
	{
		const AFGBuildableRailroadTrack* Track = Cast<AFGBuildableRailroadTrack>(Actor);
		return Track && Track->GetIsOwnedByPlatform();
	}

	bool IsPart(const AFGBuildable* Actor)
	{
		return IsPlatformTrack(Actor) || (Actor && Actor->IsA<AFGVehiclePathNode>());
	}

	TSharedPtr<FWiring> ReadWiring(AFGBuildable* Actor)
	{
		TSharedRef<FWiring> Out = MakeShared<FWiring>();
		Out->bConnector = IsConnector(Actor->GetClass());
		SaveProperties(Actor, Out->Properties);
		GetEnds(Actor, Out->Ends);
		TArray<FInventoryStack> Cost;
		Actor->GetDismantleRefundReturns(Cost);
		for (const FInventoryStack& Stack : Cost)
		{
			Out->Cost.FindOrAdd(Stack.Item.GetItemClass()) += Stack.NumItems;
		}
		if (Actor->IsA<AFGVehiclePathSegment>())
		{
			Out->bSpline = true;
			if (const FArrayProperty* Points = FindFProperty<FArrayProperty>(Actor->GetClass(), TEXT("mSplinePoints")))
			{
				Out->Spline = *Points->ContainerPtrToValuePtr<TArray<FSplinePointData>>(Actor);
			}
			Out->EndNames[0] = TEXT("mStartNode");
			Out->EndNames[1] = TEXT("mEndNode");
			AddNode(Out->Links, Actor, Out->EndNames[0]);
			AddNode(Out->Links, Actor, Out->EndNames[1]);
			return Out;
		}
		if (const AFGBuildableWire* Wire = Cast<AFGBuildableWire>(Actor))
		{
			for (int32 End = 0; End < 2; ++End)
			{
				Out->EndNames[End] = FName(End == 0 ? TEXT("0") : TEXT("1"));
				AddLink(Out->Links, ELink::Power, Out->EndNames[End], Wire->GetConnection(End));
				if (Wire->GetConnection(End) && !Out->Links.IsEmpty())
				{
					Out->Links.Last().Wires = Wire->GetConnection(End)->GetNumConnections();
				}
			}
			return Out;
		}
		ReadComponentLinks(Actor, Out->Links);
		TInlineComponentArray<UFGCircuitConnectionComponent*> Plugs(Actor);
		for (const UFGCircuitConnectionComponent* Plug : Plugs)
		{
			if (const int32 Most = GetMaxWires(Plug); Most > GetMaxWires(Cast<UFGCircuitConnectionComponent>(Plug->GetArchetype())))
			{
				Out->MaxWires.Add(Plug->GetFName(), Most);
			}
		}
		const UFGConnectionComponent* Ends[2] = { nullptr, nullptr };
		if (const IFGSplineBuildableInterface* Spline = Out->bConnector ? Cast<IFGSplineBuildableInterface>(Actor) : nullptr)
		{
			Out->bSpline = true;
			Out->Spline = Spline->GetSplinePointData();
		}
		GetEndComponents(Actor, Ends);
		for (int32 End = 0; End < 2; ++End)
		{
			if (Ends[End])
			{
				Out->EndNames[End] = Ends[End]->GetFName();
			}
		}
		if (AFGBuildableConveyorLift* Lift = Cast<AFGBuildableConveyorLift>(Actor))
		{
			ReadHoles(Actor, Lift->GetSnappedPassthroughs(), Out->Links);
		}
		else if (AFGBuildablePipeBase* Pipe = Cast<AFGBuildablePipeBase>(Actor))
		{
			ReadHoles(Actor, Pipe->GetSnappedPassthroughs(), Out->Links);
		}
		else if (const AFGBuildableTrainPlatform* Platform = Cast<AFGBuildableTrainPlatform>(Actor))
		{
			if (AFGBuildableRailroadTrack* Track = TrackOf(Platform))
			{
				FLink& Link = Out->Links.AddDefaulted_GetRef();
				Link.Kind = ELink::OwnTrack;
				Link.Other = Track;
			}
		}
		else if (const AFGBuildableRailroadSwitchControl* Switch = Cast<AFGBuildableRailroadSwitchControl>(Actor))
		{
			for (const UFGRailroadTrackConnectionComponent* Turned : Switch->GetControlledConnections())
			{
				AddLink(Out->Links, ELink::Switch, NAME_None, Turned);
			}
		}
		else if (Actor->IsA<AFGBuildableRailroadSignal>())
		{
			for (const TCHAR* Name : SignalLinks)
			{
				const FProperty* Property = Actor->GetClass()->FindPropertyByName(Name);
				if (const FObjectPropertyBase* Single = CastField<FObjectPropertyBase>(Property))
				{
					AddLink(Out->Links, ELink::Signal, Name, Cast<UActorComponent>(Single->GetObjectPropertyValue_InContainer(Actor)));
				}
				else if (const FArrayProperty* Array = CastField<FArrayProperty>(Property))
				{
					FScriptArrayHelper_InContainer Values(Array, Actor);
					for (int32 Index = 0; Index < Values.Num(); ++Index)
					{
						AddLink(Out->Links, ELink::Signal, Name, Cast<UActorComponent>(CastFieldChecked<FObjectPropertyBase>(Array->Inner)->GetObjectPropertyValue(Values.GetRawPtr(Index))));
					}
				}
			}
		}
		else if (const AFGBuildableSplineSnappedBase* Monitor = Cast<AFGBuildableSplineSnappedBase>(Actor); Monitor && Monitor->GetSnappedSplineBuildable())
		{
			FLink& Link = Out->Links.AddDefaulted_GetRef();
			Link.Kind = ELink::Snapped;
			Link.Other = Monitor->GetSnappedSplineBuildable();
		}
		else if (Actor->IsA<AFGBuildableDockingStation>())
		{
			AddNode(Out->Links, Actor, TEXT("mDockingPathNode"));
		}
		else if (AFGBuildableElevatorFloorStop* Stop = Cast<AFGBuildableElevatorFloorStop>(Actor); Stop && Stop->GetOwningElevator())
		{
			FLink& Link = Out->Links.AddDefaulted_GetRef();
			Link.Kind = ELink::Elevator;
			Link.Other = Stop->GetOwningElevator();
			Out->FloorStop = MakeShared<FElevatorFloorStopInfo>(Stop->GetOwningElevator()->GetFloorStopInfoFromFloorStop(Stop));
			// Only its words and colour are kept: nothing holds the actor
			Out->FloorStop->FloorStop = nullptr;
		}
		if (!Out->bConnector && Out->Properties.IsEmpty() && Out->Links.IsEmpty() && Out->MaxWires.IsEmpty())
		{
			return nullptr;
		}
		return Out;
	}

	bool FLinker::Step(const FAreaActionsArea& Area, TArray<FSnapshot>& Buildings, double EndTime)
	{
		int32 Seen = 0;
		auto TimeUp = [&Seen, EndTime]() { return (++Seen & 63) == 0 && FPlatformTime::Seconds() > EndTime; };
		while (IndexCursor < Buildings.Num())
		{
			const int32 Current = IndexCursor++;
			if (const AFGBuildable* Actor = Buildings[Current].Actor.Get())
			{
				Index.Add(Actor, Current);
				AFGBuildableRailroadTrack* Track = Buildings[Current].bIgnored ? nullptr : TrackOf(Actor);
				if (Track)
				{
					PlatformTracks.Add(Track);
					// The platform's place is in the area, its track's need not be
					if (!Buildings.ContainsByPredicate([Track](const FSnapshot& Each) { return Each.Actor == Track; }))
					{
						FromActor(Track, Buildings.AddDefaulted_GetRef());
					}
				}
				SkippedLimited += IsLimited(Actor->GetClass()) ? 1 : 0;
			}
			if (TimeUp())
			{
				return false;
			}
		}
		while (LinkCursor < Buildings.Num())
		{
			FSnapshot& Building = Buildings[LinkCursor++];
			AFGBuildable* Actor = Building.Actor.Get();
			// Taken down since it was found: its shape and links are not known
			Building.bIgnored |= !Actor && Building.LightweightIndex == INDEX_NONE;
			// A platform's track goes with its platform or not at all
			Building.bIgnored |= Actor && IsPlatformTrack(Actor) && !PlatformTracks.Contains(Actor);
			if (Actor && !Building.bIgnored)
			{
				Building.Wiring = ReadWiring(Actor);
				for (int32 Each = 0; Building.Wiring && Each < Building.Wiring->Links.Num(); ++Each)
				{
					FLink& Link = Building.Wiring->Links[Each];
					if (const int32* Found = Index.Find(Link.Other.Get()))
					{
						Link.OtherIndex = *Found;
					}
				}
			}
			if (TimeUp())
			{
				return false;
			}
		}
		auto IsCopied = [&Buildings](int32 Other) { return Other != INDEX_NONE && !Buildings[Other].bIgnored; };
		auto LeadsOut = [&Buildings, &Area, &IsCopied](const FSnapshot& Building)
		{
			for (int32 End = 0; End < 2; ++End)
			{
				bool bJoined = false;
				for (const FLink& Link : Building.Wiring->Links)
				{
					if (Link.Kind == ELink::Hole || Link.Own != Building.Wiring->EndNames[End])
					{
						continue;
					}
					if (IsCopied(Link.OtherIndex))
					{
						bJoined = true;
					}
					else if (Link.Other.IsValid() && !IsConnector(Link.Other->GetClass()))
					{
						return true;
					}
				}
				// A wire needs both its plugs, a belt may end free inside the area
				if (!bJoined && (Building.Class->IsChildOf<AFGBuildableWire>() || !Area.Contains(Building.Wiring->Ends[End])))
				{
					return true;
				}
			}
			return false;
		};
		// A connector left out frees the end of the next one, which may then lead out itself: again until none does
		TArray<int32> Check;
		for (int32 Current = 0; !bLeftOut && Current < Buildings.Num(); ++Current)
		{
			if (!Buildings[Current].bIgnored && Buildings[Current].Wiring && Buildings[Current].Wiring->bConnector && !PlatformTracks.Contains(Buildings[Current].Actor.Get()))
			{
				Check.Add(Current);
			}
		}
		while (!Check.IsEmpty())
		{
			const int32 Current = Check.Pop(EAllowShrinking::No);
			FSnapshot& Building = Buildings[Current];
			if (!Building.bIgnored && LeadsOut(Building))
			{
				Building.bIgnored = true;
				++SkippedConnections;
				for (const FLink& Link : Building.Wiring->Links)
				{
					if (IsCopied(Link.OtherIndex) && Buildings[Link.OtherIndex].Wiring && Buildings[Link.OtherIndex].Wiring->bConnector && !PlatformTracks.Contains(Link.Other.Get()))
					{
						Check.Add(Link.OtherIndex);
					}
				}
			}
		}
		// A signal, a switch or a monitor stands on a track or belt, a floor stop in its elevator: without it there is nothing for the copy to
		// stand on
		TSet<int32> Nodes;
		for (int32 Current = 0; !bLeftOut && Current < Buildings.Num(); ++Current)
		{
			FSnapshot& Building = Buildings[Current];
			for (int32 Each = 0; !Building.bIgnored && Building.Wiring && Each < Building.Wiring->Links.Num(); ++Each)
			{
				if (Building.Wiring->Links[Each].Kind == ELink::PathNode)
				{
					Nodes.Add(Building.Wiring->Links[Each].OtherIndex);
				}
			}
			if (!Building.bIgnored && Building.Wiring && GetPhase(Building) == 4 && !Building.Wiring->bConnector
				&& !Building.Wiring->Links.ContainsByPredicate([&IsCopied](const FLink& Link) { return IsCopied(Link.OtherIndex); }))
			{
				Building.bIgnored = true;
				++SkippedConnections;
			}
		}
		// A node without a path or a station
		for (int32 Current = 0; !bLeftOut && Current < Buildings.Num(); ++Current)
		{
			Buildings[Current].bIgnored |= Buildings[Current].Class->IsChildOf<AFGVehiclePathNode>() && !Nodes.Contains(Current);
		}
		bLeftOut = true;
		// Those from outside the area at a copied building
		while (OutsideCursor < Buildings.Num())
		{
			if (TimeUp())
			{
				return false;
			}
			const FSnapshot& Building = Buildings[OutsideCursor++];
			const AFGBuildable* Actor = Building.Actor.Get();
			if (Building.bIgnored || !Actor)
			{
				continue;
			}
			if (Building.Wiring)
			{
				for (const FLink& Link : Building.Wiring->Links)
				{
					const AActor* Other = Link.OtherIndex == INDEX_NONE ? Link.Other.Get() : nullptr;
					if (Other && IsConnector(Other->GetClass()) && !IsPlatformTrack(Cast<AFGBuildable>(Other)))
					{
						Outside.Add(Other);
					}
				}
			}
			TInlineComponentArray<UFGCircuitConnectionComponent*> Plugs(Actor);
			for (const UFGCircuitConnectionComponent* Plug : Plugs)
			{
				TInlineComponentArray<AFGBuildableWire*> Wires;
				Plug->GetWires(Wires);
				for (const AFGBuildableWire* Wire : Wires)
				{
					if (Wire && !Index.Contains(Wire))
					{
						Outside.Add(Wire);
					}
				}
			}
		}
		SkippedConnections += Outside.Num();
		return true;
	}

	int32 GetPhase(const FSnapshot& Building)
	{
		if (!Building.Wiring)
		{
			return 0;
		}
		if (Building.Class->IsChildOf<AFGBuildableWire>() || Building.Class->IsChildOf<AFGBuildableRailroadSignal>() || Building.Class->IsChildOf<AFGBuildableRailroadSwitchControl>()
			|| Building.Class->IsChildOf<AFGBuildableSplineSnappedBase>() || Building.Class->IsChildOf<AFGBuildableElevatorFloorStop>())
		{
			return 4;
		}
		if (Building.Class->IsChildOf<AFGBuildableRailroadTrack>())
		{
			return 1;
		}
		return Building.Class->IsChildOf<AFGBuildableTrainPlatform>() || Building.Class->IsChildOf<AFGBuildableDockingStation>() ? 2 : Building.Wiring->bConnector ? 3 : 0;
	}

	void ApplyShape(AFGBuildable* Actor, const FWiring& Wiring, const FQuat& Turn)
	{
		LoadProperties(Actor, Wiring.Properties);
		IFGSplineBuildableInterface* Spline = Wiring.bSpline ? Cast<IFGSplineBuildableInterface>(Actor) : nullptr;
		AFGVehiclePathSegment* Path = Cast<AFGVehiclePathSegment>(Actor);
		TArray<FSplinePointData> OfPath;
		if (TArray<FSplinePointData>* Points = Path ? &OfPath : Spline ? Spline->GetMutableSplinePointData() : nullptr)
		{
			*Points = Wiring.Spline;
			// The points are in the actor's space, and the turn is the world's
			const FQuat Own = Actor->GetActorQuat();
			const FQuat Local = Own.Inverse() * Turn * Own;
			for (FSplinePointData& Point : *Points)
			{
				Point.Location = Local.RotateVector(Point.Location);
				Point.ArriveTangent = Local.RotateVector(Point.ArriveTangent);
				Point.LeaveTangent = Local.RotateVector(Point.LeaveTangent);
			}
			if (Path)
			{
				Path->SetSplinePointsAndValidatePath(OfPath);
			}
		}
	}

	void FinishLinked(AFGBuildable* Actor, const FTransform& Transform, const FSnapshot& Source, const FPlanned& Copy, const FBuilt& Built)
	{
		struct FEnd
		{
			const FLink* Link;
			AActor* Other;
		};
		TArray<FEnd> Before, After;
		for (const FLink& Link : Source.Wiring->Links)
		{
			if (AActor* Other = Link.OtherIndex != INDEX_NONE ? Built.Find(Copy.Cell, Link.OtherIndex) : Built.bJoinStanding ? Link.Other.Get() : nullptr)
			{
				(Link.Kind == ELink::Power ? After : Before).Add({ &Link, Other });
			}
		}
		auto Connect = [Actor](const FEnd& End)
		{
			const FLink& Link = *End.Link;
			UFGConnectionComponent* OwnEnd = FindNamed<UFGConnectionComponent>(Actor, Link.Own);
			bool bJoined = false;
			switch (Link.Kind)
			{
			case ELink::Power:
				break;
			case ELink::Signal:
			{
				UObject* Value = FindNamed<UFGConnectionComponent>(End.Other, Link.OtherName);
				const FProperty* Property = Actor->GetClass()->FindPropertyByName(Link.Own);
				if (const FObjectPropertyBase* Single = CastField<FObjectPropertyBase>(Property))
				{
					Single->SetObjectPropertyValue_InContainer(Actor, Value);
				}
				else if (const FArrayProperty* Array = CastField<FArrayProperty>(Property))
				{
					FScriptArrayHelper_InContainer Values(Array, Actor);
					CastFieldChecked<FObjectPropertyBase>(Array->Inner)->SetObjectPropertyValue(Values.GetRawPtr(Values.AddValue()), Value);
				}
				bJoined = Value != nullptr;
				break;
			}
			case ELink::Hole:
				if (AFGBuildablePassthrough* Hole = Cast<AFGBuildablePassthrough>(End.Other))
				{
					Link.bTop ? Hole->SetTopSnappedConnection(OwnEnd) : Hole->SetBottomSnappedConnection(OwnEnd);
					if (const FArrayProperty* Holes = FindFProperty<FArrayProperty>(Actor->GetClass(), TEXT("mSnappedPassthroughs")))
					{
						FScriptArrayHelper_InContainer Values(Holes, Actor);
						CastFieldChecked<FObjectPropertyBase>(Holes->Inner)->SetObjectPropertyValue(Values.GetRawPtr(Values.AddValue()), Hole);
					}
					bJoined = OwnEnd != nullptr;
				}
				break;
			case ELink::Switch:
				if (UFGRailroadTrackConnectionComponent* Turned = FindNamed<UFGRailroadTrackConnectionComponent>(End.Other, Link.OtherName))
				{
					CastChecked<AFGBuildableRailroadSwitchControl>(Actor)->AddControlledConnection(Turned);
					bJoined = true;
				}
				break;
			case ELink::OwnTrack:
				PlatformTrackProperty()->SetObjectPropertyValue_InContainer(Actor, End.Other);
				bJoined = true;
				break;
			case ELink::PathNode:
				if (const FObjectPropertyBase* Property = NodeProperty(Actor, Link.Own); Property && End.Other->IsA<AFGVehiclePathNode>())
				{
					Property->SetObjectPropertyValue_InContainer(Actor, End.Other);
					bJoined = true;
				}
				break;
			case ELink::Elevator:
				if (AFGBuildableElevator* Elevator = Cast<AFGBuildableElevator>(End.Other))
				{
					AFGBuildableElevatorFloorStop* Stop = CastChecked<AFGBuildableElevatorFloorStop>(Actor);
					// It takes no more than its number of stops; a stop without an elevator destroys itself in its BeginPlay
					Elevator->RegisterFloorStopWithElevator(Stop);
					bJoined = Elevator->GetIndexOfFloorStop(Stop) != INDEX_NONE;
					if (bJoined)
					{
						Stop->SetOwningElevator(Elevator);
					}
				}
				break;
			case ELink::Snapped:
				if (AFGBuildableSplineSnappedBase* Monitor = Cast<AFGBuildableSplineSnappedBase>(Actor))
				{
					Monitor->SetSnappedSplineBuildable(Cast<AFGBuildable>(End.Other));
					bJoined = true;
				}
				break;
			default:
				bJoined = Join(OwnEnd, FindNamed<UFGConnectionComponent>(End.Other, Link.OtherName), Link.Kind);
			}
			if (!bJoined)
			{
				UE_LOG(LogAreaActionsCpp, Warning, TEXT("%s: %s not joined to %s of %s"), *Actor->GetName(), *Link.Own.ToString(), *Link.OtherName.ToString(), *GetNameSafe(End.Other));
			}
		};
		// Connections a Blueprint adds exist only after the construction; then the finish is done in its two halves, with the links between
		const bool bNative = !Before.ContainsByPredicate([Actor](const FEnd& End)
		{
			const ELink Kind = End.Link->Kind;
			return (Kind == ELink::Belt || Kind == ELink::Pipe || Kind == ELink::Track || Kind == ELink::Platform || Kind == ELink::Hole) && !FindNamed<UFGConnectionComponent>(Actor, End.Link->Own);
		});
		if (bNative)
		{
			Algo::ForEach(Before, Connect);
			Actor->FinishSpawning(Transform);
		}
		else
		{
			Actor->ExecuteConstruction(Transform, nullptr, nullptr, false);
			Algo::ForEach(Before, Connect);
			Actor->PostActorConstruction();
			Actor->GetWorld()->OnActorFinishedSpawning(Actor);
		}
		for (const TPair<FName, int32>& Entry : Source.Wiring->MaxWires)
		{
			if (UFGCircuitConnectionComponent* Plug = FindNamed<UFGCircuitConnectionComponent>(Actor, Entry.Key); Plug && GetMaxWires(Plug) < Entry.Value)
			{
				MaxWiresProperty()->SetPropertyValue_InContainer(Plug, Entry.Value);
			}
		}
		if (AFGBuildableElevatorFloorStop* Stop = Cast<AFGBuildableElevatorFloorStop>(Actor); IsValid(Stop) && Stop->GetOwningElevator() && Source.Wiring->FloorStop)
		{
			SettleStop(Stop->GetOwningElevator(), Stop, *Source.Wiring->FloorStop);
		}
		else if (Actor->IsA<AFGVehiclePathSegment>())
		{
			// The game has just looked for ground under it, which is not there far from every player: again when one comes near
			static const FBoolProperty* Dirty = FindFProperty<FBoolProperty>(AFGVehiclePathSegment::StaticClass(), TEXT("mPathValidationDataDirty"));
			if (Dirty)
			{
				Dirty->SetPropertyValue_InContainer(Actor, true);
			}
		}
		if (AFGBuildableWire* Wire = Cast<AFGBuildableWire>(Actor))
		{
			UFGCircuitConnectionComponent* Plugs[2] = { nullptr, nullptr };
			for (const FEnd& End : After)
			{
				// As many wires as the connection takes, or as it had
				UFGCircuitConnectionComponent* Plug = FindNamed<UFGCircuitConnectionComponent>(End.Other, End.Link->OtherName);
				Plugs[End.Link->Own == FName(TEXT("0")) ? 0 : 1] = Plug && Plug->GetNumConnections() < FMath::Max(Plug->GetMaxNumConnections(), End.Link->Wires) ? Plug : nullptr;
			}
			if (!Plugs[0] || !Plugs[1] || !Wire->Connect(Plugs[0], Plugs[1]))
			{
				// A wire between nothing: refused, so nothing is paid for it
				Wire->Destroy();
			}
		}
	}
}

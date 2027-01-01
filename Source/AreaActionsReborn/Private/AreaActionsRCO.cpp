#include "AreaActionsRCO.h"
#include "AreaActionsEquipment.h"
#include "AreaActionsJobs.h"
#include "AreaActionsLog.h"
#include "AreaActionsServerSubsystem.h"
#include "FGCharacterPlayer.h"
#include "FGInventoryComponent.h"
#include "FGPlayerController.h"
#include "FGRecipe.h"
#include "FGRecipeManager.h"
#include "FGUnlockSubsystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerState.h"
#include "HAL/IConsoleManager.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

static TAutoConsoleVariable<int32> CVarMaxCorners(TEXT("AreaActions.MaxCorners"), 256, TEXT("Most corners an area may have"));
static TAutoConsoleVariable<float> CVarMaxDistance(TEXT("AreaActions.MaxDistance"), 0.0f,
	TEXT("Farthest an area's nearest corner may be from the player (cm); 0 = no limit, as the original's \"whole map\" needs"));

// The original's ActionsSettings.MaxContainerDistance (10 km), the end of the window's slider
static TAutoConsoleVariable<float> CVarMaxContainerDistance(TEXT("AreaActions.MaxContainerDistance"), 1000000.0f,
	TEXT("Farthest a storage container may be from the player to pay a Copy or Fill (cm)"));

namespace
{
	// Corners farther than this from the map's origin are not real input (the playable map ends well within it)
	constexpr double MaxCoordinate = 1.0e6;
	// Fill: copies per axis and gaps, ramps (cm) beyond these are not real input
	constexpr int32 MaxAmount = 1000000;
	constexpr double MaxGap = 1.0e5;

	bool IsBounded(const FVector& Value, double Limit)
	{
		return FMath::IsFinite(Value.X) && FMath::IsFinite(Value.Y) && FMath::IsFinite(Value.Z) && Value.GetAbsMax() <= Limit;
	}

	// Without Abs: the smallest int has no positive twin and would pass as itself
	bool IsCount(int32 Value)
	{
		return Value >= -MaxAmount && Value <= MaxAmount;
	}
}

int32 UAreaActionsRCO::RejectCount = 0;
int32 UAreaActionsRCO::StaleFlyAnswers = 0;
#if AA_WITH_TESTS
int32 UAreaActionsRCO::HeldFlyAnswers = 0;
int32 UAreaActionsRCO::TestHoldFlyAnswers = 0;
float UAreaActionsRCO::TestHoldFlyAnswerSec = 1.0f;
#endif
TMulticastDelegate<void(UAreaActionsRCO*, int32)> UAreaActionsRCO::OnPing;

void UAreaActionsRCO::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UAreaActionsRCO, MaxSpawn);
}

void UAreaActionsRCO::PostInitProperties()
{
	Super::PostInitProperties();
	TakeLimits();
}

void UAreaActionsRCO::TakeLimits()
{
	const APlayerController* Player = GetTypedOuter<APlayerController>();
	if (Player && Player->HasAuthority() && !HasAnyFlags(RF_ClassDefaultObject))
	{
		MaxSpawn = AreaActionsJobs::GetMaxSpawn();
	}
}

UAreaActionsRCO* UAreaActionsRCO::Of(APlayerController* Controller)
{
	AFGPlayerController* Player = Cast<AFGPlayerController>(Controller);
	return Player ? Player->GetRemoteCallObjectOfClass<UAreaActionsRCO>() : nullptr;
}

void UAreaActionsRCO::ServerPing_Implementation(int32 Token)
{
	UE_LOG(LogAreaActionsCpp, Verbose, TEXT("ServerPing %d"), Token);
	ClientPong(Token);
	OnPing.Broadcast(this, Token);
}

void UAreaActionsRCO::ClientPong_Implementation(int32 Token)
{
	UE_LOG(LogAreaActionsCpp, Verbose, TEXT("ClientPong %d"), Token);
	OnPong.Broadcast(Token);
}

void UAreaActionsRCO::Reject(int32 RequestId, const TCHAR* Action, EAreaActionsResultCode Code, const FString& Why)
{
	const AFGPlayerController* Player = GetOwnerPlayerController();
	const APlayerState* State = Player ? Player->PlayerState : nullptr;
	UE_LOG(LogAreaActionsCpp, Warning, TEXT("reject %s %s: %s"), State ? *State->GetPlayerName() : TEXT("<no player>"), Action, *Why);
	++RejectCount;
	FAreaActionsResult Result;
	Result.Code = Code;
	ClientResult(RequestId, Result);
}

bool UAreaActionsRCO::ValidatePlayer(int32 RequestId, const TCHAR* Action)
{
	// Alive, with the tool in hand (the tool is unlocked and theirs)
	AFGPlayerController* Player = GetOwnerPlayerController();
	AFGCharacterPlayer* Character = Player ? Cast<AFGCharacterPlayer>(Player->GetPawn()) : nullptr;
	if (!Character || !Character->IsAliveAndWell())
	{
		Reject(RequestId, Action, EAreaActionsResultCode::Rejected, TEXT("no living character"));
		return false;
	}
	if (!Character->GetActiveEquipments().ContainsByPredicate([](const AFGEquipment* Equipment) { return Cast<AAreaActionsEquipment>(Equipment) != nullptr; }))
	{
		Reject(RequestId, Action, EAreaActionsResultCode::Rejected, TEXT("the tool is not in hand"));
		return false;
	}
	return true;
}

bool UAreaActionsRCO::ValidateRequest(int32 RequestId, FAreaActionsArea& Area, const TCHAR* Action)
{
	// 1. The player
	if (!ValidatePlayer(RequestId, Action))
	{
		return false;
	}
	// 2. The area
	const int32 MaxCorners = FMath::Max(3, CVarMaxCorners.GetValueOnGameThread());
	if (Area.Polygon.Num() < 3 || Area.Polygon.Num() > MaxCorners)
	{
		Reject(RequestId, Action, EAreaActionsResultCode::Rejected, FString::Printf(TEXT("%d corners, allowed 3 to %d"), Area.Polygon.Num(), MaxCorners));
		return false;
	}
	for (const FVector2D& Corner : Area.Polygon)
	{
		if (!FMath::IsFinite(Corner.X) || !FMath::IsFinite(Corner.Y) || FMath::Abs(Corner.X) > MaxCoordinate || FMath::Abs(Corner.Y) > MaxCoordinate)
		{
			Reject(RequestId, Action, EAreaActionsResultCode::Rejected, FString::Printf(TEXT("corner %s outside the map"), *Corner.ToString()));
			return false;
		}
	}
	if (FMath::IsNaN(Area.MinZ) || FMath::IsNaN(Area.MaxZ))
	{
		Reject(RequestId, Action, EAreaActionsResultCode::Rejected, TEXT("height limit is NaN"));
		return false;
	}
	Area.MinZ = FMath::Clamp(Area.MinZ, -UE_BIG_NUMBER, UE_BIG_NUMBER);
	Area.MaxZ = FMath::Clamp(Area.MaxZ, -UE_BIG_NUMBER, UE_BIG_NUMBER);
	if (Area.MinZ > Area.MaxZ)
	{
		Swap(Area.MinZ, Area.MaxZ);
	}
	// 3. Reach, when the server's admin sets one
	if (const double MaxDistance = CVarMaxDistance.GetValueOnGameThread(); MaxDistance > 0.0)
	{
		const FVector2D At(GetOwnerPlayerController()->GetPawn()->GetActorLocation());
		double Nearest = TNumericLimits<double>::Max();
		for (const FVector2D& Corner : Area.Polygon)
		{
			Nearest = FMath::Min(Nearest, FVector2D::Distance(At, Corner));
		}
		if (Nearest > MaxDistance)
		{
			Reject(RequestId, Action, EAreaActionsResultCode::Rejected, FString::Printf(TEXT("area %.0f cm away, limit %.0f"), Nearest, MaxDistance));
			return false;
		}
	}
	// 4. One job per player
	return ValidateFree(RequestId, Action);
}

bool UAreaActionsRCO::ValidateFree(int32 RequestId, const TCHAR* Action)
{
	AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(GetWorld());
	if (!Server)
	{
		Reject(RequestId, Action, EAreaActionsResultCode::Rejected, TEXT("no server subsystem"));
		return false;
	}
	if (Server->HasJobFor(this))
	{
		Reject(RequestId, Action, EAreaActionsResultCode::Busy, TEXT("another action is running"));
		return false;
	}
	return true;
}

void UAreaActionsRCO::Start(int32 RequestId, const FAreaActionsArea& Area, TUniquePtr<FAreaActionsJob> Job)
{
	Job->RequestId = RequestId;
	Job->Area = Area;
	Job->Rco = this;
	const AFGPlayerController* Player = GetOwnerPlayerController();
	Job->Character = Player ? Cast<AFGCharacterPlayer>(Player->GetPawn()) : nullptr;
	UE_LOG(LogAreaActionsCpp, Display, TEXT("AAJOB %s queued, request %d, %d corners, Z %.0f..%.0f"), Job->GetName(), RequestId, Area.Polygon.Num(), Area.MinZ, Area.MaxZ);
	AAreaActionsServerSubsystem::Get(GetWorld())->Enqueue(MoveTemp(Job));
}

void UAreaActionsRCO::ServerSetRecipe_Implementation(int32 RequestId, const FAreaActionsArea& InArea, UClass* Recipe)
{
	FAreaActionsModTime ModTime;
	FAreaActionsArea Area = InArea;
	if (!ValidateRequest(RequestId, Area, TEXT("SetRecipe")))
	{
		return;
	}
	// The class comes from the network as any UClass
	const AFGRecipeManager* Recipes = AFGRecipeManager::Get(GetWorld());
	if (!Recipe || !Recipe->IsChildOf(UFGRecipe::StaticClass()) || !Recipes || !Recipes->IsRecipeAvailable(Recipe))
	{
		Reject(RequestId, TEXT("SetRecipe"), EAreaActionsResultCode::Rejected, FString::Printf(TEXT("%s is not an available recipe"), *GetNameSafe(Recipe)));
		return;
	}
	Start(RequestId, Area, AreaActionsJobs::MakeSetRecipe(Recipe));
}

void UAreaActionsRCO::ServerClearInventories_Implementation(int32 RequestId, const FAreaActionsArea& InArea, bool bToCrate)
{
	FAreaActionsModTime ModTime;
	FAreaActionsArea Area = InArea;
	if (ValidateRequest(RequestId, Area, TEXT("ClearInventories")))
	{
		Start(RequestId, Area, AreaActionsJobs::MakeClearInventories(bToCrate));
	}
}

void UAreaActionsRCO::ServerSetStationMode_Implementation(int32 RequestId, const FAreaActionsArea& InArea, bool bLoad)
{
	FAreaActionsModTime ModTime;
	FAreaActionsArea Area = InArea;
	if (ValidateRequest(RequestId, Area, TEXT("SetStationMode")))
	{
		Start(RequestId, Area, AreaActionsJobs::MakeSetStationMode(bLoad));
	}
}

void UAreaActionsRCO::ServerSetClock_Implementation(int32 RequestId, const FAreaActionsArea& InArea, float Percent, bool bAsFarAsShardsGo)
{
	FAreaActionsModTime ModTime;
	FAreaActionsArea Area = InArea;
	if (!ValidateRequest(RequestId, Area, TEXT("SetClock")))
	{
		return;
	}
	// Written so that NaN fails too
	if (!(Percent >= AreaActionsJobs::MinClock && Percent <= AreaActionsJobs::MaxClock))
	{
		Reject(RequestId, TEXT("SetClock"), EAreaActionsResultCode::Rejected, FString::Printf(TEXT("clock speed %f%%"), Percent));
		return;
	}
	const AFGUnlockSubsystem* Unlocks = AFGUnlockSubsystem::Get(GetWorld());
	// Below 100% too: until then the game covers the whole clock speed panel of a building
	if (!Unlocks || !Unlocks->GetIsBuildingOverclockUnlocked())
	{
		FAreaActionsResult Result;
		Result.Code = EAreaActionsResultCode::Locked;
		ClientResult(RequestId, Result);
		return;
	}
	Start(RequestId, Area, AreaActionsJobs::MakeSetClock(Percent, bAsFarAsShardsGo));
}

void UAreaActionsRCO::ServerPlaceCopies_Implementation(int32 RequestId, const FAreaActionsArea& InArea, const FAreaActionsPlacement& InPlacement, bool bUseBuildCost,
	float ContainerDistance)
{
	FAreaActionsModTime ModTime;
	FAreaActionsPlacement Placement = InPlacement;
	const TCHAR* Action = Placement.bFill ? TEXT("Fill") : TEXT("Copy");
	FAreaActionsArea Area = InArea;
	if (!ValidateRequest(RequestId, Area, Action))
	{
		return;
	}
	const bool bNumbers = IsBounded(Placement.Delta, 2.0 * MaxCoordinate) && IsBounded(Placement.RotationCenter, 2.0 * MaxCoordinate) && FMath::IsFinite(Placement.Yaw)
		&& IsBounded(Placement.Border, MaxGap) && IsBounded(FVector(Placement.Ramp, 0.0), MaxGap)
		&& IsCount(Placement.Amount.X) && IsCount(Placement.Amount.Y) && IsCount(Placement.Amount.Z)
		// The Fill window never sends a count of 0; a request with one would plan nothing through loops as large as its other counts
		&& (!Placement.bFill || (Placement.Amount.X != 0 && Placement.Amount.Y != 0 && Placement.Amount.Z != 0));
	if (!bNumbers)
	{
		Reject(RequestId, Action, EAreaActionsResultCode::Rejected, FString::Printf(TEXT("placement out of range: delta %s, centre %s, yaw %f, gap %s, amount %s, ramp %s"),
			*Placement.Delta.ToString(), *Placement.RotationCenter.ToString(), Placement.Yaw, *Placement.Border.ToString(), *Placement.Amount.ToString(), *Placement.Ramp.ToString()));
		return;
	}
	Placement.Yaw = FMath::Fmod(Placement.Yaw, 360.0);
	const double Distance = FMath::IsFinite(ContainerDistance) ? FMath::Clamp<double>(ContainerDistance, 0.0, FMath::Max(0.0f, CVarMaxContainerDistance.GetValueOnGameThread())) : 0.0;
	Start(RequestId, Area, AreaActionsJobs::MakePlaceCopies(Placement, bUseBuildCost, Distance));
}

void UAreaActionsRCO::ServerDismantle_Implementation(int32 RequestId, const FAreaActionsArea& InArea, EAreaActionsDismantleRefund Refund)
{
	FAreaActionsModTime ModTime;
	FAreaActionsArea Area = InArea;
	if (!ValidateRequest(RequestId, Area, TEXT("MassDismantle")))
	{
		return;
	}
	if (Refund != EAreaActionsDismantleRefund::None && Refund != EAreaActionsDismantleRefund::All && Refund != EAreaActionsDismantleRefund::CostOnly)
	{
		Reject(RequestId, TEXT("MassDismantle"), EAreaActionsResultCode::Rejected, FString::Printf(TEXT("refund kind %d"), static_cast<int32>(Refund)));
		return;
	}
	// The flag is the server's own: the player's inventory as the game reads it for its Build Gun
	const AFGPlayerController* Player = GetOwnerPlayerController();
	const AFGCharacterPlayer* Character = Player ? Cast<AFGCharacterPlayer>(Player->GetPawn()) : nullptr;
	const UFGInventoryComponent* Inventory = Character ? Character->GetInventory() : nullptr;
	// Without a character the flag cannot be read: a cost only refund is refused then too
	if (Refund == EAreaActionsDismantleRefund::CostOnly && (!Inventory || Inventory->GetNoBuildCost()))
	{
		Reject(RequestId, TEXT("MassDismantle"), EAreaActionsResultCode::Rejected, Inventory ? TEXT("cost only refund with No Build Cost on") : TEXT("cost only refund without a character"));
		return;
	}
	Start(RequestId, Area, AreaActionsJobs::MakeDismantle(Refund));
}

void UAreaActionsRCO::ServerUndoDismantle_Implementation(int32 RequestId)
{
	FAreaActionsModTime ModTime;
	if (!ValidatePlayer(RequestId, TEXT("UndoDismantle")) || !ValidateFree(RequestId, TEXT("UndoDismantle")))
	{
		return;
	}
	if (const TSharedPtr<AreaActionsUndo::FRecord> Record = AAreaActionsServerSubsystem::Get(GetWorld())->FindUndo(this))
	{
		Start(RequestId, FAreaActionsArea(), AreaActionsJobs::MakeUndoDismantle(Record.ToSharedRef()));
		return;
	}
	FAreaActionsResult Result;
	Result.Code = EAreaActionsResultCode::NothingToUndo;
	ClientResult(RequestId, Result);
}

void UAreaActionsRCO::RequestFlying(bool bFly)
{
	ServerSetFlying(++FlyRequest, bFly);
}

void UAreaActionsRCO::ServerSetFlying_Implementation(int32 RequestId, bool bFly)
{
	FAreaActionsModTime ModTime;
	AFGPlayerController* Player = GetOwnerPlayerController();
	AFGCharacterPlayer* Character = Player ? Cast<AFGCharacterPlayer>(Player->GetPawn()) : nullptr;
	const APlayerState* State = Player ? Player->PlayerState : nullptr;
	const FString PlayerName = State ? State->GetPlayerName() : FString(TEXT("<no player>"));
	const TCHAR* Name = *PlayerName;
	if (!Character || !Character->IsAliveAndWell())
	{
		UE_LOG(LogAreaActionsCpp, Warning, TEXT("reject %s SetFlying: no living character"), Name);
		++RejectCount;
		AnswerFlying(RequestId, false);
		return;
	}
	// Landing needs no tool, taking off does
	if (bFly && !Character->GetActiveEquipments().ContainsByPredicate([](const AFGEquipment* Equipment) { return Cast<AAreaActionsEquipment>(Equipment) != nullptr; }))
	{
		UE_LOG(LogAreaActionsCpp, Warning, TEXT("reject %s SetFlying: the tool is not in hand"), Name);
		++RejectCount;
		AnswerFlying(RequestId, AAreaActionsEquipment::IsFlying(Character));
		return;
	}
	AAreaActionsEquipment::ApplyFlying(Character, bFly);
	UE_LOG(LogAreaActionsCpp, Display, TEXT("SetFlying %s: %s, request %d"), Name, bFly ? TEXT("on") : TEXT("off"), RequestId);
	// Every request is answered with the server's state, so a client that has switched itself sees where the server stands
	AnswerFlying(RequestId, bFly);
}

void UAreaActionsRCO::AnswerFlying(int32 RequestId, bool bFly)
{
#if AA_WITH_TESTS
	// The test mode holds an answer back, so it reaches the client after the answer to a later request
	if (TestHoldFlyAnswers > 0 && GetWorld())
	{
		--TestHoldFlyAnswers;
		++HeldFlyAnswers;
		UE_LOG(LogAreaActionsCpp, Display, TEXT("SetFlying: the answer to request %d held back for %.1f s (test mode)"), RequestId, TestHoldFlyAnswerSec);
		FTimerHandle Handle;
		GetWorld()->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(this, [this, RequestId, bFly]() { ClientSetFlying(RequestId, bFly); }),
			TestHoldFlyAnswerSec, false);
		return;
	}
#endif
	ClientSetFlying(RequestId, bFly);
}

void UAreaActionsRCO::ClientSetFlying_Implementation(int32 RequestId, bool bFly)
{
	FAreaActionsModTime ModTime;
	// An answer to an older request is out of date: the request sent after it has its own answer coming
	if (RequestId != FlyRequest)
	{
		++StaleFlyAnswers;
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Tool: answer to fly request %d ignored, the newest is %d"), RequestId, FlyRequest);
		return;
	}
	ACharacter* Character = GetOwnerPlayerController() ? Cast<ACharacter>(GetOwnerPlayerController()->GetPawn()) : nullptr;
	const UCharacterMovementComponent* Movement = Character ? Character->GetCharacterMovement() : nullptr;
	// The host's own character is the server's: nothing to bring back. A client's is switched only when it differs
	if (Movement && !Character->HasAuthority() && (AAreaActionsEquipment::IsFlying(Character) != bFly || Movement->bCheatFlying != bFly))
	{
		AAreaActionsEquipment::ApplyFlying(Character, bFly);
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Tool: flying %s, as the server has it"), bFly ? TEXT("on") : TEXT("off"));
	}
}

void UAreaActionsRCO::ClientResult_Implementation(int32 RequestId, const FAreaActionsResult& Result)
{
	FAreaActionsModTime ModTime;
	UE_LOG(LogAreaActionsCpp, Display, TEXT("ClientResult %d: code %d, buildings %d, items %d"), RequestId, static_cast<int32>(Result.Code), Result.Buildings, Result.Items);
	OnResult.Broadcast(RequestId, Result);
}

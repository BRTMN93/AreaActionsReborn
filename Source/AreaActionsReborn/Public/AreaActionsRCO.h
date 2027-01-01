#pragma once

#include "CoreMinimal.h"
#include "AreaActionsTypes.h"
#include "FGRemoteCallObject.h"
#include "AreaActionsRCO.generated.h"

class APlayerController;
class FAreaActionsJob;

// One for every player. Every change of the world goes through it, also in a game for one player; the server checks all it gets.
// Server calls carry the area and the action's parameters only; the server answers each with ClientResult and the same RequestId.
UCLASS()
class AREAACTIONSREBORN_API UAreaActionsRCO : public UFGRemoteCallObject
{
	GENERATED_BODY()

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PostInitProperties() override;

	// Server: the limits the players' games need to know
	void TakeLimits();

	// The server's MaxSpawnPerRequest, for the preview in a client's game; 0 before it arrives. (An RCO needs one replicated property to
	// replicate at all)
	UPROPERTY(Replicated)
	int32 MaxSpawn = 0;

	// The player's own, or null
	static UAreaActionsRCO* Of(APlayerController* Controller);

	// Round trip check: the server answers with the same token
	UFUNCTION(Server, Reliable)
	void ServerPing(int32 Token);
	UFUNCTION(Client, Reliable)
	void ClientPong(int32 Token);
	TMulticastDelegate<void(int32 Token)> OnPong;
	// Server side: a player's ping arrived (the test mode's two game instances talk through the ping and its answer)
	static TMulticastDelegate<void(UAreaActionsRCO* From, int32 Token)> OnPing;

	// Recipe is any class the client sends; the server accepts recipes only
	UFUNCTION(Server, Reliable)
	void ServerSetRecipe(int32 RequestId, const FAreaActionsArea& Area, UClass* Recipe);
	UFUNCTION(Server, Reliable)
	void ServerClearInventories(int32 RequestId, const FAreaActionsArea& Area, bool bToCrate);
	UFUNCTION(Server, Reliable)
	void ServerSetStationMode(int32 RequestId, const FAreaActionsArea& Area, bool bLoad);
	// Percent is any number the client sends; the server accepts 1 to 250. bAsFarAsShardsGo: with too few shards some buildings get 100% at most
	// instead of a MissingShards answer
	UFUNCTION(Server, Reliable)
	void ServerSetClock(int32 RequestId, const FAreaActionsArea& Area, float Percent, bool bAsFarAsShardsGo);
	// Copy and Fill; the server finds the buildings in the area itself and turns the numbers into places with the client's code.
	// ContainerDistance (cm) is capped by AreaActions.MaxContainerDistance.
	UFUNCTION(Server, Reliable)
	void ServerPlaceCopies(int32 RequestId, const FAreaActionsArea& Area, const FAreaActionsPlacement& Placement, bool bUseBuildCost, float ContainerDistance);

	// MassDismantle; a refund goes into return crates at the player. Refund is any byte the client sends; the server checks it and reads
	// "No Build Cost" itself
	UFUNCTION(Server, Reliable)
	void ServerDismantle(int32 RequestId, const FAreaActionsArea& Area, EAreaActionsDismantleRefund Refund);

	// Undoes the player's own last MassDismantle; the server knows what it was
	UFUNCTION(Server, Reliable)
	void ServerUndoDismantle(int32 RequestId);

	// Flying on or off for the player's character; on only with the tool in hand. The client switches its own character at once,
	// the server's copy here, so the server takes the moves the client sends. RequestFlying numbers the request.
	void RequestFlying(bool bFly);
	UFUNCTION(Server, Reliable)
	void ServerSetFlying(int32 RequestId, bool bFly);
	// The server's state after a ServerSetFlying, with its number: a client that switched itself walks again when the server refused,
	// and an answer to an older request than the newest is ignored
	UFUNCTION(Client, Reliable)
	void ClientSetFlying(int32 RequestId, bool bFly);

	UFUNCTION(Client, Reliable)
	void ClientResult(int32 RequestId, const FAreaActionsResult& Result);
	TMulticastDelegate<void(int32 RequestId, const FAreaActionsResult& Result)> OnResult;

	// The player's own game: the height limits of the selected area the player moved by hand. The tool keeps them where they are when the
	// corners change; here, because the selection outlives the tool in hand
	bool bBottomMoved = false;
	bool bTopMoved = false;
	// The tool was put away while the area's height was still being read: it is read again when the tool is taken
	bool bHeightsUnread = false;

	// Requests refused in this process (the test mode checks them)
	static int32 RejectCount;
	// Fly answers ignored as out of date in this process
	static int32 StaleFlyAnswers;
#if AA_WITH_TESTS
	// Fly answers held back by the test mode in this process
	static int32 HeldFlyAnswers;
	// Server, test mode: the next this many fly answers leave TestHoldFlyAnswerSec late
	static int32 TestHoldFlyAnswers;
	static float TestHoldFlyAnswerSec;
#endif

private:
	// The checks every request passes: a living player with the tool in hand, one job at a time; on failure the client gets Rejected or Busy
	bool ValidatePlayer(int32 RequestId, const TCHAR* Action);
	bool ValidateFree(int32 RequestId, const TCHAR* Action);
	// Both, and the area
	bool ValidateRequest(int32 RequestId, FAreaActionsArea& Area, const TCHAR* Action);
	void Reject(int32 RequestId, const TCHAR* Action, EAreaActionsResultCode Code, const FString& Why);
	void Start(int32 RequestId, const FAreaActionsArea& Area, TUniquePtr<FAreaActionsJob> Job);
	void AnswerFlying(int32 RequestId, bool bFly);

	// Client: the number of the newest fly request sent
	int32 FlyRequest = 0;
};

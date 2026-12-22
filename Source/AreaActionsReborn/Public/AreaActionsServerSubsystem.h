#pragma once

#include "CoreMinimal.h"
#include "AreaActionsTypes.h"
#include "Subsystem/ModSubsystem.h"
#include "AreaActionsServerSubsystem.generated.h"

class AFGCharacterPlayer;
class UAreaActionsRCO;

namespace AreaActionsUndo
{
	class FRecord;
}

// One action request on the server, run in slices: first it collects the buildings in the area, then it changes them one by one.
// A job keeps weak pointers only and checks every building right before it uses it.
class AREAACTIONSREBORN_API FAreaActionsJob
{
public:
	virtual ~FAreaActionsJob() = default;

	// Name in the AAJOB line
	virtual const TCHAR* GetName() const = 0;
	// Runs the job until EndTime; true when it is done. By default it collects the actors Matches takes, then calls Apply for each
	virtual bool Step(UWorld* World, double EndTime);
	// Cheap class test; the area test comes after it
	virtual bool Matches(const AActor* Actor) const { return false; }
	// Crates (not buildables) are collected as well
	virtual bool WantsCrates() const { return false; }
	virtual void Apply(AActor* Actor) {}
	// After the last building; the result's code is decided here
	virtual void Finish(UWorld* World);
	// The count in the AAJOB line
	virtual int32 GetItems() const { return Found.Num(); }
	// The player who asked is still connected (the RCO lives on after a disconnect until garbage collection)
	bool HasPlayer() const;
	// The player's character while the player is connected, else nullptr: what a job gives back goes to a crate instead
	AFGCharacterPlayer* GetPresentCharacter() const;

	int32 RequestId = 0;
	FAreaActionsArea Area;
	TWeakObjectPtr<UAreaActionsRCO> Rco;
	TWeakObjectPtr<AFGCharacterPlayer> Character;
	FAreaActionsResult Result;

	// Runner state
	int32 Cursor = 0;
	bool bCollected = false;
	TArray<TWeakObjectPtr<AActor>> Found;
	int32 ApplyIndex = 0;
	int32 Frames = 0;
	double MaxSliceMs = 0.0;
};

// The time the mod's own code takes in a frame (W5 measures it): every entry point of the mod's per-frame work holds one of these.
// Only the outermost one counts, so an entry point called from another (a result in the frame of the job's last slice) is not counted
// twice. The test mode moves FrameSec to LastFrameSec at the start of each frame.
struct AREAACTIONSREBORN_API FAreaActionsModTime
{
	FAreaActionsModTime() : Start(Depth++ == 0 ? FPlatformTime::Seconds() : 0.0) {}
	~FAreaActionsModTime()
	{
		--Depth;
		FrameSec += Start > 0.0 ? FPlatformTime::Seconds() - Start : 0.0;
	}
	FAreaActionsModTime(const FAreaActionsModTime&) = delete;
	FAreaActionsModTime& operator=(const FAreaActionsModTime&) = delete;

	static double FrameSec;
	static double LastFrameSec;

private:
	static int32 Depth;
	double Start;
};

// The server's side of the actions: the job queue, run in Tick within AreaActions.ServerBudgetMs per frame for all players together
UCLASS()
class AREAACTIONSREBORN_API AAreaActionsServerSubsystem : public AModSubsystem
{
	GENERATED_BODY()

public:
	AAreaActionsServerSubsystem();
	static AAreaActionsServerSubsystem* Get(UWorld* World);

	bool HasJobFor(const UAreaActionsRCO* Rco) const;
	void Enqueue(TUniquePtr<FAreaActionsJob> Job);
	// Jobs waiting or running (the test mode waits for none)
	int32 NumJobs() const { return Jobs.Num(); }

	// What the player's last MassDismantle took down: one per player, not saved, gone with the world
	void KeepUndo(const UAreaActionsRCO* Rco, const TSharedRef<AreaActionsUndo::FRecord>& Record);
	TSharedPtr<AreaActionsUndo::FRecord> FindUndo(const UAreaActionsRCO* Rco) const;
	void DropUndo(const TSharedRef<AreaActionsUndo::FRecord>& Record);

	virtual void Tick(float DeltaSeconds) override;

	// Jobs finished in this process, one per AAJOB result line (the test mode counts them)
	static int32 FinishedJobs;
	// The longest frame slice of the last finished job (ms), as its AAJOB line says
	static double LastMaxSliceMs;
	// Of those, the ones whose player had left, so the result went to nobody
	static int32 ResultsWithoutPlayer;

protected:
	virtual void Init() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	TArray<TUniquePtr<FAreaActionsJob>> Jobs;
	TMap<TWeakObjectPtr<const UAreaActionsRCO>, TSharedPtr<AreaActionsUndo::FRecord>> Undos;
};

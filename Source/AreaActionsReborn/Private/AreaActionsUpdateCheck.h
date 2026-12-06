#pragma once

#include "CoreMinimal.h"
#include "Util/SemVersion.h"

class UAreaActionsWorldModule;

// One notice for every mod of this author that has a newer release on ficsit.app. Every mod of the author follows the same protocol
// (UPDATE_NOTICE_PROTOCOL.md at the repository's root): the first of them in a game process takes the marker, asks ficsit.app about
// all of them in one question and shows one window; the others see the marker and stay quiet. The answer comes from the network: only
// plain x.y.z versions taken from it leave this file.
namespace AreaActionsUpdateCheck
{
	// The public API of ficsit.app; the question holds the mods' references only, nothing about the player, the save or the computer
	inline const TCHAR* const Url = TEXT("https://api.ficsit.app/v2/query");
	// The author's mods, in the protocol's order; the question asks about the loaded ones only
	inline const TCHAR* const AuthorMods[] = { TEXT("AreaActionsReborn"), TEXT("RailDispatch") };
	inline const TCHAR* const OwnMod = TEXT("AreaActionsReborn");
	// The marker: an environment variable of the game process, its value the reference of the mod that owns the check
	inline const TCHAR* const MarkerName = TEXT("BRTMN93_MOD_UPDATE_NOTICE");
	// The real answer for two mods is under 300 bytes
	inline constexpr int32 MaxAnswerBytes = 4 * 1024;
	inline constexpr float TimeoutSec = 10.f;

	struct FMod
	{
		FString Reference;
		FString Name;
		FVersion Own;
	};

	struct FUpdate
	{
		FString Reference;
		FString Name;
		FString Latest;
		FString Own;
	};

	enum class EStart : uint8 { DedicatedServer, SwitchedOff, OtherOwner, NoMods, Known, Asked };

	// x.y.z of ASCII digits, no leading zeros
	bool IsPlainVersion(const FString& Text);

	// The author's mods loaded in this game, with their names and versions
	TArray<FMod> Installed(const UObject* WorldContext);

	// The one question: aliases m0, m1, ... in the order of Mods
	FString BuildQuery(const TArray<FMod>& Mods);

	// The newest release of each mod from the answer (HTTP code and body); a mod without a plain version in it is left out. False with
	// the reason (nothing of the answer's text in it) when the answer as a whole is unusable.
	bool ReadLatest(int32 Code, const TArray<uint8>& Body, const TArray<FMod>& Mods, TMap<FString, FString>& OutLatest, FString& OutWhy);

	// The mods to list: their newest release is newer than their own version and than the version whose notice was closed
	TArray<FUpdate> ToShow(const TArray<FMod>& Mods, const TMap<FString, FString>& Latest, const TMap<FString, FString>& Dismissed);

	FString NoticeText(const TArray<FUpdate>& Updates);

	// The file shared by the author's mods: [Dismissed] <reference>=<x.y.z> (the closed versions), [Off] <reference>=True|False (a mod's
	// own "Check for updates" switched off, so the owner of the check leaves it out)
	FString DismissedPath();
	TMap<FString, FString> ReadDismissed();
	void WriteDismissed(const TArray<FUpdate>& Updates);
	void WriteSwitchedOff(const TCHAR* Reference, bool bOff);
	// The mods whose own setting is not switched off in the shared file
	TArray<FMod> WithoutSwitchedOff(const TArray<FMod>& Mods);

	// True when Reference owns the check in this process: the marker was free and is now Reference's, or was Reference's already
	bool ClaimMarker(const TCHAR* Reference);

	// After a load: the setting, the marker, one question per process, the window when the game's UI is up
	EStart Start(UAreaActionsWorldModule* Module);

	// The notice's OK: its versions are remembered
	void Closed();

	// Answers this process has (one question per process)
	inline TMap<FString, FString> KnownLatest;
	inline bool bKnown = false;
	// The one question of this process went out (answered or not)
	inline bool bAsked = false;
	// Counters for the test mode
	inline int32 Questions = 0;
	inline int32 Notices = 0;
	inline FString LastFailure;

	// Test runs only: a pretended answer's body (through ReadLatest, no request), another address, pretended loaded mods, its own file
	inline FString TestAnswer;
	inline FString TestUrl;
	inline TArray<FMod> TestInstalled;
	inline bool bTestFile = false;
}

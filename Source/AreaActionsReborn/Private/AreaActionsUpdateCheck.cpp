#include "AreaActionsUpdateCheck.h"
#include "AreaActionsConfig.h"
#include "AreaActionsLog.h"
#include "AreaActionsWorldModule.h"
#include "Dom/JsonObject.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "FGBlueprintFunctionLibrary.h"
#include "FGHUD.h"
#include "FGPlayerController.h"
#include "GameFramework/PlayerController.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformMisc.h"
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"
#include "Misc/CommandLine.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ModLoading/ModLoadingLibrary.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "TimerManager.h"

namespace AreaActionsUpdateCheck
{
	static const TCHAR* const DismissedSection = TEXT("Dismissed");
	static const TCHAR* const OffSection = TEXT("Off");

	// The updates of the notice on screen, remembered when its OK is pressed
	static TArray<FUpdate> Shown;

	bool IsPlainVersion(const FString& Text)
	{
		TArray<FString> Parts;
		Text.ParseIntoArray(Parts, TEXT("."), false);
		return Parts.Num() == 3 && !Parts.ContainsByPredicate([](const FString& Part)
		{
			bool bDigits = !Part.IsEmpty() && Part.Len() <= 9 && (Part.Len() == 1 || Part[0] != TEXT('0'));
			for (const TCHAR Each : Part)
			{
				// ASCII only: FChar::IsDigit takes full-width digits too
				bDigits = bDigits && Each >= TEXT('0') && Each <= TEXT('9');
			}
			return !bDigits;
		});
	}

	static bool NewerThan(const FString& Version, const FVersion& Than)
	{
		FVersion Parsed;
		FString Why;
		return IsPlainVersion(Version) && Parsed.ParseVersion(Version, Why) && Parsed.Compare(Than) > 0;
	}

	TArray<FMod> Installed(const UObject* WorldContext)
	{
		TArray<FMod> Mods;
		const UWorld* World = WorldContext ? WorldContext->GetWorld() : nullptr;
		const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
		UModLoadingLibrary* Loading = GameInstance ? GameInstance->GetSubsystem<UModLoadingLibrary>() : nullptr;
		for (const TCHAR* Reference : AuthorMods)
		{
			FModInfo Info;
			if (Loading && Loading->GetLoadedModInfo(Reference, Info))
			{
				Mods.Add({ Reference, Info.FriendlyName.IsEmpty() ? FString(Reference) : Info.FriendlyName, Info.Version });
			}
		}
		return Mods;
	}

	FString BuildQuery(const TArray<FMod>& Mods)
	{
		FString Fields;
		for (int32 Index = 0; Index < Mods.Num(); ++Index)
		{
			Fields += FString::Printf(TEXT("%sm%d:getModByReference(modReference:\\\"%s\\\"){latestVersions{release{version}}}"), Index > 0 ? TEXT(" ") : TEXT(""), Index,
				*Mods[Index].Reference);
		}
		return FString::Printf(TEXT("{\"query\":\"{%s}\"}"), *Fields);
	}

	bool ReadLatest(int32 Code, const TArray<uint8>& Body, const TArray<FMod>& Mods, TMap<FString, FString>& OutLatest, FString& OutWhy)
	{
		OutLatest.Reset();
		if (Code != 200)
		{
			OutWhy = FString::Printf(TEXT("HTTP code %d"), Code);
			return false;
		}
		// The size first: nothing of a too big answer is converted or parsed
		if (Body.IsEmpty() || Body.Num() > MaxAnswerBytes)
		{
			OutWhy = FString::Printf(TEXT("an answer of %d bytes (1 to %d expected)"), Body.Num(), MaxAnswerBytes);
			return false;
		}
		const FUTF8ToTCHAR Converted(reinterpret_cast<const ANSICHAR*>(Body.GetData()), Body.Num());
		const FString Text(Converted.Length(), Converted.Get());
		TSharedPtr<FJsonObject> Root;
		if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Text), Root) || !Root.IsValid())
		{
			OutWhy = TEXT("the answer is not a JSON object");
			return false;
		}
		const TSharedPtr<FJsonObject>* Data = nullptr;
		if (!Root->TryGetObjectField(TEXT("data"), Data) || !Data || !Data->IsValid())
		{
			OutWhy = TEXT("no object 'data' in the answer");
			return false;
		}
		for (int32 Index = 0; Index < Mods.Num(); ++Index)
		{
			// Step by step with the Try getters: the plain getters assert on a missing or null field
			const TSharedPtr<FJsonObject>* At = Data;
			bool bFound = true;
			for (const FString& Field : { FString::Printf(TEXT("m%d"), Index), FString(TEXT("latestVersions")), FString(TEXT("release")) })
			{
				const TSharedPtr<FJsonObject>* Next = nullptr;
				bFound = bFound && (*At)->TryGetObjectField(Field, Next) && Next && Next->IsValid();
				At = bFound ? Next : At;
			}
			FString Version;
			// TryGetStringField takes a number or a bool too; the check refuses anything but x.y.z
			if (bFound && (*At)->TryGetStringField(TEXT("version"), Version) && IsPlainVersion(Version))
			{
				OutLatest.Add(Mods[Index].Reference, Version);
			}
		}
		return true;
	}

	TArray<FUpdate> ToShow(const TArray<FMod>& Mods, const TMap<FString, FString>& Latest, const TMap<FString, FString>& Dismissed)
	{
		TArray<FUpdate> Updates;
		for (const FMod& Mod : Mods)
		{
			const FString* Version = Latest.Find(Mod.Reference);
			if (!Version || !NewerThan(*Version, Mod.Own))
			{
				continue;
			}
			// The closed version comes from a file anyone can edit: checked the same way before SML's parser sees it
			FVersion ClosedVersion;
			FString Why;
			const FString* Remembered = Dismissed.Find(Mod.Reference);
			if (Remembered && IsPlainVersion(*Remembered) && ClosedVersion.ParseVersion(*Remembered, Why) && !NewerThan(*Version, ClosedVersion))
			{
				continue;
			}
			Updates.Add({ Mod.Reference, Mod.Name, *Version, Mod.Own.ToString() });
		}
		return Updates;
	}

	FString NoticeTitle(const TArray<FUpdate>& Updates)
	{
		return Updates.Num() == 1 ? TEXT("Mod update") : TEXT("Mod updates");
	}

	FString NoticeText(const TArray<FUpdate>& Updates)
	{
		// The protocol's text (UPDATE_NOTICE_PROTOCOL.md); of the network's answer only plain x.y.z versions are in it
		const bool bOne = Updates.Num() == 1;
		FString Text = bOne ? TEXT("Good news, Pionier!\nYour mod got a new update :D\n") : TEXT("Good news, Pionier!\nYour mods got new updates :D\n");
		for (const FUpdate& Update : Updates)
		{
			Text += FString::Printf(TEXT("\n%s %s (you have %s)"), *Update.Name, *Update.Latest, *Update.Own);
		}
		return Text + (bOne ? TEXT("\n\nYou can find it in SMM right now!") : TEXT("\n\nYou can find them in SMM right now!"));
	}

	bool IsTestRun()
	{
		FString Test;
		return FParse::Value(FCommandLine::Get(), TEXT("AATest="), Test);
	}

	FString DismissedPath()
	{
		// A test run never touches the player's file
		return FPaths::Combine(FPaths::ProjectSavedDir(), bTestFile || IsTestRun() ? TEXT("BRTMN93ModUpdates_Test.ini") : TEXT("BRTMN93ModUpdates.ini"));
	}

	bool Readable()
	{
		const FString Path = DismissedPath();
		FString Text;
		return !FPaths::FileExists(Path) || FFileHelper::LoadFileToString(Text, *Path);
	}

	TMap<FString, FString> ReadDismissed()
	{
		TMap<FString, FString> Dismissed;
		FConfigFile File;
		File.Read(DismissedPath());
		for (const TCHAR* Reference : AuthorMods)
		{
			FString Version;
			if (File.GetString(DismissedSection, Reference, Version))
			{
				Dismissed.Add(Reference, Version);
			}
		}
		return Dismissed;
	}

	static bool Save(FConfigFile& File, const FString& Path)
	{
		// FConfigFile::Write skips the disk under -Multiprocess (two games on one computer), so the text is saved here
		FString Text;
		File.WriteToString(Text, Path);
		IFileManager::Get().MakeDirectory(*FPaths::GetPath(Path), true);
		if (!FFileHelper::SaveStringToFile(Text, *Path))
		{
			UE_LOG(LogAreaActionsCpp, Warning, TEXT("Update check: %s not saved"), *Path);
			return false;
		}
		return true;
	}

	// One read of the shared file for a write: false when it is there but cannot be read (then it is never written over)
	static bool LoadForWrite(const FString& Path, FConfigFile& File)
	{
		if (!FPaths::FileExists(Path))
		{
			return true;
		}
		FString Text;
		if (!FFileHelper::LoadFileToString(Text, *Path))
		{
			UE_LOG(LogAreaActionsCpp, Warning, TEXT("Update check: %s cannot be read, not written"), *FPaths::GetCleanFilename(Path));
			return false;
		}
		File.ProcessInputFileContents(Text, Path);
		return true;
	}

	bool WriteDismissed(const TArray<FUpdate>& Updates)
	{
		const FString Path = DismissedPath();
		FConfigFile File;
		if (!LoadForWrite(Path, File))
		{
			return false;
		}
		for (const FUpdate& Update : Updates)
		{
			File.SetString(DismissedSection, *Update.Reference, *Update.Latest);
		}
		return Save(File, Path);
	}

	bool WriteSwitchedOff(const TCHAR* Reference, bool bOff)
	{
		const FString Path = DismissedPath();
		FConfigFile File;
		if (!LoadForWrite(Path, File))
		{
			return false;
		}
		FString Now;
		if (File.GetString(OffSection, Reference, Now) && Now == (bOff ? TEXT("True") : TEXT("False")))
		{
			return true;
		}
		File.SetString(OffSection, Reference, bOff ? TEXT("True") : TEXT("False"));
		return Save(File, Path);
	}

	TArray<FMod> WithoutSwitchedOff(const TArray<FMod>& Mods)
	{
		FConfigFile File;
		File.Read(DismissedPath());
		return Mods.FilterByPredicate([&File](const FMod& Mod)
		{
			FString Off;
			return !(File.GetString(OffSection, *Mod.Reference, Off) && Off == TEXT("True"));
		});
	}

	void SwitchedOff(const TCHAR* Reference, bool bOff, const TCHAR* Why)
	{
		const bool bWritten = WriteSwitchedOff(Reference, bOff);
		if (FCString::Strcmp(Reference, OwnMod) == 0)
		{
			++SettingWrites;
			LastSettingWhy = Why;
		}
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: setting of %s %s, %s %s (%s)"), Reference, bOff ? TEXT("off") : TEXT("on"),
			bWritten ? TEXT("written to") : TEXT("not written to"), *FPaths::GetCleanFilename(DismissedPath()), Why);
		if (bOff && FPlatformMisc::GetEnvironmentVariable(MarkerName) == Reference)
		{
			FPlatformMisc::SetEnvironmentVar(MarkerName, TEXT(""));
			UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: switched off (%s), the marker of this process given back"), Why);
		}
	}

	bool IsListed(const FString& Reference)
	{
		for (const TCHAR* Each : AuthorMods)
		{
			if (Reference == Each)
			{
				return true;
			}
		}
		return false;
	}

	bool ClaimMarker(const TCHAR* Reference)
	{
		const FString Owner = FPlatformMisc::GetEnvironmentVariable(MarkerName);
		// A value that names no mod of the list (one a parent process passed on, say) counts as no marker
		if (!IsListed(Owner))
		{
			FPlatformMisc::SetEnvironmentVar(MarkerName, Reference);
			return true;
		}
		return Owner == Reference;
	}

	static void ShowWhenReady(TWeakObjectPtr<UAreaActionsWorldModule> Module, TArray<FUpdate> Updates, int32 Settled)
	{
		UWorld* World = Module.IsValid() ? Module->GetWorld() : nullptr;
		if (!World)
		{
			return;
		}
		APlayerController* Controller = UFGBlueprintFunctionLibrary::GetLocalPlayerController(World);
		const AFGHUD* Hud = Controller && Controller->GetPawn() ? Controller->GetHUD<AFGHUD>() : nullptr;
		// The UI has to be up and settled for a few checks: a window opened in the first frames after a load can crash the game
		Settled = Hud && Hud->GetGameUI() ? Settled + 1 : 0;
		if (Settled < 3)
		{
			FTimerHandle Handle;
			World->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateLambda([Module, Updates, Settled]() { ShowWhenReady(Module, Updates, Settled); }), 0.5f, false);
			return;
		}
		Shown = Updates;
		++Notices;
		LastTitle = NoticeTitle(Updates);
		FPopupClosed OnClosed;
		OnClosed.BindUFunction(Module.Get(), GET_FUNCTION_NAME_CHECKED(UAreaActionsWorldModule, OnUpdateNoticeClosed));
		UFGBlueprintFunctionLibrary::AddPopupWithCloseDelegate(Controller, FText::FromString(LastTitle), FText::FromString(NoticeText(Updates)), OnClosed, PID_OK);
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: notice shown with %d mods"), Updates.Num());
	}

	static void Offer(UAreaActionsWorldModule* Module, const TArray<FMod>& Mods)
	{
		const TArray<FUpdate> Updates = ToShow(Mods, KnownLatest, ReadDismissed());
		TArray<FString> Lines;
		for (const FMod& Mod : Mods)
		{
			Lines.Add(FString::Printf(TEXT("%s own %s newest %s"), *Mod.Reference, *Mod.Own.ToString(), KnownLatest.Contains(Mod.Reference) ? *KnownLatest[Mod.Reference] : TEXT("unknown")));
		}
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: %s: %d in the notice"), *FString::Join(Lines, TEXT("; ")), Updates.Num());
		if (!Updates.IsEmpty() && Module)
		{
			ShowWhenReady(Module, Updates, 0);
		}
	}

	EStart Start(UAreaActionsWorldModule* Module)
	{
		if (IsRunningDedicatedServer())
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: none on a dedicated server"));
			return EStart::DedicatedServer;
		}
		return StartAs(Module, OwnMod, UAreaActionsConfig::CheckForUpdates(Module));
	}

	EStart StartAs(UAreaActionsWorldModule* Module, const TCHAR* Self, bool bOn)
	{
		// The setting goes into the shared file first: another mod of the author that owns the check leaves this one out when it is off
		SwitchedOff(Self, !bOn, TEXT("at the check"));
		if (!bOn)
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: switched off in the settings, no question sent"));
			return EStart::SwitchedOff;
		}
		if (!ClaimMarker(Self))
		{
			// The marker's value goes to the log only when it is one of the list: the environment is not trusted (a line break could fake a line)
			const FString Owner = FPlatformMisc::GetEnvironmentVariable(MarkerName);
			UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: another mod of the author (%s) asks and shows the notice"),
				IsListed(Owner) ? *Owner : *FString::Printf(TEXT("a value of %d characters"), Owner.Len()));
			return EStart::OtherOwner;
		}
		const TArray<FMod> Mods = WithoutSwitchedOff(TestInstalled.IsEmpty() ? Installed(Module) : TestInstalled);
		if (Mods.IsEmpty())
		{
			UE_LOG(LogAreaActionsCpp, Warning, TEXT("Update check: none of the author's mods found loaded, no question sent"));
			return EStart::NoMods;
		}
		// One question per game process: a later load uses the answer this process has
		if (bKnown)
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: newest versions known from this game's earlier answer"));
			Offer(Module, Mods);
			return EStart::Known;
		}
		// One question per process also when it failed or has no answer yet
		if (bAsked)
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: this game asked already, no second question"));
			return EStart::Known;
		}
		bAsked = true;
		const FString Query = BuildQuery(Mods);
		LastQuery = Query;
		const FMod* OwnEntry = Mods.FindByPredicate([](const FMod& Mod) { return Mod.Reference == OwnMod; });
		const FString Own = OwnEntry ? OwnEntry->Own.ToString() : TEXT("0.0.0");
		++Questions;
		LastFailure.Reset();
		if (!TestAnswer.IsEmpty())
		{
			// Test runs only: a pretended answer, through the same reading as a real one
			UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: asking (pretended answer) %s"), *Query);
			FTCHARToUTF8 Bytes(*TestAnswer);
			TArray<uint8> Body(reinterpret_cast<const uint8*>(Bytes.Get()), Bytes.Length());
			FString Why;
			TMap<FString, FString> Latest;
			if (!ReadLatest(200, Body, Mods, Latest, Why))
			{
				LastFailure = Why;
				UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: unusable answer: %s, no window"), *Why);
				return EStart::Asked;
			}
			KnownLatest = Latest;
			bKnown = true;
			Offer(Module, Mods);
			return EStart::Asked;
		}
		const TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
		const FString Address = TestUrl.IsEmpty() ? FString(Url) : TestUrl;
		Request->SetURL(Address);
		Request->SetVerb(TEXT("POST"));
		Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
		Request->SetHeader(TEXT("Accept"), TEXT("application/json"));
		// In place of the engine's default agent, which names the game build and the system
		Request->SetHeader(TEXT("User-Agent"), FString(OwnMod) + TEXT("/") + Own);
		Request->SetContentAsString(Query);
		Request->SetTimeout(TimeoutSec);
		Request->SetDelegateThreadPolicy(EHttpRequestDelegateThreadPolicy::CompleteOnGameThread);
		// The body comes on the HTTP thread into this buffer: past the cap the transfer stops (a short write ends it), so a huge answer
		// never sits whole in memory
		struct FBody
		{
			FCriticalSection Lock;
			TArray<uint8> Bytes;
			bool bTooBig = false;
		};
		const TSharedRef<FBody, ESPMode::ThreadSafe> Body = MakeShared<FBody, ESPMode::ThreadSafe>();
		Request->SetResponseBodyReceiveStreamDelegateV2(FHttpRequestStreamDelegateV2::CreateLambda([Body](void* Data, int64& InOutLength)
		{
			FScopeLock Guard(&Body->Lock);
			if (Body->bTooBig || Body->Bytes.Num() + InOutLength > MaxAnswerBytes)
			{
				Body->bTooBig = true;
				InOutLength = 0;
				return;
			}
			Body->Bytes.Append(static_cast<const uint8*>(Data), static_cast<int32>(InOutLength));
		}));
		const TWeakObjectPtr<UAreaActionsWorldModule> Weak(Module);
		Request->OnProcessRequestComplete().BindLambda([Weak, Mods, Body](FHttpRequestPtr, FHttpResponsePtr Response, bool bProcessed)
		{
			TArray<uint8> Bytes;
			bool bTooBig = false;
			{
				FScopeLock Guard(&Body->Lock);
				Bytes = MoveTemp(Body->Bytes);
				bTooBig = Body->bTooBig;
			}
			FString Why;
			TMap<FString, FString> Latest;
			if (bTooBig)
			{
				Why = FString::Printf(TEXT("the answer passed %d bytes and was cut off"), MaxAnswerBytes);
			}
			else if (!bProcessed || !Response.IsValid())
			{
				Why = TEXT("no answer from ficsit.app (no network?)");
			}
			else if (!ReadLatest(Response->GetResponseCode(), Bytes, Mods, Latest, Why))
			{
				Why = TEXT("unusable answer: ") + Why;
			}
			if (!Why.IsEmpty())
			{
				LastFailure = Why;
				UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: %s, no window"), *Why);
				return;
			}
			KnownLatest = Latest;
			bKnown = true;
			if (Weak.IsValid())
			{
				Offer(Weak.Get(), Mods);
			}
		});
		// The names only: what goes out besides the question
		TArray<FString> Names;
		for (const FString& Header : Request->GetAllHeaders())
		{
			FString Name;
			Names.Add(Header.Split(TEXT(":"), &Name, nullptr) ? Name : Header);
		}
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: asking %s, headers %s: %s"), *Address, *FString::Join(Names, TEXT(", ")), *Query);
		Request->ProcessRequest();
		return EStart::Asked;
	}

	void Closed()
	{
		const bool bWritten = WriteDismissed(Shown);
		UE_LOG(LogAreaActionsCpp, Display, TEXT("Update check: notice closed, %d versions %s %s"), Shown.Num(), bWritten ? TEXT("remembered in") : TEXT("not remembered, no write to"),
			*FPaths::GetCleanFilename(DismissedPath()));
		Shown.Reset();
	}
}

#include "AreaActionsTests.h"

#if AA_WITH_TESTS

#include "AreaActionBase.h"
#include "Algo/Count.h"
#include "Algo/Transform.h"
#include "AreaActionsBuildings.h"
#include "AreaActionsCopy.h"
#include "Hologram/FGHologram.h"
#include "Buildables/FGBuildableDroneStation.h"
#include "Buildables/FGBuildablePipeReservoir.h"
#include "Buildables/FGBuildablePortalBase.h"
#include "Buildables/FGBuildableResourceExtractorBase.h"
#include "FGDroneStationInfo.h"
#include "FGDroneVehicle.h"
#include "FGWaterVolume.h"
#include "FGBlueprintProxy.h"
#include "Buildables/FGBuildableLadder.h"
#include "Buildables/FGBuildableElevator.h"
#include "Buildables/FGBuildableElevatorFloorStop.h"
#include "FGElevatorCabin.h"
#include "FGElevatorTypes.h"
#include "WheeledVehicles/FGVehiclePathNode.h"
#include "WheeledVehicles/FGWheeledVehicle.h"
#include "WheeledVehicles/FGWheeledVehicleIdentifier.h"
#include "WheeledVehicles/FGVehiclePathSegment.h"
#include "FGRailroadTimeTable.h"
#include "FGRailroadVehicle.h"
#include "FGTrain.h"
#include "Internationalization/Regex.h"
#include "Resources/FGResourceNode.h"
#include "WheeledVehicles/FGDockingStationIdentifier.h"
#include "Buildables/FGBuildablePole.h"
#include "Buildables/FGBuildableRailroadSignal.h"
#include "Buildables/FGBuildableRailroadStation.h"
#include "Buildables/FGBuildableRailroadSwitchControl.h"
#include "FGTrainStationIdentifier.h"
#include "FGConstructionMessageInterface.h"
#include "Buildables/FGBuildableConveyorLift.h"
#include "Buildables/FGBuildablePipeline.h"
#include "Buildables/FGBuildablePipeBase.h"
#include "Buildables/FGBuildableTrainPlatform.h"
#include "Buildables/FGBuildableRailroadTrack.h"
#include "FGFactoryConnectionComponent.h"
#include "FGPipeConnectionComponent.h"
#include "FGRailroadTrackConnectionComponent.h"
#include "FGSplineBuildableInterface.h"
#include "FGTrainPlatformConnection.h"
#include "Buildables/FGBuildableConveyorBelt.h"
#include "Equipment/FGChainsaw.h"
#include "Equipment/FGWeapon.h"
#include "AreaActionsJobs.h"
#include "Algo/AnyOf.h"
#include "Async/Async.h"
#include "HAL/PlatformStackWalk.h"
#include <atomic>
#include "Blueprint/WidgetTree.h"
#include "Blueprint/WidgetBlueprintGeneratedClass.h"
#include "Components/NamedSlotInterface.h"
#include "Components/PanelWidget.h"
#include "Components/VerticalBox.h"
#include "Buildables/FGBuildablePowerPole.h"
#include "Buildables/FGBuildableWire.h"
#include "FGPowerConnectionComponent.h"
#include "HAL/IConsoleManager.h"
#include "Buildables/FGBuildableBlueprintDesigner.h"
#include "Buildables/FGBuildableCalendar.h"
#include "Buildables/FGBuildableGenerator.h"
#include "Buildables/FGBuildableHubTerminal.h"
#include "Buildables/FGBuildableTradingPost.h"
#include "Components/CheckBox.h"
#include "Components/EditableTextBox.h"
#include "FGCentralStorageSubsystem.h"
#include "FGGameState.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "FGBlueprintFunctionLibrary.h"
#include "FGBuildableBeam.h"
#include "FGLightweightBuildableSubsystem.h"
#include "FGSaveSession.h"
#include "FGSaveSystem.h"
#include "AreaActionsEquipment.h"
#include "AreaActionsSimpleActions.h"
#include "AbstractInstanceManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AreaActionsTypes.h"
#include "Blueprint/UserWidget.h"
#include "Buildables/FGBuildableDockingStation.h"
#include "Buildables/FGBuildableManufacturer.h"
#include "Buildables/FGBuildableStorage.h"
#include "Buildables/FGBuildableTrainPlatformCargo.h"
#include "Components/Button.h"
#include "EngineUtils.h"
#include "FGCrate.h"
#include "AkComponent.h"
#include "UI/FGInteractWidget.h"
#include "FGHUD.h"
#include "FGHUDBase.h"
#include "UI/FGBaseUI.h"
#include "UI/FGPopupWidget.h"
#include "UI/FGGameUI.h"
#include "FGItemPickup_Spawnable.h"
#include "FGRecipe.h"
#include "FGRecipeManager.h"
#include "Misc/App.h"
#include "FGGameViewportClient.h"
#include "Patching/NativeHookManager.h"
#if PLATFORM_WINDOWS
#include "Windows/WindowsHWrapper.h"
#endif
#include "AreaActionsInstanceModule.h"
#include "AreaActionsPopupBase.h"
#include "AreaActionsWindows.h"
#include "Buildables/FGBuildable.h"
#include "Components/ListView.h"
#include "Framework/Application/SlateApplication.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Engine/GameViewportClient.h"
#include "Widgets/SViewport.h"
#include "Widgets/SWindow.h"
#include "GenericPlatform/GenericWindow.h"
#include "FGBuildableSubsystem.h"
#include "FGCharacterPlayer.h"
#include "FGInventoryComponentEquipment.h"
#include "InputKeyEventArgs.h"
#include "Interfaces/IPluginManager.h"
#include "Resources/FGItemDescriptor.h"
#include "Resources/FGPowerShardDescriptor.h"
#include "AreaActionsLog.h"
#include "AreaActionsRCO.h"
#include "AreaActionsServerSubsystem.h"
#include "AreaActionsWorldModule.h"
#include "AreaActionsSettings.h"
#include "UnrealClient.h"
#include "Components/LineBatchComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/ShapeComponent.h"
#include "Engine/SceneCapture2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "TextureResource.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "Equipment/FGBuildGun.h"
#include "Equipment/FGBuildGunBuild.h"
#include "Equipment/FGBuildGunDismantle.h"
#include "FGSchematic.h"
#include "FGSchematicManager.h"
#include "FGUnlockSubsystem.h"
#include "Resources/FGBuildingDescriptor.h"
#include "Containers/Ticker.h"
#include "Misc/CoreDelegates.h"
#include "UObject/UObjectGlobals.h"
#include "Engine/World.h"
#include "GenericPlatform/GenericPlatformMisc.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/OutputDeviceRedirector.h"
#include "Misc/FileHelper.h"
#include "AreaActionsConfig.h"
#include "Configuration/Properties/ConfigPropertyInteger.h"
#include "Configuration/Properties/ConfigPropertySection.h"
#include "AreaActionsUpdateCheck.h"
#include "HAL/PlatformMisc.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"
#include "Misc/ConfigCacheIni.h"
#if !UE_SERVER
#include "FGServerManager.h"
#include "FGServerObject.h"
#endif
#if UE_SERVER
#include "FGServerSubsystem.h"
#endif

namespace
{
	enum class EStep : uint8 { Next, Wait };
	// AA-132: every game a test opens plays in one session, one group in the load menu
	const TCHAR* const TestSessionOption = TEXT("?sessionName=Testy AreaActionsReborn");
	// Two game instances: who runs a step
	enum class ESide : uint8 { Each, Host, Client };

	struct FRun;
	using FStepFn = TFunction<EStep(FRun&)>;

	struct FRun
	{
		FString Name;
		TWeakObjectPtr<UWorld> World;
		TArray<FStepFn> Steps;
		int32 Index = 0;
		int32 Passed = 0;
		int32 Total = 0;
		double Started = 0.0;
		uint64 StartFrame = 0;
		double StepStarted = 0.0;
		// A step that waits longer than this fails the scenario
		double StepTimeoutSec = 30.0;
		bool bStarted = false;
		bool bEnded = false;
		// Scenario state shared between steps
		int32 PongToken = 0;
		bool bPongSeen = false;
		FDelegateHandle PongHandle;
		// Longest game frame while bMeasureFrames is on (W5). The frame it goes off in counts too (AA-111): its length is known only in the
		// next frame, so the steps after the one that turned it off run then
		bool bMeasureFrames = false;
		bool bMeasureLastFrame = false;
		double MaxFrameMs = 0.0;
		// AA-124: the longest time the mod's own code took in one of those frames (FAreaActionsModTime); W5 counts this, the whole frame
		// is information only
		double MaxModMs = 0.0;
		// Save, back to the menu and load in this process: the run waits for the next game world (StartFromCommandLine hands it over)
		bool bAwaitWorld = false;
		double AwaitStarted = 0.0;
		FString LoadSave;
		bool bLoadIssued = false;
		// The longest the way through the menu into the next world may take
		double AwaitTimeoutSec = 180.0;
		// Runs every tick in the main menu before the load is issued, until it returns true (ThreeLoads: what is left of the last world)
		TFunction<bool(FRun&, UWorld*)> OnMenu;

		void Step(const FString& Text) const
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s step %s"), *Name, *Text);
		}

		bool Check(bool bOk, const FString& What)
		{
			if (bDry)
			{
				// A try that does not count (see Eventually)
				DryFails += bOk ? 0 : 1;
				return bOk;
			}
			++Total;
			Passed += bOk ? 1 : 0;
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s check %s %s"), *Name, bOk ? TEXT("PASS") : TEXT("FAIL"), *What);
			return bOk;
		}

		// Two game instances on one computer (AA-040), scenarios named MP_<name>: the host and the client (-AATestRole=client) hold the same
		// list of steps and each runs the steps marked for its side; at every change of side they wait for each other. The client's player
		// runs the action and the host builds and checks the world, unless bPeerActs is off (the host acts, the client watches).
		bool bMp = false;
		bool bClient = false;
		// A dedicated server in the host's place (AA-050): it has no player of its own
		bool bDedicated = false;
		bool bPeerActs = true;
		// The scenario's name without MP_ or MP_Host
		FString Scenario;
		// Checks made while this is on neither count nor log, only DryFails says how many would fail
		bool bDry = false;
		int32 DryFails = 0;
		// Client: buildings of the scene this game has not got from the host (see SpawnBuildable)
		int32 Missing = 0;
		// Host: the client's game left on purpose, nothing waits for it any more
		bool bPeerLeft = false;
		// While the steps are listed: the ones from here on come after the client has left (the host's own player acts)
		bool bBuildAfterLeave = false;
		TArray<TPair<int32, ESide>> Marks;
		// Host: the client's controller
		TWeakObjectPtr<APlayerController> Peer;
		bool bLinked = false;
		double Created = 0.0;
		double LastHello = 0.0;
		FDelegateHandle LinkHandle;
		// The acting player's place, the same numbers in both games: every scene is laid out from it
		FVector Origin = FVector::ZeroVector;
		// The last section the other game reported done, the sections this game reported, values the other game sent (by kind)
		int32 OtherDone = -1;
		TSet<int32> Sent;
		TMap<int32, int32> Shared;
		// Most mod windows, tool indicators and action actors alive in this game at once (AA-040 point 2)
		int32 MaxWindows = 0, MaxIndicators = 0, MaxActions = 0, MaxGhosts = 0;
		// Mod windows, and tool indicators, the player who does not act has of their own: the display of a tool in hand, the marker at its aim
		int32 OwnWindows = 0;

		double Now() const { return FPlatformTime::Seconds(); }
		UWorld* GetWorld() const { return World.Get(); }
		// This game's own player; a dedicated server has none (its first controller is a client's)
		APlayerController* GetLocalPlayer() const { return World.IsValid() && !bDedicated ? UGameplayStatics::GetPlayerController(World.Get(), 0) : nullptr; }
		// The player the scenario is about: the one who has the tool and runs the action
		APlayerController* GetPlayer() const { return bMp && !bClient && bPeerActs ? Peer.Get() : GetLocalPlayer(); }
		// This game runs the action's windows
		bool Acts() const { return !bMp || bClient == bPeerActs; }
		// Where the acting player stands, the same in both games (the crates of an action land next to it)
		FVector ActingPlace() const { return bMp ? Origin : GetPlayer()->GetPawn()->GetActorLocation(); }
	};

	TUniquePtr<FRun> Run;
	// AA-114: focus losses the test mode kept from the game
	int32 FocusLossesKept = 0;
	double LastPauseClosed = -10.0;

	// AA-116: -AATestSeries=<A,B,...>: the single-player scenarios of one game process, one after another, back to the main menu
	// between them. The list holds this process's scenarios from the first (-AATest= names the same one)
	TArray<FString> Series;
	int32 SeriesIndex = 0;
	// The last scenario ended and the next one waits for its new game world
	bool bSeriesNext = false;

	// AA-124: the window that has the focus now: its process, process id and title
	FString ForegroundWindowText()
	{
#if PLATFORM_WINDOWS
		HWND Window = ::GetForegroundWindow();
		if (!Window)
		{
			return TEXT("no window");
		}
		DWORD Pid = 0;
		::GetWindowThreadProcessId(Window, &Pid);
		WCHAR Title[256] = {};
		::GetWindowTextW(Window, Title, UE_ARRAY_COUNT(Title));
		FString Process = TEXT("unknown process");
		if (HANDLE Handle = ::OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, false, Pid))
		{
			WCHAR Path[MAX_PATH] = {};
			DWORD Size = MAX_PATH;
			if (::QueryFullProcessImageNameW(Handle, 0, Path, &Size))
			{
				Process = FPaths::GetCleanFilename(FString(Path));
			}
			::CloseHandle(Handle);
		}
		// Another program's title is untrusted text in the log: printable ASCII only, and no AATEST (it would fake a test line)
		FString Clean = FString(Title).Left(80);
		for (TCHAR& C : Clean)
		{
			if (C < 32 || C > 126)
			{
				C = TEXT('?');
			}
		}
		Clean.ReplaceInline(TEXT("AATEST"), TEXT("AA-TEST"), ESearchCase::IgnoreCase);
		return FString::Printf(TEXT("%s, pid %u%s, title '%s'"), *Process, static_cast<uint32>(Pid), Pid == ::GetCurrentProcessId() ? TEXT(" (this game)") : TEXT(""),
			*Clean);
#else
		return TEXT("not known on this platform");
#endif
	}

#if PLATFORM_WINDOWS
	// AA-124: a small window of this process that takes the focus from the game's, as another program's window would
	HWND FocusHelper = nullptr;

	// Windows lets a process take the focus only while it has it or got the last input: the test borrows the input state of the window
	// that has the focus now (a window of another program, when the game is not in front) for the switch
	bool ForceForeground(HWND Window)
	{
		HWND Front = ::GetForegroundWindow();
		const DWORD Own = ::GetCurrentThreadId();
		const DWORD Theirs = Front ? ::GetWindowThreadProcessId(Front, nullptr) : 0;
		// A hung window's thread would hang this one too once their input is joined
		const bool bAttached = Theirs && Theirs != Own && !::IsHungAppWindow(Front) && ::AttachThreadInput(Own, Theirs, true);
		::BringWindowToTop(Window);
		const bool bTaken = ::SetForegroundWindow(Window) != 0 && ::GetForegroundWindow() == Window;
		if (bAttached)
		{
			::AttachThreadInput(Own, Theirs, false);
		}
		return bTaken;
	}

	// The game's own window in front first, so that the helper takes the focus from the game and not from another program
	bool BringGameToFront()
	{
		const TSharedPtr<SWindow> Main = GEngine && GEngine->GameViewport ? GEngine->GameViewport->GetWindow() : nullptr;
		const TSharedPtr<FGenericWindow> Native = Main ? Main->GetNativeWindow() : nullptr;
		HWND Game = Native ? static_cast<HWND>(Native->GetOSWindowHandle()) : nullptr;
		return Game && (::GetForegroundWindow() == Game || ForceForeground(Game));
	}

	bool ShowFocusHelper()
	{
		static const WCHAR* const ClassName = L"AreaActionsTestFocusHelper";
		static bool bRegistered = false;
		if (!bRegistered)
		{
			WNDCLASSW Class = {};
			Class.lpfnWndProc = ::DefWindowProcW;
			Class.hInstance = ::GetModuleHandleW(nullptr);
			Class.lpszClassName = ClassName;
			bRegistered = ::RegisterClassW(&Class) != 0;
		}
		FocusHelper = FocusHelper ? FocusHelper : ::CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, ClassName, L"Area Actions test focus helper", WS_POPUP | WS_VISIBLE,
			0, 0, 64, 64, nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr);
		return FocusHelper && ForceForeground(FocusHelper);
	}

	void HideFocusHelper()
	{
		if (FocusHelper)
		{
			::DestroyWindow(FocusHelper);
			FocusHelper = nullptr;
		}
	}
#else
	bool BringGameToFront() { return false; }
	bool ShowFocusHelper() { return false; }
	void HideFocusHelper() {}
#endif

	// The steps added from here on belong to Side (two game instances; one game alone runs them all)
	void Mark(FRun& R, ESide Side)
	{
		R.Marks.Emplace(R.Steps.Num(), Side);
	}

	// Messages between the two games ride on the RCO's ping and its answer, which a game without the test mode has as well: 5 bits of
	// kind, 24 bits of value, one bit per direction (the server echoes every ping, and Smoke pings with plain numbers)
	constexpr int32 FromClient = 1 << 30, FromHost = 1 << 29;
	// Kinds 1 to 30 carry values (FRun::Shared)
	constexpr int32 MsgSection = 0, MsgHello = 31;
	constexpr int32 MsgOriginX = 1, MsgOriginY = 2, MsgOriginZ = 3;
	// Host to client: the number of items the result must name; the largest crate's stacks, items, contents hash and place
	constexpr int32 MsgExpected = 4, MsgCrateStacks = 5, MsgCrateItems = 6, MsgCrateHash = 7, MsgCrateX = 8, MsgCrateY = 9, MsgCrateZ = 10;
	// Client to host: what the client saw in that crate after opening it
	constexpr int32 MsgSeenStacks = 11, MsgSeenItems = 12, MsgSeenHash = 13;

	void Send(FRun& R, int32 Kind, int32 Value)
	{
		const int32 Token = (Kind << 24) | (Value & 0xFFFFFF);
		if (R.bClient)
		{
			if (UAreaActionsRCO* Rco = UAreaActionsRCO::Of(R.GetLocalPlayer()))
			{
				Rco->ServerPing(FromClient | Token);
			}
		}
		else if (UAreaActionsRCO* Rco = UAreaActionsRCO::Of(R.Peer.Get()))
		{
			Rco->ClientPong(FromHost | Token);
		}
	}

	void Receive(FRun& R, int32 Token)
	{
		const int32 Kind = (Token >> 24) & 31;
		int32 Value = Token & 0xFFFFFF;
		if (Value & 0x800000)
		{
			Value -= 0x1000000;
		}
		if (Kind == MsgSection)
		{
			R.OtherDone = FMath::Max(R.OtherDone, Value);
		}
		else if (Kind == MsgHello)
		{
			R.bLinked = true;
		}
		else
		{
			R.Shared.Add(Kind, Value);
		}
	}

	// Splits the steps by their marks: this game keeps its own, and at the end of every section tells the other game and waits for it
	void ApplySides(FRun& R)
	{
		TArray<FStepFn> Out;
		if (R.Marks.IsEmpty() || R.Marks[0].Key > 0)
		{
			R.Marks.Insert(TPair<int32, ESide>(0, ESide::Each), 0);
		}
		for (int32 Section = 0; Section < R.Marks.Num(); ++Section)
		{
			const int32 From = R.Marks[Section].Key;
			const int32 To = R.Marks.IsValidIndex(Section + 1) ? R.Marks[Section + 1].Key : R.Steps.Num();
			if (From == To)
			{
				continue;
			}
			const ESide Side = R.Marks[Section].Value;
			const bool bMine = Side == ESide::Each || (Side == ESide::Client) == R.bClient;
			const bool bOthers = Side == ESide::Each || (Side == ESide::Client) != R.bClient;
			for (int32 Index = From; bMine && Index < To; ++Index)
			{
				Out.Add(R.Steps[Index]);
			}
			Out.Add([Section, bMine, bOthers](FRun& Self)
			{
				if (bMine && !Self.Sent.Contains(Section))
				{
					Self.Sent.Add(Section);
					Send(Self, MsgSection, Section);
				}
				return bOthers && !Self.bPeerLeft && Self.OtherDone < Section ? EStep::Wait : EStep::Next;
			});
		}
		R.Steps = MoveTemp(Out);
	}

	void AddSmoke(FRun& R, bool bFailOnPurpose)
	{
		R.Steps.Add([](FRun& Self)
		{
			constexpr uint8 All = (1 << 0) | (1 << 1) | (1 << 2);
			Self.Check(UAreaActionsInstanceModule::PhasesSeen == All, FString::Printf(TEXT("instance module phases 0x%x"), UAreaActionsInstanceModule::PhasesSeen));
			Self.Check(UAreaActionsWorldModule::PhasesSeen == All, FString::Printf(TEXT("world module phases 0x%x"), UAreaActionsWorldModule::PhasesSeen));
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			// The RCO comes with the player controller, a moment after the world starts
			UAreaActionsRCO* Rco = UAreaActionsRCO::Of(Self.GetPlayer());
			if (!Rco)
			{
				return EStep::Wait;
			}
			Self.Check(true, TEXT("local player's RCO"));
			Self.PongToken = 1000 + FMath::RandRange(0, 8999);
			Self.PongHandle = Rco->OnPong.AddLambda([Token = Self.PongToken](int32 Got)
			{
				if (Run && Got == Token)
				{
					Run->bPongSeen = true;
				}
			});
			Self.Step(FString::Printf(TEXT("ServerPing %d"), Self.PongToken));
			Rco->ServerPing(Self.PongToken);
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			if (!Self.bPongSeen)
			{
				return EStep::Wait;
			}
			Self.Check(true, FString::Printf(TEXT("ClientPong %d"), Self.PongToken));
			if (UAreaActionsRCO* Rco = UAreaActionsRCO::Of(Self.GetPlayer()))
			{
				Rco->OnPong.Remove(Self.PongHandle);
			}
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			const bool bServer = World && World->GetNetMode() != NM_Client;
			Self.Check(!bServer || AAreaActionsServerSubsystem::Get(World) != nullptr, FString::Printf(TEXT("server subsystem (net mode %d)"), World ? static_cast<int32>(World->GetNetMode()) : -1));
			return EStep::Next;
		});
		if (bFailOnPurpose)
		{
			R.Steps.Add([](FRun& Self)
			{
				Self.Check(false, TEXT("deliberate failure"));
				return EStep::Next;
			});
		}
	}

	// --- The tool (AA-005): the Blueprint's own variables and events, read and called by name ---

	const TCHAR* ToolItem = TEXT("/AreaActionsReborn/Equipment/AreaActions/Desc_AreaActions.Desc_AreaActions_C");
	const TCHAR* StateEnum = TEXT("/AreaActionsReborn/Equipment/AreaActions/AreaBuildingStateEnum.AreaBuildingStateEnum");

	AFGCharacterPlayer* GetCharacter(const FRun& R)
	{
		APlayerController* Player = R.GetPlayer();
		return Player ? Cast<AFGCharacterPlayer>(Player->GetPawn()) : nullptr;
	}

	AAreaActionsEquipment* GetTool(const FRun& R)
	{
		AFGCharacterPlayer* Character = GetCharacter(R);
		if (!Character)
		{
			return nullptr;
		}
		for (AFGEquipment* Equipment : Character->GetActiveEquipments())
		{
			if (AAreaActionsEquipment* Tool = Cast<AAreaActionsEquipment>(Equipment))
			{
				return Tool;
			}
		}
		return nullptr;
	}

	int32 ArrayNum(UObject* Object, const TCHAR* Name)
	{
		FArrayProperty* Property = Object ? FindFProperty<FArrayProperty>(Object->GetClass(), Name) : nullptr;
		return Property ? FScriptArrayHelper(Property, Property->ContainerPtrToValuePtr<void>(Object)).Num() : -1;
	}

	TArray<FVector> VectorArray(UObject* Object, const TCHAR* Name)
	{
		FArrayProperty* Property = Object ? FindFProperty<FArrayProperty>(Object->GetClass(), Name) : nullptr;
		return Property ? *Property->ContainerPtrToValuePtr<TArray<FVector>>(Object) : TArray<FVector>();
	}

	double DoubleValue(UObject* Object, const TCHAR* Name)
	{
		FDoubleProperty* Property = Object ? FindFProperty<FDoubleProperty>(Object->GetClass(), Name) : nullptr;
		return Property ? Property->GetPropertyValue_InContainer(Object) : NAN;
	}

	UObject* ObjectValue(UObject* Object, const TCHAR* Name)
	{
		FObjectPropertyBase* Property = Object ? FindFProperty<FObjectPropertyBase>(Object->GetClass(), Name) : nullptr;
		return Property ? Property->GetObjectPropertyValue_InContainer(Object) : nullptr;
	}

	TArray<UUserWidget*> NamedButtons(UUserWidget* Window, const FString& Prefix);

	// The tool's state, as the menu's state list sets it: the Blueprint event SelectBuildStatus(BuildingState)
	bool SelectState(UObject* Tool, const TCHAR* Enumerator)
	{
		const UEnum* Enum = LoadObject<UEnum>(nullptr, StateEnum);
		UFunction* Function = Tool ? Tool->FindFunction(TEXT("SelectBuildStatus")) : nullptr;
		const int64 Value = Enum ? Enum->GetValueByNameString(Enumerator) : INDEX_NONE;
		if (!Function || Value == INDEX_NONE)
		{
			return false;
		}
		TArray<uint8> Params;
		Params.SetNumZeroed(Function->ParmsSize);
		for (TFieldIterator<FProperty> It(Function); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
		{
			if (FByteProperty* Byte = CastField<FByteProperty>(*It))
			{
				Byte->SetPropertyValue_InContainer(Params.GetData(), static_cast<uint8>(Value));
			}
			else if (FEnumProperty* EnumProperty = CastField<FEnumProperty>(*It))
			{
				EnumProperty->GetUnderlyingProperty()->SetIntPropertyValue(EnumProperty->ContainerPtrToValuePtr<void>(Params.GetData()), Value);
			}
		}
		Tool->ProcessEvent(Function, Params.GetData());
		return true;
	}

	// A real key press of the local player, through the player controller's input as the keyboard and mouse send it
	void PressKey(const FRun& R, const FKey& Key)
	{
		APlayerController* Player = R.GetPlayer();
		FViewport* Viewport = GEngine && GEngine->GameViewport ? GEngine->GameViewport->Viewport : nullptr;
		Player->InputKey(FInputKeyEventArgs(Viewport, FInputDeviceId::CreateFromInternalId(0), Key, IE_Pressed));
		Player->InputKey(FInputKeyEventArgs(Viewport, FInputDeviceId::CreateFromInternalId(0), Key, IE_Released));
	}

	// Turns the camera to look at a point; the tool's raycast starts at the camera
	void LookAt(const FRun& R, const FVector& Target)
	{
		APlayerController* Player = R.GetPlayer();
		Player->SetControlRotation((Target - Player->PlayerCameraManager->GetCameraLocation()).Rotation());
	}

	// Ends a frame measurement (W5); the next step sees the frame this one ran in
	FStepFn StopMeasuring()
	{
		return [](FRun& Self)
		{
			Self.bMeasureFrames = false;
			return EStep::Next;
		};
	}

	// Waits a few frames (the camera manager and widgets update on the next ticks)
	FStepFn WaitFrames(int32 Frames)
	{
		return [Frames, Until = TSharedRef<uint64>(MakeShared<uint64>(0))](FRun& Self) mutable
		{
			if (*Until == 0)
			{
				*Until = GFrameCounter + Frames;
			}
			if (GFrameCounter < *Until)
			{
				return EStep::Wait;
			}
			*Until = 0;
			return EStep::Next;
		};
	}

	FStepFn WaitSeconds(double Seconds)
	{
		return [Seconds, Since = MakeShared<double>(0.0)](FRun& Self)
		{
			*Since = *Since > 0.0 ? *Since : Self.Now();
			if (Self.Now() - *Since < Seconds)
			{
				return EStep::Wait;
			}
			*Since = 0.0;
			return EStep::Next;
		};
	}

	// Waits until the game has settled after a scene was built (streaming, first loads of meshes and materials): Frames frames in a row under
	// 50 ms, at most 25 s (the step timeout is 30 s), so W5 measures the job and not the scene's own hitches
	FStepFn WaitCalm(int32 Frames)
	{
		struct FState { int32 Calm = 0; double Start = 0.0; };
		return [Frames, State = MakeShared<FState>()](FRun& Self) mutable
		{
			if (State->Start == 0.0)
			{
				State->Start = FPlatformTime::Seconds();
				State->Calm = 0;
			}
			State->Calm = FApp::GetDeltaTime() < 0.05 ? State->Calm + 1 : 0;
			const double Waited = FPlatformTime::Seconds() - State->Start;
			if (State->Calm < Frames && Waited < 25.0)
			{
				return EStep::Wait;
			}
			Self.Step(FString::Printf(TEXT("game settled: %d calm frames after %.1f s"), State->Calm, Waited));
			State->Start = 0.0;
			return EStep::Next;
		};
	}

	bool GroundBelow(UWorld* World, const FVector& Point, FVector& OutGround)
	{
		FHitResult Hit;
		FCollisionQueryParams Params(TEXT("AATest"), false);
		if (APlayerController* Player = UGameplayStatics::GetPlayerController(World, 0))
		{
			Params.AddIgnoredActor(Player->GetPawn());
		}
		if (!World->LineTraceSingleByChannel(Hit, Point + FVector(0, 0, 5000), Point - FVector(0, 0, 5000), ECC_WorldStatic, Params))
		{
			return false;
		}
		OutGround = Hit.Location;
		return true;
	}

	// AA-077: every scenario starts at the same place, whatever start a new game picks. A flat meadow where the tool's clicks and the
	// scenes worked in the runs of chats 04 and 05; the player looks along +X.
	const FVector2D TestPlace(-246000.0, -62600.0);

	bool TraceGround(UWorld* World, const FVector2D& At, FHitResult& Hit)
	{
		FCollisionQueryParams Params(TEXT("AATestPlace"), false);
		if (APlayerController* Player = UGameplayStatics::GetPlayerController(World, 0))
		{
			Params.AddIgnoredActor(Player->GetPawn());
		}
		return World->LineTraceSingleByChannel(Hit, FVector(At, 100000.0), FVector(At, -100000.0), ECC_WorldStatic, Params);
	}

	// The side whose player has the tool and runs the action
	ESide ActSide(const FRun& R)
	{
		return R.bPeerActs && !R.bBuildAfterLeave ? ESide::Client : ESide::Host;
	}

	// One step of the host alone (the world's truth: building, inventories), or of both games; the steps after it are the acting player's again
	void AddHost(FRun& R, FStepFn Fn)
	{
		Mark(R, ESide::Host);
		R.Steps.Add(MoveTemp(Fn));
		Mark(R, ActSide(R));
	}

	void AddBoth(FRun& R, FStepFn Fn)
	{
		Mark(R, ESide::Each);
		R.Steps.Add(MoveTemp(Fn));
		Mark(R, ActSide(R));
	}

	// A step of checks alone (no side effects, always Next). The client's game sees the world through replication, which takes a moment:
	// there the checks are tried without counting until none fails, at most 15 s, and then count as they are
	FStepFn Eventually(FStepFn Fn)
	{
		return [Fn = MoveTemp(Fn), Since = MakeShared<double>(0.0)](FRun& Self)
		{
			if (!Self.bClient)
			{
				return Fn(Self);
			}
			*Since = *Since > 0.0 ? *Since : Self.Now();
			Self.bDry = true;
			Self.DryFails = 0;
			Fn(Self);
			Self.bDry = false;
			if (Self.DryFails > 0 && Self.Now() - *Since < 15.0)
			{
				return EStep::Wait;
			}
			Self.Step(FString::Printf(TEXT("replication waited for %.1f s"), Self.Now() - *Since));
			*Since = 0.0;
			return Fn(Self);
		};
	}

	// The checks after an action, in both games: each checks what it knows (Self.Acts(): the result's message; !Self.bClient: inventories)
	void AddChecks(FRun& R, FStepFn Fn)
	{
		AddBoth(R, Eventually(MoveTemp(Fn)));
	}

	// Two games: the host puts the acting player at the test place and the other one 40 m behind it (the scenes lie ahead, along +X),
	// and sends the place; the client waits until it stands where the host put it
	void AddMpPlace(FRun& R)
	{
		Mark(R, ESide::Host);
		R.Steps.Add([](FRun& Self)
		{
			AFGCharacterPlayer* Own = Self.GetLocalPlayer() ? Cast<AFGCharacterPlayer>(Self.GetLocalPlayer()->GetPawn()) : nullptr;
			if ((!Own && !Self.bDedicated) || !Self.Peer.IsValid() || !Cast<AFGCharacterPlayer>(Self.Peer->GetPawn()))
			{
				return EStep::Wait;
			}
			if (!Own)
			{
				// A dedicated server holds the whole map: the place is traced at once, the client's player goes there in the next step
				return EStep::Next;
			}
			// The host's own character goes first: the ground there streams in around it
			Self.Step(FString::Printf(TEXT("host to X=%.0f Y=%.0f from %s"), TestPlace.X, TestPlace.Y, *Own->GetActorLocation().ToCompactString()));
			Own->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
			Own->TeleportTo(FVector(TestPlace, 30000.0), FRotator::ZeroRotator);
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			FHitResult Hit, BehindHit;
			AFGCharacterPlayer* Own = Self.GetLocalPlayer() ? Cast<AFGCharacterPlayer>(Self.GetLocalPlayer()->GetPawn()) : nullptr;
			AFGCharacterPlayer* Theirs = Self.Peer.IsValid() ? Cast<AFGCharacterPlayer>(Self.Peer->GetPawn()) : nullptr;
			const FVector2D Behind(TestPlace.X - 4000.0, TestPlace.Y);
			if ((!Own && !Self.bDedicated) || !Theirs || !TraceGround(Self.GetWorld(), TestPlace, Hit) || !TraceGround(Self.GetWorld(), Behind, BehindHit))
			{
				return EStep::Wait;
			}
			const double Up = Theirs->GetSimpleCollisionHalfHeight() + 20.0;
			// Whole centimetres: the place travels as three numbers
			Self.Origin = FVector(TestPlace.X, TestPlace.Y, FMath::RoundToDouble(Hit.Location.Z + Up));
			AFGCharacterPlayer* Acting = Self.bPeerActs ? Theirs : Own;
			AFGCharacterPlayer* Watching = Self.bPeerActs ? Own : Theirs;
			if (Own)
			{
				Own->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
				Self.GetLocalPlayer()->SetControlRotation(FRotator::ZeroRotator);
			}
			if (Watching)
			{
				Watching->TeleportTo(BehindHit.Location + FVector(0, 0, Up), FRotator::ZeroRotator);
			}
			Acting->TeleportTo(Self.Origin, FRotator::ZeroRotator);
			Send(Self, MsgOriginX, FMath::RoundToInt32(Self.Origin.X));
			Send(Self, MsgOriginY, FMath::RoundToInt32(Self.Origin.Y));
			Send(Self, MsgOriginZ, FMath::RoundToInt32(Self.Origin.Z));
			Self.Check(true, FString::Printf(TEXT("place %s for the %s's player, the other one at %s"), *Self.Origin.ToCompactString(), Self.bPeerActs ? TEXT("client") : TEXT("host"),
				Watching ? *Watching->GetActorLocation().ToCompactString() : TEXT("none (dedicated server)")));
			return EStep::Next;
		});
		Mark(R, ESide::Client);
		R.Steps.Add([Calm = MakeShared<int32>(0)](FRun& Self)
		{
			Self.Origin = FVector(Self.Shared.FindRef(MsgOriginX), Self.Shared.FindRef(MsgOriginY), Self.Shared.FindRef(MsgOriginZ));
			const AFGCharacterPlayer* Own = GetCharacter(Self);
			const FVector Want = Self.Origin - FVector(Self.bPeerActs ? 0.0 : 4000.0, 0.0, 0.0);
			// Standing there on ground that has streamed in, for half a second
			const bool bThere = Own && FVector::Dist2D(Own->GetActorLocation(), Want) < 300.0 && Own->GetCharacterMovement()->IsMovingOnGround();
			*Calm = bThere ? *Calm + 1 : 0;
			if (*Calm < 30)
			{
				return EStep::Wait;
			}
			Self.GetLocalPlayer()->SetControlRotation(FRotator::ZeroRotator);
			Self.Check(true, FString::Printf(TEXT("place %s from the host, standing at %s"), *Self.Origin.ToCompactString(), *Own->GetActorLocation().ToCompactString()));
			return EStep::Next;
		});
		Mark(R, ESide::Each);
		R.Steps.Add(WaitFrames(30));
	}

	void AddPlace(FRun& R)
	{
		if (R.bMp)
		{
			AddMpPlace(R);
			return;
		}
		R.Steps.Add([](FRun& Self)
		{
			AFGCharacterPlayer* Character = GetCharacter(Self);
			if (!Character)
			{
				return EStep::Wait;
			}
			// Flying until the ground there has streamed in, so the player does not fall through it
			Self.Step(FString::Printf(TEXT("teleport to X=%.0f Y=%.0f from %s"), TestPlace.X, TestPlace.Y, *Character->GetActorLocation().ToCompactString()));
			Character->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
			Character->TeleportTo(FVector(TestPlace, 30000.0), FRotator::ZeroRotator);
			Self.GetPlayer()->SetControlRotation(FRotator::ZeroRotator);
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			FHitResult Hit;
			if (!TraceGround(Self.GetWorld(), TestPlace, Hit))
			{
				return EStep::Wait;
			}
			AFGCharacterPlayer* Character = GetCharacter(Self);
			const FVector At = Hit.Location + FVector(0, 0, Character->GetSimpleCollisionHalfHeight() + 20.0);
			Character->TeleportTo(At, FRotator::ZeroRotator);
			Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			Self.GetPlayer()->SetControlRotation(FRotator::ZeroRotator);
			Self.Check(true, FString::Printf(TEXT("place X=%.0f Y=%.0f Z=%.0f, ground %s"), At.X, At.Y, At.Z, *GetNameSafe(Hit.GetActor())));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
	}

	// What the tool's own trace hits if it clicks now (Equip.RaycastMouseWithRange: from the camera, MaxDistance, TraceTypeQuery3)
	bool AimHit(const FRun& R, FHitResult& Hit)
	{
		APlayerController* Player = R.GetPlayer();
		AAreaActionsEquipment* Tool = GetTool(R);
		const double Range = Tool ? DoubleValue(Tool, TEXT("MaxDistance")) : 0.0;
		if (!Player || !Player->PlayerCameraManager || !(Range > 0.0))
		{
			return false;
		}
		const FVector From = Player->PlayerCameraManager->GetCameraLocation();
		const FVector To = From + Player->PlayerCameraManager->GetCameraRotation().Vector() * Range;
		FCollisionQueryParams Params(TEXT("AATestAim"), false, Player->GetPawn());
		Params.AddIgnoredActor(Tool);
		return R.GetWorld()->LineTraceSingleByChannel(Hit, From, To, UEngineTypes::ConvertToCollisionChannel(TraceTypeQuery3), Params);
	}

	// The actor the hit belongs to, also for meshes drawn as abstract instances
	AActor* HitOwner(UWorld* World, const FHitResult& Hit)
	{
		FInstanceHandle Handle;
		AAbstractInstanceManager* Manager = AAbstractInstanceManager::GetInstanceManager(World);
		if (Manager && Manager->ResolveHit(Hit, Handle))
		{
			return Handle.GetOwner();
		}
		return Hit.GetActor();
	}

	// The player takes the tool in hand: one tool item in the arms slot, made the active one
	void AddEquipTool(FRun& R)
	{
		// The inventory is the server's
		Mark(R, ESide::Host);
		R.Steps.Add([](FRun& Self)
		{
			AFGCharacterPlayer* Character = GetCharacter(Self);
			if (!Character)
			{
				return EStep::Wait;
			}
			if (GetTool(Self))
			{
				// A scenario with several scenes takes the tool once
				return EStep::Next;
			}
			UClass* Item = LoadClass<UFGItemDescriptor>(nullptr, ToolItem);
			UFGInventoryComponentEquipment* Arms = Character->GetEquipmentSlot(EEquipmentSlot::ES_ARMS);
			if (!Self.Check(Item && Arms, FString::Printf(TEXT("tool item %s, arms slot %s"), *GetNameSafe(Item), *GetNameSafe(Arms))))
			{
				return EStep::Next;
			}
			// A tool put away earlier is still in the slot, at the active index (setting it again does nothing): it moves to a free index
			for (int32 Index = 0; Index < Arms->GetSizeLinear(); ++Index)
			{
				FInventoryStack Stack;
				if (Arms->GetStackFromIndex(Index, Stack) && Stack.Item.GetItemClass() == Item)
				{
					Arms->RemoveAllFromIndex(Index);
					Self.Step(FString::Printf(TEXT("tool item taken from arms slot index %d"), Index));
				}
			}
			int32 Free = INDEX_NONE;
			for (int32 Index = 0; Index < Arms->GetSizeLinear() && Free == INDEX_NONE; ++Index)
			{
				Free = Arms->IsSomethingOnIndex(Index) || Index == Arms->GetActiveIndex() ? INDEX_NONE : Index;
			}
			const int32 Added = Free == INDEX_NONE ? 0 : Arms->AddStackToIndex(Free, FInventoryStack(1, Item));
			Self.Step(FString::Printf(TEXT("tool item put in arms slot index %d: %d"), Free, Added));
			Arms->SetActiveIndex(Free);
			return EStep::Next;
		});
		Mark(R, ActSide(R));
		R.Steps.Add([](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			if (!Tool)
			{
				return EStep::Wait;
			}
			Self.Check(true, FString::Printf(TEXT("tool in hand: %s"), *Tool->GetClass()->GetName()));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
	}

	// Host of two games: the player who does not act takes a tool in hand too (FRun::OwnWindows has to be 1)
	EStep GiveOtherTool(FRun& Self)
	{
		const APlayerController* Other = Self.bPeerActs ? Self.GetLocalPlayer() : Self.Peer.Get();
		AFGCharacterPlayer* Character = Other ? Cast<AFGCharacterPlayer>(Other->GetPawn()) : nullptr;
		if (!Character)
		{
			Self.Check(Self.bDedicated, TEXT("no other player: a dedicated server"));
			return EStep::Next;
		}
		UFGInventoryComponentEquipment* Arms = Character->GetEquipmentSlot(EEquipmentSlot::ES_ARMS);
		int32 Free = INDEX_NONE;
		for (int32 Index = 0; Index < Arms->GetSizeLinear() && Free == INDEX_NONE; ++Index)
		{
			Free = Arms->IsSomethingOnIndex(Index) || Index == Arms->GetActiveIndex() ? INDEX_NONE : Index;
		}
		Self.Check(Free != INDEX_NONE && Arms->AddStackToIndex(Free, FInventoryStack(1, LoadClass<UFGItemDescriptor>(nullptr, ToolItem))) == 1, TEXT("a tool for the other player"));
		Arms->SetActiveIndex(Free);
		return EStep::Next;
	}

	void AddToolMenu(FRun& R)
	{
		AddEquipTool(R);
		R.Steps.Add([](FRun& Self)
		{
			// The tool's own window, made by its Blueprint when this game's player takes the tool
			const UUserWidget* Status = Cast<UUserWidget>(ObjectValue(GetTool(Self), TEXT("StatusWidget")));
			Self.Check(Status && Status->IsInViewport(), FString::Printf(TEXT("the tool's status window: %s"), *GetNameSafe(Status)));
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			Self.Step(TEXT("right mouse button"));
			PressKey(Self, EKeys::RightMouseButton);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			UAreaActionsPopupBase* Popup = Cast<UAreaActionsPopupBase>(ObjectValue(GetTool(Self), TEXT("PopupWidget")));
			if (!Self.Check(Popup && Popup->IsInViewport(), FString::Printf(TEXT("menu open: %s"), *GetNameSafe(Popup))))
			{
				return EStep::Next;
			}
			FString Version;
			if (const FPluginDescriptor* Descriptor = IPluginManager::Get().FindPlugin(TEXT("AreaActionsReborn")) ? &IPluginManager::Get().FindPlugin(TEXT("AreaActionsReborn"))->GetDescriptor() : nullptr)
			{
				Version = Descriptor->VersionName;
			}
			const FString Title = Popup->GetTitle().ToString();
			Self.Check(!Version.IsEmpty() && Title.Contains(Version), FString::Printf(TEXT("title '%s' has the version '%s'"), *Title, *Version));
			const int32 Actions = NamedButtons(Popup, TEXT("Action_")).Num();
			Self.Check(Actions == 9, FString::Printf(TEXT("action list items: %d (want 9)"), Actions));
			// AA-131 (6): no modes for the area's top and bottom, its walls are dragged; the help says so
			const UEnum* Enum = LoadObject<UEnum>(nullptr, StateEnum);
			int32 Wanted = 0;
			for (const TCHAR* Mode : { TEXT("NewEnumerator1"), TEXT("NewEnumerator10"), TEXT("NewEnumerator12"), TEXT("NewEnumerator14") })
			{
				Wanted += NamedButtons(Popup, FString::Printf(TEXT("State_%lld"), Enum->GetValueByNameString(Mode))).Num() == 1 ? 1 : 0;
			}
			const int32 Modes = NamedButtons(Popup, TEXT("State_")).Num();
			Self.Check(Modes == 4 && Wanted == 4, FString::Printf(TEXT("selection modes: %d, corners, Clear, whole map and building among them: %d (want 4 and 4)"), Modes, Wanted));
			const FArrayProperty* Help = FindFProperty<FArrayProperty>(Popup->GetClass(), TEXT("HelpMessages"));
			FString HeightHelp;
			for (const FText& Message : *Help->ContainerPtrToValuePtr<TArray<FText>>(Popup))
			{
				HeightHelp = Message.ToString().Contains(TEXT("bottom")) ? Message.ToString() : HeightHelp;
			}
			Self.Check(HeightHelp.Contains(TEXT("drag")) && HeightHelp.Contains(TEXT("mouse wheel")), FString::Printf(TEXT("the help about the height: '%s'"), *HeightHelp));
			return EStep::Next;
		});
	}

	// Three corners around a point in front of the player, as the player clicks them
	void AddThreeCorners(FRun& R);

	void AddCorners(FRun& R)
	{
		AddEquipTool(R);
		AddThreeCorners(R);
		R.Steps.Add([](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			const int32 Corners = ArrayNum(Tool, TEXT("CornerLocations"));
			const int32 Walls = ArrayNum(Tool, TEXT("AreaWalls"));
			Self.Check(Corners == 3, FString::Printf(TEXT("corners after 3 clicks: %d"), Corners));
			Self.Check(Walls == 3, FString::Printf(TEXT("walls after 3 clicks: %d"), Walls));
			Self.Check(SelectState(Tool, TEXT("NewEnumerator10")), TEXT("Clear"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			const int32 Corners = ArrayNum(Tool, TEXT("CornerLocations"));
			const int32 Indicators = ArrayNum(Tool, TEXT("CornerIndicators")) + ArrayNum(Tool, TEXT("AreaWalls"))
				+ (ObjectValue(Tool, TEXT("MinZIndicator")) ? 1 : 0) + (ObjectValue(Tool, TEXT("MaxZIndicator")) ? 1 : 0);
			Self.Check(Corners == 0, FString::Printf(TEXT("corners after Clear: %d"), Corners));
			Self.Check(Indicators == 0, FString::Printf(TEXT("indicators after Clear: %d"), Indicators));
			return EStep::Next;
		});
	}

	// Corners around a point in front of the player at the given angles (degrees, in click order), clicked in the corner mode
	void AddClickCorners(FRun& R, const TArray<FVector2D>& Offsets);

	// Offsets 5 m from the centre at the given angles (degrees)
	TArray<FVector2D> Ring(std::initializer_list<double> Angles)
	{
		TArray<FVector2D> Offsets;
		for (const double Angle : Angles)
		{
			Offsets.Add(FVector2D(FRotator(0, Angle, 0).RotateVector(FVector(500, 0, 0))));
		}
		return Offsets;
	}

	void AddThreeCorners(FRun& R)
	{
		AddClickCorners(R, Ring({0.0, 120.0, 240.0}));
	}

	// AA-074: corners clicked out of order around the area (a square's corners, opposite ones one after the other) used to join into an
	// X; the tool puts them in order, so no two walls cross
	void AddCornersOrder(FRun& R)
	{
		AddEquipTool(R);
		AddClickCorners(R, Ring({45.0, 225.0, 135.0, 315.0}));
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			const FArrayProperty* Property = Tool ? FindFProperty<FArrayProperty>(Tool->GetClass(), TEXT("CornerLocations")) : nullptr;
			const TArray<FVector> Corners = Property ? *Property->ContainerPtrToValuePtr<TArray<FVector>>(Tool) : TArray<FVector>();
			Self.Check(Corners.Num() == 4, FString::Printf(TEXT("corners after 4 clicks: %d"), Corners.Num()));
			Self.Check(ArrayNum(Tool, TEXT("AreaWalls")) == 4 && ArrayNum(Tool, TEXT("CornerIndicators")) == 4,
				FString::Printf(TEXT("walls %d, corner indicators %d (want 4 and 4)"), ArrayNum(Tool, TEXT("AreaWalls")), ArrayNum(Tool, TEXT("CornerIndicators"))));
			int32 Crossings = 0;
			const int32 N = Corners.Num();
			for (int32 I = 0; I < N; ++I)
			{
				for (int32 J = I + 2; J < N; ++J)
				{
					if ((J + 1) % N == I)
					{
						continue;
					}
					FVector Cross;
					const FVector A(FVector2D(Corners[I]), 0.0), B(FVector2D(Corners[(I + 1) % N]), 0.0), C(FVector2D(Corners[J]), 0.0), D(FVector2D(Corners[(J + 1) % N]), 0.0);
					Crossings += FMath::SegmentIntersection2D(A, B, C, D, Cross) ? 1 : 0;
				}
			}
			FString Order;
			for (const FVector& Corner : Corners)
			{
				Order += Corner.ToCompactString() + TEXT(" ");
			}
			Self.Check(Crossings == 0, FString::Printf(TEXT("walls that cross: %d (want 0), corners %s"), Crossings, *Order));
			Self.Check(SelectState(Tool, TEXT("NewEnumerator10")), TEXT("Clear"));
			return EStep::Next;
		});
		// A concave L clicked in order around it has no crossing walls: it stays as clicked
		const TArray<FVector2D> L = {{-600, -600}, {600, -600}, {600, -200}, {-200, -200}, {-200, 600}, {-600, 600}};
		R.Steps.Add(WaitFrames(3));
		AddClickCorners(R, L);
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([L](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			const FArrayProperty* Property = Tool ? FindFProperty<FArrayProperty>(Tool->GetClass(), TEXT("CornerLocations")) : nullptr;
			const TArray<FVector> Corners = Property ? *Property->ContainerPtrToValuePtr<TArray<FVector>>(Tool) : TArray<FVector>();
			double Worst = Corners.Num() == L.Num() ? 0.0 : -1.0;
			for (int32 I = 0; Worst >= 0.0 && I < L.Num(); ++I)
			{
				Worst = FMath::Max(Worst, FVector2D::Distance(FVector2D(Corners[I] - Corners[0]), L[I] - L[0]));
			}
			Self.Check(Worst >= 0.0 && Worst <= 150.0, FString::Printf(TEXT("L of %d corners kept in click order: %d corners, worst %.0f cm off"), L.Num(), Corners.Num(), Worst));
			return EStep::Next;
		});
	}

	void AddClickCorners(FRun& R, const TArray<FVector2D>& Offsets)
	{
		TSharedRef<TArray<FVector>> Targets = MakeShared<TArray<FVector>>();
		R.Steps.Add([Targets, Offsets](FRun& Self)
		{
			APawn* Pawn = Self.GetPlayer()->GetPawn();
			const FVector Center = Pawn->GetActorLocation() + Pawn->GetActorForwardVector() * 1200.0;
			for (const FVector2D& Offset : Offsets)
			{
				const FVector Point = Center + FVector(Offset, 0.0);
				FVector Ground;
				if (!GroundBelow(Self.GetWorld(), Point, Ground))
				{
					Self.Check(false, FString::Printf(TEXT("ground below %s"), *Point.ToCompactString()));
					return EStep::Next;
				}
				Targets->Add(Ground);
			}
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator1")), TEXT("corner mode set"));
			return EStep::Next;
		});
		for (int32 Index = 0; Index < Offsets.Num(); ++Index)
		{
			R.Steps.Add([Targets, Index](FRun& Self)
			{
				if (Targets->IsValidIndex(Index))
				{
					LookAt(Self, (*Targets)[Index]);
				}
				return EStep::Next;
			});
			R.Steps.Add([Targets, Index, Since = MakeShared<double>(0.0)](FRun& Self)
			{
				// AA-100: the camera reaches the new direction some frames after LookAt, more under load: wait for a hit within 100 cm, at most 2 s.
				// AA-077: a click that cannot land fails with its cause
				if (*Since == 0.0)
				{
					*Since = Self.Now();
				}
				FHitResult Hit;
				const bool bHit = AimHit(Self, Hit);
				const double Off = bHit && Targets->IsValidIndex(Index) ? FVector::Dist(Hit.Location, (*Targets)[Index]) : -1.0;
				if (!(bHit && Off <= 100.0) && Self.Now() - *Since < 2.0)
				{
					return EStep::Wait;
				}
				Self.Check(bHit && Off <= 100.0, FString::Printf(TEXT("aim %d hits %s at %s, %.0f cm from the target after %.2f s"), Index + 1,
					bHit ? *GetNameSafe(Hit.GetActor()) : TEXT("nothing within the tool's range"), bHit ? *Hit.Location.ToCompactString() : TEXT("-"), Off, Self.Now() - *Since));
				*Since = 0.0;
				Self.Step(FString::Printf(TEXT("left click %d at %s"), Index + 1, Targets->IsValidIndex(Index) ? *(*Targets)[Index].ToCompactString() : TEXT("-")));
				PressKey(Self, EKeys::LeftMouseButton);
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(3));
		}
	}

	// A Constructor in front of the player, clicked in the building selection mode
	void AddSelectBuilding(FRun& R)
	{
		AddEquipTool(R);
		TSharedRef<TWeakObjectPtr<AFGBuildable>> Built = MakeShared<TWeakObjectPtr<AFGBuildable>>();
		R.Steps.Add([Built](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			APawn* Pawn = Self.GetPlayer()->GetPawn();
			FVector Ground;
			UClass* Class = LoadClass<AFGBuildable>(nullptr, TEXT("/Game/FactoryGame/Buildable/Factory/ConstructorMk1/Build_ConstructorMk1.Build_ConstructorMk1_C"));
			AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(World);
			if (!Self.Check(Class && Buildables && GroundBelow(World, Pawn->GetActorLocation() + Pawn->GetActorForwardVector() * 1500.0, Ground),
				TEXT("Constructor class, buildable subsystem, ground in front")))
			{
				return EStep::Next;
			}
			const FTransform Transform(FRotator(0, 37, 0), Ground + FVector(0, 0, 100));
			AFGBuildable* Constructor = Buildables->BeginSpawnBuildable(Class, Transform);
			if (Constructor)
			{
				Constructor->FinishSpawning(Transform);
			}
			*Built = Constructor;
			Self.Check(Constructor != nullptr, FString::Printf(TEXT("Constructor built at %s"), *Transform.GetLocation().ToCompactString()));
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator14")), TEXT("building selection mode set"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		R.Steps.Add([Built](FRun& Self)
		{
			if (AFGBuildable* Constructor = Built->Get())
			{
				FBox Box;
				AAreaActionsEquipment::GetLocalBox(Constructor, Box);
				LookAt(Self, Constructor->GetActorTransform().TransformPosition(Box.GetCenter()));
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([Built](FRun& Self)
		{
			FHitResult Hit;
			const bool bHit = AimHit(Self, Hit);
			AActor* Owner = bHit ? HitOwner(Self.GetWorld(), Hit) : nullptr;
			Self.Check(Owner && Owner == Built->Get(), FString::Printf(TEXT("aim hits %s (owner %s), the Constructor is %s"),
				bHit ? *GetNameSafe(Hit.GetActor()) : TEXT("nothing within the tool's range"), *GetNameSafe(Owner), *GetNameSafe(Built->Get())));
			Self.Step(TEXT("left click on the Constructor"));
			PressKey(Self, EKeys::LeftMouseButton);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([Built](FRun& Self)
		{
			AFGBuildable* Constructor = Built->Get();
			AAreaActionsEquipment* Tool = GetTool(Self);
			if (!Self.Check(Constructor && Tool, TEXT("Constructor and tool still there")))
			{
				return EStep::Next;
			}
			const FBox Box = Constructor->GetCombinedClearanceBox();
			const FTransform Transform = Constructor->GetActorTransform();
			TArray<FVector> Expected;
			double ExpectedMinZ = UE_BIG_NUMBER, ExpectedMaxZ = -UE_BIG_NUMBER;
			for (int32 Index = 0; Index < 8; ++Index)
			{
				const FVector Corner = Transform.TransformPosition(FVector(Index & 1 ? Box.Max.X : Box.Min.X, Index & 2 ? Box.Max.Y : Box.Min.Y, Index & 4 ? Box.Max.Z : Box.Min.Z));
				ExpectedMinZ = FMath::Min(ExpectedMinZ, Corner.Z);
				ExpectedMaxZ = FMath::Max(ExpectedMaxZ, Corner.Z);
				if (Index < 4)
				{
					Expected.Add(FVector(Corner.X, Corner.Y, 0));
				}
			}
			const TArray<FVector> Corners = VectorArray(Tool, TEXT("CornerLocations"));
			int32 Matched = 0;
			for (const FVector& Want : Expected)
			{
				Matched += Corners.ContainsByPredicate([&Want](const FVector& Got) { return FVector::Dist2D(Want, Got) <= 1.0; }) ? 1 : 0;
			}
			Self.Check(Box.IsValid != 0, FString::Printf(TEXT("clearance box %s"), *Box.ToString()));
			Self.Check(Corners.Num() == 4 && Matched == 4, FString::Printf(TEXT("corners %d, matching the clearance box within 1 cm: %d"), Corners.Num(), Matched));
			const double MinZ = DoubleValue(Tool, TEXT("MinZ"));
			const double MaxZ = DoubleValue(Tool, TEXT("MaxZ"));
			Self.Check(FMath::Abs(MinZ - ExpectedMinZ) <= 1.0 && FMath::Abs(MaxZ - ExpectedMaxZ) <= 1.0,
				FString::Printf(TEXT("MinZ %.1f (box %.1f), MaxZ %.1f (box %.1f)"), MinZ, ExpectedMinZ, MaxZ, ExpectedMaxZ));
			return EStep::Next;
		});
	}

	// --- The simple actions (AA-010) ---

	namespace Asset
	{
		const TCHAR* Constructor = TEXT("/Game/FactoryGame/Buildable/Factory/ConstructorMk1/Build_ConstructorMk1.Build_ConstructorMk1_C");
		const TCHAR* Assembler = TEXT("/Game/FactoryGame/Buildable/Factory/AssemblerMk1/Build_AssemblerMk1.Build_AssemblerMk1_C");
		const TCHAR* Storage = TEXT("/Game/FactoryGame/Buildable/Factory/StorageContainerMk1/Build_StorageContainerMk1.Build_StorageContainerMk1_C");
		const TCHAR* TruckStation = TEXT("/Game/FactoryGame/Buildable/Factory/TruckStation/Build_TruckStation.Build_TruckStation_C");
		const TCHAR* FreightPlatform = TEXT("/Game/FactoryGame/Buildable/Factory/Train/Station/Build_TrainDockingStation.Build_TrainDockingStation_C");
		const TCHAR* IronPlate = TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_IronPlate.Recipe_IronPlate_C");
		const TCHAR* IronRod = TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_IronRod.Recipe_IronRod_C");
		const TCHAR* ReinforcedPlate = TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_IronPlateReinforced.Recipe_IronPlateReinforced_C");
		const TCHAR* IngotIron = TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotIron.Recipe_IngotIron_C");
		const TCHAR* IronIngotItem = TEXT("/Game/FactoryGame/Resource/Parts/IronIngot/Desc_IronIngot.Desc_IronIngot_C");
		const TCHAR* IronPlateItem = TEXT("/Game/FactoryGame/Resource/Parts/IronPlate/Desc_IronPlate.Desc_IronPlate_C");
		const TCHAR* IronRodItem = TEXT("/Game/FactoryGame/Resource/Parts/IronRod/Desc_IronRod.Desc_IronRod_C");
		const TCHAR* Splitter = TEXT("/Game/FactoryGame/Buildable/Factory/CA_Splitter/Build_ConveyorAttachmentSplitter.Build_ConveyorAttachmentSplitter_C");
		const TCHAR* WaterItem = TEXT("/Game/FactoryGame/Resource/RawResources/Water/Desc_Water.Desc_Water_C");
		const TCHAR* PowerShard = TEXT("/Game/FactoryGame/Resource/Environment/Crystal/Desc_CrystalShard.Desc_CrystalShard_C");
	}

	TSubclassOf<UFGRecipe> Recipe(const TCHAR* Path) { return LoadClass<UFGRecipe>(nullptr, Path); }
	TSubclassOf<UFGItemDescriptor> Item(const TCHAR* Path) { return LoadClass<UFGItemDescriptor>(nullptr, Path); }

	// The test area: a square in front of the player, a height range, and the W4 control places
	struct FScene
	{
		FVector Center = FVector::ZeroVector;
		double HalfSize = 4000.0;
		FAreaActionsArea Area;
		TArray<FVector> Corners;
		TArray<TWeakObjectPtr<AFGBuildable>> Inside;
		TArray<TWeakObjectPtr<AFGBuildable>> Controls;
		TArray<TWeakObjectPtr<AFGCrate>> CratesBefore;
		TMap<int32, FAreaActionsResult> Results;
		FDelegateHandle ResultHandle;
		FString Message;
		int32 Expected = 0;
		int32 RejectsBefore = 0;
		int32 ArmsIndex = INDEX_NONE;

		FVector Slot(int32 Index) const { return Center + FVector(-HalfSize + 1000.0 + (Index % 4) * 1800.0, -HalfSize + 1000.0 + (Index / 4) * 1800.0, 0.0); }
		// Outside the polygon, in it below MinZ, in it above MaxZ
		TArray<FVector> ControlPlaces() const
		{
			return { Center + FVector(HalfSize + 2000.0, 0, 0), FVector(Center.X, Center.Y, Area.MinZ - 1500.0), FVector(Center.X, Center.Y, Area.MaxZ + 1500.0) };
		}
	};
	using FSceneRef = TSharedRef<FScene>;

	void PlaceScene(const FRun& R, FScene& S, double HalfSize, double Ahead, double Side = 0.0)
	{
		// Two games lay the scene out from the place the host sent, along +X
		const APawn* Pawn = R.bMp ? nullptr : R.GetPlayer()->GetPawn();
		const FVector At = Pawn ? Pawn->GetActorLocation() : R.Origin;
		const FVector Forward = Pawn ? Pawn->GetActorForwardVector().GetSafeNormal2D() : FVector::ForwardVector;
		const FVector Right = FVector(-Forward.Y, Forward.X, 0.0);
		S.HalfSize = HalfSize;
		S.Center = At + Forward * (HalfSize + Ahead) + Right * Side + FVector(0, 0, 300);
		S.Area.MinZ = At.Z - 3000.0;
		S.Area.MaxZ = At.Z + 3000.0;
		S.Corners.Reset();
		S.Area.Polygon.Reset();
		for (const FVector2D Sign : { FVector2D(-1, -1), FVector2D(1, -1), FVector2D(1, 1), FVector2D(-1, 1) })
		{
			const FVector Corner = S.Center + FVector(Sign.X * HalfSize, Sign.Y * HalfSize, 0);
			S.Corners.Add(Corner);
			S.Area.Polygon.Add(FVector2D(Corner));
		}
	}

	AFGBuildable* FindActor(UWorld* World, UClass* Class, const FVector& At, double Within = 1.0, const TSet<const AActor*>* Except = nullptr);
	int32 LightweightCount(UWorld* World);
	int32 ActorCount(UWorld* World);

	// Client: the world is the host's. A scene's Build runs in the client's game as well, and there every spawn is a search for the
	// building the host made at that place (5 cm: a replicated place is rounded); one not found counts in Missing
	template <typename T>
	T* FoundOnClient(FRun& R, T* Found, const TCHAR* What, const FVector& At)
	{
		if (!Found)
		{
			++R.Missing;
			R.Step(FString::Printf(TEXT("not replicated here: %s at %s"), What, *At.ToCompactString()));
		}
		return Found;
	}

	AFGBuildable* SpawnBuildable(FRun& R, const TCHAR* Path, const FVector& At)
	{
		UClass* Class = LoadClass<AFGBuildable>(nullptr, Path);
		AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(R.GetWorld());
		if (R.bClient)
		{
			return FoundOnClient(R, FindActor(R.GetWorld(), Class, At, 5.0), Path, At);
		}
		if (!Class || !Buildables)
		{
			return nullptr;
		}
		const FTransform Transform(FRotator::ZeroRotator, At);
		AFGBuildable* Buildable = Buildables->BeginSpawnBuildable(Class, Transform);
		if (Buildable)
		{
			Buildable->FinishSpawning(Transform);
		}
		return Buildable;
	}

	// A machine with a recipe and its first ingredient in the input and first product in the output
	AFGBuildableManufacturer* SpawnMachine(FRun& R, const TCHAR* Path, const FVector& At, const TCHAR* RecipePath, int32 InItems, int32 OutItems)
	{
		AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(SpawnBuildable(R, Path, At));
		const TSubclassOf<UFGRecipe> With = Recipe(RecipePath);
		if (!Machine || !With || R.bClient)
		{
			return Machine;
		}
		Machine->SetRecipe(With);
		const TArray<FItemAmount> Ingredients = UFGRecipe::GetIngredients(Machine, With);
		const TArray<FItemAmount> Products = UFGRecipe::GetProducts(With);
		if (InItems > 0 && Ingredients.Num() > 0)
		{
			Machine->GetInputInventory()->AddStack(FInventoryStack(InItems, Ingredients[0].ItemClass), true);
		}
		if (OutItems > 0 && Products.Num() > 0)
		{
			Machine->GetOutputInventory()->AddStack(FInventoryStack(OutItems, Products[0].ItemClass), true);
		}
		return Machine;
	}

	int32 MachineItems(const AFGBuildableManufacturer* Machine)
	{
		return Machine ? Machine->GetInputInventory()->GetNumItems(nullptr) + Machine->GetOutputInventory()->GetNumItems(nullptr) : -1;
	}

	void MakeAvailable(const FRun& R, const TCHAR* Path)
	{
		AFGRecipeManager* Recipes = AFGRecipeManager::Get(R.GetWorld());
		if (!R.bClient && Recipes && !Recipes->IsRecipeAvailable(Recipe(Path)))
		{
			Recipes->AddAvailableRecipe(Recipe(Path));
			R.Step(FString::Printf(TEXT("recipe made available: %s"), Path));
		}
	}

	TArray<AFGCrate*> NewCrates(const FRun& R, const FScene& S)
	{
		TArray<AFGCrate*> Out;
		for (TActorIterator<AFGCrate> It(R.GetWorld()); It; ++It)
		{
			if (IsValid(*It) && !S.CratesBefore.Contains(*It))
			{
				Out.Add(*It);
			}
		}
		return Out;
	}

	// AA-093: the crates hold the items packed: each crate's stacks sorted by type (a type's stacks next to each other), a type in one
	// crate unless it has more than 200 stacks, and as many crates as first-fit-decreasing packing needs (PackedCrates). Far is the
	// largest distance from Near
	struct FCratesSeen
	{
		AreaActionsBuildings::FItemCounts Items;
		int32 All = 0;
		int32 Types = 0;
		double Far = 0.0;
		bool bOneTypeEach = true;
		FString Text() const { return FString::Printf(TEXT("%d types, sorted and each type in one crate: %s, farthest %.0f cm"), Types, bOneTypeEach ? TEXT("yes") : TEXT("no"), Far); }
	};

	FCratesSeen SeeCrates(const TArray<AFGCrate*>& Crates, const FVector& Near)
	{
		FCratesSeen Seen;
		TMap<UClass*, TPair<int32, int32>> PerType;
		for (const AFGCrate* Crate : Crates)
		{
			TArray<FInventoryStack> Each;
			Crate->GetInventory()->GetInventoryStacks(Each);
			TSet<UClass*> Kinds;
			UClass* Last = nullptr;
			for (const FInventoryStack& Stack : Each)
			{
				UClass* Kind = Stack.Item.GetItemClass();
				// A type that comes back after another one is not sorted
				Seen.bOneTypeEach &= Kind == Last || !Kinds.Contains(Kind);
				Kinds.Add(Kind);
				Last = Kind;
				Seen.Items.FindOrAdd(Kind) += Stack.NumItems;
				Seen.All += Stack.NumItems;
				++PerType.FindOrAdd(Kind).Value;
			}
			for (UClass* Kind : Kinds)
			{
				++PerType.FindOrAdd(Kind).Key;
			}
			Seen.Far = FMath::Max(Seen.Far, FVector::Dist(Crate->GetActorLocation(), Near));
		}
		for (const TPair<UClass*, TPair<int32, int32>>& Entry : PerType)
		{
			// Crates holding the type: one, or for a type over 200 stacks its whole crates and at most one more with its rest
			Seen.bOneTypeEach &= Entry.Value.Key <= FMath::DivideAndRoundUp(Entry.Value.Value, 200);
		}
		Seen.Types = PerType.Num();
		return Seen;
	}

	// The crates the packing needs for these items: a type's whole crates of 200 stacks, then the rests by first-fit-decreasing
	int32 PackedCrates(const AreaActionsBuildings::FItemCounts& Items)
	{
		int32 Whole = 0;
		TArray<int32> Rests;
		for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Items)
		{
			if (Entry.Value <= 0)
			{
				continue;
			}
			const int32 Stacks = FMath::DivideAndRoundUp(Entry.Value, FMath::Max(1, UFGItemDescriptor::GetStackSize(Entry.Key)));
			Whole += Stacks / 200;
			if (Stacks % 200 > 0)
			{
				Rests.Add(Stacks % 200);
			}
		}
		Rests.Sort(TGreater<int32>());
		TArray<int32> Bins;
		for (const int32 Rest : Rests)
		{
			int32* Into = Bins.FindByPredicate([Rest](int32 Used) { return Used + Rest <= 200; });
			if (Into)
			{
				*Into += Rest;
			}
			else
			{
				Bins.Add(Rest);
			}
		}
		return Whole + Bins.Num();
	}

	// The result's sentence about the crates next to the player
	FString CratesNextToYou(int32 Crates)
	{
		return Crates == 1 ? FString(TEXT("The items are in 1 crate next to you.")) : FString::Printf(TEXT("The items are in %d crates next to you."), Crates);
	}

	void SnapshotCrates(const FRun& R, FScene& S)
	{
		S.CratesBefore.Reset();
		for (TActorIterator<AFGCrate> It(R.GetWorld()); It; ++It)
		{
			S.CratesBefore.Add(*It);
		}
	}

	// Results of the RCO, kept by request id
	void ListenResults(const FRun& R, const FSceneRef& S)
	{
		if (UAreaActionsRCO* Rco = UAreaActionsRCO::Of(R.GetPlayer()))
		{
			S->ResultHandle = Rco->OnResult.AddLambda([Weak = TWeakPtr<FScene>(S)](int32 Id, const FAreaActionsResult& Result)
			{
				if (TSharedPtr<FScene> Scene = Weak.Pin())
				{
					Scene->Results.Add(Id, Result);
				}
			});
		}
	}

	bool AllValid(const TArray<TWeakObjectPtr<AFGBuildable>>& Built)
	{
		return !Built.ContainsByPredicate([](const TWeakObjectPtr<AFGBuildable>& Entry) { return !Entry.IsValid(); });
	}

	// The selection in the tool, as clicks would leave it (CornerLocations, MinZ, MaxZ), and its walls drawn
	bool SetToolArea(const FRun& R, const FScene& S)
	{
		AAreaActionsEquipment* Tool = GetTool(R);
		FArrayProperty* Corners = Tool ? FindFProperty<FArrayProperty>(Tool->GetClass(), TEXT("CornerLocations")) : nullptr;
		FDoubleProperty* MinZ = Tool ? FindFProperty<FDoubleProperty>(Tool->GetClass(), TEXT("MinZ")) : nullptr;
		FDoubleProperty* MaxZ = Tool ? FindFProperty<FDoubleProperty>(Tool->GetClass(), TEXT("MaxZ")) : nullptr;
		if (!Corners || !MinZ || !MaxZ)
		{
			return false;
		}
		*Corners->ContainerPtrToValuePtr<TArray<FVector>>(Tool) = S.Corners;
		MinZ->SetPropertyValue_InContainer(Tool, S.Area.MinZ);
		MaxZ->SetPropertyValue_InContainer(Tool, S.Area.MaxZ);
		if (UFunction* Update = Tool->FindFunction(TEXT("UpdateIndicators")); Update && Update->ParmsSize == 0)
		{
			Tool->ProcessEvent(Update, nullptr);
		}
		return true;
	}

	// The game's popup the player sees (the mod's messages and questions), if any
	UFGPopupWidget* ShownPopup(const FRun& R)
	{
		APlayerController* Player = R.GetPlayer();
		if (!Player || !UFGBlueprintFunctionLibrary::HasActivePopup(Player))
		{
			return nullptr;
		}
		for (TObjectIterator<UFGPopupWidget> It; It; ++It)
		{
			if (!It->IsTemplate() && It->GetOwningPlayer() == Player && (It->IsInViewport() || It->GetParent()))
			{
				return *It;
			}
		}
		return nullptr;
	}

	// The text of the game's popup (Widget_Popup.mPopupData)
	FString PopupBody(const UUserWidget* Popup)
	{
		const FStructProperty* Data = Popup ? FindFProperty<FStructProperty>(Popup->GetClass(), TEXT("mPopupData")) : nullptr;
		return Data && Data->Struct == FPopupData::StaticStruct() ? Data->ContainerPtrToValuePtr<FPopupData>(Popup)->Body.ToString() : FString();
	}

	FString PopupTitle(const UUserWidget* Popup)
	{
		const FStructProperty* Data = Popup ? FindFProperty<FStructProperty>(Popup->GetClass(), TEXT("mPopupData")) : nullptr;
		return Data && Data->Struct == FPopupData::StaticStruct() ? Data->ContainerPtrToValuePtr<FPopupData>(Popup)->Title.ToString() : FString();
	}

	bool IsShown(const UUserWidget* Window)
	{
		return Window && (Window->IsInViewport() || Window->GetParent());
	}

	// What the player answers first: the game's popup (a question shows its content, the mod's answers), else the newest of the
	// tool's windows (its Widgets stack)
	UUserWidget* TopToolWindow(const FRun& R);

	UUserWidget* TopWindow(const FRun& R)
	{
		if (UFGPopupWidget* Popup = ShownPopup(R))
		{
			UUserWidget* Content = Cast<UUserWidget>(ObjectValue(Popup, TEXT("mContent")));
			return Cast<UAreaActionsChoiceContent>(Content) ? Content : Popup;
		}
		return TopToolWindow(R);
	}

	// The newest of the tool's own windows (its Widgets stack)
	UUserWidget* TopToolWindow(const FRun& R)
	{
		AAreaActionsEquipment* Tool = GetTool(R);
		FArrayProperty* Property = Tool ? FindFProperty<FArrayProperty>(Tool->GetClass(), TEXT("Widgets")) : nullptr;
		if (!Property)
		{
			return nullptr;
		}
		FScriptArrayHelper Array(Property, Property->ContainerPtrToValuePtr<void>(Tool));
		return Array.Num() > 0 ? Cast<UUserWidget>(CastField<FObjectPropertyBase>(Property->Inner)->GetObjectPropertyValue(Array.GetRawPtr(Array.Num() - 1))) : nullptr;
	}

	// The scenarios name the windows as the original did; the port made them the game's popups and C++ windows
	bool IsWindow(const UUserWidget* Window, const TCHAR* Name)
	{
		if (!Window)
		{
			return false;
		}
		const FStringView Old(Name);
		if (Old == TEXT("Widget_MessageOk"))
		{
			return Window->IsA<UFGPopupWidget>();
		}
		if (Old == TEXT("Widget_MessageYesNo"))
		{
			return Window->IsA<UAreaActionsChoiceContent>();
		}
		if (Old == TEXT("Widget_SetRecipe"))
		{
			return Window->IsA<UAreaActionsRecipeWindow>();
		}
		if (Old == TEXT("Widget_Copy"))
		{
			return Window->IsA<UAreaActionsCopyWindow>();
		}
		if (Old == TEXT("Widget_Fill"))
		{
			return Window->IsA<UAreaActionsFillWindow>();
		}
		if (Old == TEXT("Widget_SetClock"))
		{
			return Window->IsA<UAreaActionsClockWindow>();
		}
		return Window->GetClass()->GetName().StartsWith(Name);
	}

	// The window's own button, as a mouse click fires it: a plain button or the game's (Widget_StandardButton); the game popup's OK is
	// its mConfirmButton
	bool PressButton(UUserWidget* Window, const TCHAR* Name)
	{
		if (Window && Window->IsA<UFGPopupWidget>() && FStringView(Name) == TEXT("OkButton"))
		{
			return AreaActionsUI::Click(Cast<UUserWidget>(ObjectValue(Window, TEXT("mConfirmButton"))));
		}
		UWidget* Found = Window ? Window->GetWidgetFromName(Name) : nullptr;
		if (UButton* Button = Cast<UButton>(Found))
		{
			Button->OnClicked.Broadcast();
			return true;
		}
		return AreaActionsUI::Click(Cast<UUserWidget>(Found));
	}

	// A window closed as the player closes it: the X of a tool window's frame (the game window's OnClose), or a question's popup
	// closed without an answer (as Escape)
	bool CloseWithX(const FRun& R, UUserWidget* Window)
	{
		if (const UAreaActionsWindow* Tool = Cast<UAreaActionsWindow>(Window))
		{
			UUserWidget* Frame = Tool->GetFrame();
			FMulticastDelegateProperty* Property = Frame ? FindFProperty<FMulticastDelegateProperty>(Frame->GetClass(), TEXT("OnClose")) : nullptr;
			if (Property)
			{
				Property->ContainerPtrToValuePtr<FMulticastScriptDelegate>(Frame)->ProcessMulticastDelegate<UObject>(nullptr);
			}
			return Property != nullptr;
		}
		UFGPopupWidget* Popup = Cast<UAreaActionsChoiceContent>(Window) ? ShownPopup(R) : nullptr;
		if (Popup)
		{
			Popup->CallPopupClosedClicked(false);
			UFGBlueprintFunctionLibrary::ClosePopup(R.GetPlayer());
		}
		return Popup != nullptr;
	}

	// The window's widgets whose names start with Prefix (the menu's game buttons Action_<class>, State_<n>)
	TArray<UUserWidget*> NamedButtons(UUserWidget* Window, const FString& Prefix)
	{
		TArray<UUserWidget*> Found;
		if (Window && Window->WidgetTree)
		{
			Window->WidgetTree->ForEachWidget([&Found, &Prefix](UWidget* Widget)
			{
				if (UUserWidget* Button = Cast<UUserWidget>(Widget); Button && Widget->GetName().StartsWith(Prefix))
				{
					Found.Add(Button);
				}
			});
		}
		return Found;
	}

	UObject* ActiveAction(const FRun& R)
	{
		return ObjectValue(GetTool(R), TEXT("ActiveAction"));
	}

	// The Copy or Fill the player has open, if any
	UAreaActionPlaceCopies* PlaceAction(const FRun& R)
	{
		const AAreaActionBase* Shell = Cast<AAreaActionBase>(ActiveAction(R));
		return Shell ? Cast<UAreaActionPlaceCopies>(Shell->GetAction()) : nullptr;
	}

	// The preview comes a slice a frame: waits until all of it stands. A changed field starts one in the next frame, so a few frames go first
	FStepFn WaitPreview()
	{
		return [Until = MakeShared<uint64>(0)](FRun& Self)
		{
			*Until = *Until > 0 ? *Until : GFrameCounter + 5;
			const UAreaActionPlaceCopies* Place = PlaceAction(Self);
			if (GFrameCounter < *Until || (Place && Place->IsPreviewBusy()))
			{
				return EStep::Wait;
			}
			*Until = 0;
			return EStep::Next;
		};
	}

	// Right mouse button, then the action's entry in the menu
	void AddOpenAction(FRun& R, const TCHAR* Action)
	{
		R.Steps.Add([](FRun& Self)
		{
			if (ActiveAction(Self) || TopWindow(Self))
			{
				return EStep::Wait;
			}
			Self.Step(TEXT("right mouse button"));
			PressKey(Self, EKeys::RightMouseButton);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([Action](FRun& Self)
		{
			UAreaActionsPopupBase* Popup = Cast<UAreaActionsPopupBase>(ObjectValue(GetTool(Self), TEXT("PopupWidget")));
			const TArray<UUserWidget*> Entries = NamedButtons(Popup, FString(TEXT("Action_")) + Action);
			Self.Check(Entries.Num() == 1 && AreaActionsUI::Click(Entries[0]), FString::Printf(TEXT("menu entry %s clicked (%d found)"), Action, Entries.Num()));
			return EStep::Next;
		});
	}

	// Waits for the window, then acts on it
	void AddOnWindow(FRun& R, const TCHAR* Name, TFunction<void(FRun&, UUserWidget*)> Act)
	{
		R.Steps.Add([Name, Act](FRun& Self)
		{
			UUserWidget* Window = TopWindow(Self);
			if (!IsWindow(Window, Name) || !IsShown(Window))
			{
				return EStep::Wait;
			}
			Self.Step(FString::Printf(TEXT("window %s"), *Window->GetClass()->GetName()));
			Act(Self, Window);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(2));
	}

	void AddPress(FRun& R, const TCHAR* Window, const TCHAR* Button)
	{
		AddOnWindow(R, Window, [Button](FRun& Self, UUserWidget* Open)
		{
			Self.Check(PressButton(Open, Button), FString::Printf(TEXT("button %s pressed"), Button));
		});
	}

	// The result window: its message is kept, OK ends the action
	void AddResultWindow(FRun& R, const FSceneRef& S, TFunction<void(FRun&)> OnShown = nullptr)
	{
		AddOnWindow(R, TEXT("Widget_MessageOk"), [S, OnShown](FRun& Self, UUserWidget* Window)
		{
			if (OnShown)
			{
				OnShown(Self);
			}
			S->Message = PopupBody(Window);
			Self.Step(FString::Printf(TEXT("result message: %s"), *S->Message));
			Self.Check(PressButton(Window, TEXT("OkButton")), TEXT("button OkButton pressed"));
		});
		R.Steps.Add([](FRun& Self)
		{
			if (ActiveAction(Self) || TopWindow(Self))
			{
				return EStep::Wait;
			}
			Self.Check(true, TEXT("action ended, no window left"));
			return EStep::Next;
		});
	}

	// What the player sees: the list takes a real part of the screen and its rows show recipe names
	void AddCheckRecipeWindowLayout(FRun& R)
	{
		AddOnWindow(R, TEXT("Widget_SetRecipe"), [](FRun& Self, UUserWidget* Window) {});
		// -AATestBreakLayout: the checks measure a list that is never drawn (no size, no rows), so they must fail after the wait (AA-094)
		static const auto GetList = [](UUserWidget* Window) -> UPanelWidget*
		{
			if (Window && FParse::Param(FCommandLine::Get(), TEXT("AATestBreakLayout")))
			{
				return NewObject<UVerticalBox>(Window);
			}
			const UAreaActionsRecipeWindow* Recipes = Cast<UAreaActionsRecipeWindow>(Window);
			return Recipes ? Recipes->GetList() : nullptr;
		};
		// The rows the player sees: list buttons with a size
		static const auto Shown = [](const UPanelWidget* List)
		{
			TArray<UUserWidget*> Rows;
			for (UWidget* Child : List ? List->GetAllChildren() : TArray<UWidget*>())
			{
				if (UUserWidget* Row = Cast<UUserWidget>(Child); Row && Row->GetCachedGeometry().GetLocalSize().X > 0.0)
				{
					Rows.Add(Row);
				}
			}
			return Rows;
		};
		// The window is laid out some frames after it opens, more under load (AA-094): wait for a list with a size and a row, at most 2 s;
		// after that the checks below run on whatever is there
		R.Steps.Add([Since = MakeShared<double>(0.0)](FRun& Self)
		{
			if (*Since == 0.0)
			{
				*Since = Self.Now();
			}
			UPanelWidget* List = GetList(TopWindow(Self));
			const bool bLaidOut = List && List->GetCachedGeometry().GetAbsoluteSize().X > 0.0 && Shown(List).Num() > 0;
			if (!bLaidOut && Self.Now() - *Since < 2.0)
			{
				return EStep::Wait;
			}
			// A minimized game window is not laid out at all: said here, so such a run is told apart
			const TSharedPtr<SWindow> GameWindow = GEngine && GEngine->GameViewport ? GEngine->GameViewport->GetWindow() : nullptr;
			Self.Step(FString::Printf(TEXT("recipe window laid out: %s after %.2f s (game window minimized %d, visible %d)"), bLaidOut ? TEXT("yes") : TEXT("no"), Self.Now() - *Since,
				GameWindow.IsValid() && GameWindow->IsWindowMinimized(), GameWindow.IsValid() && GameWindow->IsVisible()));
			*Since = 0.0;
			return EStep::Next;
		});
		// One more frame: the rows' own text boxes get their size a pass after the rows appear
		R.Steps.Add(WaitFrames(2));
		R.Steps.Add([](FRun& Self)
		{
			UPanelWidget* List = GetList(TopWindow(Self));
			FVector2D Viewport = FVector2D::ZeroVector;
			if (GEngine && GEngine->GameViewport)
			{
				GEngine->GameViewport->GetViewportSize(Viewport);
			}
			const double Width = List ? List->GetCachedGeometry().GetAbsoluteSize().X : 0.0;
			Self.Check(Viewport.X > 0.0 && Width >= Viewport.X * 0.3,
				FString::Printf(TEXT("recipe list width %.0f of viewport %.0f (at least 30%%)"), Width, Viewport.X));
			const TArray<UUserWidget*> Rows = Shown(List);
			const UTextBlock* Text = Rows.IsEmpty() ? nullptr : Cast<UTextBlock>(Rows[0]->GetWidgetFromName(TEXT("mButtonText")));
			const FString Name = Text ? Text->GetText().ToString() : FString();
			// The name is readable when its box is as wide as the text wants
			const double TextWidth = Text ? Text->GetCachedGeometry().GetLocalSize().X : 0.0;
			const double TextWants = Text ? Text->GetDesiredSize().X : 0.0;
			Self.Check(Rows.Num() > 0 && !Name.IsEmpty() && TextWants > 0.0 && TextWidth >= TextWants * 0.9,
				FString::Printf(TEXT("rows shown %d, first row '%s', text width %.0f of %.0f wanted"), Rows.Num(), *Name, TextWidth, TextWants));
			return EStep::Next;
		});
	}

	// A click on the recipe's button in SetRecipe's window
	bool ClickRecipe(UUserWidget* Window, const TCHAR* RecipePath)
	{
		const UClass* Want = Recipe(RecipePath);
		const UAreaActionsRecipeWindow* Recipes = Cast<UAreaActionsRecipeWindow>(Window);
		for (const TPair<TObjectPtr<UUserWidget>, TSubclassOf<UFGRecipe>>& Entry : Recipes ? Recipes->GetRecipeButtons() : TMap<TObjectPtr<UUserWidget>, TSubclassOf<UFGRecipe>>())
		{
			if (Want && Entry.Value == Want)
			{
				return AreaActionsUI::Click(Entry.Key);
			}
		}
		return false;
	}

	void AddPickRecipe(FRun& R, const TCHAR* RecipePath)
	{
		AddCheckRecipeWindowLayout(R);
		AddOnWindow(R, TEXT("Widget_SetRecipe"), [RecipePath](FRun& Self, UUserWidget* Window)
		{
			Self.Check(ClickRecipe(Window, RecipePath), FString::Printf(TEXT("recipe %s picked in the list"), *GetNameSafe(Recipe(RecipePath))));
		});
	}

	// A crate with items standing at a place; the client finds the host's crate there (it settles on the ground: 5 m)
	AFGCrate* SpawnCrate(FRun& R, const TArray<FInventoryStack>& Stacks, const FVector& At)
	{
		if (R.bClient)
		{
			AFGCrate* Nearest = nullptr;
			for (TActorIterator<AFGCrate> It(R.GetWorld()); It; ++It)
			{
				if (IsValid(*It) && FVector::Dist(It->GetActorLocation(), At) < (Nearest ? FVector::Dist(Nearest->GetActorLocation(), At) : 500.0))
				{
					Nearest = *It;
				}
			}
			return FoundOnClient(R, Nearest, TEXT("crate"), At);
		}
		FSpawnInventoryCrateParameters Parameters;
		Parameters.bAllowCrateMerging = false;
		return AFGItemPickup_Spawnable::SpawnInventoryCrate(R.GetWorld(), Stacks, At, Parameters);
	}

	// Client: waits until the host's scene has arrived: the numbers of buildings and crates here stand still for 2 s after they changed
	// (5 s when they never change), at most 20 s
	FStepFn WaitReplicated()
	{
		struct FState { double Start = 0.0, Changed = 0.0; int32 Last = -1; bool bMoved = false; };
		return [State = MakeShared<FState>()](FRun& Self)
		{
			int32 Count = ActorCount(Self.GetWorld()) + LightweightCount(Self.GetWorld());
			for (TActorIterator<AFGCrate> It(Self.GetWorld()); It; ++It)
			{
				++Count;
			}
			if (!Self.bClient)
			{
				return EStep::Next;
			}
			const double Now = Self.Now();
			if (State->Start == 0.0)
			{
				*State = FState{ Now, Now, Count, false };
			}
			if (Count != State->Last)
			{
				*State = FState{ State->Start, Now, Count, true };
			}
			if (Now - State->Changed < (State->bMoved ? 2.0 : 5.0) && Now - State->Start < 20.0)
			{
				return EStep::Wait;
			}
			Self.Step(FString::Printf(TEXT("the host's scene arrived: %d buildings and crates here after %.1f s"), Count, Now - State->Start));
			State->Start = 0.0;
			return EStep::Next;
		};
	}

	// Scene step: what Build puts in the area, then the tool's area, the crates before, the results listener
	void AddScene(FRun& R, const FSceneRef& S, double HalfSize, TFunction<void(FRun&, FScene&)> Build, double Side = 0.0)
	{
		AddEquipTool(R);
		// Two games: both know where the scene is, the host builds it, the client finds the host's buildings in its own world (the same
		// Build, see SpawnBuildable), the acting player's game sets the tool
		Mark(R, ESide::Each);
		R.Steps.Add([S, HalfSize, Side](FRun& Self)
		{
			PlaceScene(Self, *S, HalfSize, 1000.0, Side);
			return EStep::Next;
		});
		Mark(R, ESide::Host);
		R.Steps.Add([S, Build](FRun& Self)
		{
			Build(Self, *S);
			Self.Check(S->Inside.Num() > 0 && AllValid(S->Inside) && S->Controls.Num() == 3 && AllValid(S->Controls),
				FString::Printf(TEXT("scene: %d in the area, %d controls"), S->Inside.Num(), S->Controls.Num()));
			SnapshotCrates(Self, *S);
			S->RejectsBefore = UAreaActionsRCO::RejectCount;
			return EStep::Next;
		});
		Mark(R, ESide::Client);
		R.Steps.Add(WaitReplicated());
		R.Steps.Add([S, Build](FRun& Self)
		{
			if (!Self.bClient)
			{
				// One game alone runs every step
				return EStep::Next;
			}
			// The checks inside Build are the host's
			Self.Missing = 0;
			Self.bDry = true;
			Build(Self, *S);
			Self.bDry = false;
			Self.Check(Self.Missing == 0 && S->Inside.Num() > 0 && AllValid(S->Inside) && S->Controls.Num() == 3 && AllValid(S->Controls),
				FString::Printf(TEXT("the host's scene here: %d in the area, %d controls, %d not replicated"), S->Inside.Num(), S->Controls.Num(), Self.Missing));
			SnapshotCrates(Self, *S);
			return EStep::Next;
		});
		Mark(R, ActSide(R));
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(SetToolArea(Self, *S), TEXT("tool area set"));
			ListenResults(Self, S);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
	}

	AFGBuildableManufacturer* Machine(const FScene& S, int32 Index)
	{
		return S.Inside.IsValidIndex(Index) ? Cast<AFGBuildableManufacturer>(S.Inside[Index].Get()) : nullptr;
	}

	// W4 for machines: each control keeps its recipe and items
	void CheckControlMachines(FRun& R, const FScene& S, const TCHAR* RecipePath, int32 Items)
	{
		for (int32 Index = 0; Index < S.Controls.Num(); ++Index)
		{
			const AFGBuildableManufacturer* Control = Cast<AFGBuildableManufacturer>(S.Controls[Index].Get());
			// The client's game sees the recipe; what an inventory holds is the host's to check
			R.Check(Control && Control->GetCurrentRecipe() == Recipe(RecipePath) && (R.bClient || MachineItems(Control) == Items),
				FString::Printf(TEXT("control %d: recipe %s, items %d"), Index, Control ? *GetNameSafe(Control->GetCurrentRecipe()) : TEXT("-"), R.bClient ? -1 : MachineItems(Control)));
		}
	}

	void AddControlMachines(FRun& R, FScene& S, const TCHAR* RecipePath, int32 In, int32 Out)
	{
		for (const FVector& Place : S.ControlPlaces())
		{
			S.Controls.Add(SpawnMachine(R, Asset::Constructor, Place, RecipePath, In, Out));
		}
	}

	void AddSetRecipe(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			MakeAvailable(Self, Asset::IronRod);
			const int32 In[] = { 10, 20, 7 };
			const int32 Out[] = { 5, 3, 1 };
			for (int32 Index = 0; Index < 3; ++Index)
			{
				Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Slot(Index), Asset::IronPlate, In[Index], Out[Index]));
			}
			Scene.Inside.Add(SpawnMachine(Self, Asset::Assembler, Scene.Slot(5), Asset::ReinforcedPlate, 0, 0));
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
		});
		AddOpenAction(R, TEXT("SetRecipe"));
		AddPickRecipe(R, Asset::IronRod);
		AddResultWindow(R, S);
		AddChecks(R, [S](FRun& Self)
		{
			if (Self.Acts())
			{
				Self.Check(S->Message.Contains(TEXT("3 Constructor")), FString::Printf(TEXT("result names 3 Constructors: '%s'"), *S->Message));
			}
			for (int32 Index = 0; Index < 3; ++Index)
			{
				const AFGBuildableManufacturer* Constructor = Machine(*S, Index);
				Self.Check(Constructor && Constructor->GetCurrentRecipe() == Recipe(Asset::IronRod) && (Self.bClient || MachineItems(Constructor) == 0),
					FString::Printf(TEXT("Constructor %d: recipe %s, items %d"), Index, Constructor ? *GetNameSafe(Constructor->GetCurrentRecipe()) : TEXT("-"),
						Self.bClient ? -1 : MachineItems(Constructor)));
			}
			const AFGBuildableManufacturer* Assembler = Machine(*S, 3);
			Self.Check(Assembler && Assembler->GetCurrentRecipe() == Recipe(Asset::ReinforcedPlate), TEXT("Assembler keeps its recipe"));
			CheckControlMachines(Self, *S, Asset::IronPlate, 6);
			// One crate with exactly the machines' items, sorted (AA-093)
			const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
			const FCratesSeen Seen = SeeCrates(Crates, Self.ActingPlace());
			if (Self.bClient)
			{
				Self.Check(Crates.Num() == 1, FString::Printf(TEXT("new crates here %d (want 1)"), Crates.Num()));
			}
			else
			{
				const int32 Ingots = Seen.Items.FindRef(Item(Asset::IronIngotItem));
				const int32 Plates = Seen.Items.FindRef(Item(Asset::IronPlateItem));
				Self.Check(Crates.Num() == 1 && Seen.bOneTypeEach && Ingots == 37 && Plates == 9 && Seen.All == 46,
					FString::Printf(TEXT("new crates %d (%s); ingots %d of 37, plates %d of 9, all %d of 46"), Crates.Num(), *Seen.Text(), Ingots, Plates, Seen.All));
			}
			Self.Check(!Crates.IsEmpty() && Seen.Far < 1500.0, FString::Printf(TEXT("crates next to the player: %.0f cm"), Seen.Far));
			return EStep::Next;
		});
	}

	// Machines that cannot take the recipe, or already use it: nothing changes and no crate appears
	void AddSetRecipeUnchanged(FRun& R, const TCHAR* MachinesRecipe, const TCHAR* PickRecipe, const TCHAR* Expected)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [MachinesRecipe, PickRecipe](FRun& Self, FScene& Scene)
		{
			MakeAvailable(Self, PickRecipe);
			MakeAvailable(Self, MachinesRecipe);
			for (int32 Index = 0; Index < 2; ++Index)
			{
				Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Slot(Index), MachinesRecipe, 8, 2));
			}
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
		});
		AddOpenAction(R, TEXT("SetRecipe"));
		AddPickRecipe(R, PickRecipe);
		AddResultWindow(R, S);
		R.Steps.Add([S, MachinesRecipe, Expected](FRun& Self)
		{
			Self.Check(S->Message.Contains(Expected), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, Expected));
			for (int32 Index = 0; Index < 2; ++Index)
			{
				const AFGBuildableManufacturer* Constructor = Machine(*S, Index);
				Self.Check(Constructor && Constructor->GetCurrentRecipe() == Recipe(MachinesRecipe) && MachineItems(Constructor) == 10,
					FString::Printf(TEXT("Constructor %d unchanged: recipe %s, items %d"), Index, Constructor ? *GetNameSafe(Constructor->GetCurrentRecipe()) : TEXT("-"), MachineItems(Constructor)));
			}
			CheckControlMachines(Self, *S, Asset::IronPlate, 6);
			Self.Check(NewCrates(Self, *S).IsEmpty(), FString::Printf(TEXT("no new crate: %d"), NewCrates(Self, *S).Num()));
			return EStep::Next;
		});
	}

	int32 StorageItems(const AFGBuildable* Buildable)
	{
		const AFGBuildableStorage* Storage = Cast<AFGBuildableStorage>(Buildable);
		return Storage ? const_cast<AFGBuildableStorage*>(Storage)->GetStorageInventory()->GetNumItems(nullptr) : -1;
	}

	AFGBuildableStorage* SpawnStorage(FRun& R, const FVector& At, int32 Plates, int32 Ingots)
	{
		AFGBuildableStorage* Storage = Cast<AFGBuildableStorage>(SpawnBuildable(R, Asset::Storage, At));
		if (Storage && !R.bClient)
		{
			if (Plates > 0) Storage->GetStorageInventory()->AddStack(FInventoryStack(Plates, Item(Asset::IronPlateItem)), true);
			if (Ingots > 0) Storage->GetStorageInventory()->AddStack(FInventoryStack(Ingots, Item(Asset::IronIngotItem)), true);
		}
		return Storage;
	}

	// bToCrate: the second answer, the items go to one new crate at the player
	void AddClearInventories(FRun& R, bool bToCrate)
	{
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<TWeakObjectPtr<AFGCrate>> Crate = MakeShared<TWeakObjectPtr<AFGCrate>>();
		AddScene(R, S, 4000.0, [Crate](FRun& Self, FScene& Scene)
		{
			Scene.Inside.Add(SpawnStorage(Self, Scene.Slot(0), 50, 30));
			Scene.Inside.Add(SpawnStorage(Self, Scene.Slot(1), 20, 0));
			AFGBuildableManufacturer* Constructor = SpawnMachine(Self, Asset::Constructor, Scene.Slot(2), Asset::IronPlate, 0, 5);
			Scene.Inside.Add(Constructor);
			// AA-079: 2 m3 of water in the input (past its filters) is reported apart; an empty container and an empty splitter do not count
			UFGInventoryComponent* Input = Constructor && !Self.bClient ? Constructor->GetInputInventory() : nullptr;
			int32 Water = 0;
			if (Input && Input->GetSizeLinear() > 0)
			{
				const FItemFilter ItemFilter = Input->mItemFilter;
				const FFormFilter FormFilter = Input->mFormFilter;
				Input->mItemFilter.Unbind();
				Input->mFormFilter.Unbind();
				// The recipe also pins its ingredient to the slot
				const TSubclassOf<UFGItemDescriptor> Allowed = Input->GetAllowedItemOnIndex(0);
				Input->SetAllowedItemOnIndex(0, nullptr);
				Water = Input->AddStackToIndex(0, FInventoryStack(2000, Item(Asset::WaterItem)), true);
				Input->SetAllowedItemOnIndex(0, Allowed);
				Input->mItemFilter = ItemFilter;
				Input->mFormFilter = FormFilter;
			}
			Self.Check(Water == 2000, FString::Printf(TEXT("water in the Constructor's input: %d of 2000"), Water));
			Scene.Inside.Add(SpawnStorage(Self, Scene.Slot(3), 0, 0));
			Scene.Inside.Add(SpawnBuildable(Self, Asset::Splitter, Scene.Slot(4)));
			// A power shard in the machine's upgrade slot stays
			// The slot filter refuses shards until research unlocks the slots, which a new game lacks
			UFGInventoryComponent* Upgrades = Constructor && !Self.bClient ? Constructor->GetPotentialInventory() : nullptr;
			int32 Shards = 0;
			if (Upgrades && Upgrades->GetSizeLinear() > 0)
			{
				const FItemFilter Filter = Upgrades->mItemFilter;
				Upgrades->mItemFilter.Unbind();
				Shards = Upgrades->AddStackToIndex(0, FInventoryStack(1, Item(Asset::PowerShard)), true);
				Upgrades->mItemFilter = Filter;
			}
			Self.Check(Shards == 1, FString::Printf(TEXT("power shard in the Constructor's upgrade slot: %d (slots %d)"), Shards, Upgrades ? Upgrades->GetSizeLinear() : -1));
			*Crate = SpawnCrate(Self, { FInventoryStack(25, Item(Asset::IronRodItem)) }, Scene.Slot(5));
			Self.Check(Crate->IsValid() && Scene.Area.Contains((*Crate)->GetActorLocation()),
				FString::Printf(TEXT("crate in the area at %s"), Crate->IsValid() ? *(*Crate)->GetActorLocation().ToCompactString() : TEXT("-")));
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
			Scene.Expected = 50 + 30 + 20 + 5 + 25;
		});
		AddOpenAction(R, TEXT("ClearInventories"));
		AddPress(R, TEXT("Widget_MessageYesNo"), bToCrate ? TEXT("NoButton") : TEXT("YesButton"));
		AddResultWindow(R, S);
		AddChecks(R, [S, Crate, bToCrate](FRun& Self)
		{
			if (Self.Acts())
			{
				const FString Want = FString::Printf(TEXT("Cleared 4 buildings %s a total of %d items"), bToCrate ? TEXT("taking") : TEXT("deleting"), S->Expected);
				Self.Check(S->Message.Contains(Want), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, *Want));
				Self.Check(S->Message.Contains(TEXT("2 m³ of fluids were deleted")), FString::Printf(TEXT("result '%s' names 2 m³ of fluids"), *S->Message));
			}
			const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
			if (Self.bClient)
			{
				// What the inventories hold is the host's to check; the client's game sees the buildings and the crates
				Self.Check(AllValid(S->Inside) && AllValid(S->Controls) && Crates.Num() == (bToCrate ? 1 : 0),
					FString::Printf(TEXT("here: buildings and controls stand, new crates %d (want %d)"), Crates.Num(), bToCrate ? 1 : 0));
				return EStep::Next;
			}
			Self.Check(StorageItems(S->Inside[0].Get()) == 0 && StorageItems(S->Inside[1].Get()) == 0,
				FString::Printf(TEXT("containers empty: %d, %d"), StorageItems(S->Inside[0].Get()), StorageItems(S->Inside[1].Get())));
			const AFGBuildableManufacturer* Constructor = Machine(*S, 2);
			Self.Check(MachineItems(Constructor) == 0, FString::Printf(TEXT("Constructor empty: %d"), MachineItems(Constructor)));
			const int32 Shards = Constructor ? Constructor->GetPotentialInventory()->GetNumItems(nullptr) : -1;
			Self.Check(Shards == 1, FString::Printf(TEXT("power shard kept: %d"), Shards));
			const int32 CrateItems = Crate->IsValid() ? (*Crate)->GetInventory()->GetNumItems(nullptr) : 0;
			Self.Check(CrateItems == 0, FString::Printf(TEXT("crate empty or gone: %d items, %s"), CrateItems, Crate->IsValid() ? TEXT("still there") : TEXT("gone")));
			for (int32 Index = 0; Index < S->Controls.Num(); ++Index)
			{
				Self.Check(StorageItems(S->Controls[Index].Get()) == 15, FString::Printf(TEXT("control container %d: %d items"), Index, StorageItems(S->Controls[Index].Get())));
			}
			if (!bToCrate)
			{
				Self.Check(Crates.IsEmpty(), FString::Printf(TEXT("no new crate: %d"), Crates.Num()));
				return EStep::Next;
			}
			// Plates 50 + 20 + 5, ingots 30, rods 25: every solid item of the area, no water, nothing more; one crate, sorted (AA-093)
			const FCratesSeen Seen = SeeCrates(Crates, Self.ActingPlace());
			const int32 Plates = Seen.Items.FindRef(Item(Asset::IronPlateItem));
			const int32 Ingots = Seen.Items.FindRef(Item(Asset::IronIngotItem));
			const int32 Rods = Seen.Items.FindRef(Item(Asset::IronRodItem));
			Self.Check(Crates.Num() == 1 && Seen.bOneTypeEach && Plates == 75 && Ingots == 30 && Rods == 25 && Seen.All == S->Expected,
				FString::Printf(TEXT("new crates %d (%s); plates %d of 75, ingots %d of 30, rods %d of 25, all %d of %d"), Crates.Num(), *Seen.Text(), Plates, Ingots, Rods,
					Seen.All, S->Expected));
			Self.Check(!Crates.IsEmpty() && Seen.Far < 1500.0, FString::Printf(TEXT("crates next to the player: %.0f cm"), Seen.Far));
			return EStep::Next;
		});
	}

	bool LoadMode(const AFGBuildable* Buildable)
	{
		if (const AFGBuildableDockingStation* Station = Cast<AFGBuildableDockingStation>(Buildable))
		{
			return Station->GetIsInLoadMode();
		}
		const AFGBuildableTrainPlatformCargo* Platform = Cast<AFGBuildableTrainPlatformCargo>(Buildable);
		return Platform && Platform->GetIsInLoadMode();
	}

	void SetLoadMode(AFGBuildable* Buildable, bool bLoad)
	{
		if (AFGBuildableDockingStation* Station = Cast<AFGBuildableDockingStation>(Buildable))
		{
			Station->SetIsInLoadMode(bLoad);
		}
		else if (AFGBuildableTrainPlatformCargo* Platform = Cast<AFGBuildableTrainPlatformCargo>(Buildable))
		{
			Platform->SetIsInLoadMode(bLoad);
		}
	}

	void AddControlStations(FRun& R, FScene& S)
	{
		for (const FVector& Place : S.ControlPlaces())
		{
			AFGBuildable* Station = SpawnBuildable(R, Asset::TruckStation, Place);
			SetLoadMode(R.bClient ? nullptr : Station, false);
			S.Controls.Add(Station);
		}
	}

	void CheckControlStations(FRun& R, const FScene& S)
	{
		for (int32 Index = 0; Index < S.Controls.Num(); ++Index)
		{
			const AFGBuildable* Control = S.Controls[Index].Get();
			R.Check(Control && !LoadMode(Control), FString::Printf(TEXT("control station %d still unloads"), Index));
		}
	}

	// One pass of SetStationLoadUnload through its yes/no window
	void AddStationPass(FRun& R, const FSceneRef& S, bool bLoad)
	{
		AddOpenAction(R, TEXT("SetStationLoadUnload"));
		AddPress(R, TEXT("Widget_MessageYesNo"), bLoad ? TEXT("YesButton") : TEXT("NoButton"));
		AddResultWindow(R, S);
		AddChecks(R, [S, bLoad](FRun& Self)
		{
			// AA-081: one space after the comma
			const FString Want = FString::Printf(TEXT("Set 1 Truck Stations, 1 Freight Platforms to %s"), bLoad ? TEXT("Load") : TEXT("Unload"));
			if (Self.Acts())
			{
				Self.Check(S->Message.Equals(Want), FString::Printf(TEXT("result '%s' is '%s'"), *S->Message, *Want));
			}
			for (int32 Index = 0; Index < S->Inside.Num(); ++Index)
			{
				const AFGBuildable* Station = S->Inside[Index].Get();
				Self.Check(Station && LoadMode(Station) == bLoad, FString::Printf(TEXT("%s load mode %d"), *GetNameSafe(Station), Station ? LoadMode(Station) : -1));
			}
			CheckControlStations(Self, *S);
			return EStep::Next;
		});
	}

	void AddSetStation(FRun& R, double Side = 0.0)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			Scene.Inside.Add(SpawnBuildable(Self, Asset::TruckStation, Scene.Slot(0)));
			Scene.Inside.Add(SpawnBuildable(Self, Asset::FreightPlatform, Scene.Slot(6)));
			for (const TWeakObjectPtr<AFGBuildable>& Station : Scene.Inside)
			{
				SetLoadMode(Self.bClient ? nullptr : Station.Get(), true);
			}
			AddControlStations(Self, Scene);
		}, Side);
		AddStationPass(R, S, false);
		AddStationPass(R, S, true);
	}

	// X on the question window: the action ends and nothing changes (before, closing meant Unload)
	void AddSetStationCancel(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			Scene.Inside.Add(SpawnBuildable(Self, Asset::TruckStation, Scene.Slot(0)));
			SetLoadMode(Scene.Inside[0].Get(), true);
			AddControlStations(Self, Scene);
		});
		AddOpenAction(R, TEXT("SetStationLoadUnload"));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [](FRun& Self, UUserWidget* Window)
		{
			Self.Check(CloseWithX(Self, Window), TEXT("window closed with X"));
		});
		R.Steps.Add([S](FRun& Self)
		{
			if (ActiveAction(Self) || TopWindow(Self))
			{
				return EStep::Wait;
			}
			Self.Check(true, TEXT("action ended, no window left"));
			const AFGBuildable* Station = S->Inside[0].Get();
			Self.Check(Station && LoadMode(Station), TEXT("station still loads"));
			CheckControlStations(Self, *S);
			return EStep::Next;
		});
	}

	void AddSetStationEmpty(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Slot(0), Asset::IronPlate, 0, 0));
			AddControlStations(Self, Scene);
		});
		AddOpenAction(R, TEXT("SetStationLoadUnload"));
		AddPress(R, TEXT("Widget_MessageYesNo"), TEXT("YesButton"));
		AddResultWindow(R, S);
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(S->Message.Contains(TEXT("No stations in the area.")), FString::Printf(TEXT("result '%s'"), *S->Message));
			CheckControlStations(Self, *S);
			return EStep::Next;
		});
	}

	// Requests sent straight through the RCO, as a modified client could send them
	float FactoryPotential(const FScene& S)
	{
		const AFGBuildableManufacturer* First = Machine(S, 0);
		return First ? First->GetPendingPotential() : -1.0f;
	}

	void AddRejectBadRequests(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			MakeAvailable(Self, Asset::IronRod);
			Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Slot(0), Asset::IronPlate, 8, 2));
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
		});
		R.Steps.Add([S](FRun& Self)
		{
			UAreaActionsRCO* Rco = UAreaActionsRCO::Of(Self.GetPlayer());
			FAreaActionsArea TwoCorners = S->Area;
			TwoCorners.Polygon.SetNum(2);
			FAreaActionsArea WithNaN = S->Area;
			WithNaN.Polygon[1].X = NAN;
			Self.Step(TEXT("requests 101 (2 corners), 102 (NaN), 103 (not a recipe)"));
			Rco->ServerSetRecipe(101, TwoCorners, Recipe(Asset::IronRod));
			Rco->ServerSetRecipe(102, WithNaN, Recipe(Asset::IronRod));
			Rco->ServerSetRecipe(103, S->Area, AActor::StaticClass());
			return EStep::Next;
		});
		// No tool in hand: the tool's item leaves the arms slot (the inventory is the server's)
		AddHost(R, [S](FRun& Self)
		{
			UFGInventoryComponentEquipment* Arms = GetCharacter(Self)->GetEquipmentSlot(EEquipmentSlot::ES_ARMS);
			S->ArmsIndex = Arms->GetActiveIndex();
			Arms->RemoveAllFromIndex(S->ArmsIndex);
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			if (GetTool(Self))
			{
				return EStep::Wait;
			}
			Self.Step(TEXT("tool put away; request 104"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerClearInventories(104, S->Area, false);
			return EStep::Next;
		});
		AddHost(R, [S](FRun& Self)
		{
			UFGInventoryComponentEquipment* Arms = GetCharacter(Self)->GetEquipmentSlot(EEquipmentSlot::ES_ARMS);
			Arms->AddStackToIndex(S->ArmsIndex, FInventoryStack(1, LoadClass<UFGItemDescriptor>(nullptr, ToolItem)));
			Arms->SetActiveIndex(S->ArmsIndex);
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			if (!GetTool(Self))
			{
				return EStep::Wait;
			}
			// Two requests in one frame: the first one's job runs from the next tick, so the second one finds it
			Self.Step(TEXT("tool back in hand; requests 105 and 106 in one frame"));
			UAreaActionsRCO* Rco = UAreaActionsRCO::Of(Self.GetPlayer());
			Rco->ServerSetStationMode(105, S->Area, true);
			Rco->ServerSetStationMode(106, S->Area, true);
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			if (S->Results.Num() < 6)
			{
				return EStep::Wait;
			}
			auto Code = [&S](int32 Id) { const FAreaActionsResult* Result = S->Results.Find(Id); return Result ? static_cast<int32>(Result->Code) : -1; };
			const int32 Rejected = static_cast<int32>(EAreaActionsResultCode::Rejected);
			for (int32 Id = 101; Id <= 104; ++Id)
			{
				Self.Check(Code(Id) == Rejected, FString::Printf(TEXT("request %d: code %d (Rejected %d)"), Id, Code(Id), Rejected));
			}
			Self.Check(Code(105) == static_cast<int32>(EAreaActionsResultCode::NothingInArea), FString::Printf(TEXT("request 105 runs: code %d"), Code(105)));
			Self.Check(Code(106) == static_cast<int32>(EAreaActionsResultCode::Busy), FString::Printf(TEXT("request 106: code %d (Busy)"), Code(106)));
			return EStep::Next;
		});
		// AA-092 (3): "Cost only" with No Build Cost on; the flag is the server's, the request carries none
		AddHost(R, [](FRun& Self)
		{
			if (AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>())
			{
				State->SetCheatNoCost(true);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([S](FRun& Self)
		{
			Self.Step(TEXT("request 107: MassDismantle cost only with No Build Cost on"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerDismantle(107, S->Area, EAreaActionsDismantleRefund::CostOnly);
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			if (S->Results.Num() < 7)
			{
				return EStep::Wait;
			}
			const FAreaActionsResult* Result = S->Results.Find(107);
			Self.Check(Result && Result->Code == EAreaActionsResultCode::Rejected, FString::Printf(TEXT("request 107: code %d (Rejected)"), Result ? static_cast<int32>(Result->Code) : -1));
			return EStep::Next;
		});
		AddHost(R, [](FRun& Self)
		{
			if (AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>())
			{
				State->SetCheatNoCost(false);
			}
			return EStep::Next;
		});
		// Numbers no window sends: a Fill with a count of 0 next to two of a million, a move that is not a number, a count over the
		// limit, a refund kind that does not exist
		R.Steps.Add([S](FRun& Self)
		{
			UAreaActionsRCO* Rco = UAreaActionsRCO::Of(Self.GetPlayer());
			FAreaActionsPlacement ZeroCount;
			ZeroCount.bFill = true;
			ZeroCount.Amount = FIntVector(1000000, 1000000, 0);
			FAreaActionsPlacement NotANumber;
			NotANumber.Delta.X = NAN;
			FAreaActionsPlacement OverLimit;
			OverLimit.bFill = true;
			OverLimit.Amount = FIntVector(2000000, 1, 1);
			// The smallest int: its absolute value is itself
			FAreaActionsPlacement Smallest;
			Smallest.bFill = true;
			Smallest.Amount = FIntVector(MIN_int32, 1, 1);
			// Each number in range, but 29 gaps of 1 km put the last copies past the map
			FAreaActionsPlacement FarAway;
			FarAway.bFill = true;
			FarAway.Border = FVector(1.0e5, 0.0, 0.0);
			FarAway.Amount = FIntVector(30, 1, 1);
			Self.Step(TEXT("requests 108 (Fill with a count of 0), 109 (Copy moved by NaN), 110 (Fill with a count of 2,000,000), 111 (refund kind 7), 112 (Fill with the smallest int), 113 (Fill past the map)"));
			Rco->ServerPlaceCopies(112, S->Area, Smallest, false, 0.0f);
			Rco->ServerPlaceCopies(108, S->Area, ZeroCount, false, 0.0f);
			Rco->ServerPlaceCopies(109, S->Area, NotANumber, false, 0.0f);
			Rco->ServerPlaceCopies(110, S->Area, OverLimit, false, 0.0f);
			Rco->ServerDismantle(111, S->Area, static_cast<EAreaActionsDismantleRefund>(7));
			// Last: its numbers pass the request's checks, the job refuses it in its first slice, and others would find it running
			Rco->ServerPlaceCopies(113, S->Area, FarAway, false, 0.0f);
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			if (S->Results.Num() < 13)
			{
				return EStep::Wait;
			}
			for (int32 Id = 108; Id <= 113; ++Id)
			{
				const FAreaActionsResult* Result = S->Results.Find(Id);
				Self.Check(Result && Result->Code == EAreaActionsResultCode::Rejected, FString::Printf(TEXT("request %d: code %d (Rejected)"), Id, Result ? static_cast<int32>(Result->Code) : -1));
			}
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			UAreaActionsRCO* Rco = UAreaActionsRCO::Of(Self.GetPlayer());
			Self.Step(TEXT("requests 114 (a clock speed of 0%), 115 (251%), 116 (NaN)"));
			Rco->ServerSetClock(114, S->Area, 0.0f, false);
			Rco->ServerSetClock(115, S->Area, 251.0f, true);
			Rco->ServerSetClock(116, S->Area, NAN, false);
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			if (S->Results.Num() < 16)
			{
				return EStep::Wait;
			}
			for (int32 Id = 114; Id <= 116; ++Id)
			{
				const FAreaActionsResult* Result = S->Results.Find(Id);
				Self.Check(Result && Result->Code == EAreaActionsResultCode::Rejected, FString::Printf(TEXT("request %d: code %d (Rejected)"), Id, Result ? static_cast<int32>(Result->Code) : -1));
			}
			return EStep::Next;
		});
		AddChecks(R, [S](FRun& Self)
		{
			if (!Self.bClient)
			{
				// The reject lines are in the server's log
				const int32 Rejects = UAreaActionsRCO::RejectCount - S->RejectsBefore;
				Self.Check(Rejects == 15, FString::Printf(TEXT("reject lines: %d of 15"), Rejects));
				Self.Check(FactoryPotential(*S) == 1.0f, FString::Printf(TEXT("the Constructor's clock speed: %.4f (want 1)"), FactoryPotential(*S)));
				int32 Far = 0;
				for (TActorIterator<AFGBuildable> It(Self.GetWorld()); It; ++It)
				{
					Far += It->GetActorLocation().GetAbsMax() > 2.0e6 ? 1 : 0;
				}
				Self.Check(Far == 0, FString::Printf(TEXT("buildings past the map: %d"), Far));
			}
			const AFGBuildableManufacturer* Constructor = Machine(*S, 0);
			Self.Check(Constructor && Constructor->GetCurrentRecipe() == Recipe(Asset::IronPlate) && (Self.bClient || MachineItems(Constructor) == 10), TEXT("Constructor in the area unchanged"));
			CheckControlMachines(Self, *S, Asset::IronPlate, 6);
			Self.Check(NewCrates(Self, *S).IsEmpty(), TEXT("no new crate"));
			return EStep::Next;
		});
	}

	// 2000 machines, built 100 a frame; the request goes straight through the RCO, the frames are measured until the answer
	void AddSetRecipeLarge(FRun& R)
	{
		constexpr int32 Columns = 50;
		constexpr int32 Rows = 40;
		constexpr double Spacing = 1000.0;
		FSceneRef S = MakeShared<FScene>();
		AddEquipTool(R);
		R.Steps.Add([S](FRun& Self)
		{
			MakeAvailable(Self, Asset::IronRod);
			PlaceScene(Self, *S, Columns * Spacing / 2.0, 2000.0);
			S->Center.Z += 2000.0;
			S->Area.MinZ = S->Center.Z - 500.0;
			S->Area.MaxZ = S->Center.Z + 500.0;
			AddControlMachines(Self, *S, Asset::IronPlate, 0, 0);
			ListenResults(Self, S);
			return EStep::Next;
		});
		for (int32 Batch = 0; Batch < Columns * Rows / 100; ++Batch)
		{
			R.Steps.Add([S, Batch](FRun& Self)
			{
				for (int32 Index = Batch * 100; Index < (Batch + 1) * 100; ++Index)
				{
					const FVector At = S->Center + FVector((Index % Columns - Columns / 2.0 + 0.5) * Spacing, (Index / Columns - Rows / 2.0 + 0.5) * Spacing, 0.0);
					S->Inside.Add(SpawnMachine(Self, Asset::Constructor, At, Asset::IronPlate, 0, 0));
				}
				return EStep::Next;
			});
		}
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(S->Inside.Num() == Columns * Rows && AllValid(S->Inside) && AllValid(S->Controls), FString::Printf(TEXT("%d machines built"), S->Inside.Num()));
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			Self.Step(TEXT("request 201: SetRecipe for 2000 machines"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerSetRecipe(201, S->Area, Recipe(Asset::IronRod));
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			const FAreaActionsResult* Result = S->Results.Find(201);
			if (!Result)
			{
				return EStep::Wait;
			}
			Self.bMeasureFrames = false;
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			const FAreaActionsResult* Result = S->Results.Find(201);
			Self.Check(Result->Code == EAreaActionsResultCode::Ok && Result->Buildings == Columns * Rows, FString::Printf(TEXT("result: code %d, buildings %d"), static_cast<int32>(Result->Code), Result->Buildings));
			int32 Changed = 0;
			for (const TWeakObjectPtr<AFGBuildable>& Built : S->Inside)
			{
				const AFGBuildableManufacturer* Constructor = Cast<AFGBuildableManufacturer>(Built.Get());
				Changed += Constructor && Constructor->GetCurrentRecipe() == Recipe(Asset::IronRod) ? 1 : 0;
			}
			Self.Check(Changed == Columns * Rows, FString::Printf(TEXT("machines with the new recipe: %d"), Changed));
			CheckControlMachines(Self, *S, Asset::IronPlate, 0);
			Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("longest frame of the mod's part during the job: %.1f ms (W5: 200); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			return EStep::Next;
		});
	}

	// --- Lightweight buildings and the copy engine (AA-020) ---

	// A class of the game by its asset name, wherever the game keeps it; the path found is logged once
	UClass* GameClass(const FString& AssetName)
	{
		static TMap<FString, FString> Paths;
		if (Paths.IsEmpty())
		{
			TArray<FAssetData> Assets;
			FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get().GetAssetsByPath(FName(TEXT("/Game/FactoryGame")), Assets, true);
			for (const FAssetData& Asset : Assets)
			{
				FString Short = Asset.AssetName.ToString();
				Short.RemoveFromEnd(TEXT("_C"));
				Paths.Add(Short, Asset.PackageName.ToString() + TEXT(".") + Short + TEXT("_C"));
			}
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST asset registry: %d assets under /Game/FactoryGame"), Assets.Num());
		}
		const FString* Path = Paths.Find(AssetName);
		UClass* Class = Path ? LoadClass<UObject>(nullptr, **Path) : nullptr;
		UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST class %s: %s"), *AssetName, Class ? **Path : TEXT("not found"));
		return Class;
	}

	TSubclassOf<UFGRecipe> RecipeOfClass(const FRun& R, UClass* Class, const TCHAR* RecipeName)
	{
		AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(R.GetWorld());
		TSubclassOf<UFGRecipe> Found = Lightweights && Class ? Lightweights->GetBuiltWithRecipeForBuildableClass(Class) : nullptr;
		return Found ? Found : TSubclassOf<UFGRecipe>(GameClass(RecipeName));
	}

	FFactoryCustomizationData TestColor()
	{
		FFactoryCustomizationData Color;
		Color.SwatchDesc = GameClass(TEXT("SwatchDesc_Custom"));
		Color.OverrideColorData = FFactoryCustomizationColorSlot(FLinearColor(0.8f, 0.1f, 0.1f), FLinearColor(0.1f, 0.1f, 0.8f));
		return Color;
	}

	const FRuntimeBuildableInstanceData* FindLightweight(UWorld* World, UClass* Class, const FVector& At, int32* OutIndex = nullptr)
	{
		AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World);
		const TArray<FRuntimeBuildableInstanceData>* Array = Lightweights ? Lightweights->GetAllLightweightBuildableInstances().Find(Class) : nullptr;
		for (int32 Index = 0; Array && Index < Array->Num(); ++Index)
		{
			if ((*Array)[Index].IsValid() && FVector::Dist((*Array)[Index].Transform.GetLocation(), At) <= 1.0)
			{
				if (OutIndex)
				{
					*OutIndex = Index;
				}
				return &(*Array)[Index];
			}
		}
		return nullptr;
	}

	AFGBuildable* FindActor(UWorld* World, UClass* Class, const FVector& At, double Within, const TSet<const AActor*>* Except)
	{
		AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(World);
		if (!Buildables)
		{
			return nullptr;
		}
		for (AFGBuildable* Actor : Buildables->GetAllBuildablesRef())
		{
			if (IsValid(Actor) && Actor->GetClass() == Class && FVector::Dist(Actor->GetActorLocation(), At) <= Within && !(Except && Except->Contains(Actor)))
			{
				return Actor;
			}
		}
		return nullptr;
	}

	float BeamLength(const FFGDynamicStruct& Data)
	{
		return Data.IsValid() && Data.GetStruct() == FBuildableBeamLightweightData::StaticStruct()
			? static_cast<const FBuildableBeamLightweightData*>(Data.GetStructValueRaw())->BeamLength : -1.0f;
	}

	// Save, back to the main menu, load the save: the steps after this run in the loaded world
	void AddSaveAndLoad(FRun& R, const FString& SaveName)
	{
		TSharedRef<int32> Saved = MakeShared<int32>(-1);
		R.Steps.Add([Saved, SaveName](FRun& Self)
		{
			UFGSaveSession* Session = UFGSaveSession::Get(Self.GetWorld());
			if (!Self.Check(Session != nullptr, TEXT("save session")))
			{
				return EStep::Next;
			}
			Self.Step(FString::Printf(TEXT("saving %s"), *SaveName));
			Session->SaveGame(SaveName, FOnSaveGameComplete::CreateLambda([Saved](bool bOk, const FText& Error, void*)
			{
				*Saved = bOk ? 1 : 0;
				UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST save done: %d %s"), bOk, *Error.ToString());
			}), nullptr);
			return EStep::Next;
		});
		R.Steps.Add([Saved, SaveName](FRun& Self)
		{
			if (*Saved < 0)
			{
				return EStep::Wait;
			}
			if (!Self.Check(*Saved == 1, FString::Printf(TEXT("saved %s"), *SaveName)))
			{
				return EStep::Next;
			}
			Self.bAwaitWorld = true;
			Self.bLoadIssued = false;
			Self.LoadSave = SaveName;
			Self.AwaitStarted = Self.Now();
			Self.Step(TEXT("to the main menu"));
			UFGBlueprintFunctionLibrary::TravelToMainMenu(Self.GetPlayer());
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
	}

	// The test's save leaves the player's save folder again
	void AddDeleteSave(FRun& R, const FString& SaveName)
	{
		R.Steps.Add([SaveName](FRun& Self)
		{
			if (UFGSaveSystem* Saves = UFGSaveSystem::Get(Self.GetWorld()))
			{
				Saves->DeleteSaveFiles({ SaveName }, FOnDeleteSaveGameComplete::CreateLambda([SaveName](bool bOk, void*)
				{
					UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST save %s deleted: %d"), *SaveName, bOk);
				}), nullptr);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
	}

	// R6, R7: what the copy engine builds, lightweight and actor, survives a save and a load with its data
	void AddSpawnProbe(FRun& R)
	{
		struct FProbe
		{
			FVector Foundation, Beam, Machine;
			FTransform BeamTransform;
		};
		TSharedRef<FProbe> P = MakeShared<FProbe>();
		const FString SaveName = TEXT("AATest_SpawnProbe");
		auto Check = [P](FRun& Self, const TCHAR* When)
		{
			UWorld* World = Self.GetWorld();
			UClass* FoundationClass = GameClass(TEXT("Build_Foundation_8x1_01"));
			UClass* BeamClass = GameClass(TEXT("Build_Beam"));
			const FFactoryCustomizationData Color = TestColor();
			const FRuntimeBuildableInstanceData* Foundation = FindLightweight(World, FoundationClass, P->Foundation);
			Self.Check(Foundation && Foundation->CustomizationData == Color && Foundation->BuiltWithRecipe,
				FString::Printf(TEXT("%s: lightweight foundation at %s, color kept %d, recipe %s"), When, *P->Foundation.ToCompactString(),
					Foundation && Foundation->CustomizationData == Color, Foundation ? *GetNameSafe(Foundation->BuiltWithRecipe) : TEXT("-")));
			const FRuntimeBuildableInstanceData* Beam = FindLightweight(World, BeamClass, P->Beam);
			Self.Check(Beam && FMath::IsNearlyEqual(BeamLength(Beam->TypeSpecificData), 12.0f) && Beam->Transform.GetRotation().Equals(P->BeamTransform.GetRotation(), 1e-4),
				FString::Printf(TEXT("%s: lightweight beam, length %.2f (want 12)"), When, Beam ? BeamLength(Beam->TypeSpecificData) : -1.0f));
			const AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(FindActor(World, LoadClass<AFGBuildable>(nullptr, Asset::Constructor), P->Machine));
			Self.Check(Machine && Machine->GetCurrentRecipe() == Recipe(Asset::IronPlate) && Machine->GetCustomizationData_Native() == Color && Machine->GetBuiltWithRecipe(),
				FString::Printf(TEXT("%s: Constructor actor, recipe %s, color kept %d, built with %s"), When, Machine ? *GetNameSafe(Machine->GetCurrentRecipe()) : TEXT("-"),
					Machine && Machine->GetCustomizationData_Native() == Color, Machine ? *GetNameSafe(Machine->GetBuiltWithRecipe()) : TEXT("-")));
		};
		R.Steps.Add([P](FRun& Self)
		{
			using namespace AreaActionsBuildings;
			UWorld* World = Self.GetWorld();
			const FVector Base = Self.GetPlayer()->GetPawn()->GetActorLocation() + FVector(3000.0, 0.0, 0.0);
			const FFactoryCustomizationData Color = TestColor();
			FSnapshot Foundation;
			Foundation.Class = GameClass(TEXT("Build_Foundation_8x1_01"));
			Foundation.BuiltWith = RecipeOfClass(Self, Foundation.Class, TEXT("Recipe_Foundation_8x1_01"));
			Foundation.Customization = Color;
			P->Foundation = Base;
			Self.Check(IsLightweightClass(Foundation.Class) && Spawn(World, Foundation, FTransform(FRotator(0, 15, 0), P->Foundation)),
				FString::Printf(TEXT("foundation built through AddFromBuildableInstanceData (lightweight class %d)"), IsLightweightClass(Foundation.Class)));
			FSnapshot Beam;
			Beam.Class = GameClass(TEXT("Build_Beam"));
			Beam.BuiltWith = RecipeOfClass(Self, Beam.Class, TEXT("Recipe_Beam"));
			FBuildableBeamLightweightData Length;
			Length.BeamLength = 12.0f;
			Beam.TypeData.InitializeAs(Length);
			P->Beam = Base + FVector(0.0, 1500.0, 400.0);
			P->BeamTransform = FTransform(FRotator(0, 30, 0), P->Beam);
			Self.Check(IsLightweightClass(Beam.Class) && Spawn(World, Beam, P->BeamTransform),
				FString::Printf(TEXT("beam built through AddFromBuildableInstanceData (lightweight class %d)"), IsLightweightClass(Beam.Class)));
			FSnapshot Machine;
			Machine.Class = LoadClass<AFGBuildable>(nullptr, Asset::Constructor);
			Machine.BuiltWith = RecipeOfClass(Self, Machine.Class, TEXT("Recipe_ConstructorMk1"));
			Machine.Customization = Color;
			Machine.MachineRecipe = Recipe(Asset::IronPlate);
			P->Machine = Base + FVector(0.0, -1500.0, 100.0);
			Self.Check(!IsLightweightClass(Machine.Class) && Spawn(World, Machine, FTransform(FRotator(0, -20, 0), P->Machine)), TEXT("Constructor built through BeginSpawnBuildable"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([Check](FRun& Self) { Check(Self, TEXT("built")); return EStep::Next; });
		AddSaveAndLoad(R, SaveName);
		R.Steps.Add([Check](FRun& Self) { Check(Self, TEXT("loaded")); return EStep::Next; });
		AddDeleteSave(R, SaveName);
	}

	// --- Copy and Fill (AA-020, AA-071) ---

	// One building of a pattern, as the test placed it
	struct FPiece
	{
		UClass* Class = nullptr;
		FTransform Transform;
		bool bLightweight = false;
		bool bIgnored = false;
		float BeamLength = -1.0f;
		TSubclassOf<UFGRecipe> BuiltWith;
		// How many times its recipe the build gun charges for its length
		int32 Times = 1;
		// The classes by path: a load replaces the world, the pointers above may not survive it
		FString ClassPath, RecipePath;

		void Resolve()
		{
			Class = LoadClass<UObject>(nullptr, *ClassPath);
			BuiltWith = RecipePath.IsEmpty() ? nullptr : LoadClass<UFGRecipe>(nullptr, *RecipePath);
		}
	};

	FPiece MakePiece(UClass* Class, const FTransform& Transform, bool bLightweight, float Length, TSubclassOf<UFGRecipe> BuiltWith)
	{
		FPiece Piece{ Class, Transform, bLightweight, AreaActionsBuildings::ShouldIgnore(Class), Length, BuiltWith };
		Piece.ClassPath = Class->GetPathName();
		Piece.RecipePath = BuiltWith ? BuiltWith->GetPathName() : FString();
		return Piece;
	}

	struct FCopyState
	{
		TArray<FPiece> Pattern;
		// Buildings of the area the test counts apart (path nodes): the mod counts them into the middle
		TArray<FVector> OtherPlaces;
		int32 ActorsBefore = 0;
		int32 LightweightsBefore = 0;
		// Copy: the expected move and turn
		FVector Delta = FVector::ZeroVector;
		double Yaw = 0.0;
		FVector Pivot = FVector::ZeroVector;
		AreaActionsBuildings::FItemCounts Cost;
		AreaActionsBuildings::FItemCounts Inventory, Near, Far, Depot;
		TWeakObjectPtr<AFGBuildableStorage> NearBox, FarBox;
		FVector Base = FVector::ZeroVector;
		int32 JobsBefore = 0;
		// Two games: the items of the player who does not act (AA-040 point 3: the cost is the acting player's)
		int32 OtherItems = -1;
	};
	using FCopyRef = TSharedRef<FCopyState>;

	int32 LightweightCount(UWorld* World)
	{
		int32 Count = 0;
		if (AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World))
		{
			for (const TPair<TSubclassOf<AFGBuildable>, TArray<FRuntimeBuildableInstanceData>>& Entry : Lightweights->GetAllLightweightBuildableInstances())
			{
				for (const FRuntimeBuildableInstanceData& Data : Entry.Value)
				{
					Count += Data.IsValid() ? 1 : 0;
				}
			}
		}
		return Count;
	}

	int32 ActorCount(UWorld* World)
	{
		const AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(World);
		return Buildables ? Buildables->GetAllBuildablesRef().Num() : 0;
	}

	void CountWorld(const FRun& R, FCopyState& C)
	{
		C.ActorsBefore = ActorCount(R.GetWorld());
		C.LightweightsBefore = LightweightCount(R.GetWorld());
	}

	FVector Ground(const FRun& R, const FVector& At)
	{
		if (R.bMp)
		{
			// Two games must get the same number: the test place is flat, the acting player stands about 110 cm above its ground
			return FVector(At.X, At.Y, R.Origin.Z - 60.0);
		}
		FVector Hit;
		return GroundBelow(R.GetWorld(), At, Hit) ? Hit + FVector(0, 0, 50) : At;
	}

	void AddLightweight(FRun& R, FCopyState& C, const TCHAR* ClassName, const TCHAR* RecipeName, const FTransform& Transform, float Length = -1.0f)
	{
		AreaActionsBuildings::FSnapshot Building;
		Building.Class = GameClass(ClassName);
		Building.BuiltWith = RecipeOfClass(R, Building.Class, RecipeName);
		if (R.bClient)
		{
			// The host built it (see SpawnBuildable)
			FoundOnClient(R, FindLightweight(R.GetWorld(), Building.Class, Transform.GetLocation()), ClassName, Transform.GetLocation());
			C.Pattern.Add(MakePiece(Building.Class, Transform, true, Length, Building.BuiltWith));
			return;
		}
		if (Length > 0.0f)
		{
			FBuildableBeamLightweightData Data;
			Data.BeamLength = Length;
			Building.TypeData.InitializeAs(Data);
		}
		const bool bBuilt = Building.Class && AreaActionsBuildings::Spawn(R.GetWorld(), Building, Transform);
		UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST pattern %s at %s: %d"), ClassName, *Transform.GetLocation().ToCompactString(), bBuilt);
		if (bBuilt)
		{
			C.Pattern.Add(MakePiece(Building.Class, Transform, true, Length, Building.BuiltWith));
		}
	}

	// The build gun's price by length: the recipe once per segment of the class's mesh, rounded, once at least (the holograms'
	// GetBaseCostMultiplier: this same function on the same length)
	int32 PriceTimes(const AFGBuildable* Actor)
	{
		if (const AFGBuildableConveyorBelt* Belt = Cast<AFGBuildableConveyorBelt>(Actor))
		{
			return AFGBuildable::GetCostMultiplierForLength(Belt->GetLength(), Belt->GetMeshLength());
		}
		if (const AFGBuildableConveyorLift* Lift = Cast<AFGBuildableConveyorLift>(Actor))
		{
			const FStructProperty* Top = FindFProperty<FStructProperty>(Lift->GetClass(), TEXT("mTopTransform"));
			return AFGBuildable::GetCostMultiplierForLength(FMath::Abs(Top->ContainerPtrToValuePtr<FTransform>(Lift)->GetTranslation().Z), Lift->GetMeshHeight());
		}
		if (const AFGBuildablePipeBase* Pipe = Cast<AFGBuildablePipeBase>(Actor))
		{
			// The pipe hologram's segment is two meshes long (PIPE_COST_LENGTH_MULTIPLIER)
			return AFGBuildable::GetCostMultiplierForLength(Pipe->GetLength(), 2.0f * Pipe->GetMeshLength());
		}
		if (const AFGBuildableWire* Wire = Cast<AFGBuildableWire>(Actor))
		{
			const FFloatProperty* PerCost = FindFProperty<FFloatProperty>(Wire->GetClass(), TEXT("mLengthPerCost"));
			return AFGBuildable::GetCostMultiplierForLength(Wire->GetLength(), PerCost->GetPropertyValue_InContainer(Wire));
		}
		return 1;
	}

	AFGBuildable* AddActor(FRun& R, FScene& S, FCopyState& C, const TCHAR* ClassName, const TCHAR* RecipeName, const FTransform& Transform, TFunction<void(AFGBuildable*)> Before = nullptr)
	{
		UClass* Class = GameClass(ClassName);
		AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(R.GetWorld());
		if (R.bClient)
		{
			// The host built it (see SpawnBuildable); nullptr for the caller, so nothing is set on it here
			if (AFGBuildable* Found = FoundOnClient(R, FindActor(R.GetWorld(), Class, Transform.GetLocation(), 5.0), ClassName, Transform.GetLocation()))
			{
				S.Inside.Add(Found);
			}
			C.Pattern.Add(MakePiece(Class, Transform, false, -1.0f, RecipeOfClass(R, Class, RecipeName)));
			return nullptr;
		}
		AFGBuildable* Actor = Class && Buildables ? Buildables->BeginSpawnBuildable(Class, Transform) : nullptr;
		if (!Actor)
		{
			R.Check(false, FString::Printf(TEXT("pattern actor %s"), ClassName));
			return nullptr;
		}
		const TSubclassOf<UFGRecipe> With = RecipeOfClass(R, Class, RecipeName);
		Actor->SetBuiltWithRecipe(With);
		if (Before)
		{
			Before(Actor);
		}
		Actor->FinishSpawning(Transform);
		S.Inside.Add(Actor);
		C.Pattern.Add(MakePiece(Class, Transform, false, -1.0f, With));
		C.Pattern.Last().Times = PriceTimes(Actor);
		return Actor;
	}

	// The storage containers that must stay untouched (W4): outside the polygon, below MinZ, above MaxZ
	void AddControlStorages(FRun& R, FScene& S)
	{
		for (const FVector& Place : S.ControlPlaces())
		{
			S.Controls.Add(SpawnBuildable(R, Asset::Storage, Place));
		}
	}

	// CopyBasic's pattern: 4 foundations (2x2), a wall, a beam of 6 m, a Constructor with a recipe, a Smart Splitter with a rule, a painted
	// container and a belt between two buildings
	void BuildBasic(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		for (const FVector2D Offset : { FVector2D(-400, -400), FVector2D(400, -400), FVector2D(-400, 400), FVector2D(400, 400) })
		{
			AddLightweight(R, C, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(C.Base + FVector(Offset, 0)));
		}
		AddLightweight(R, C, TEXT("Build_Wall_8x4_01"), TEXT("Recipe_Wall_8x4_01"), FTransform(C.Base + FVector(0, -800, 100)));
		AddLightweight(R, C, TEXT("Build_Beam"), TEXT("Recipe_Beam"), FTransform(C.Base + FVector(0, 0, 600)), 600.0f);
		AFGBuildable* Machine = AddActor(R, S, C, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"), FTransform(C.Base + FVector(-2500, -1500, 50)));
		if (AFGBuildableManufacturer* Constructor = Cast<AFGBuildableManufacturer>(Machine))
		{
			Constructor->SetRecipe(Recipe(Asset::IronPlate));
		}
		AFGBuildable* Splitter = AddActor(R, S, C, TEXT("Build_ConveyorAttachmentSplitterSmart"), TEXT("Recipe_ConveyorAttachmentSplitterSmart"), FTransform(C.Base + FVector(-2500, 1500, 50)));
		if (AFGBuildableSplitterSmart* Smart = Cast<AFGBuildableSplitterSmart>(Splitter))
		{
			Smart->SetSortRules({ FSplitterSortRule(Item(Asset::IronPlateItem), 1) });
		}
		AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(-2500, 0, 50)), [](AFGBuildable* Actor)
		{
			Actor->SetCustomizationData_Native(TestColor());
		});
		AddActor(R, S, C, TEXT("Build_ConveyorBeltMk1"), TEXT("Recipe_ConveyorBeltMk1"), FTransform(C.Base + FVector(-2500, -1100, 150)), [](AFGBuildable* Actor)
		{
			if (TArray<FSplinePointData>* Spline = Cast<AFGBuildableConveyorBelt>(Actor)->GetMutableSplinePointData())
			{
				Spline->Reset();
				Spline->Emplace(FVector::ZeroVector, FVector(0, 600, 0));
				Spline->Emplace(FVector(0, 600, 0), FVector(0, 600, 0));
			}
		});
		AddControlStorages(R, S);
	}

	// FillGrid's pattern: one foundation; AddScene wants an actor in the area, the controls' outside container stands in for it
	void BuildSingle(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AddLightweight(R, C, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(C.Base));
		AddControlStorages(R, S);
		S.Inside.Add(S.Controls[0]);
	}

	// The middle of the pattern's places in XY: the copy's default rotation centre (the original's AreaCenter)
	FVector PlacesCenter(const FCopyState& C)
	{
		FBox2D Box(ForceInit);
		for (const FPiece& Piece : C.Pattern)
		{
			Box += FVector2D(Piece.Transform.GetLocation());
		}
		for (const FVector& Place : C.OtherPlaces)
		{
			Box += FVector2D(Place);
		}
		return FVector(Box.GetCenter(), 0.0);
	}

	FTransform Expected(const FCopyState& C, const FPiece& Piece)
	{
		const FQuat Turn(FRotator(0, C.Yaw, 0));
		FTransform Out = Piece.Transform;
		Out.SetLocation(C.Pivot + C.Delta + Turn.RotateVector(Piece.Transform.GetLocation() - C.Pivot));
		// A belt's or a pipe's actor is never turned, its course is
		if (Piece.bLightweight || !(Piece.Class->ImplementsInterface(UFGSplineBuildableInterface::StaticClass()) || Piece.Class->IsChildOf<AFGVehiclePathSegment>()))
		{
			Out.SetRotation(Turn * Piece.Transform.GetRotation());
		}
		return Out;
	}

	bool SameRotation(const FQuat& A, const FQuat& B)
	{
		return FMath::RadiansToDegrees(A.AngularDistance(B)) <= 0.1;
	}

	// The copy of every piece the copy takes stands where expected (1 cm, 0.1 degree) with its data, the belt has none; with bPresent
	// false none of them stands there
	void CheckCopies(FRun& R, FCopyState& C, bool bPresent, const TCHAR* When)
	{
		UWorld* World = R.GetWorld();
		for (FPiece& Piece : C.Pattern)
		{
			Piece.Resolve();
		}
		int32 Found = 0, Taken = 0;
		for (const FPiece& Piece : C.Pattern)
		{
			const FTransform Want = Expected(C, Piece);
			if (Piece.bIgnored)
			{
				R.Check(!FindActor(World, Piece.Class, Want.GetLocation()), FString::Printf(TEXT("%s: no copy of %s"), When, *GetNameSafe(Piece.Class)));
				continue;
			}
			++Taken;
			bool bOk = false;
			FString Got = TEXT("none");
			if (Piece.bLightweight)
			{
				const FRuntimeBuildableInstanceData* Copy = FindLightweight(World, Piece.Class, Want.GetLocation());
				bOk = Copy && SameRotation(Copy->Transform.GetRotation(), Want.GetRotation()) && (Piece.BeamLength < 0.0f || FMath::IsNearlyEqual(BeamLength(Copy->TypeSpecificData), Piece.BeamLength));
				Got = Copy ? FString::Printf(TEXT("yaw %.2f, length %.1f"), Copy->Transform.Rotator().Yaw, BeamLength(Copy->TypeSpecificData)) : Got;
			}
			else if (const AFGBuildable* Copy = FindActor(World, Piece.Class, Want.GetLocation()))
			{
				bOk = SameRotation(Copy->GetActorQuat(), Want.GetRotation()) && Copy->GetBuiltWithRecipe() == Piece.BuiltWith;
				if (const AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(Copy))
				{
					bOk &= Machine->GetCurrentRecipe() == Recipe(Asset::IronPlate);
				}
				if (const AFGBuildableSplitterSmart* Smart = Cast<AFGBuildableSplitterSmart>(Copy))
				{
					const TArray<FSplitterSortRule> Rules = Smart->GetSortRules();
					bOk &= Rules.Num() == 1 && Rules[0].ItemClass == Item(Asset::IronPlateItem) && Rules[0].OutputIndex == 1;
				}
				// Only the pattern's painted container is by the machines
				if (Copy->IsA<AFGBuildableStorage>() && Piece.Transform.GetLocation().Equals(C.Base + FVector(-2500, 0, 50), 1.0))
				{
					bOk &= Copy->GetCustomizationData_Native() == TestColor();
				}
				Got = FString::Printf(TEXT("yaw %.2f, data kept %d"), Copy->GetActorRotation().Yaw, bOk);
			}
			Found += bOk ? 1 : 0;
			if (bPresent != bOk)
			{
				R.Check(false, FString::Printf(TEXT("%s: %s at %s yaw %.2f: %s"), When, *GetNameSafe(Piece.Class), *Want.GetLocation().ToCompactString(), Want.Rotator().Yaw, *Got));
			}
		}
		R.Check(bPresent ? Found == Taken : Found == 0, FString::Printf(TEXT("%s: copies in place %d of %d (want %d)"), When, Found, Taken, bPresent ? Taken : 0));
	}

	// The pattern itself and the controls are untouched
	void CheckPattern(FRun& R, const FScene& S, const FCopyState& C, const TCHAR* When)
	{
		int32 Kept = 0;
		for (const FPiece& Piece : C.Pattern)
		{
			Kept += (Piece.bLightweight ? FindLightweight(R.GetWorld(), Piece.Class, Piece.Transform.GetLocation()) != nullptr
				: FindActor(R.GetWorld(), Piece.Class, Piece.Transform.GetLocation()) != nullptr) ? 1 : 0;
		}
		int32 ControlCopies = 0;
		for (const TWeakObjectPtr<AFGBuildable>& Control : S.Controls)
		{
			ControlCopies += Control.IsValid() && FindActor(R.GetWorld(), Control->GetClass(), Control->GetActorLocation() + C.Delta) ? 1 : 0;
		}
		R.Check(Kept == C.Pattern.Num() && AllValid(S.Controls) && ControlCopies == 0,
			FString::Printf(TEXT("%s: pattern kept %d of %d, controls %d, copies of controls %d (want 0)"), When, Kept, C.Pattern.Num(), S.Controls.Num(), ControlCopies));
	}

	// A number typed into one of the windows' number fields
	void SetBox(UUserWidget* Window, const TCHAR* Name, double Value)
	{
		if (UAreaActionsPlaceWindow* Place = Cast<UAreaActionsPlaceWindow>(Window))
		{
			Place->SetNumber(Name, Value);
		}
		else
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST no number field %s in %s"), Name, *GetNameSafe(Window));
		}
	}

	// What the game's input box draws (its InputText), not only what its edit box holds
	FString DrawnNumber(const UUserWidget* Window, const TCHAR* Name)
	{
		UUserWidget* Box = Window ? Cast<UUserWidget>(Window->GetWidgetFromName(Name)) : nullptr;
		const UTextBlock* Drawn = Box ? Cast<UTextBlock>(ObjectValue(Box, TEXT("InputText"))) : nullptr;
		return Drawn ? Drawn->GetText().ToString() : FString(TEXT("-"));
	}

	void SetCost(UUserWidget* Window, bool bUseCost)
	{
		if (UAreaActionsPlaceWindow* Place = Cast<UAreaActionsPlaceWindow>(Window))
		{
			Place->SetUseCost(bUseCost);
		}
	}

	// The Copy window: move (m) and turn (degrees) typed in, "Use build cost" set, then Button
	void AddCopyWindow(FRun& R, const FVector& DeltaMetres, double Yaw, bool bUseCost, const TCHAR* Button = TEXT("OkButton"))
	{
		AddOnWindow(R, TEXT("Widget_Copy"), [=](FRun& Self, UUserWidget* Window)
		{
			SetBox(Window, TEXT("XNumberBox"), DeltaMetres.X);
			SetBox(Window, TEXT("YNumberBox"), DeltaMetres.Y);
			SetBox(Window, TEXT("ZNumberBox"), DeltaMetres.Z);
			SetBox(Window, TEXT("RotationZ"), Yaw);
			SetCost(Window, bUseCost);
			Self.Check(PressButton(Window, Button), FString::Printf(TEXT("Copy: %s with %s m, %.0f degrees, cost %d"), Button, *DeltaMetres.ToCompactString(), Yaw, bUseCost));
		});
	}

	void AddFillWindow(FRun& R, const FVector& BorderMetres, const FIntVector& Amount, const FVector2D& RampMetres, bool bUseCost, const TCHAR* Button = TEXT("OkButton"))
	{
		AddOnWindow(R, TEXT("Widget_Fill"), [=](FRun& Self, UUserWidget* Window)
		{
			SetBox(Window, TEXT("XBorder"), BorderMetres.X);
			SetBox(Window, TEXT("YBorder"), BorderMetres.Y);
			SetBox(Window, TEXT("ZBorder"), BorderMetres.Z);
			SetBox(Window, TEXT("XAmount"), Amount.X);
			SetBox(Window, TEXT("YAmount"), Amount.Y);
			SetBox(Window, TEXT("ZAmount"), Amount.Z);
			SetBox(Window, TEXT("XRamp"), RampMetres.X);
			SetBox(Window, TEXT("YRamp"), RampMetres.Y);
			SetCost(Window, bUseCost);
			Self.Check(PressButton(Window, Button), FString::Printf(TEXT("Fill: %s with gap %s m, amount %s, ramp %s m, cost %d"), Button, *BorderMetres.ToCompactString(), *Amount.ToString(),
				*RampMetres.ToString(), bUseCost));
		});
	}

	void AddCheckMessage(FRun& R, const FSceneRef& S, const FString& Want)
	{
		R.Steps.Add([S, Want](FRun& Self)
		{
			Self.Check(S->Message.Contains(Want), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, *Want));
			return EStep::Next;
		});
	}

	// The cost of one copy of the pattern, from the game's recipes (a beam's times its length)
	AreaActionsBuildings::FItemCounts PatternCost(const FRun& R, const FCopyState& C)
	{
		AreaActionsBuildings::FItemCounts Cost;
		for (const FPiece& Piece : C.Pattern)
		{
			// A wire is left out of the checks by place (it has none of its own), not out of the cost
			if ((Piece.bIgnored && !Piece.Class->IsChildOf<AFGBuildableWire>()) || !Piece.BuiltWith)
			{
				continue;
			}
			int32 Times = Piece.Times;
			if (Piece.BeamLength > 0.0f)
			{
				Times = FMath::Max(1, Piece.Class->GetDefaultObject<AFGBuildableBeam>()->GetDismantleReturnsMultiplierForBeam(Piece.BeamLength));
			}
			for (const FItemAmount& Ingredient : UFGRecipe::GetIngredients(R.GetWorld(), Piece.BuiltWith))
			{
				Cost.FindOrAdd(Ingredient.ItemClass) += Ingredient.Amount * Times;
			}
			// A Blueprint Designer's copy comes with its storage, which the game's hologram charges with it
			if (const AFGBuildableBlueprintDesigner* Designer = Cast<AFGBuildableBlueprintDesigner>(Piece.Class->GetDefaultObject()); Designer && Designer->mDefaultStorageRecipe)
			{
				for (const FItemAmount& Ingredient : UFGRecipe::GetIngredients(R.GetWorld(), Designer->mDefaultStorageRecipe))
				{
					Cost.FindOrAdd(Ingredient.ItemClass) += Ingredient.Amount;
				}
			}
		}
		return Cost;
	}

	FString ItemsText(const AreaActionsBuildings::FItemCounts& Counts)
	{
		TArray<FString> Parts;
		for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Counts)
		{
			Parts.Add(FString::Printf(TEXT("%s %d"), *GetNameSafe(Entry.Key), Entry.Value));
		}
		return FString::Join(Parts, TEXT(", "));
	}

	// The depot keeps its contents in a private list; the test sets one item's amount there
	void SetDepot(UWorld* World, TSubclassOf<UFGItemDescriptor> ItemClass, int32 Amount)
	{
		AFGCentralStorageSubsystem* Depot = AFGCentralStorageSubsystem::Get(World);
		FArrayProperty* Property = Depot ? FindFProperty<FArrayProperty>(Depot->GetClass(), TEXT("mStoredItems")) : nullptr;
		TArray<FItemAmount>* Items = Property ? Property->ContainerPtrToValuePtr<TArray<FItemAmount>>(Depot) : nullptr;
		if (!Items)
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST no depot list"));
			return;
		}
		Items->RemoveAll([ItemClass](const FItemAmount& Entry) { return Entry.ItemClass == ItemClass; });
		if (Amount > 0)
		{
			Items->Emplace(ItemClass, Amount);
		}
	}

	int32 DepotCount(UWorld* World, TSubclassOf<UFGItemDescriptor> ItemClass)
	{
		const AFGCentralStorageSubsystem* Depot = AFGCentralStorageSubsystem::Get(World);
		return Depot ? Depot->GetNumItemsFromCentralStorage(ItemClass) : 0;
	}

	UFGInventoryComponent* PlayerInventory(const FRun& R)
	{
		AFGCharacterPlayer* Character = GetCharacter(R);
		return Character ? Character->GetInventory() : nullptr;
	}

	int32 StorageCount(const TWeakObjectPtr<AFGBuildableStorage>& Box, TSubclassOf<UFGItemDescriptor> ItemClass)
	{
		return Box.IsValid() ? Box->GetStorageInventory()->GetNumItems(ItemClass) : 0;
	}

	// Host of two games: all items of the player who does not act; -1 with one game
	int32 OtherItems(const FRun& R)
	{
		const APlayerController* Other = R.bMp && !R.bClient ? (R.bPeerActs ? R.GetLocalPlayer() : R.Peer.Get()) : nullptr;
		AFGCharacterPlayer* Character = Other ? Cast<AFGCharacterPlayer>(Other->GetPawn()) : nullptr;
		return Character ? Character->GetInventory()->GetNumItems(nullptr) : -1;
	}

	// The cost's sources, per item: Own in the player's inventory (their own items of the kind go first), Near in a container 15 m behind
	// the player, Far in one 600 m away, Depot in the depot; each a function of the item's cost
	void SetCostSources(FRun& R, FCopyState& C, TFunction<int32(int32)> Own, TFunction<int32(int32)> Near, TFunction<int32(int32)> Far, TFunction<int32(int32)> Depot)
	{
		UWorld* World = R.GetWorld();
		C.Cost = PatternCost(R, C);
		UFGInventoryComponent* Inventory = PlayerInventory(R);
		const APawn* Pawn = R.GetPlayer()->GetPawn();
		if (!C.NearBox.IsValid())
		{
			C.NearBox = SpawnStorage(R, Ground(R, Pawn->GetActorLocation() - Pawn->GetActorForwardVector() * 1500.0), 0, 0);
			C.FarBox = SpawnStorage(R, Ground(R, Pawn->GetActorLocation() + FVector(0, 60000, 0)), 0, 0);
		}
		C.Inventory.Reset();
		C.Near.Reset();
		C.Far.Reset();
		C.Depot.Reset();
		for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C.Cost)
		{
			auto Fill = [&Entry](UFGInventoryComponent* Into, int32 Amount)
			{
				if (Into)
				{
					Into->Remove(Entry.Key, Into->GetNumItems(Entry.Key));
					if (Amount > 0)
					{
						Into->AddStack(FInventoryStack(Amount, Entry.Key), true);
					}
				}
			};
			Fill(Inventory, Own(Entry.Value));
			Fill(C.NearBox.IsValid() ? C.NearBox->GetStorageInventory() : nullptr, Near(Entry.Value));
			Fill(C.FarBox.IsValid() ? C.FarBox->GetStorageInventory() : nullptr, Far(Entry.Value));
			SetDepot(World, Entry.Key, Depot(Entry.Value));
			C.Inventory.Add(Entry.Key, Inventory ? Inventory->GetNumItems(Entry.Key) : 0);
			C.Near.Add(Entry.Key, StorageCount(C.NearBox, Entry.Key));
			C.Far.Add(Entry.Key, StorageCount(C.FarBox, Entry.Key));
			C.Depot.Add(Entry.Key, DepotCount(World, Entry.Key));
		}
		C.OtherItems = OtherItems(R);
		// The containers are buildings too
		CountWorld(R, C);
		R.Step(FString::Printf(TEXT("cost %s; inventory %s; near %s; far %s; depot %s"), *ItemsText(C.Cost), *ItemsText(C.Inventory), *ItemsText(C.Near), *ItemsText(C.Far), *ItemsText(C.Depot)));
	}

	int32 CostNone(int32) { return 0; }
	int32 CostOne(int32) { return 1; }
	int32 CostAllButOne(int32 Cost) { return Cost - 1; }
	int32 CostAll(int32 Cost) { return Cost; }

	// Each source lost exactly what Taken says (Own, Near, Depot), the far container nothing
	void CheckSources(FRun& R, const FCopyState& C, TFunction<int32(int32)> FromOwn, TFunction<int32(int32)> FromNear, TFunction<int32(int32)> FromDepot, const TCHAR* When)
	{
		UFGInventoryComponent* Inventory = PlayerInventory(R);
		for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C.Cost)
		{
			const int32 Own = Inventory ? Inventory->GetNumItems(Entry.Key) : -1;
			const int32 Near = StorageCount(C.NearBox, Entry.Key);
			const int32 Far = StorageCount(C.FarBox, Entry.Key);
			const int32 Depot = DepotCount(R.GetWorld(), Entry.Key);
			const int32 WantOwn = C.Inventory.FindRef(Entry.Key) - FromOwn(Entry.Value);
			const int32 WantNear = C.Near.FindRef(Entry.Key) - FromNear(Entry.Value);
			const int32 WantDepot = C.Depot.FindRef(Entry.Key) - FromDepot(Entry.Value);
			R.Check(Own == WantOwn && Near == WantNear && Far == C.Far.FindRef(Entry.Key) && Depot == WantDepot,
				FString::Printf(TEXT("%s: %s inventory %d (want %d), near %d (want %d), far %d (want %d), depot %d (want %d)"), When, *GetNameSafe(Entry.Key), Own, WantOwn,
					Near, WantNear, Far, C.Far.FindRef(Entry.Key), Depot, WantDepot));
		}
		if (R.bMp)
		{
			R.Check(OtherItems(R) == C.OtherItems, FString::Printf(TEXT("%s: the other player's inventory %d items (were %d)"), When, OtherItems(R), C.OtherItems));
		}
	}

	void CheckNothingBuilt(FRun& R, const FCopyState& C, const TCHAR* When)
	{
		const int32 Actors = ActorCount(R.GetWorld()), Lightweights = LightweightCount(R.GetWorld());
		R.Check(Actors == C.ActorsBefore && Lightweights == C.LightweightsBefore,
			FString::Printf(TEXT("%s: actors %d (were %d), lightweights %d (were %d)"), When, Actors, C.ActorsBefore, Lightweights, C.LightweightsBefore));
	}

	// A copy scene: the pattern and the area; the world's counts after it
	void AddCopyScene(FRun& R, const FSceneRef& S, const FCopyRef& C, TFunction<void(FRun&, FScene&, FCopyState&)> Build, double Side = 0.0)
	{
		AddScene(R, S, 4000.0, [C, Build](FRun& Self, FScene& Scene)
		{
			Build(Self, Scene, *C);
			C->Pivot = PlacesCenter(*C);
			Self.Step(FString::Printf(TEXT("pattern: %d pieces at %s, places centre %s"), C->Pattern.Num(), *C->Base.ToCompactString(), *C->Pivot.ToCompactString()));
		}, Side);
		AddBoth(R, [C](FRun& Self)
		{
			CountWorld(Self, *C);
			C->JobsBefore = AAreaActionsServerSubsystem::FinishedJobs;
			return EStep::Next;
		});
	}

	// One Copy through the window and its result window
	void AddCopy(FRun& R, const FSceneRef& S, const FCopyRef& C, const FVector& DeltaMetres, double Yaw, bool bUseCost)
	{
		AddBoth(R, [C, DeltaMetres, Yaw](FRun& Self)
		{
			C->Delta = DeltaMetres * 100.0;
			C->Yaw = Yaw;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Copy"));
		AddCopyWindow(R, DeltaMetres, Yaw, bUseCost);
		AddResultWindow(R, S);
	}

	void AddCopyBasic(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		AddCopy(R, S, C, FVector(20, 0, 0), 0.0, false);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			if (!Self.bClient)
			{
				Self.Check(AAreaActionsServerSubsystem::FinishedJobs - C->JobsBefore == 1, TEXT("one AAJOB line"));
			}
			return EStep::Next;
		});
	}

	void AddCopyRotate(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		// Round the middle of the area
		AddCopy(R, S, C, FVector(0, 100, 0), 90.0, false);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		R.Steps.Add([C](FRun& Self) { CheckCopies(Self, *C, true, TEXT("turned round the middle")); return EStep::Next; });
		// Round a centre picked on the Constructor
		R.Steps.Add([C](FRun& Self) { C->Delta = FVector(0, -10000, 0); C->Yaw = 90.0; return EStep::Next; });
		AddOpenAction(R, TEXT("Copy"));
		AddPress(R, TEXT("Widget_Copy"), TEXT("SetRotationCenter"));
		R.Steps.Add([C](FRun& Self)
		{
			if (const FPiece* Machine = C->Pattern.FindByPredicate([](const FPiece& Piece) { return Piece.Class->IsChildOf(AFGBuildableManufacturer::StaticClass()); }))
			{
				LookAt(Self, Machine->Transform.GetLocation() + FVector(0, 0, 300));
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([](FRun& Self)
		{
			FHitResult Hit;
			const bool bHit = AimHit(Self, Hit);
			Self.Check(bHit && Cast<AFGBuildableManufacturer>(HitOwner(Self.GetWorld(), Hit)), FString::Printf(TEXT("aim hits the Constructor (%s)"), bHit ? *GetNameSafe(Hit.GetActor()) : TEXT("nothing")));
			Self.Step(TEXT("left click picks the rotation centre"));
			PressKey(Self, EKeys::LeftMouseButton);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([C](FRun& Self)
		{
			UClass* MarkerClass = LoadClass<AActor>(nullptr, TEXT("/AreaActionsReborn/Actions/Copy/CopyRotationCenter.CopyRotationCenter_C"));
			AActor* Marker = MarkerClass ? UGameplayStatics::GetActorOfClass(Self.GetWorld(), MarkerClass) : nullptr;
			if (Self.Check(Marker != nullptr, FString::Printf(TEXT("rotation centre marker %s"), Marker ? *Marker->GetActorLocation().ToCompactString() : TEXT("none"))))
			{
				C->Pivot = FVector(Marker->GetActorLocation().X, Marker->GetActorLocation().Y, 0.0);
			}
			return EStep::Next;
		});
		AddCopyWindow(R, FVector(0, -100, 0), 90.0, false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		R.Steps.Add([C](FRun& Self) { CheckCopies(Self, *C, true, TEXT("turned round the picked centre")); return EStep::Next; });
	}

	// The copies land outside the area (80 m wide), so the second request finds only the pattern again
	void AddCopyTwice(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		R.Steps.Add([C](FRun& Self) { SetCostSources(Self, *C, [](int32 Cost) { return 2 * Cost; }, CostNone, CostNone, CostNone); return EStep::Next; });
		AddCopy(R, S, C, FVector(100, 0, 0), 0.0, true);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		R.Steps.Add([C](FRun& Self)
		{
			CheckSources(Self, *C, CostAll, CostNone, CostNone, TEXT("first copy"));
			for (TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Inventory)
			{
				Entry.Value -= C->Cost.FindRef(Entry.Key);
			}
			CountWorld(Self, *C);
			return EStep::Next;
		});
		AddCopy(R, S, C, FVector(100, 0, 0), 0.0, true);
		AddCheckMessage(R, S, TEXT("the same buildings already stand in every place"));
		R.Steps.Add([C](FRun& Self)
		{
			CheckSources(Self, *C, CostNone, CostNone, CostNone, TEXT("second copy"));
			CheckNothingBuilt(Self, *C, TEXT("second copy"));
			return EStep::Next;
		});
	}

	void AddCopySaveLoad(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		AddCopy(R, S, C, FVector(20, 0, 0), 0.0, false);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		R.Steps.Add([C](FRun& Self) { CheckCopies(Self, *C, true, TEXT("copied")); return EStep::Next; });
		AddSaveAndLoad(R, TEXT("AATest_CopySaveLoad"));
		R.Steps.Add([C](FRun& Self) { CheckCopies(Self, *C, true, TEXT("loaded")); return EStep::Next; });
		AddDeleteSave(R, TEXT("AATest_CopySaveLoad"));
	}

	// One of each item in the inventory, the rest in the container in range; the one out of range holds as much as the cost
	void AddCopyCost(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		AddHost(R, [C](FRun& Self) { SetCostSources(Self, *C, CostOne, CostAllButOne, CostAll, CostNone); return EStep::Next; });
		AddCopy(R, S, C, FVector(20, 0, 0), 0.0, true);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		AddChecks(R, [C](FRun& Self)
		{
			if (!Self.bClient)
			{
				CheckSources(Self, *C, CostOne, CostAllButOne, CostNone, TEXT("paid"));
			}
			CheckCopies(Self, *C, true, TEXT("paid"));
			return EStep::Next;
		});
	}

	void AddCopyCostMissing(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		R.Steps.Add([C](FRun& Self) { SetCostSources(Self, *C, CostOne, CostNone, CostAll, CostNone); return EStep::Next; });
		AddCopy(R, S, C, FVector(20, 0, 0), 0.0, true);
		R.Steps.Add([S, C](FRun& Self)
		{
			Self.Check(S->Message.StartsWith(TEXT("Missing: ")), FString::Printf(TEXT("result '%s' lists what is missing"), *S->Message));
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				const FString Want = FString::Printf(TEXT("%d %s"), Entry.Value - 1, *UFGItemDescriptor::GetItemName(Entry.Key).ToString());
				Self.Check(Entry.Value == 1 ? !S->Message.Contains(UFGItemDescriptor::GetItemName(Entry.Key).ToString()) : S->Message.Contains(Want),
					FString::Printf(TEXT("missing has '%s'"), *Want));
			}
			CheckSources(Self, *C, CostNone, CostNone, CostNone, TEXT("nothing taken"));
			CheckNothingBuilt(Self, *C, TEXT("nothing built"));
			return EStep::Next;
		});
	}

	// The cost of a Blueprint Designer's copy is the designer's recipe plus its storage's (mDefaultStorageRecipe): first the inventory
	// holds the designer's part only (one item short of it when the storage's recipe has no ingredients), so nothing is built or taken;
	// then the whole cost, taken to the item
	void AddCopyCostDesigner(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, [](FRun& Self, FScene& Scene, FCopyState& State)
		{
			State.Base = Ground(Self, Scene.Center);
			AFGBuildable* Designer = AddActor(Self, Scene, State, TEXT("Build_BlueprintDesigner"), TEXT("Recipe_BlueprintDesigner"), FTransform(State.Base));
			// The game's hologram builds the storage with the designer; a spawned one gets it as the copy's does
			if (Designer)
			{
				const AFGBuildable* Storage = AreaActionsBuildings::MakeDesignerStorage(Cast<AFGBuildableBlueprintDesigner>(Designer), nullptr);
				Self.Check(Storage != nullptr, FString::Printf(TEXT("the designer's storage: %s"), *GetNameSafe(Storage)));
			}
			AddControlStorages(Self, Scene);
		});
		// The designers around the scene and its copy 100 m along X, and how many of them have their storage
		const auto Designers = [S](FRun& Self, int32& Count, int32& WithStorage)
		{
			static const FObjectPropertyBase* Property = FindFProperty<FObjectPropertyBase>(AFGBuildableBlueprintDesigner::StaticClass(), TEXT("mStorage"));
			const FBox Near(S->Center - FVector(5000.0, 5000.0, 5000.0), S->Center + FVector(15000.0, 5000.0, 5000.0));
			Count = WithStorage = 0;
			for (TActorIterator<AFGBuildableBlueprintDesigner> It(Self.GetWorld()); It; ++It)
			{
				if (!Near.IsInsideOrOn(It->GetActorLocation()))
				{
					continue;
				}
				++Count;
				WithStorage += Property && Property->GetObjectPropertyValue_InContainer(*It) ? 1 : 0;
			}
		};
		R.Steps.Add([C](FRun& Self)
		{
			SetCostSources(Self, *C, CostNone, CostNone, CostNone, CostNone);
			// The designer's own recipe only: the storage's items are missing
			UFGInventoryComponent* Inventory = PlayerInventory(Self);
			AreaActionsBuildings::FItemCounts Part;
			for (const FItemAmount& Ingredient : UFGRecipe::GetIngredients(Self.GetWorld(), C->Pattern[0].BuiltWith))
			{
				Part.FindOrAdd(Ingredient.ItemClass) += Ingredient.Amount;
			}
			const AFGBuildableBlueprintDesigner* Default = Cast<AFGBuildableBlueprintDesigner>(C->Pattern[0].Class->GetDefaultObject());
			const TSubclassOf<UFGRecipe> StorageRecipe = Default ? Default->mDefaultStorageRecipe : nullptr;
			AreaActionsBuildings::FItemCounts Storage;
			for (const FItemAmount& Ingredient : UFGRecipe::GetIngredients(Self.GetWorld(), StorageRecipe))
			{
				Storage.FindOrAdd(Ingredient.ItemClass) += Ingredient.Amount;
			}
			Self.Step(FString::Printf(TEXT("the designer's recipe %s; its storage's recipe %s: %s"), *ItemsText(Part), *GetNameSafe(StorageRecipe),
				Storage.IsEmpty() ? TEXT("no ingredients") : *ItemsText(Storage)));
			int32 Whole = 0, Own = 0;
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				Whole += Entry.Value;
				Own += Part.FindRef(Entry.Key) + Storage.FindRef(Entry.Key);
			}
			// The cost is the designer's plus the storage's, to the item; a storage recipe without ingredients adds nothing, and then one item
			// of the designer's own short stands for the missing part
			Self.Check(Whole == Own && C->Cost.Num() >= Part.Num(),
				FString::Printf(TEXT("the cost %s is the designer's %s plus the storage's"), *ItemsText(C->Cost), *ItemsText(Part)));
			if (Storage.IsEmpty() && !Part.IsEmpty())
			{
				for (TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Part)
				{
					--Entry.Value;
					break;
				}
			}
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Part)
			{
				if (Entry.Value > 0)
				{
					Inventory->AddStack(FInventoryStack(Entry.Value, Entry.Key), true);
				}
				C->Inventory.Add(Entry.Key, Inventory->GetNumItems(Entry.Key));
			}
			return EStep::Next;
		});
		AddCopy(R, S, C, FVector(100, 0, 0), 0.0, true);
		R.Steps.Add([S, C, Designers](FRun& Self)
		{
			Self.Check(S->Message.StartsWith(TEXT("Missing: ")), FString::Printf(TEXT("designer's part only: result '%s' lists what is missing"), *S->Message));
			CheckSources(Self, *C, CostNone, CostNone, CostNone, TEXT("designer's part only, nothing taken"));
			CheckNothingBuilt(Self, *C, TEXT("designer's part only, nothing built"));
			int32 Count = 0, WithStorage = 0;
			Designers(Self, Count, WithStorage);
			Self.Check(Count == 1 && WithStorage == 1, FString::Printf(TEXT("designer's part only: designers %d, with storage %d (want 1, 1)"), Count, WithStorage));
			return EStep::Next;
		});
		R.Steps.Add([C](FRun& Self) { SetCostSources(Self, *C, CostAll, CostNone, CostNone, CostNone); return EStep::Next; });
		AddCopy(R, S, C, FVector(100, 0, 0), 0.0, true);
		AddCheckMessage(R, S, TEXT("Copied 1 buildings."));
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([C, Designers](FRun& Self)
		{
			CheckSources(Self, *C, CostAll, CostNone, CostNone, TEXT("whole cost, paid"));
			int32 Count = 0, WithStorage = 0;
			Designers(Self, Count, WithStorage);
			Self.Check(Count == 2 && WithStorage == 2, FString::Printf(TEXT("whole cost: designers %d, with storage %d (want 2, 2)"), Count, WithStorage));
			return EStep::Next;
		});
	}

	void AddCopyNoCost(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		R.Steps.Add([C](FRun& Self)
		{
			SetCostSources(Self, *C, CostOne, CostNone, CostNone, CostNone);
			AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>();
			if (State)
			{
				State->SetCheatNoCost(true);
			}
			Self.Check(State && PlayerInventory(Self)->GetNoBuildCost(), TEXT("No Build Cost on"));
			return EStep::Next;
		});
		AddCopy(R, S, C, FVector(20, 0, 0), 0.0, true);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		R.Steps.Add([C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("no cost"));
			CheckSources(Self, *C, CostNone, CostNone, CostNone, TEXT("no cost"));
			if (AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>())
			{
				State->SetCheatNoCost(false);
			}
			return EStep::Next;
		});
	}

	// AA-071: one of each item in the inventory, the rest only in the depot; first the depot lacks one of the first item (only that one
	// is missing), then it has enough
	void AddCopyCostDepot(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		TSharedRef<TSubclassOf<UFGItemDescriptor>> Short = MakeShared<TSubclassOf<UFGItemDescriptor>>();
		R.Steps.Add([C, Short](FRun& Self)
		{
			SetCostSources(Self, *C, CostOne, CostNone, CostNone, CostAllButOne);
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				if (!*Short && Entry.Value > 1)
				{
					*Short = Entry.Key;
					SetDepot(Self.GetWorld(), Entry.Key, Entry.Value - 2);
					C->Depot[Entry.Key] = DepotCount(Self.GetWorld(), Entry.Key);
				}
			}
			Self.Step(FString::Printf(TEXT("depot short of one %s"), *GetNameSafe(Short->Get())));
			return EStep::Next;
		});
		AddCopy(R, S, C, FVector(20, 0, 0), 0.0, true);
		R.Steps.Add([S, C, Short](FRun& Self)
		{
			const FString Want = FString::Printf(TEXT("Missing: 1 %s"), *UFGItemDescriptor::GetItemName(*Short).ToString());
			Self.Check(S->Message == Want, FString::Printf(TEXT("result '%s' is '%s'"), *S->Message, *Want));
			CheckSources(Self, *C, CostNone, CostNone, CostNone, TEXT("short"));
			CheckNothingBuilt(Self, *C, TEXT("short"));
			return EStep::Next;
		});
		R.Steps.Add([C](FRun& Self) { SetCostSources(Self, *C, CostOne, CostNone, CostNone, CostAllButOne); return EStep::Next; });
		AddCopy(R, S, C, FVector(20, 0, 0), 0.0, true);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		R.Steps.Add([C](FRun& Self)
		{
			CheckSources(Self, *C, CostOne, CostNone, CostAllButOne, TEXT("paid from the depot"));
			CheckCopies(Self, *C, true, TEXT("paid from the depot"));
			return EStep::Next;
		});
	}

	// Fill's copies of the single foundation: Steps along X and Y, the given pitch, Z per step along X
	void CheckGrid(FRun& R, const FCopyState& C, const TArray<FIntPoint>& Steps, double Pitch, double RampX, const TCHAR* When)
	{
		const FPiece& Foundation = C.Pattern[0];
		int32 Found = 0;
		for (const FIntPoint& Step : Steps)
		{
			const FVector Want = Foundation.Transform.GetLocation() + FVector(Step.X * Pitch, Step.Y * Pitch, FMath::Abs(Step.X) * RampX);
			const bool bHere = FindLightweight(R.GetWorld(), Foundation.Class, Want) != nullptr;
			Found += bHere ? 1 : 0;
			if (!bHere)
			{
				R.Check(false, FString::Printf(TEXT("%s: no foundation at step %s, %s"), When, *Step.ToString(), *Want.ToCompactString()));
			}
		}
		R.Check(Found == Steps.Num() && LightweightCount(R.GetWorld()) == C.LightweightsBefore + Steps.Num(),
			FString::Printf(TEXT("%s: foundations in the grid %d of %d, lightweights %d (want %d)"), When, Found, Steps.Num(), LightweightCount(R.GetWorld()), C.LightweightsBefore + Steps.Num()));
	}

	// Amount (3, 2, 1) with a gap of 1 m and a drop of 1 m per step along X; negative: (-3, -2, 1) in the test place's negative X and Y
	void AddFillGrid(FRun& R, bool bNegative)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildSingle);
		R.Steps.Add([C, bNegative](FRun& Self)
		{
			Self.Check(!bNegative || (C->Base.X < 0.0 && C->Base.Y < 0.0), FString::Printf(TEXT("pattern at %s"), *C->Base.ToCompactString()));
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		const double Ramp = bNegative ? 0.0 : -1.0;
		AddFillWindow(R, FVector(1, 1, 0), bNegative ? FIntVector(-3, -2, 1) : FIntVector(3, 2, 1), FVector2D(Ramp, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Filled with 5 buildings."));
		AddChecks(R, [C, bNegative, Ramp](FRun& Self)
		{
			TArray<FIntPoint> Steps;
			for (int32 X = 0; X < 3; ++X)
			{
				for (int32 Y = 0; Y < 2; ++Y)
				{
					if (X || Y)
					{
						Steps.Add(bNegative ? FIntPoint(-X, -Y) : FIntPoint(X, Y));
					}
				}
			}
			// The foundation is 8 m: the step is 8 m and the gap
			CheckGrid(Self, *C, Steps, 900.0, Ramp * 100.0, bNegative ? TEXT("negative fill") : TEXT("fill"));
			return EStep::Next;
		});
	}

	// The game's holograms the preview spawned and has not destroyed
	int32 PreviewHolograms(FRun& Self)
	{
		int32 Holograms = 0;
		for (TActorIterator<AFGHologram> It(Self.GetWorld()); It; ++It)
		{
			Holograms += It->GetOwner() && It->GetOwner()->IsA<AAreaActionsPreview>() ? 1 : 0;
		}
		return Holograms;
	}

	void AddCopyPreview(FRun& R, const FCopyRef& C)
	{
		AddBoth(R, [C](FRun& Self) { C->Delta = FVector(2000, 0, 0); C->Yaw = 0.0; return EStep::Next; });
		AddOpenAction(R, TEXT("Copy"));
		AddCopyWindow(R, FVector(20, 0, 0), 0.0, false, TEXT("PreviewButton"));
		R.Steps.Add(WaitPreview());
		R.Steps.Add([C](FRun& Self)
		{
			Self.Check(AAreaActionsPreview::LiveGhosts == 10, FString::Printf(TEXT("ghosts %d (want 10)"), AAreaActionsPreview::LiveGhosts));
			// The game's own holograms, except the beam (its length)
			int32 Holograms = 0;
			// The build gun's colour comes from the custom depth stencil: each hologram's building meshes have the valid one (its guidelines,
			// ports and clearance keep their own, as in the build gun), and so has every instanced mesh of the preview
			const uint8 Stencil = AAreaActionsPreview::GetValidStencil();
			auto WithStencil = [Stencil](const AActor* Actor, int32& Meshes)
			{
				TInlineComponentArray<UMeshComponent*> Components(Actor);
				Meshes = Components.Num();
				return Algo::CountIf(Components, [Stencil](const UMeshComponent* Mesh) { return Mesh->bRenderCustomDepth && Mesh->CustomDepthStencilValue == Stencil; });
			};
			int32 Uncoloured = 0, Instanced = 0, InstancedColoured = 0;
			for (TActorIterator<AFGHologram> It(Self.GetWorld()); It; ++It)
			{
				if (It->GetOwner() && It->GetOwner()->IsA<AAreaActionsPreview>())
				{
					int32 Meshes = 0;
					++Holograms;
					Uncoloured += WithStencil(*It, Meshes) > 0 ? 0 : 1;
				}
			}
			for (TActorIterator<AAreaActionsPreview> It(Self.GetWorld()); It; ++It)
			{
				int32 Meshes = 0;
				InstancedColoured += WithStencil(*It, Meshes);
				Instanced += Meshes;
			}
			Self.Check(Holograms == 8, FString::Printf(TEXT("game holograms in the preview %d (want 8)"), Holograms));
			Self.Check(Stencil != 0 && Uncoloured == 0 && Instanced > 0 && InstancedColoured == Instanced, FString::Printf(
				TEXT("ghost stencil %d: holograms without it %d, instanced meshes with it %d of %d"), Stencil, Uncoloured, InstancedColoured, Instanced));
			CheckNothingBuilt(Self, *C, TEXT("preview"));
			return EStep::Next;
		});
	}

	// The preview shows ghosts, not buildings; Cancel and the tool put away leave none; a save made meanwhile has no copies
	void AddPreview(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		AddCopyPreview(R, C);
		AddOnWindow(R, TEXT("Widget_Copy"), [](FRun& Self, UUserWidget* Window)
		{
			Self.Check(CloseWithX(Self, Window), TEXT("Copy window closed with X"));
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AAreaActionsPreview::LiveGhosts == 0 && PreviewHolograms(Self) == 0 && !ActiveAction(Self), FString::Printf(TEXT("after Cancel: ghosts %d, holograms %d, action %s"),
				AAreaActionsPreview::LiveGhosts, PreviewHolograms(Self), *GetNameSafe(ActiveAction(Self))));
			return EStep::Next;
		});
		AddCopyPreview(R, C);
		R.Steps.Add([](FRun& Self)
		{
			AFGCharacterPlayer* Character = GetCharacter(Self);
			if (AAreaActionsEquipment* Tool = GetTool(Self); Character && Tool)
			{
				Character->UnequipEquipment(Tool);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AAreaActionsPreview::LiveGhosts == 0 && PreviewHolograms(Self) == 0 && !GetTool(Self), FString::Printf(TEXT("tool put away: ghosts %d, holograms %d, tool %s"),
				AAreaActionsPreview::LiveGhosts, PreviewHolograms(Self), *GetNameSafe(GetTool(Self))));
			return EStep::Next;
		});
		AddEquipTool(R);
		R.Steps.Add([S](FRun& Self) { Self.Check(SetToolArea(Self, *S), TEXT("tool area set again")); return EStep::Next; });
		AddCopyPreview(R, C);
		AddSaveAndLoad(R, TEXT("AATest_Preview"));
		R.Steps.Add([C](FRun& Self)
		{
			CheckCopies(Self, *C, false, TEXT("loaded after a preview"));
			Self.Check(AAreaActionsPreview::LiveGhosts == 0, FString::Printf(TEXT("ghosts after the load %d"), AAreaActionsPreview::LiveGhosts));
			return EStep::Next;
		});
		AddDeleteSave(R, TEXT("AATest_Preview"));
	}

	// The popup over a Copy or Fill window that stays open: its text, then OK, then the window is on top again without ghosts
	void AddNothingToPreview(FRun& R, const TCHAR* Window, const TCHAR* Way)
	{
		R.Steps.Add(WaitPreview());
		R.Steps.Add([Way](FRun& Self)
		{
			UFGPopupWidget* Popup = ShownPopup(Self);
			const FString Body = PopupBody(Popup);
			Self.Check(PopupTitle(Popup) == TEXT("Nothing to preview") && Body.Contains(TEXT("the same buildings already stand in every place")) && Body.Contains(Way),
				FString::Printf(TEXT("preview onto standing buildings says '%s': '%s'"), *PopupTitle(Popup), *Body));
			Self.Check(Popup && PressButton(Popup, TEXT("OkButton")), TEXT("its OK pressed"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		AddOnWindow(R, Window, [](FRun& Self, UUserWidget* Open)
		{
			Self.Check(IsShown(Open) && Open->IsVisible() && AAreaActionsPreview::LiveGhosts == 0 && PreviewHolograms(Self) == 0,
				FString::Printf(TEXT("the window stays open, ghosts %d"), AAreaActionsPreview::LiveGhosts));
		});
	}

	// AA-134: Copy opens with its copies beside the original (the area's width along its X axis, up to a whole metre); copies that all
	// fall onto equal buildings say so in the preview and as the result, in Fill too; a part of them builds the rest
	void AddCopyWindowOffset(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		// 12.5 m of foundations along X: the window must say 13
		const auto Foundations = [C](const FRun& Self, std::initializer_list<double> Places)
		{
			UClass* Class = GameClass(TEXT("Build_Foundation_8x1_01"));
			return static_cast<int32>(Algo::CountIf(Places, [&](double X) { return FindLightweight(Self.GetWorld(), Class, C->Base + FVector(X, 0, 0)) != nullptr; }));
		};
		AddCopyScene(R, S, C, [](FRun& Self, FScene& Scene, FCopyState& Copy)
		{
			Copy.Base = Ground(Self, Scene.Center);
			AddLightweight(Self, Copy, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(Copy.Base));
			AddLightweight(Self, Copy, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(Copy.Base + FVector(450, 0, 0)));
			AddControlStorages(Self, Scene);
			Scene.Inside.Add(Scene.Controls[0]);
		});
		AddOpenAction(R, TEXT("Copy"));
		AddOnWindow(R, TEXT("Widget_Copy"), [](FRun& Self, UUserWidget* Window) {});
		AddOnWindow(R, TEXT("Widget_Copy"), [](FRun& Self, UUserWidget* Window)
		{
			const FString X = DrawnNumber(Window, TEXT("XNumberBox")), Y = DrawnNumber(Window, TEXT("YNumberBox")), Z = DrawnNumber(Window, TEXT("ZNumberBox"));
			const FString Turn = DrawnNumber(Window, TEXT("RotationZ"));
			Self.Check(X == TEXT("13") && Y == TEXT("0") && Z == TEXT("0") && Turn == TEXT("0"), FString::Printf(TEXT("Copy opens with offset %s, %s, %s, rotation %s (want 13, 0, 0, 0)"), *X, *Y, *Z, *Turn));
			SetCost(Window, false);
			Self.Check(PressButton(Window, TEXT("PreviewButton")), TEXT("Preview pressed, no number typed"));
		});
		R.Steps.Add(WaitPreview());
		R.Steps.Add([C](FRun& Self)
		{
			int32 Beside = 0;
			for (TActorIterator<AFGHologram> It(Self.GetWorld()); It; ++It)
			{
				const FVector At = It->GetActorLocation() - C->Base;
				Beside += It->GetOwner() && It->GetOwner()->IsA<AAreaActionsPreview>() && (At.Equals(FVector(1300, 0, 0), 1.0) || At.Equals(FVector(1750, 0, 0), 1.0)) ? 1 : 0;
			}
			Self.Check(AAreaActionsPreview::LiveGhosts == 2 && Beside == 2, FString::Printf(TEXT("ghosts %d (want 2), beside the original %d (want 2)"), AAreaActionsPreview::LiveGhosts, Beside));
			CheckNothingBuilt(Self, *C, TEXT("preview"));
			return EStep::Next;
		});
		AddPress(R, TEXT("Widget_Copy"), TEXT("OkButton"));
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Copied 2 buildings."));
		R.Steps.Add([C, Foundations](FRun& Self)
		{
			Self.Check(Foundations(Self, { 0.0, 450.0, 1300.0, 1750.0 }) == 4 && LightweightCount(Self.GetWorld()) == C->LightweightsBefore + 2,
				FString::Printf(TEXT("the copies stand beside the original: foundations in place %d of 4"), Foundations(Self, { 0.0, 450.0, 1300.0, 1750.0 })));
			CountWorld(Self, *C);
			return EStep::Next;
		});
		// All copies onto their originals
		AddOpenAction(R, TEXT("Copy"));
		AddCopyWindow(R, FVector::ZeroVector, 0.0, false, TEXT("PreviewButton"));
		AddNothingToPreview(R, TEXT("Widget_Copy"), TEXT("Paste to location"));
		AddPress(R, TEXT("Widget_Copy"), TEXT("OkButton"));
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("the same buildings already stand in every place"));
		AddCheckMessage(R, S, TEXT("Paste to location"));
		R.Steps.Add([C](FRun& Self) { CheckNothingBuilt(Self, *C, TEXT("copy onto the originals")); return EStep::Next; });
		// The area holds four now: moved by 13 m two fall onto the first copy, two are new
		AddCopy(R, S, C, FVector(13, 0, 0), 0.0, false);
		AddCheckMessage(R, S, TEXT("Copied 2 buildings."));
		R.Steps.Add([C, Foundations](FRun& Self)
		{
			Self.Check(Foundations(Self, { 2600.0, 3050.0 }) == 2 && LightweightCount(Self.GetWorld()) == C->LightweightsBefore + 2,
				FString::Printf(TEXT("the new half is built: foundations in place %d of 2, lightweights %d (want %d)"), Foundations(Self, { 2600.0, 3050.0 }),
					LightweightCount(Self.GetWorld()), C->LightweightsBefore + 2));
			return EStep::Next;
		});
		// Fill: its numbers start as before; the same Fill again builds nothing (its copies stand outside the area)
		AddOpenAction(R, TEXT("Fill"));
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window) {});
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window)
		{
			FString Shown;
			for (const TCHAR* Field : { TEXT("XAmount"), TEXT("YAmount"), TEXT("ZAmount"), TEXT("XBorder"), TEXT("YBorder"), TEXT("ZBorder"), TEXT("XRamp"), TEXT("YRamp") })
			{
				Shown += DrawnNumber(Window, Field) + TEXT(" ");
			}
			Self.Check(Shown == TEXT("1 1 1 0 0 0 0 0 "), FString::Printf(TEXT("Fill opens with %s(want 1 1 1 0 0 0 0 0)"), *Shown));
		});
		AddFillWindow(R, FVector(100, 0, 0), FIntVector(2, 1, 1), FVector2D(0, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Filled with 6 buildings."));
		R.Steps.Add([C](FRun& Self) { CountWorld(Self, *C); return EStep::Next; });
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(100, 0, 0), FIntVector(2, 1, 1), FVector2D(0, 0), false, TEXT("PreviewButton"));
		AddNothingToPreview(R, TEXT("Widget_Fill"), TEXT("Fill to location"));
		AddPress(R, TEXT("Widget_Fill"), TEXT("OkButton"));
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("the same buildings already stand in every place"));
		AddCheckMessage(R, S, TEXT("Fill to location"));
		R.Steps.Add([C](FRun& Self) { CheckNothingBuilt(Self, *C, TEXT("the same Fill again")); return EStep::Next; });
	}

	// AA-088: Fill's preview follows every field without a click on Preview, a grid of 101 x 50 too, within 50 ms of the mod's part of a
	// frame; every field has a tip; too many copies only take the ghosts away
	void AddFillLivePreview(FRun& R)
	{
		struct FGrid { FIntVector Amount = FIntVector(1, 1, 1); FVector Gap = FVector::ZeroVector; FVector2D Ramp = FVector2D::ZeroVector; };
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		TSharedRef<FGrid> Grid = MakeShared<FGrid>();
		AddCopyScene(R, S, C, BuildSingle);
		AddOpenAction(R, TEXT("Fill"));
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window) {});
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window)
		{
			TSet<FString> Tips;
			for (const TCHAR* Field : { TEXT("XAmount"), TEXT("YAmount"), TEXT("ZAmount"), TEXT("XBorder"), TEXT("YBorder"), TEXT("ZBorder"), TEXT("XRamp"), TEXT("YRamp"), TEXT("UseBuildCost"),
				TEXT("MaxDistNumberBox"), TEXT("MaxDistSlider") })
			{
				// The first tip from the field outwards, as the game shows it under the mouse
				FString Tip;
				for (const UWidget* Widget = Window->GetWidgetFromName(Field); Widget && Tip.IsEmpty(); Widget = Widget->GetParent())
				{
					Tip = Widget->GetToolTipText().ToString();
				}
				const bool bExample = Tip.FindLastCharByPredicate([](TCHAR Letter) { return FChar::IsDigit(Letter); }) != INDEX_NONE;
				Self.Check(bExample && Tip.EndsWith(TEXT(".")), FString::Printf(TEXT("tip of %s: '%s'"), Field, *Tip));
				Tips.Add(Tip);
			}
			Self.Check(Tips.Num() == 10, FString::Printf(TEXT("different tips %d (want 10: the distance's field and slider share one)"), Tips.Num()));
			SetCost(Window, false);
		});
		R.Steps.Add(WaitCalm(30));
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		const auto AddField = [&R, S, C, Grid](const TCHAR* Field, double Value, TFunction<void(FGrid&)> Change)
		{
			AddOnWindow(R, TEXT("Widget_Fill"), [Field, Value, Grid, Change](FRun& Self, UUserWidget* Window)
			{
				Change(*Grid);
				SetBox(Window, Field, Value);
			});
			R.Steps.Add(WaitPreview());
			R.Steps.Add([S, C, Grid, Field, Value](FRun& Self)
			{
				// The foundation is 8 x 8 x 1 m; every ghost is a hologram or an instance of the foundation's own mesh at its place
				TArray<FVector> Shown;
				for (TActorIterator<AFGHologram> It(Self.GetWorld()); It; ++It)
				{
					if (It->GetOwner() && It->GetOwner()->IsA<AAreaActionsPreview>())
					{
						Shown.Add(It->GetActorLocation());
					}
				}
				const int32 Holograms = Shown.Num();
				// Where the foundation's mesh lies in the foundation
				TArray<AreaActionsBuildings::FSnapshot> Source;
				AreaActionsBuildings::CollectAll(Self.GetWorld(), S->Area, Source);
				TArray<TPair<UStaticMesh*, FTransform>> Parts;
				if (const AreaActionsBuildings::FSnapshot* Foundation = Source.FindByPredicate([](const AreaActionsBuildings::FSnapshot& Each) { return Each.LightweightIndex != INDEX_NONE; }))
				{
					AreaActionsBuildings::GetMeshes(Self.GetWorld(), *Foundation, Parts);
				}
				const FTransform Part = Parts.Num() == 1 ? Parts[0].Value : FTransform::Identity;
				for (TActorIterator<AAreaActionsPreview> It(Self.GetWorld()); It; ++It)
				{
					TInlineComponentArray<UInstancedStaticMeshComponent*> Meshes(*It);
					for (const UInstancedStaticMeshComponent* Mesh : Meshes)
					{
						for (int32 Each = 0; Each < Mesh->GetInstanceCount(); ++Each)
						{
							FTransform At;
							Mesh->GetInstanceTransform(Each, At, true);
							Shown.Add((Part.Inverse() * At).GetLocation());
						}
					}
				}
				TSet<FIntVector> Places;
				for (const FVector& At : Shown)
				{
					Places.Add(FIntVector(FMath::RoundToInt32(At.X - C->Base.X), FMath::RoundToInt32(At.Y - C->Base.Y), FMath::RoundToInt32(At.Z - C->Base.Z)));
				}
				int32 Want = 0, InPlace = 0;
				for (int32 X = 0; X < Grid->Amount.X; ++X)
				{
					for (int32 Y = 0; Y < Grid->Amount.Y; ++Y)
					{
						for (int32 Z = 0; Z < Grid->Amount.Z; ++Z)
						{
							if (X || Y || Z)
							{
								++Want;
								InPlace += Places.Contains(FIntVector(FMath::RoundToInt32(X * (800.0 + Grid->Gap.X)), FMath::RoundToInt32(Y * (800.0 + Grid->Gap.Y)),
									FMath::RoundToInt32(Z * (100.0 + Grid->Gap.Z) + X * Grid->Ramp.X + Y * Grid->Ramp.Y))) ? 1 : 0;
							}
						}
					}
				}
				Self.Check(AAreaActionsPreview::LiveGhosts == Want && Shown.Num() == Want && InPlace == Want && Holograms == FMath::Min(Want, 300), FString::Printf(
					TEXT("%s set to %g: ghosts %d, drawn %d, in place %d (want %d), holograms %d"), Field, Value, AAreaActionsPreview::LiveGhosts, Shown.Num(), InPlace, Want, Holograms));
				return EStep::Next;
			});
		};
		AddField(TEXT("XAmount"), 3, [](FGrid& G) { G.Amount.X = 3; });
		AddField(TEXT("YAmount"), 2, [](FGrid& G) { G.Amount.Y = 2; });
		AddField(TEXT("ZAmount"), 2, [](FGrid& G) { G.Amount.Z = 2; });
		AddField(TEXT("XBorder"), 1, [](FGrid& G) { G.Gap.X = 100; });
		AddField(TEXT("YBorder"), 2.5, [](FGrid& G) { G.Gap.Y = 250; });
		AddField(TEXT("ZBorder"), 3, [](FGrid& G) { G.Gap.Z = 300; });
		AddField(TEXT("XRamp"), -1, [](FGrid& G) { G.Ramp.X = -100; });
		AddField(TEXT("YRamp"), 0.5, [](FGrid& G) { G.Ramp.Y = 50; });
		// FillLarge's grid, every field once more
		AddField(TEXT("ZAmount"), 1, [](FGrid& G) { G.Amount.Z = 1; });
		AddField(TEXT("XAmount"), 101, [](FGrid& G) { G.Amount.X = 101; });
		AddField(TEXT("YAmount"), 50, [](FGrid& G) { G.Amount.Y = 50; });
		AddField(TEXT("XBorder"), 2, [](FGrid& G) { G.Gap.X = 200; });
		AddField(TEXT("YBorder"), 1, [](FGrid& G) { G.Gap.Y = 100; });
		AddField(TEXT("ZBorder"), 1, [](FGrid& G) { G.Gap.Z = 100; });
		AddField(TEXT("XRamp"), 0, [](FGrid& G) { G.Ramp.X = 0; });
		AddField(TEXT("YRamp"), 1, [](FGrid& G) { G.Ramp.Y = 100; });
		AddField(TEXT("XAmount"), 100, [](FGrid& G) { G.Amount.X = 100; });
		// 100 x 101 is over the limit: no popup while the player types, only no ghosts
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window) { SetBox(Window, TEXT("YAmount"), 101); });
		R.Steps.Add(WaitPreview());
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([C](FRun& Self)
		{
			Self.Check(AAreaActionsPreview::LiveGhosts == 0 && PreviewHolograms(Self) == 0 && !ShownPopup(Self), FString::Printf(TEXT("over the limit: ghosts %d, holograms %d, no popup %d"),
				AAreaActionsPreview::LiveGhosts, PreviewHolograms(Self), ShownPopup(Self) == nullptr));
			Self.Check(Self.MaxModMs > 0.0 && Self.MaxModMs <= 50.0, FString::Printf(TEXT("longest frame of the mod's part while the fields changed: %.1f ms (at most 50); whole game frame %.1f ms (information)"),
				Self.MaxModMs, Self.MaxFrameMs));
			CheckNothingBuilt(Self, *C, TEXT("preview"));
			return EStep::Next;
		});
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window) { Self.Check(CloseWithX(Self, Window), TEXT("Fill window closed with X")); });
	}

	// AA-072, two games: the runner gave the server's settings file 1.5 ms and 50 buildings, the client's 7 ms and 20000 (run_limits.ps1).
	// Each game uses its own file; the client's Fill of 99 copies meets the server's limit
	void AddServerLimits(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddBoth(R, [](FRun& Self)
		{
			const FString Limits = UAreaActionsConfig::DescribeLimits();
			const FString Want = Self.bClient ? TEXT("ServerBudgetMs=7 MaxSpawnPerRequest=20000 ") : TEXT("ServerBudgetMs=1.5 MaxSpawnPerRequest=50 ");
			Self.Check(Limits.StartsWith(Want), FString::Printf(TEXT("limits in this game: %s (want %s)"), *Limits, *Want));
			return EStep::Next;
		});
		AddCopyScene(R, S, C, BuildSingle);
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(10, 10, 1), FVector2D(0, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("99 buildings asked, at most 50 at once."));
		AddChecks(R, [C](FRun& Self) { CheckNothingBuilt(Self, *C, TEXT("over the server's limit")); return EStep::Next; });
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(7, 7, 1), FVector2D(0, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Filled with 48 buildings."));
	}

	// AA-072, one game: the page of limits has every number with a name and a tip; a change made as the mod menu makes it counts at once, a
	// value out of range is the nearest allowed one, and one set in the console stays
	void AddLimitsPage(FRun& R)
	{
		R.Steps.Add([](FRun& Self)
		{
			const UConfigPropertySection* Page = UAreaActionsConfig::GetLimits(Self.GetWorld()->GetGameInstance());
			if (!Self.Check(Page && Page->SectionProperties.Num() == 7, FString::Printf(TEXT("limits on the page: %d (want 7)"), Page ? Page->SectionProperties.Num() : -1)))
			{
				return EStep::Next;
			}
			for (const TPair<FString, TObjectPtr<UConfigProperty>>& Entry : Page->SectionProperties)
			{
				Self.Check(!Entry.Value->DisplayName.IsEmpty() && !Entry.Value->Tooltip.IsEmpty() && !Entry.Value->GetClass()->HasAnyClassFlags(CLASS_Native),
					FString::Printf(TEXT("%s: '%s', %s, tip '%s'"), *Entry.Key, *Entry.Value->DisplayName.ToString(), *Entry.Value->GetClass()->GetName(), *Entry.Value->Tooltip.ToString()));
			}
			const auto Variable = [](const TCHAR* Name) { return IConsoleManager::Get().FindConsoleVariable(*(FString(TEXT("AreaActions.")) + Name)); };
			const auto Set = [Page](const TCHAR* Name, int32 Value)
			{
				UConfigPropertyInteger* Number = Cast<UConfigPropertyInteger>(Page->SectionProperties.FindRef(Name));
				const int32 Old = Number ? Number->Value : 0;
				if (Number)
				{
					Number->Value = Value;
					Number->OnPropertyValueChanged.Broadcast();
				}
				return Old;
			};
			const int32 Corners = Set(TEXT("MaxCorners"), 77);
			Self.Check(Variable(TEXT("MaxCorners"))->GetInt() == 77, FString::Printf(TEXT("MaxCorners changed on the page to 77: %d counts"), Variable(TEXT("MaxCorners"))->GetInt()));
			Set(TEXT("MaxCorners"), -5);
			Self.Check(Variable(TEXT("MaxCorners"))->GetInt() == 3, FString::Printf(TEXT("-5 on the page: %d counts (want 3)"), Variable(TEXT("MaxCorners"))->GetInt()));
			Set(TEXT("MaxCorners"), Corners);
			const int32 Metres = Set(TEXT("MaxDistance"), 250);
			Self.Check(Variable(TEXT("MaxDistance"))->GetFloat() == 25000.0f, FString::Printf(TEXT("250 m on the page: %.0f cm"), Variable(TEXT("MaxDistance"))->GetFloat()));
			Set(TEXT("MaxDistance"), Metres);
			// Set in the console: that value stays; the variable goes back to the page's afterwards
			IConsoleVariable* Console = Variable(TEXT("DismantleActorsPerFrame"));
			Console->Set(TEXT("11"), ECVF_SetByConsole);
			const int32 PerFrame = Set(TEXT("DismantleActorsPerFrame"), 40);
			Self.Check(Console->GetInt() == 11, FString::Printf(TEXT("11 in the console, 40 on the page: %d counts (want 11)"), Console->GetInt()));
			Set(TEXT("DismantleActorsPerFrame"), PerFrame);
			Console->Set(*FString::FromInt(PerFrame), ECVF_SetByConsole);
			Self.Step(FString::Printf(TEXT("limits at the end: %s"), *UAreaActionsConfig::DescribeLimits()));
			return EStep::Next;
		});
	}

	// The building selection on a foundation (lightweight): its box
	void AddSelectLightweight(FRun& R)
	{
		AddEquipTool(R);
		TSharedRef<FTransform> Placed = MakeShared<FTransform>();
		R.Steps.Add([Placed](FRun& Self)
		{
			const APawn* Pawn = Self.GetPlayer()->GetPawn();
			FCopyState Built;
			*Placed = FTransform(FRotator(0, 23, 0), Ground(Self, Pawn->GetActorLocation() + Pawn->GetActorForwardVector() * 2000.0));
			AddLightweight(Self, Built, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), *Placed);
			Self.Check(Built.Pattern.Num() == 1, FString::Printf(TEXT("foundation built at %s"), *Placed->GetLocation().ToCompactString()));
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator14")), TEXT("building selection mode set"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		R.Steps.Add([Placed](FRun& Self) { LookAt(Self, Placed->GetLocation() + FVector(0, 0, 50)); return EStep::Next; });
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([](FRun& Self)
		{
			FHitResult Hit;
			const bool bHit = AimHit(Self, Hit);
			AreaActionsBuildings::FSnapshot Target;
			Self.Check(bHit && AreaActionsBuildings::FromHit(Self.GetWorld(), Hit, Target) && Target.Class == GameClass(TEXT("Build_Foundation_8x1_01")),
				FString::Printf(TEXT("aim hits the foundation (%s)"), bHit ? *GetNameSafe(Hit.GetActor()) : TEXT("nothing")));
			PressKey(Self, EKeys::LeftMouseButton);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([Placed](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			const FBox Box = GameClass(TEXT("Build_Foundation_8x1_01"))->GetDefaultObject<AFGBuildable>()->GetCombinedClearanceBox();
			double WantMinZ = UE_BIG_NUMBER, WantMaxZ = -UE_BIG_NUMBER;
			TArray<FVector> Want;
			for (int32 Index = 0; Index < 8; ++Index)
			{
				const FVector Corner = Placed->TransformPosition(FVector(Index & 1 ? Box.Max.X : Box.Min.X, Index & 2 ? Box.Max.Y : Box.Min.Y, Index & 4 ? Box.Max.Z : Box.Min.Z));
				WantMinZ = FMath::Min(WantMinZ, Corner.Z);
				WantMaxZ = FMath::Max(WantMaxZ, Corner.Z);
				if (Index < 4)
				{
					Want.Add(Corner);
				}
			}
			const TArray<FVector> Corners = VectorArray(Tool, TEXT("CornerLocations"));
			int32 Matched = 0;
			for (const FVector& Corner : Want)
			{
				Matched += Corners.ContainsByPredicate([&Corner](const FVector& Got) { return FVector::Dist2D(Corner, Got) <= 1.0; }) ? 1 : 0;
			}
			Self.Check(Box.IsValid && Corners.Num() == 4 && Matched == 4, FString::Printf(TEXT("corners %d, matching the foundation's box within 1 cm: %d"), Corners.Num(), Matched));
			const double MinZ = DoubleValue(Tool, TEXT("MinZ")), MaxZ = DoubleValue(Tool, TEXT("MaxZ"));
			Self.Check(FMath::Abs(MinZ - WantMinZ) <= 1.0 && FMath::Abs(MaxZ - WantMaxZ) <= 1.0, FString::Printf(TEXT("MinZ %.1f (box %.1f), MaxZ %.1f (box %.1f)"), MinZ, WantMinZ, MaxZ, WantMaxZ));
			return EStep::Next;
		});
	}

	// W5 on a Fill of 5049 foundations, then a request over AreaActions.MaxSpawnPerRequest refused before anything changes
	void AddFillLarge(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildSingle);
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			Self.StepTimeoutSec = 180.0;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(101, 50, 1), FVector2D(0, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Filled with 5,049 buildings."));
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([C](FRun& Self)
		{
			Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("longest frame of the mod's part during the job: %.1f ms (W5: 200); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			Self.Check(LightweightCount(Self.GetWorld()) == C->LightweightsBefore + 5049, FString::Printf(TEXT("lightweights %d (want %d)"), LightweightCount(Self.GetWorld()), C->LightweightsBefore + 5049));
			CountWorld(Self, *C);
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(200, 101, 1), FVector2D(0, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("at most 10,000 at once"));
		R.Steps.Add([C](FRun& Self)
		{
			CheckNothingBuilt(Self, *C, TEXT("refused request"));
			Self.StepTimeoutSec = 30.0;
			return EStep::Next;
		});
	}

	// --- What joins buildings (AA-087) ---

	UFGFactoryConnectionComponent* BeltPort(const AFGBuildable* Building, EFactoryConnectionDirection Direction)
	{
		TInlineComponentArray<UFGFactoryConnectionComponent*> Ports(Building);
		UFGFactoryConnectionComponent** Port = Ports.FindByPredicate([Direction](const UFGFactoryConnectionComponent* Each) { return Each->GetDirection() == Direction && !Each->GetConnection(); });
		return Port ? *Port : nullptr;
	}

	UFGPipeConnectionComponentBase* PipePort(const AFGBuildable* Building)
	{
		TInlineComponentArray<UFGPipeConnectionComponentBase*> Ports(Building);
		UFGPipeConnectionComponentBase** Port = Ports.FindByPredicate([](const UFGPipeConnectionComponentBase* Each) { return Each->GetPipeConnectionType() != EPipeConnectionType::PCT_SNAP_ONLY && !Each->GetConnection(); });
		return Port ? *Port : nullptr;
	}

	// A course between two places, leaving and arriving along the given directions; the actor stands at From and is not turned
	void SetCourse(AFGBuildable* Actor, const FVector& From, const FVector& Leave, const FVector& To, const FVector& Arrive)
	{
		IFGSplineBuildableInterface* Spline = Cast<IFGSplineBuildableInterface>(Actor);
		if (TArray<FSplinePointData>* Points = Spline ? Spline->GetMutableSplinePointData() : nullptr)
		{
			const double Length = FVector::Dist(From, To);
			Points->Reset();
			Points->Emplace(FVector::ZeroVector, Leave.GetSafeNormal() * Length);
			Points->Emplace(To - From, Arrive.GetSafeNormal() * Length);
		}
	}

	// A belt from an output port to an input port, or to a free place
	AFGBuildable* AddJoinedBelt(FRun& R, FScene& S, FCopyState& C, UFGFactoryConnectionComponent* From, UFGFactoryConnectionComponent* To, const FVector& FreeEnd = FVector::ZeroVector)
	{
		if (!From || (!To && FreeEnd.IsZero()))
		{
			R.Check(R.bClient, FString::Printf(TEXT("ports for a belt: from %d, to %d"), From != nullptr, To != nullptr));
			return nullptr;
		}
		const FVector Start = From->GetConnectorLocation();
		const FVector End = To ? To->GetConnectorLocation() : FreeEnd;
		AFGBuildable* Made = AddActor(R, S, C, TEXT("Build_ConveyorBeltMk1"), TEXT("Recipe_ConveyorBeltMk1"), FTransform(Start), [&](AFGBuildable* Actor)
		{
			SetCourse(Actor, Start, From->GetConnectorNormal(), End, To ? -To->GetConnectorNormal() : FVector(End - Start));
			// Before its BeginPlay a belt's ends have no direction yet, and the game connects none without
			AFGBuildableConveyorBelt* Belt = Cast<AFGBuildableConveyorBelt>(Actor);
			Belt->GetConnection0()->SetDirection(EFactoryConnectionDirection::FCD_INPUT);
			Belt->GetConnection1()->SetDirection(EFactoryConnectionDirection::FCD_OUTPUT);
			Belt->GetConnection0()->SetConnection(From);
			if (To)
			{
				Belt->GetConnection1()->SetConnection(To);
			}
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST belt before BeginPlay: joined %d %d, the port %d"), Belt->GetConnection0()->GetConnection() == From, Belt->GetConnection1()->GetConnection() == To,
				From->GetConnection() == Belt->GetConnection0());
		});
		const AFGBuildableConveyorBelt* Belt = Cast<AFGBuildableConveyorBelt>(Made);
		R.Check(Belt && Belt->GetConnection0()->GetConnection() == From && Belt->GetConnection1()->GetConnection() == To, TEXT("pattern belt joined"));
		return Made;
	}

	AFGBuildable* AddJoinedPipe(FRun& R, FScene& S, FCopyState& C, const TCHAR* ClassName, const TCHAR* RecipeName, UFGPipeConnectionComponentBase* From, UFGPipeConnectionComponentBase* To,
		const FVector& FreeEnd = FVector::ZeroVector)
	{
		if (!From || (!To && FreeEnd.IsZero()))
		{
			R.Check(R.bClient, FString::Printf(TEXT("ports for %s: from %d, to %d"), ClassName, From != nullptr, To != nullptr));
			return nullptr;
		}
		const FVector Start = From->GetConnectorLocation();
		const FVector End = To ? To->GetConnectorLocation() : FreeEnd;
		return AddActor(R, S, C, ClassName, RecipeName, FTransform(Start), [&](AFGBuildable* Actor)
		{
			AFGBuildablePipeBase* Pipe = Cast<AFGBuildablePipeBase>(Actor);
			SetCourse(Actor, Start, From->GetConnectorNormal(), End, To ? -To->GetConnectorNormal() : FVector(End - Start));
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s before its construction: connections %d %d"), ClassName, Pipe->GetConnection0() != nullptr, Pipe->GetConnection1() != nullptr);
			if (Pipe->GetConnection0() && Pipe->GetConnection1())
			{
				Pipe->GetConnection0()->SetConnection(From);
				if (To)
				{
					Pipe->GetConnection1()->SetConnection(To);
				}
			}
		});
	}

	AFGBuildable* AddWire(FRun& R, FScene& S, FCopyState& C, const AFGBuildable* From, const AFGBuildable* To)
	{
		UFGPowerConnectionComponent* A = From ? From->FindComponentByClass<UFGPowerConnectionComponent>() : nullptr;
		UFGPowerConnectionComponent* B = To ? To->FindComponentByClass<UFGPowerConnectionComponent>() : nullptr;
		if (!A || !B)
		{
			R.Check(R.bClient, TEXT("plugs for a wire"));
			return nullptr;
		}
		AFGBuildableWire* Wire = Cast<AFGBuildableWire>(AddActor(R, S, C, TEXT("Build_PowerLine"), TEXT("Recipe_PowerLine"), FTransform(A->GetComponentLocation())));
		const bool bJoined = Wire && Wire->Connect(A, B);
		R.Check(bJoined, TEXT("pattern wire"));
		if (bJoined)
		{
			C.Pattern.Last().Times = PriceTimes(Wire);
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST wire of %.0f cm: %d times its recipe"), Wire->GetLength(), C.Pattern.Last().Times);
		}
		return Wire;
	}

	// What a connection leads to, whatever its kind
	TArray<UFGConnectionComponent*> LeadsTo(const UFGConnectionComponent* Each)
	{
		TArray<UFGConnectionComponent*> Out;
		if (const UFGFactoryConnectionComponent* Belt = Cast<UFGFactoryConnectionComponent>(Each))
		{
			Out.Add(Belt->GetConnection());
		}
		else if (const UFGPipeConnectionComponentBase* Pipe = Cast<UFGPipeConnectionComponentBase>(Each))
		{
			Out.Add(Pipe->GetConnection());
		}
		else if (const UFGRailroadTrackConnectionComponent* Track = Cast<UFGRailroadTrackConnectionComponent>(Each))
		{
			Out.Append(Track->GetConnections());
		}
		else if (const UFGTrainPlatformConnection* Platform = Cast<UFGTrainPlatformConnection>(Each))
		{
			Out.Add(Platform->GetConnectedTo());
		}
		else if (const UFGCircuitConnectionComponent* Plug = Cast<UFGCircuitConnectionComponent>(Each))
		{
			TArray<UFGCircuitConnectionComponent*> Others;
			Plug->GetConnections(Others);
			Out.Append(Others);
		}
		Out.Remove(nullptr);
		return Out;
	}

	// The track a train platform keeps, or the building itself
	TArray<AFGBuildable*> WithTrack(AFGBuildable* Building)
	{
		TArray<AFGBuildable*> Out = { Building };
		if (const AFGBuildableTrainPlatform* Platform = Cast<AFGBuildableTrainPlatform>(Building); Platform && Platform->GetTrackPosition().Track.IsValid())
		{
			Out.Add(Platform->GetTrackPosition().Track.Get());
		}
		return Out;
	}

	// The copy of each building of the pattern that has connections, found by its class and place
	void PairCopies(const FRun& R, const FCopyState& C, TMap<const AActor*, AFGBuildable*>& Pairs, TArray<AFGBuildable*>& Pattern)
	{
		// Two tracks behind a switch start at one place: each is taken once
		TSet<const AActor*> Taken;
		for (const FPiece& Piece : C.Pattern)
		{
			AFGBuildable* Source = Piece.bLightweight || Piece.Class->IsChildOf<AFGBuildableWire>() ? nullptr : FindActor(R.GetWorld(), Piece.Class, Piece.Transform.GetLocation(), 1.0, &Taken);
			AFGBuildable* Copy = Source ? FindActor(R.GetWorld(), Piece.Class, Expected(C, Piece).GetLocation(), 1.0, &Taken) : nullptr;
			Taken.Add(Source);
			Taken.Add(Copy);
			const TArray<AFGBuildable*> Sources = Source ? WithTrack(Source) : TArray<AFGBuildable*>();
			const TArray<AFGBuildable*> Copies = Copy ? WithTrack(Copy) : TArray<AFGBuildable*>();
			for (int32 Index = 0; Index < Sources.Num(); ++Index)
			{
				Pattern.Add(Sources[Index]);
				if (Copies.IsValidIndex(Index))
				{
					Pairs.Add(Sources[Index], Copies[Index]);
				}
			}
		}
	}

	// Every joint between two buildings of the pattern is there between their copies, no copy is joined to the pattern, and no joint of a
	// copy is new. Want is the number of joints (each counted once) of the pattern the copy must have
	void CheckJoints(FRun& R, const FCopyState& C, int32 Want, const TCHAR* When)
	{
		TMap<const AActor*, AFGBuildable*> Pairs;
		TArray<AFGBuildable*> Pattern;
		PairCopies(R, C, Pairs, Pattern);
		TSet<const AActor*> Originals;
		Algo::Transform(Pattern, Originals, [](const AFGBuildable* Each) { return Each; });
		int32 Joined = 0, Missing = 0, ToPattern = 0, OfCopies = 0;
		for (const AFGBuildable* Source : Pattern)
		{
			const AFGBuildable* Copy = Pairs.FindRef(Source);
			TInlineComponentArray<UFGConnectionComponent*> Ends(Source);
			for (const UFGConnectionComponent* End : Ends)
			{
				const UFGConnectionComponent* CopyEnd = Copy ? FindObjectFast<UFGConnectionComponent>(const_cast<AFGBuildable*>(Copy), End->GetFName()) : nullptr;
				const TArray<UFGConnectionComponent*> CopyLeads = CopyEnd ? LeadsTo(CopyEnd) : TArray<UFGConnectionComponent*>();
				OfCopies += CopyLeads.Num();
				ToPattern += Algo::CountIf(CopyLeads, [&Originals](const UFGConnectionComponent* Each) { return Originals.Contains(Each->GetOwner()); });
				for (const UFGConnectionComponent* Other : LeadsTo(End))
				{
					const AFGBuildable* OtherCopy = Pairs.FindRef(Other->GetOwner());
					if (!Copy || !OtherCopy)
					{
						continue;
					}
					const bool bOk = CopyLeads.ContainsByPredicate([&](const UFGConnectionComponent* Each) { return Each->GetOwner() == OtherCopy && Each->GetFName() == Other->GetFName(); });
					Joined += bOk ? 1 : 0;
					Missing += bOk ? 0 : 1;
					if (!bOk)
					{
						UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s: %s.%s not joined to %s.%s"), When, *Copy->GetName(), *End->GetName(), *OtherCopy->GetName(), *Other->GetName());
					}
				}
			}
		}
		for (int32 Each = 0; Joined != Want * 2 && Each < Pattern.Num(); ++Each)
		{
			for (const AFGBuildable* Building : { static_cast<const AFGBuildable*>(Pattern[Each]), static_cast<const AFGBuildable*>(Pairs.FindRef(Pattern[Each])) })
			{
				TInlineComponentArray<UFGConnectionComponent*> Ends;
				if (Building)
				{
					Building->GetComponents(Ends);
				}
				for (const UFGConnectionComponent* End : Ends)
				{
					for (const UFGConnectionComponent* Other : LeadsTo(End))
					{
						UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s joint: %s.%s to %s.%s"), When, *Building->GetName(), *End->GetName(), *GetNameSafe(Other->GetOwner()), *Other->GetName());
					}
				}
			}
		}
		// Both sides of a joint were counted
		R.Check(Joined == Want * 2 && Missing == 0 && ToPattern == 0 && OfCopies == Joined, FString::Printf(TEXT("%s: joints between the copies %d of %d (want %d), missing %d, to the pattern %d"), When,
			Joined / 2, OfCopies / 2, Want, Missing / 2, ToPattern));
	}

	// The copied course has the points of the pattern's, turned
	void CheckCourses(FRun& R, const FCopyState& C, int32 Want, const TCHAR* When)
	{
		int32 Same = 0;
		double Worst = 0.0;
		TSet<const AActor*> Taken;
		for (const FPiece& Piece : C.Pattern)
		{
			const AFGBuildable* Source = Piece.bLightweight ? nullptr : FindActor(R.GetWorld(), Piece.Class, Piece.Transform.GetLocation(), 1.0, &Taken);
			const AFGBuildable* Copy = Source ? FindActor(R.GetWorld(), Piece.Class, Expected(C, Piece).GetLocation(), 1.0, &Taken) : nullptr;
			Taken.Add(Source);
			Taken.Add(Copy);
			const IFGSplineBuildableInterface* From = Cast<IFGSplineBuildableInterface>(Source);
			const IFGSplineBuildableInterface* To = Cast<IFGSplineBuildableInterface>(Copy);
			if (!From || !To || From->GetSplinePointData().Num() != To->GetSplinePointData().Num())
			{
				continue;
			}
			const FQuat Turn(FRotator(0, C.Yaw, 0));
			double Off = 0.0;
			for (int32 Point = 0; Point < From->GetSplinePointData().Num(); ++Point)
			{
				const FSplinePointData& A = From->GetSplinePointData()[Point];
				const FSplinePointData& B = To->GetSplinePointData()[Point];
				Off = FMath::Max3(Off, FVector::Dist(Turn.RotateVector(A.Location), B.Location), FVector::Dist(Turn.RotateVector(A.LeaveTangent), B.LeaveTangent));
			}
			Worst = FMath::Max(Worst, Off);
			Same += Off <= 1.0 ? 1 : 0;
		}
		R.Check(Same == Want, FString::Printf(TEXT("%s: courses like the pattern's %d (want %d), farthest point %.2f cm"), When, Same, Want, Worst));
	}

	// BuildBasic with a belt from one container to another, one from the lift's top to a container, and a belt that ends outside the area
	void BuildBelts(FRun& R, FScene& S, FCopyState& C)
	{
		BuildBasic(R, S, C);
		AFGBuildable* From = AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(1800, -1800, 50)));
		AFGBuildable* To = AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(1800, 1200, 50)));
		if (R.bClient)
		{
			// The host's belts and lift, as they came to this game: their places follow from ports this side does not join
			AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(3300, 0, 50)));
			int32 Found = 0;
			for (TActorIterator<AFGBuildableConveyorBase> It(R.GetWorld()); It; ++It)
			{
				const FVector At = It->GetActorLocation();
				if (FVector::Dist2D(At, C.Base) > 5000.0 || C.Pattern.ContainsByPredicate([&](const FPiece& Each) { return Each.Class == It->GetClass() && Each.Transform.GetLocation().Equals(At, 5.0); }))
				{
					continue;
				}
				C.Pattern.Add(MakePiece(It->GetClass(), It->GetActorTransform(), false, -1.0f, It->GetBuiltWithRecipe()));
				C.Pattern.Last().bIgnored = It->GetConnection1()->GetConnectorLocation().X > C.Base.X + 4000.0;
				S.Inside.Add(*It);
				++Found;
			}
			// Three belts and the lift
			R.Missing += FMath::Max(0, 4 - Found);
			return;
		}
		UFGFactoryConnectionComponent* Out = BeltPort(From, EFactoryConnectionDirection::FCD_OUTPUT);
		UFGFactoryConnectionComponent* In = BeltPort(To, EFactoryConnectionDirection::FCD_INPUT);
		if (!Out || !In)
		{
			R.Check(false, TEXT("the containers' ports"));
			return;
		}
		// Container, belt, lift 4 m up, belt, container
		const FVector Foot = Out->GetConnectorLocation() + Out->GetConnectorNormal() * 600.0;
		AFGBuildableConveyorLift* Lift = Cast<AFGBuildableConveyorLift>(AddActor(R, S, C, TEXT("Build_ConveyorLiftMk1"), TEXT("Recipe_ConveyorLiftMk1"),
			FTransform((-Out->GetConnectorNormal()).Rotation(), Foot), [](AFGBuildable* Actor)
		{
			const FStructProperty* Top = FindFProperty<FStructProperty>(Actor->GetClass(), TEXT("mTopTransform"));
			*Top->ContainerPtrToValuePtr<FTransform>(Actor) = FTransform(FVector(0, 0, 400));
		}));
		if (Lift)
		{
			AddJoinedBelt(R, S, C, Out, Lift->GetConnection0());
			AddJoinedBelt(R, S, C, Lift->GetConnection1(), In);
		}
		if (AFGBuildable* Edge = AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(3300, 0, 50))))
		{
			AddJoinedBelt(R, S, C, BeltPort(Edge, EFactoryConnectionDirection::FCD_OUTPUT), nullptr, C.Base + FVector(5500, 0, 150));
			C.Pattern.Last().bIgnored = true;
		}
	}

	// 20 plates into the copy of the first container; they must come out in the copy of the second
	void AddBeltRuns(FRun& R, const FCopyRef& C)
	{
		TSharedRef<TArray<TWeakObjectPtr<AFGBuildableStorage>>> Boxes = MakeShared<TArray<TWeakObjectPtr<AFGBuildableStorage>>>();
		AddHost(R, [C, Boxes](FRun& Self)
		{
			for (const FPiece& Piece : C->Pattern)
			{
				const double Y = Piece.Transform.GetLocation().Y - C->Base.Y;
				if (Piece.Class->IsChildOf<AFGBuildableStorage>() && FMath::IsNearlyEqual(Piece.Transform.GetLocation().X - C->Base.X, 1800.0, 1.0))
				{
					Boxes->Insert(Cast<AFGBuildableStorage>(FindActor(Self.GetWorld(), Piece.Class, Expected(*C, Piece).GetLocation(), 1.0)), Y < 0.0 ? 0 : Boxes->Num());
				}
			}
			const bool bFound = Boxes->Num() == 2 && (*Boxes)[0].IsValid() && (*Boxes)[1].IsValid();
			Self.Check(bFound, TEXT("the copied containers"));
			if (bFound)
			{
				(*Boxes)[0]->GetStorageInventory()->AddStack(FInventoryStack(20, Item(Asset::IronPlateItem)), true);
			}
			return EStep::Next;
		});
		AddHost(R, [Boxes, Since = MakeShared<double>(0.0)](FRun& Self)
		{
			*Since = *Since > 0.0 ? *Since : Self.Now();
			const int32 Came = Boxes->Num() == 2 ? StorageCount((*Boxes)[1], Item(Asset::IronPlateItem)) : 0;
			if (Came < 20 && Self.Now() - *Since < 45.0)
			{
				return EStep::Wait;
			}
			Self.Check(Came == 20, FString::Printf(TEXT("plates through the copied belts and lift: %d of 20 after %.0f s"), Came, Self.Now() - *Since));
			return EStep::Next;
		});
	}

	void AddCopyBelts(FRun& R, double Yaw)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		R.StepTimeoutSec = 60.0;
		AddCopyScene(R, S, C, BuildBelts);
		AddCopy(R, S, C, FVector(90, 0, 0), Yaw, false);
		// BuildBasic's 10, three containers, a lift and two belts; the belt out of the area is not
		AddCheckMessage(R, S, TEXT("Copied 16 buildings."));
		AddCheckMessage(R, S, TEXT("lead out of the copy: 1."));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			CheckCourses(Self, *C, 3, TEXT("copied"));
			if (!Self.bClient)
			{
				CheckJoints(Self, *C, 4, TEXT("copied"));
			}
			return EStep::Next;
		});
		AddBeltRuns(R, C);
	}

	// Two tanks joined by a pipe through a valve, and a pipe that ends outside the area
	void BuildPipes(FRun& R, FScene& S, FCopyState& C)
	{
		BuildBasic(R, S, C);
		AFGBuildable* From = AddActor(R, S, C, TEXT("Build_PipeStorageTank"), TEXT("Recipe_PipeStorageTank"), FTransform(C.Base + FVector(1800, -1800, 50)));
		AFGBuildable* To = AddActor(R, S, C, TEXT("Build_PipeStorageTank"), TEXT("Recipe_PipeStorageTank"), FTransform(C.Base + FVector(1800, 1800, 50)));
		AFGBuildable* Edge = AddActor(R, S, C, TEXT("Build_PipeStorageTank"), TEXT("Recipe_PipeStorageTank"), FTransform(C.Base + FVector(3300, 0, 50)));
		if (R.bClient)
		{
			return;
		}
		AddJoinedPipe(R, S, C, TEXT("Build_Pipeline"), TEXT("Recipe_Pipeline"), PipePort(From), PipePort(To));
		AddJoinedPipe(R, S, C, TEXT("Build_Pipeline"), TEXT("Recipe_Pipeline"), PipePort(Edge), nullptr, C.Base + FVector(5500, 0, 150));
		C.Pattern.Last().bIgnored = true;
	}

	void AddCopyPipes(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildPipes);
		AddCopy(R, S, C, FVector(90, 0, 0), 90.0, false);
		AddCheckMessage(R, S, TEXT("Copied 14 buildings."));
		AddCheckMessage(R, S, TEXT("lead out of the copy: 1."));
		R.Steps.Add(WaitSeconds(2.0));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			CheckCourses(Self, *C, 2, TEXT("copied"));
			CheckJoints(Self, *C, 2, TEXT("copied"));
			// The copied pipe and its tanks are one network of their own
			TMap<const AActor*, AFGBuildable*> Pairs;
			TArray<AFGBuildable*> Pattern;
			PairCopies(Self, *C, Pairs, Pattern);
			for (const AFGBuildable* Source : Pattern)
			{
				if (const AFGBuildablePipeline* Pipe = Cast<AFGBuildablePipeline>(Source); Pipe && Pairs.Contains(Source))
				{
					TSet<int32> Networks;
					const UFGPipeConnectionComponent* Own = Cast<UFGPipeConnectionComponent>(Cast<AFGBuildablePipeline>(Pairs[Source])->GetConnection0());
					const UFGPipeConnectionComponent* PatternEnd = Cast<UFGPipeConnectionComponent>(Pipe->GetConnection0());
					const UFGPipeConnectionComponent* Tank = Own ? Cast<UFGPipeConnectionComponent>(Own->GetConnection()) : nullptr;
					Self.Check(Own && Tank && PatternEnd && Own->GetPipeNetworkID() == Tank->GetPipeNetworkID() && Own->GetPipeNetworkID() != INDEX_NONE && Own->GetPipeNetworkID() != PatternEnd->GetPipeNetworkID(),
						FString::Printf(TEXT("pipe network of the copy %d, its tank %d, the pattern's %d"), Own ? Own->GetPipeNetworkID() : -2, Tank ? Tank->GetPipeNetworkID() : -2,
							PatternEnd ? PatternEnd->GetPipeNetworkID() : -2));
				}
			}
			return EStep::Next;
		});
	}

	// A pole wired to two machines, and to a pole outside the area
	void BuildPower(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AFGBuildable* Pole = AddActor(R, S, C, TEXT("Build_PowerPoleMk2"), TEXT("Recipe_PowerPoleMk2"), FTransform(C.Base + FVector(0, 0, 50)));
		AFGBuildable* One = AddActor(R, S, C, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"), FTransform(C.Base + FVector(-1500, 0, 50)));
		AFGBuildable* Two = AddActor(R, S, C, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"), FTransform(C.Base + FVector(1500, 0, 50)));
		for (AFGBuildable* Each : { One, Two })
		{
			if (AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(Each))
			{
				Machine->SetRecipe(Recipe(Asset::IronPlate));
			}
			AddWire(R, S, C, Pole, Each);
			C.Pattern.Last().bIgnored = true;
		}
		// The outside pole and its wire are no pieces of the pattern
		FCopyState Aside;
		FScene AsideScene;
		AFGBuildable* Outside = AddActor(R, AsideScene, Aside, TEXT("Build_PowerPoleMk2"), TEXT("Recipe_PowerPoleMk2"), FTransform(C.Base + FVector(0, 4600, 50)));
		AddWire(R, AsideScene, Aside, Outside, Pole);
		AddControlStorages(R, S);
	}

	AFGUnlockSubsystem* AllowDaisyChains(FRun& R)
	{
		AFGUnlockSubsystem* Unlocks = AFGUnlockSubsystem::Get(R.GetWorld());
		if (Unlocks && !R.bClient && !Unlocks->IsCircuitDaisyChainingUnlocked())
		{
			Unlocks->UnlockCircuitDaisyChaining();
		}
		R.Check(Unlocks && Unlocks->IsCircuitDaisyChainingUnlocked(), TEXT("daisy chains unlocked (Upgraded Power Connectors)"));
		return Unlocks;
	}

	// The wires at a building's plugs
	int32 CountWires(const AFGBuildable* Building)
	{
		int32 Wires = 0;
		TInlineComponentArray<UFGCircuitConnectionComponent*> Plugs(Building);
		for (const UFGCircuitConnectionComponent* Plug : Plugs)
		{
			Wires += Plug->GetNumConnections();
		}
		return Wires;
	}

	// The game's daisy chain: a pole, then four machines wired one to the next, so all but the last have two wires at one plug
	void BuildDaisyChain(FRun& R, FScene& S, FCopyState& C)
	{
		AllowDaisyChains(R);
		C.Base = Ground(R, S.Center);
		AFGBuildable* Last = AddActor(R, S, C, TEXT("Build_PowerPoleMk1"), TEXT("Recipe_PowerPoleMk1"), FTransform(C.Base + FVector(-3000, 0, 50)));
		for (int32 Each = 0; Each < 4; ++Each)
		{
			const bool bSmelter = Each % 2 == 1;
			AFGBuildable* Next = AddActor(R, S, C, bSmelter ? TEXT("Build_SmelterMk1") : TEXT("Build_ConstructorMk1"), bSmelter ? TEXT("Recipe_SmelterMk1") : TEXT("Recipe_ConstructorMk1"),
				FTransform(C.Base + FVector(-1800 + Each * 1200, 0, 50)));
			AddWire(R, S, C, Last, Next);
			C.Pattern.Last().bIgnored = true;
			Last = Next;
		}
		AddControlStorages(R, S);
	}

	// A copy of a daisy chain has the same wires, two at one plug
	void AddCopyDaisyChain(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildDaisyChain);
		AddCopy(R, S, C, FVector(0, 90, 0), 0.0, false);
		AddCheckMessage(R, S, TEXT("Copied 9 buildings."));
		R.Steps.Add(WaitSeconds(2.0));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckPattern(Self, *S, *C, TEXT("copied"));
			CheckJoints(Self, *C, 4, TEXT("copied"));
			TMap<const AActor*, AFGBuildable*> Pairs;
			TArray<AFGBuildable*> Pattern;
			PairCopies(Self, *C, Pairs, Pattern);
			int32 Different = 0;
			for (const AFGBuildable* Source : Pattern)
			{
				Different += Pairs.Contains(Source) && CountWires(Pairs[Source]) == CountWires(Source) ? 0 : 1;
			}
			Self.Check(Pattern.Num() > 0 && Different == 0, FString::Printf(TEXT("wires at the copies as at the pattern: %d of %d buildings differ"), Different, Pattern.Num()));
			return EStep::Next;
		});
	}

	void AddCopyPower(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildPower);
		AddCopy(R, S, C, FVector(90, 0, 0), 90.0, false);
		AddCheckMessage(R, S, TEXT("Copied 5 buildings."));
		AddCheckMessage(R, S, TEXT("lead out of the copy: 1."));
		R.Steps.Add(WaitSeconds(2.0));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckPattern(Self, *S, *C, TEXT("copied"));
			CheckJoints(Self, *C, 2, TEXT("copied"));
			TMap<const AActor*, AFGBuildable*> Pairs;
			TArray<AFGBuildable*> Pattern;
			PairCopies(Self, *C, Pairs, Pattern);
			TSet<int32> Own, Copied;
			for (const AFGBuildable* Source : Pattern)
			{
				const UFGCircuitConnectionComponent* A = Source->FindComponentByClass<UFGPowerConnectionComponent>();
				const UFGCircuitConnectionComponent* B = Pairs.Contains(Source) ? Pairs[Source]->FindComponentByClass<UFGPowerConnectionComponent>() : nullptr;
				Own.Add(A ? A->GetCircuitID() : -2);
				Copied.Add(B ? B->GetCircuitID() : -2);
			}
			Self.Check(Own.Num() == 1 && Copied.Num() == 1 && Own.Intersect(Copied).IsEmpty() && *Copied.CreateConstIterator() > 0, FString::Printf(TEXT("circuits: the pattern's %d (%d), the copy's %d (%d)"),
				*Own.CreateConstIterator(), Own.Num(), *Copied.CreateConstIterator(), Copied.Num()));
			return EStep::Next;
		});
	}

	// AA-087 (4): what joins buildings is paid by its length. One item of each kind short: nothing is built or taken and the result names
	// one of each; then exactly the cost: all of it is taken
	void AddConnectionsCost(FRun& R, TFunction<void(FRun&, FScene&, FCopyState&)> Build, const TCHAR* Want)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		R.StepTimeoutSec = 60.0;
		AddCopyScene(R, S, C, Build);
		R.Steps.Add([C](FRun& Self)
		{
			for (const FPiece& Piece : C->Pattern)
			{
				if (AreaActionsBuildings::IsConnector(Piece.Class))
				{
					Self.Step(FString::Printf(TEXT("%s: %d times its recipe"), *Piece.Class->GetName(), Piece.Times));
				}
			}
			SetCostSources(Self, *C, CostAllButOne, CostNone, CostAll, CostNone);
			return EStep::Next;
		});
		AddCopy(R, S, C, FVector(90, 0, 0), 0.0, true);
		R.Steps.Add([S, C](FRun& Self)
		{
			Self.Check(S->Message.StartsWith(TEXT("Missing: ")), FString::Printf(TEXT("result '%s' lists what is missing"), *S->Message));
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				const FString One = FString::Printf(TEXT("1 %s"), *UFGItemDescriptor::GetItemName(Entry.Key).ToString());
				Self.Check(S->Message.Contains(TEXT(" ") + One), FString::Printf(TEXT("missing has '%s'"), *One));
			}
			CheckSources(Self, *C, CostNone, CostNone, CostNone, TEXT("nothing taken"));
			CheckNothingBuilt(Self, *C, TEXT("nothing built"));
			SetCostSources(Self, *C, CostAll, CostNone, CostAll, CostNone);
			return EStep::Next;
		});
		AddCopy(R, S, C, FVector(90, 0, 0), 0.0, true);
		AddCheckMessage(R, S, Want);
		R.Steps.Add([C](FRun& Self) { CheckSources(Self, *C, CostAll, CostNone, CostNone, TEXT("paid")); return EStep::Next; });
	}

	// The joints between the copies are there after a save and a load, and the belts carry
	void AddConnectionsSaveLoad(FRun& R, TFunction<void(FRun&, FScene&, FCopyState&)> Build, int32 Joints, bool bBelts)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		R.StepTimeoutSec = 60.0;
		AddCopyScene(R, S, C, Build);
		AddCopy(R, S, C, FVector(90, 0, 0), 90.0, false);
		const FString Save = TEXT("AATest_") + R.Scenario;
		AddSaveAndLoad(R, Save);
		R.Steps.Add(WaitSeconds(2.0));
		R.Steps.Add([C, Joints](FRun& Self)
		{
			// The load may have replaced the classes
			for (FPiece& Piece : C->Pattern)
			{
				Piece.Resolve();
			}
			CheckJoints(Self, *C, Joints, TEXT("loaded"));
			return EStep::Next;
		});
		if (bBelts)
		{
			AddBeltRuns(R, C);
		}
		AddDeleteSave(R, Save);
	}

	// Two containers in line and the belt between them, nothing else
	void BuildBeltUnit(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AFGBuildable* One = AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(0, -1000, 50)));
		AFGBuildable* Two = AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(0, 1000, 50)));
		UFGFactoryConnectionComponent* Out = One ? BeltPort(One, EFactoryConnectionDirection::FCD_OUTPUT) : nullptr;
		const bool bForward = Out && Out->GetConnectorNormal().Y > 0.0;
		if (One && Two)
		{
			AddJoinedBelt(R, S, C, BeltPort(bForward ? One : Two, EFactoryConnectionDirection::FCD_OUTPUT), BeltPort(bForward ? Two : One, EFactoryConnectionDirection::FCD_INPUT));
		}
		AddControlStorages(R, S);
	}

	// AA-087 (5): W5 on a Fill of some 5,000 buildings, a third of them belts, every belt joined at both ends to its own cell's containers
	void AddFillLargeBelts(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBeltUnit);
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			Self.StepTimeoutSec = 300.0;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(56, 30, 1), FVector2D(0, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Filled with 5,037 buildings."));
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("longest frame of the mod's part during the job: %.1f ms (W5: 200); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			int32 Belts = 0, Joined = 0;
			for (TActorIterator<AFGBuildableConveyorBelt> It(Self.GetWorld()); It; ++It)
			{
				const UFGFactoryConnectionComponent* From = It->GetConnection0()->GetConnection();
				const UFGFactoryConnectionComponent* To = It->GetConnection1()->GetConnection();
				++Belts;
				Joined += From && To && From->GetOwner() != To->GetOwner() && FVector::Dist(From->GetConnectorLocation(), It->GetConnection0()->GetConnectorLocation()) <= 1.0
					&& FVector::Dist(To->GetConnectorLocation(), It->GetConnection1()->GetConnectorLocation()) <= 1.0 ? 1 : 0;
			}
			Self.Check(Belts == 1680 && Joined == Belts, FString::Printf(TEXT("belts %d (want 1680), joined at both ends %d"), Belts, Joined));
			return EStep::Next;
		});
	}

	// Conveyor poles, pipe and hypertube supports of set heights and tilt
	void BuildSupports(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		const auto Raise = [](AFGBuildable* Actor)
		{
			if (AFGBuildablePole* Pole = Cast<AFGBuildablePole>(Actor))
			{
				Pole->SetPoleHeight(500.0f);
			}
			if (const FFloatProperty* Tilt = FindFProperty<FFloatProperty>(Actor->GetClass(), TEXT("mVerticalAngle")))
			{
				Tilt->SetPropertyValue_InContainer(Actor, 30.0f);
			}
		};
		AddActor(R, S, C, TEXT("Build_ConveyorPole"), TEXT("Recipe_ConveyorPole"), FTransform(C.Base + FVector(-1500, 0, 50)), Raise);
		AddActor(R, S, C, TEXT("Build_ConveyorPoleStackable"), TEXT("Recipe_ConveyorPoleStackable"), FTransform(C.Base + FVector(-900, 0, 50)));
		AddActor(R, S, C, TEXT("Build_PipelineSupport"), TEXT("Recipe_PipeSupport"), FTransform(C.Base + FVector(-300, 0, 50)), Raise);
		AddActor(R, S, C, TEXT("Build_PipeSupportStackable"), TEXT("Recipe_PipeSupportStackable"), FTransform(C.Base + FVector(300, 0, 50)));
		AddActor(R, S, C, TEXT("Build_PipeHyperSupport"), TEXT("Recipe_PipeHyperSupport"), FTransform(C.Base + FVector(900, 0, 50)), Raise);
		AddActor(R, S, C, TEXT("Build_HyperPoleStackable"), TEXT("Recipe_HyperPoleStackable"), FTransform(C.Base + FVector(1500, 0, 50)));
		AddControlStorages(R, S);
	}

	void AddCopySupports(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildSupports);
		AddCopy(R, S, C, FVector(20, 0, 0), 90.0, false);
		AddCheckMessage(R, S, TEXT("Copied 6 buildings."));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			int32 Poles = 0, Same = 0;
			for (const FPiece& Piece : C->Pattern)
			{
				const AFGBuildablePole* From = Cast<AFGBuildablePole>(FindActor(Self.GetWorld(), Piece.Class, Piece.Transform.GetLocation(), 1.0));
				const AFGBuildablePole* To = Cast<AFGBuildablePole>(FindActor(Self.GetWorld(), Piece.Class, Expected(*C, Piece).GetLocation(), 1.0));
				if (From)
				{
					const FFloatProperty* Tilt = FindFProperty<FFloatProperty>(From->GetClass(), TEXT("mVerticalAngle"));
					const bool bSame = To && To->mHeight == From->mHeight && To->mSelectedPoleVersion == From->mSelectedPoleVersion
						&& (!Tilt || Tilt->GetPropertyValue_InContainer(To) == Tilt->GetPropertyValue_InContainer(From));
					++Poles;
					Same += bSame ? 1 : 0;
					Self.Step(FString::Printf(TEXT("%s: height %.0f, look %d, tilt %.0f; the copy's height %.0f, look %d"), *Piece.Class->GetName(), From->mHeight, From->mSelectedPoleVersion,
						Tilt ? Tilt->GetPropertyValue_InContainer(From) : 0.0f, To ? To->mHeight : -1.0f, To ? To->mSelectedPoleVersion : -1));
				}
			}
			Self.Check(Poles == 3 && Same == Poles, FString::Printf(TEXT("poles with the pattern's height, look and tilt: %d of %d (want 3)"), Same, Poles));
			return EStep::Next;
		});
	}

	// Two hypertube entrances joined by a tube
	void BuildHypertubes(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AFGBuildable* From = AddActor(R, S, C, TEXT("Build_PipeHyperStart"), TEXT("Recipe_PipeHyperStart"), FTransform(C.Base + FVector(-1500, 0, 50)));
		AFGBuildable* To = AddActor(R, S, C, TEXT("Build_PipeHyperStart"), TEXT("Recipe_PipeHyperStart"), FTransform(C.Base + FVector(1500, 1000, 50)));
		AddControlStorages(R, S);
		if (!R.bClient)
		{
			AddJoinedPipe(R, S, C, TEXT("Build_PipeHyper"), TEXT("Recipe_PipeHyper"), PipePort(From), PipePort(To));
		}
	}

	void AddCopyHypertubes(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildHypertubes);
		AddCopy(R, S, C, FVector(60, 0, 0), 90.0, false);
		AddCheckMessage(R, S, TEXT("Copied 3 buildings."));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			CheckCourses(Self, *C, 1, TEXT("copied"));
			CheckJoints(Self, *C, 2, TEXT("copied"));
			return EStep::Next;
		});
	}

	// A building as the build gun makes it, through its hologram: a train platform gets its track this way
	AFGBuildable* ConstructAsGame(FRun& R, FScene& S, FCopyState& C, const TCHAR* ClassName, const TCHAR* RecipeName, const FTransform& Transform)
	{
		const TSubclassOf<UFGRecipe> With = RecipeOfClass(R, GameClass(ClassName), RecipeName);
		APawn* Pawn = R.GetPlayer() ? R.GetPlayer()->GetPawn() : nullptr;
		AFGHologram* Hologram = With ? AFGHologram::SpawnHologramFromRecipe(With, Pawn, Transform.GetLocation(), Pawn) : nullptr;
		AFGBuildable* Built = nullptr;
		if (Hologram)
		{
			Hologram->SetActorTransform(Transform);
			TArray<AActor*> Children;
			Built = Cast<AFGBuildable>(Hologram->Construct(Children, FNetConstructionID()));
			Hologram->Destroy();
		}
		R.Check(Built != nullptr, FString::Printf(TEXT("%s by its hologram"), ClassName));
		if (Built)
		{
			S.Inside.Add(Built);
			C.Pattern.Add(MakePiece(Built->GetClass(), Built->GetActorTransform(), false, -1.0f, Built->GetBuiltWithRecipe()));
		}
		return Built;
	}

	// StartAt: where From is, when its own place is not set yet (a platform's track has both its ends in its middle at first)
	AFGBuildableRailroadTrack* AddTrack(FRun& R, FScene& S, FCopyState& C, UFGRailroadTrackConnectionComponent* From, const FVector& End, const FVector& Arrive,
		const FVector* StartAt = nullptr)
	{
		if (!From)
		{
			R.Check(false, TEXT("a free track end"));
			return nullptr;
		}
		const FVector Start = StartAt ? *StartAt : From->GetConnectorLocation();
		const FVector Normal = StartAt ? Arrive : From->GetConnectorNormal();
		return Cast<AFGBuildableRailroadTrack>(AddActor(R, S, C, TEXT("Build_RailroadTrack"), TEXT("Recipe_RailroadTrack"), FTransform(Start), [&](AFGBuildable* Actor)
		{
			SetCourse(Actor, Start, Normal, End, Arrive);
			Cast<AFGBuildableRailroadTrack>(Actor)->GetConnection(0)->AddConnection(From);
		}));
	}

	// A station with a freight platform, a track from it to a switch, two tracks behind it, a signal before it
	void BuildRail(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AddControlStorages(R, S);
		AFGBuildableTrainPlatform* Station = Cast<AFGBuildableTrainPlatform>(ConstructAsGame(R, S, C, TEXT("Build_TrainStation"), TEXT("Recipe_TrainStation"), FTransform(C.Base + FVector(-1500, 0, 50))));
		if (!Station)
		{
			return;
		}
		TInlineComponentArray<UFGTrainPlatformConnection*> Ends(Station);
		AFGBuildableRailroadTrack* StationTrack = Station->GetTrackPosition().Track.Get();
		R.Check(Ends.Num() == 2 && StationTrack, FString::Printf(TEXT("the station: %d platform connections, its track %s at %s"), Ends.Num(), *GetNameSafe(StationTrack),
			StationTrack ? *StationTrack->GetActorLocation().ToCompactString() : TEXT("-")));
		if (Ends.Num() != 2 || !StationTrack)
		{
			return;
		}
		for (const UFGTrainPlatformConnection* End : Ends)
		{
			R.Step(FString::Printf(TEXT("station end %s at %s, type %d, to %s, rail %s"), *End->GetName(), *End->GetComponentLocation().ToCompactString(), static_cast<int32>(End->GetConnectionType()),
				*End->GetComponentRotation().ToCompactString(), *GetNameSafe(End->GetRailroadConnectionReference())));
		}
		// The platform stands on beyond one end of the station, the tracks leave from the other
		const FVector Along = (Ends[1]->GetComponentLocation() - Ends[0]->GetComponentLocation());
		const int32 Out = Along.X > 0.0 ? 1 : 0;
		AFGBuildableTrainPlatform* Freight = Cast<AFGBuildableTrainPlatform>(ConstructAsGame(R, S, C, TEXT("Build_TrainDockingStation"), TEXT("Recipe_TrainDockingStation"),
			FTransform(Station->GetActorQuat(), Station->GetActorLocation() - (Out == 1 ? Along : -Along))));
		if (AFGBuildableRailroadTrack* FreightTrack = Freight ? Freight->GetTrackPosition().Track.Get() : nullptr)
		{
			TInlineComponentArray<UFGTrainPlatformConnection*> FreightEnds(Freight);
			for (UFGTrainPlatformConnection* Each : FreightEnds)
			{
				if (FVector::Dist(Each->GetComponentLocation(), Ends[1 - Out]->GetComponentLocation()) < 100.0)
				{
					// The game joins the platforms by itself here, not their rails. Each call sets its own side only
					if (!Ends[1 - Out]->GetConnectedTo())
					{
						Ends[1 - Out]->AttachToConnection(Each);
					}
					if (!Each->GetConnectedTo())
					{
						Each->AttachToConnection(Ends[1 - Out]);
					}
					UFGRailroadTrackConnectionComponent* A = Ends[1 - Out]->GetRailroadConnectionReference();
					UFGRailroadTrackConnectionComponent* B = Each->GetRailroadConnectionReference();
					R.Step(FString::Printf(TEXT("rails: the station's %s at %s, the platform's %s at %s"), *GetNameSafe(A), A ? *A->GetConnectorLocation().ToCompactString() : TEXT("-"),
						*GetNameSafe(B), B ? *B->GetConnectorLocation().ToCompactString() : TEXT("-")));
					if (A && B && !A->GetConnections().Contains(B))
					{
						A->AddConnection(B);
					}
				}
			}
		}
		// The end of the station's track away from the platform; its place is the platform connection's
		UFGRailroadTrackConnectionComponent* Leave = Ends[Out]->GetRailroadConnectionReference();
		const UFGRailroadTrackConnectionComponent* Inner = Ends[1 - Out]->GetRailroadConnectionReference();
		if (!Leave || !Inner)
		{
			R.Check(false, TEXT("the station's platform connections have their rails"));
			return;
		}
		R.Check(!Leave->IsConnected() && Inner->IsConnected() && Ends[1 - Out]->GetConnectedTo(),
			FString::Printf(TEXT("the station's track: free end %d, joined to the platform's %d, platforms joined %d"), !Leave->IsConnected(), Inner->IsConnected(),
				Ends[1 - Out]->GetConnectedTo() != nullptr));
		const FVector LeaveAt = Ends[Out]->GetComponentLocation();
		const FVector Way = (LeaveAt - Ends[1 - Out]->GetComponentLocation()).GetSafeNormal();
		const FVector Side = FVector::CrossProduct(FVector::UpVector, Way);
		const FVector Switch = LeaveAt + Way * 1300.0;
		AFGBuildableRailroadTrack* Trunk = AddTrack(R, S, C, Leave, Switch, Way, &LeaveAt);
		AFGBuildableRailroadTrack* Straight = Trunk ? AddTrack(R, S, C, Trunk->GetConnection(1), Switch + Way * 2400.0, Way) : nullptr;
		AFGBuildableRailroadTrack* Branch = Trunk ? AddTrack(R, S, C, Trunk->GetConnection(1), Switch + Way * 2400.0 + Side * 800.0, Way) : nullptr;
		if (!Straight || !Branch)
		{
			R.Check(false, TEXT("the tracks behind the switch"));
			return;
		}
		AFGBuildableRailroadSwitchControl* Control = Cast<AFGBuildableRailroadSwitchControl>(AddActor(R, S, C, TEXT("Build_RailroadSwitchControl"), TEXT("Recipe_RailroadSwitchControl"),
			FTransform(Switch - Side * 300.0), [Trunk](AFGBuildable* Actor) { Cast<AFGBuildableRailroadSwitchControl>(Actor)->AddControlledConnection(Trunk->GetConnection(1)); }));
		if (Control)
		{
			Control->SetSwitchPosition(1);
		}
		AddActor(R, S, C, TEXT("Build_RailroadBlockSignal"), TEXT("Recipe_RailroadBlockSignal"), FTransform(Way.Rotation(), LeaveAt + Side * 300.0), [Leave, Trunk](AFGBuildable* Actor)
		{
			const auto Set = [Actor](const TCHAR* Name, UObject* Value)
			{
				const FProperty* Property = Actor->GetClass()->FindPropertyByName(Name);
				if (const FArrayProperty* Array = CastField<FArrayProperty>(Property))
				{
					FScriptArrayHelper_InContainer Values(Array, Actor);
					CastFieldChecked<FObjectPropertyBase>(Array->Inner)->SetObjectPropertyValue(Values.GetRawPtr(Values.AddValue()), Value);
				}
				else if (const FObjectPropertyBase* Single = CastField<FObjectPropertyBase>(Property))
				{
					Single->SetObjectPropertyValue_InContainer(Actor, Value);
				}
			};
			Set(TEXT("mOwningConnection"), Leave);
			Set(TEXT("mGuardedConnections"), Leave);
			Set(TEXT("mObservedConnections"), Trunk->GetConnection(0));
		});
	}

	void AddCopyRail(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildRail);
		AddCopy(R, S, C, FVector(90, 0, 0), 90.0, false);
		// Station, platform, three tracks, switch, signal; the platforms' own tracks are parts of them
		AddCheckMessage(R, S, TEXT("Copied 7 buildings."));
		R.Steps.Add(WaitSeconds(3.0));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			CheckCourses(Self, *C, 3, TEXT("copied"));
			TMap<const AActor*, AFGBuildable*> Pairs;
			TArray<AFGBuildable*> Pattern;
			PairCopies(Self, *C, Pairs, Pattern);
			// Platform to platform, their tracks, the trunk, and both tracks behind the switch; the platforms' plugs come on top
			CheckJoints(Self, *C, 5, TEXT("copied"));
			TSet<int32> Graphs, Copied;
			for (const AFGBuildable* Source : Pattern)
			{
				const AFGBuildable* Copy = Pairs.FindRef(Source);
				if (const AFGBuildableRailroadTrack* Track = Cast<AFGBuildableRailroadTrack>(Source))
				{
					Graphs.Add(Track->GetTrackGraphID());
					Copied.Add(Copy ? Cast<AFGBuildableRailroadTrack>(Copy)->GetTrackGraphID() : -2);
				}
				if (const AFGBuildableRailroadSwitchControl* Control = Cast<AFGBuildableRailroadSwitchControl>(Source))
				{
					const AFGBuildableRailroadSwitchControl* Other = Cast<AFGBuildableRailroadSwitchControl>(Copy);
					Self.Check(Other && Other->GetControlledConnections().Num() == 1 && Other->GetSwitchPosition() == Control->GetSwitchPosition() && Other->GetNumSwitchPositions() == Control->GetNumSwitchPositions(),
						FString::Printf(TEXT("switch: position %d of %d, the copy's %d of %d, turns %d connections"), Control->GetSwitchPosition(), Control->GetNumSwitchPositions(),
							Other ? Other->GetSwitchPosition() : -1, Other ? Other->GetNumSwitchPositions() : -1, Other ? Other->GetControlledConnections().Num() : -1));
				}
				if (const AFGBuildableRailroadSignal* Signal = Cast<AFGBuildableRailroadSignal>(Source))
				{
					const AFGBuildableRailroadSignal* Other = Cast<AFGBuildableRailroadSignal>(Copy);
					Self.Check(Other && Other->HasValidConnections() && Other->GetBlockValidation() == Signal->GetBlockValidation() && Other->GetAspect() == Signal->GetAspect()
						&& Pairs.FindRef(Signal->GetGuardedConnections()[0]->GetOwner()) == Other->GetGuardedConnections()[0]->GetOwner(),
						FString::Printf(TEXT("signal: validation %d, aspect %d, the copy's %d, %d"), static_cast<int32>(Signal->GetBlockValidation()), static_cast<int32>(Signal->GetAspect()),
							Other ? static_cast<int32>(Other->GetBlockValidation()) : -1, Other ? static_cast<int32>(Other->GetAspect()) : -1));
				}
				if (const AFGBuildableRailroadStation* Station = Cast<AFGBuildableRailroadStation>(Source))
				{
					const AFGBuildableRailroadStation* Other = Cast<AFGBuildableRailroadStation>(Copy);
					const AFGTrainStationIdentifier* Name = Other ? Other->GetStationIdentifier() : nullptr;
					Self.Check(Name && Station->GetStationIdentifier() && Name != Station->GetStationIdentifier(), FString::Printf(TEXT("station '%s', the copy is a station of its own: '%s'"),
						Station->GetStationIdentifier() ? *Station->GetStationIdentifier()->GetStationName().ToString() : TEXT("-"), Name ? *Name->GetStationName().ToString() : TEXT("-")));
				}
			}
			Self.Check(Graphs.Num() == 1 && Copied.Num() == 1 && Graphs.Intersect(Copied).IsEmpty(), FString::Printf(TEXT("track graphs: the pattern's %d (%d), the copy's %d (%d)"),
				*Graphs.CreateConstIterator(), Graphs.Num(), *Copied.CreateConstIterator(), Copied.Num()));
			return EStep::Next;
		});
	}

	// A miner with a belt to a container
	void BuildLimited(FRun& R, FScene& S, FCopyState& C)
	{
		BuildBasic(R, S, C);
		AFGBuildable* Miner = AddActor(R, S, C, TEXT("Build_MinerMk1"), TEXT("Recipe_MinerMk1"), FTransform(C.Base + FVector(1800, -1800, 50)));
		AFGBuildable* Box = AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(1800, 1200, 50)));
		if (!R.bClient)
		{
			AddJoinedBelt(R, S, C, BeltPort(Miner, EFactoryConnectionDirection::FCD_OUTPUT), BeltPort(Box, EFactoryConnectionDirection::FCD_INPUT));
			C.Pattern.Last().bIgnored = true;
		}
	}

	void AddCopySkipsLimited(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildLimited);
		AddCopy(R, S, C, FVector(90, 0, 0), 0.0, false);
		AddCheckMessage(R, S, TEXT("Copied 11 buildings."));
		AddCheckMessage(R, S, TEXT("lead out of the copy: 1."));
		AddCheckMessage(R, S, TEXT("because the game limits them: 1."));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			return EStep::Next;
		});
	}

	// The standing lightweight buildings of one class
	int32 LightweightCountOf(UWorld* World, UClass* Class)
	{
		int32 Count = 0;
		AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World);
		if (const TArray<FRuntimeBuildableInstanceData>* Instances = Lightweights && Class ? Lightweights->GetAllLightweightBuildableInstances().Find(Class) : nullptr)
		{
			Count = Algo::CountIf(*Instances, [](const FRuntimeBuildableInstanceData& Data) { return Data.IsValid(); });
		}
		return Count;
	}

	// Not a gate scenario, a tool (AA-121): one Fill of 170,000 foundations of one class over a big save, 25 m above the test place, with
	// the request limit raised for it; the result is saved as AA_Gate_BigSave300 (some 300,000 buildings) for BigSaveFill300
	void AddGrowBigSave(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		TSharedRef<int32> Saved = MakeShared<int32>(-1);
		AddCopyScene(R, S, C, [](FRun& Self, FScene& Scene, FCopyState& State)
		{
			State.Base = Ground(Self, Scene.Center) + FVector(0, 0, 2500);
			AddLightweight(Self, State, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(State.Base));
			AddControlStorages(Self, Scene);
			Scene.Inside.Add(Scene.Controls[0]);
		});
		R.Steps.Add([](FRun& Self)
		{
			IConsoleVariable* Limit = IConsoleManager::Get().FindConsoleVariable(TEXT("AreaActions.MaxSpawnPerRequest"));
			if (Self.Check(Limit != nullptr, TEXT("request limit raised to 200000")))
			{
				Limit->Set(200000, ECVF_SetByCode);
			}
			Self.StepTimeoutSec = 3600.0;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(0, 0, 0), FIntVector(100, 100, 17), FVector2D(0, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Filled with 169,999 buildings."));
		R.Steps.Add([Saved](FRun& Self)
		{
			IConsoleManager::Get().FindConsoleVariable(TEXT("AreaActions.MaxSpawnPerRequest"))->Set(10000, ECVF_SetByCode);
			Self.Step(FString::Printf(TEXT("the save now: %d building actors, %d lightweight buildings, %d foundations 8x1"), ActorCount(Self.GetWorld()), LightweightCount(Self.GetWorld()),
				LightweightCountOf(Self.GetWorld(), GameClass(TEXT("Build_Foundation_8x1_01")))));
			UFGSaveSession* Session = UFGSaveSession::Get(Self.GetWorld());
			if (Self.Check(Session != nullptr, TEXT("save session")))
			{
				Session->SaveGame(TEXT("AA_Gate_BigSave300"), FOnSaveGameComplete::CreateLambda([Saved](bool bOk, const FText& Error, void*)
				{
					*Saved = bOk ? 1 : 0;
					UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST save done: %d %s"), bOk, *Error.ToString());
				}), nullptr);
			}
			return EStep::Next;
		});
		R.Steps.Add([Saved](FRun& Self)
		{
			if (*Saved < 0)
			{
				return EStep::Wait;
			}
			Self.Check(*Saved == 1, TEXT("saved AA_Gate_BigSave300"));
			Self.StepTimeoutSec = 30.0;
			return EStep::Next;
		});
	}

	// AA-121: on a save of at least 300,000 buildings, 100,000 of them foundations of one class, a small Fill of that class: the server's
	// check of the standing buildings (DropDuplicates) reads all of them, the mod's longest slice of the job stays within 50 ms
	void AddBigSaveFill300(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		// 150 m to the side of the test place: GrowBigSave's foundations stand from the test place along +X and +Y
		AddCopyScene(R, S, C, BuildSingle, -15000.0);
		R.Steps.Add([](FRun& Self)
		{
			const int32 Total = ActorCount(Self.GetWorld()) + LightweightCount(Self.GetWorld());
			const int32 OfClass = LightweightCountOf(Self.GetWorld(), GameClass(TEXT("Build_Foundation_8x1_01")));
			// Set by the Fill's job alone: a job that never ran leaves -1 and fails below
			AAreaActionsServerSubsystem::LastMaxSliceMs = -1.0;
			Self.Check(Total >= 300000 && OfClass >= 100000, FString::Printf(TEXT("the save: %d buildings (300,000), %d foundations 8x1 (100,000)"), Total, OfClass));
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			Self.StepTimeoutSec = 600.0;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(10, 10, 1), FVector2D(0, 0), false);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Filled with 99 buildings."));
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AAreaActionsServerSubsystem::LastMaxSliceMs >= 0.0 && AAreaActionsServerSubsystem::LastMaxSliceMs <= 50.0, FString::Printf(TEXT("Fill on the big save: the mod's longest server slice %.2f ms (50); longest frame %.1f ms"),
				AAreaActionsServerSubsystem::LastMaxSliceMs, Self.MaxFrameMs));
			Self.StepTimeoutSec = 30.0;
			return EStep::Next;
		});
	}

	// --- Action windows (AA-081) and the tool's menu (AA-075) ---

	// The update check's log lines while it lives, one per line. The log reaches its devices on its own thread: Read flushes it first
	struct FUpdateLines : public FOutputDevice
	{
		FUpdateLines() { GLog->AddOutputDevice(this); }
		virtual ~FUpdateLines() override { GLog->RemoveOutputDevice(this); }
		virtual void Serialize(const TCHAR* V, ELogVerbosity::Type Verbosity, const FName& Category) override
		{
			if (Category == LogAreaActionsCpp.GetCategoryName() && FCString::Strstr(V, TEXT("Update check")))
			{
				FScopeLock Guard(&Lock);
				Text += V;
				Text += TEXT("\n");
			}
		}
		virtual bool CanBeUsedOnAnyThread() const override { return true; }
		FString Read()
		{
			GLog->Flush();
			FScopeLock Guard(&Lock);
			return Text;
		}

	private:
		FCriticalSection Lock;
		FString Text;
	};

	// Counts the Error lines of the mod's C++ category while it lives
	struct FErrorCounter : public FOutputDevice
	{
		int32 Errors = 0;
		FString Last;
		FErrorCounter() { GLog->AddOutputDevice(this); }
		virtual ~FErrorCounter() override { GLog->RemoveOutputDevice(this); }
		virtual void Serialize(const TCHAR* V, ELogVerbosity::Type Verbosity, const FName& Category) override
		{
			if (Category == LogAreaActionsCpp.GetCategoryName() && Verbosity == ELogVerbosity::Error)
			{
				++Errors;
				Last = V;
			}
		}
	};

	// The same button twice, in one frame (GapFrames 0) or GapFrames apart: one request, one job, a result with success
	void AddDoubleClick(FRun& R, bool bRecipe, int32 GapFrames, double Side)
	{
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<int32> JobsBefore = MakeShared<int32>(0);
		TSharedRef<TWeakObjectPtr<UUserWidget>> Clicked = MakeShared<TWeakObjectPtr<UUserWidget>>();
		AddScene(R, S, 4000.0, [bRecipe](FRun& Self, FScene& Scene)
		{
			MakeAvailable(Self, Asset::IronRod);
			for (int32 Index = 0; Index < 2; ++Index)
			{
				Scene.Inside.Add(bRecipe ? static_cast<AFGBuildable*>(SpawnMachine(Self, Asset::Constructor, Scene.Slot(Index), Asset::IronPlate, 0, 0))
					: static_cast<AFGBuildable*>(SpawnStorage(Self, Scene.Slot(Index), 10, 0)));
			}
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		}, Side);
		AddOpenAction(R, bRecipe ? TEXT("SetRecipe") : TEXT("ClearInventories"));
		const TCHAR* WindowName = bRecipe ? TEXT("Widget_SetRecipe") : TEXT("Widget_MessageYesNo");
		auto Click = [bRecipe](FRun& Self, UUserWidget* Window, int32 Nth)
		{
			const bool bDone = bRecipe ? ClickRecipe(Window, Asset::IronRod) : PressButton(Window, TEXT("YesButton"));
			Self.Check(bDone, FString::Printf(TEXT("click %d on %s"), Nth, bRecipe ? TEXT("Iron Rod") : TEXT("Delete items")));
		};
		R.Steps.Add([=](FRun& Self)
		{
			UUserWidget* Window = TopWindow(Self);
			if (!IsWindow(Window, WindowName) || !IsShown(Window))
			{
				return EStep::Wait;
			}
			*JobsBefore = AAreaActionsServerSubsystem::FinishedJobs;
			*Clicked = Window;
			Click(Self, Window, 1);
			if (GapFrames == 0)
			{
				Click(Self, Window, 2);
			}
			return EStep::Next;
		});
		if (GapFrames > 0)
		{
			R.Steps.Add(WaitFrames(GapFrames));
			R.Steps.Add([=](FRun& Self)
			{
				Click(Self, Clicked->Get(), 2);
				return EStep::Next;
			});
		}
		AddResultWindow(R, S);
		R.Steps.Add([S, JobsBefore, bRecipe, GapFrames](FRun& Self)
		{
			const int32 Jobs = AAreaActionsServerSubsystem::FinishedJobs - *JobsBefore;
			Self.Check(Jobs == 1 && S->Results.Num() == 1, FString::Printf(TEXT("%s, %d frames apart: jobs %d, results %d (want 1, 1)"),
				bRecipe ? TEXT("recipe") : TEXT("Delete items"), GapFrames, Jobs, S->Results.Num()));
			const TCHAR* Success = bRecipe ? TEXT("Set recipe to") : TEXT("Cleared 2 buildings");
			Self.Check(S->Message.Contains(Success) && !S->Message.Contains(TEXT("Another area action")), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, Success));
			return EStep::Next;
		});
	}

	// A handler whose parameters differ from the dispatcher's is refused with an error; a matching one binds
	void AddBindSignature(FRun& R)
	{
		R.Steps.Add([](FRun& Self)
		{
			// SetRecipe's window: WidgetCanceled() sends nothing
			UUserWidget* Window = CreateWidget<UAreaActionsRecipeWindow>(Self.GetPlayer(), UAreaActionsRecipeWindow::StaticClass());
			if (!Self.Check(Window != nullptr, FString::Printf(TEXT("window %s"), *GetNameSafe(Window))))
			{
				return EStep::Next;
			}
			UAreaActionSetRecipe* Target = NewObject<UAreaActionSetRecipe>(GetTransientPackage());
			FMulticastDelegateProperty* Property = FindFProperty<FMulticastDelegateProperty>(Window->GetClass(), TEXT("WidgetCanceled"));
			const FMulticastScriptDelegate* Bound = Property ? Property->ContainerPtrToValuePtr<FMulticastScriptDelegate>(Window) : nullptr;
			int32 Errors = 0;
			bool bWrong = true;
			{
				FErrorCounter Counter;
				// WidgetCanceled() sends nothing; Selected takes a recipe
				bWrong = AAreaActionBase::BindWindowEvent(Window, TEXT("WidgetCanceled"), Target, GET_FUNCTION_NAME_CHECKED(UAreaActionSetRecipe, Selected));
				// The redirector hands lines to this device later, on a flush
				GLog->Flush();
				Errors = Counter.Errors;
			}
			Self.Check(!bWrong && Errors == 1, FString::Printf(TEXT("WidgetCanceled to Selected(recipe): bound %d, error lines %d (want 0, 1)"), bWrong, Errors));
			Self.Check(Bound && !Bound->Contains(Target, GET_FUNCTION_NAME_CHECKED(UAreaActionSetRecipe, Selected)), TEXT("WidgetCanceled has no Selected"));
			const bool bRight = AAreaActionBase::BindWindowEvent(Window, TEXT("WidgetCanceled"), Target, GET_FUNCTION_NAME_CHECKED(UAreaActionSetRecipe, Canceled));
			Self.Check(bRight && Bound && Bound->Contains(Target, GET_FUNCTION_NAME_CHECKED(UAreaActionSetRecipe, Canceled)), TEXT("WidgetCanceled to Canceled() binds"));
			return EStep::Next;
		});
	}

	// AA-075: the menu closed with X leaves the game's own input: no cursor, the viewport takes the mouse
	void AddToolMenuClose(FRun& R)
	{
		AddToolMenu(R);
		R.Steps.Add([](FRun& Self)
		{
			UUserWidget* Popup = Cast<UUserWidget>(ObjectValue(GetTool(Self), TEXT("PopupWidget")));
			Self.Check(CloseWithX(Self, Popup), TEXT("menu closed with X"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			APlayerController* Player = Self.GetPlayer();
			UGameViewportClient* Viewport = GEngine ? GEngine->GameViewport : nullptr;
			const UUserWidget* Popup = Cast<UUserWidget>(ObjectValue(GetTool(Self), TEXT("PopupWidget")));
			Self.Check(!Popup || !Popup->IsInViewport(), TEXT("menu gone"));
			Self.Check(TopWindow(Self) == nullptr, TEXT("no window of the tool left"));
			Self.Check(Player && !Player->bShowMouseCursor, FString::Printf(TEXT("mouse cursor hidden: %d"), Player ? !Player->bShowMouseCursor : -1));
			const bool bGameInput = Viewport && !Viewport->IgnoreInput() && Viewport->GetMouseCaptureMode() == EMouseCaptureMode::CapturePermanently;
			Self.Check(bGameInput, FString::Printf(TEXT("game input: ignore %d, capture mode %d (want 0, %d)"), Viewport ? Viewport->IgnoreInput() : -1,
				Viewport ? static_cast<int32>(Viewport->GetMouseCaptureMode()) : -1, static_cast<int32>(EMouseCaptureMode::CapturePermanently)));
			return EStep::Next;
		});
	}

	// --- MassDismantle (AA-030), the return crates (AA-078, AA-085) ---

	// "Desc_IronPlate_C 50, Desc_IronIngot_C 10", sorted, items with a state marked
	FString StacksText(const TArray<FInventoryStack>& Stacks)
	{
		TMap<FString, int32> Sum;
		for (const FInventoryStack& Stack : Stacks)
		{
			if (Stack.HasItems())
			{
				Sum.FindOrAdd(GetNameSafe(Stack.Item.GetItemClass()) + (Stack.Item.HasState() ? TEXT("(state)") : TEXT(""))) += Stack.NumItems;
			}
		}
		Sum.KeySort(TLess<FString>());
		TArray<FString> Parts;
		for (const TPair<FString, int32>& Entry : Sum)
		{
			Parts.Add(FString::Printf(TEXT("%s %d"), *Entry.Key, Entry.Value));
		}
		return Parts.IsEmpty() ? TEXT("nothing") : FString::Join(Parts, TEXT(", "));
	}

	int32 StacksCount(const TArray<FInventoryStack>& Stacks, TSubclassOf<UFGItemDescriptor> ItemClass)
	{
		int32 Count = 0;
		for (const FInventoryStack& Stack : Stacks)
		{
			Count += Stack.HasItems() && (!ItemClass || Stack.Item.GetItemClass() == ItemClass) ? Stack.NumItems : 0;
		}
		return Count;
	}

	// Every item in the actor's inventories, read straight from them
	TArray<FInventoryStack> ContentsOf(const AActor* Actor)
	{
		TArray<FInventoryStack> Out;
		TInlineComponentArray<UFGInventoryComponent*> Inventories(Actor);
		for (const UFGInventoryComponent* Inventory : Inventories)
		{
			TArray<FInventoryStack> Stacks;
			Inventory->GetInventoryStacks(Stacks);
			Out.Append(Stacks);
		}
		return Out;
	}

	// A chainsaw with energy stored: an item with a state (FInventoryItem::HasState)
	FInventoryStack StateItem(float Energy)
	{
		FInventoryItem Saw(TSubclassOf<UFGItemDescriptor>(GameClass(TEXT("Desc_Chainsaw"))));
		FFGChainsawItemState State;
		State.EnergyStored = Energy;
		FFGDynamicStruct Dynamic;
		Dynamic.InitializeAs(State);
		Saw.SetItemState(Dynamic);
		FInventoryStack Stack(Saw);
		Stack.NumItems = 1;
		return Stack;
	}

	float StateEnergy(const FInventoryStack& Stack)
	{
		const FFGDynamicStruct& State = Stack.Item.GetItemState();
		return State.IsValid() && State.GetStruct() == FFGChainsawItemState::StaticStruct() ? static_cast<const FFGChainsawItemState*>(State.GetStructValueRaw())->EnergyStored : -1.0f;
	}

	// A belt of 6 m between two points, as BuildBasic's
	AFGBuildable* SpawnBelt(const FRun& R, const FVector& At)
	{
		UClass* Class = GameClass(TEXT("Build_ConveyorBeltMk1"));
		AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(R.GetWorld());
		const FTransform Transform(At);
		AFGBuildable* Belt = Class && Buildables ? Buildables->BeginSpawnBuildable(Class, Transform) : nullptr;
		if (!Belt)
		{
			return nullptr;
		}
		Belt->SetBuiltWithRecipe(RecipeOfClass(R, Class, TEXT("Recipe_ConveyorBeltMk1")));
		if (TArray<FSplinePointData>* Spline = Cast<AFGBuildableConveyorBelt>(Belt)->GetMutableSplinePointData())
		{
			Spline->Reset();
			Spline->Emplace(FVector::ZeroVector, FVector(0, 600, 0));
			Spline->Emplace(FVector(0, 600, 0), FVector(0, 600, 0));
		}
		Belt->FinishSpawning(Transform);
		return Belt;
	}

	AFGBuildable* SpawnGameBuildable(FRun& R, const TCHAR* ClassName, const TCHAR* RecipeName, const FVector& At)
	{
		UClass* Class = GameClass(ClassName);
		// A client's game finds the host's building, as SpawnBuildable (MP_CopyHub's client made a HUB of its own)
		if (R.bClient)
		{
			return FoundOnClient(R, FindActor(R.GetWorld(), Class, At, 5.0), ClassName, At);
		}
		AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(R.GetWorld());
		const FTransform Transform(At);
		AFGBuildable* Actor = Class && Buildables ? Buildables->BeginSpawnBuildable(Class, Transform) : nullptr;
		if (Actor)
		{
			Actor->SetBuiltWithRecipe(RecipeOfClass(R, Class, RecipeName));
			Actor->FinishSpawning(Transform);
		}
		return Actor;
	}

	// R8: the game's dismantle called from code: refunds, CanDismantle, Dismantle and the lightweight removal, at scale, and a crate that
	// grows after it was spawned; nothing comes back after a save and a load
	void AddDismantleProbe(FRun& R)
	{
		struct FProbe
		{
			TArray<TWeakObjectPtr<AActor>> Actors;
			TArray<FString> ClassPaths;
			TArray<FVector> Places;
			TWeakObjectPtr<AFGCrate> Crate;
			FVector Foundation = FVector::ZeroVector;
			double DismantledAt = 0.0;
			uint64 DismantledFrame = 0;
			TArray<TWeakObjectPtr<AActor>> Mass;
			TArray<FVector> MassPlaces;
			TArray<FVector> MassFoundations;
			FVector GrownCrate = FVector::ZeroVector;
			int32 GrownItems = 0;
		};
		TSharedRef<FProbe> P = MakeShared<FProbe>();
		const FString SaveName = TEXT("AATest_DismantleProbe");
		R.Steps.Add([P](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			const FVector Base = Ground(Self, Self.GetPlayer()->GetPawn()->GetActorLocation() + FVector(3000.0, 0.0, 0.0));
			AFGBuildableManufacturer* Machine = SpawnMachine(Self, Asset::Constructor, Base + FVector(0, -1500, 0), Asset::IronPlate, 10, 5);
			AFGBuildableStorage* Storage = SpawnStorage(Self, Base + FVector(0, 0, 0), 50, 0);
			if (Storage)
			{
				Storage->GetStorageInventory()->AddStack(StateItem(123.5f), true);
			}
			AFGBuildable* Belt = SpawnBelt(Self, Base + FVector(0, 1500, 100));
			for (AActor* Actor : TArray<AActor*>{ Machine, Storage, Belt })
			{
				P->Actors.Add(Actor);
				P->ClassPaths.Add(Actor ? Actor->GetClass()->GetPathName() : FString());
				P->Places.Add(Actor ? Actor->GetActorLocation() : FVector::ZeroVector);
			}
			FSpawnInventoryCrateParameters Parameters;
			Parameters.bAllowCrateMerging = false;
			P->Crate = AFGItemPickup_Spawnable::SpawnInventoryCrate(World, { FInventoryStack(25, Item(Asset::IronRodItem)) }, Base + FVector(1500, 0, 0), Parameters);
			AreaActionsBuildings::FSnapshot Foundation;
			Foundation.Class = GameClass(TEXT("Build_Foundation_8x1_01"));
			Foundation.BuiltWith = RecipeOfClass(Self, Foundation.Class, TEXT("Recipe_Foundation_8x1_01"));
			P->Foundation = Base + FVector(-1500, 0, 0);
			const bool bFoundation = Foundation.Class && AreaActionsBuildings::Spawn(World, Foundation, FTransform(P->Foundation));
			Self.Check(Machine && Storage && Belt && P->Crate.IsValid() && bFoundation, FString::Printf(TEXT("probe built: Constructor %d, container %d, belt %d, crate %d, foundation %d"),
				Machine != nullptr, Storage != nullptr, Belt != nullptr, P->Crate.IsValid(), bFoundation));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([P](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			for (const TWeakObjectPtr<AActor>& Weak : P->Actors)
			{
				AActor* Actor = Weak.Get();
				if (!Actor)
				{
					continue;
				}
				const bool bCan = IFGDismantleInterface::Execute_CanDismantle(Actor);
				TArray<FInventoryStack> Full, OnlyContents;
				IFGDismantleInterface::Execute_GetDismantleRefund(Actor, Full, false);
				IFGDismantleInterface::Execute_GetDismantleRefund(Actor, OnlyContents, true);
				TArray<AActor*> Children;
				IFGDismantleInterface::Execute_GetChildDismantleActors(Actor, Children);
				const AFGBuildable* Buildable = Cast<AFGBuildable>(Actor);
				TArray<FInventoryStack> Ingredients;
				for (const FItemAmount& Each : UFGRecipe::GetIngredients(World, Buildable ? Buildable->GetBuiltWithRecipe() : nullptr))
				{
					Ingredients.Emplace(Each.Amount, Each.ItemClass);
				}
				const TArray<FInventoryStack> Contents = ContentsOf(Actor);
				Self.Step(FString::Printf(TEXT("R8 %s: CanDismantle %d, children %d; refund %s; refund without cost %s; contents %s; recipe %s %s"), *Actor->GetClass()->GetName(), bCan,
					Children.Num(), *StacksText(Full), *StacksText(OnlyContents), *StacksText(Contents), *GetNameSafe(Buildable ? Buildable->GetBuiltWithRecipe() : nullptr), *StacksText(Ingredients)));
				Self.Check(bCan, FString::Printf(TEXT("R8 %s can be dismantled"), *Actor->GetClass()->GetName()));
				// The refund without cost is the contents, the full one adds the recipe's ingredients (times the game's own multiplier)
				Self.Check(StacksText(OnlyContents) == StacksText(Contents), FString::Printf(TEXT("R8 %s refund without cost equals the contents"), *Actor->GetClass()->GetName()));
				for (const FInventoryStack& Ingredient : Ingredients)
				{
					const int32 Extra = StacksCount(Full, Ingredient.Item.GetItemClass()) - StacksCount(OnlyContents, Ingredient.Item.GetItemClass());
					Self.Check(Extra > 0 && Extra % Ingredient.NumItems == 0, FString::Printf(TEXT("R8 %s refund has %s x%d (%d per recipe)"), *Actor->GetClass()->GetName(),
						*GetNameSafe(Ingredient.Item.GetItemClass()), Extra, Ingredient.NumItems));
				}
				if (Actor->IsA<AFGBuildableStorage>())
				{
					const FInventoryStack* Saw = OnlyContents.FindByPredicate([](const FInventoryStack& Stack) { return Stack.Item.HasState(); });
					Self.Check(Saw && FMath::IsNearlyEqual(StateEnergy(*Saw), 123.5f), FString::Printf(TEXT("R8 refund keeps the chainsaw's state: energy %.1f"), Saw ? StateEnergy(*Saw) : -1.0f));
				}
			}
			int32 Index = INDEX_NONE;
			UClass* FoundationClass = GameClass(TEXT("Build_Foundation_8x1_01"));
			const FRuntimeBuildableInstanceData* Data = FindLightweight(World, FoundationClass, P->Foundation, &Index);
			TArray<FInventoryStack> Lightweight;
			if (Data)
			{
				FoundationClass->GetDefaultObject<AFGBuildable>()->GetLightweightBuildableDismantleRefundReturns(World, Data->BuiltWithRecipe, Data->TypeSpecificData, Lightweight);
			}
			Self.Check(Data && !Lightweight.IsEmpty(), FString::Printf(TEXT("R8 lightweight foundation refund from its class: %s"), *StacksText(Lightweight)));
			for (const TCHAR* Name : { TEXT("Build_TradingPost"), TEXT("Build_SpaceElevator") })
			{
				UClass* Class = GameClass(Name);
				const AFGBuildable* Default = Class ? Class->GetDefaultObject<AFGBuildable>() : nullptr;
				Self.Step(FString::Printf(TEXT("R8 %s class default CanDismantle %d"), Name, Default ? IFGDismantleInterface::Execute_CanDismantle(Default) : -1));
			}
			// The game's dismantle, then the lightweight's removal by its index
			const double Start = FPlatformTime::Seconds();
			for (const TWeakObjectPtr<AActor>& Weak : P->Actors)
			{
				if (AActor* Actor = Weak.Get())
				{
					IFGDismantleInterface::Execute_Dismantle(Actor);
				}
			}
			if (AFGCrate* Crate = P->Crate.Get())
			{
				Crate->Destroy();
			}
			if (Data)
			{
				AFGLightweightBuildableSubsystem::Get(World)->RemoveByInstanceIndex(FoundationClass, Index);
			}
			P->DismantledAt = FPlatformTime::Seconds();
			P->DismantledFrame = GFrameCounter;
			Self.Step(FString::Printf(TEXT("R8 dismantled 3 actors, destroyed the crate, removed the foundation in %.3f ms"), (P->DismantledAt - Start) * 1000.0));
			Self.Check(!FindLightweight(World, FoundationClass, P->Foundation), TEXT("R8 the foundation's instance is gone at once"));
			return EStep::Next;
		});
		R.Steps.Add([P](FRun& Self)
		{
			const int32 Left = Algo::CountIf(P->Actors, [](const TWeakObjectPtr<AActor>& Weak) { return IsValid(Weak.Get()); });
			if (Left > 0 && Self.Now() - P->DismantledAt < 20.0)
			{
				return EStep::Wait;
			}
			Self.Check(Left == 0 && !P->Crate.IsValid(), FString::Printf(TEXT("R8 dismantled actors gone after %.2f s, %llu frames (left %d, crate %d)"),
				Self.Now() - P->DismantledAt, GFrameCounter - P->DismantledFrame, Left, P->Crate.IsValid()));
			return EStep::Next;
		});
		// At scale: 500 containers with items and 2000 foundations, each set refunded and dismantled in one frame
		R.Steps.Add([P](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			const FVector Base = Ground(Self, Self.GetPlayer()->GetPawn()->GetActorLocation() + FVector(12000.0, -10000.0, 0.0));
			for (int32 Index = 0; Index < 500; ++Index)
			{
				const FVector At = Base + FVector((Index % 25) * 800.0, (Index / 25) * 800.0, 0.0);
				P->Mass.Add(SpawnStorage(Self, At, 10, 0));
				P->MassPlaces.Add(At);
			}
			AreaActionsBuildings::FSnapshot Foundation;
			Foundation.Class = GameClass(TEXT("Build_Foundation_8x1_01"));
			Foundation.BuiltWith = RecipeOfClass(Self, Foundation.Class, TEXT("Recipe_Foundation_8x1_01"));
			for (int32 Index = 0; Index < 2000; ++Index)
			{
				const FVector At = Base + FVector((Index % 50) * 800.0, 25000.0 + (Index / 50) * 800.0, 0.0);
				if (AreaActionsBuildings::Spawn(World, Foundation, FTransform(At)))
				{
					P->MassFoundations.Add(At);
				}
			}
			Self.Check(Algo::CountIf(P->Mass, [](const TWeakObjectPtr<AActor>& Weak) { return Weak.IsValid(); }) == 500 && P->MassFoundations.Num() == 2000,
				FString::Printf(TEXT("R8 scale: %d containers, %d foundations built"), P->Mass.Num(), P->MassFoundations.Num()));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([P](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			double Start = FPlatformTime::Seconds();
			int32 Items = 0;
			for (const TWeakObjectPtr<AActor>& Weak : P->Mass)
			{
				if (AActor* Actor = Weak.Get(); IsValid(Actor) && IFGDismantleInterface::Execute_CanDismantle(Actor))
				{
					TArray<FInventoryStack> Refund;
					IFGDismantleInterface::Execute_GetDismantleRefund(Actor, Refund, false);
					Items += StacksCount(Refund, nullptr);
					IFGDismantleInterface::Execute_Dismantle(Actor);
				}
			}
			const double ActorsMs = (FPlatformTime::Seconds() - Start) * 1000.0;
			Start = FPlatformTime::Seconds();
			AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(World);
			UClass* FoundationClass = GameClass(TEXT("Build_Foundation_8x1_01"));
			const AFGBuildable* Default = FoundationClass->GetDefaultObject<AFGBuildable>();
			int32 Removed = 0;
			for (const FVector& At : P->MassFoundations)
			{
				int32 Index = INDEX_NONE;
				if (const FRuntimeBuildableInstanceData* Data = FindLightweight(World, FoundationClass, At, &Index))
				{
					TArray<FInventoryStack> Refund;
					Default->GetLightweightBuildableDismantleRefundReturns(World, Data->BuiltWithRecipe, Data->TypeSpecificData, Refund);
					Items += StacksCount(Refund, nullptr);
					Lightweights->RemoveByInstanceIndex(FoundationClass, Index);
					++Removed;
				}
			}
			const double LightweightsMs = (FPlatformTime::Seconds() - Start) * 1000.0;
			Self.Step(FString::Printf(TEXT("R8 scale: 500 containers refunded and dismantled in %.1f ms (%.1f us each); %d foundations in %.1f ms (%.1f us each, the test's own search included); %d items"),
				ActorsMs, ActorsMs * 2.0, Removed, LightweightsMs, LightweightsMs * 1000.0 / FMath::Max(1, Removed), Items));
			Self.Check(Removed == 2000, FString::Printf(TEXT("R8 scale: %d of 2000 foundations removed"), Removed));
			P->DismantledAt = Self.Now();
			return EStep::Next;
		});
		R.Steps.Add([P](FRun& Self)
		{
			const int32 Left = Algo::CountIf(P->Mass, [](const TWeakObjectPtr<AActor>& Weak) { return IsValid(Weak.Get()); });
			if (Left > 0 && Self.Now() - P->DismantledAt < 30.0)
			{
				return EStep::Wait;
			}
			Self.Check(Left == 0, FString::Printf(TEXT("R8 scale: containers gone after %.2f s (left %d)"), Self.Now() - P->DismantledAt, Left));
			return EStep::Next;
		});
		// A crate grown after its spawn: room made, items added, a stated item kept
		R.Steps.Add([P](FRun& Self)
		{
			FSpawnInventoryCrateParameters Parameters;
			Parameters.bAllowCrateMerging = false;
			AFGCrate* Crate = AFGItemPickup_Spawnable::SpawnInventoryCrate(Self.GetWorld(), { FInventoryStack(1, Item(Asset::IronPlateItem)) }, Self.GetPlayer()->GetPawn()->GetActorLocation(), Parameters);
			UFGInventoryComponent* Inventory = Crate ? Crate->GetInventory() : nullptr;
			if (!Self.Check(Inventory != nullptr, TEXT("R8 crate spawned")))
			{
				return EStep::Next;
			}
			const int32 SizeAtSpawn = Inventory->GetSizeLinear();
			const int32 RefusedBefore = Inventory->AddStack(FInventoryStack(10, Item(Asset::IronRodItem)), true);
			Crate->SetAllowAddingItems(true);
			Inventory->Resize(200);
			int32 Added = 0;
			for (int32 Index = 0; Index < 150; ++Index)
			{
				Added += Inventory->AddStack(FInventoryStack(100, Item(Asset::IronPlateItem)), true);
			}
			Added += Inventory->AddStack(StateItem(77.0f), true);
			Crate->SetAllowAddingItems(false);
			P->GrownCrate = Crate->GetActorLocation();
			P->GrownItems = Inventory->GetNumItems(nullptr);
			Self.Step(FString::Printf(TEXT("R8 crate: %d slots at spawn, %d added before allowing, %d added after; now %d slots, %d items"), SizeAtSpawn, RefusedBefore, Added,
				Inventory->GetSizeLinear(), P->GrownItems));
			Self.Check(Added == 15001 && P->GrownItems == 15002, TEXT("R8 crate takes items after its spawn"));
			return EStep::Next;
		});
		AddSaveAndLoad(R, SaveName);
		R.Steps.Add([P](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			int32 Back = 0;
			for (int32 Index = 0; Index < P->ClassPaths.Num(); ++Index)
			{
				Back += FindActor(World, LoadClass<UObject>(nullptr, *P->ClassPaths[Index]), P->Places[Index]) ? 1 : 0;
			}
			UClass* FoundationClass = GameClass(TEXT("Build_Foundation_8x1_01"));
			Back += FindLightweight(World, FoundationClass, P->Foundation) ? 1 : 0;
			UClass* StorageClass = LoadClass<AFGBuildable>(nullptr, Asset::Storage);
			for (const FVector& At : P->MassPlaces)
			{
				Back += FindActor(World, StorageClass, At) ? 1 : 0;
			}
			for (const FVector& At : P->MassFoundations)
			{
				Back += FindLightweight(World, FoundationClass, At) ? 1 : 0;
			}
			Self.Check(Back == 0, FString::Printf(TEXT("R8 loaded: %d dismantled buildings came back"), Back));
			AFGCrate* Grown = nullptr;
			for (TActorIterator<AFGCrate> It(World); It; ++It)
			{
				if (FVector::Dist(It->GetActorLocation(), P->GrownCrate) < 10.0)
				{
					Grown = *It;
				}
			}
			TArray<FInventoryStack> Stacks;
			if (Grown)
			{
				Grown->GetInventory()->GetInventoryStacks(Stacks);
			}
			const FInventoryStack* Saw = Stacks.FindByPredicate([](const FInventoryStack& Stack) { return Stack.Item.HasState(); });
			Self.Check(Grown && StacksCount(Stacks, nullptr) == P->GrownItems && Saw && FMath::IsNearlyEqual(StateEnergy(*Saw), 77.0f),
				FString::Printf(TEXT("R8 loaded: grown crate %d with %d of %d items, chainsaw energy %.1f"), Grown != nullptr, StacksCount(Stacks, nullptr), P->GrownItems, Saw ? StateEnergy(*Saw) : -1.0f));
			return EStep::Next;
		});
		AddDeleteSave(R, SaveName);
	}

	using FCounts = AreaActionsBuildings::FItemCounts;

	void AddSolids(FCounts& Out, const TArray<FInventoryStack>& Stacks)
	{
		for (const FInventoryStack& Stack : Stacks)
		{
			if (Stack.HasItems() && UFGItemDescriptor::GetForm(Stack.Item.GetItemClass()) == EResourceForm::RF_SOLID)
			{
				Out.FindOrAdd(Stack.Item.GetItemClass()) += Stack.NumItems;
			}
		}
	}

	int32 Total(const FCounts& Counts)
	{
		int32 Sum = 0;
		for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Counts)
		{
			Sum += Entry.Value;
		}
		return Sum;
	}

	bool SameCounts(const FCounts& A, const FCounts& B)
	{
		FCounts Left = A;
		for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : B)
		{
			Left.FindOrAdd(Entry.Key) -= Entry.Value;
		}
		return !Algo::AnyOf(Left, [](const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry) { return Entry.Value != 0; });
	}

	// The items of all crates in the world
	int32 AllCrateItems(UWorld* World)
	{
		int32 Sum = 0;
		for (TActorIterator<AFGCrate> It(World); It; ++It)
		{
			Sum += IsValid(*It) && It->GetInventory() ? It->GetInventory()->GetNumItems(nullptr) : 0;
		}
		return Sum;
	}

	// Load a save made before: back to the main menu, the steps after this run in the loaded world
	void AddLoad(FRun& R, const FString& SaveName)
	{
		R.Steps.Add([SaveName](FRun& Self)
		{
			Self.bAwaitWorld = true;
			Self.bLoadIssued = false;
			Self.LoadSave = SaveName;
			Self.AwaitStarted = Self.Now();
			Self.Step(FString::Printf(TEXT("to the main menu to load %s"), *SaveName));
			UFGBlueprintFunctionLibrary::TravelToMainMenu(Self.GetPlayer());
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
	}

	void SetBudget(float Ms)
	{
		if (IConsoleVariable* Budget = IConsoleManager::Get().FindConsoleVariable(TEXT("AreaActions.ServerBudgetMs")))
		{
			Budget->Set(Ms, ECVF_SetByCode);
		}
	}

	// A Constructor whose input holds 2 m3 of water past its filters (as ClearInventories' scene); the water added
	int32 AddWater(AFGBuildableManufacturer* Constructor)
	{
		UFGInventoryComponent* Input = Constructor ? Constructor->GetInputInventory() : nullptr;
		if (!Input || Input->GetSizeLinear() == 0)
		{
			return 0;
		}
		const FItemFilter ItemFilter = Input->mItemFilter;
		const FFormFilter FormFilter = Input->mFormFilter;
		Input->mItemFilter.Unbind();
		Input->mFormFilter.Unbind();
		const TSubclassOf<UFGItemDescriptor> Allowed = Input->GetAllowedItemOnIndex(0);
		Input->SetAllowedItemOnIndex(0, nullptr);
		const int32 Water = Input->AddStackToIndex(0, FInventoryStack(2000, Item(Asset::WaterItem)), true);
		Input->SetAllowedItemOnIndex(0, Allowed);
		Input->mItemFilter = ItemFilter;
		Input->mFormFilter = FormFilter;
		return Water;
	}

	// What a dismantle scene holds and what the refund should be
	struct FDismantleState
	{
		FCopyState Pieces;
		TWeakObjectPtr<AFGCrate> AreaCrate;
		// (a) the game's refunds read before the action: GetDismantleRefund of each actor, the lightweights' from their class, the crate's
		// contents
		FCounts Expected;
		// (b) the contents read straight from the inventories and the crate, and the actors' refunds without cost: they must agree
		FCounts Contents;
		FCounts RefundWithoutCost;
		int32 Buildings = 0;
		bool bNoCost = false;
		int32 CrateItemsBefore = 0;
		TArray<FVector> CratePlaces;
		int32 CrateItems = 0;
	};
	using FDismantleRef = TSharedRef<FDismantleState>;

	// The card's scene: 4 foundations, 2 walls, a Constructor and a container with items, a belt, a pole with a wire, a crate with items
	void BuildDismantleBasic(FRun& R, FScene& S, FDismantleState& D)
	{
		FCopyState& C = D.Pieces;
		C.Base = Ground(R, S.Center);
		for (const FVector2D Offset : { FVector2D(-400, -400), FVector2D(400, -400), FVector2D(-400, 400), FVector2D(400, 400) })
		{
			AddLightweight(R, C, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(C.Base + FVector(Offset, 0)));
		}
		AddLightweight(R, C, TEXT("Build_Wall_8x4_01"), TEXT("Recipe_Wall_8x4_01"), FTransform(C.Base + FVector(0, -800, 100)));
		AddLightweight(R, C, TEXT("Build_Wall_8x4_01"), TEXT("Recipe_Wall_8x4_01"), FTransform(C.Base + FVector(0, 800, 100)));
		AFGBuildableManufacturer* Constructor = Cast<AFGBuildableManufacturer>(AddActor(R, S, C, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"),
			FTransform(C.Base + FVector(-2500, -1500, 50))));
		if (Constructor)
		{
			Constructor->SetRecipe(Recipe(Asset::IronPlate));
			Constructor->GetInputInventory()->AddStack(FInventoryStack(10, Item(Asset::IronIngotItem)), true);
			Constructor->GetOutputInventory()->AddStack(FInventoryStack(5, Item(Asset::IronPlateItem)), true);
		}
		if (AFGBuildableStorage* Storage = Cast<AFGBuildableStorage>(AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"),
			FTransform(C.Base + FVector(-2500, 0, 50)))))
		{
			Storage->GetStorageInventory()->AddStack(FInventoryStack(50, Item(Asset::IronPlateItem)), true);
			Storage->GetStorageInventory()->AddStack(FInventoryStack(30, Item(Asset::IronIngotItem)), true);
		}
		AddActor(R, S, C, TEXT("Build_ConveyorBeltMk1"), TEXT("Recipe_ConveyorBeltMk1"), FTransform(C.Base + FVector(-2500, 1500, 150)), [](AFGBuildable* Actor)
		{
			if (TArray<FSplinePointData>* Spline = Cast<AFGBuildableConveyorBelt>(Actor)->GetMutableSplinePointData())
			{
				Spline->Reset();
				Spline->Emplace(FVector::ZeroVector, FVector(0, 600, 0));
				Spline->Emplace(FVector(0, 600, 0), FVector(0, 600, 0));
			}
		});
		AFGBuildablePowerPole* Pole = Cast<AFGBuildablePowerPole>(AddActor(R, S, C, TEXT("Build_PowerPoleMK1"), TEXT("Recipe_PowerPoleMk1"),
			FTransform(C.Base + FVector(2500, -1500, 50))));
		AFGBuildableWire* Wire = Cast<AFGBuildableWire>(AddActor(R, S, C, TEXT("Build_PowerLine"), TEXT("Recipe_PowerLine"), FTransform(C.Base + FVector(0, -1500, 300))));
		UFGPowerConnectionComponent* MachinePlug = Constructor ? Constructor->FindComponentByClass<UFGPowerConnectionComponent>() : nullptr;
		const bool bWired = Pole && Wire && MachinePlug && Pole->GetPowerConnections().Num() > 0 && Wire->Connect(Pole->GetPowerConnection(0), MachinePlug);
		R.Check(bWired, FString::Printf(TEXT("wire from the pole to the Constructor: pole %d, wire %d, plug %d, length %.0f"), Pole != nullptr, Wire != nullptr,
			MachinePlug != nullptr, Wire ? Wire->GetLength() : -1.0f));
		D.AreaCrate = SpawnCrate(R, { FInventoryStack(25, Item(Asset::IronRodItem)) }, C.Base + FVector(2500, 1500, 100));
		R.Check(D.AreaCrate.IsValid() && S.Area.Contains(D.AreaCrate->GetActorLocation()), TEXT("crate with 25 rods in the area"));
		for (const FVector& Place : S.ControlPlaces())
		{
			S.Controls.Add(SpawnStorage(R, Place, 15, 0));
		}
		D.Buildings = C.Pattern.Num() + 1;
	}

	// (a) and (b) read right before the request
	void RecordRefund(FRun& R, const FScene& S, FDismantleState& D)
	{
		UWorld* World = R.GetWorld();
		D.Expected.Reset();
		D.Contents.Reset();
		D.RefundWithoutCost.Reset();
		// (b) for the cost: each actor's own cost times the game's multiplier (GetDismantleRefundReturns), the lightweights' as in (a)
		FCounts CostOnly;
		for (const TWeakObjectPtr<AFGBuildable>& Weak : S.Inside)
		{
			if (AFGBuildable* Actor = Weak.Get())
			{
				TArray<FInventoryStack> Refund, WithoutCost;
				IFGDismantleInterface::Execute_GetDismantleRefund(Actor, Refund, D.bNoCost);
				IFGDismantleInterface::Execute_GetDismantleRefund(Actor, WithoutCost, true);
				FCounts Own;
				AddSolids(Own, Refund);
				// The game's refund of a building includes the wires on its power connections; every wire of the scene is in it on its own,
				// so it is taken out of the buildings it hangs on and counted once
				TInlineComponentArray<UFGCircuitConnectionComponent*> Connections(Actor);
				for (const UFGCircuitConnectionComponent* Connection : Connections)
				{
					TArray<AFGBuildableWire*> Wires;
					Connection->GetWires(Wires);
					for (AFGBuildableWire* Wire : Wires)
					{
						TArray<FInventoryStack> WireRefund;
						IFGDismantleInterface::Execute_GetDismantleRefund(Wire, WireRefund, D.bNoCost);
						FCounts Hanging;
						AddSolids(Hanging, WireRefund);
						for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Hanging)
						{
							Own.FindOrAdd(Entry.Key) -= Entry.Value;
						}
					}
				}
				TArray<FInventoryStack> Cost;
				if (!D.bNoCost)
				{
					Actor->GetDismantleRefundReturns(Cost);
					AddSolids(CostOnly, Cost);
				}
				R.Step(FString::Printf(TEXT("refund of %s: game %s, wires taken out %s; cost %s"), *Actor->GetClass()->GetName(), *StacksText(Refund),
					*ItemsText(Own), *StacksText(Cost)));
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Own)
				{
					D.Expected.FindOrAdd(Entry.Key) += Entry.Value;
				}
				AddSolids(D.RefundWithoutCost, WithoutCost);
				AddSolids(D.Contents, ContentsOf(Actor));
			}
		}
		for (FPiece& Piece : D.Pieces.Pattern)
		{
			const FRuntimeBuildableInstanceData* Data = Piece.bLightweight ? FindLightweight(World, Piece.Class, Piece.Transform.GetLocation()) : nullptr;
			if (Data && !D.bNoCost)
			{
				TArray<FInventoryStack> Refund;
				Piece.Class->GetDefaultObject<AFGBuildable>()->GetLightweightBuildableDismantleRefundReturns(World, Data->BuiltWithRecipe, Data->TypeSpecificData, Refund);
				AddSolids(D.Expected, Refund);
				AddSolids(CostOnly, Refund);
			}
		}
		if (const AFGCrate* Crate = D.AreaCrate.Get())
		{
			TArray<FInventoryStack> Stacks;
			Crate->GetInventory()->GetInventoryStacks(Stacks);
			AddSolids(D.Expected, Stacks);
			AddSolids(D.Contents, Stacks);
			AddSolids(D.RefundWithoutCost, Stacks);
		}
		R.Check(SameCounts(D.RefundWithoutCost, D.Contents), FString::Printf(TEXT("(b) the game's refund without cost %d equals the contents read straight %d"),
			Total(D.RefundWithoutCost), Total(D.Contents)));
		FCounts CostAndContents = CostOnly;
		for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : D.Contents)
		{
			CostAndContents.FindOrAdd(Entry.Key) += Entry.Value;
		}
		R.Check(SameCounts(D.Expected, CostAndContents), FString::Printf(TEXT("(a) %s equals (b) cost and contents %s"), *ItemsText(D.Expected),
			*ItemsText(CostAndContents)));
		R.Step(FString::Printf(TEXT("expected refund %s (%d items)"), *ItemsText(D.Expected), Total(D.Expected)));
	}

	void AddDismantleScene(FRun& R, const FSceneRef& S, const FDismantleRef& D, double Side = 0.0)
	{
		AddScene(R, S, 4000.0, [D](FRun& Self, FScene& Scene) { BuildDismantleBasic(Self, Scene, *D); }, Side);
		AddBoth(R, [S, D](FRun& Self)
		{
			if (!Self.bClient)
			{
				// The refunds are the server's to read; the client's result message must name their sum
				RecordRefund(Self, *S, *D);
				Send(Self, MsgExpected, Total(D->Expected));
			}
			CountWorld(Self, D->Pieces);
			D->Pieces.JobsBefore = AAreaActionsServerSubsystem::FinishedJobs;
			return EStep::Next;
		});
	}

	// The menu, the question answered with one of its buttons (YesButton: "Refund to crate", or "OK" with No Build Cost; NoButton: "No
	// refund"; ChoiceButton2: "Cost only", AA-092), the result
	void AddDismantle(FRun& R, const FSceneRef& S, const TCHAR* ButtonName, const TCHAR* Want, bool bResult = true)
	{
		AddOpenAction(R, TEXT("MassDismantle"));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [ButtonName, Want](FRun& Self, UUserWidget* Window)
		{
			// The answers are named after what they do
			// The game's button (Widget_StandardButton) keeps its label in mText
			const UWidget* Button = Window->GetWidgetFromName(ButtonName);
			const FTextProperty* Text = Button ? FindFProperty<FTextProperty>(Button->GetClass(), TEXT("mText")) : nullptr;
			const FString Label = Text ? Text->GetPropertyValue_InContainer(Button).ToString() : FString();
			Self.Check(Label == Want, FString::Printf(TEXT("button %s reads '%s' (want '%s')"), ButtonName, *Label, Want));
			Self.Check(PressButton(Window, ButtonName), FString::Printf(TEXT("'%s' pressed"), Want));
		});
		if (bResult)
		{
			AddResultWindow(R, S);
		}
	}

	// Every building of the scene is gone, actors after their dismantle effect, the controls stay with their items
	void AddCheckGone(FRun& R, const FSceneRef& S, const FDismantleRef& D)
	{
		TSharedRef<double> Since = MakeShared<double>(0.0);
		AddBoth(R, [S, D, Since](FRun& Self)
		{
			*Since = *Since > 0.0 ? *Since : Self.Now();
			const int32 Left = Algo::CountIf(S->Inside, [](const TWeakObjectPtr<AFGBuildable>& Weak) { return IsValid(Weak.Get()); });
			if (Left > 0 && Self.Now() - *Since < 15.0)
			{
				return EStep::Wait;
			}
			Self.Check(Left == 0, FString::Printf(TEXT("actors gone: %d of %d left"), Left, S->Inside.Num()));
			int32 Lightweights = 0;
			for (const FPiece& Piece : D->Pieces.Pattern)
			{
				Lightweights += Piece.bLightweight && FindLightweight(Self.GetWorld(), Piece.Class, Piece.Transform.GetLocation()) ? 1 : 0;
			}
			Self.Check(Lightweights == 0, FString::Printf(TEXT("lightweight instances left: %d"), Lightweights));
			Self.Check(!D->AreaCrate.IsValid(), TEXT("the area's crate is gone"));
			for (int32 Index = 0; Index < S->Controls.Num(); ++Index)
			{
				// The client's game sees the container; what it holds is the host's to check
				Self.Check(S->Controls[Index].IsValid() && (Self.bClient || StorageItems(S->Controls[Index].Get()) == 15),
					FString::Printf(TEXT("control container %d (W4): %d items"), Index, Self.bClient ? -1 : StorageItems(S->Controls[Index].Get())));
			}
			return EStep::Next;
		});
	}

	// New crates next to the player, packed (AA-093), with exactly the expected refund
	void AddCheckRefundCrate(FRun& R, const FSceneRef& S, const FDismantleRef& D)
	{
		AddChecks(R, [S, D](FRun& Self)
		{
			const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
			const FCratesSeen Seen = SeeCrates(Crates, Self.ActingPlace());
			const FCounts& InCrate = Seen.Items;
			if (!Self.bClient)
			{
				Self.Check(Crates.Num() == PackedCrates(D->Expected) && Seen.bOneTypeEach && SameCounts(InCrate, D->Expected), FString::Printf(TEXT("new crates %d (%s); in them %s (%d), expected %s (%d)"),
					Crates.Num(), *Seen.Text(), *ItemsText(InCrate), Total(InCrate), *ItemsText(D->Expected), Total(D->Expected)));
			}
			Self.Check(!Crates.IsEmpty() && Seen.Far < 1500.0, FString::Printf(TEXT("crates next to the player: %.0f cm"), Seen.Far));
			D->CrateItems = Total(InCrate);
			D->CratePlaces.Reset();
			for (const AFGCrate* Crate : Crates)
			{
				D->CratePlaces.Add(Crate->GetActorLocation());
			}
			if (Self.Acts())
			{
				// The client's game has the sum of the refunds from the host
				const int32 Refunded = Self.bClient ? Self.Shared.FindRef(MsgExpected) : Total(D->Expected);
				const FString Want = FString::Printf(TEXT("Dismantled %d buildings. %d items were refunded. %s"), D->Buildings, Refunded, *CratesNextToYou(Crates.Num()));
				Self.Check(S->Message.Contains(Want), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, *Want));
			}
			if (!Self.bClient)
			{
				Self.Check(AAreaActionsServerSubsystem::FinishedJobs - D->Pieces.JobsBefore == 1, TEXT("one AAJOB line"));
			}
			return EStep::Next;
		});
	}

	void AddDismantleBasic(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		AddDismantleScene(R, S, D);
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		AddCheckGone(R, S, D);
		AddCheckRefundCrate(R, S, D);
	}

	// AA-030 pt 1, the user's leftovers: buildings the first pass does not take (here two built in the area after the collection) go
	// with the sweeps; the job runs one building per frame so they come while it runs
	void AddDismantleSweep(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		struct FLate { TWeakObjectPtr<AFGBuildableStorage> Storage; FVector Foundation = FVector::ZeroVector; TSubclassOf<AFGBuildable> Class; };
		TSharedRef<FLate> Late = MakeShared<FLate>();
		R.Steps.Add([](FRun& Self)
		{
			SetBudget(0.0f);
			return EStep::Next;
		});
		AddDismantleScene(R, S, D);
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"), false);
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([S, D, Late](FRun& Self)
		{
			const FVector Base = D->Pieces.Base;
			Late->Storage = SpawnStorage(Self, Base + FVector(1200.0, 2500.0, 50.0), 5, 0);
			AreaActionsBuildings::FSnapshot Foundation;
			Foundation.Class = GameClass(TEXT("Build_Foundation_8x1_01"));
			Foundation.BuiltWith = RecipeOfClass(Self, Foundation.Class, TEXT("Recipe_Foundation_8x1_01"));
			Late->Class = Foundation.Class;
			Late->Foundation = Base + FVector(-1200.0, 2800.0, 0.0);
			const bool bFoundation = Foundation.Class && AreaActionsBuildings::Spawn(Self.GetWorld(), Foundation, FTransform(Late->Foundation));
			const bool bRunning = AAreaActionsServerSubsystem::FinishedJobs == D->Pieces.JobsBefore;
			Self.Check(Late->Storage.IsValid() && bFoundation && S->Area.Contains(Late->Storage->GetActorLocation()) && S->Area.Contains(Late->Foundation) && bRunning,
				FString::Printf(TEXT("a container and a foundation built in the area while the job runs (job running %d)"), bRunning));
			return EStep::Next;
		});
		AddResultWindow(R, S);
		AddCheckGone(R, S, D);
		TSharedRef<double> Since = MakeShared<double>(0.0);
		R.Steps.Add([S, D, Late, Since](FRun& Self)
		{
			if (*Since == 0.0)
			{
				*Since = FPlatformTime::Seconds();
			}
			const bool bStorageGone = !Late->Storage.IsValid() || Late->Storage->GetIsDismantled();
			const bool bFoundationGone = FindLightweight(Self.GetWorld(), Late->Class, Late->Foundation) == nullptr;
			if ((!bStorageGone || !bFoundationGone) && FPlatformTime::Seconds() - *Since < 3.0)
			{
				return EStep::Wait;
			}
			SetBudget(2.0f);
			Self.Check(bStorageGone && bFoundationGone, FString::Printf(TEXT("the late container gone %d, the late foundation gone %d"), bStorageGone, bFoundationGone));
			const FString Want = FString::Printf(TEXT("Dismantled %d buildings."), D->Buildings + 2);
			Self.Check(S->Message.Contains(Want), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, *Want));
			return EStep::Next;
		});
	}

	void AddDismantleNoCrate(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		AddDismantleScene(R, S, D);
		AddDismantle(R, S, TEXT("NoButton"), TEXT("No refund"));
		AddCheckGone(R, S, D);
		R.Steps.Add([S, D](FRun& Self)
		{
			Self.Check(NewCrates(Self, *S).IsEmpty(), FString::Printf(TEXT("no new crate: %d"), NewCrates(Self, *S).Num()));
			const FString Want = FString::Printf(TEXT("Dismantled %d buildings. Nothing was refunded."), D->Buildings);
			Self.Check(S->Message.Contains(Want), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, *Want));
			return EStep::Next;
		});
	}

	void AddDismantleNoCost(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		D->bNoCost = true;
		R.Steps.Add([](FRun& Self)
		{
			AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>();
			if (State)
			{
				State->SetCheatNoCost(true);
			}
			Self.Check(State && PlayerInventory(Self)->GetNoBuildCost(), TEXT("No Build Cost on"));
			return EStep::Next;
		});
		AddDismantleScene(R, S, D);
		R.Steps.Add([D](FRun& Self)
		{
			Self.Check(SameCounts(D->Expected, D->Contents), FString::Printf(TEXT("expected refund is the contents only: %d of %d"), Total(D->Expected), Total(D->Contents)));
			return EStep::Next;
		});
		AddDismantle(R, S, TEXT("YesButton"), TEXT("OK"));
		AddCheckGone(R, S, D);
		AddCheckRefundCrate(R, S, D);
		R.Steps.Add([](FRun& Self)
		{
			if (AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>())
			{
				State->SetCheatNoCost(false);
			}
			return EStep::Next;
		});
	}

	// The HUB and the Space Elevator, and a blueprint designer with a building inside (which the game refuses to dismantle): CanDismantle
	// of each, read right before the request, decides what goes. The designer's building stands outside the polygon (its place is), inside
	// the designer's floor.
	void AddDismantleProtected(FRun& R)
	{
		struct FProtected
		{
			TArray<TWeakObjectPtr<AFGBuildable>> Buildings;
			TArray<bool> CanDismantle;
			int32 Refused = 0;
		};
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FProtected> P = MakeShared<FProtected>();
		AddScene(R, S, 6000.0, [P](FRun& Self, FScene& Scene)
		{
			const FVector Base = Ground(Self, Scene.Center);
			struct FWhat { const TCHAR* Class; const TCHAR* Recipe; FVector Offset; };
			for (const FWhat& What : { FWhat{ TEXT("Build_TradingPost"), TEXT("Recipe_TradingPost"), FVector(-3000, -3000, 0) },
				FWhat{ TEXT("Build_SpaceElevator"), TEXT("Recipe_SpaceElevator"), FVector(1500, 1500, 0) },
				FWhat{ TEXT("Build_BlueprintDesigner"), TEXT("Recipe_BlueprintDesigner"), FVector(-3000, Scene.HalfSize - 500.0, 0) } })
			{
				AFGBuildable* Building = SpawnGameBuildable(Self, What.Class, What.Recipe, Base + What.Offset);
				Self.Step(FString::Printf(TEXT("%s spawned: %d"), What.Class, Building != nullptr));
				if (Building)
				{
					P->Buildings.Add(Building);
					Scene.Inside.Add(Building);
				}
			}
			AFGBuildableBlueprintDesigner* Designer = P->Buildings.IsEmpty() ? nullptr : Cast<AFGBuildableBlueprintDesigner>(P->Buildings.Last().Get());
			UClass* MachineClass = LoadClass<AFGBuildable>(nullptr, Asset::Constructor);
			AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(Self.GetWorld());
			const FTransform Inner(Base + FVector(-3000, Scene.HalfSize + 500.0, 100));
			AFGBuildable* Machine = Designer && MachineClass ? Buildables->BeginSpawnBuildable(MachineClass, Inner) : nullptr;
			if (Machine)
			{
				Machine->SetInsideBlueprintDesigner(Designer);
				Machine->FinishSpawning(Inner);
				Designer->OnBuildableConstructedInsideDesigner(Machine);
			}
			Self.Check(Designer && Machine && Designer->HasBuildings() && !Scene.Area.Contains(Machine->GetActorLocation()),
				FString::Printf(TEXT("designer %d holds a Constructor outside the polygon: %d"), Designer != nullptr, Designer && Designer->HasBuildings()));
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		});
		R.Steps.Add([P](FRun& Self)
		{
			for (const TWeakObjectPtr<AFGBuildable>& Weak : P->Buildings)
			{
				const bool bCan = Weak.IsValid() && IFGDismantleInterface::Execute_CanDismantle(Weak.Get());
				P->CanDismantle.Add(bCan);
				P->Refused += bCan ? 0 : 1;
				Self.Step(FString::Printf(TEXT("%s CanDismantle %d"), *GetNameSafe(Weak.IsValid() ? Weak->GetClass() : nullptr), bCan));
			}
			Self.Check(P->Refused > 0, FString::Printf(TEXT("the scene has %d buildings the game refuses to dismantle"), P->Refused));
			return EStep::Next;
		});
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		R.Steps.Add(WaitFrames(60));
		R.Steps.Add([S, P](FRun& Self)
		{
			for (int32 Index = 0; Index < P->Buildings.Num(); ++Index)
			{
				const bool bStands = IsValid(P->Buildings[Index].Get()) && !P->Buildings[Index]->GetIsDismantled();
				Self.Check(bStands != P->CanDismantle[Index], FString::Printf(TEXT("building %d: CanDismantle %d, stands %d"), Index, P->CanDismantle[Index], bStands));
			}
			const FString Want = FString::Printf(TEXT("%d %s the game does not let you dismantle %s left."), P->Refused, P->Refused == 1 ? TEXT("building") : TEXT("buildings"),
				P->Refused == 1 ? TEXT("was") : TEXT("were"));
			Self.Check(S->Message.Contains(Want), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, *Want));
			for (int32 Index = 0; Index < S->Controls.Num(); ++Index)
			{
				Self.Check(StorageItems(S->Controls[Index].Get()) == 15, FString::Printf(TEXT("control container %d (W4): %d items"), Index, StorageItems(S->Controls[Index].Get())));
			}
			return EStep::Next;
		});
	}

	void AddDismantleSaveLoad(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		const FString SaveName = TEXT("AATest_DismantleSaveLoad");
		AddDismantleScene(R, S, D);
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		AddCheckGone(R, S, D);
		AddCheckRefundCrate(R, S, D);
		AddSaveAndLoad(R, SaveName);
		R.Steps.Add([D](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			int32 Back = 0;
			for (FPiece& Piece : D->Pieces.Pattern)
			{
				Piece.Resolve();
				const FVector At = Piece.Transform.GetLocation();
				Back += (Piece.bLightweight ? FindLightweight(World, Piece.Class, At) != nullptr : FindActor(World, Piece.Class, At) != nullptr) ? 1 : 0;
			}
			Self.Check(Back == 0, FString::Printf(TEXT("loaded: %d of %d dismantled buildings came back"), Back, D->Pieces.Pattern.Num()));
			int32 Items = 0;
			int32 Found = 0;
			for (TActorIterator<AFGCrate> It(World); It; ++It)
			{
				if (D->CratePlaces.ContainsByPredicate([&It](const FVector& Place) { return FVector::Dist(It->GetActorLocation(), Place) < 10.0; }))
				{
					Items += It->GetInventory()->GetNumItems(nullptr);
					++Found;
				}
			}
			Self.Check(Found == D->CratePlaces.Num() && Items == D->CrateItems, FString::Printf(TEXT("loaded: %d of %d refund crates hold %d of %d items"), Found,
				D->CratePlaces.Num(), Items, D->CrateItems));
			return EStep::Next;
		});
		AddDeleteSave(R, SaveName);
	}

	// W5 on 4938 foundations and 103 containers with items, at one height above the ground
	void AddDismantleLarge(FRun& R, TFunction<void(FRun&, const FSceneRef&, const TSharedRef<TArray<FVector>>&)> Then = nullptr)
	{
		// 71 x 71 = 5041 places
		static constexpr int32 Side = 71;
		static constexpr double Spacing = 800.0;
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<TArray<FVector>> Foundations = MakeShared<TArray<FVector>>();
		AddEquipTool(R);
		R.Steps.Add([S](FRun& Self)
		{
			PlaceScene(Self, *S, Side * Spacing / 2.0, 2000.0);
			S->Center.Z += 2000.0;
			S->Area.MinZ = S->Center.Z - 500.0;
			S->Area.MaxZ = S->Center.Z + 500.0;
			for (const FVector& Place : S->ControlPlaces())
			{
				S->Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
			ListenResults(Self, S);
			return EStep::Next;
		});
		for (int32 Batch = 0; Batch < 6; ++Batch)
		{
			R.Steps.Add([S, Foundations, Batch](FRun& Self)
			{
				AreaActionsBuildings::FSnapshot Foundation;
				Foundation.Class = GameClass(TEXT("Build_Foundation_8x1_01"));
				Foundation.BuiltWith = RecipeOfClass(Self, Foundation.Class, TEXT("Recipe_Foundation_8x1_01"));
				for (int32 Index = Batch * 1000; Index < FMath::Min((Batch + 1) * 1000, Side * Side); ++Index)
				{
					const FVector At = S->Center + FVector((Index % Side - Side / 2.0 + 0.5) * Spacing, (Index / Side - Side / 2.0 + 0.5) * Spacing, 0.0);
					// Every 49th place holds a container instead
					if (Index % 49 == 0)
					{
						S->Inside.Add(SpawnStorage(Self, At, 10, 0));
					}
					else if (AreaActionsBuildings::Spawn(Self.GetWorld(), Foundation, FTransform(At)))
					{
						Foundations->Add(At);
					}
				}
				return EStep::Next;
			});
		}
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add(WaitCalm(60));
		// Building 5000 lightweights leaves the physics scene a few seconds of work in the background; the first change to it before that
		// is done waits for it in TG_DuringPhysics (measured: 0.4 to 6.8 s in one frame right after the build, 36 ms after 25 s). Real
		// players do not dismantle a fresh 5000-building scene, so the job is measured after it
		R.Steps.Add([Until = MakeShared<double>(0.0)](FRun& Self)
		{
			if (*Until == 0.0)
			{
				*Until = FPlatformTime::Seconds() + 25.0;
			}
			return FPlatformTime::Seconds() < *Until ? EStep::Wait : EStep::Next;
		});
		R.Steps.Add([S, Foundations](FRun& Self)
		{
			Self.Check(S->Inside.Num() + Foundations->Num() == Side * Side && AllValid(S->Inside), FString::Printf(TEXT("%d containers and %d foundations built"),
				S->Inside.Num(), Foundations->Num()));
			Self.Check(SetToolArea(Self, *S), TEXT("tool area set"));
			SnapshotCrates(Self, *S);
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			Self.StepTimeoutSec = 180.0;
			return EStep::Next;
		});
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([S, Foundations](FRun& Self)
		{
			Self.StepTimeoutSec = 60.0;
			Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("longest frame of the mod's part during the job: %.1f ms (W5: 200); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			Self.Check(S->Message.Contains(FString::Printf(TEXT("Dismantled %s buildings."), *FText::AsNumber(Side * Side).ToString())), FString::Printf(TEXT("result '%s'"), *S->Message));
			int32 Left = 0;
			UClass* FoundationClass = GameClass(TEXT("Build_Foundation_8x1_01"));
			for (const FVector& At : *Foundations)
			{
				Left += FindLightweight(Self.GetWorld(), FoundationClass, At) ? 1 : 0;
			}
			Self.Check(Left == 0, FString::Printf(TEXT("foundations left: %d"), Left));
			for (int32 Index = 0; Index < S->Controls.Num(); ++Index)
			{
				Self.Check(StorageItems(S->Controls[Index].Get()) == 15, FString::Printf(TEXT("control container %d (W4): %d items"), Index, StorageItems(S->Controls[Index].Get())));
			}
			return EStep::Next;
		});
		if (Then)
		{
			Then(R, S, Foundations);
		}
	}

	void MouseButton(const FRun& R, EInputEvent Event);

	// The items of the acting player and of all crates, per kind (the host's game)
	FCounts PlayerAndCrates(const FRun& R)
	{
		FCounts Out;
		TArray<FInventoryStack> Stacks;
		const APlayerController* Acting = R.bMp && R.bPeerActs ? R.Peer.Get() : R.GetPlayer();
		if (const AFGCharacterPlayer* Character = Acting ? Cast<AFGCharacterPlayer>(Acting->GetPawn()) : nullptr)
		{
			Character->GetInventory()->GetInventoryStacks(Stacks);
			AddSolids(Out, Stacks);
		}
		for (TActorIterator<AFGCrate> It(R.GetWorld()); It; ++It)
		{
			if (IsValid(*It) && It->GetInventory())
			{
				Stacks.Reset();
				It->GetInventory()->GetInventoryStacks(Stacks);
				AddSolids(Out, Stacks);
			}
		}
		return Out;
	}

	// AA-070: the area's buildings go into the selection of the Build Gun's dismantle mode, the player holds the mouse button, the game takes
	// them down with its own refund (inventory, the rest in a crate). Foundations: how many more than the basic scene's
	void AddSelectDismantle(FRun& R, int32 Foundations)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		TSharedRef<FCounts> Before = MakeShared<FCounts>();
		R.StepTimeoutSec = 120.0;
		AddScene(R, S, 4000.0, [D, Foundations](FRun& Self, FScene& Scene)
		{
			BuildDismantleBasic(Self, Scene, *D);
			for (int32 Index = 0; Index < Foundations; ++Index)
			{
				// Layers of 10 x 10, above the scene and below the area's top
				AddLightweight(Self, D->Pieces, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"),
					FTransform(D->Pieces.Base + FVector((Index % 10) * 800.0 - 3600.0, (Index / 10 % 10) * 800.0 - 3600.0, 1500.0 + Index / 100 * 40.0)));
			}
		});
		R.Steps.Add(WaitCalm(60));
		TSharedRef<int32> Crates = MakeShared<int32>(0);
		const auto CrateCount = [](FRun& Self)
		{
			int32 Count = 0;
			for (TActorIterator<AFGCrate> It(Self.GetWorld()); It; ++It)
			{
				Count += IsValid(*It) ? 1 : 0;
			}
			return Count;
		};
		AddHost(R, [S, D, Before, Crates, CrateCount, Foundations](FRun& Self)
		{
			RecordRefund(Self, *S, *D);
			// Crates are no buildings: this one stays
			if (const AFGCrate* Crate = D->AreaCrate.Get())
			{
				TArray<FInventoryStack> Stacks;
				const_cast<AFGCrate*>(Crate)->GetInventory()->GetInventoryStacks(Stacks);
				FCounts Held;
				AddSolids(Held, Stacks);
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Held)
				{
					D->Expected.FindOrAdd(Entry.Key) -= Entry.Value;
				}
			}
			if (Foundations >= 3000)
			{
				// No room for the refund: all of it goes into a crate, a new one as the player's setting forbids to add to another
				const APlayerController* Acting = Self.bMp && Self.bPeerActs ? Self.Peer.Get() : Self.GetPlayer();
				AFGCharacterPlayer* Character = Acting ? Cast<AFGCharacterPlayer>(Acting->GetPawn()) : nullptr;
				if (Character)
				{
					Character->Server_UpdateClientSettings_Implementation(Character->GetFlySpeedMultiplier(), Character->GetDismantleCratePlacementMode(), false);
				}
				UClass* Filler = LoadClass<UFGItemDescriptor>(nullptr, TEXT("/Game/FactoryGame/Resource/Parts/Silica/Desc_Silica.Desc_Silica_C"));
				int32 Added = 0;
				while (Character && Filler)
				{
					const int32 Now = Character->GetInventory()->AddStack(FInventoryStack(UFGItemDescriptor::GetStackSize(Filler), Filler), true);
					Added += Now;
					if (Now <= 0)
					{
						break;
					}
				}
				Self.Check(Added > 0 && !Character->GetAllowDismantleCrateMerging(), FString::Printf(TEXT("the player's inventory filled with %d %s, crates may not merge"), Added, *GetNameSafe(Filler)));
			}
			*Before = PlayerAndCrates(Self);
			*Crates = CrateCount(Self);
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("SelectDismantle"));
		R.Steps.Add([S, D, Since = MakeShared<double>(0.0)](FRun& Self)
		{
			*Since = *Since > 0.0 ? *Since : Self.Now();
			const int32 Want = S->Inside.Num() + Algo::CountIf(D->Pieces.Pattern, [](const FPiece& Piece) { return Piece.bLightweight; });
			UFGBuildGunStateDismantle* State = UAreaActionSelectDismantle::GetState(GetCharacter(Self));
			if (UAreaActionSelectDismantle::GetSelected(State) < Want && Self.Now() - *Since < 100.0)
			{
				return EStep::Wait;
			}
			Self.bMeasureFrames = false;
			Self.Check(State && UAreaActionSelectDismantle::GetSelected(State) == Want, FString::Printf(TEXT("selected in the Build Gun's dismantle mode: %d (want %d), the game's limit %d, after %.1f s"),
				UAreaActionSelectDismantle::GetSelected(State), Want, UAreaActionSelectDismantle::GetLimit(State), Self.Now() - *Since));
			return EStep::Next;
		});
		// The selection stays while the player looks around
		R.Steps.Add(WaitSeconds(5.0));
		R.Steps.Add([](FRun& Self)
		{
			const UFGBuildGunStateDismantle* State = UAreaActionSelectDismantle::GetState(GetCharacter(Self));
			Self.Check(Self.MaxModMs <= 50.0, FString::Printf(TEXT("longest frame of the mod's part: %.1f ms (at most 50); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			Self.Step(FString::Printf(TEXT("5 s later selected %d, refund shown: %s; the left mouse button goes down"), UAreaActionSelectDismantle::GetSelected(State),
				State ? *StacksText(State->GetPeekDismantleRefund()) : TEXT("-")));
			MouseButton(Self, IE_Pressed);
			Self.MaxFrameMs = Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		// Of thousands, the Build Gun leaves the dismantle mode while the server is still at it
		const bool bLeaves = Foundations >= 3000;
		const auto CountLeft = [S, D](FRun& Self)
		{
			int32 Left = Algo::CountIf(S->Inside, [](const TWeakObjectPtr<AFGBuildable>& Weak) { return IsValid(Weak.Get()) && !Weak->GetIsDismantled(); });
			for (const FPiece& Piece : D->Pieces.Pattern)
			{
				Left += Piece.bLightweight && FindLightweight(Self.GetWorld(), Piece.Class, Piece.Transform.GetLocation()) ? 1 : 0;
			}
			return Left;
		};
		if (bLeaves)
		{
			R.Steps.Add([CountLeft, First = MakeShared<int32>(0)](FRun& Self)
			{
				const int32 Left = CountLeft(Self);
				*First = FMath::Max(*First, Left);
				if (Left > *First * 9 / 10)
				{
					return EStep::Wait;
				}
				Self.Check(Left > 0, FString::Printf(TEXT("the Build Gun leaves the dismantle mode with %d of %d buildings left"), Left, *First));
				return EStep::Next;
			});
		}
		else
		{
			R.Steps.Add(WaitSeconds(6.0));
		}
		R.Steps.Add([bLeaves](FRun& Self)
		{
			MouseButton(Self, IE_Released);
			if (AFGCharacterPlayer* Character = bLeaves ? GetCharacter(Self) : nullptr)
			{
				Character->HotKeyDismantle();
			}
			return EStep::Next;
		});
		// No frame may hold the game up, neither the server's nor this one's when it is a client
		R.Steps.Add([CountLeft, Since = MakeShared<double>(0.0)](FRun& Self)
		{
			*Since = *Since > 0.0 ? *Since : Self.Now();
			const int32 Left = CountLeft(Self);
			if (Left > 0 && Self.Now() - *Since < 100.0)
			{
				return EStep::Wait;
			}
			Self.Step(FString::Printf(TEXT("dismantled, %d left, %.1f s after the button went up"), Left, Self.Now() - *Since));
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(4.0));
		R.Steps.Add([](FRun& Self)
		{
			Self.bMeasureFrames = false;
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			// The game itself sends the selection off in one frame: about 0.4 s for 3,000, twice that with two games on one computer
			const double Most = Self.bMp ? 1000.0 : 500.0;
			Self.Check(Self.MaxModMs <= 50.0 && Self.MaxFrameMs <= Most, FString::Printf(TEXT("longest frame while the selection was dismantled: %.1f ms (at most %.0f), the mod's part %.1f ms (at most 50)"),
				Self.MaxFrameMs, Most, Self.MaxModMs));
			return EStep::Next;
		});
		AddChecks(R, [S, D, Before, Crates, CrateCount, Foundations](FRun& Self)
		{
			const int32 Actors = Algo::CountIf(S->Inside, [](const TWeakObjectPtr<AFGBuildable>& Weak) { return IsValid(Weak.Get()) && !Weak->GetIsDismantled(); });
			int32 Lightweights = 0;
			for (FPiece& Piece : D->Pieces.Pattern)
			{
				Lightweights += Piece.bLightweight && FindLightweight(Self.GetWorld(), Piece.Class, Piece.Transform.GetLocation()) ? 1 : 0;
			}
			Self.Check(Actors == 0 && Lightweights == 0 && AllValid(S->Controls), FString::Printf(TEXT("after the game's dismantling: actors left %d of %d, lightweight buildings %d, controls %d"),
				Actors, S->Inside.Num(), Lightweights, S->Controls.Num()));
			if (!Self.bClient)
			{
				FCounts Got = PlayerAndCrates(Self);
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : *Before)
				{
					Got.FindOrAdd(Entry.Key) -= Entry.Value;
				}
				Self.Check(SameCounts(Got, D->Expected), FString::Printf(TEXT("refund in the player's inventory and the game's crate: %s (want %s)"), *ItemsText(Got), *ItemsText(D->Expected)));
				const int32 New = CrateCount(Self) - *Crates;
				Self.Check(Foundations >= 3000 ? New == 1 : New <= 1, FString::Printf(TEXT("%d new crates (one when the inventory is full); crates may merge by the player's setting: %d"), New, GetCharacter(Self) && GetCharacter(Self)->GetAllowDismantleCrateMerging()));
			}
			return EStep::Next;
		});
		// The dismantle mode left and begun again: the game's own limit counts, nothing is selected
		if (R.bMp)
		{
			return;
		}
		for (int32 Press = bLeaves ? 1 : 0; Press < 2; ++Press)
		{
			R.Steps.Add([](FRun& Self)
			{
				if (AFGCharacterPlayer* Character = GetCharacter(Self))
				{
					Character->HotKeyDismantle();
				}
				return EStep::Next;
			});
			R.Steps.Add(WaitSeconds(2.0));
		}
		R.Steps.Add([](FRun& Self)
		{
			const UFGBuildGunStateDismantle* State = UAreaActionSelectDismantle::GetState(GetCharacter(Self));
			Self.Check(State && UAreaActionSelectDismantle::GetLimit(State) == 50 && UAreaActionSelectDismantle::GetSelected(State) == 0, FString::Printf(
				TEXT("the dismantle mode begun again: limit %d (want 50), selected %d"), UAreaActionSelectDismantle::GetLimit(State), UAreaActionSelectDismantle::GetSelected(State)));
			return EStep::Next;
		});
	}

	// AA-086: the undo of a MassDismantle. What stands around the scene is written down as text before the dismantling and after the undo:
	// both must read the same
	struct FUndoState
	{
		FDismantleRef D = MakeShared<FDismantleState>();
		TArray<FString> Before, Gone;
	};
	using FUndoRef = TSharedRef<FUndoState>;

	FString PlaceText(const FVector& At)
	{
		return FString::Printf(TEXT("%lld,%lld,%lld"), FMath::RoundToInt64(At.X / 10.0), FMath::RoundToInt64(At.Y / 10.0), FMath::RoundToInt64(At.Z / 10.0));
	}

	FString StopsText(const AFGBuildableElevator* Elevator);

	FString IdOf(const AActor* Actor)
	{
		return Actor ? Actor->GetClass()->GetName() + TEXT("@") + PlaceText(Actor->GetActorLocation()) : FString(TEXT("none"));
	}

	// Without the numbers the game gives its actors (down from 2147483647, so after millions of them _2146 and less), the sign of a zero and the zeros at the end of a list
	FString WithoutNumbers(const FString& Text)
	{
		static const FRegexPattern Pattern(TEXT("_214\\d{7}|_UAID_\\w+"));
		FString Out;
		FRegexMatcher Matcher(Pattern, Text);
		int32 From = 0;
		while (Matcher.FindNext())
		{
			Out += Text.Mid(From, Matcher.GetMatchBeginning() - From);
			From = Matcher.GetMatchEnding();
		}
		Out = (Out + Text.Mid(From)).Replace(TEXT("=-0.000000"), TEXT("=0.000000"));
		// The numbers a building gives its material end in as many zeros as the class has room for once they are set
		while (Out.Contains(TEXT(",0.000000)")))
		{
			Out.ReplaceInline(TEXT(",0.000000)"), TEXT(")"));
		}
		return Out;
	}

	void AddInventoryText(const AActor* Actor, const FString& Id, TArray<FString>& Out)
	{
		TInlineComponentArray<UFGInventoryComponent*> Inventories(Actor);
		for (int32 Number = 0; Number < Inventories.Num(); ++Number)
		{
			for (int32 Slot = 0; Slot < Inventories[Number]->GetSizeLinear(); ++Slot)
			{
				FInventoryStack Stack;
				if (Inventories[Number]->GetStackFromIndex(Slot, Stack) && Stack.HasItems())
				{
					Out.Add(FString::Printf(TEXT("%s | inventory %d slot %d: %d %s"), *Id, Number, Slot, Stack.NumItems, *GetNameSafe(Stack.Item.GetItemClass())));
				}
			}
		}
	}

	// Every building, crate and item in the box, one fact per line. What the game works out by itself over time is left out
	TArray<FString> WorldText(FRun& R, const FScene& S)
	{
		static const TSet<FString> Changing = { TEXT("mTimeSinceStartStopProducing"), TEXT("mIsProducing"), TEXT("mTrackGraphID"), TEXT("mConveyorChainActor"), TEXT("mBlueprintProxy"),
			TEXT("mTimelapseBucketId"), TEXT("mTimelapseDelay"), TEXT("mPowerInfo"), TEXT("mFlowIndicator"), TEXT("mWireInstances"), TEXT("mFluidBox"), TEXT("mPowerStore"),
			TEXT("mLastProductivityMeasurementProduceDuration"), TEXT("mLastProductivityMeasurementDuration"), TEXT("mCurrentProductivityMeasurementProduceDuration"),
			TEXT("mCurrentProductivityMeasurementDuration"), TEXT("mProductivityMonitorEnabled"), TEXT("mExtractStartupTimer"), TEXT("mCurrentExtractProgress"), TEXT("mCachedFactoryTickData"),
			TEXT("mCurrentManufacturingProgress"), TEXT("mSpaceElevatorTimerHandle"), TEXT("mVehicleTracking"), TEXT("mDockingPathNode"), TEXT("mInfo"), TEXT("mStationIdentifier"),
			TEXT("mStationDrone"), TEXT("mDockedDrone"), TEXT("mRecentlyDockedDrone"), TEXT("mElevatorCabin"), TEXT("mProducingTimer"), TEXT("mPopulatedInitialInventory"),
			TEXT("mPathNetworkID"), TEXT("mPathBlocks"), TEXT("mPathValidationDataDirty"), TEXT("mOverlappingPathSegmentsDirty"),
			TEXT("mTimeSinceLastLoadTransferUpdate"), TEXT("mTimeSinceLastUnloadTransferUpdate"),
			// Follows the swatch in the customization data, compared above, and only once that data is set
			TEXT("mColorSlot") };
		TArray<FString> Out;
		const FBox Box = FBox::BuildAABB(S.Center, FVector(S.HalfSize + 5000.0, S.HalfSize + 5000.0, 8000.0));
		const AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(R.GetWorld());
		for (AFGBuildable* Actor : Buildables ? Buildables->GetAllBuildablesRef() : TArray<AFGBuildable*>())
		{
			if (!IsValid(Actor) || Actor->GetIsDismantled() || Actor->GetIsLightweightTemporary() || !Box.IsInsideOrOn(Actor->GetActorLocation()))
			{
				continue;
			}
			const FString Id = IdOf(Actor);
			FString Color;
			FFactoryCustomizationData Data = Actor->GetCustomizationData_Native();
			FFactoryCustomizationData::StaticStruct()->ExportText(Color, &Data, nullptr, nullptr, PPF_None, nullptr);
			Out.Add(FString::Printf(TEXT("%s | turned %s, built with %s"), *Id, *Actor->GetActorRotation().ToCompactString(), *GetNameSafe(Actor->GetBuiltWithRecipe())));
			Out.Add(FString::Printf(TEXT("%s | colour %s"), *Id, *WithoutNumbers(Color)));
			AddInventoryText(Actor, Id, Out);
			TInlineComponentArray<UFGConnectionComponent*> Connections(Actor);
			for (const UFGConnectionComponent* Each : Connections)
			{
				for (const UFGConnectionComponent* Other : LeadsTo(Each))
				{
					Out.Add(FString::Printf(TEXT("%s | %s joined to %s of %s"), *Id, *Each->GetName(), *Other->GetName(), *IdOf(Other->GetOwner())));
				}
				if (const UFGPipeConnectionComponent* Pipe = Cast<UFGPipeConnectionComponent>(Each))
				{
					Out.Add(FString::Printf(TEXT("%s | %s holds %s"), *Id, *Each->GetName(), *GetNameSafe(Pipe->GetFluidDescriptor())));
				}
			}
			// Between a refinery and its tanks the fluids still level out
			if (const FStructProperty* Fluid = R.Scenario == TEXT("UndoDismantleFluids") ? nullptr : FindFProperty<FStructProperty>(Actor->GetClass(), TEXT("mFluidBox")))
			{
				Out.Add(FString::Printf(TEXT("%s | fluid %.0f m3"), *Id, Fluid->ContainerPtrToValuePtr<FFluidBox>(Actor)->Content));
			}
			if (const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Actor))
			{
				Out.Add(FString::Printf(TEXT("%s | speed %.2f, boost %.2f"), *Id, Factory->GetPendingPotential(), Factory->GetPendingProductionBoost()));
			}
			if (const AFGBuildableRailroadStation* Station = Cast<AFGBuildableRailroadStation>(Actor); Station && Station->GetStationIdentifier())
			{
				Out.Add(FString::Printf(TEXT("%s | train station '%s'"), *Id, *Station->GetStationIdentifier()->GetStationName().ToString()));
			}
			if (const AFGBuildableDockingStation* Station = Cast<AFGBuildableDockingStation>(Actor); Station && Station->GetStationIdentifier())
			{
				Out.Add(FString::Printf(TEXT("%s | truck station '%s'"), *Id, *Station->GetStationIdentifier()->GetStationName().ToString()));
			}
			if (const AFGBuildableElevator* Elevator = Cast<AFGBuildableElevator>(Actor))
			{
				Out.Add(FString::Printf(TEXT("%s | stops %s, cabin %d at %s"), *Id, *StopsText(Elevator), Elevator->GetElevatorCabin() != nullptr, *IdOf(Elevator->GetCurrentFloorStop())));
			}
			if (const AFGBuildableDroneStation* Port = Cast<AFGBuildableDroneStation>(Actor); Port && Port->GetInfo())
			{
				Out.Add(FString::Printf(TEXT("%s | drone port '%s', flies to %s, drone %s"), *Id, *IFGBuildingTagInterface::Execute_GetBuildingTag(Port->GetInfo()),
					*IdOf(Port->GetInfo()->GetPairedStation() ? Port->GetInfo()->GetPairedStation()->GetStation() : nullptr), *GetNameSafe(Port->GetStationDrone() ? Port->GetStationDrone()->GetClass() : nullptr)));
			}
			for (TFieldIterator<FProperty> It(Actor->GetClass()); It; ++It)
			{
				if (!It->HasAnyPropertyFlags(CPF_SaveGame) || Changing.Contains(It->GetName()))
				{
					continue;
				}
				FString Value;
				if (const FObjectPropertyBase* Single = CastField<FObjectPropertyBase>(*It))
				{
					const UObject* Object = Single->GetObjectPropertyValue_InContainer(Actor);
					const AActor* Owner = !Object ? nullptr : Object->IsA<AActor>() ? Cast<AActor>(Object) : Object->GetTypedOuter<AActor>();
					Value = Owner ? IdOf(Owner) + TEXT(".") + (Owner == Object ? FString() : Object->GetName()) : GetNameSafe(Object);
				}
				else
				{
					It->ExportText_InContainer(0, Value, Actor, Actor, nullptr, PPF_None);
				}
				Out.Add(FString::Printf(TEXT("%s | %s = %s"), *Id, *It->GetName(), *WithoutNumbers(Value)));
			}
		}
		if (AFGLightweightBuildableSubsystem* Lightweights = AFGLightweightBuildableSubsystem::Get(R.GetWorld()))
		{
			for (const TPair<TSubclassOf<AFGBuildable>, TArray<FRuntimeBuildableInstanceData>>& Entry : Lightweights->GetAllLightweightBuildableInstances())
			{
				for (const FRuntimeBuildableInstanceData& Each : Entry.Value)
				{
					if (Each.IsValid() && Box.IsInsideOrOn(Each.Transform.GetLocation()))
					{
						FString Color;
						FFactoryCustomizationData::StaticStruct()->ExportText(Color, &Each.CustomizationData, nullptr, nullptr, PPF_None, nullptr);
						Out.Add(FString::Printf(TEXT("%s@%s turned %s, built with %s, length %.0f, colour %s"), *GetNameSafe(Entry.Key), *PlaceText(Each.Transform.GetLocation()),
							*Each.Transform.Rotator().ToCompactString(), *GetNameSafe(Each.BuiltWithRecipe), BeamLength(Each.TypeSpecificData), *Color));
					}
				}
			}
		}
		for (TActorIterator<AFGCrate> It(R.GetWorld()); It; ++It)
		{
			if (IsValid(*It))
			{
				// It settles on the ground: its place only to 5 m
				AddInventoryText(*It, TEXT("crate@") + PlaceText(It->GetActorLocation().GridSnap(500.0) * FVector(1, 1, 0)), Out);
			}
		}
		FCounts Own;
		if (const AFGCharacterPlayer* Character = R.GetPlayer() ? Cast<AFGCharacterPlayer>(R.GetPlayer()->GetPawn()) : nullptr)
		{
			TArray<FInventoryStack> Stacks;
			Character->GetInventory()->GetInventoryStacks(Stacks);
			AddSolids(Own, Stacks);
		}
		Out.Add(TEXT("player: ") + ItemsText(Own));
		Out.Sort();
		return Out;
	}

	void CheckSameWorld(FRun& R, const TArray<FString>& Want, const TArray<FString>& Have, const TCHAR* When)
	{
		int32 Lost = 0, New = 0, A = 0, B = 0;
		auto Say = [When](const TCHAR* Kind, const FString& Line, int32 Count)
		{
			if (Count <= 60)
			{
				UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s %s: %s"), When, Kind, *Line.Left(600));
			}
		};
		while (A < Want.Num() || B < Have.Num())
		{
			const int32 Order = A >= Want.Num() ? 1 : B >= Have.Num() ? -1 : Want[A].Compare(Have[B], ESearchCase::IgnoreCase);
			if (Order < 0)
			{
				Say(TEXT("lost"), Want[A++], ++Lost);
			}
			else if (Order > 0)
			{
				Say(TEXT("new"), Have[B++], ++New);
			}
			else
			{
				++A;
				++B;
			}
		}
		R.Check(Lost == 0 && New == 0 && Want.Num() > 5, FString::Printf(TEXT("%s: the world reads as before, %d lines, %d lost, %d new"), When, Want.Num(), Lost, New));
	}

	void AddReadWorld(FRun& R, const FSceneRef& S, TFunction<TArray<FString>&()> Into)
	{
		R.Steps.Add([S, Into](FRun& Self)
		{
			Into() = WorldText(Self, *S);
			Self.Step(FString::Printf(TEXT("the world written down: %d lines"), Into().Num()));
			return EStep::Next;
		});
	}

	void AddUndo(FRun& R, const FSceneRef& S)
	{
		AddOpenAction(R, TEXT("UndoDismantle"));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [](FRun& Self, UUserWidget* Window)
		{
			const UWidget* Button = Window->GetWidgetFromName(TEXT("YesButton"));
			const FTextProperty* Text = Button ? FindFProperty<FTextProperty>(Button->GetClass(), TEXT("mText")) : nullptr;
			const FString Label = Text ? Text->GetPropertyValue_InContainer(Button).ToString() : FString();
			Self.Check(Label == TEXT("Undo") && PressButton(Window, TEXT("YesButton")), FString::Printf(TEXT("button '%s' pressed (want 'Undo')"), *Label));
		});
		AddResultWindow(R, S);
	}

	// The first number of "Dismantled 5,041 buildings." or "5,041 buildings are back."
	int32 FirstNumber(const FString& Text)
	{
		int32 Out = -1;
		for (const TCHAR Each : Text)
		{
			if (FChar::IsDigit(Each))
			{
				Out = FMath::Max(Out, 0) * 10 + (Each - TEXT('0'));
			}
			else if (Out >= 0 && FChar::IsWhitespace(Each))
			{
				break;
			}
		}
		return Out;
	}

	// Build, write down, dismantle, wait until all is gone, undo, compare
	FSceneRef AddUndoScene(FRun& R, TFunction<void(FRun&, FScene&, FCopyState&)> Build, const TCHAR* Button = TEXT("YesButton"), const TCHAR* Label = TEXT("Refund to crate"),
		TFunction<void(FRun&, const FSceneRef&, const FUndoRef&)> Between = nullptr)
	{
		FSceneRef S = MakeShared<FScene>();
		FUndoRef U = MakeShared<FUndoState>();
		TSharedRef<int32> Taken = MakeShared<int32>(0);
		R.StepTimeoutSec = 60.0;
		AddScene(R, S, 4000.0, [U, Build](FRun& Self, FScene& Scene) { Build(Self, Scene, U->D->Pieces); });
		// The game joins pipe networks, circuits and tracks in the frames after
		R.Steps.Add(WaitSeconds(4.0));
		AddReadWorld(R, S, [U]() -> TArray<FString>& { return U->Before; });
		AddDismantle(R, S, Button, Label);
		R.Steps.Add([S, U, Taken](FRun& Self)
		{
			*Taken = FirstNumber(S->Message);
			return EStep::Next;
		});
		// The dismantle effect of the last building
		R.Steps.Add(WaitSeconds(4.0));
		AddReadWorld(R, S, [U]() -> TArray<FString>& { return U->Gone; });
		if (Between)
		{
			Between(R, S, U);
		}
		AddUndo(R, S);
		R.Steps.Add(WaitSeconds(4.0));
		R.Steps.Add([S, U, Taken](FRun& Self)
		{
			Self.Check(*Taken > 0 && S->Message.Contains(TEXT(" back. ")) && FirstNumber(S->Message) == *Taken && !S->Message.Contains(TEXT("could not")),
				FString::Printf(TEXT("all %d are back: '%s'"), *Taken, *S->Message));
			// With -AATestBreakUndo a building stands 20 cm beside its place: the comparison has to say so
			for (TActorIterator<AFGBuildable> It(Self.GetWorld()); It && FParse::Param(FCommandLine::Get(), TEXT("AATestBreakUndo")); ++It)
			{
				if (!It->GetIsDismantled() && S->Area.Contains(It->GetActorLocation()))
				{
					It->GetRootComponent()->SetMobility(EComponentMobility::Movable);
					It->SetActorLocation(It->GetActorLocation() + FVector(20, 0, 0));
					break;
				}
			}
			CheckSameWorld(Self, U->Before, WorldText(Self, *S), TEXT("undone"));
			return EStep::Next;
		});
		// Once only
		AddUndo(R, S);
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(S->Message.Contains(TEXT("Nothing to undo")), FString::Printf(TEXT("a second undo: '%s'"), *S->Message));
			return EStep::Next;
		});
		return S;
	}

	double FluidIn(const AFGBuildable* Actor)
	{
		const FStructProperty* Fluid = FindFProperty<FStructProperty>(Actor->GetClass(), TEXT("mFluidBox"));
		return Fluid ? Fluid->ContainerPtrToValuePtr<FFluidBox>(Actor)->Content : 0.0;
	}

	// The extractor that came back works: what it digs or pumps reaches the container or tank it is joined to
	void AddUndoWorks(FRun& R, const FSceneRef& S)
	{
		struct FBefore { double Since = 0.0; double Amount = 0.0; };
		const auto Amount = [S](const FRun& Self)
		{
			double Sum = 0.0;
			for (TActorIterator<AFGBuildable> It(Self.GetWorld()); It; ++It)
			{
				if (!It->GetIsDismantled() && S->Area.Contains(It->GetActorLocation()))
				{
					Sum += It->IsA<AFGBuildableStorage>() ? StorageItems(*It) : It->IsA<AFGBuildablePipeReservoir>() ? FluidIn(*It) : 0.0;
				}
			}
			return Sum;
		};
		R.Steps.Add([Amount, Before = MakeShared<FBefore>()](FRun& Self)
		{
			AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>();
			if (Before->Since == 0.0)
			{
				Before->Since = Self.Now();
				Before->Amount = Amount(Self);
				State->SetCheatNoPower(true);
			}
			const double Now = Amount(Self);
			if (Now <= Before->Amount && Self.Now() - Before->Since < 45.0)
			{
				return EStep::Wait;
			}
			State->SetCheatNoPower(false);
			Self.Check(Now > Before->Amount, FString::Printf(TEXT("the extractor works: %.2f before, %.2f after %.0f s with No Power"), Before->Amount, Now, Self.Now() - Before->Since));
			return EStep::Next;
		});
	}

	// Two games: a player undoes only a dismantle of their own. The other player, tool in hand, asks first and gets nothing
	void AddUndoMp(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		FUndoRef U = MakeShared<FUndoState>();
		R.StepTimeoutSec = 60.0;
		R.OwnWindows = 1;
		AddDismantleScene(R, S, D);
		R.Steps.Add(WaitSeconds(4.0));
		AddHost(R, [S, U](FRun& Self) { U->Before = WorldText(Self, *S); return EStep::Next; });
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		AddCheckGone(R, S, D);
		AddHost(R, [S, U](FRun& Self)
		{
			U->Gone = WorldText(Self, *S);
			return GiveOtherTool(Self);
		});
		constexpr int32 Request = 501;
		TSharedRef<int32> Code = MakeShared<int32>(-1);
		Mark(R, ActSide(R) == ESide::Client ? ESide::Host : ESide::Client);
		R.Steps.Add(WaitSeconds(3.0));
		R.Steps.Add([Code](FRun& Self)
		{
			if (UAreaActionsRCO* Rco = Self.bDedicated ? nullptr : UAreaActionsRCO::Of(Self.GetLocalPlayer()))
			{
				Rco->OnResult.AddLambda([Weak = TWeakPtr<int32>(Code)](int32 Id, const FAreaActionsResult& Result)
				{
					if (const TSharedPtr<int32> Out = Weak.Pin(); Out && Id == Request)
					{
						*Out = static_cast<int32>(Result.Code);
					}
				});
				Rco->ServerUndoDismantle(Request);
			}
			return EStep::Next;
		});
		R.Steps.Add([Code](FRun& Self)
		{
			if (Self.bDedicated)
			{
				return EStep::Next;
			}
			if (*Code < 0)
			{
				return EStep::Wait;
			}
			Self.Check(*Code == static_cast<int32>(EAreaActionsResultCode::NothingToUndo), FString::Printf(TEXT("the other player's undo: code %d (NothingToUndo %d)"), *Code,
				static_cast<int32>(EAreaActionsResultCode::NothingToUndo)));
			return EStep::Next;
		});
		AddHost(R, [S, U](FRun& Self)
		{
			CheckSameWorld(Self, U->Gone, WorldText(Self, *S), TEXT("asked by the other player"));
			return EStep::Next;
		});
		AddUndo(R, S);
		R.Steps.Add(WaitSeconds(4.0));
		AddHost(R, [S, U](FRun& Self)
		{
			CheckSameWorld(Self, U->Before, WorldText(Self, *S), TEXT("undone"));
			return EStep::Next;
		});
		AddChecks(R, [S, D](FRun& Self)
		{
			int32 Back = 0, Want = 0;
			for (const FPiece& Piece : D->Pieces.Pattern)
			{
				// A wire has no place of its own
				if (!Piece.Class->IsChildOf<AFGBuildableWire>())
				{
					++Want;
					Back += (Piece.bLightweight ? FindLightweight(Self.GetWorld(), Piece.Class, Piece.Transform.GetLocation()) != nullptr
						: FindActor(Self.GetWorld(), Piece.Class, Piece.Transform.GetLocation(), 1.0) != nullptr) ? 1 : 0;
				}
			}
			Self.Check(Want > 5 && Back == Want, FString::Printf(TEXT("this game sees %d of %d buildings back"), Back, Want));
			if (Self.Acts())
			{
				Self.Check(FirstNumber(S->Message) == D->Buildings && S->Message.Contains(TEXT(" back. ")), FString::Printf(TEXT("all %d are back: '%s'"), D->Buildings, *S->Message));
			}
			return EStep::Next;
		});
	}

	// A property from text, before the actor's BeginPlay
	void SetFromText(FRun& R, AFGBuildable* Actor, const TCHAR* Name, const TCHAR* Value)
	{
		const FProperty* Property = Actor->GetClass()->FindPropertyByName(Name);
		R.Check(Property && Property->ImportText_InContainer(Value, Actor, Actor, PPF_None), FString::Printf(TEXT("%s of %s = %s"), Name, *Actor->GetClass()->GetName(), Value));
	}

	// DismantleBasic's scene with settings: a faster and paused machine, colours, a crate that lay there
	void BuildUndoBasic(FRun& R, FScene& S, FCopyState& C)
	{
		FDismantleState D;
		BuildDismantleBasic(R, S, D);
		C = D.Pieces;
		for (const TWeakObjectPtr<AFGBuildable>& Each : S.Inside)
		{
			if (AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(Each.Get()))
			{
				Machine->GetPotentialInventory()->AddStackToIndex(0, FInventoryStack(1, Item(Asset::PowerShard)), true);
				Machine->SetPendingPotential(1.4f);
				Machine->SetIsProductionPaused(true);
			}
			if (AFGBuildable* Box = Cast<AFGBuildableStorage>(Each.Get()))
			{
				Box->SetCustomizationData_Native(TestColor());
			}
		}
		for (const FVector& Place : { FVector(1000, 2500, 50), FVector(1000, 2900, 50) })
		{
			AFGBuildable* Splitter = AddActor(R, S, C, TEXT("Build_ConveyorAttachmentSplitterSmart"), TEXT("Recipe_ConveyorAttachmentSplitterSmart"), FTransform(C.Base + Place));
			if (AFGBuildableSplitterSmart* Smart = Cast<AFGBuildableSplitterSmart>(Splitter))
			{
				Smart->SetSortRules({ FSplitterSortRule(Item(Asset::IronPlateItem), 0), FSplitterSortRule(Item(Asset::IronRodItem), 2) });
			}
		}
	}

	// Buildings whose settings only the game's save knows: signs, switches, stations, portals, drone ports, a Blueprint Designer
	void BuildUndoSettings(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		const auto At = [&C](double X, double Y) { return FTransform(FRotator(0, 90, 0), C.Base + FVector(X, Y, 50)); };
		AddActor(R, S, C, TEXT("Build_StandaloneWidgetSign_Medium"), TEXT("Recipe_StandaloneWidgetSign_Medium"), At(-3500, -3500), [&R](AFGBuildable* Actor)
		{
			SetFromText(R, Actor, TEXT("mForegroundColor"), TEXT("(R=0.9,G=0.1,B=0.2,A=1)"));
			SetFromText(R, Actor, TEXT("mEmissive"), TEXT("2"));
			SetFromText(R, Actor, TEXT("mPrefabTextElementSaveData"), TEXT("((ElementName=\"Name\",Text=\"Iron here\"))"));
		});
		AddActor(R, S, C, TEXT("Build_PriorityPowerSwitch"), TEXT("Recipe_PriorityPowerSwitch"), At(-3500, -2500), [&R](AFGBuildable* Actor)
		{
			SetFromText(R, Actor, TEXT("mHasBuildingTag"), TEXT("True"));
			SetFromText(R, Actor, TEXT("mBuildingTag"), TEXT("Smelters"));
			SetFromText(R, Actor, TEXT("mPriority"), TEXT("3"));
			SetFromText(R, Actor, TEXT("mIsSwitchOn"), TEXT("True"));
		});
		AddActor(R, S, C, TEXT("Build_ConveyorAttachmentMergerPriority"), TEXT("Recipe_ConveyorAttachmentMergerPriority"), At(-3500, -1500));
		AddActor(R, S, C, TEXT("Build_JumpPadAdjustable"), TEXT("Recipe_JumpPadAdjustable"), At(-3000, 0), [&R](AFGBuildable* Actor) { SetFromText(R, Actor, TEXT("mLaunchAngle"), TEXT("35")); });
		AddActor(R, S, C, TEXT("Build_FloodlightPole"), TEXT("Recipe_FloodlightPole"), At(-3500, 1500), [&R](AFGBuildable* Actor)
		{
			SetFromText(R, Actor, TEXT("mFixtureAngle"), TEXT("60"));
			SetFromText(R, Actor, TEXT("mIsEnabled"), TEXT("False"));
		});
		if (AFGBuildableFactory* Battery = Cast<AFGBuildableFactory>(AddActor(R, S, C, TEXT("Build_PowerStorageMk1"), TEXT("Recipe_PowerStorageMk1"), At(-3000, 3000))))
		{
			Battery->SetIsProductionPaused(true);
		}
		if (AFGBuildableDockingStation* Truck = Cast<AFGBuildableDockingStation>(AddActor(R, S, C, TEXT("Build_TruckStation"), TEXT("Recipe_TruckStation"), At(0, -2500))))
		{
			Truck->SetIsInLoadMode(false);
			Truck->GetStationIdentifier()->SetStationName(FText::FromString(TEXT("Truck stop 7")));
			Truck->GetInventory()->AddStack(FInventoryStack(77, Item(Asset::IronPlateItem)), true);
		}
		AFGBuildableDroneStation* Ports[2] = { nullptr, nullptr };
		for (int32 Each = 0; Each < 2; ++Each)
		{
			Ports[Each] = Cast<AFGBuildableDroneStation>(AddActor(R, S, C, TEXT("Build_DroneStation"), TEXT("Recipe_DroneStation"), At(2300, Each == 0 ? -2300 : 1000)));
		}
		if (Ports[0] && Ports[1] && Ports[0]->GetInfo() && Ports[1]->GetInfo())
		{
			IFGBuildingTagInterface::Execute_SetBuildingTag(Ports[0]->GetInfo(), TEXT("Drone home"));
			Ports[0]->GetInfo()->PairStation(Ports[1]->GetInfo());
			FActorSpawnParameters Always;
			Always.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			UClass* DroneClass = GameClass(TEXT("BP_DroneTransport"));
			R.Step(FString::Printf(TEXT("drone class %s"), *GetNameSafe(DroneClass)));
			AFGDroneVehicle* Drone = DroneClass ? R.GetWorld()->SpawnActor<AFGDroneVehicle>(DroneClass, FTransform(Ports[0]->GetDroneDockingLocation()), Always) : nullptr;
			R.Check(Drone != nullptr, TEXT("a drone"));
			if (Drone)
			{
				Ports[0]->SetStationDrone(Drone);
			}
		}
		AddControlStorages(R, S);
	}

	// A portal and its satellite, an elevator, a door, a Blueprint Designer
	void BuildUndoLinked(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AFGBuildablePortalBase* Portal = Cast<AFGBuildablePortalBase>(AddActor(R, S, C, TEXT("Build_Portal"), TEXT("Recipe_Portal"), FTransform(C.Base + FVector(-2500, -2500, 50))));
		AFGBuildablePortalBase* Satellite = Cast<AFGBuildablePortalBase>(AddActor(R, S, C, TEXT("Build_PortalSatellite"), TEXT("Recipe_PortalSatellite"), FTransform(C.Base + FVector(-2500, 2500, 50)), [&R](AFGBuildable* Actor)
		{
			SetFromText(R, Actor, TEXT("mPortalName"), TEXT("\"Far away\""));
		}));
		if (Portal && Satellite)
		{
			Portal->MakeLinkToPortal(Satellite);
		}
		AddActor(R, S, C, TEXT("Build_Wall_Door_8x4_01"), TEXT("Recipe_Wall_Door_8x4_01"), FTransform(C.Base + FVector(2500, -2500, 50)), [&R](AFGBuildable* Actor)
		{
			SetFromText(R, Actor, TEXT("mDoorConfiguration"), TEXT("DC_Open"));
		});
		AFGBuildableBlueprintDesigner* Designer = Cast<AFGBuildableBlueprintDesigner>(ConstructAsGame(R, S, C, TEXT("Build_BlueprintDesigner"), TEXT("Recipe_BlueprintDesigner"),
			FTransform(C.Base + FVector(1200, 1200, 50))));
		const auto Inside = [Designer](AFGBuildable* Actor)
		{
			if (Designer)
			{
				Actor->SetInsideBlueprintDesigner(Designer);
				Designer->OnBuildableConstructedInsideDesigner(Actor);
			}
		};
		// In a designer a foundation stays an actor
		AFGBuildable* Floor = AddActor(R, S, C, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(C.Base + FVector(1200, 1200, 150)), Inside);
		AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(1200, 1200, 200)), Inside);
		R.Check(Designer && IsValid(Floor) && Floor->GetBlueprintDesigner() == Designer && Designer->GetBuildablesInBlueprintDesigner().Num() == 2, TEXT("two buildings in the designer"));
		AddActor(R, S, C, TEXT("Build_Ladder"), TEXT("Recipe_Ladder"), FTransform(C.Base + FVector(-500, -3000, 50)), [&R](AFGBuildable* Actor) { SetFromText(R, Actor, TEXT("mNumSegments"), TEXT("7")); });
		AddControlStorages(R, S);
	}

	// A refinery between a tank of oil and a tank of residue
	void BuildUndoFluids(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AFGBuildable* Refinery = AddActor(R, S, C, TEXT("Build_OilRefinery"), TEXT("Recipe_OilRefinery"), FTransform(C.Base + FVector(0, 0, 50)));
		TInlineComponentArray<UFGPipeConnectionComponent*> Ports(Refinery);
		R.Check(Ports.Num() == 2, FString::Printf(TEXT("the refinery's pipe ports: %d"), Ports.Num()));
		static const TCHAR* const Fluids[] = { TEXT("/Game/FactoryGame/Resource/RawResources/CrudeOil/Desc_LiquidOil.Desc_LiquidOil_C"),
			TEXT("/Game/FactoryGame/Resource/Parts/HeavyOilResidue/Desc_HeavyOilResidue.Desc_HeavyOilResidue_C") };
		for (int32 Each = 0; Each < FMath::Min(Ports.Num(), 2); ++Each)
		{
			const FVector Way = Ports[Each]->GetConnectorNormal().GetSafeNormal2D();
			AFGBuildable* Tank = AddActor(R, S, C, TEXT("Build_PipeStorageTank"), TEXT("Recipe_PipeStorageTank"), FTransform(C.Base + Way * 3200.0 + FVector(Each * 600.0, 0, 50)));
			AddJoinedPipe(R, S, C, TEXT("Build_Pipeline"), TEXT("Recipe_Pipeline"), PipePort(Tank), Ports[Each]);
			if (UFGPipeConnectionComponent* Port = Cast<UFGPipeConnectionComponent>(PipePort(Tank)))
			{
				Port->SetFluidDescriptor(Item(Fluids[Each]));
			}
			if (AFGBuildablePipeReservoir* Reservoir = Cast<AFGBuildablePipeReservoir>(Tank))
			{
				Reservoir->GetFluidBox()->Content = 200.0f;
			}
		}
		AddControlStorages(R, S);
	}

	// A truck station, a path from its node to a second node and on to a third, a long ladder
	void BuildPaths(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AddControlStorages(R, S);
		const AFGBuildableDockingStation* Station = Cast<AFGBuildableDockingStation>(AddActor(R, S, C, TEXT("Build_TruckStation"), TEXT("Recipe_TruckStation"), FTransform(C.Base + FVector(-1500, -1500, 50))));
		AFGVehiclePathNode* Node = Station ? Station->GetDockingPathNode() : nullptr;
		R.Check(Node != nullptr, TEXT("the truck station's node"));
		AddActor(R, S, C, TEXT("Build_Ladder"), TEXT("Recipe_Ladder"), FTransform(C.Base + FVector(2500, -2500, 50)), [&R](AFGBuildable* Actor) { SetFromText(R, Actor, TEXT("mNumSegments"), TEXT("7")); });
		for (const FVector& To : { C.Base + FVector(1500, 500, 20), C.Base + FVector(2500, 3000, 20) })
		{
			if (!Node)
			{
				return;
			}
			const FVector From = Node->GetActorLocation();
			C.OtherPlaces.Append({ From, To });
			const AFGVehiclePathSegment* Path = Cast<AFGVehiclePathSegment>(AddActor(R, S, C, TEXT("Build_VehiclePath_Truck"), TEXT("Recipe_VehiclePath_Truck"), FTransform(From), [&](AFGBuildable* Actor)
			{
				AFGVehiclePathSegment* Made = Cast<AFGVehiclePathSegment>(Actor);
				Made->SetSplinePointsAndValidatePath({ FSplinePointData(FVector::ZeroVector, To - From), FSplinePointData(To - From, To - From) });
				Made->SetNodeConnections(Node, nullptr);
			}));
			Node = Path ? Path->GetEndNode() : nullptr;
			R.Check(Node && Path->GetStartNode() && FVector::Dist(Node->GetActorLocation(), To) < 50.0, FString::Printf(TEXT("a path to %s, its node %s"), *To.ToCompactString(),
				Node ? *Node->GetActorLocation().ToCompactString() : TEXT("-")));
		}
	}

	// BuildPaths, a path that comes to the station from outside the area, and a truck with a route over the nodes
	int32 CountNodes(UWorld* World, const FVector& Around, double Within);

	void BuildUndoPaths(FRun& R, FScene& S, FCopyState& C, TWeakObjectPtr<AFGWheeledVehicleIdentifier>& Truck)
	{
		BuildPaths(R, S, C);
		AFGVehiclePathNode* Node = nullptr;
		AFGVehiclePathNode* Last = nullptr;
		for (TActorIterator<AFGBuildable> It(R.GetWorld()); It; ++It)
		{
			if (S.Area.Contains(It->GetActorLocation()))
			{
				const AFGBuildableDockingStation* Station = Cast<AFGBuildableDockingStation>(*It);
				Node = Station ? Station->GetDockingPathNode() : Node;
				AFGVehiclePathNode* Each = Cast<AFGVehiclePathNode>(*It);
				Last = Each && Each->GetLeavingConnections().IsEmpty() ? Each : Last;
			}
		}
		R.Check(Node && Last && Node != Last, TEXT("the station's node and the last node of its path"));
		if (!Node || !Last)
		{
			return;
		}
		const FVector From = C.Base + FVector(-7500, -4500, 20), To = Node->GetActorLocation();
		AddActor(R, S, C, TEXT("Build_VehiclePath_Truck"), TEXT("Recipe_VehiclePath_Truck"), FTransform(From), [&](AFGBuildable* Actor)
		{
			AFGVehiclePathSegment* Made = Cast<AFGVehiclePathSegment>(Actor);
			Made->SetSplinePointsAndValidatePath({ FSplinePointData(FVector::ZeroVector, To - From), FSplinePointData(To - From, To - From) });
			Made->SetNodeConnections(nullptr, Node);
		});
		R.Check(!S.Area.Contains(From) && Node->GetArrivingConnections().Num() == 1, TEXT("a path to the station from outside the area"));
		if (UClass* Class = GameClass(TEXT("BP_Truck")))
		{
			FActorSpawnParameters Parameters;
			Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			const AFGWheeledVehicle* Vehicle = R.GetWorld()->SpawnActor<AFGWheeledVehicle>(Class, FTransform(C.Base + FVector(12000, 0, 300)), Parameters);
			Truck = Vehicle ? Vehicle->GetVehicleIdentifier() : nullptr;
		}
		if (R.Check(Truck.IsValid(), TEXT("a truck")))
		{
			Truck->SetVehicleRoute({ Node->GetPathNodeGUID(), Last->GetPathNodeGUID(), Node->GetPathNodeGUID() });
		}
	}

	FString RouteText(const AFGWheeledVehicleIdentifier* Truck)
	{
		return Truck ? FString::JoinBy(Truck->GetVehicleRoute(), TEXT(" "), [](const FGuid& Node) { return Node.ToString(); }) : FString(TEXT("no truck"));
	}

	// bFar: the player goes 700 m away before the undo, where the game has no ground under the paths to look for
	void AddUndoPaths(FRun& R, bool bFar)
	{
		TSharedRef<TWeakObjectPtr<AFGWheeledVehicleIdentifier>> Truck = MakeShared<TWeakObjectPtr<AFGWheeledVehicleIdentifier>>();
		TSharedRef<FString> Before = MakeShared<FString>();
		AddUndoScene(R, [Truck, Before](FRun& Self, FScene& Scene, FCopyState& State)
		{
			BuildUndoPaths(Self, Scene, State, *Truck);
			*Before = RouteText(Truck->Get());
			Self.Step(TEXT("route: ") + *Before);
		}, TEXT("YesButton"), TEXT("Refund to crate"), [Truck, bFar](FRun& Then, const FSceneRef& S, const FUndoRef& U)
		{
			Then.Steps.Add([S, Truck, bFar](FRun& Self)
			{
				Self.Check(Truck->IsValid() && RouteText(Truck->Get()).IsEmpty(), TEXT("without the nodes the route is empty: ") + RouteText(Truck->Get()));
				Self.Check(CountNodes(Self.GetWorld(), S->Center, 10000.0) == 0, TEXT("no node left, none of the path from outside"));
				if (bFar)
				{
					Self.GetPlayer()->GetPawn()->TeleportTo(S->Center + FVector(70000, 0, 20000), FRotator::ZeroRotator);
				}
				return EStep::Next;
			});
			Then.Steps.Add(WaitSeconds(bFar ? 5.0 : 0.0));
		});
		R.Steps.Add([Truck, Before](FRun& Self)
		{
			const FString Now = RouteText(Truck->Get());
			Self.Check(!Before->IsEmpty() && Now == *Before, FString::Printf(TEXT("the route is back: %s, want %s"), *Now, **Before));
			return EStep::Next;
		});
	}

	// A Personnel Elevator by the game's own hologram, with stops up to three, their names and icons
	void BuildElevator(FRun& R, FScene& S, FCopyState& C)
	{
		C.Base = Ground(R, S.Center);
		AddControlStorages(R, S);
		AFGBuildableElevator* Elevator = Cast<AFGBuildableElevator>(ConstructAsGame(R, S, C, TEXT("Build_Elevator"), TEXT("Recipe_Elevator"), FTransform(C.Base + FVector(0, 0, 50))));
		if (!Elevator)
		{
			return;
		}
		R.Step(FString::Printf(TEXT("the game's elevator: height %.0f, %s, cabin %s at %s"), Elevator->GetElevatorHeight(), *StopsText(Elevator), *GetNameSafe(Elevator->GetElevatorCabin()),
			*GetNameSafe(Elevator->GetCurrentFloorStop())));
		SetFromText(R, Elevator, TEXT("mHeight"), TEXT("1400"));
		for (AFGBuildableElevatorFloorStop* Stop : Elevator->GetElevatorFloorStops())
		{
			S.Inside.Add(Stop);
			C.Pattern.Add(MakePiece(Stop->GetClass(), Stop->GetActorTransform(), false, -1.0f, Stop->GetBuiltWithRecipe()));
		}
		static const TCHAR* const Names[] = { TEXT("Lobby"), TEXT("Office"), TEXT("Roof") };
		for (int32 Each = 0; Each < 3; ++Each)
		{
			const TArray<AFGBuildableElevatorFloorStop*> Standing = Elevator->GetElevatorFloorStops();
			AFGBuildableElevatorFloorStop* Stop = Standing.IsValidIndex(Each) ? Standing[Each] : Cast<AFGBuildableElevatorFloorStop>(AddActor(R, S, C, TEXT("Build_ElevatorFloorStop"), TEXT("Recipe_ElevatorFloorStop"),
				FTransform(C.Base + FVector(0, 0, 50 + Each * 500)), [Elevator](AFGBuildable* Actor)
			{
				// As the stop's hologram does it
				AFGBuildableElevatorFloorStop* Made = Cast<AFGBuildableElevatorFloorStop>(Actor);
				Elevator->RegisterFloorStopWithElevator(Made);
				Made->SetOwningElevator(Elevator);
			}));
			if (Stop)
			{
				Elevator->ConnectFloorStopPower(Stop);
				Elevator->SetNameOfFloorStop(Stop, Names[Each]);
				Elevator->SetIconForFloorStop(Stop, 300 + Each);
				Elevator->SetIconColorForFloorStop(Stop, FLinearColor(0.25f * Each, 0.5f, 1.0f));
			}
		}
		R.Check(Elevator->GetNumFloorStops() == 3 && Elevator->GetElevatorCabin(), FString::Printf(TEXT("an elevator with %d stops (want 3) and a cabin"), Elevator->GetNumFloorStops()));
	}

	// The stops of an elevator from below, with what it keeps of them and whether they have its power
	FString StopsText(const AFGBuildableElevator* Elevator)
	{
		FString Out;
		TArray<FElevatorFloorStopInfo> Infos;
		const_cast<AFGBuildableElevator*>(Elevator)->GetFloorStopInfos(Infos);
		Infos.Sort([](const FElevatorFloorStopInfo& A, const FElevatorFloorStopInfo& B) { return A.Height < B.Height; });
		const UFGPowerConnectionComponent* Power = Elevator->FindComponentByClass<UFGPowerConnectionComponent>();
		for (const FElevatorFloorStopInfo& Info : Infos)
		{
			AFGBuildableElevatorFloorStop* Stop = Info.FloorStop;
			TArray<UFGCircuitConnectionComponent*> Hidden;
			if (const UFGPowerConnectionComponent* Own = Stop ? Stop->FindComponentByClass<UFGPowerConnectionComponent>() : nullptr)
			{
				Own->GetHiddenConnections(Hidden);
			}
			Out += FString::Printf(TEXT("[%d '%s' %d %s own %d power %d]"), Info.Height, *Info.FloorName, Info.IconId, *Info.IconColor.ToString(), Stop && Stop->GetOwningElevator() == Elevator,
				Hidden.Contains(Power));
		}
		return Out;
	}

	void AddCopyElevator(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, [](FRun& Self, FScene& Scene, FCopyState& State)
		{
			BuildElevator(Self, Scene, State);
			// Without its lowest stop: the copy's cabin has none at the bottom, where it starts, and waits at the nearest
			const int32 Lowest = State.Pattern.IndexOfByPredicate([](const FPiece& Piece) { return Piece.Class->IsChildOf<AFGBuildableElevatorFloorStop>(); });
			AFGBuildable* Stop = State.Pattern.IsValidIndex(Lowest) ? FindActor(Self.GetWorld(), State.Pattern[Lowest].Class, State.Pattern[Lowest].Transform.GetLocation()) : nullptr;
			if (Self.Check(Stop != nullptr, TEXT("the lowest stop")))
			{
				Scene.Inside.Remove(Stop);
				State.Pattern.RemoveAt(Lowest);
				Stop->Destroy();
			}
		});
		AddCopy(R, S, C, FVector(90, 0, 0), 90.0, false);
		AddCheckMessage(R, S, TEXT("Copied 3 buildings."));
		R.Steps.Add(WaitSeconds(2.0));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			TArray<FString> Texts;
			TArray<float> Heights;
			for (TActorIterator<AFGBuildableElevator> It(Self.GetWorld()); It; ++It)
			{
				Texts.Add(StopsText(*It));
				Heights.Add(It->GetElevatorHeight());
				const FEnumProperty* State = FindFProperty<FEnumProperty>(AFGBuildableElevator::StaticClass(), TEXT("mElevatorState"));
				const int32 Now = static_cast<int32>(*State->ContainerPtrToValuePtr<EElevatorState>(*It));
				const double Up = It->GetElevatorCabin() ? It->GetElevatorCabin()->GetActorLocation().Z - It->GetActorLocation().Z : -1.0;
				// What the game does with the pattern's own cabin is its business
				const bool bCopy = FVector::Dist2D(It->GetActorLocation(), S->Center) > 5000.0;
				Self.Check(!bCopy || (It->GetCurrentFloorStop() && FMath::Abs(Up - 500.0) < 60.0 && Now == static_cast<int32>(EElevatorState::EES_IdleAtFloor)),
					FString::Printf(TEXT("%s: cabin %.0f cm up (want 500) at %s, state %d (want 1)"), *It->GetName(), Up, *GetNameSafe(It->GetCurrentFloorStop()), Now));
			}
			Self.Check(Texts.Num() == 2 && Texts[0] == Texts[1] && Heights[0] == 1400.0f && Heights[1] == 1400.0f && Texts[0].Contains(TEXT("'Roof'")) && !Texts[0].Contains(TEXT("own 0")) && !Texts[0].Contains(TEXT("power 0")),
				TEXT("both elevators have the same stops: ") + FString::Join(Texts, TEXT(" | ")));
			return EStep::Next;
		});
	}

	int32 CountNodes(UWorld* World, const FVector& Around, double Within)
	{
		int32 Count = 0;
		for (TActorIterator<AFGVehiclePathNode> It(World); It; ++It)
		{
			Count += IsValid(*It) && !It->GetIsDismantled() && FVector::Dist2D(It->GetActorLocation(), Around) < Within ? 1 : 0;
		}
		return Count;
	}

	void AddCopyPaths(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildPaths);
		AddCopy(R, S, C, FVector(90, 0, 0), 90.0, false);
		// Station, ladder, two paths; the nodes are parts of them
		AddCheckMessage(R, S, TEXT("Copied 4 buildings."));
		R.Steps.Add(WaitSeconds(2.0));
		AddChecks(R, [S, C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			CheckPattern(Self, *S, *C, TEXT("copied"));
			const AFGVehiclePathNode* Before = nullptr;
			const FQuat Turn(FRotator(0, C->Yaw, 0));
			TSet<const AActor*> Taken;
			for (const FPiece& Piece : C->Pattern)
			{
				const AFGBuildable* Source = FindActor(Self.GetWorld(), Piece.Class, Piece.Transform.GetLocation(), 1.0, &Taken);
				const AFGBuildable* Copy = FindActor(Self.GetWorld(), Piece.Class, Expected(*C, Piece).GetLocation(), 1.0, &Taken);
				Taken.Add(Source);
				Taken.Add(Copy);
				if (const AFGBuildableDockingStation* Station = Cast<AFGBuildableDockingStation>(Copy))
				{
					Before = Station->GetDockingPathNode();
					Self.Check(Before && Before != Cast<AFGBuildableDockingStation>(Source)->GetDockingPathNode(), TEXT("the copied station has a node of its own"));
				}
				if (const AFGBuildableLadder* Ladder = Cast<AFGBuildableLadder>(Copy))
				{
					Self.Check(Ladder->GetLadderNumSegments() == 7, FString::Printf(TEXT("the copied ladder has %d segments (want 7)"), Ladder->GetLadderNumSegments()));
				}
				if (const AFGVehiclePathSegment* Path = Cast<AFGVehiclePathSegment>(Copy))
				{
					const AFGVehiclePathSegment* Model = Cast<AFGVehiclePathSegment>(Source);
					const FVector Want = C->Pivot + C->Delta + Turn.RotateVector(Model->GetEndNode()->GetActorLocation() - C->Pivot);
					Self.Check(Path->GetStartNode() == Before && Path->GetEndNode() && FVector::Dist(Path->GetEndNode()->GetActorLocation(), Want) < 10.0 && Path->GetEndNode()->GetArrivingConnections().Num() == 1,
						FString::Printf(TEXT("a copied path: from the node before it %d, ends at %s (want %s)"), Path->GetStartNode() == Before,
							Path->GetEndNode() ? *Path->GetEndNode()->GetActorLocation().ToCompactString() : TEXT("-"), *Want.ToCompactString()));
					Before = Path->GetEndNode();
				}
			}
			const int32 Old = CountNodes(Self.GetWorld(), S->Center, 6000.0), New = CountNodes(Self.GetWorld(), C->Pivot + C->Delta, 6000.0);
			Self.Check(Old == 3 && New == 3, FString::Printf(TEXT("path nodes: %d at the pattern, %d at the copy (want 3)"), Old, New));
			return EStep::Next;
		});
	}

	// Machines and stores with items and fluids in them
	void BuildUndoContents(FRun& R, FScene& S, FCopyState& C)
	{
		BuildPipes(R, S, C);
		const auto Fill = [&R](AFGBuildable* Actor, UFGInventoryComponent* Inventory, const TCHAR* Of, int32 Count)
		{
			const int32 Added = Inventory ? Inventory->AddStackToIndex(0, FInventoryStack(Count, Item(Of)), true) : 0;
			R.Check(Added == Count, FString::Printf(TEXT("%d of %d into %s"), Added, Count, *GetNameSafe(Actor)));
		};
		if (AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(AddActor(R, S, C, TEXT("Build_AssemblerMk1"), TEXT("Recipe_AssemblerMk1"), FTransform(C.Base + FVector(-2500, 2500, 50)))))
		{
			Machine->SetRecipe(Recipe(Asset::ReinforcedPlate));
			Fill(Machine, Machine->GetInputInventory(), Asset::IronPlateItem, 12);
			Fill(Machine, Machine->GetOutputInventory(), TEXT("/Game/FactoryGame/Resource/Parts/IronPlateReinforced/Desc_IronPlateReinforced.Desc_IronPlateReinforced_C"), 4);
		}
		if (AFGBuildableStorage* Box = Cast<AFGBuildableStorage>(AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(-2500, -2800, 50)))))
		{
			Fill(Box, Box->GetStorageInventory(), Asset::IronRodItem, 150);
			Box->GetStorageInventory()->AddStackToIndex(7, FInventoryStack(33, Item(Asset::IronPlateItem)), true);
		}
		for (const FPiece& Piece : C.Pattern)
		{
			AFGBuildablePipeReservoir* Tank = Cast<AFGBuildablePipeReservoir>(FindActor(R.GetWorld(), Piece.Class, Piece.Transform.GetLocation()));
			UFGPipeConnectionComponent* Port = Tank ? Tank->FindComponentByClass<UFGPipeConnectionComponent>() : nullptr;
			if (Port && Port->IsConnected())
			{
				Port->SetFluidDescriptor(Item(Asset::WaterItem));
				Tank->GetFluidBox()->Content = 123.0f;
			}
		}
	}

	void MoveArea(FScene& S, const FVector& To, double HalfSize)
	{
		S.HalfSize = HalfSize;
		S.Center = To;
		S.Area.MinZ = To.Z - 4000.0;
		S.Area.MaxZ = To.Z + 6000.0;
		S.Area.Polygon.Reset();
		S.Corners.Reset();
		for (const FVector2D Sign : { FVector2D(-1, -1), FVector2D(1, -1), FVector2D(1, 1), FVector2D(-1, 1) })
		{
			S.Corners.Add(To + FVector(Sign * HalfSize, 0));
			S.Area.Polygon.Add(FVector2D(S.Corners.Last()));
		}
	}

	// A water extractor in the nearest water, joined to a tank
	void BuildUndoWater(FRun& R, FScene& S, FCopyState& C)
	{
		AFGWaterVolume* Water = nullptr;
		FVector At = FVector::ZeroVector;
		for (TActorIterator<AFGWaterVolume> It(R.GetWorld()); It; ++It)
		{
			const FBox Bounds = It->GetComponentsBoundingBox(true);
			const FVector Top(Bounds.GetCenter().X, Bounds.GetCenter().Y, Bounds.Max.Z);
			if (It->CanPlaceResourceExtractor() && Bounds.IsValid && (!Water || FVector::Dist(Top, S.Center) < FVector::Dist(At, S.Center)))
			{
				Water = *It;
				At = Top;
			}
		}
		R.Check(Water != nullptr, FString::Printf(TEXT("water: %s at %s"), *GetNameSafe(Water), *At.ToCompactString()));
		if (!Water)
		{
			return;
		}
		MoveArea(S, At, 6000.0);
		C.Base = At;
		AFGBuildable* Pump = AddActor(R, S, C, TEXT("Build_WaterPump"), TEXT("Recipe_WaterPump"), FTransform(At), [Water](AFGBuildable* Actor)
		{
			Cast<AFGBuildableResourceExtractorBase>(Actor)->SetExtractableResource(Water);
		});
		AFGBuildable* Tank = AddActor(R, S, C, TEXT("Build_PipeStorageTank"), TEXT("Recipe_PipeStorageTank"), FTransform(At + FVector(0, 3500, 50)));
		AddJoinedPipe(R, S, C, TEXT("Build_Pipeline"), TEXT("Recipe_Pipeline"), PipePort(Pump), PipePort(Tank));
		AddControlStorages(R, S);
	}

	// The HUB and the Space Elevator, and a Miner on its node with a belt to a container
	void BuildUndoSpecial(FRun& R, FScene& S, FCopyState& C)
	{
		AFGResourceNode* Node = nullptr;
		for (TActorIterator<AFGResourceNode> It(R.GetWorld()); It; ++It)
		{
			if (!It->IsOccupied() && It->CanPlaceResourceExtractor() && It->GetResourceForm() == EResourceForm::RF_SOLID && It->GetResourceNodeType() == EResourceNodeType::Node
				&& (!Node || FVector::Dist(It->GetActorLocation(), S.Center) < FVector::Dist(Node->GetActorLocation(), S.Center)))
			{
				Node = *It;
			}
		}
		R.Check(Node != nullptr, FString::Printf(TEXT("a free node: %s at %s"), *GetNameSafe(Node), Node ? *Node->GetActorLocation().ToCompactString() : TEXT("-")));
		if (!Node)
		{
			return;
		}
		// The area goes to the node, with room for the HUB and the elevator beside it
		MoveArea(S, Node->GetActorLocation(), 9000.0);
		C.Base = Node->GetActorLocation();
		AFGBuildable* Miner = AddActor(R, S, C, TEXT("Build_MinerMk1"), TEXT("Recipe_MinerMk1"), FTransform(C.Base), [Node](AFGBuildable* Actor)
		{
			Cast<AFGBuildableResourceExtractorBase>(Actor)->SetExtractableResource(Node);
		});
		R.Check(Node->IsOccupied(), TEXT("the Miner has its node"));
		AFGBuildable* Box = AddActor(R, S, C, TEXT("Build_StorageContainerMk1"), TEXT("Recipe_StorageContainerMk1"), FTransform(C.Base + FVector(0, 3000, 50)));
		AddJoinedBelt(R, S, C, BeltPort(Miner, EFactoryConnectionDirection::FCD_OUTPUT), BeltPort(Box, EFactoryConnectionDirection::FCD_INPUT));
		ConstructAsGame(R, S, C, TEXT("Build_TradingPost"), TEXT("Recipe_TradingPost"), FTransform(C.Base + FVector(-5500, 0, 0)));
		ConstructAsGame(R, S, C, TEXT("Build_SpaceElevator"), TEXT("Recipe_SpaceElevator"), FTransform(C.Base + FVector(5000, 0, 0)));
		AddControlStorages(R, S);
	}

	// A train with a timetable: a station that stays, the scene's station, another that stays, the scene's again
	void BuildUndoTimetable(FRun& R, FScene& S, FCopyState& C, TArray<TWeakObjectPtr<AFGBuildableRailroadStation>>& Stations, TWeakObjectPtr<AFGTrain>& Train)
	{
		C.Base = Ground(R, S.Center);
		FScene Aside;
		FCopyState AsideState;
		for (const double Y : { -6500.0, 0.0, 6500.0 })
		{
			Stations.Add(Cast<AFGBuildableRailroadStation>(ConstructAsGame(R, Y == 0.0 ? S : Aside, Y == 0.0 ? C : AsideState, TEXT("Build_TrainStation"), TEXT("Recipe_TrainStation"),
				FTransform(C.Base + FVector(0, Y, 50)))));
			if (Stations.Last().IsValid() && Stations.Last()->GetStationIdentifier())
			{
				Stations.Last()->GetStationIdentifier()->SetStationName(FText::FromString(FString::Printf(TEXT("Stop %d"), Stations.Num())));
			}
		}
		UClass* Class = GameClass(TEXT("BP_Locomotive"));
		if (Class && Stations[0].IsValid())
		{
			const FTransform Place(Stations[0]->GetActorQuat(), Stations[0]->GetActorLocation() + FVector(0, 0, 100));
			if (AFGRailroadVehicle* Loco = R.GetWorld()->SpawnActorDeferred<AFGRailroadVehicle>(Class, Place, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
			{
				Loco->SetTrackPosition(Stations[0]->GetTrackPosition());
				Loco->FinishSpawning(Place);
				Train = Loco->GetTrain();
			}
		}
		AddControlStorages(R, S);
	}

	FString TimetableText(const AFGTrain* Train)
	{
		FString Out;
		TArray<FTimeTableStop> Stops;
		if (Train && Train->GetTimeTable())
		{
			Train->GetTimeTable()->GetStops(Stops);
		}
		for (const FTimeTableStop& Stop : Stops)
		{
			Out += FString::Printf(TEXT("[%s %.0f s, %d]"), Stop.Station ? *Stop.Station->GetStationName().ToString() : TEXT("none"), Stop.DockingRuleSet.DockForDuration, Stop.DockingRuleSet.LoadFilterDescriptors.Num());
		}
		return Out;
	}

	void AddUndoTimetable(FRun& R)
	{
		TSharedRef<TArray<TWeakObjectPtr<AFGBuildableRailroadStation>>> Stations = MakeShared<TArray<TWeakObjectPtr<AFGBuildableRailroadStation>>>();
		TSharedRef<TWeakObjectPtr<AFGTrain>> Train = MakeShared<TWeakObjectPtr<AFGTrain>>();
		TSharedRef<FString> Before = MakeShared<FString>();
		AddUndoScene(R, [Stations, Train, Before](FRun& Self, FScene& Scene, FCopyState& State)
		{
			BuildUndoTimetable(Self, Scene, State, *Stations, *Train);
			AFGRailroadTimeTable* Table = Train->IsValid() ? (*Train)->NewTimeTable() : nullptr;
			TArray<FTimeTableStop> Stops;
			for (const int32 Which : { 0, 1, 2, 1 })
			{
				FTimeTableStop& Stop = Stops.AddDefaulted_GetRef();
				Stop.Station = (*Stations)[Which].IsValid() ? (*Stations)[Which]->GetStationIdentifier() : nullptr;
				Stop.DockingRuleSet.DockForDuration = 20.0f + Stops.Num();
				Stop.DockingRuleSet.LoadFilterDescriptors.Add(Item(Asset::IronPlateItem));
			}
			Self.Check(Table && Table->SetStops(Stops), FString::Printf(TEXT("a train with a timetable: train %d"), Train->IsValid()));
			*Before = TimetableText(Train->Get());
			Self.Step(TEXT("timetable: ") + *Before);
		}, TEXT("YesButton"), TEXT("Refund to crate"), [Train, Before](FRun& Then, const FSceneRef& S, const FUndoRef& U)
		{
			Then.Steps.Add([Train, Before](FRun& Self)
			{
				const FString Now = TimetableText(Train->Get());
				Self.Check(Train->IsValid() && Now != *Before && !Now.Contains(TEXT("Stop 2")), TEXT("without the station: ") + Now);
				return EStep::Next;
			});
		});
		R.Steps.Add([Train, Before](FRun& Self)
		{
			const FString Now = TimetableText(Train->Get());
			Self.Check(Now == *Before, FString::Printf(TEXT("the timetable is back: %s, want %s"), *Now, **Before));
			return EStep::Next;
		});
	}

	// Items missing: nothing changes and the list says what; with the items in the inventory the same undo works
	void AddUndoMissing(FRun& R)
	{
		AddUndoScene(R, BuildUndoBasic, TEXT("YesButton"), TEXT("Refund to crate"), [](FRun& Then, const FSceneRef& S, const FUndoRef& U)
		{
			TSharedRef<FInventoryStack> Aside = MakeShared<FInventoryStack>();
			// The player's own of the same item, else nothing would be missing
			TSharedRef<int32> Own = MakeShared<int32>(0);
			Then.Steps.Add([S, U, Aside, Own](FRun& Self)
			{
				const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
				if (Self.Check(!Crates.IsEmpty() && Crates[0]->GetInventory()->GetStackFromIndex(0, *Aside) && Aside->HasItems(), TEXT("a stack taken out of the refund's crate")))
				{
					Crates[0]->GetInventory()->RemoveAllFromIndex(0);
					UFGInventoryComponent* Inventory = Cast<AFGCharacterPlayer>(Self.GetPlayer()->GetPawn())->GetInventory();
					*Own = Inventory->GetNumItems(Aside->Item.GetItemClass());
					Inventory->Remove(Aside->Item.GetItemClass(), *Own);
				}
				U->Gone = WorldText(Self, *S);
				return EStep::Next;
			});
			AddUndo(Then, S);
			Then.Steps.Add([S, U, Aside, Own](FRun& Self)
			{
				const FString Want = FString::Printf(TEXT(": %d %s"), Aside->NumItems, *UFGItemDescriptor::GetItemName(Aside->Item.GetItemClass()).ToString());
				Self.Check(S->Message.Contains(TEXT("Items are missing")) && S->Message.Contains(Want), FString::Printf(TEXT("'%s' has '%s'"), *S->Message, *Want));
				CheckSameWorld(Self, U->Gone, WorldText(Self, *S), TEXT("refused"));
				AFGCharacterPlayer* Character = Cast<AFGCharacterPlayer>(Self.GetPlayer()->GetPawn());
				Self.Check(Character->GetInventory()->AddStack(*Aside, true) == Aside->NumItems, TEXT("the stack in the player's inventory"));
				if (*Own > 0)
				{
					Self.Check(Character->GetInventory()->AddStack(FInventoryStack(*Own, Aside->Item.GetItemClass()), true) == *Own, TEXT("the player's own items back"));
				}
				return EStep::Next;
			});
		});
	}

	// A rifle with rounds in its magazine; none: the item without a state, as a new one
	FInventoryStack Rifle(TOptional<int32> Rounds)
	{
		FInventoryItem Item(TSubclassOf<UFGItemDescriptor>(GameClass(TEXT("BP_EquipmentDescriptorRifle"))));
		if (Rounds.IsSet())
		{
			FFGWeaponItemState State;
			State.CurrentAmmoCount = *Rounds;
			State.CurrentAmmunitionClass = GameClass(TEXT("Desc_CartridgeStandard"));
			FFGDynamicStruct Dynamic;
			Dynamic.InitializeAs(State);
			Item.SetItemState(Dynamic);
		}
		FInventoryStack Stack(Item);
		Stack.NumItems = 1;
		return Stack;
	}

	// The rifles in these inventories by their rounds, sorted ("0 7 10 new")
	FString RiflesText(const TArray<const AActor*>& Actors)
	{
		TArray<FString> Out;
		for (const AActor* Actor : Actors)
		{
			for (const FInventoryStack& Stack : Actor ? ContentsOf(Actor) : TArray<FInventoryStack>())
			{
				if (Stack.HasItems() && Stack.Item.GetItemClass() == GameClass(TEXT("BP_EquipmentDescriptorRifle")))
				{
					const FFGDynamicStruct& State = Stack.Item.GetItemState();
					Out.Add(!State.IsValid() ? FString(TEXT("new")) : State.GetStruct() == FFGWeaponItemState::StaticStruct()
						? FString::FromInt(static_cast<const FFGWeaponItemState*>(State.GetStructValueRaw())->CurrentAmmoCount) : FString(TEXT("other")));
				}
			}
		}
		Out.Sort();
		return FString::Join(Out, TEXT(" "));
	}

	// AA-135: weapons come back with the state they have in the refund's crate when the undo runs. Four scenes, each its containers' rifles
	// by rounds, what happens to them in the crate, and what each container must hold afterwards:
	// (1) a full magazine emptied; (2) nothing changed; (3) two rifles of different states, one of them fired; (4) a rifle never fired
	// that got a state, one swapped for the player's own, and a crate that lay in the area
	void AddUndoItemState(FRun& R)
	{
		struct FCase
		{
			const TCHAR* Name;
			// Per container
			TArray<TArray<TOptional<int32>>> Rifles;
			TArray<TOptional<int32>> LooseCrate;
			// Which rifle in the crate (by rounds, -1: a new one) gets which rounds
			TMap<int32, int32> Fired;
			// The rifle with these rounds goes out of the crate, the player holds one with OwnRounds
			TOptional<int32> Taken;
			int32 OwnRounds = 0;
			// All containers and the crate together; the containers one by one when nothing was changed
			const TCHAR* Want;
			TArray<FString> Each;
		};
		const TArray<FCase> Cases = {
			{ TEXT("magazine emptied"), { { 10 } }, {}, { { 10, 0 } }, {}, 0, TEXT("0"), { TEXT("0") } },
			{ TEXT("nothing changed"), { { 10 }, { 3, 7 } }, {}, {}, {}, 0, TEXT("10 3 7"), { TEXT("10"), TEXT("3 7") } },
			{ TEXT("two states, one fired"), { { 10, 4 } }, {}, { { 10, 1 } }, {}, 0, TEXT("1 4"), { TEXT("1 4") } },
			{ TEXT("new one fired, one swapped, a crate"), { { TOptional<int32>() }, { 6 } }, { 9 }, { { -1, 2 }, { 9, 8 } }, 6, 5, TEXT("2 5 8"), {} } };
		for (int32 Number = 0; Number < Cases.Num(); ++Number)
		{
			const TSharedRef<FCase> Case = MakeShared<FCase>(Cases[Number]);
			FSceneRef S = MakeShared<FScene>();
			AddScene(R, S, 4000.0, [Case](FRun& Self, FScene& Scene)
			{
				int32 Slot = 0;
				for (const TArray<TOptional<int32>>& Rifles : Case->Rifles)
				{
					AFGBuildableStorage* Box = SpawnStorage(Self, Scene.Slot(Slot++), 10, 0);
					for (const TOptional<int32>& Rounds : Rifles)
					{
						Self.Check(Box && Box->GetStorageInventory()->AddStack(Rifle(Rounds), true) == 1, FString::Printf(TEXT("%s: a rifle with %d rounds in container %d"), Case->Name, Rounds.Get(-1), Slot));
					}
					Scene.Inside.Add(Box);
				}
				if (!Case->LooseCrate.IsEmpty())
				{
					TArray<FInventoryStack> Stacks;
					for (const TOptional<int32>& Rounds : Case->LooseCrate)
					{
						Stacks.Add(Rifle(Rounds));
					}
					FSpawnInventoryCrateParameters Parameters;
					Parameters.bAllowCrateMerging = false;
					Self.Check(AFGItemPickup_Spawnable::SpawnInventoryCrate(Self.GetWorld(), Stacks, Scene.Slot(Slot) + FVector(0, 0, 100), Parameters) != nullptr, TEXT("a crate with a rifle in the area"));
				}
				for (const FVector& Place : Scene.ControlPlaces())
				{
					Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
				}
			}, Number * 12000.0);
			AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
			R.Steps.Add(WaitSeconds(2.0));
			R.Steps.Add([S, Case](FRun& Self)
			{
				UFGInventoryComponent* Own = PlayerInventory(Self);
				TArray<const AActor*> Crates;
				for (AFGCrate* Crate : NewCrates(Self, *S))
				{
					Crates.Add(Crate);
					UFGInventoryComponent* Inventory = Crate->GetInventory();
					for (int32 Slot = 0; Slot < Inventory->GetSizeLinear(); ++Slot)
					{
						FInventoryStack Stack;
						if (!Inventory->GetStackFromIndex(Slot, Stack) || !Stack.HasItems() || Stack.Item.GetItemClass() != Rifle({}).Item.GetItemClass())
						{
							continue;
						}
						const FFGWeaponItemState* State = Stack.Item.HasState() ? static_cast<const FFGWeaponItemState*>(Stack.Item.GetItemState().GetStructValueRaw()) : nullptr;
						const int32 Rounds = State ? State->CurrentAmmoCount : -1;
						if (Case->Taken.IsSet() && Rounds == *Case->Taken)
						{
							Inventory->RemoveAllFromIndex(Slot);
							Self.Check(Own && Own->AddStack(Rifle(Case->OwnRounds), true) == 1, TEXT("the player holds another rifle instead"));
						}
						else if (const int32* Left = Case->Fired.Find(Rounds))
						{
							Inventory->SetStateOnIndex(Slot, Rifle(*Left).Item.GetItemState());
						}
					}
				}
				Self.Step(FString::Printf(TEXT("%s: rifles in the crates now: %s"), Case->Name, *RiflesText(Crates)));
				return EStep::Next;
			});
			AddUndo(R, S);
			R.Steps.Add(WaitSeconds(2.0));
			R.Steps.Add([S, Case](FRun& Self)
			{
				Self.Check(S->Message.Contains(TEXT(" back. ")) && !S->Message.Contains(TEXT("could not")), FString::Printf(TEXT("%s: '%s'"), Case->Name, *S->Message));
				TArray<const AActor*> Found;
				TArray<FString> Each;
				for (int32 Slot = 0; Slot < Case->Rifles.Num(); ++Slot)
				{
					const AActor* Box = FindActor(Self.GetWorld(), LoadClass<AActor>(nullptr, Asset::Storage), S->Slot(Slot));
					Found.Add(Box);
					Each.Add(RiflesText({ Box }));
				}
				for (TActorIterator<AFGCrate> It(Self.GetWorld()); It; ++It)
				{
					if (IsValid(*It) && S->Area.Contains(It->GetActorLocation()))
					{
						Found.Add(*It);
					}
				}
				Self.Check(RiflesText(Found) == Case->Want && (Case->Each.IsEmpty() || Each == Case->Each), FString::Printf(TEXT("%s: rifles back with rounds '%s' (want '%s'), by container '%s'"),
					Case->Name, *RiflesText(Found), Case->Want, *FString::Join(Each, TEXT("', '"))));
				UFGInventoryComponent* Own = PlayerInventory(Self);
				const int32 Kept = Own ? Own->GetNumItems(Rifle({}).Item.GetItemClass()) : -1;
				Self.Check(Kept == 0, FString::Printf(TEXT("%s: rifles left with the player %d (want 0)"), Case->Name, Kept));
				return EStep::Next;
			});
		}
	}

	// W5 on the undo of DismantleLarge
	void AddUndoLarge(FRun& R)
	{
		AddDismantleLarge(R, [](FRun& Then, const FSceneRef& S, const TSharedRef<TArray<FVector>>& Foundations)
		{
			Then.Steps.Add(WaitCalm(60));
			Then.Steps.Add([](FRun& Self)
			{
				Self.MaxFrameMs = 0.0;
				Self.MaxModMs = 0.0;
				Self.bMeasureFrames = true;
				Self.StepTimeoutSec = 180.0;
				return EStep::Next;
			});
			AddUndo(Then, S);
			Then.Steps.Add(StopMeasuring());
			Then.Steps.Add([S, Foundations](FRun& Self)
			{
				Self.StepTimeoutSec = 60.0;
				Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("longest frame of the mod's part during the undo: %.1f ms (W5: 200); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
				Self.Check(FirstNumber(S->Message) == S->Inside.Num() + Foundations->Num(), FString::Printf(TEXT("result '%s'"), *S->Message));
				int32 Back = 0, Boxes = 0;
				UClass* FoundationClass = GameClass(TEXT("Build_Foundation_8x1_01"));
				for (const FVector& At : *Foundations)
				{
					Back += FindLightweight(Self.GetWorld(), FoundationClass, At) ? 1 : 0;
				}
				for (TActorIterator<AFGBuildableStorage> It(Self.GetWorld()); It; ++It)
				{
					Boxes += !It->GetIsDismantled() && S->Area.Contains(It->GetActorLocation()) && StorageItems(*It) == 10 ? 1 : 0;
				}
				Self.Check(Back == Foundations->Num() && Boxes == S->Inside.Num(), FString::Printf(TEXT("back: %d of %d foundations, %d of %d containers with their items"), Back, Foundations->Num(), Boxes, S->Inside.Num()));
				Self.Check(NewCrates(Self, *S).IsEmpty(), TEXT("the refund's crates are gone"));
				return EStep::Next;
			});
		});
	}

	void AddUndoAfterLoad(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		const FString SaveName = TEXT("AATest_UndoAfterLoad");
		AddDismantleScene(R, S, D);
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		AddCheckGone(R, S, D);
		AddSaveAndLoad(R, SaveName);
		AddEquipTool(R);
		R.Steps.Add([S](FRun& Self) { ListenResults(Self, S); return EStep::Next; });
		TSharedRef<int32> Count = MakeShared<int32>(0);
		R.Steps.Add([Count](FRun& Self) { *Count = ActorCount(Self.GetWorld()) + LightweightCount(Self.GetWorld()); return EStep::Next; });
		AddUndo(R, S);
		R.Steps.Add([S, Count](FRun& Self)
		{
			const int32 Now = ActorCount(Self.GetWorld()) + LightweightCount(Self.GetWorld());
			Self.Check(S->Message.Contains(TEXT("Nothing to undo")) && Now == *Count, FString::Printf(TEXT("after a load: '%s', buildings %d, before %d"), *S->Message, Now, *Count));
			return EStep::Next;
		});
		AddDeleteSave(R, SaveName);
	}

	// AA-078 (1): one building per frame, a save while the job is half done, the save loaded: every item is in a building or a crate
	enum class EJobKind : uint8 { SetRecipe, Clear, Dismantle };

	void AddSaveDuringJob(FRun& R, EJobKind Kind, int32 RequestId)
	{
		static constexpr int32 Count = 25;
		struct FJobState
		{
			TArray<FVector> Places;
			FString ClassPath;
			int32 Before = 0;
			int32 CostEach = 0;
			int32 SaveResult = -1;
			uint64 SentFrame = 0;
			int32 DoneAtSave = 0;
		};
		const TCHAR* Names[] = { TEXT("SetRecipe"), TEXT("ClearInventories"), TEXT("MassDismantle") };
		const FString Name = Names[static_cast<int32>(Kind)];
		const FString SaveName = FString::Printf(TEXT("AATest_SaveDuringJob_%s"), *Name);
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FJobState> J = MakeShared<FJobState>();
		auto Done = [Kind](const AFGBuildable* Building)
		{
			switch (Kind)
			{
			case EJobKind::SetRecipe:
				return Cast<AFGBuildableManufacturer>(Building) && Cast<AFGBuildableManufacturer>(Building)->GetCurrentRecipe() == Recipe(Asset::IronRod);
			case EJobKind::Clear:
				return StorageItems(Building) == 0;
			default:
				return !IsValid(Building) || Building->GetIsDismantled();
			}
		};
		auto ItemsAt = [](UWorld* World, const FJobState& State, int32& OutMissing)
		{
			int32 Sum = 0;
			OutMissing = 0;
			UClass* Class = LoadClass<UObject>(nullptr, *State.ClassPath);
			for (const FVector& At : State.Places)
			{
				const AFGBuildable* Building = FindActor(World, Class, At);
				OutMissing += Building ? 0 : 1;
				for (const FInventoryStack& Stack : Building ? ContentsOf(Building) : TArray<FInventoryStack>())
				{
					Sum += Stack.HasItems() ? Stack.NumItems : 0;
				}
			}
			return Sum;
		};
		AddScene(R, S, 4000.0, [Kind, J](FRun& Self, FScene& Scene)
		{
			MakeAvailable(Self, Asset::IronRod);
			Self.Step(FString::Printf(TEXT("scene at %s"), *Scene.Center.ToCompactString()));
			for (int32 Index = 0; Index < Count; ++Index)
			{
				const FVector At = Scene.Center + FVector(-2800.0 + (Index % 5) * 1400.0, -2800.0 + (Index / 5) * 1400.0, 0.0);
				AFGBuildable* Building = Kind == EJobKind::SetRecipe ? static_cast<AFGBuildable*>(SpawnMachine(Self, Asset::Constructor, At, Asset::IronPlate, 10, 5)) : SpawnStorage(Self, At, 50, 30);
				Scene.Inside.Add(Building);
				if (Building)
				{
					J->Places.Add(Building->GetActorLocation());
					J->ClassPath = Building->GetClass()->GetPathName();
				}
			}
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		}, (static_cast<int32>(Kind) - 1) * 15000.0);
		R.Steps.Add([S, J, Kind, RequestId, Name, ItemsAt](FRun& Self)
		{
			int32 Missing = 0;
			J->Before = ItemsAt(Self.GetWorld(), *J, Missing) + AllCrateItems(Self.GetWorld());
			for (const FItemAmount& Ingredient : UFGRecipe::GetIngredients(Self.GetWorld(), GameClass(TEXT("Recipe_StorageContainerMk1"))))
			{
				J->CostEach += Ingredient.Amount;
			}
			SetBudget(0.0f);
			J->SentFrame = GFrameCounter;
			Self.Step(FString::Printf(TEXT("%s: %d items in the buildings and crates; request %d with a budget of 0 ms"), *Name, J->Before, RequestId));
			UAreaActionsRCO* Rco = UAreaActionsRCO::Of(Self.GetPlayer());
			switch (Kind)
			{
			case EJobKind::SetRecipe:
				Rco->ServerSetRecipe(RequestId, S->Area, Recipe(Asset::IronRod));
				break;
			case EJobKind::Clear:
				Rco->ServerClearInventories(RequestId, S->Area, true);
				break;
			default:
				Rco->ServerDismantle(RequestId, S->Area, EAreaActionsDismantleRefund::All);
				break;
			}
			return EStep::Next;
		});
		R.Steps.Add([S, J, Done, SaveName](FRun& Self)
		{
			const int32 Changed = Algo::CountIf(S->Inside, [&Done](const TWeakObjectPtr<AFGBuildable>& Weak) { return Done(Weak.Get()); });
			if (Changed < Count / 2)
			{
				return EStep::Wait;
			}
			J->DoneAtSave = Changed;
			Self.Step(FString::Printf(TEXT("saving %s with %d of %d buildings done, %llu frames after the request"), *SaveName, Changed, Count, GFrameCounter - J->SentFrame));
			UFGSaveSession::Get(Self.GetWorld())->SaveGame(SaveName, FOnSaveGameComplete::CreateLambda([J](bool bOk, const FText&, void*) { J->SaveResult = bOk ? 1 : 0; }), nullptr);
			return EStep::Next;
		});
		R.Steps.Add([S, J, RequestId](FRun& Self)
		{
			const FAreaActionsResult* Result = S->Results.Find(RequestId);
			if (J->SaveResult < 0 || !Result)
			{
				return EStep::Wait;
			}
			SetBudget(2.0f);
			Self.Check(J->SaveResult == 1, TEXT("saved during the job"));
			Self.Check(J->DoneAtSave < Count, FString::Printf(TEXT("the save came mid-job: %d of %d done"), J->DoneAtSave, Count));
			Self.Check(Result->Code == EAreaActionsResultCode::Ok && Result->Buildings == Count && GFrameCounter - J->SentFrame >= 10,
				FString::Printf(TEXT("job done: code %d, buildings %d, %llu frames (at least 10)"), static_cast<int32>(Result->Code), Result->Buildings, GFrameCounter - J->SentFrame));
			return EStep::Next;
		});
		AddLoad(R, SaveName);
		R.Steps.Add([J, Kind, Name, ItemsAt](FRun& Self)
		{
			int32 Missing = 0;
			const int32 InBuildings = ItemsAt(Self.GetWorld(), *J, Missing);
			const int32 InCrates = AllCrateItems(Self.GetWorld());
			// A building dismantled before the save gave its build cost too
			const int32 Want = J->Before + (Kind == EJobKind::Dismantle ? Missing * J->CostEach : 0);
			Self.Check(InBuildings + InCrates == Want && (Kind == EJobKind::Dismantle ? Missing > 0 && Missing < Count : Missing == 0),
				FString::Printf(TEXT("%s loaded: %d in the buildings + %d in crates = %d, want %d (%d buildings missing, cost %d each)"), *Name, InBuildings, InCrates,
					InBuildings + InCrates, Want, Missing, J->CostEach));
			return EStep::Next;
		});
		AddDeleteSave(R, SaveName);
	}

	// Everything a Copy or Fill may take Item from: the player's inventory, every storage container (the job takes from those in range,
	// scenes of earlier runs hold some too) and the depot
	int32 SourcesHold(const FRun& R, TSubclassOf<UFGItemDescriptor> Item)
	{
		const UFGInventoryComponent* Inventory = PlayerInventory(R);
		int32 Sum = Inventory ? Inventory->GetNumItems(Item) : 0;
		TArray<AFGBuildableStorage*> Storages;
		if (const AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(R.GetWorld()))
		{
			Buildables->GetTypedBuildable<AFGBuildableStorage>(Storages);
		}
		for (AFGBuildableStorage* Storage : Storages)
		{
			Sum += IsValid(Storage) && Storage->GetStorageInventory() ? Storage->GetStorageInventory()->GetNumItems(Item) : 0;
		}
		return Sum + DepotCount(R.GetWorld(), Item);
	}

	// AA-098 (1): Copy (a pattern of 25 foundations) and Fill (one foundation, 29 copies) with build cost, one copy a frame, a save while
	// the job is half done, the save loaded: the items in the cost's sources and the cost of the copies that stand add up to what the
	// sources held before, to the item (each copy is paid in the frame it is built)
	void AddSaveDuringCopy(FRun& R, bool bFill)
	{
		struct FCopySave
		{
			int32 Copies = 0;
			uint64 SentFrame = 0;
			uint64 DoneFrame = 0;
			int32 SaveResult = -1;
			int32 BuiltAtSave = 0;
			AreaActionsBuildings::FItemCounts Before;
		};
		const FString Name = bFill ? TEXT("Fill") : TEXT("Copy");
		const FString SaveName = FString::Printf(TEXT("AATest_SaveDuringJob_%s"), *Name);
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		TSharedRef<FCopySave> J = MakeShared<FCopySave>();
		J->Copies = bFill ? 6 * 5 - 1 : 25;
		AddScene(R, S, 4000.0, [C, bFill](FRun& Self, FScene& Scene)
		{
			C->Base = Ground(Self, Scene.Center);
			for (int32 Index = 0; Index < (bFill ? 1 : 25); ++Index)
			{
				AddLightweight(Self, *C, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"),
					FTransform(C->Base + FVector((Index % 5 - 2) * 800.0, (Index / 5 - 2) * 800.0, 0.0)));
			}
			AddControlStorages(Self, Scene);
			Scene.Inside.Add(Scene.Controls[0]);
			C->Pivot = PlacesCenter(*C);
		}, bFill ? 45000.0 : 30000.0);
		R.Steps.Add([C, J, Name](FRun& Self)
		{
			// Half of the cost in the inventory, the rest and 5 more of each item in the container in range
			const int32 Pieces = C->Pattern.Num();
			const int32 Copies = J->Copies;
			SetCostSources(Self, *C, [Copies, Pieces](int32 Cost) { return Cost / Pieces * Copies / 2; },
				[Copies, Pieces](int32 Cost) { return Cost / Pieces * Copies - Cost / Pieces * Copies / 2 + 5; }, CostNone, CostNone);
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				J->Before.Add(Entry.Key, SourcesHold(Self, Entry.Key));
			}
			Self.Step(FString::Printf(TEXT("%s: %d pattern pieces, %d copies wanted, sources before %s; budget 0 ms"), *Name, Pieces, Copies, *ItemsText(J->Before)));
			SetBudget(0.0f);
			return EStep::Next;
		});
		// AddOpenAction keeps the pointer: a literal, not the local FString's buffer
		AddOpenAction(R, bFill ? TEXT("Fill") : TEXT("Copy"));
		R.Steps.Add([J](FRun& Self)
		{
			J->SentFrame = GFrameCounter;
			return EStep::Next;
		});
		if (bFill)
		{
			AddFillWindow(R, FVector(1, 1, 0), FIntVector(6, 5, 1), FVector2D(0, 0), true);
		}
		else
		{
			AddCopyWindow(R, FVector(100, 0, 0), 0.0, true);
		}
		R.Steps.Add([C, J, SaveName](FRun& Self)
		{
			const int32 Built = LightweightCount(Self.GetWorld()) - C->LightweightsBefore;
			if (Built < J->Copies / 2)
			{
				return EStep::Wait;
			}
			J->BuiltAtSave = Built;
			Self.Step(FString::Printf(TEXT("saving %s with %d of %d copies built, %llu frames after the request"), *SaveName, Built, J->Copies, GFrameCounter - J->SentFrame));
			UFGSaveSession::Get(Self.GetWorld())->SaveGame(SaveName, FOnSaveGameComplete::CreateLambda([J](bool bOk, const FText&, void*) { J->SaveResult = bOk ? 1 : 0; }), nullptr);
			return EStep::Next;
		});
		R.Steps.Add([J](FRun& Self)
		{
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			if (J->SaveResult < 0 || (Server && Server->NumJobs() > 0))
			{
				return EStep::Wait;
			}
			J->DoneFrame = GFrameCounter;
			SetBudget(2.0f);
			return EStep::Next;
		});
		AddResultWindow(R, S);
		R.Steps.Add([S, J, bFill](FRun& Self)
		{
			Self.Check(J->SaveResult == 1, TEXT("saved during the job"));
			Self.Check(J->BuiltAtSave > 0 && J->BuiltAtSave < J->Copies, FString::Printf(TEXT("the save came mid-job: %d of %d copies built"), J->BuiltAtSave, J->Copies));
			const FString Want = bFill ? FString::Printf(TEXT("Filled with %d buildings."), J->Copies) : FString::Printf(TEXT("Copied %d buildings."), J->Copies);
			Self.Check(S->Message.Contains(Want) && J->DoneFrame - J->SentFrame >= 10, FString::Printf(TEXT("job done: '%s' (want '%s'), %llu frames (at least 10)"), *S->Message, *Want,
				J->DoneFrame - J->SentFrame));
			return EStep::Next;
		});
		AddLoad(R, SaveName);
		R.Steps.Add([C, J, Name](FRun& Self)
		{
			const int32 Standing = LightweightCount(Self.GetWorld()) - C->LightweightsBefore;
			const int32 Pieces = FMath::Max(1, C->Pattern.Num());
			Self.Check(Standing > 0 && Standing < J->Copies, FString::Printf(TEXT("%s loaded: %d of %d copies stand"), *Name, Standing, J->Copies));
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				const int32 Hold = SourcesHold(Self, Entry.Key);
				const int32 Paid = Entry.Value / Pieces * Standing;
				Self.Check(Hold + Paid == J->Before.FindRef(Entry.Key), FString::Printf(TEXT("%s loaded: %s in the sources %d + cost of %d standing copies %d = %d, want %d"), *Name,
					*GetNameSafe(Entry.Key), Hold, Standing, Paid, Hold + Paid, J->Before.FindRef(Entry.Key)));
			}
			return EStep::Next;
		});
		AddDeleteSave(R, SaveName);
	}

	// AA-078 (2): a chainsaw with energy stored keeps it in the crate, through "Move to crate" and through MassDismantle
	void AddCrateItemState(FRun& R, bool bDismantle, float Energy, double Side)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [Energy](FRun& Self, FScene& Scene)
		{
			AFGBuildableStorage* Storage = SpawnStorage(Self, Scene.Slot(0), 10, 0);
			if (Storage)
			{
				Storage->GetStorageInventory()->AddStack(StateItem(Energy), true);
			}
			Scene.Inside.Add(Storage);
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		}, Side);
		if (bDismantle)
		{
			AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		}
		else
		{
			AddOpenAction(R, TEXT("ClearInventories"));
			AddPress(R, TEXT("Widget_MessageYesNo"), TEXT("NoButton"));
			AddResultWindow(R, S);
		}
		R.Steps.Add([S, Energy, bDismantle](FRun& Self)
		{
			// The crates packed (AA-093); the chainsaw keeps its state
			const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
			const FCratesSeen Seen = SeeCrates(Crates, Self.GetPlayer()->GetPawn()->GetActorLocation());
			TArray<FInventoryStack> Stacks;
			for (const AFGCrate* Crate : Crates)
			{
				TArray<FInventoryStack> Each;
				Crate->GetInventory()->GetInventoryStacks(Each);
				Stacks.Append(Each);
			}
			const FInventoryStack* Saw = Stacks.FindByPredicate([](const FInventoryStack& Stack) { return Stack.Item.HasState(); });
			Self.Check(Seen.bOneTypeEach && Saw && FMath::IsNearlyEqual(StateEnergy(*Saw), Energy), FString::Printf(TEXT("%s: crates %d (%s), chainsaw energy %.1f (want %.1f)"),
				bDismantle ? TEXT("MassDismantle") : TEXT("Move to crate"), Crates.Num(), *Seen.Text(), Saw ? StateEnergy(*Saw) : -1.0f, Energy));
			return EStep::Next;
		});
	}

	// The same number in both games for the same contents, whatever the order of the stacks
	int32 ContentsHash(const TArray<FInventoryStack>& Stacks, int32& OutStacks, int32& OutItems)
	{
		uint32 Hash = 0;
		OutStacks = OutItems = 0;
		for (const FInventoryStack& Stack : Stacks)
		{
			if (Stack.HasItems())
			{
				++OutStacks;
				OutItems += Stack.NumItems;
				Hash += FCrc::StrCrc32(*Stack.Item.GetItemClass()->GetPathName()) * static_cast<uint32>(Stack.NumItems);
			}
		}
		return static_cast<int32>(Hash & 0x7FFFFF);
	}

	// AA-085 point 3, two games: the client's player opens the largest of the new crates as a player does: stands by it, looks at it,
	// presses the use key. A crate's contents go only to a player who has it open: they must arrive within 10 s without a frame over
	// 200 ms, and the host compares what the client saw (stacks, items, a hash of kinds and amounts) with what the crate holds
	void AddOpenLargestCrate(FRun& R, const FSceneRef& S)
	{
		struct FOpen
		{
			TWeakObjectPtr<AFGCrate> Crate;
			int32 Stacks = 0, Items = 0, Hash = 0;
			double Pressed = 0.0;
		};
		TSharedRef<FOpen> O = MakeShared<FOpen>();
		Mark(R, ESide::Host);
		R.Steps.Add([S, O](FRun& Self)
		{
			TArray<FInventoryStack> Stacks;
			for (AFGCrate* Crate : NewCrates(Self, *S))
			{
				TArray<FInventoryStack> Each;
				Crate->GetInventory()->GetInventoryStacks(Each);
				if (Each.Num() > Stacks.Num())
				{
					Stacks = Each;
					O->Crate = Crate;
				}
			}
			AFGCharacterPlayer* Character = GetCharacter(Self);
			if (!Self.Check(O->Crate.IsValid() && Character, TEXT("largest crate found")))
			{
				return EStep::Next;
			}
			O->Hash = ContentsHash(Stacks, O->Stacks, O->Items);
			const FVector At = O->Crate->GetActorLocation();
			// The player goes 2 m from the crate, on the side of the place it stood at
			const FVector Spot = At + (Self.Origin - At).GetSafeNormal2D() * 200.0 + FVector(0, 0, Self.Origin.Z - At.Z);
			Character->TeleportTo(Spot, (At - Spot).Rotation());
			Self.Step(FString::Printf(TEXT("largest crate %s at %s: %d stacks, %d items, hash %d; the player goes to %s"), *O->Crate->GetName(), *At.ToCompactString(),
				O->Stacks, O->Items, O->Hash, *Spot.ToCompactString()));
			Send(Self, MsgCrateStacks, O->Stacks);
			Send(Self, MsgCrateItems, O->Items);
			Send(Self, MsgCrateHash, O->Hash);
			Send(Self, MsgCrateX, FMath::RoundToInt32(At.X));
			Send(Self, MsgCrateY, FMath::RoundToInt32(At.Y));
			Send(Self, MsgCrateZ, FMath::RoundToInt32(At.Z));
			return EStep::Next;
		});
		Mark(R, ESide::Client);
		R.Steps.Add([O](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			if (!Self.Shared.Contains(MsgCrateZ) || !Character)
			{
				return EStep::Wait;
			}
			const FVector At(Self.Shared.FindRef(MsgCrateX), Self.Shared.FindRef(MsgCrateY), Self.Shared.FindRef(MsgCrateZ));
			if (!O->Crate.IsValid())
			{
				for (TActorIterator<AFGCrate> It(Self.GetWorld()); It; ++It)
				{
					if (IsValid(*It) && FVector::Dist(It->GetActorLocation(), At) < 100.0)
					{
						O->Crate = *It;
					}
				}
			}
			// Looking at the crate from where the host put the player, until the game offers the crate for use
			if (!O->Crate.IsValid() || FVector::Dist(Character->GetActorLocation(), At) > 500.0)
			{
				return EStep::Wait;
			}
			LookAt(Self, O->Crate->GetActorLocation());
			if (Character->GetBestUsableActor() != O->Crate.Get())
			{
				return EStep::Wait;
			}
			TArray<FInventoryStack> Before;
			O->Crate->GetInventory()->GetInventoryStacks(Before);
			int32 Stacks = 0, Items = 0;
			ContentsHash(Before, Stacks, Items);
			Self.Check(true, FString::Printf(TEXT("the crate %s is the one to use; closed, this game sees %d stacks of it; use key down"), *O->Crate->GetName(), Stacks));
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			O->Pressed = Self.Now();
			FViewport* Viewport = GEngine && GEngine->GameViewport ? GEngine->GameViewport->Viewport : nullptr;
			Self.GetPlayer()->InputKey(FInputKeyEventArgs(Viewport, FInputDeviceId::CreateFromInternalId(0), EKeys::E, IE_Pressed));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([O](FRun& Self)
		{
			FViewport* Viewport = GEngine && GEngine->GameViewport ? GEngine->GameViewport->Viewport : nullptr;
			Self.GetPlayer()->InputKey(FInputKeyEventArgs(Viewport, FInputDeviceId::CreateFromInternalId(0), EKeys::E, IE_Released));
			return EStep::Next;
		});
		R.Steps.Add([O](FRun& Self)
		{
			TArray<FInventoryStack> Seen;
			if (O->Crate.IsValid())
			{
				O->Crate->GetInventory()->GetInventoryStacks(Seen);
			}
			int32 Stacks = 0, Items = 0;
			const int32 Hash = ContentsHash(Seen, Stacks, Items);
			const double Waited = Self.Now() - O->Pressed;
			// The game's interact window, wherever its HUD puts it
			const UFGInteractWidget* Window = nullptr;
			for (TObjectIterator<UFGInteractWidget> It; It; ++It)
			{
				if (IsValid(*It) && It->GetWorld() == Self.GetWorld() && It->GetCachedWidget().IsValid())
				{
					Window = *It;
				}
			}
			if ((Stacks < Self.Shared.FindRef(MsgCrateStacks) || !Window) && Waited < 10.0)
			{
				return EStep::Wait;
			}
			Self.bMeasureFrames = false;
			Self.Check(Window != nullptr, FString::Printf(TEXT("the crate's window is open: %s"), Window ? *Window->GetClass()->GetName() : TEXT("none")));
			Self.Check(Stacks > 0 && Waited < 10.0, FString::Printf(TEXT("the crate's contents arrived %.2f s after the key: %d stacks, %d items"), Waited, Stacks, Items));
			Send(Self, MsgSeenStacks, Stacks);
			Send(Self, MsgSeenItems, Items);
			Send(Self, MsgSeenHash, Hash);
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(Self.MaxFrameMs <= 200.0, FString::Printf(TEXT("longest frame while the crate opened: %.1f ms (200)"), Self.MaxFrameMs));
			return EStep::Next;
		});
		Mark(R, ESide::Host);
		R.Steps.Add([O](FRun& Self)
		{
			if (!Self.Shared.Contains(MsgSeenHash))
			{
				return EStep::Wait;
			}
			const int32 Stacks = Self.Shared.FindRef(MsgSeenStacks), Items = Self.Shared.FindRef(MsgSeenItems), Hash = Self.Shared.FindRef(MsgSeenHash);
			Self.Check(Stacks == O->Stacks && Items == O->Items && Hash == O->Hash, FString::Printf(TEXT("the client saw %d stacks, %d items, hash %d; the crate holds %d stacks, %d items, hash %d"),
				Stacks, Items, Hash, O->Stacks, O->Items, O->Hash));
			return EStep::Next;
		});
		Mark(R, ActSide(R));
	}

	// AA-085 (1): more stacks than one crate takes: crates of 200 stacks, the last one partly filled, every item there
	void AddCrateSplit(FRun& R, bool bDismantle, double Side)
	{
		constexpr int32 Containers = 10;
		struct FSplit
		{
			FCounts Taken;
		};
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FSplit> P = MakeShared<FSplit>();
		AddScene(R, S, 4000.0, [P, bDismantle](FRun& Self, FScene& Scene)
		{
			const TSubclassOf<UFGItemDescriptor> Plate = Item(Asset::IronPlateItem);
			const int32 PlateStack = UFGItemDescriptor::GetStackSize(Plate);
			for (int32 Index = 0; Index < Containers; ++Index)
			{
				AFGBuildableStorage* Storage = SpawnStorage(Self, Scene.Slot(Index), 0, 0);
				if (Storage && !Self.bClient)
				{
					UFGInventoryComponent* Inventory = Storage->GetStorageInventory();
					P->Taken.FindOrAdd(Plate) += Inventory->AddStack(FInventoryStack(Inventory->GetSizeLinear() * PlateStack, Plate), true);
					if (bDismantle)
					{
						TArray<FInventoryStack> Cost;
						IFGDismantleInterface::Execute_GetDismantleRefund(Storage, Cost, false);
						FCounts Refund;
						AddSolids(Refund, Cost);
						for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Refund)
						{
							// The refund holds the contents again: only the build cost is extra
							P->Taken.FindOrAdd(Entry.Key) += Entry.Key == Plate ? Entry.Value - Inventory->GetNumItems(Plate) : Entry.Value;
						}
					}
				}
				Scene.Inside.Add(Storage);
			}
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		}, Side);
		if (bDismantle)
		{
			AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		}
		else
		{
			AddOpenAction(R, TEXT("ClearInventories"));
			AddPress(R, TEXT("Widget_MessageYesNo"), TEXT("NoButton"));
			AddResultWindow(R, S);
		}
		AddChecks(R, [S, P, bDismantle](FRun& Self)
		{
			const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
			if (Self.bClient)
			{
				// What the crates hold the client's game learns when it opens one (AddOpenLargestCrate)
				const FString Want = FString::Printf(TEXT("The items are in %d crates next to you."), Crates.Num());
				Self.Check(Crates.Num() > 1 && (!Self.Acts() || S->Message.Contains(Want)), FString::Printf(TEXT("new crates here %d; result '%s' has '%s'"), Crates.Num(), *S->Message, *Want));
				return EStep::Next;
			}
			FCounts InCrates;
			int32 Full = 0;
			int32 Stacks = 0;
			for (const AFGCrate* Crate : Crates)
			{
				TArray<FInventoryStack> Each;
				Crate->GetInventory()->GetInventoryStacks(Each);
				AddSolids(InCrates, Each);
				Full += Each.Num() == 200 ? 1 : 0;
				Self.Check(Each.Num() <= 200 && Crate->GetInventory()->GetSizeLinear() == Each.Num(), FString::Printf(TEXT("crate %s: %d stacks in %d slots (at most 200)"),
					*Crate->GetName(), Each.Num(), Crate->GetInventory()->GetSizeLinear()));
			}
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : P->Taken)
			{
				Stacks += FMath::DivideAndRoundUp(Entry.Value, UFGItemDescriptor::GetStackSize(Entry.Key));
			}
			// Packed (AA-093): as many crates as first-fit-decreasing needs, each type in one crate unless it has more than 200 stacks
			const int32 WantCrates = PackedCrates(P->Taken);
			const FCratesSeen Seen = SeeCrates(Crates, Self.ActingPlace());
			Self.Check(Crates.Num() == WantCrates && Seen.bOneTypeEach && SameCounts(InCrates, P->Taken),
				FString::Printf(TEXT("%s: %d crates (want %d, %d full, %s) for %d stacks; in them %s, taken %s"), bDismantle ? TEXT("MassDismantle") : TEXT("Move to crate"),
					Crates.Num(), WantCrates, Full, *Seen.Text(), Stacks, *ItemsText(InCrates), *ItemsText(P->Taken)));
			const FString Want = FString::Printf(TEXT("The items are in %d crates next to you."), Crates.Num());
			Self.Check(!Self.Acts() || S->Message.Contains(Want), FString::Printf(TEXT("result '%s' has '%s'"), *S->Message, *Want));
			return EStep::Next;
		});
		if (R.bMp)
		{
			AddOpenLargestCrate(R, S);
		}
	}

	// AA-085 (2): only fluids taken: no word of a crate; no room next to the player: the crate stands by the building and the message says
	// so; no crate at all: the items are named lost and an Error line is written
	void AddCrateMessages(FRun& R)
	{
		{
			FSceneRef S = MakeShared<FScene>();
			AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
			{
				AFGBuildableManufacturer* Constructor = SpawnMachine(Self, Asset::Constructor, Scene.Slot(0), Asset::IronPlate, 0, 0);
				Self.Check(AddWater(Constructor) == 2000, TEXT("2 m³ of water in the Constructor"));
				Scene.Inside.Add(Constructor);
				for (const FVector& Place : Scene.ControlPlaces())
				{
					Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
				}
			});
			AddOpenAction(R, TEXT("ClearInventories"));
			AddPress(R, TEXT("Widget_MessageYesNo"), TEXT("NoButton"));
			AddResultWindow(R, S);
			R.Steps.Add([S](FRun& Self)
			{
				Self.Check(NewCrates(Self, *S).IsEmpty() && !S->Message.Contains(TEXT("crate")) && S->Message.Contains(TEXT("2 m³ of fluids were deleted")),
					FString::Printf(TEXT("fluids only: new crates %d, message '%s'"), NewCrates(Self, *S).Num(), *S->Message));
				return EStep::Next;
			});
		}
		for (const int32 Mode : { 1, 2 })
		{
			FSceneRef S = MakeShared<FScene>();
			TSharedRef<int32> Errors = MakeShared<int32>(0);
			TSharedRef<TUniquePtr<FErrorCounter>> Counter = MakeShared<TUniquePtr<FErrorCounter>>();
			AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
			{
				Scene.Inside.Add(SpawnStorage(Self, Scene.Slot(0), 20, 0));
				for (const FVector& Place : Scene.ControlPlaces())
				{
					Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
				}
			}, Mode * 12000.0);
			R.Steps.Add([Mode, Counter](FRun& Self)
			{
				AreaActionsJobs::SetCratesFailForTest(Mode);
				*Counter = MakeUnique<FErrorCounter>();
				return EStep::Next;
			});
			AddOpenAction(R, TEXT("ClearInventories"));
			AddPress(R, TEXT("Widget_MessageYesNo"), TEXT("NoButton"));
			AddResultWindow(R, S);
			R.Steps.Add([S, Mode, Counter](FRun& Self)
			{
				AreaActionsJobs::SetCratesFailForTest(0);
				const int32 ErrorLines = (*Counter)->Errors;
				Counter->Reset();
				const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
				if (Mode == 1)
				{
					const FVector Storage = S->Slot(0);
					const double Distance = Crates.Num() == 1 ? FVector::Dist2D(Crates[0]->GetActorLocation(), Storage) : -1.0;
					Self.Check(Crates.Num() == 1 && Distance >= 0.0 && Distance < 1500.0 && Crates[0]->GetInventory()->GetNumItems(nullptr) == 20,
						FString::Printf(TEXT("no room at the player: crates %d, %.0f cm from the container"), Crates.Num(), Distance));
					const TCHAR* Want = TEXT("The items are in 1 crate; 1 could not be placed next to you and stands by the buildings.");
					Self.Check(S->Message.Contains(Want) && ErrorLines == 0, FString::Printf(TEXT("result '%s' has '%s'; error lines %d"), *S->Message, Want, ErrorLines));
				}
				else
				{
					const TCHAR* Want = TEXT("20 items were lost: no crate could be placed.");
					Self.Check(Crates.IsEmpty() && S->Message.Contains(Want) && !S->Message.Contains(TEXT("next to you")) && ErrorLines == 1,
						FString::Printf(TEXT("no crate: crates %d, result '%s' has '%s', error lines %d (want 1)"), Crates.Num(), *S->Message, Want, ErrorLines));
				}
				return EStep::Next;
			});
		}
	}

	// A window of the tool closed with its X
	void AddCloseWithX(FRun& R, const TCHAR* Name)
	{
		AddOnWindow(R, Name, [Name](FRun& Self, UUserWidget* Window)
		{
			Self.Check(CloseWithX(Self, Window), FString::Printf(TEXT("%s closed with X"), Name));
		});
	}

	// AA-089 point 1, two games: a Copy preview of 10 buildings stays open for 5 s; the other game counts the holograms and preview actors
	// it has all the time (Watch), which must be none
	void AddPreviewHold(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		AddCopyPreview(R, C);
		R.Steps.Add(WaitSeconds(5.0));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AAreaActionsPreview::LiveGhosts == 10 && PreviewHolograms(Self) == 8, FString::Printf(TEXT("after 5 s: ghosts %d (want 10), holograms %d (want 8)"),
				AAreaActionsPreview::LiveGhosts, PreviewHolograms(Self)));
			return EStep::Next;
		});
		AddCloseWithX(R, TEXT("Widget_Copy"));
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AAreaActionsPreview::LiveGhosts == 0 && PreviewHolograms(Self) == 0 && !ActiveAction(Self), FString::Printf(TEXT("after Cancel: ghosts %d, holograms %d, action %s"),
				AAreaActionsPreview::LiveGhosts, PreviewHolograms(Self), *GetNameSafe(ActiveAction(Self))));
			return EStep::Next;
		});
	}

	// AA-087: the preview draws the belts and the lift where the copy will have them, the belt that leads out of the area is not in it. A
	// client works out by itself which belts are joined to what: the game does not send it
	void AddPreviewBelts(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBelts);
		AddBoth(R, [C](FRun& Self) { C->Delta = FVector(9000, 0, 0); C->Yaw = 0.0; return EStep::Next; });
		AddOpenAction(R, TEXT("Copy"));
		AddCopyWindow(R, FVector(90, 0, 0), 0.0, false, TEXT("PreviewButton"));
		R.Steps.Add(WaitPreview());
		R.Steps.Add([C](FRun& Self)
		{
			TArray<FVector> Drawn;
			for (TActorIterator<AAreaActionsPreview> It(Self.GetWorld()); It; ++It)
			{
				TInlineComponentArray<UInstancedStaticMeshComponent*> Meshes(*It);
				for (const UInstancedStaticMeshComponent* Mesh : Meshes)
				{
					for (int32 Each = 0; Each < Mesh->GetInstanceCount(); ++Each)
					{
						FTransform At;
						Mesh->GetInstanceTransform(Each, At, true);
						Drawn.Add(At.GetLocation());
					}
				}
			}
			int32 Shown = 0, Want = 0, Out = 0;
			for (const FPiece& Piece : C->Pattern)
			{
				if (Piece.Class->IsChildOf<AFGBuildableConveyorBase>())
				{
					const FVector At = Expected(*C, Piece).GetLocation();
					const bool bDrawn = Drawn.ContainsByPredicate([&At](const FVector& Each) { return FVector::Dist(Each, At) < 200.0; });
					Want += Piece.bIgnored ? 0 : 1;
					Shown += bDrawn && !Piece.bIgnored ? 1 : 0;
					Out += bDrawn && Piece.bIgnored ? 1 : 0;
				}
			}
			Self.Check(AAreaActionsPreview::LiveGhosts == 16, FString::Printf(TEXT("ghosts %d (want 16)"), AAreaActionsPreview::LiveGhosts));
			Self.Check(Want == 4 && Shown == 4 && Out == 0, FString::Printf(TEXT("belts and lifts drawn: %d of %d (want 4), belts leading out %d (want 0), %d meshes"), Shown, Want, Out, Drawn.Num()));
			CheckNothingBuilt(Self, *C, TEXT("preview"));
			return EStep::Next;
		});
		AddCloseWithX(R, TEXT("Widget_Copy"));
	}

	// AA-089 point 2: a Fill preview with 300 of the game's holograms (the most a preview makes): none of their sound components plays
	void AddPreviewSound(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildSingle);
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(31, 10, 1), FVector2D(0, 0), false, TEXT("PreviewButton"));
		R.Steps.Add(WaitPreview());
		// The sounds get their time to start
		R.Steps.Add(WaitSeconds(3.0));
		R.Steps.Add([](FRun& Self)
		{
			int32 Holograms = 0, Sounds = 0, Playing = 0, Loops = 0;
			for (TActorIterator<AFGHologram> It(Self.GetWorld()); It; ++It)
			{
				if (!It->GetOwner() || !It->GetOwner()->IsA<AAreaActionsPreview>())
				{
					continue;
				}
				++Holograms;
				TInlineComponentArray<UAkComponent*> Components(*It);
				for (const UAkComponent* Sound : Components)
				{
					++Sounds;
					Playing += Sound->IsPlaying() ? 1 : 0;
				}
				const FObjectPropertyBase* Loop = FindFProperty<FObjectPropertyBase>(AFGHologram::StaticClass(), TEXT("mLoopSound"));
				Loops += Loop && Loop->GetObjectPropertyValue_InContainer(*It) ? 1 : 0;
			}
			Self.Check(Holograms == 300 && AAreaActionsPreview::LiveGhosts == 309, FString::Printf(TEXT("preview: %d holograms (want 300), %d ghosts (want 309)"), Holograms, AAreaActionsPreview::LiveGhosts));
			Self.Check(Playing == 0, FString::Printf(TEXT("sound components on the preview's holograms: %d, playing %d (want 0); holograms with a loop sound set %d"), Sounds, Playing, Loops));
			return EStep::Next;
		});
		AddCloseWithX(R, TEXT("Widget_Fill"));
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AAreaActionsPreview::LiveGhosts == 0 && PreviewHolograms(Self) == 0, FString::Printf(TEXT("after Cancel: ghosts %d, holograms %d"), AAreaActionsPreview::LiveGhosts, PreviewHolograms(Self)));
			return EStep::Next;
		});
	}

	// AA-040 point 5: the client's game ends here: its result line, the report of this section to the host, then the game closes, which
	// is the disconnect. The host waits until the client's player is gone and 2 s more; by then it must not have had a window, an indicator,
	// an action actor or a ghost of the client's. From here on the host's own player is the one who acts.
	void AddClientLeaves(FRun& R, const TCHAR* While)
	{
		Mark(R, ESide::Client);
		R.Steps.Add([While](FRun& Self)
		{
			Self.Check(true, FString::Printf(TEXT("the client's game leaves %s"), While));
			// This step and its section's report stay, the rest of the list goes
			Self.Steps.SetNum(Self.Index + 2, EAllowShrinking::No);
			return EStep::Next;
		});
		Mark(R, ESide::Host);
		R.Steps.Add([](FRun& Self)
		{
			if (Self.Peer.IsValid())
			{
				return EStep::Wait;
			}
			Self.bPeerLeft = true;
			Self.Step(TEXT("the client's player is gone"));
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(2.0));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(Self.MaxWindows == 0 && Self.MaxIndicators == 0 && Self.MaxActions == 0 && Self.MaxGhosts == 0, FString::Printf(
				TEXT("until 2 s after the client left: here at most mod windows %d, tool indicators %d, action actors %d, ghosts %d (want 0)"),
				Self.MaxWindows, Self.MaxIndicators, Self.MaxActions, Self.MaxGhosts));
			Self.bPeerActs = false;
			return EStep::Next;
		});
		R.bBuildAfterLeave = true;
	}

	// The host goes on for 10 s and its own player runs an action: the server's jobs are alive. A dedicated server has no player of
	// its own: it goes on for 10 s with no job left
	void AddHostGoesOn(FRun& R)
	{
		R.Steps.Add(WaitSeconds(10.0));
		if (R.bDedicated)
		{
			R.Steps.Add([](FRun& Self)
			{
				const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
				Self.Check(Server && Server->NumJobs() == 0, FString::Printf(TEXT("the dedicated server went on 10 s after the client left: jobs %d"), Server ? Server->NumJobs() : -1));
				return EStep::Next;
			});
			return;
		}
		AddSetStation(R, 12000.0);
	}

	// AA-145: a big selection being dismantled, and its player dies, leaves the game or gets into a vehicle in the middle
	enum class EStop : uint8 { Death, Leave, Vehicle };

	struct FStopState
	{
		struct FItem { TWeakObjectPtr<AFGBuildable> Actor; int32 Piece = INDEX_NONE; FCounts Refund; };
		FCopyState Pieces, Others;
		TArray<FItem> Items;
		FAreaActionsArea OtherArea;
		FCounts Before;
		TWeakObjectPtr<AFGCharacterPlayer> Character;
		TWeakObjectPtr<AFGWheeledVehicle> Truck;
		int32 Left = 0, OtherLeft = 0;
		double Since = 0.0;

		bool Stands(const FRun& R, const FItem& Each) const
		{
			return Each.Piece != INDEX_NONE ? FindLightweight(R.GetWorld(), Pieces.Pattern[Each.Piece].Class, Pieces.Pattern[Each.Piece].Transform.GetLocation()) != nullptr
				: Each.Actor.IsValid() && !Each.Actor->GetIsDismantled();
		}
		int32 CountLeft(const FRun& R) const { return Algo::CountIf(Items, [this, &R](const FItem& Each) { return Stands(R, Each); }); }
		int32 CountOthers(const FRun& R) const
		{
			TArray<AreaActionsBuildings::FSnapshot> Found;
			AreaActionsBuildings::CollectAll(R.GetWorld(), OtherArea, Found);
			return Found.Num();
		}
	};

	// Everybody's inventory, a player's who has left too, and every crate
	FCounts ItemsEverywhere(const FRun& R)
	{
		FCounts Out;
		TArray<FInventoryStack> Stacks;
		for (TActorIterator<AFGCharacterPlayer> It(R.GetWorld()); It; ++It)
		{
			if (IsValid(*It) && It->GetInventory())
			{
				Stacks.Reset();
				It->GetInventory()->GetInventoryStacks(Stacks);
				AddSolids(Out, Stacks);
			}
		}
		for (TActorIterator<AFGCrate> It(R.GetWorld()); It; ++It)
		{
			if (IsValid(*It) && It->GetInventory())
			{
				Stacks.Reset();
				It->GetInventory()->GetInventoryStacks(Stacks);
				AddSolids(Out, Stacks);
			}
		}
		return Out;
	}

	void AddSelectAll(FRun& R, TFunction<int32(FRun&)> Want, const TCHAR* What)
	{
		AddOpenAction(R, TEXT("SelectDismantle"));
		R.Steps.Add([Want, What, Since = MakeShared<double>(0.0)](FRun& Self)
		{
			*Since = *Since > 0.0 ? *Since : Self.Now();
			const int32 Selected = UAreaActionSelectDismantle::GetSelected(UAreaActionSelectDismantle::GetState(GetCharacter(Self)));
			if (Selected < Want(Self) && Self.Now() - *Since < 60.0)
			{
				return EStep::Wait;
			}
			Self.Check(Selected == Want(Self), FString::Printf(TEXT("%s: %d (want %d)"), What, Selected, Want(Self)));
			return EStep::Next;
		});
	}

	void AddSelectDismantleStop(FRun& R, EStop Stop)
	{
		static constexpr int32 Storages = 40;
		// A client's game takes 2 s and more to leave: both players' dismantling has to last longer
		const int32 Foundations = Stop == EStop::Leave ? 3000 : 600, OtherFoundations = Stop == EStop::Leave ? 1500 : 300;
		const FSceneRef S = MakeShared<FScene>();
		const TSharedRef<FStopState> T = MakeShared<FStopState>();
		R.StepTimeoutSec = 120.0;
		AddScene(R, S, 4000.0, [T, Foundations](FRun& Self, FScene& Scene)
		{
			T->Pieces.Base = Ground(Self, Scene.Center);
			for (int32 Index = 0; Index < Storages; ++Index)
			{
				Scene.Inside.Add(SpawnStorage(Self, T->Pieces.Base + FVector(Index % 8 * 900.0 - 3200.0, Index / 8 * 1500.0 - 3000.0, 100.0), 7, 0));
			}
			for (int32 Index = 0; Index < Foundations; ++Index)
			{
				AddLightweight(Self, T->Pieces, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"),
					FTransform(T->Pieces.Base + FVector((Index % 10) * 800.0 - 3600.0, (Index / 10 % 10) * 800.0 - 3600.0, 1500.0 + Index / 100 * 40.0)));
			}
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		});
		R.Steps.Add(WaitCalm(60));
		// The other player's own dismantling, elsewhere. The client's list of steps is the same with a dedicated server, which has no such
		// player and passes these steps by
		const bool bOther = R.bMp && Stop != EStop::Death;
		AddHost(R, [S, T, Stop, bOther, Foundations, OtherFoundations](FRun& Self)
		{
			for (const TWeakObjectPtr<AFGBuildable>& Each : S->Inside)
			{
				TArray<FInventoryStack> Refund;
				IFGDismantleInterface::Execute_GetDismantleRefund(Each.Get(), Refund, false);
				AddSolids(T->Items.Add_GetRef({ Each }).Refund, Refund);
			}
			for (int32 Index = 0; Index < T->Pieces.Pattern.Num(); ++Index)
			{
				const FPiece& Piece = T->Pieces.Pattern[Index];
				const FRuntimeBuildableInstanceData* Data = FindLightweight(Self.GetWorld(), Piece.Class, Piece.Transform.GetLocation());
				TArray<FInventoryStack> Refund;
				if (Data)
				{
					Piece.Class->GetDefaultObject<AFGBuildable>()->GetLightweightBuildableDismantleRefundReturns(Self.GetWorld(), Data->BuiltWithRecipe, Data->TypeSpecificData, Refund);
				}
				AddSolids(T->Items.Add_GetRef({ nullptr, Index }).Refund, Refund);
			}
			if (bOther && !Self.bDedicated)
			{
				const FVector At = T->Pieces.Base + FVector(0, 14000, 1500);
				for (int32 Index = 0; Index < OtherFoundations; ++Index)
				{
					AddLightweight(Self, T->Others, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"),
						FTransform(At + FVector((Index % 10) * 800.0 - 3600.0, (Index / 10 % 10) * 800.0 - 3600.0, Index / 100 * 40.0)));
				}
				T->OtherArea = S->Area;
				for (FVector2D& Corner : T->OtherArea.Polygon)
				{
					Corner.Y += 14000.0;
				}
				Self.Check(T->CountOthers(Self) == OtherFoundations, FString::Printf(TEXT("the other player's buildings: %d"), T->CountOthers(Self)));
			}
			if (Stop == EStop::Vehicle)
			{
				UClass* Class = GameClass(TEXT("BP_Truck"));
				FActorSpawnParameters Parameters;
				Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
				T->Truck = Class ? Self.GetWorld()->SpawnActor<AFGWheeledVehicle>(Class, FTransform(Self.ActingPlace() + FVector(0, -1800, 300)), Parameters) : nullptr;
				Self.Check(T->Truck.IsValid(), TEXT("a truck"));
			}
			// No room for the refund, and the player's setting is that crates do not merge: the slices turn it on and off again
			AFGCharacterPlayer* Character = GetCharacter(Self);
			T->Character = Character;
			Character->Server_UpdateClientSettings_Implementation(Character->GetFlySpeedMultiplier(), Character->GetDismantleCratePlacementMode(), false);
			UClass* Filler = LoadClass<UFGItemDescriptor>(nullptr, TEXT("/Game/FactoryGame/Resource/Parts/Silica/Desc_Silica.Desc_Silica_C"));
			while (Filler && Character->GetInventory()->AddStack(FInventoryStack(UFGItemDescriptor::GetStackSize(Filler), Filler), true) > 0)
			{
			}
			T->Before = ItemsEverywhere(Self);
			// One call of the game's a frame: time to step in
			SetBudget(0.0f);
			Self.Check(T->CountLeft(Self) == Foundations + Storages, FString::Printf(TEXT("%d buildings to dismantle"), T->CountLeft(Self)));
			return EStep::Next;
		});
		AddSelectAll(R, [Foundations](FRun&) { return Foundations + Storages; }, TEXT("selected"));
		R.Steps.Add(WaitSeconds(1.0));
		R.Steps.Add([](FRun& Self)
		{
			MouseButton(Self, IE_Pressed);
			return EStep::Next;
		});
		if (bOther)
		{
			AddHost(R, [](FRun& Self)
			{
				if (AFGCharacterPlayer* Own = Self.bDedicated ? nullptr : Cast<AFGCharacterPlayer>(Self.GetLocalPlayer()->GetPawn()); Own && !UAreaActionSelectDismantle::GetState(Own))
				{
					Own->HotKeyDismantle();
				}
				return EStep::Next;
			});
		}
		AddHost(R, [T, Stop, Foundations](FRun& Self)
		{
			const int32 Left = T->CountLeft(Self);
			if (Left > Foundations + Storages - 24)
			{
				return EStep::Wait;
			}
			Self.Check(Left > 300, FString::Printf(TEXT("the server is at it: %d of %d left"), Left, T->Items.Num()));
			AFGCharacterPlayer* Character = T->Character.Get();
			if (Stop == EStop::Death)
			{
				Character->GetHealthComponent()->Kill();
				Self.Check(!Character->IsAliveAndWell(), TEXT("the player is dead"));
			}
			else if (Stop == EStop::Vehicle)
			{
				const bool bIn = T->Truck.IsValid() && T->Truck->DriverEnter(Character);
				Self.Check(bIn && T->Truck->GetDriver() == Character, TEXT("the player sits in the truck"));
			}
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			MouseButton(Self, IE_Released);
			return EStep::Next;
		});
		if (bOther)
		{
			// As the game's own dismantling asks the server, with the host's Build Gun
			AddHost(R, [T](FRun& Self)
			{
				if (Self.bDedicated)
				{
					return EStep::Next;
				}
				UFGBuildGunStateDismantle* State = UAreaActionSelectDismantle::GetState(Cast<AFGCharacterPlayer>(Self.GetLocalPlayer()->GetPawn()));
				if (!Self.Check(State != nullptr, TEXT("the other player's Build Gun is in the dismantle mode")))
				{
					return EStep::Next;
				}
				TArray<AreaActionsBuildings::FSnapshot> Found;
				AreaActionsBuildings::CollectAll(Self.GetWorld(), T->OtherArea, Found);
				TArray<FDismantleLightweightBundle> Bundles;
				for (const AreaActionsBuildings::FSnapshot& Each : Found)
				{
					if (Bundles.IsEmpty() || Bundles.Last().BuildableClass != Each.Class)
					{
						Bundles.Emplace(Each.Class);
					}
					Bundles.Last().RemovalIndices.Add(Each.LightweightIndex);
				}
				UAreaActionSelectDismantle::DismantleForTest(State, Bundles);
				return EStep::Next;
			});
		}
		if (Stop == EStop::Leave)
		{
			AddClientLeaves(R, TEXT("in the middle of its dismantling"));
		}
		AddHost(R, [T, Stop, bOther, OtherFoundations](FRun& Self)
		{
			// In the vehicle the job stays and waits; else it has ended
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			const int32 Want = Stop == EStop::Vehicle ? 1 : 0;
			T->Since = T->Since > 0.0 ? T->Since : Self.Now();
			if ((Server->NumJobs() > Want || Self.Now() - T->Since < 2.0) && Self.Now() - T->Since < 60.0)
			{
				return EStep::Wait;
			}
			T->Since = 0.0;
			T->Left = T->CountLeft(Self);
			Self.Check(Server->NumJobs() == Want, FString::Printf(TEXT("jobs on the server %d (want %d), %d of %d buildings left"), Server->NumJobs(), Want, T->Left, T->Items.Num()));
			if (bOther && !Self.bDedicated)
			{
				Self.Check(T->CountOthers(Self) == 0, FString::Printf(TEXT("the other player's dismantling went on to its end: %d of %d left"), T->CountOthers(Self), OtherFoundations));
			}
			return EStep::Next;
		});
		Mark(R, ESide::Host);
		R.Steps.Add(WaitSeconds(3.0));
		// What the buildings that are gone gave, all of it; the other player's too
		const auto CheckRefund = [T, bOther, OtherFoundations](FRun& Self)
		{
			FCounts Want;
			for (const FStopState::FItem& Each : T->Items)
			{
				if (!T->Stands(Self, Each))
				{
					for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Each.Refund)
					{
						Want.FindOrAdd(Entry.Key) += Entry.Value;
					}
				}
			}
			if (bOther && !Self.bDedicated)
			{
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : T->Items.Last().Refund)
				{
					Want.FindOrAdd(Entry.Key) += Entry.Value * OtherFoundations;
				}
			}
			const FCounts Now = ItemsEverywhere(Self);
			FCounts Got;
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : Want)
			{
				Got.Add(Entry.Key, Now.FindRef(Entry.Key) - T->Before.FindRef(Entry.Key));
			}
			Self.Check(Total(Want) > 0 && SameCounts(Got, Want), FString::Printf(TEXT("refund in all inventories and crates: %s (want %s)"), *ItemsText(Got), *ItemsText(Want)));
			const AFGCharacterPlayer* Character = T->Character.Get();
			Self.Check(!Character || !Character->GetAllowDismantleCrateMerging(), FString::Printf(TEXT("the player's setting for merging crates is off as before (%s)"), Character ? TEXT("read from their character") : TEXT("the character is gone")));
		};
		R.Steps.Add([S, T, CheckRefund](FRun& Self)
		{
			const int32 Left = T->CountLeft(Self);
			Self.Check(Left == T->Left && Left > 300 && Left < T->Items.Num() && AllValid(S->Controls), FString::Printf(TEXT("3 s later the rest stands: %d (before %d), controls %d"), Left, T->Left, S->Controls.Num()));
			CheckRefund(Self);
			return EStep::Next;
		});
		if (Stop == EStop::Leave)
		{
			// The host's Build Gun is still out from its own dismantling: the tool cannot come to hand until it is away.
			// Not ToggleBuildGun: in the dismantle mode it opens the build menu and the gun stays out
			AddHost(R, [](FRun& Self)
			{
				AFGCharacterPlayer* Own = Self.bDedicated ? nullptr : Cast<AFGCharacterPlayer>(Self.GetLocalPlayer()->GetPawn());
				if (Own && Own->IsBuildGunEquipped())
				{
					Own->UnequipBuildGun();
				}
				return EStep::Next;
			});
			AddHostGoesOn(R);
			return;
		}
		if (Stop == EStop::Vehicle)
		{
			R.Steps.Add([T](FRun& Self)
			{
				Self.Check(T->Truck.IsValid() && T->Truck->DriverLeave(), TEXT("the player gets out"));
				return EStep::Next;
			});
			R.Steps.Add([T, CheckRefund](FRun& Self)
			{
				const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
				T->Since = T->Since > 0.0 ? T->Since : Self.Now();
				if ((Server->NumJobs() > 0 || Self.Now() - T->Since < 2.0) && Self.Now() - T->Since < 60.0)
				{
					return EStep::Wait;
				}
				Self.Check(Server->NumJobs() == 0 && T->CountLeft(Self) == 0, FString::Printf(TEXT("the dismantling went on to its end: jobs %d, %d left"), Server->NumJobs(), T->CountLeft(Self)));
				CheckRefund(Self);
				return EStep::Next;
			});
			Mark(R, ActSide(R));
			return;
		}
		// Alive again, the rest can be selected
		Mark(R, ActSide(R));
		R.Steps.Add([](FRun& Self)
		{
			AFGPlayerController* Player = Cast<AFGPlayerController>(Self.GetPlayer());
			Self.Check(Player->NeedRespawn(), TEXT("the game wants a respawn"));
			Player->StartRespawn();
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			const AFGPlayerController* Player = Cast<AFGPlayerController>(Self.GetPlayer());
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			return Character && Character->IsAliveAndWell() && !Player->IsRespawning() ? EStep::Next : EStep::Wait;
		});
		R.Steps.Add(WaitSeconds(3.0));
		AddHost(R, [](FRun& Self)
		{
			AFGCharacterPlayer* Character = GetCharacter(Self);
			Character->TeleportTo(Self.bMp ? Self.Origin : Character->GetActorLocation(), Character->GetActorRotation());
			return EStep::Next;
		});
		AddEquipTool(R);
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(SetToolArea(Self, *S), TEXT("tool area set again"));
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(3.0));
		AddSelectAll(R, [S](FRun& Self)
		{
			// This game's own count: a client has no list of the host's
			TArray<AreaActionsBuildings::FSnapshot> Found;
			AreaActionsBuildings::CollectAll(Self.GetWorld(), S->Area, Found);
			return Found.Num();
		}, TEXT("what is left selected again"));
		R.Steps.Add([](FRun& Self)
		{
			const int32 Selected = UAreaActionSelectDismantle::GetSelected(UAreaActionSelectDismantle::GetState(GetCharacter(Self)));
			Self.Check(Selected > 300, FString::Printf(TEXT("%d selected again"), Selected));
			return EStep::Next;
		});
	}

	// AA-145 (4): a client marks at most so many at once and is told so; the host has no limit
	void AddSelectDismantleLimit(FRun& R)
	{
		static constexpr int32 Limit = 100, Foundations = 250;
		const FSceneRef S = MakeShared<FScene>();
		const TSharedRef<FCopyState> C = MakeShared<FCopyState>();
		const int32 Want = R.bMp && R.bPeerActs ? Limit : Foundations + 1;
		AddScene(R, S, 4000.0, [C](FRun& Self, FScene& Scene)
		{
			C->Base = Ground(Self, Scene.Center);
			Scene.Inside.Add(SpawnStorage(Self, C->Base + FVector(0, 0, 100), 7, 0));
			for (int32 Index = 0; Index < Foundations; ++Index)
			{
				AddLightweight(Self, *C, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"),
					FTransform(C->Base + FVector((Index % 10) * 800.0 - 3600.0, (Index / 10 % 10) * 800.0 - 3600.0, 1500.0 + Index / 100 * 100.0)));
			}
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		});
		R.Steps.Add(WaitCalm(60));
		R.Steps.Add([](FRun& Self)
		{
			IConsoleVariable* Most = IConsoleManager::Get().FindConsoleVariable(TEXT("AreaActions.ClientSelectLimit"));
			Self.Check(Most && Most->GetInt() == 10000, FString::Printf(TEXT("a client's limit is %d"), Most ? Most->GetInt() : -1));
			Most->Set(Limit, ECVF_SetByCode);
			return EStep::Next;
		});
		AddSelectAll(R, [Want](FRun&) { return Want; }, TEXT("selected"));
		R.Steps.Add(WaitSeconds(2.0));
		R.Steps.Add([Want](FRun& Self)
		{
			const int32 Selected = UAreaActionSelectDismantle::GetSelected(UAreaActionSelectDismantle::GetState(GetCharacter(Self)));
			const FString Text = PopupBody(ShownPopup(Self));
			const bool bTold = Text.Contains(TEXT("100 of the area's 251 buildings are selected"));
			Self.Check(Selected == Want && bTold == (Want == Limit), FString::Printf(TEXT("2 s later selected %d (want %d), the window says '%s'"), Selected, Want, *Text));
			if (IConsoleVariable* Most = IConsoleManager::Get().FindConsoleVariable(TEXT("AreaActions.ClientSelectLimit")))
			{
				Most->Set(10000, ECVF_SetByCode);
			}
			return EStep::Next;
		});
	}

	// A client marks the most it may, 10,000 buildings of 10,500, in a big save and dismantles them (run_mp.ps1 -Save)
	void AddBigSaveDismantle(FRun& R)
	{
		static constexpr int32 Count = 10500, Limit = 10000;
		struct FState { FCounts Refund, Before; double Since = 0.0; int32 Left = -1; };
		const FSceneRef S = MakeShared<FScene>();
		const TSharedRef<FState> State = MakeShared<FState>();
		const auto InArea = [S](FRun& Self)
		{
			TArray<AreaActionsBuildings::FSnapshot> Found;
			AreaActionsBuildings::CollectAll(Self.GetWorld(), S->Area, Found);
			return Found.Num();
		};
		R.StepTimeoutSec = 300.0;
		AddEquipTool(R);
		AddBoth(R, [S](FRun& Self)
		{
			// Layers of 100 foundations in the air, above whatever the save has there
			PlaceScene(Self, *S, 4000.0, 1000.0);
			S->Area.MinZ = S->Center.Z + 8000.0;
			S->Area.MaxZ = S->Area.MinZ + 6000.0;
			return EStep::Next;
		});
		AddHost(R, [S, State, InArea](FRun& Self)
		{
			const int32 InSave = ActorCount(Self.GetWorld()) + LightweightCount(Self.GetWorld());
			Self.Check(InSave >= 100000, FString::Printf(TEXT("a big save: %d buildings (100,000)"), InSave));
			Self.Check(InArea(Self) == 0, TEXT("nothing in the area yet"));
			AreaActionsBuildings::FSnapshot Building;
			Building.Class = GameClass(TEXT("Build_Foundation_8x1_01"));
			Building.BuiltWith = RecipeOfClass(Self, Building.Class, TEXT("Recipe_Foundation_8x1_01"));
			for (int32 Index = 0; Index < Count; ++Index)
			{
				AreaActionsBuildings::Spawn(Self.GetWorld(), Building, FTransform(FVector(S->Center.X + (Index % 10) * 800.0 - 3600.0, S->Center.Y + (Index / 10 % 10) * 800.0 - 3600.0,
					S->Area.MinZ + 200.0 + Index / 100 * 50.0)));
			}
			Self.Check(InArea(Self) == Count, FString::Printf(TEXT("%d foundations built"), InArea(Self)));
			TArray<FInventoryStack> Refund;
			Building.Class->GetDefaultObject<AFGBuildable>()->GetLightweightBuildableDismantleRefundReturns(Self.GetWorld(), Building.BuiltWith, Building.TypeData, Refund);
			AddSolids(State->Refund, Refund);
			Self.Step(FString::Printf(TEXT("one foundation gives back %s"), *ItemsText(State->Refund)));
			State->Before = ItemsEverywhere(Self);
			return EStep::Next;
		});
		R.Steps.Add([S, State, InArea](FRun& Self)
		{
			State->Since = State->Since > 0.0 ? State->Since : Self.Now();
			if (const int32 Here = InArea(Self); Here < Count && Self.Now() - State->Since < 120.0)
			{
				return EStep::Wait;
			}
			Self.Check(InArea(Self) == Count && SetToolArea(Self, *S), FString::Printf(TEXT("the host's foundations here: %d after %.1f s, tool area set"), InArea(Self), Self.Now() - State->Since));
			State->Since = 0.0;
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		AddOpenAction(R, TEXT("SelectDismantle"));
		// A client marks about 200 a second
		R.Steps.Add([State](FRun& Self)
		{
			State->Since = State->Since > 0.0 ? State->Since : Self.Now();
			const int32 Selected = UAreaActionSelectDismantle::GetSelected(UAreaActionSelectDismantle::GetState(GetCharacter(Self)));
			if (Selected < Limit && Self.Now() - State->Since < 240.0)
			{
				return EStep::Wait;
			}
			Self.Check(Selected == Limit, FString::Printf(TEXT("selected %d (want %d) after %.1f s"), Selected, Limit, Self.Now() - State->Since));
			return EStep::Next;
		});
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("10,000 of the area's 10,500 buildings are selected"));
		R.Steps.Add([](FRun& Self)
		{
			MouseButton(Self, IE_Pressed);
			return EStep::Next;
		});
		AddHost(R, [S, State, InArea](FRun& Self)
		{
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			// Counting reads the whole save: once a second
			if (Self.Now() - State->Since < 1.0)
			{
				return EStep::Wait;
			}
			State->Since = Self.Now();
			State->Left = InArea(Self);
			if (!Self.Peer.IsValid() || (State->Left <= Count - Limit && Server->NumJobs() == 0))
			{
				return EStep::Next;
			}
			return EStep::Wait;
		});
		R.Steps.Add([](FRun& Self)
		{
			MouseButton(Self, IE_Released);
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(5.0));
		AddBoth(R, [S, State, InArea](FRun& Self)
		{
			if (Self.bClient)
			{
				Self.Check(Self.GetPlayer() && Self.GetWorld()->GetNetMode() == NM_Client, TEXT("the client is still in the host's world"));
				return EStep::Next;
			}
			Self.Check(Self.Peer.IsValid() && InArea(Self) == Count - Limit, FString::Printf(TEXT("the client is connected %d, foundations left %d (want %d)"), Self.Peer.IsValid(), InArea(Self), Count - Limit));
			FCounts Want, Got;
			const FCounts Now = ItemsEverywhere(Self);
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : State->Refund)
			{
				Want.Add(Entry.Key, Entry.Value * Limit);
				Got.Add(Entry.Key, Now.FindRef(Entry.Key) - State->Before.FindRef(Entry.Key));
			}
			Self.Check(Total(Want) > 0 && SameCounts(Got, Want), FString::Printf(TEXT("refund in all inventories and crates: %s (want %s)"), *ItemsText(Got), *ItemsText(Want)));
			return EStep::Next;
		});
	}

	// The client asks for SetRecipe on 1000 machines that hold items, the server changes one a frame (budget 0), and the client leaves:
	// the job ends without it, and the items of the machines it changed are in crates
	void AddDisconnectJob(FRun& R)
	{
		constexpr int32 Columns = 50;
		constexpr int32 Rows = 20;
		constexpr double Spacing = 1000.0;
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<int32> JobsBefore = MakeShared<int32>(0);
		TSharedRef<int32> UnsentBefore = MakeShared<int32>(0);
		AddEquipTool(R);
		AddBoth(R, [S](FRun& Self)
		{
			PlaceScene(Self, *S, Columns * Spacing / 2.0, 2000.0);
			S->Center.Z += 2000.0;
			S->Area.MinZ = S->Center.Z - 500.0;
			S->Area.MaxZ = S->Center.Z + 500.0;
			return EStep::Next;
		});
		Mark(R, ESide::Host);
		R.Steps.Add([](FRun& Self)
		{
			MakeAvailable(Self, Asset::IronRod);
			SetBudget(0.0f);
			return EStep::Next;
		});
		for (int32 Batch = 0; Batch < Columns * Rows / 100; ++Batch)
		{
			R.Steps.Add([S, Batch](FRun& Self)
			{
				for (int32 Index = Batch * 100; Index < (Batch + 1) * 100; ++Index)
				{
					const FVector At = S->Center + FVector((Index % Columns - Columns / 2.0 + 0.5) * Spacing, (Index / Columns - Rows / 2.0 + 0.5) * Spacing, 0.0);
					S->Inside.Add(SpawnMachine(Self, Asset::Constructor, At, Asset::IronPlate, 2, 1));
				}
				return EStep::Next;
			});
		}
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([S, JobsBefore, UnsentBefore](FRun& Self)
		{
			Self.Check(S->Inside.Num() == Columns * Rows && AllValid(S->Inside), FString::Printf(TEXT("%d machines built, 3 items in each"), S->Inside.Num()));
			SnapshotCrates(Self, *S);
			*JobsBefore = AAreaActionsServerSubsystem::FinishedJobs;
			*UnsentBefore = AAreaActionsServerSubsystem::ResultsWithoutPlayer;
			return EStep::Next;
		});
		Mark(R, ESide::Client);
		R.Steps.Add([S](FRun& Self)
		{
			Self.Step(TEXT("request 401: SetRecipe for 1000 machines"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerSetRecipe(401, S->Area, Recipe(Asset::IronRod));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		AddClientLeaves(R, TEXT("in the middle of its SetRecipe job"));
		TSharedRef<int32> JobsAtLeave = MakeShared<int32>(-1);
		R.Steps.Add([S, JobsBefore, JobsAtLeave, UnsentBefore](FRun& Self)
		{
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			if (*JobsAtLeave < 0)
			{
				*JobsAtLeave = Server ? Server->NumJobs() : 0;
				Self.Check(*JobsAtLeave == 1, FString::Printf(TEXT("2 s after the client left its job still runs: jobs %d"), *JobsAtLeave));
			}
			if (Server && Server->NumJobs() > 0)
			{
				return EStep::Wait;
			}
			int32 Changed = 0, InChanged = 0, InMachines = 0;
			for (const TWeakObjectPtr<AFGBuildable>& Built : S->Inside)
			{
				const AFGBuildableManufacturer* Constructor = Cast<AFGBuildableManufacturer>(Built.Get());
				const bool bChanged = Constructor && Constructor->GetCurrentRecipe() == Recipe(Asset::IronRod);
				Changed += bChanged ? 1 : 0;
				InChanged += bChanged ? MachineItems(Constructor) : 0;
				InMachines += Constructor ? MachineItems(Constructor) : 0;
			}
			const FCratesSeen Seen = SeeCrates(NewCrates(Self, *S), Self.Origin);
			const int32 All = Columns * Rows;
			// AA-095: the job runs to its end without the player, and its result goes to nobody
			const int32 Finished = AAreaActionsServerSubsystem::FinishedJobs - *JobsBefore;
			const int32 Unsent = AAreaActionsServerSubsystem::ResultsWithoutPlayer - *UnsentBefore;
			Self.Check(Server && Changed == All && Finished == 1 && Unsent == 1,
				FString::Printf(TEXT("the job ran to its end after the player left: %d of %d machines changed, AAJOB lines %d (want 1), results with no player to go to %d (want 1)"),
					Changed, All, Finished, Unsent));
			Self.Check(InChanged == 0 && Seen.All == Changed * 3 && InMachines + Seen.All == All * 3,
				FString::Printf(TEXT("the changed machines' items are in crates: %d in crates (want %d), %d left in changed machines, %d in all machines and crates (want %d)"),
					Seen.All, Changed * 3, InChanged, InMachines + Seen.All, All * 3));
			return EStep::Next;
		});
		AddHostGoesOn(R);
	}

	// The client leaves with its Copy preview open: nothing of it is at the host, nothing was built
	void AddDisconnectPreview(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildBasic);
		AddCopyPreview(R, C);
		R.Steps.Add(WaitSeconds(2.0));
		AddClientLeaves(R, TEXT("with its Copy preview open"));
		R.Steps.Add([S, C](FRun& Self)
		{
			CheckCopies(Self, *C, false, TEXT("after the client left"));
			CheckPattern(Self, *S, *C, TEXT("after the client left"));
			return EStep::Next;
		});
		AddHostGoesOn(R);
	}

	// AA-095: the client fills with build cost, paid from a container next to it; the server builds one copy a frame (budget 0) and the
	// client leaves on the way. The server builds every copy and takes the cost once. With bRefuse every 10th copy counts as refused by
	// the game: a copy is paid when it is built, so a refused one costs nothing and no crate is made
	// bOwn: the cost is in the leaving player's own inventory instead (AA-102 point 4): what the server makes of it is written down
	void AddDisconnectCopy(FRun& R, bool bRefuse, bool bOwn = false)
	{
		const int32 Side = 20;
		const int32 Copies = Side * Side - 1;
		const int32 EveryNth = 10;
		const int32 Refused = bRefuse ? Copies / EveryNth : 0;
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		TSharedRef<int32> UnsentBefore = MakeShared<int32>(0);
		TSharedRef<TWeakObjectPtr<AFGCharacterPlayer>> Leaver = MakeShared<TWeakObjectPtr<AFGCharacterPlayer>>();
		AddCopyScene(R, S, C, BuildSingle);
		AddHost(R, [S, C, UnsentBefore, Leaver, Copies, EveryNth, bRefuse, bOwn](FRun& Self)
		{
			// The whole cost and 7 more of each item in the container 15 m behind the player, none in the inventory; with bOwn the
			// other way round
			const TFunction<int32(int32)> Whole = [Copies](int32 Cost) { return Cost * Copies + 7; };
			SetCostSources(Self, *C, bOwn ? Whole : TFunction<int32(int32)>(CostNone), bOwn ? TFunction<int32(int32)>(CostNone) : Whole, CostNone, CostNone);
			*Leaver = GetCharacter(Self);
			SnapshotCrates(Self, *S);
			*UnsentBefore = AAreaActionsServerSubsystem::ResultsWithoutPlayer;
			SetBudget(0.0f);
			AreaActionsJobs::SetRefuseCopiesForTest(bRefuse ? EveryNth : 0);
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(Side, Side, 1), FVector2D(0, 0), true);
		R.Steps.Add(WaitFrames(10));
		AddClientLeaves(R, TEXT("in the middle of its Fill job with build cost"));
		// AA-102 (4): AddClientLeaves has waited 2 s since the player went
		R.Steps.Add(WaitSeconds(3.0));
		R.Steps.Add([Leaver](FRun& Self)
		{
			int32 Ownerless = 0;
			for (TActorIterator<AFGCharacterPlayer> It(Self.GetWorld()); It; ++It)
			{
				Ownerless += IsValid(*It) && !It->GetController() ? 1 : 0;
			}
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			Self.Step(FString::Printf(TEXT("5 s after the client left: its character %s, characters without a controller in the world %d, jobs running %d"),
				Leaver->IsValid() ? TEXT("is still in the world") : TEXT("is gone"), Ownerless, Server ? Server->NumJobs() : -1));
			return EStep::Next;
		});
		R.Steps.Add([S, C, UnsentBefore, Leaver, Copies, Refused, bOwn](FRun& Self)
		{
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			if (Server && Server->NumJobs() > 0)
			{
				return EStep::Wait;
			}
			SetBudget(2.0f);
			AreaActionsJobs::SetRefuseCopiesForTest(0);
			const int32 Lightweights = LightweightCount(Self.GetWorld());
			const int32 Finished = AAreaActionsServerSubsystem::FinishedJobs - C->JobsBefore;
			const int32 Unsent = AAreaActionsServerSubsystem::ResultsWithoutPlayer - *UnsentBefore;
			const int32 Built = Lightweights - C->LightweightsBefore;
			Self.Step(FString::Printf(TEXT("copies after the player left: built %d of %d planned, not built %d (%d of them refused by the test); the leaver's character %s"), Built, Copies,
				Copies - Built, Refused, Leaver->IsValid() ? TEXT("is still in the world") : TEXT("is gone")));
			if (bOwn)
			{
				// The cost was the leaver's own: every copy that stands was paid from that inventory, to the item, and nothing else paid
				UFGInventoryComponent* Inventory = Leaver->IsValid() ? (*Leaver)->GetInventory() : nullptr;
				Self.Check(Finished == 1 && Unsent == 1 && Built >= 0 && Built <= Copies, FString::Printf(TEXT("the Fill ended after the player left: built %d of %d, AAJOB lines %d (want 1), results with no player to go to %d (want 1)"),
					Built, Copies, Finished, Unsent));
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
				{
					const int32 Own = Inventory ? Inventory->GetNumItems(Entry.Key) : -1;
					const int32 WantOwn = C->Inventory.FindRef(Entry.Key) - Entry.Value * Built;
					const bool bOthersKept = StorageCount(C->NearBox, Entry.Key) == C->Near.FindRef(Entry.Key) && StorageCount(C->FarBox, Entry.Key) == C->Far.FindRef(Entry.Key)
						&& DepotCount(Self.GetWorld(), Entry.Key) == C->Depot.FindRef(Entry.Key);
					// Without the character its inventory cannot be read: then only the copies say what happened (the Step line above)
					Self.Check(bOthersKept && (!Inventory || Own == WantOwn), FString::Printf(TEXT("paid from the leaver's inventory: %s there %d (want %d, -1: the inventory is gone), other sources untouched %d"),
						*GetNameSafe(Entry.Key), Own, WantOwn, bOthersKept));
				}
				return EStep::Next;
			}
			Self.Check(Lightweights == C->LightweightsBefore + Copies - Refused && Finished == 1 && Unsent == 1,
				FString::Printf(TEXT("the Fill ran to its end after the player left: lightweights %d (want %d), AAJOB lines %d (want 1), results with no player to go to %d (want 1)"),
					Lightweights, C->LightweightsBefore + Copies - Refused, Finished, Unsent));
			// The cost of every planned copy went once, from the container next to the player; the far one and the depot kept theirs
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				const int32 Near = StorageCount(C->NearBox, Entry.Key);
				const int32 WantNear = C->Near.FindRef(Entry.Key) - Entry.Value * (Copies - Refused);
				Self.Check(Near == WantNear && StorageCount(C->FarBox, Entry.Key) == C->Far.FindRef(Entry.Key) && DepotCount(Self.GetWorld(), Entry.Key) == C->Depot.FindRef(Entry.Key),
					FString::Printf(TEXT("cost taken once: %s near container %d (want %d), far %d (want %d), depot %d (want %d)"), *GetNameSafe(Entry.Key), Near, WantNear,
						StorageCount(C->FarBox, Entry.Key), C->Far.FindRef(Entry.Key), DepotCount(Self.GetWorld(), Entry.Key), C->Depot.FindRef(Entry.Key)));
			}
			// The refused copies were never paid, nothing goes back
			const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
			Self.Check(Crates.IsEmpty(), FString::Printf(TEXT("%d refused copies cost nothing with the player gone: %d crates (want 0)"), Refused, Crates.Num()));
			return EStep::Next;
		});
		AddHostGoesOn(R);
	}

	// --- SetClock (AA-146) ---

	AFGBuildableFactory* FactoryAt(const FScene& S, int32 Index)
	{
		return S.Inside.IsValidIndex(Index) ? Cast<AFGBuildableFactory>(S.Inside[Index].Get()) : nullptr;
	}

	int32 ShardsIn(const AFGBuildable* Building)
	{
		const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Building);
		const UFGInventoryComponent* Inventory = Factory ? Factory->GetPotentialInventory() : nullptr;
		return Inventory ? Inventory->GetNumItems(Item(Asset::PowerShard)) : 0;
	}

	// In the scene's buildings, every character and every crate
	int32 AllShards(const FRun& R, const FScene& S)
	{
		int32 Sum = ItemsEverywhere(R).FindRef(Item(Asset::PowerShard));
		for (const TArray<TWeakObjectPtr<AFGBuildable>>* List : { &S.Inside, &S.Controls })
		{
			for (const TWeakObjectPtr<AFGBuildable>& Each : *List)
			{
				Sum += ShardsIn(Each.Get());
			}
		}
		return Sum;
	}

	void SetOwnShards(const FRun& R, int32 Count)
	{
		UFGInventoryComponent* Own = PlayerInventory(R);
		const TSubclassOf<UFGItemDescriptor> Shard = Item(Asset::PowerShard);
		Own->Remove(Shard, Own->GetNumItems(Shard));
		const int32 Stack = FMath::Max(1, UFGItemDescriptor::GetStackSize(Shard));
		for (int32 Left = Count; Left > 0; Left -= Stack)
		{
			Own->AddStack(FInventoryStack(FMath::Min(Left, Stack), Shard), true);
		}
	}

	// Every empty slot of the player's inventory gets an iron plate
	void FillOwnSlots(const FRun& R)
	{
		UFGInventoryComponent* Own = PlayerInventory(R);
		for (int32 Slot = 0; Slot < Own->GetSizeLinear(); ++Slot)
		{
			if (!Own->IsSomethingOnIndex(Slot))
			{
				Own->AddStackToIndex(Slot, FInventoryStack(1, Item(Asset::IronPlateItem)), true);
			}
		}
	}

	void UnlockClock(const FRun& R)
	{
		if (AFGUnlockSubsystem* Unlocks = R.bClient ? nullptr : AFGUnlockSubsystem::Get(R.GetWorld()))
		{
			Unlocks->UnlockBuildOverclock();
			Unlocks->UnlockBuildProductionBoost();
		}
	}

	// As a player's settings: shards by hand, then the speed
	void SetByHand(const FRun& R, AFGBuildable* Building, int32 Shards, float Speed)
	{
		AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Building);
		if (!Factory || R.bClient)
		{
			return;
		}
		for (int32 Slot = 0; Slot < Shards; ++Slot)
		{
			Factory->GetPotentialInventory()->AddStackToIndex(Slot, FInventoryStack(1, Item(Asset::PowerShard)), false);
		}
		Factory->SetPendingPotential(Speed);
	}

	void AddSloop(const FRun& R, AFGBuildable* Building)
	{
		AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Building);
		UFGInventoryComponent* Inventory = Factory && !R.bClient ? Factory->GetPotentialInventory() : nullptr;
		const TSubclassOf<UFGItemDescriptor> Sloop(GameClass(TEXT("Desc_WAT1")));
		for (int32 Slot = 0; Inventory && Slot < Inventory->GetSizeLinear(); ++Slot)
		{
			if (Inventory->IsItemAllowed(Sloop, Slot))
			{
				Inventory->AddStackToIndex(Slot, FInventoryStack(1, Sloop), true);
			}
		}
		if (Inventory)
		{
			Factory->SetPendingProductionBoost(Factory->GetCurrentMaxProductionBoost());
		}
	}

	void CheckSloop(FRun& R, const AFGBuildableFactory* Factory, const TCHAR* When)
	{
		const int32 Sloops = Factory ? Factory->GetPotentialInventory()->GetNumItems(TSubclassOf<UFGItemDescriptor>(GameClass(TEXT("Desc_WAT1")))) : 0;
		R.Check(Factory && Sloops == 1 && FMath::IsNearlyEqual(Factory->GetPendingProductionBoost(), 2.0f), FString::Printf(TEXT("%s: somersloops %d (want 1), output multiplier %.2f (want 2)"), When,
			Sloops, Factory ? Factory->GetPendingProductionBoost() : -1.0f));
	}

	// The speed the building is set to, and its shards (the client's game does not know a closed building's slots: Shards -1)
	void CheckClock(FRun& R, const AFGBuildable* Building, float Speed, int32 Shards, const FString& What)
	{
		const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Building);
		const float Set = Factory ? Factory->GetPendingPotential() : -1.0f;
		const int32 Has = ShardsIn(Building);
		R.Check(Factory && FMath::IsNearlyEqual(Set, Speed, 5.0e-7f) && (Shards < 0 || Has == Shards), FString::Printf(TEXT("%s: %.6f (want %.6f), shards %d (want %d)"), *What, Set, Speed, Has, Shards));
	}

	void AddClockWindow(FRun& R, double Percent)
	{
		AddOpenAction(R, TEXT("SetClock"));
		AddOnWindow(R, TEXT("Widget_SetClock"), [Percent](FRun& Self, UUserWidget* Window)
		{
			SetBox(Window, TEXT("ClockPercent"), Percent);
			const double Shown = CastChecked<UAreaActionsPlaceWindow>(Window)->GetNumber(TEXT("ClockPercent"));
			Self.Check(FMath::IsNearlyEqual(Shown, Percent, 1.0e-6), FString::Printf(TEXT("the field says %.4f%% (want %.4f)"), Shown, Percent));
			Self.Check(PressButton(Window, TEXT("OkButton")), TEXT("button OkButton pressed"));
		});
	}

	void AddNoPowerNeeded(FRun& R, bool bOn)
	{
		AddHost(R, [bOn](FRun& Self)
		{
			Self.GetWorld()->GetGameState<AFGGameState>()->SetCheatNoPower(bOn);
			return EStep::Next;
		});
	}

	// (1), (2), (6), (8): 50% for all kinds of buildings, next to one set as the game's slider sets it
	void AddSetClock(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<TWeakObjectPtr<AFGBuildableFactory>> Reference = MakeShared<TWeakObjectPtr<AFGBuildableFactory>>();
		static constexpr int32 Changed = 6;
		AddNoPowerNeeded(R, true);
		AddScene(R, S, 8000.0, [Reference](FRun& Self, FScene& Scene)
		{
			UnlockClock(Self);
			auto At = [&Scene](int32 Index) { return Scene.Center + FVector(-5250.0 + (Index % 4) * 3500.0, -5250.0 + (Index / 4) * 3500.0, 0.0); };
			Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, At(0), Asset::IronPlate, 100, 0));
			Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, At(1), Asset::IronPlate, 0, 0));
			Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, At(2), Asset::IronPlate, 0, 0));
			AddSloop(Self, Scene.Inside[2].Get());
			int32 Index = 3;
			for (const TCHAR* Name : { TEXT("Build_GeneratorCoal"), TEXT("Build_MinerMk1"), TEXT("Build_OilPump"), TEXT("Build_ConstructorMk1"), TEXT("Build_DroneStation"), TEXT("Build_AlienPowerBuilding"),
				TEXT("Build_FrackingExtractor"), TEXT("Build_StorageContainerMk1") })
			{
				const UClass* Class = GameClass(Name);
				Scene.Inside.Add(Class ? SpawnBuildable(Self, *Class->GetPathName(), At(Index++)) : nullptr);
			}
			SetByHand(Self, Scene.Inside[Changed].Get(), 0, 0.5f);
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
			*Reference = SpawnMachine(Self, Asset::Constructor, Scene.Center + FVector(0.0, Scene.HalfSize + 3000.0, 0.0), Asset::IronPlate, 100, 0);
			SetOwnShards(Self, 5);
		});
		// The slider and the field follow each other, and the slider keeps a typed fraction
		AddOpenAction(R, TEXT("SetClock"));
		AddOnWindow(R, TEXT("Widget_SetClock"), [](FRun& Self, UUserWidget* Window)
		{
			USlider* Slider = Cast<USlider>(Window->GetWidgetFromName(TEXT("ClockSlider")));
			const UAreaActionsPlaceWindow* Clock = CastChecked<UAreaActionsPlaceWindow>(Window);
			const double First = Clock->GetNumber(TEXT("ClockPercent"));
			SetBox(Window, TEXT("ClockPercent"), 33.3333);
			const double Typed = Clock->GetNumber(TEXT("ClockPercent"));
			const float Along = Slider ? Slider->GetValue() : -1.0f;
			Self.Check(Slider && First == 100.0 && FMath::IsNearlyEqual(Typed, 33.3333, 1.0e-6) && FMath::IsNearlyEqual(Along, 32.3333f / 249.0f, 1.0e-4f),
				FString::Printf(TEXT("the field starts at %.4f%% (want 100); 33.3333 typed stays %.4f, the slider goes to %.4f"), First, Typed, Along));
			if (Slider)
			{
				Slider->SetValue(1.0f);
				const double Most = Clock->GetNumber(TEXT("ClockPercent"));
				Slider->SetValue(0.0f);
				const double Least = Clock->GetNumber(TEXT("ClockPercent"));
				Self.Check(Most == 250.0 && Least == 1.0, FString::Printf(TEXT("the slider's ends: %.4f%% and %.4f%% (want 1 and 250)"), Least, Most));
			}
			SetBox(Window, TEXT("ClockPercent"), 50.0);
			Self.Check(PressButton(Window, TEXT("OkButton")), TEXT("button OkButton pressed"));
		});
		AddResultWindow(R, S);
		AddCheckMessage(R, S, FString::Printf(TEXT("Set %d buildings to 50%%"), Changed));
		AddCheckMessage(R, S, TEXT("1 building already had it"));
		AddCheckMessage(R, S, TEXT("taken from your inventory: 0, given back: 0"));
		R.Steps.Add([S, Reference](FRun& Self)
		{
			SetByHand(Self, Reference->Get(), 0, 0.5f);
			for (int32 Index = 0; Index <= Changed; ++Index)
			{
				CheckClock(Self, S->Inside[Index].Get(), 0.5f, 0, GetNameSafe(S->Inside[Index]->GetClass()));
			}
			for (int32 Index = Changed + 1; Index < Changed + 4; ++Index)
			{
				CheckClock(Self, S->Inside[Index].Get(), 1.0f, 0, FString(TEXT("no slider in the game, untouched: ")) + GetNameSafe(S->Inside[Index]->GetClass()));
			}
			CheckSloop(Self, FactoryAt(*S, 2), TEXT("Constructor with a somersloop"));
			for (const TWeakObjectPtr<AFGBuildable>& Control : S->Controls)
			{
				CheckClock(Self, Control.Get(), 1.0f, 0, TEXT("outside the area"));
			}
			CheckControlMachines(Self, *S, Asset::IronPlate, 6);
			Self.Check(PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard)) == 5 && NewCrates(Self, *S).IsEmpty(), TEXT("the player keeps 5 shards, no crate"));
			return EStep::Next;
		});
		// The new speed begins with the next cycle, in both
		R.Steps.Add([S, Reference](FRun& Self)
		{
			const AFGBuildableFactory* Set = FactoryAt(*S, 0);
			const AFGBuildableFactory* Hand = Reference->Get();
			if (Set->GetCurrentPotential() != 0.5f || Hand->GetCurrentPotential() != 0.5f)
			{
				return EStep::Wait;
			}
			Self.Check(Set->GetProductionCycleTime() == Hand->GetProductionCycleTime() && Set->GetProducingPowerConsumption() == Hand->GetProducingPowerConsumption() && Set->GetProductionCycleTime() > 0.0f
				&& Set->GetProducingPowerConsumption() > 0.0f,
				FString::Printf(TEXT("running, set by the action and by hand: cycle %.3f and %.3f s, power %.4f and %.4f MW"), Set->GetProductionCycleTime(), Hand->GetProductionCycleTime(),
					Set->GetProducingPowerConsumption(), Hand->GetProducingPowerConsumption()));
			return EStep::Next;
		});
		AddClockWindow(R, 50.0);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("already run at 50%"));
		// The field's last decimal counts
		for (const double Percent : { 33.33, 33.3333 })
		{
			AddClockWindow(R, Percent);
			AddResultWindow(R, S);
			AddCheckMessage(R, S, FString::Printf(TEXT("Set %d buildings to"), Changed + 1));
			R.Steps.Add([S, Percent](FRun& Self)
			{
				CheckClock(Self, S->Inside[0].Get(), static_cast<float>(Percent / 100.0), 0, TEXT("a fraction of a percent"));
				return EStep::Next;
			});
		}
		AddNoPowerNeeded(R, false);
	}

	// (1): the buildings the action takes are the ones whose own window in the game has the clock speed panel
	void AddSetClockWindows(FRun& R)
	{
		TSharedRef<TWeakObjectPtr<AFGBuildable>> Built = MakeShared<TWeakObjectPtr<AFGBuildable>>();
		AddPlace(R);
		R.Steps.Add([](FRun& Self)
		{
			UnlockClock(Self);
			return EStep::Next;
		});
		for (const TCHAR* Name : { TEXT("Build_ConstructorMk1"), TEXT("Build_MinerMk1"), TEXT("Build_WaterPump"), TEXT("Build_OilPump"), TEXT("Build_FrackingSmasher"), TEXT("Build_FrackingExtractor"), TEXT("Build_GeneratorCoal"),
			TEXT("Build_GeneratorBiomass_Automated"), TEXT("Build_GeneratorIntegratedBiomass"), TEXT("Build_GeneratorNuclear"), TEXT("Build_DroneStation"), TEXT("Build_AlienPowerBuilding") })
		{
			R.Steps.Add([Built, Name](FRun& Self)
			{
				const UClass* Class = GameClass(Name);
				const APawn* Pawn = Self.GetPlayer()->GetPawn();
				*Built = Class ? SpawnBuildable(Self, *Class->GetPathName(), Pawn->GetActorLocation() + Pawn->GetActorForwardVector() * 6000.0) : nullptr;
				// Without a recipe a machine's window opens on the recipes
				if (AFGBuildableManufacturer* Maker = Cast<AFGBuildableManufacturer>(Built->Get()))
				{
					Maker->SetRecipe(Recipe(Asset::IronPlate));
				}
				const FSoftClassProperty* Soft = Built->IsValid() ? FindFProperty<FSoftClassProperty>(Built->Get()->GetClass(), TEXT("mInteractWidgetSoftClass")) : nullptr;
				const TSubclassOf<UFGInteractWidget> Window = Soft ? Cast<UClass>(Soft->GetPropertyValue_InContainer(Built->Get()).LoadSynchronous()) : nullptr;
				if (Self.Check(Window != nullptr, FString::Printf(TEXT("%s: window %s"), Name, *GetNameSafe(Window))))
				{
					Cast<AFGHUD>(Self.GetPlayer()->GetHUD())->OpenInteractUI(Window, Built->Get());
				}
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(40));
			R.Steps.Add([Built, Name](FRun& Self)
			{
				bool bPanel = false;
				for (TObjectIterator<UUserWidget> It; It; ++It)
				{
					if (It->IsTemplate() || It->GetWorld() != Self.GetWorld() || It->GetClass()->GetName() != TEXT("Widget_Overclock_C"))
					{
						continue;
					}
					// Drawn: it and all around it visible, with a size on the screen
					const TSharedPtr<SWidget> Slate = It->GetCachedWidget();
					bool bDrawn = Slate.IsValid() && It->GetCachedGeometry().GetAbsoluteSize().X > 1.0;
					for (TSharedPtr<SWidget> Up = Slate; bDrawn && Up.IsValid(); Up = Up->GetParentWidget())
					{
						bDrawn = Up->GetVisibility().IsVisible();
					}
					bPanel |= bDrawn;
				}
				const bool bTaken = AreaActionsJobs::MakeSetClock(50.0f, false)->Matches(Built->Get());
				Self.Check(bPanel == bTaken, FString::Printf(TEXT("%s: clock speed panel in the game's window %d, the action takes it %d"), Name, bPanel, bTaken));
				Cast<AFGHUD>(Self.GetPlayer()->GetHUD())->GetGameUI()->PopAllWidgets();
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(10));
			R.Steps.Add([Built](FRun& Self)
			{
				if (Built->IsValid())
				{
					Built->Get()->Destroy();
				}
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(5));
		}
	}

	// (3), (5), (6), (8), (10): to 200% with the player's shards, then to 50% with a full inventory. The host's checks are the whole
	// account; the client's game checks its own inventory and the speed its player sees in a building's window
	void AddSetClockShards(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<int32> Before = MakeShared<int32>(0);
		TSharedRef<int32> Others = MakeShared<int32>(0);
		// Shards in each at the start; the last one has a somersloop too
		static constexpr int32 Start[] = { 0, 1, 3, 0 };
		static constexpr float StartSpeed[] = { 1.0f, 1.5f, 2.5f, 1.0f };
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			UnlockClock(Self);
			for (int32 Index = 0; Index < 4; ++Index)
			{
				Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Slot(Index), Asset::IronPlate, 0, 0));
				SetByHand(Self, Scene.Inside.Last().Get(), Start[Index], StartSpeed[Index]);
			}
			AddSloop(Self, Scene.Inside[3].Get());
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
			SetByHand(Self, Scene.Controls[0].Get(), 1, 1.25f);
			if (!Self.bClient)
			{
				SetOwnShards(Self, 10);
			}
		});
		AddHost(R, [S, Before, Others](FRun& Self)
		{
			*Before = AllShards(Self, *S);
			*Others = OtherItems(Self);
			Self.Check(*Before == 15, FString::Printf(TEXT("shards in the buildings and with the player: %d (want 15)"), *Before));
			return EStep::Next;
		});
		// The client's player sees a building's speed in its window: the game sends it while that is open
		const auto SeeInWindow = [&R, S](float Speed)
		{
			if (!R.bMp)
			{
				return;
			}
			R.Steps.Add([S](FRun& Self)
			{
				AFGBuildable* Building = S->Inside[1].Get();
				const FSoftClassProperty* Soft = FindFProperty<FSoftClassProperty>(Building->GetClass(), TEXT("mInteractWidgetSoftClass"));
				Cast<AFGHUD>(Self.GetPlayer()->GetHUD())->OpenInteractUI(Cast<UClass>(Soft->GetPropertyValue_InContainer(Building).LoadSynchronous()), Building);
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(30));
			R.Steps.Add(Eventually([S, Speed](FRun& Self)
			{
				CheckClock(Self, S->Inside[1].Get(), Speed, -1, TEXT("in the building's window here"));
				return EStep::Next;
			}));
			R.Steps.Add([](FRun& Self)
			{
				Cast<AFGHUD>(Self.GetPlayer()->GetHUD())->GetGameUI()->PopAllWidgets();
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(10));
		};
		// 2 + 1 + 2 in, 1 out
		AddClockWindow(R, 200.0);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Set 4 buildings to 200%"));
		AddCheckMessage(R, S, TEXT("taken from your inventory: 5, given back: 1"));
		AddChecks(R, [S, Before](FRun& Self)
		{
			const int32 Own = PlayerInventory(Self) ? PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard)) : -1;
			Self.Check(Own == 6, FString::Printf(TEXT("the player's shards: %d (want 6)"), Own));
			if (!Self.bClient)
			{
				for (int32 Index = 0; Index < 4; ++Index)
				{
					CheckClock(Self, S->Inside[Index].Get(), 2.0f, 2, FString::Printf(TEXT("Constructor %d"), Index));
				}
				CheckSloop(Self, FactoryAt(*S, 3), TEXT("at 200%"));
				CheckClock(Self, S->Controls[0].Get(), 1.25f, 1, TEXT("outside the area"));
				Self.Check(AllShards(Self, *S) == *Before, FString::Printf(TEXT("shards in all: %d, before %d"), AllShards(Self, *S), *Before));
			}
			return EStep::Next;
		});
		SeeInWindow(2.0f);
		// The same done by the game itself takes as many
		AddHost(R, [S](FRun& Self)
		{
			AFGBuildableFactory* Control = Cast<AFGBuildableFactory>(S->Controls[1].Get());
			const int32 Own = PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard));
			TMap<EPowerShardType, TPair<TSubclassOf<UFGPowerShardDescriptor>, float>> Want;
			Want.Add(EPowerShardType::PST_Overclock, { TSubclassOf<UFGPowerShardDescriptor>(Item(Asset::PowerShard).Get()), 2.0f });
			TMap<EPowerShardType, float> Reached;
			Control->TryFillPotentialInventory(GetCharacter(Self), Want, Reached, false);
			Self.Check(ShardsIn(Control) == 2 && PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard)) == Own - 2, FString::Printf(TEXT("the game's own filling for 200%% puts in %d shards, as the action"), ShardsIn(Control)));
			// No shard left that returning ones could join, no free slot
			SetOwnShards(Self, 0);
			FillOwnSlots(Self);
			return EStep::Next;
		});
		AddHost(R, [S, Before](FRun& Self)
		{
			*Before = AllShards(Self, *S);
			SnapshotCrates(Self, *S);
			return EStep::Next;
		});
		AddClockWindow(R, 50.0);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("Set 4 buildings to 50%"));
		AddCheckMessage(R, S, TEXT("taken from your inventory: 0, given back: 8"));
		AddHost(R, [S, Before, Others](FRun& Self)
		{
			for (int32 Index = 0; Index < 4; ++Index)
			{
				CheckClock(Self, S->Inside[Index].Get(), 0.5f, 0, FString::Printf(TEXT("Constructor %d"), Index));
			}
			CheckSloop(Self, FactoryAt(*S, 3), TEXT("at 50%"));
			const TArray<AFGCrate*> Crates = NewCrates(Self, *S);
			const FCratesSeen Seen = SeeCrates(Crates, Self.ActingPlace());
			Self.Check(Crates.Num() == 1 && Seen.All == 8 && Seen.Items.FindRef(Item(Asset::PowerShard)) == 8 && Seen.Far < 1500.0,
				FString::Printf(TEXT("inventory full: %d crate(s) with %d items (want 1 with 8 shards), %.0f cm from the player"), Crates.Num(), Seen.All, Seen.Far));
			Self.Check(AllShards(Self, *S) == *Before, FString::Printf(TEXT("shards in all: %d, before %d"), AllShards(Self, *S), *Before));
			Self.Check(OtherItems(Self) == *Others, FString::Printf(TEXT("items of the player who does not act: %d, before %d"), OtherItems(Self), *Others));
			return EStep::Next;
		});
		SeeInWindow(0.5f);
	}

	// (4): 7 shards needed, 3 there. Cancel, then "As far as they go"
	void AddSetClockMissing(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<int32> Before = MakeShared<int32>(0);
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			UnlockClock(Self);
			for (int32 Index = 0; Index < 4; ++Index)
			{
				Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Slot(Index), Asset::IronPlate, 0, 0));
				SetByHand(Self, Scene.Inside.Last().Get(), Index == 0 ? 1 : 0, Index == 0 ? 1.5f : Index == 3 ? 1.0f : 0.5f);
			}
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
			SetOwnShards(Self, 3);
		});
		R.Steps.Add([S, Before](FRun& Self)
		{
			*Before = AllShards(Self, *S);
			return EStep::Next;
		});
		const auto Ask = [&R](const TCHAR* Button, int32 Takes = 7, int32 Have = 3)
		{
			AddClockWindow(R, 200.0);
			AddOnWindow(R, TEXT("Widget_MessageYesNo"), [Button, Takes, Have](FRun& Self, UUserWidget* Window)
			{
				const UFGPopupWidget* Popup = ShownPopup(Self);
				const FString Body = PopupBody(Popup);
				FString All = Body;
				Window->WidgetTree->ForEachWidget([&All](UWidget* Each)
				{
					const UTextBlock* Text = Cast<UTextBlock>(Each);
					All += Text ? TEXT(" | ") + Text->GetText().ToString() : FString();
				});
				Self.Check(All.Contains(FString::Printf(TEXT("takes %d Power Shards"), Takes)) && All.Contains(FString::Printf(TEXT("you have %d."), Have)),
					FString::Printf(TEXT("the question has the numbers %d and %d: '%s'"), Takes, Have, *All));
				Self.Check(PressButton(Window, Button), FString::Printf(TEXT("button %s pressed"), Button));
			});
		};
		Ask(TEXT("NoButton"));
		R.Steps.Add([S, Before](FRun& Self)
		{
			if (ActiveAction(Self) || TopWindow(Self))
			{
				return EStep::Wait;
			}
			for (int32 Index = 0; Index < 4; ++Index)
			{
				CheckClock(Self, S->Inside[Index].Get(), Index == 0 ? 1.5f : Index == 3 ? 1.0f : 0.5f, Index == 0 ? 1 : 0, FString::Printf(TEXT("Cancel, Constructor %d as before"), Index));
			}
			const int32 Own = PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard));
			Self.Check(Own == 3 && AllShards(Self, *S) == *Before, FString::Printf(TEXT("Cancel: the player's shards %d (want 3), in all %d (before %d)"), Own, AllShards(Self, *S), *Before));
			return EStep::Next;
		});
		Ask(TEXT("YesButton"));
		AddResultWindow(R, S);
		// The unpaid one that ran at 100% did not "already have" 200%
		AddCheckMessage(R, S, TEXT("1 of them only to 100%"));
		AddCheckMessage(R, S, TEXT("1 building stayed as before: there were not enough Power Shards for it."));
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(!S->Message.Contains(TEXT("already")), TEXT("no building 'already had it'"));
			return EStep::Next;
		});
		AddCheckMessage(R, S, TEXT("taken from your inventory: 3, given back: 0"));
		R.Steps.Add([S, Before](FRun& Self)
		{
			int32 Full = 0, Plain = 0;
			for (const TWeakObjectPtr<AFGBuildable>& Each : S->Inside)
			{
				const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Each.Get());
				Full += Factory && Factory->GetPendingPotential() == 2.0f && ShardsIn(Factory) == 2 ? 1 : 0;
				Plain += Factory && Factory->GetPendingPotential() == 1.0f && ShardsIn(Factory) == 0 ? 1 : 0;
			}
			const int32 Own = PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard));
			Self.Check(Full == 2 && Plain == 2, FString::Printf(TEXT("as far as they go: %d at 200%% with 2 shards (want 2), %d at 100%% with none (want 2)"), Full, Plain));
			Self.Check(Own == 0 && AllShards(Self, *S) == *Before, FString::Printf(TEXT("the player's shards %d (want 0), in all %d (before %d)"), Own, AllShards(Self, *S), *Before));
			return EStep::Next;
		});
		// Again, with no shard from the start: the same sentence has to be true
		Ask(TEXT("YesButton"), 4, 0);
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("2 buildings stayed as before: there were not enough Power Shards for them."));
		AddCheckMessage(R, S, TEXT("taken from your inventory: 0, given back: 0"));
	}

	// Machines dismantled while the job runs: their shards were refunded with them and must not come a second time
	void AddSetClockDismantle(FRun& R)
	{
		static constexpr int32 Count = 25;
		static constexpr int32 Gone = 10;
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			UnlockClock(Self);
			for (int32 Index = 0; Index < Count; ++Index)
			{
				Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Center + FVector(-2800.0 + (Index % 5) * 1400.0, -2800.0 + (Index / 5) * 1400.0, 0.0), Asset::IronPlate, 0, 0));
				SetByHand(Self, Scene.Inside.Last().Get(), 3, 2.5f);
			}
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
			SetOwnShards(Self, 0);
		});
		R.Steps.Add([S](FRun& Self)
		{
			SetBudget(0.0f);
			Self.Step(TEXT("request 313: 100% for 25 Constructors with 3 shards each, a budget of 0 ms"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerSetClock(313, S->Area, 100.0f, false);
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			if (PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard)) < 9)
			{
				return EStep::Wait;
			}
			int32 Taken = 0;
			for (const TWeakObjectPtr<AFGBuildable>& Each : S->Inside)
			{
				if (Taken < Gone && Each.IsValid() && ShardsIn(Each.Get()) == 3)
				{
					IFGDismantleInterface::Execute_Dismantle(Each.Get());
					Taken += Each.IsValid() && Each->GetIsDismantled() ? 1 : 0;
				}
			}
			Self.Check(Taken == Gone, FString::Printf(TEXT("dismantled in the middle of the job, still in the world: %d (want %d)"), Taken, Gone));
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			const FAreaActionsResult* Result = S->Results.Find(313);
			if (!Result)
			{
				return EStep::Wait;
			}
			SetBudget(2.0f);
			const int32 Own = PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard));
			Self.Check(Result->Buildings == Count - Gone && Result->ShardsGiven == 3 * (Count - Gone) && Own == 3 * (Count - Gone), FString::Printf(TEXT("buildings set %d (want %d), shards given back %d, with the player %d (want %d)"),
				Result->Buildings, Count - Gone, Result->ShardsGiven, Own, 3 * (Count - Gone)));
			return EStep::Next;
		});
	}

	// (7) and the user's decision of 2027-01-01: without the unlock nothing changes, at 50% as at 150%
	void AddSetClockLocked(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			const AFGUnlockSubsystem* Unlocks = AFGUnlockSubsystem::Get(Self.GetWorld());
			Self.Check(Unlocks && !Unlocks->GetIsBuildingOverclockUnlocked(), TEXT("overclocking is not unlocked"));
			for (int32 Index = 0; Index < 2; ++Index)
			{
				Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Slot(Index), Asset::IronPlate, 0, 0));
			}
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
			SetOwnShards(Self, 5);
		});
		for (const double Percent : { 50.0, 150.0 })
		{
			AddClockWindow(R, Percent);
			AddResultWindow(R, S);
			AddCheckMessage(R, S, TEXT("not unlocked overclocking"));
			R.Steps.Add([S, Percent](FRun& Self)
			{
				for (const TWeakObjectPtr<AFGBuildable>& Each : S->Inside)
				{
					CheckClock(Self, Each.Get(), 1.0f, 0, FString::Printf(TEXT("%.0f%% refused, Constructor as before"), Percent));
				}
				const int32 Own = PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard));
				Self.Check(Own == 5, FString::Printf(TEXT("the player's shards: %d (want 5)"), Own));
				return EStep::Next;
			});
		}
	}

	// One building a frame: a save in the middle, loaded; then the player dies in the middle. No shard is lost or made
	void AddSetClockSaveLoad(FRun& R)
	{
		static constexpr int32 Count = 25;
		const FString SaveName = TEXT("AATest_SaveDuringJob_SetClock");
		struct FState
		{
			TArray<FVector> Places;
			int32 SaveResult = -1;
			int32 DoneAtSave = 0;
			double Since = 0.0;
		};
		const auto Build = [](FRun& Self, FScene& Scene, FState& State)
		{
			UnlockClock(Self);
			State.Places.Reset();
			for (int32 Index = 0; Index < Count; ++Index)
			{
				Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Center + FVector(-2800.0 + (Index % 5) * 1400.0, -2800.0 + (Index / 5) * 1400.0, 0.0), Asset::IronPlate, 0, 0));
				State.Places.Add(Scene.Inside.Last()->GetActorLocation());
			}
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
			SetOwnShards(Self, 60);
		};
		const auto Done = [](const FScene& Scene)
		{
			return static_cast<int32>(Algo::CountIf(Scene.Inside, [](const TWeakObjectPtr<AFGBuildable>& Each) { return ShardsIn(Each.Get()) == 2; }));
		};
		// Each whole: 200% with 2 shards or 100% with none
		const auto CheckWhole = [](FRun& Self, const TArray<AFGBuildable*>& All, int32& OutFull, int32& OutShards)
		{
			int32 Plain = 0;
			for (const AFGBuildable* Each : All)
			{
				const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Each);
				OutShards += ShardsIn(Each);
				OutFull += Factory && Factory->GetPendingPotential() == 2.0f && ShardsIn(Each) == 2 ? 1 : 0;
				Plain += Factory && Factory->GetPendingPotential() == 1.0f && ShardsIn(Each) == 0 ? 1 : 0;
			}
			Self.Check(OutFull > 0 && Plain > 0 && OutFull + Plain == Count, FString::Printf(TEXT("%d at 200%% with 2 shards, %d at 100%% with none, of %d"), OutFull, Plain, Count));
		};
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FState> J = MakeShared<FState>();
		AddScene(R, S, 4000.0, [Build, J](FRun& Self, FScene& Scene) { Build(Self, Scene, *J); });
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(AllShards(Self, *S) == 60, FString::Printf(TEXT("shards in all: %d (want 60)"), AllShards(Self, *S)));
			SetBudget(0.0f);
			Self.Step(TEXT("request 311: 200% for 25 Constructors with a budget of 0 ms"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerSetClock(311, S->Area, 200.0f, false);
			return EStep::Next;
		});
		R.Steps.Add([S, J, Done, SaveName](FRun& Self)
		{
			J->DoneAtSave = Done(*S);
			if (J->DoneAtSave < Count / 2)
			{
				return EStep::Wait;
			}
			Self.Step(FString::Printf(TEXT("saving %s with %d of %d done"), *SaveName, J->DoneAtSave, Count));
			UFGSaveSession::Get(Self.GetWorld())->SaveGame(SaveName, FOnSaveGameComplete::CreateLambda([J](bool bOk, const FText&, void*) { J->SaveResult = bOk ? 1 : 0; }), nullptr);
			return EStep::Next;
		});
		R.Steps.Add([S, J](FRun& Self)
		{
			const FAreaActionsResult* Result = S->Results.Find(311);
			if (J->SaveResult < 0 || !Result)
			{
				return EStep::Wait;
			}
			SetBudget(2.0f);
			Self.Check(J->SaveResult == 1 && J->DoneAtSave < Count, FString::Printf(TEXT("the save came mid-job: %d of %d done"), J->DoneAtSave, Count));
			Self.Check(Result->Code == EAreaActionsResultCode::Ok && Result->Buildings == Count && Result->ShardsTaken == 2 * Count && AllShards(Self, *S) == 60,
				FString::Printf(TEXT("job done: code %d, buildings %d, shards taken %d, in all %d (want 60)"), static_cast<int32>(Result->Code), Result->Buildings, Result->ShardsTaken, AllShards(Self, *S)));
			return EStep::Next;
		});
		AddLoad(R, SaveName);
		R.Steps.Add([J, CheckWhole](FRun& Self)
		{
			TArray<AFGBuildable*> All;
			for (const FVector& At : J->Places)
			{
				All.Add(FindActor(Self.GetWorld(), LoadClass<AFGBuildable>(nullptr, Asset::Constructor), At));
			}
			int32 Full = 0, In = 0;
			CheckWhole(Self, All, Full, In);
			const int32 Rest = ItemsEverywhere(Self).FindRef(Item(Asset::PowerShard));
			Self.Check(In + Rest == 60, FString::Printf(TEXT("loaded: %d shards in the buildings + %d with the player and in crates = %d (want 60)"), In, Rest, In + Rest));
			return EStep::Next;
		});
		AddDeleteSave(R, SaveName);
		FSceneRef D = MakeShared<FScene>();
		TSharedRef<FState> K = MakeShared<FState>();
		AddScene(R, D, 4000.0, [Build, K](FRun& Self, FScene& Scene) { Build(Self, Scene, *K); }, 15000.0);
		TSharedRef<int32> Before = MakeShared<int32>(0);
		TSharedRef<int32> Finished = MakeShared<int32>(0);
		R.Steps.Add([D, Before, Finished](FRun& Self)
		{
			*Before = AllShards(Self, *D);
			*Finished = AAreaActionsServerSubsystem::FinishedJobs;
			SetBudget(0.0f);
			Self.Step(TEXT("request 312: 200% for 25 Constructors, the player dies in the middle"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerSetClock(312, D->Area, 200.0f, false);
			return EStep::Next;
		});
		R.Steps.Add([D, K, Done](FRun& Self)
		{
			if (Done(*D) < Count / 2)
			{
				return EStep::Wait;
			}
			GetCharacter(Self)->GetHealthComponent()->Kill();
			K->Since = Self.Now();
			Self.Check(!GetCharacter(Self)->IsAliveAndWell(), FString::Printf(TEXT("the player is dead, %d of %d done"), Done(*D), Count));
			return EStep::Next;
		});
		R.Steps.Add([D, K, Before, Finished, CheckWhole](FRun& Self)
		{
			if (AAreaActionsServerSubsystem::FinishedJobs == *Finished || Self.Now() - K->Since < 3.0)
			{
				return EStep::Wait;
			}
			SetBudget(2.0f);
			TArray<AFGBuildable*> All;
			Algo::Transform(D->Inside, All, [](const TWeakObjectPtr<AFGBuildable>& Each) { return Each.Get(); });
			int32 Full = 0, In = 0;
			CheckWhole(Self, All, Full, In);
			Self.Check(AllShards(Self, *D) == *Before, FString::Printf(TEXT("after the death: shards in all %d, before %d"), AllShards(Self, *D), *Before));
			return EStep::Next;
		});
	}

	// (9): 2000 machines to 150% and back, every shard moves
	void AddSetClockLarge(FRun& R)
	{
		constexpr int32 Columns = 50;
		constexpr int32 Rows = 40;
		constexpr double Spacing = 1000.0;
		FSceneRef S = MakeShared<FScene>();
		AddEquipTool(R);
		R.Steps.Add([S](FRun& Self)
		{
			UnlockClock(Self);
			PlaceScene(Self, *S, Columns * Spacing / 2.0, 2000.0);
			S->Center.Z += 2000.0;
			S->Area.MinZ = S->Center.Z - 500.0;
			S->Area.MaxZ = S->Center.Z + 500.0;
			PlayerInventory(Self)->Resize(200);
			SetOwnShards(Self, Columns * Rows);
			ListenResults(Self, S);
			return EStep::Next;
		});
		for (int32 Batch = 0; Batch < Columns * Rows / 100; ++Batch)
		{
			R.Steps.Add([S, Batch](FRun& Self)
			{
				for (int32 Index = Batch * 100; Index < (Batch + 1) * 100; ++Index)
				{
					const FVector At = S->Center + FVector((Index % Columns - Columns / 2.0 + 0.5) * Spacing, (Index / Columns - Rows / 2.0 + 0.5) * Spacing, 0.0);
					S->Inside.Add(SpawnMachine(Self, Asset::Constructor, At, Asset::IronPlate, 0, 0));
				}
				return EStep::Next;
			});
		}
		R.Steps.Add(WaitFrames(30));
		for (const bool bUp : { true, false })
		{
			const int32 Id = bUp ? 211 : 212;
			R.Steps.Add([S, bUp, Id](FRun& Self)
			{
				Self.Check(S->Inside.Num() == Columns * Rows && AllValid(S->Inside) && AllShards(Self, *S) == Columns * Rows, FString::Printf(TEXT("%d machines, %d shards"), S->Inside.Num(), AllShards(Self, *S)));
				Self.MaxFrameMs = 0.0;
				Self.MaxModMs = 0.0;
				Self.bMeasureFrames = true;
				Self.Step(FString::Printf(TEXT("request %d: %d%% for 2000 machines"), Id, bUp ? 150 : 100));
				UAreaActionsRCO::Of(Self.GetPlayer())->ServerSetClock(Id, S->Area, bUp ? 150.0f : 100.0f, false);
				return EStep::Next;
			});
			R.Steps.Add([S, Id](FRun& Self)
			{
				if (!S->Results.Contains(Id))
				{
					return EStep::Wait;
				}
				Self.bMeasureFrames = false;
				return EStep::Next;
			});
			R.Steps.Add([S, bUp, Id](FRun& Self)
			{
				const FAreaActionsResult& Result = S->Results[Id];
				const int32 Moved = bUp ? Result.ShardsTaken : Result.ShardsGiven;
				Self.Check(Result.Code == EAreaActionsResultCode::Ok && Result.Buildings == Columns * Rows && Moved == Columns * Rows,
					FString::Printf(TEXT("result: code %d, buildings %d, shards moved %d"), static_cast<int32>(Result.Code), Result.Buildings, Moved));
				const int32 Right = Algo::CountIf(S->Inside, [bUp](const TWeakObjectPtr<AFGBuildable>& Each)
				{
					const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Each.Get());
					return Factory && Factory->GetPendingPotential() == (bUp ? 1.5f : 1.0f) && ShardsIn(Factory) == (bUp ? 1 : 0);
				});
				Self.Check(Right == Columns * Rows && AllShards(Self, *S) == Columns * Rows, FString::Printf(TEXT("machines set: %d, shards in all %d"), Right, AllShards(Self, *S)));
				Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("longest frame of the mod's part during the job: %.1f ms (W5: 200); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
				return EStep::Next;
			});
		}
	}

	// Two players set the clock speed of the same 300 machines at once, the host 150%, the client 50%. With -AATestStealShard one shard is
	// taken away on purpose: the count has to say so
	void AddSetClockBoth(FRun& R)
	{
		constexpr int32 Columns = 20;
		constexpr int32 Rows = 15;
		constexpr double Spacing = 1000.0;
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<int32> Before = MakeShared<int32>(0);
		TSharedRef<TMap<int32, FAreaActionsResult>> HostResults = MakeShared<TMap<int32, FAreaActionsResult>>();
		R.OwnWindows = 1;
		AddEquipTool(R);
		AddHost(R, GiveOtherTool);
		AddBoth(R, [S](FRun& Self)
		{
			PlaceScene(Self, *S, Columns * Spacing / 2.0, 2000.0);
			S->Center.Z += 2000.0;
			S->Area.MinZ = S->Center.Z - 500.0;
			S->Area.MaxZ = S->Center.Z + 500.0;
			if (Self.bClient)
			{
				ListenResults(Self, S);
			}
			return EStep::Next;
		});
		Mark(R, ESide::Host);
		for (int32 Batch = 0; Batch < Columns * Rows / 100; ++Batch)
		{
			R.Steps.Add([S, Batch](FRun& Self)
			{
				UnlockClock(Self);
				// Shards in each at the start: 0, 1 or 3
				static constexpr int32 Start[] = { 0, 1, 3 };
				static constexpr float StartSpeed[] = { 1.0f, 1.5f, 2.5f };
				for (int32 Index = Batch * 100; Index < (Batch + 1) * 100; ++Index)
				{
					const FVector At = S->Center + FVector((Index % Columns - Columns / 2.0 + 0.5) * Spacing, (Index / Columns - Rows / 2.0 + 0.5) * Spacing, 0.0);
					S->Inside.Add(SpawnMachine(Self, Asset::Constructor, At, Asset::IronPlate, 0, 0));
					SetByHand(Self, S->Inside.Last().Get(), Start[Index % 3], StartSpeed[Index % 3]);
				}
				return EStep::Next;
			});
		}
		R.Steps.Add(WaitSeconds(3.0));
		R.Steps.Add([S, Before, HostResults](FRun& Self)
		{
			AFGCharacterPlayer* Own = Self.GetLocalPlayer() ? Cast<AFGCharacterPlayer>(Self.GetLocalPlayer()->GetPawn()) : nullptr;
			UAreaActionsRCO* Rco = Own ? UAreaActionsRCO::Of(Self.GetLocalPlayer()) : nullptr;
			if (!Self.Check(Rco && PlayerInventory(Self), TEXT("the host's own player and the client's")))
			{
				return EStep::Next;
			}
			PlayerInventory(Self)->Resize(200);
			SetOwnShards(Self, 5);
			Own->GetInventory()->Resize(200);
			for (int32 Each = 0; Each < Columns * Rows; ++Each)
			{
				Own->GetInventory()->AddStack(FInventoryStack(1, Item(Asset::PowerShard)), true);
			}
			Rco->OnResult.AddLambda([HostResults](int32 Id, const FAreaActionsResult& Result) { HostResults->Add(Id, Result); });
			*Before = AllShards(Self, *S);
			Self.Check(AllValid(S->Inside) && *Before == 400 + 300 + 5, FString::Printf(TEXT("%d machines, shards in all %d (want 705)"), S->Inside.Num(), *Before));
			// One building a frame for each job
			SetBudget(0.0f);
			Self.Step(TEXT("request 421 of the host: 150% for 300 machines"));
			Rco->ServerSetClock(421, S->Area, 150.0f, false);
			return EStep::Next;
		});
		Mark(R, ESide::Client);
		R.Steps.Add([S](FRun& Self)
		{
			Self.Step(TEXT("request 422 of the client: 50% for the same machines"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerSetClock(422, S->Area, 50.0f, false);
			return EStep::Next;
		});
		Mark(R, ESide::Host);
		R.Steps.Add([HostResults](FRun& Self)
		{
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			if (Server->NumJobs() < 2 && HostResults->IsEmpty())
			{
				return EStep::Wait;
			}
			Self.Check(Server->NumJobs() == 2 && HostResults->IsEmpty(), FString::Printf(TEXT("both jobs run at once: %d, the host's ended %d"), Server->NumJobs(), HostResults->Num()));
			if (FParse::Param(FCommandLine::Get(), TEXT("AATestStealShard")))
			{
				PlayerInventory(Self)->Remove(Item(Asset::PowerShard), 1);
				Self.Step(TEXT("one shard of the client's taken away on purpose"));
			}
			return EStep::Next;
		});
		R.Steps.Add([S, Before, HostResults](FRun& Self)
		{
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			if (Server->NumJobs() > 0 || HostResults->IsEmpty())
			{
				return EStep::Wait;
			}
			SetBudget(2.0f);
			int32 Fast = 0, Slow = 0;
			for (const TWeakObjectPtr<AFGBuildable>& Each : S->Inside)
			{
				const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Each.Get());
				Fast += Factory && Factory->GetPendingPotential() == 1.5f && ShardsIn(Factory) == 1 ? 1 : 0;
				Slow += Factory && Factory->GetPendingPotential() == 0.5f && ShardsIn(Factory) == 0 ? 1 : 0;
			}
			Self.Check(Fast + Slow == Columns * Rows, FString::Printf(TEXT("machines at 150%% with 1 shard %d, at 50%% with none %d (want 300 together)"), Fast, Slow));
			const int32 Now = AllShards(Self, *S);
			Self.Check(Now == *Before, FString::Printf(TEXT("shards in the machines, both inventories and crates: %d, before %d"), Now, *Before));
			const FAreaActionsResult* Result = HostResults->Find(421);
			Self.Check(Result && Result->Code == EAreaActionsResultCode::Ok && Result->Buildings + Result->Already + Result->Skipped == Columns * Rows,
				FString::Printf(TEXT("the host's result: code %d, set %d, already %d, skipped %d"), Result ? static_cast<int32>(Result->Code) : -1, Result ? Result->Buildings : 0, Result ? Result->Already : 0, Result ? Result->Skipped : 0));
			return EStep::Next;
		});
		Mark(R, ESide::Client);
		R.Steps.Add([S](FRun& Self)
		{
			const FAreaActionsResult* Result = S->Results.Find(422);
			if (!Result)
			{
				return EStep::Wait;
			}
			Self.Check(Result->Code == EAreaActionsResultCode::Ok && Result->Buildings + Result->Already + Result->Skipped == Columns * Rows && !S->Results.Contains(421),
				FString::Printf(TEXT("the client's result: code %d, set %d, already %d, skipped %d"), static_cast<int32>(Result->Code), Result->Buildings, Result->Already, Result->Skipped));
			return EStep::Next;
		});
	}

	// (10): the client leaves in the middle; the buildings it paid for stay set, the others stay as they were
	void AddDisconnectClock(FRun& R)
	{
		constexpr int32 Columns = 50;
		constexpr int32 Rows = 20;
		constexpr double Spacing = 1000.0;
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<int32> JobsBefore = MakeShared<int32>(0);
		TSharedRef<TWeakObjectPtr<AFGCharacterPlayer>> Leaver = MakeShared<TWeakObjectPtr<AFGCharacterPlayer>>();
		AddEquipTool(R);
		AddBoth(R, [S](FRun& Self)
		{
			PlaceScene(Self, *S, Columns * Spacing / 2.0, 2000.0);
			S->Center.Z += 2000.0;
			S->Area.MinZ = S->Center.Z - 500.0;
			S->Area.MaxZ = S->Center.Z + 500.0;
			return EStep::Next;
		});
		Mark(R, ESide::Host);
		for (int32 Batch = 0; Batch < Columns * Rows / 100; ++Batch)
		{
			R.Steps.Add([S, Batch](FRun& Self)
			{
				for (int32 Index = Batch * 100; Index < (Batch + 1) * 100; ++Index)
				{
					const FVector At = S->Center + FVector((Index % Columns - Columns / 2.0 + 0.5) * Spacing, (Index / Columns - Rows / 2.0 + 0.5) * Spacing, 0.0);
					S->Inside.Add(SpawnMachine(Self, Asset::Constructor, At, Asset::IronPlate, 0, 0));
				}
				return EStep::Next;
			});
		}
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([S, JobsBefore, Leaver](FRun& Self)
		{
			UnlockClock(Self);
			PlayerInventory(Self)->Resize(200);
			SetOwnShards(Self, Columns * Rows);
			*Leaver = GetCharacter(Self);
			SetBudget(0.0f);
			*JobsBefore = AAreaActionsServerSubsystem::FinishedJobs;
			SnapshotCrates(Self, *S);
			Self.Check(AllValid(S->Inside) && AllShards(Self, *S) == Columns * Rows, FString::Printf(TEXT("%d machines built, the client has %d shards"), S->Inside.Num(), AllShards(Self, *S)));
			return EStep::Next;
		});
		Mark(R, ESide::Client);
		R.Steps.Add([S](FRun& Self)
		{
			Self.Step(TEXT("request 411: 150% for 1000 machines"));
			UAreaActionsRCO::Of(Self.GetPlayer())->ServerSetClock(411, S->Area, 150.0f, false);
			return EStep::Next;
		});
		// The job first looks at every building; the client's shards go down once it changes them
		R.Steps.Add([](FRun& Self)
		{
			return PlayerInventory(Self)->GetNumItems(Item(Asset::PowerShard)) > Columns * Rows - 50 ? EStep::Wait : EStep::Next;
		});
		AddClientLeaves(R, TEXT("in the middle of its SetClock job"));
		R.Steps.Add([S, JobsBefore, Leaver](FRun& Self)
		{
			const AAreaActionsServerSubsystem* Server = AAreaActionsServerSubsystem::Get(Self.GetWorld());
			if (Server && Server->NumJobs() > 0)
			{
				return EStep::Wait;
			}
			SetBudget(2.0f);
			int32 Full = 0, Plain = 0;
			for (const TWeakObjectPtr<AFGBuildable>& Each : S->Inside)
			{
				const AFGBuildableFactory* Factory = Cast<AFGBuildableFactory>(Each.Get());
				Full += Factory && Factory->GetPendingPotential() == 1.5f && ShardsIn(Factory) == 1 ? 1 : 0;
				Plain += Factory && Factory->GetPendingPotential() == 1.0f && ShardsIn(Factory) == 0 ? 1 : 0;
			}
			const int32 Finished = AAreaActionsServerSubsystem::FinishedJobs - *JobsBefore;
			Self.Check(Full > 0 && Plain > 0 && Full + Plain == Columns * Rows && Finished == 1, FString::Printf(TEXT("the client left: %d at 150%% with 1 shard, %d at 100%% with none, jobs ended %d"), Full, Plain, Finished));
			const UFGInventoryComponent* Inventory = Leaver->IsValid() ? (*Leaver)->GetInventory() : nullptr;
			const int32 Own = Inventory ? Inventory->GetNumItems(Item(Asset::PowerShard)) : -1;
			// Without the character its inventory cannot be read: the line then says so
			Self.Check(Own < 0 || (Own == Columns * Rows - Full && AllShards(Self, *S) == Columns * Rows), FString::Printf(TEXT("the leaver's shards: %d (want %d, -1: the inventory is gone), in all %d"), Own, Columns * Rows - Full, AllShards(Self, *S)));
			return EStep::Next;
		});
		AddHostGoesOn(R);
	}

	// AA-050 point 4: the client copies, the server checks the copies, writes down what it expects and saves; ServerRestart checks it in
	// the server's next process
	const TCHAR* const RestartSave = TEXT("AATest_ServerRestart");

	FString RestartFile()
	{
		return FPaths::ProjectSavedDir() / TEXT("AATest_ServerRestart.txt");
	}

	void AddServerSave(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		TSharedRef<int32> Saved = MakeShared<int32>(-1);
		AddCopyScene(R, S, C, BuildBasic);
		AddCopy(R, S, C, FVector(20, 0, 0), 0.0, false);
		AddCheckMessage(R, S, TEXT("Copied 10 buildings."));
		AddChecks(R, [C](FRun& Self)
		{
			CheckCopies(Self, *C, true, TEXT("copied"));
			return EStep::Next;
		});
		// AA-146 (10): the client's clock speed and shards in the server's save
		AddHost(R, [](FRun& Self)
		{
			UnlockClock(Self);
			SetOwnShards(Self, 6);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		AddClockWindow(R, 150.0);
		AddResultWindow(R, S);
		AddHost(R, [S, C, Saved](FRun& Self)
		{
			TArray<FString> Lines;
			for (const TWeakObjectPtr<AFGBuildable>& Each : S->Inside)
			{
				if (Each.IsValid() && Each->IsA<AFGBuildableManufacturer>())
				{
					CheckClock(Self, Each.Get(), 1.5f, 1, TEXT("the Constructor before the save"));
					Lines.Add(FString::Printf(TEXT("Clock\t%s"), *Each->GetActorLocation().ToString()));
				}
			}
			Self.Check(Lines.Num() == 1, FString::Printf(TEXT("Constructors with a clock speed to find again: %d"), Lines.Num()));
			Lines.Add(FString::Printf(TEXT("Copy\t%s\t%s\t%s"), *C->Delta.ToString(), *FString::SanitizeFloat(C->Yaw), *C->Pivot.ToString()));
			for (const FPiece& Piece : C->Pattern)
			{
				Lines.Add(FString::Printf(TEXT("Piece\t%d\t%s\t%s\t%s\t%s"), Piece.bLightweight ? 1 : 0, *FString::SanitizeFloat(Piece.BeamLength), *Piece.ClassPath,
					Piece.RecipePath.IsEmpty() ? TEXT("-") : *Piece.RecipePath, *Piece.Transform.ToString()));
			}
			Self.Check(FFileHelper::SaveStringArrayToFile(Lines, *RestartFile()), FString::Printf(TEXT("expected copies written to %s: %d pieces"), *RestartFile(), C->Pattern.Num()));
			Self.Step(FString::Printf(TEXT("saving %s"), RestartSave));
			UFGSaveSession::Get(Self.GetWorld())->SaveGame(RestartSave, FOnSaveGameComplete::CreateLambda([Saved](bool bOk, const FText& Error, void*)
			{
				*Saved = bOk ? 1 : 0;
				UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST save done: %d %s"), bOk, *Error.ToString());
			}), nullptr);
			return EStep::Next;
		});
		AddHost(R, [Saved](FRun& Self)
		{
			if (*Saved < 0)
			{
				return EStep::Wait;
			}
			Self.Check(*Saved == 1, FString::Printf(TEXT("the server saved %s"), RestartSave));
			return EStep::Next;
		});
	}

	// The mod's Error and Warning lines while it lives, both log categories (the C++ one and the Blueprints' one)
	struct FModLogCounter : public FOutputDevice
	{
		int32 Errors = 0;
		int32 Warnings = 0;
		FModLogCounter() { GLog->AddOutputDevice(this); }
		virtual ~FModLogCounter() override { GLog->RemoveOutputDevice(this); }
		virtual void Serialize(const TCHAR* V, ELogVerbosity::Type Verbosity, const FName& Category) override
		{
			if (Category == LogAreaActionsCpp.GetCategoryName() || Category == FName(TEXT("LogAreaActions")))
			{
				Errors += Verbosity <= ELogVerbosity::Error ? 1 : 0;
				Warnings += Verbosity == ELogVerbosity::Warning ? 1 : 0;
			}
		}
	};

	// AA-050 points 4 and 5, the dedicated server alone in its next process: ServerSave's copies stand with their data, then 5 minutes with
	// no player and no mod error, the world not paused
	void AddServerRestart(FRun& R)
	{
		FCopyRef C = MakeShared<FCopyState>();
		R.StepTimeoutSec = 420.0;
		R.Steps.Add(WaitCalm(30));
		R.Steps.Add([C](FRun& Self)
		{
			TArray<FString> Lines;
			if (!Self.Check(FFileHelper::LoadFileToStringArray(Lines, *RestartFile()) && !Lines.IsEmpty(), FString::Printf(TEXT("expected copies read from %s"), *RestartFile())))
			{
				return EStep::Next;
			}
			for (const FString& Line : Lines)
			{
				TArray<FString> Parts;
				Line.ParseIntoArray(Parts, TEXT("\t"), false);
				if (Parts.Num() == 2 && Parts[0] == TEXT("Clock"))
				{
					FVector At = FVector::ZeroVector;
					At.InitFromString(Parts[1]);
					CheckClock(Self, FindActor(Self.GetWorld(), LoadClass<AFGBuildable>(nullptr, Asset::Constructor), At), 1.5f, 1, TEXT("the Constructor after the server restart"));
				}
				else if (Parts.Num() == 4 && Parts[0] == TEXT("Copy"))
				{
					C->Delta.InitFromString(Parts[1]);
					LexFromString(C->Yaw, *Parts[2]);
					C->Pivot.InitFromString(Parts[3]);
				}
				else if (Parts.Num() == 6 && Parts[0] == TEXT("Piece"))
				{
					FPiece Piece;
					Piece.bLightweight = Parts[1] == TEXT("1");
					LexFromString(Piece.BeamLength, *Parts[2]);
					Piece.ClassPath = Parts[3];
					Piece.RecipePath = Parts[4] == TEXT("-") ? FString() : Parts[4];
					Piece.Transform.InitFromString(Parts[5]);
					Piece.Resolve();
					Piece.bIgnored = Piece.Class && AreaActionsBuildings::ShouldIgnore(Piece.Class);
					C->Pattern.Add(Piece);
				}
			}
			Self.Step(FString::Printf(TEXT("loaded world %s: %d pieces expected, copy moved by %s"), *Self.GetWorld()->GetMapName(), C->Pattern.Num(), *C->Delta.ToCompactString()));
			CheckCopies(Self, *C, true, TEXT("after the server restart"));
			return EStep::Next;
		});
		struct FIdle { TSharedPtr<FModLogCounter> Log; double Start = 0.0; double GameStart = 0.0; double LastReport = 0.0; };
		R.Steps.Add([Idle = MakeShared<FIdle>()](FRun& Self)
		{
			UWorld* World = Self.GetWorld();
			if (!Idle->Log)
			{
				Idle->Log = MakeShared<FModLogCounter>();
				Idle->Start = Idle->LastReport = Self.Now();
				Idle->GameStart = World->GetTimeSeconds();
				Self.Step(FString::Printf(TEXT("5 minutes with no player, net mode %d, players %d"), static_cast<int32>(World->GetNetMode()), World->GetNumPlayerControllers()));
			}
			if (Self.Now() - Idle->LastReport >= 60.0)
			{
				Idle->LastReport = Self.Now();
				Self.Step(FString::Printf(TEXT("idle %.0f s: game time %.0f s, mod errors %d, warnings %d, paused %d"), Self.Now() - Idle->Start, World->GetTimeSeconds() - Idle->GameStart,
					Idle->Log->Errors, Idle->Log->Warnings, World->IsPaused()));
			}
			if (Self.Now() - Idle->Start < 300.0)
			{
				return EStep::Wait;
			}
			const double Real = Self.Now() - Idle->Start;
			const double Game = World->GetTimeSeconds() - Idle->GameStart;
			Self.Check(Idle->Log->Errors == 0, FString::Printf(TEXT("%.0f s with no player: mod error lines %d (want 0), warnings %d"), Real, Idle->Log->Errors, Idle->Log->Warnings));
			Self.Check(World->GetNumPlayerControllers() == 0 && Game >= Real * 0.9, FString::Printf(TEXT("the server ran, not paused: game time %.0f s of %.0f s, players %d"), Game, Real,
				World->GetNumPlayerControllers()));
			Idle->Log.Reset();
			return EStep::Next;
		});
	}

	// A save for the dedicated server's runs: a new game with the player at the test place
	void AddServerBase(FRun& R)
	{
		TSharedRef<int32> Saved = MakeShared<int32>(-1);
		R.Steps.Add(WaitCalm(30));
		R.Steps.Add([Saved](FRun& Self)
		{
			UFGSaveSession::Get(Self.GetWorld())->SaveGame(TEXT("AATest_ServerBase"), FOnSaveGameComplete::CreateLambda([Saved](bool bOk, const FText&, void*) { *Saved = bOk ? 1 : 0; }), nullptr);
			return EStep::Next;
		});
		R.Steps.Add([Saved](FRun& Self)
		{
			if (*Saved < 0)
			{
				return EStep::Wait;
			}
			Self.Check(*Saved == 1, TEXT("saved AATest_ServerBase"));
			return EStep::Next;
		});
	}

	// ---- Chat 10: the extras (AA-060), the dismantle windows (AA-092), the tool's events (AA-096) ----

	UAreaActionsPopupBase* GetPopup(const FRun& R)
	{
		return Cast<UAreaActionsPopupBase>(ObjectValue(GetTool(R), TEXT("PopupWidget")));
	}

	int32 IntValue(UObject* Object, const TCHAR* Name)
	{
		FIntProperty* Property = Object ? FindFProperty<FIntProperty>(Object->GetClass(), Name) : nullptr;
		return Property ? Property->GetPropertyValue_InContainer(Object) : INDEX_NONE;
	}

	// The text one of the window's game buttons shows: the first text block inside it with a text, else what the button keeps in mText
	FString ButtonLabel(const UUserWidget* Window, const TCHAR* Name)
	{
		const UWidget* Found = Window ? Window->GetWidgetFromName(Name) : nullptr;
		FString Label;
		if (const UUserWidget* Button = Cast<UUserWidget>(Found); Button && Button->WidgetTree)
		{
			Button->WidgetTree->ForEachWidget([&Label](UWidget* Each)
			{
				if (const UTextBlock* Block = Cast<UTextBlock>(Each); Block && Label.IsEmpty())
				{
					Label = Block->GetText().ToString();
				}
			});
		}
		const FTextProperty* Text = Found && Label.IsEmpty() ? FindFProperty<FTextProperty>(Found->GetClass(), TEXT("mText")) : nullptr;
		return !Label.IsEmpty() ? Label : Text ? Text->GetPropertyValue_InContainer(Found).ToString() : FString(TEXT("<none>"));
	}

	void CallNoParams(UObject* Object, const TCHAR* Function)
	{
		if (UFunction* Fn = Object ? Object->FindFunction(Function) : nullptr; Fn && Fn->ParmsSize == 0)
		{
			Object->ProcessEvent(Fn, nullptr);
		}
	}

	// The menu, opened with the right mouse button when it is not open
	void AddOpenMenu(FRun& R)
	{
		R.Steps.Add([](FRun& Self)
		{
			if (!GetPopup(Self))
			{
				Self.Step(TEXT("right mouse button"));
				PressKey(Self, EKeys::RightMouseButton);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			UAreaActionsPopupBase* Popup = GetPopup(Self);
			Self.Check(Popup && Popup->IsInViewport(), FString::Printf(TEXT("menu open: %s"), *GetNameSafe(Popup)));
			return EStep::Next;
		});
	}

	void AddCloseMenu(FRun& R)
	{
		R.Steps.Add([](FRun& Self)
		{
			if (UAreaActionsPopupBase* Popup = GetPopup(Self))
			{
				Popup->CloseWindow();
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(!GetPopup(Self) || !GetPopup(Self)->IsInViewport(), TEXT("menu closed"));
			return EStep::Next;
		});
	}

	// The tool put away (the game's unequip); AddEquipTool takes it again
	void AddPutToolAway(FRun& R)
	{
		// The server puts it away, as it put it in hand; a client's own unequip stays in its game and the server keeps the tool in hand
		AddHost(R, [](FRun& Self)
		{
			AFGCharacterPlayer* Character = GetCharacter(Self);
			if (AAreaActionsEquipment* Tool = GetTool(Self); Character && Tool)
			{
				Character->UnequipEquipment(Tool);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		AddChecks(R, [](FRun& Self)
		{
			Self.Check(!GetTool(Self), TEXT("tool put away"));
			return EStep::Next;
		});
	}

	// AA-060 point 1: the menu's fly button. The acting game presses it and moves its character forward for 2 s by movement input (as the
	// keys do); the character must stay in the air and never be put back. The server's copy (host or dedicated server) flies too and is
	// where the client went. A second press walks again. Taking off without the tool in hand is refused by the server.
	struct FFly
	{
		FVector Start = FVector::ZeroVector;
		double Farthest = 0.0;
		double LowestZ = 0.0;
		double Since = 0.0;
		FVector ServerStart = FVector::ZeroVector;
		int32 RejectsBefore = 0;
	};

	void AddFly(FRun& R)
	{
		TSharedRef<FFly> F = MakeShared<FFly>();
		AddToolMenu(R);
		R.Steps.Add([](FRun& Self)
		{
			UAreaActionsPopupBase* Popup = GetPopup(Self);
			Self.Check(ButtonLabel(Popup, TEXT("FlyButton")) == TEXT("Enable flying"), FString::Printf(TEXT("fly button reads '%s'"), *ButtonLabel(Popup, TEXT("FlyButton"))));
			Self.Check(PressButton(Popup, TEXT("FlyButton")), TEXT("FlyButton pressed"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		AddChecks(R, [](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			const UCharacterMovementComponent* Movement = Character ? Character->GetCharacterMovement() : nullptr;
			Self.Check(Movement && Movement->MovementMode == MOVE_Flying && Movement->bCheatFlying, FString::Printf(TEXT("%s: the acting player's character flies (mode %d, cheat flying %d)"),
				Self.bClient ? TEXT("client") : Self.bMp ? TEXT("server") : TEXT("game"), Movement ? static_cast<int32>(Movement->MovementMode) : -1, Movement && Movement->bCheatFlying));
			return EStep::Next;
		});
		AddHost(R, [F](FRun& Self)
		{
			F->ServerStart = GetCharacter(Self)->GetActorLocation();
			return EStep::Next;
		});
		R.Steps.Add([F](FRun& Self)
		{
			AFGCharacterPlayer* Character = GetCharacter(Self);
			const FVector At = Character->GetActorLocation();
			if (F->Since == 0.0)
			{
				F->Since = Self.Now();
				F->Start = At;
				F->LowestZ = At.Z;
				// Up first, then along the camera's heading: a flying character goes where the input points
			}
			const double Elapsed = Self.Now() - F->Since;
			const FVector Heading = FRotator(0.0, Character->GetControlRotation().Yaw, 0.0).Vector();
			Character->AddMovementInput(Elapsed < 0.5 ? FVector::UpVector : Heading, 1.0f, true);
			const double Along = FVector::DotProduct(At - F->Start, Heading);
			F->Farthest = FMath::Max(F->Farthest, Along);
			F->LowestZ = FMath::Min(F->LowestZ, At.Z);
			if (Elapsed < 2.5)
			{
				return EStep::Wait;
			}
			Self.Step(FString::Printf(TEXT("flew from %s to %s"), *F->Start.ToCompactString(), *At.ToCompactString()));
			Self.Check(F->Farthest >= 400.0, FString::Printf(TEXT("the character moved %.0f cm along its heading (at least 400)"), F->Farthest));
			Self.Check(At.Z >= F->Start.Z - 30.0 && F->LowestZ >= F->Start.Z - 30.0, FString::Printf(TEXT("it did not fall: Z %.0f, lowest %.0f, start %.0f"), At.Z, F->LowestZ, F->Start.Z));
			Self.Check(Along >= F->Farthest - 50.0, FString::Printf(TEXT("never put back: ends %.0f cm out, farthest %.0f"), Along, F->Farthest));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		AddHost(R, [F](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			const double Moved = FVector::Dist2D(Character->GetActorLocation(), F->ServerStart);
			Self.Check(AAreaActionsEquipment::IsFlying(Character) && Moved >= 400.0, FString::Printf(TEXT("the server's copy of the character flies and moved %.0f cm (at least 400), at %s"),
				Moved, *Character->GetActorLocation().ToCompactString()));
			return EStep::Next;
		});
		AddOpenMenu(R);
		R.Steps.Add([](FRun& Self)
		{
			UAreaActionsPopupBase* Popup = GetPopup(Self);
			Self.Check(ButtonLabel(Popup, TEXT("FlyButton")) == TEXT("Disable flying"), FString::Printf(TEXT("fly button reads '%s'"), *ButtonLabel(Popup, TEXT("FlyButton"))));
			Self.Check(PressButton(Popup, TEXT("FlyButton")), TEXT("FlyButton pressed again"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		AddChecks(R, [](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			const UCharacterMovementComponent* Movement = Character ? Character->GetCharacterMovement() : nullptr;
			Self.Check(Movement && Movement->MovementMode != MOVE_Flying && !Movement->bCheatFlying, FString::Printf(TEXT("%s: walking again (mode %d)"),
				Self.bClient ? TEXT("client") : Self.bMp ? TEXT("server") : TEXT("game"), Movement ? static_cast<int32>(Movement->MovementMode) : -1));
			return EStep::Next;
		});
		AddCloseMenu(R);
		// Rule 4: the server takes nobody off the ground without the tool in hand
		AddPutToolAway(R);
		AddHost(R, [F](FRun& Self)
		{
			F->RejectsBefore = UAreaActionsRCO::RejectCount;
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			Self.Step(TEXT("asking the server to fly with no tool in hand"));
			UAreaActionsRCO::Of(Self.GetPlayer())->RequestFlying(true);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		AddHost(R, [F](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			Self.Check(UAreaActionsRCO::RejectCount - F->RejectsBefore == 1 && !AAreaActionsEquipment::IsFlying(Character), FString::Printf(TEXT("refused: reject lines %d (want 1), flying %d"),
				UAreaActionsRCO::RejectCount - F->RejectsBefore, AAreaActionsEquipment::IsFlying(Character)));
			return EStep::Next;
		});
	}

	// AA-101: the client switches its own character before it asks the server (ToggleFlying); a server that sees the tool put away refuses
	// and sends its state back, so the client walks again within 1 s
	void AddFlyReject(FRun& R)
	{
		TSharedRef<FFly> F = MakeShared<FFly>();
		AddEquipTool(R);
		AddPutToolAway(R);
		AddHost(R, [F](FRun& Self)
		{
			F->RejectsBefore = UAreaActionsRCO::RejectCount;
			return EStep::Next;
		});
		R.Steps.Add([F](FRun& Self)
		{
			// What ToggleFlying does on a client whose tool the server has already put away
			AFGCharacterPlayer* Character = GetCharacter(Self);
			if (Character && !Character->HasAuthority())
			{
				AAreaActionsEquipment::ApplyFlying(Character, true);
			}
			Self.Step(TEXT("asking the server to fly with the tool put away on the server"));
			UAreaActionsRCO::Of(Self.GetPlayer())->RequestFlying(true);
			F->Since = Self.Now();
			return EStep::Next;
		});
		R.Steps.Add([F](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			const UCharacterMovementComponent* Movement = Character ? Character->GetCharacterMovement() : nullptr;
			const bool bWalks = Movement && Movement->MovementMode != MOVE_Flying && !Movement->bCheatFlying;
			if (!bWalks && Self.Now() - F->Since < 1.0)
			{
				return EStep::Wait;
			}
			Self.Check(bWalks, FString::Printf(TEXT("%s: walking again after %.2f s (mode %d, cheat flying %d; want not flying within 1 s)"),
				Self.bClient ? TEXT("client") : TEXT("game"), Self.Now() - F->Since, Movement ? static_cast<int32>(Movement->MovementMode) : -1, Movement && Movement->bCheatFlying));
			return EStep::Next;
		});
		AddHost(R, [F](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			Self.Check(UAreaActionsRCO::RejectCount - F->RejectsBefore == 1 && !AAreaActionsEquipment::IsFlying(Character), FString::Printf(TEXT("refused: reject lines %d (want 1), server's copy flying %d"),
				UAreaActionsRCO::RejectCount - F->RejectsBefore, AAreaActionsEquipment::IsFlying(Character)));
			return EStep::Next;
		});
	}

	bool TutorialShown(const FRun& R)
	{
		const UUserWidget* Popup = GetPopup(R);
		const UWidget* Steps = Popup ? Popup->GetWidgetFromName(TEXT("TutorialWidget")) : nullptr;
		return Steps && Steps->GetVisibility() != ESlateVisibility::Collapsed && Steps->GetVisibility() != ESlateVisibility::Hidden;
	}

	// AA-133: the two links under the menu's lists, the same line twice, clear of the lists and the help; a click gives the address and the
	// test opens no browser
	void AddMenuLinks(FRun& R)
	{
		AddEquipTool(R);
		AddOpenMenu(R);
		R.Steps.Add(WaitFrames(10));
		const auto AddLayout = [&R](bool bHelp)
		{
			R.Steps.Add([bHelp](FRun& Self)
			{
				const UAreaActionsPopupBase* Popup = GetPopup(Self);
				// In the window's own units: the same in every resolution
				const auto BoxOf = [Popup](const UWidget* Widget)
				{
					const UWidget* Whole = Popup ? Popup->GetWidgetFromName(TEXT("MenuRoot")) : nullptr;
					const FGeometry Geometry = Widget ? Widget->GetCachedGeometry() : FGeometry(), Frame = Whole ? Whole->GetCachedGeometry() : FGeometry();
					return FBox2D(FVector2D(Frame.AbsoluteToLocal(Geometry.GetAbsolutePosition())), FVector2D(Frame.AbsoluteToLocal(Geometry.GetAbsolutePosition() + Geometry.GetAbsoluteSize())));
				};
				const auto Box = [Popup, BoxOf](const TCHAR* Name) { return BoxOf(Popup ? Popup->GetWidgetFromName(Name) : nullptr); };
				const FBox2D Root = Box(TEXT("MenuRoot")), Links = Box(TEXT("Links")), Help = Box(TEXT("TutorialWidget")), Discord = Box(TEXT("DiscordLink")), Trello = Box(TEXT("TrelloLink"));
				const FBox2D DiscordIcon = Box(TEXT("DiscordLinkIcon")), TrelloIcon = Box(TEXT("TrelloLinkIcon"));
				// The lists end where the help or, without it, the links begin
				const FBox2D Lists = [Popup, BoxOf]
				{
					const UWidget* List = NamedButtons(const_cast<UAreaActionsPopupBase*>(Popup), TEXT("Action_")).IsEmpty() ? nullptr : NamedButtons(const_cast<UAreaActionsPopupBase*>(Popup), TEXT("Action_"))[0];
					// Out of the list, its scroll box and the column, to the row of the two columns
					while (List && List->GetParent() && List->GetParent()->GetFName() != TEXT("MenuRoot"))
					{
						List = List->GetParent();
					}
					return BoxOf(List);
				}();
				Self.Check(TutorialShown(Self) == bHelp && Links.GetSize().Y > 20.0 && Links.Min.Y >= (bHelp ? Help : Lists).Max.Y - 1.0 && (!bHelp || Help.Min.Y >= Lists.Max.Y - 1.0)
					&& Links.Max.Y <= Root.Max.Y + 1.0 && Root.Max.X - Links.Max.X < 40.0 && Lists.GetSize().Y > 200.0, FString::Printf(
					TEXT("%s: lists %s, help %s, links %s in the window's %s"), bHelp ? TEXT("with the help") : TEXT("without the help"), *Lists.ToString(), *Help.ToString(), *Links.ToString(), *Root.ToString()));
				Self.Check(Trello.Min.Y >= Discord.Max.Y && FMath::Abs(Trello.Max.X - Discord.Max.X) <= 1.0 && FMath::Abs(Trello.GetSize().Y - Discord.GetSize().Y) <= 1.0
					&& FMath::Abs(DiscordIcon.GetSize().Y - TrelloIcon.GetSize().Y) <= 1.0 && DiscordIcon.GetSize().Y > 8.0 && DiscordIcon.GetSize().X > 8.0 && TrelloIcon.GetSize().X > 8.0,
					FString::Printf(TEXT("one line under the other: buttons %s and %s, icons %s and %s"), *Discord.ToString(), *Trello.ToString(), *DiscordIcon.GetSize().ToString(), *TrelloIcon.GetSize().ToString()));
				return EStep::Next;
			});
		};
		// The first menu shows the help by itself; Done hides it. The window is as high at every step of the help, lower without it, and
		// then the longer list ends right above the links
		AddLayout(true);
		TSharedRef<TArray<double>> Heights = MakeShared<TArray<double>>();
		TSharedRef<double> LeastGap = MakeShared<double>(1000.0);
		TSharedRef<bool> LineWithHelp = MakeShared<bool>(false);
		const auto Height = [](const FRun& Self)
		{
			const UAreaActionsPopupBase* Popup = GetPopup(Self);
			const UWidget* Frame = Popup ? Popup->GetFrame() : nullptr;
			return Frame ? static_cast<double>(Frame->GetCachedGeometry().GetLocalSize().Y) : 0.0;
		};
		// From the last action to the widget under the lists, in layout units: below 0 the list has to scroll
		const auto Gap = [](const FRun& Self, const TCHAR* Under)
		{
			UAreaActionsPopupBase* Popup = GetPopup(Self);
			double End = 0.0;
			for (const UUserWidget* Button : NamedButtons(Popup, TEXT("Action_")))
			{
				const FGeometry& Place = Button->GetCachedGeometry();
				End = FMath::Max(End, static_cast<double>(Place.GetAbsolutePosition().Y + Place.GetAbsoluteSize().Y));
			}
			const UWidget* Below = Popup ? Popup->GetWidgetFromName(Under) : nullptr;
			return Below ? (Below->GetCachedGeometry().GetAbsolutePosition().Y - End) / FMath::Max(0.01f, Below->GetCachedGeometry().Scale) : -1000.0;
		};
		for (int32 Step = 0; Step < 20; ++Step)
		{
			R.Steps.Add([Heights, Height, Gap, LeastGap, LineWithHelp](FRun& Self)
			{
				if (TutorialShown(Self))
				{
					const UWidget* Line = GetPopup(Self)->GetWidgetFromName(TEXT("LinksLine"));
					*LineWithHelp = *LineWithHelp || !Line || Line->IsVisible();
					*LeastGap = FMath::Min(*LeastGap, Gap(Self, TEXT("TutorialWidget")));
					Heights->Add(Height(Self));
					Self.Step(FString::Printf(TEXT("help step %d: the window %.1f high, from the last action to the help %.1f"), Heights->Num(), Heights->Last(), Gap(Self, TEXT("TutorialWidget"))));
					PressButton(GetPopup(Self), TEXT("TutorialNext"));
				}
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(5));
		}
		R.Steps.Add([Heights, Height, Gap, LeastGap, LineWithHelp](FRun& Self)
		{
			const double Least = Heights->IsEmpty() ? 0.0 : FMath::Min(*Heights), Most = Heights->IsEmpty() ? 0.0 : FMath::Max(*Heights), Without = Height(Self);
			Self.Check(Heights->Num() > 1 && Most - Least < 1.0 && Most <= 881.0, FString::Printf(TEXT("the window at the %d steps of the help: %.1f to %.1f high (at most 880)"), Heights->Num(), Least, Most));
			Self.Check(!TutorialShown(Self) && Without > 300.0 && Without < Least - 50.0, FString::Printf(TEXT("without the help %.1f high"), Without));
			// 17 is a list that does not scroll
			Self.Check(*LeastGap >= 15.0, FString::Printf(TEXT("all actions show with the help, from the last one to the help at least %.1f"), *LeastGap));
			const UWidget* Line = GetPopup(Self) ? GetPopup(Self)->GetWidgetFromName(TEXT("LinksLine")) : nullptr;
			Self.Check(!*LineWithHelp && Line && Line->IsVisible() && Gap(Self, TEXT("LinksLine")) >= 0.0 && Line->GetCachedGeometry().GetLocalSize().Y <= 3.0f,
				FString::Printf(TEXT("the line over the links: with the help %d (want 0), without it %d (want 1)"), *LineWithHelp, Line && Line->IsVisible()));
			const double Free = Gap(Self, TEXT("Links"));
			Self.Check(Free >= 0.0 && Free <= 40.0, FString::Printf(TEXT("from the last action to the links %.1f (0 to 40)"), Free));
			return EStep::Next;
		});
		AddLayout(false);
		R.Steps.Add([](FRun& Self)
		{
			UAreaActionsPopupBase* Popup = GetPopup(Self);
			const UPanelWidget* Links = Popup ? Cast<UPanelWidget>(Popup->GetWidgetFromName(TEXT("Links"))) : nullptr;
			const TCHAR* const Lines[] = { TEXT("Bug report or idea? Find me on Discord"), TEXT("Follow Area Actions Reborn's progress on Trello") };
			const TCHAR* const Names[] = { TEXT("DiscordLink"), TEXT("TrelloLink") };
			const TCHAR* const Urls[] = { TEXT("https://discord.com/users/156876867691872256"), TEXT("https://trello.com/b/ZQ3dgqzF/area-actions-reborn") };
			Self.Check(Links && Links->GetChildrenCount() == 2, TEXT("two lines"));
			for (int32 Index = 0; Links && Index < 2; ++Index)
			{
				TArray<FString> Words;
				TSet<float> Sizes;
				TFunction<void(const UWidget*)> Collect = [&Words, &Sizes, &Collect](const UWidget* Widget)
				{
					if (const UTextBlock* Text = Cast<UTextBlock>(Widget))
					{
						Words.Add(Text->GetText().ToString());
						Sizes.Add(Text->GetFont().Size);
					}
					const UPanelWidget* Panel = Cast<UPanelWidget>(Widget);
					for (int32 Child = 0; Panel && Child < Panel->GetChildrenCount(); ++Child)
					{
						Collect(Panel->GetChildAt(Child));
					}
				};
				Collect(Links->GetChildAt(Index));
				Self.Check(FString::Join(Words, TEXT(" ")) == Lines[Index] && Sizes.Num() == 1, FString::Printf(TEXT("line %d: '%s', font sizes %d (want 1)"), Index + 1, *FString::Join(Words, TEXT(" ")), Sizes.Num()));
				UAreaActionsPopupBase::LastLink.Reset();
				const bool bPressed = PressButton(Popup, Names[Index]);
				Self.Check(bPressed && UAreaActionsPopupBase::LastLink == Urls[Index], FString::Printf(TEXT("%s gives %s"), Names[Index], *UAreaActionsPopupBase::LastLink));
			}
			Self.Check(Popup && Popup->IsInViewport(), TEXT("the menu stays open after the clicks"));
			return EStep::Next;
		});
		AddCloseMenu(R);
	}

	FString SettingsText()
	{
		FString Text;
		FFileHelper::LoadFileToString(Text, *AreaActionsSettings::GetPath());
		return Text.Replace(TEXT("\r"), TEXT("")).Replace(TEXT("\n"), TEXT(" "));
	}

	// The menu opened after the tool was taken: the help shows by itself or not
	void AddCheckHelpOnOpen(FRun& R, bool bWant, const TCHAR* When)
	{
		AddOpenMenu(R);
		R.Steps.Add([bWant, When](FRun& Self)
		{
			Self.Check(TutorialShown(Self) == bWant, FString::Printf(TEXT("%s: the help %s by itself (want %s), step %d"), When, TutorialShown(Self) ? TEXT("shows") : TEXT("does not show"),
				bWant ? TEXT("shown") : TEXT("not shown"), IntValue(GetPopup(Self), TEXT("TutorialStep"))));
			return EStep::Next;
		});
	}

	// AA-060 point 2: the help in the menu, its Next, Prev and Done buttons; after Done it does not come back by itself (another taking of
	// the tool, a save and a load), the Help button shows it always. The player's settings file keeps Done.
	void AddTutorial(FRun& R)
	{
		AddEquipTool(R);
		AddCheckHelpOnOpen(R, true, TEXT("first menu"));
		R.Steps.Add([](FRun& Self)
		{
			UAreaActionsPopupBase* Popup = GetPopup(Self);
			const int32 Count = ArrayNum(Popup, TEXT("HelpMessages"));
			Self.Check(Count >= 2 && IntValue(Popup, TEXT("TutorialStep")) == 0, FString::Printf(TEXT("help steps %d, at step %d"), Count, IntValue(Popup, TEXT("TutorialStep"))));
			PressButton(Popup, TEXT("TutorialNext"));
			const int32 AfterNext = IntValue(Popup, TEXT("TutorialStep"));
			PressButton(Popup, TEXT("TutorialPrev"));
			const int32 AfterPrev = IntValue(Popup, TEXT("TutorialStep"));
			Self.Check(AfterNext == 1 && AfterPrev == 0, FString::Printf(TEXT("Next goes to step %d (want 1), Prev back to %d (want 0)"), AfterNext, AfterPrev));
			Self.Check(!SettingsText().Contains(TEXT("HelpDone=True")), FString::Printf(TEXT("before Done the settings file has no HelpDone: '%s'"), *SettingsText()));
			for (int32 Step = 0; Step < Count && TutorialShown(Self); ++Step)
			{
				PressButton(Popup, TEXT("TutorialNext"));
			}
			Self.Check(!TutorialShown(Self), TEXT("Done on the last step closes the help"));
			Self.Check(SettingsText().Contains(TEXT("HelpDone=True")), FString::Printf(TEXT("settings file %s: '%s'"), *AreaActionsSettings::GetPath(), *SettingsText()));
			return EStep::Next;
		});
		AddCloseMenu(R);
		AddPutToolAway(R);
		AddEquipTool(R);
		AddCheckHelpOnOpen(R, false, TEXT("tool taken again"));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(PressButton(GetPopup(Self), TEXT("HelpButton")) && TutorialShown(Self) && IntValue(GetPopup(Self), TEXT("TutorialStep")) == 0, TEXT("Help shows the help from its first step"));
			return EStep::Next;
		});
		AddCloseMenu(R);
		if (!R.bMp)
		{
			AddSaveAndLoad(R, TEXT("AATest_Tutorial"));
			AddEquipTool(R);
			AddCheckHelpOnOpen(R, false, TEXT("after a save and a load"));
			AddCloseMenu(R);
			AddDeleteSave(R, TEXT("AATest_Tutorial"));
		}
	}

	// AA-060 point 5: the tool's schematic is given in every world without research, has its icon, and its recipe is made at the Crafting
	// Bench or the Equipment Workshop; checked by the server and by a client
	void AddCheckSchematic(FRun& R, const TCHAR* When)
	{
		AddChecks(R, [When](FRun& Self)
		{
			UClass* Schematic = LoadClass<UFGSchematic>(nullptr, TEXT("/AreaActionsReborn/Schematic_AreaActions.Schematic_AreaActions_C"));
			TSubclassOf<UFGRecipe> ToolRecipe = LoadClass<UFGRecipe>(nullptr, TEXT("/AreaActionsReborn/Equipment/AreaActions/Recipe_AreaActions.Recipe_AreaActions_C"));
			AFGSchematicManager* Schematics = AFGSchematicManager::Get(Self.GetWorld());
			AFGRecipeManager* Recipes = AFGRecipeManager::Get(Self.GetWorld());
			Self.Check(Schematic && Schematics && Schematics->IsSchematicPurchased(Schematic), FString::Printf(TEXT("%s: schematic %s given"), When, *GetNameSafe(Schematic)));
			Self.Check(ToolRecipe && Recipes && Recipes->IsRecipeAvailable(ToolRecipe), FString::Printf(TEXT("%s: recipe %s available"), When, *GetNameSafe(ToolRecipe)));
			const FSlateBrush Icon = Schematic ? UFGSchematic::GetItemIcon(Schematic) : FSlateBrush();
			Self.Check(Icon.GetResourceObject() != nullptr, FString::Printf(TEXT("%s: schematic icon %s"), When, *GetNameSafe(Icon.GetResourceObject())));
			TArray<FString> Producers;
			for (const TSubclassOf<UObject>& Producer : ToolRecipe ? UFGRecipe::GetProducedIn(ToolRecipe) : TArray<TSubclassOf<UObject>>())
			{
				Producers.Add(GetNameSafe(Producer));
			}
			const FString Joined = FString::Join(Producers, TEXT(", "));
			// As in the original's recipe: the Equipment Workshop
			Self.Check(Joined.Contains(TEXT("Workshop")) || Joined.Contains(TEXT("WorkBench")), FString::Printf(TEXT("%s: the tool is made in %s"), When, *Joined));
			return EStep::Next;
		});
	}

	void AddSchematic(FRun& R)
	{
		AddCheckSchematic(R, TEXT("new game"));
		if (!R.bMp)
		{
			AddSaveAndLoad(R, TEXT("AATest_Schematic"));
			AddCheckSchematic(R, TEXT("loaded save"));
			AddDeleteSave(R, TEXT("AATest_Schematic"));
		}
	}

	// AA-060 point 6: the middle mouse button on a building, an actor and a lightweight, puts the Build Gun in hand building that class
	void AddMiddleMouseOn(FRun& R, TSharedRef<FVector> Target, const TCHAR* RecipeName, const TCHAR* What)
	{
		AddEquipTool(R);
		R.Steps.Add([Target](FRun& Self)
		{
			LookAt(Self, *Target);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		R.Steps.Add([What](FRun& Self)
		{
			Self.Step(FString::Printf(TEXT("middle mouse button on the %s"), What));
			PressKey(Self, EKeys::MiddleMouseButton);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(15));
		R.Steps.Add([RecipeName, What](FRun& Self)
		{
			AFGCharacterPlayer* Character = GetCharacter(Self);
			AFGBuildGun* Gun = Character ? Character->GetBuildGun() : nullptr;
			const UFGBuildGunStateBuild* Build = Gun ? Cast<UFGBuildGunStateBuild>(Gun->GetCurrentState()) : nullptr;
			const TSubclassOf<UFGRecipe> Active = Build ? Build->GetActiveRecipe() : nullptr;
			Self.Check(Gun && Gun->IsEquipped() && Active && Active->GetName().StartsWith(RecipeName), FString::Printf(TEXT("%s: Build Gun in hand %d, state %s, recipe %s (want %s)"), What,
				Gun && Gun->IsEquipped(), Gun ? *GetNameSafe(Gun->GetCurrentState()) : TEXT("-"), *GetNameSafe(Active), RecipeName));
			if (Gun && Gun->IsEquipped())
			{
				Character->ToggleBuildGun();
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
	}

	void AddMiddleMouse(FRun& R)
	{
		TSharedRef<FVector> Machine = MakeShared<FVector>(), Foundation = MakeShared<FVector>();
		AddEquipTool(R);
		R.Steps.Add([Machine, Foundation](FRun& Self)
		{
			APawn* Pawn = Self.GetPlayer()->GetPawn();
			const FVector Forward = Pawn->GetActorForwardVector();
			const FVector Right = FVector::CrossProduct(FVector::UpVector, Forward);
			FVector At;
			GroundBelow(Self.GetWorld(), Pawn->GetActorLocation() + Forward * 1500.0 - Right * 800.0, At);
			AFGBuildable* Constructor = SpawnGameBuildable(Self, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"), At + FVector(0, 0, 50));
			*Machine = At + FVector(0, 0, 300);
			GroundBelow(Self.GetWorld(), Pawn->GetActorLocation() + Forward * 1500.0 + Right * 800.0, At);
			AreaActionsBuildings::FSnapshot Piece;
			Piece.Class = GameClass(TEXT("Build_Foundation_8x1_01"));
			Piece.BuiltWith = RecipeOfClass(Self, Piece.Class, TEXT("Recipe_Foundation_8x1_01"));
			const bool bFoundation = Piece.Class && AreaActionsBuildings::Spawn(Self.GetWorld(), Piece, FTransform(At + FVector(0, 0, 50)));
			*Foundation = At + FVector(0, 0, 100);
			// A new game has neither recipe yet: the middle mouse button only offers what the player can build
			if (AFGRecipeManager* Recipes = AFGRecipeManager::Get(Self.GetWorld()))
			{
				for (const TCHAR* Name : { TEXT("Recipe_ConstructorMk1"), TEXT("Recipe_Foundation_8x1_01") })
				{
					if (const TSubclassOf<UFGRecipe> Made(GameClass(Name)); Made && !Recipes->IsRecipeAvailable(Made))
					{
						Recipes->AddAvailableRecipe(Made);
					}
				}
			}
			Self.Check(Constructor && bFoundation, FString::Printf(TEXT("a Constructor and a foundation in front: %d, %d"), Constructor != nullptr, bFoundation));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		AddMiddleMouseOn(R, Machine, TEXT("Recipe_ConstructorMk1"), TEXT("Constructor (actor)"));
		AddMiddleMouseOn(R, Foundation, TEXT("Recipe_Foundation_8x1_01"), TEXT("foundation (lightweight)"));
	}

	// AA-060 point 7: the selection comes back after the tool was put away and taken again, twice
	void AddSelectionBackup(FRun& R)
	{
		TSharedRef<TArray<FVector>> Before = MakeShared<TArray<FVector>>();
		AddEquipTool(R);
		AddThreeCorners(R);
		R.Steps.Add([Before](FRun& Self)
		{
			*Before = VectorArray(GetTool(Self), TEXT("CornerLocations"));
			Self.Check(Before->Num() == 3, FString::Printf(TEXT("corners before: %d"), Before->Num()));
			return EStep::Next;
		});
		for (int32 Round = 1; Round <= 2; ++Round)
		{
			AddPutToolAway(R);
			AddEquipTool(R);
			R.Steps.Add([Before, Round](FRun& Self)
			{
				AAreaActionsEquipment* Tool = GetTool(Self);
				const TArray<FVector> After = VectorArray(Tool, TEXT("CornerLocations"));
				bool bSame = After.Num() == Before->Num();
				for (int32 Index = 0; bSame && Index < After.Num(); ++Index)
				{
					bSame = After[Index].Equals((*Before)[Index], 1.0);
				}
				int32 Live = 0;
				if (FArrayProperty* Property = FindFProperty<FArrayProperty>(Tool->GetClass(), TEXT("CornerIndicators")))
				{
					FScriptArrayHelper Array(Property, Property->ContainerPtrToValuePtr<void>(Tool));
					for (int32 Index = 0; Index < Array.Num(); ++Index)
					{
						Live += IsValid(CastField<FObjectPropertyBase>(Property->Inner)->GetObjectPropertyValue(Array.GetRawPtr(Index))) ? 1 : 0;
					}
				}
				int32 Backups = 0;
				for (TActorIterator<AActor> It(Self.GetWorld()); It; ++It)
				{
					Backups += It->GetClass()->GetName().StartsWith(TEXT("AreaActionsBackup")) ? 1 : 0;
				}
				Self.Step(FString::Printf(TEXT("round %d: backup actors in the world %d"), Round, Backups));
				Self.Check(bSame, FString::Printf(TEXT("round %d: corners back, %d of %d, same places %d"), Round, After.Num(), Before->Num(), bSame));
				Self.Check(Live == 3 && ArrayNum(Tool, TEXT("AreaWalls")) == 3, FString::Printf(TEXT("round %d: corner indicators %d, walls %d (want 3, 3)"), Round, Live, ArrayNum(Tool, TEXT("AreaWalls"))));
				return EStep::Next;
			});
		}
	}

	// AA-096 (3): the tool's Blueprint WasUnEquipped while the game still has the tool equipped; the ticks after it must not run the
	// Blueprint's WasEquipped (no windows, no indicators of a tool put away)
	void AddHolsterTick(FRun& R)
	{
		AddEquipTool(R);
		R.Steps.Add([](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			Self.Check(Cast<UUserWidget>(ObjectValue(Tool, TEXT("StatusWidget"))) != nullptr, TEXT("status window while the tool is in hand"));
			CallNoParams(Tool, TEXT("WasUnEquipped"));
			Self.Step(FString::Printf(TEXT("WasUnEquipped called; the tool still equipped %d, local instigator %d"), Tool->IsEquipped(), Tool->IsLocalInstigator()));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			const UUserWidget* Status = Cast<UUserWidget>(ObjectValue(Tool, TEXT("StatusWidget")));
			Self.Check(!Status && !TopWindow(Self), FString::Printf(TEXT("30 ticks later: status window %s, windows %s (want none)"), *GetNameSafe(Status), *GetNameSafe(TopWindow(Self))));
			return EStep::Next;
		});
		AddPutToolAway(R);
		AddEquipTool(R);
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(Cast<UUserWidget>(ObjectValue(GetTool(Self), TEXT("StatusWidget"))) != nullptr, TEXT("taken again: status window back"));
			return EStep::Next;
		});
	}

	// AA-096 (2): opening and closing a Fill preview of 300 holograms (their sounds stopped one by one) within W5
	void AddPreviewHolograms300(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildSingle);
		AddOpenAction(R, TEXT("Fill"));
		R.Steps.Add(WaitCalm(30));
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(31, 10, 1), FVector2D(0, 0), false, TEXT("PreviewButton"));
		R.Steps.Add(WaitPreview());
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(PreviewHolograms(Self) == 300, FString::Printf(TEXT("preview holograms %d (want 300)"), PreviewHolograms(Self)));
			return EStep::Next;
		});
		AddCloseWithX(R, TEXT("Widget_Fill"));
		R.Steps.Add(WaitFrames(10));
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(PreviewHolograms(Self) == 0, FString::Printf(TEXT("after Cancel: holograms %d"), PreviewHolograms(Self)));
			Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("longest frame of the mod's part while the preview opened and closed: %.1f ms (W5: at most 200); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			return EStep::Next;
		});
	}

	// --- The area's height (AA-131): read from the buildings, dragged on its walls, moved with the wheel over them ---

	struct FHeightState
	{
		// The middle of the test place on the ground, and the axes seen from the player
		FVector Center = FVector::ZeroVector, Ahead = FVector::ForwardVector, Right = FVector::RightVector;
		TArray<FVector> Points;
		FCopyState Pieces;
		FScene Scene;
		double Low = 0.0, High = 0.0;
		int32 Arms = INDEX_NONE, Hotbar = INDEX_NONE;
		uint64 Frame = 0;

		FVector At(double X, double Y, double Z = 0.0) const { return Center + Ahead * X + Right * Y + FVector(0, 0, Z); }
	};
	using FHeightRef = TSharedRef<FHeightState>;

	// The mouse as Slate gets it: pressed and released in the middle of Target. Whatever lies on top there takes it, as for the player
	bool MouseOn(const UWidget* Target)
	{
		const TSharedPtr<SWidget> Slate = Target ? Target->GetCachedWidget() : nullptr;
		FSlateApplication& App = FSlateApplication::Get();
		const TSharedPtr<SWindow> Host = Slate ? App.FindWidgetWindow(Slate.ToSharedRef()) : nullptr;
		if (!Host)
		{
			return false;
		}
		const FVector2D At(Slate->GetCachedGeometry().GetAbsolutePositionAtCoordinates(FVector2f(0.5f, 0.5f)));
		const TSet<FKey> None, Left{ EKeys::LeftMouseButton };
		const FModifierKeysState NoKeys;
		App.ProcessMouseMoveEvent(FPointerEvent(0, FSlateApplication::CursorPointerIndex, At, At, None, EKeys::Invalid, 0.0f, NoKeys));
		App.ProcessMouseButtonDownEvent(Host->GetNativeWindow(), FPointerEvent(0, FSlateApplication::CursorPointerIndex, At, At, Left, EKeys::LeftMouseButton, 0.0f, NoKeys));
		App.ProcessMouseButtonUpEvent(FPointerEvent(0, FSlateApplication::CursorPointerIndex, At, At, None, EKeys::LeftMouseButton, 0.0f, NoKeys));
		return true;
	}

	// What the mouse would meet in the middle of Target, and what has the keyboard
	FString MouseReport(FRun& R, const UWidget* Target)
	{
		FSlateApplication& App = FSlateApplication::Get();
		const TSharedPtr<SWidget> Slate = Target ? Target->GetCachedWidget() : nullptr;
		if (!Slate)
		{
			return TEXT("no widget");
		}
		const FGeometry& Place = Slate->GetCachedGeometry();
		const FVector2D At(Place.GetAbsolutePositionAtCoordinates(FVector2f(0.5f, 0.5f)));
		const FWidgetPath Path = App.LocateWindowUnderMouse(At, App.GetInteractiveTopLevelWindows(), false, 0);
		const UAreaActionPlaceCopies* Action = PlaceAction(R);
		const TSharedPtr<SWidget> Window = Action && Action->GetWindow() ? Action->GetWindow()->GetCachedWidget() : nullptr;
		const UFGPopupWidget* Popup = ShownPopup(R);
		const TSharedPtr<SWidget> Note = Popup ? Popup->GetCachedWidget() : nullptr;
		const TSharedPtr<SWidget> Focus = App.GetUserFocusedWidget(0);
		auto Holds = [&App](const TSharedPtr<SWidget>& Outer, const TSharedPtr<SWidget>& Inner)
		{
			for (TSharedPtr<SWidget> Each = Inner; Each; Each = Each->GetParentWidget())
			{
				if (Each == Outer)
				{
					return true;
				}
			}
			return false;
		};
		FString Text = FString::Printf(TEXT("at %s, size %s, enabled %d; under it: target %d, note %d, window %d, last %s of %d; focus %s: note %d, window %d; app active %d; popup in the viewport %d; path"), *At.ToString(),
			*FVector2D(Place.GetAbsoluteSize()).ToString(), Slate->IsEnabled(), Path.ContainsWidget(Slate.Get()), Path.ContainsWidget(Note.Get()), Path.ContainsWidget(Window.Get()),
			Path.IsValid() ? *Path.GetLastWidget()->GetTypeAsString() : TEXT("none"), Path.Widgets.Num(), Focus ? *Focus->GetTypeAsString() : TEXT("none"), Note && Holds(Note, Focus), Window && Holds(Window, Focus),
			App.IsActive(), Popup && Popup->IsInViewport());
		for (int32 Index = 0; Index < Path.Widgets.Num(); ++Index)
		{
			Text += TEXT(" ") + Path.Widgets[Index].Widget->GetTypeAsString();
		}
		return Text;
	}

	// A key as Slate gets it: it goes to whatever has the focus
	void KeyDown(const FKey& Key)
	{
		FSlateApplication::Get().ProcessKeyDownEvent(FKeyEvent(Key, FModifierKeysState(), 0, false, 0, 0));
		FSlateApplication::Get().ProcessKeyUpEvent(FKeyEvent(Key, FModifierKeysState(), 0, false, 0, 0));
	}

	// The note over a Copy or Fill window (too many copies, nothing to preview) closed with the player's own mouse and Escape; the window
	// is back afterwards and takes the mouse again. With the pick in the world the note comes while the window is hidden
	void AddPreviewNoteInput(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, BuildSingle);
		const auto Note = [&R](const TCHAR* How, TFunction<bool(UFGPopupWidget*)> Close)
		{
			R.Steps.Add(WaitPreview());
			R.Steps.Add(WaitSeconds(1.5));
			R.Steps.Add([How, Close](FRun& Self)
			{
				UFGPopupWidget* Popup = ShownPopup(Self);
				Self.Step(TEXT("note: ") + MouseReport(Self, Cast<UWidget>(ObjectValue(Popup, TEXT("mConfirmButton")))));
				Self.Check(PopupTitle(Popup) == TEXT("Too many to preview"), FString::Printf(TEXT("the note '%s': '%s'"), *PopupTitle(Popup), *PopupBody(Popup)));
				Self.Check(Self.GetPlayer()->ShouldShowMouseCursor(), TEXT("the mouse cursor shows with the note"));
				Self.Check(Popup && Close(Popup), FString::Printf(TEXT("the note is closed with %s"), How));
				return EStep::Next;
			});
			R.Steps.Add(WaitSeconds(1.0));
			R.Steps.Add([How](FRun& Self)
			{
				const UAreaActionPlaceCopies* Place = PlaceAction(Self);
				const UUserWidget* Window = Place ? Place->GetWindow() : nullptr;
				Self.Check(!ShownPopup(Self), FString::Printf(TEXT("no note after %s"), How));
				Self.Check(IsShown(Window) && Window->IsVisible(), FString::Printf(TEXT("the window is back after %s (action %s)"), How, *GetNameSafe(Place)));
				Self.Check(Self.GetPlayer()->ShouldShowMouseCursor(), TEXT("the mouse cursor shows with the window"));
				return EStep::Next;
			});
		};
		const auto WithMouse = [](UFGPopupWidget* Popup) { return MouseOn(Cast<UUserWidget>(ObjectValue(Popup, TEXT("mConfirmButton")))); };
		// First the message at the end of an action, which has no window under it: Escape (does the game's popup take it at all), then the mouse
		TSharedRef<bool> bEscape = MakeShared<bool>(false);
		const auto WithEscape = [bEscape, WithMouse](UFGPopupWidget* Popup) { KeyDown(EKeys::Escape); return *bEscape || WithMouse(Popup); };
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(200, 101, 1), FVector2D(0, 0), false);
		AddOnWindow(R, TEXT("Widget_MessageOk"), [](FRun& Self, UUserWidget* Window) {});
		R.Steps.Add(WaitSeconds(1.5));
		R.Steps.Add([](FRun& Self)
		{
			UWidget* Confirm = Cast<UWidget>(ObjectValue(ShownPopup(Self), TEXT("mConfirmButton")));
			Self.Step(TEXT("message: ") + MouseReport(Self, Confirm));
			KeyDown(EKeys::Escape);
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(1.0));
		R.Steps.Add([bEscape](FRun& Self)
		{
			UFGPopupWidget* Popup = ShownPopup(Self);
			*bEscape = !Popup;
			Self.Step(FString::Printf(TEXT("the game's popup closes with Escape: %d"), *bEscape));
			Self.Check(!Popup || MouseOn(Cast<UWidget>(ObjectValue(Popup, TEXT("mConfirmButton")))), TEXT("the message is closed with Escape or the mouse"));
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(1.0));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(!ShownPopup(Self) && !ActiveAction(Self), FString::Printf(TEXT("the message is gone: %s, action %s"), *GetNameSafe(ShownPopup(Self)), *GetNameSafe(ActiveAction(Self))));
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(200, 101, 1), FVector2D(0, 0), false, TEXT("PreviewButton"));
		Note(TEXT("the mouse on Confirm"), WithMouse);
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window)
		{
			Self.Check(MouseOn(Window->GetWidgetFromName(TEXT("PreviewButton"))), TEXT("the mouse on the window's Preview"));
		});
		Note(TEXT("Escape or the mouse"), WithEscape);
		// "Fill to location": the click in the pattern's own cell keeps the height typed in, 20 000 copies high
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window)
		{
			SetBox(Window, TEXT("ZAmount"), 20000.0);
			Self.Check(PressButton(Window, TEXT("FillTo")), TEXT("Fill to location pressed"));
		});
		R.Steps.Add([C](FRun& Self) { LookAt(Self, C->Base + FVector(0, 0, 50)); return EStep::Next; });
		R.Steps.Add(WaitFrames(10));
		R.Steps.Add([](FRun& Self) { PressKey(Self, EKeys::LeftMouseButton); return EStep::Next; });
		Note(TEXT("the mouse on Confirm, after a pick in the world"), WithMouse);
		// The window has the keyboard again: Escape ends the action, nothing stays on the screen
		R.Steps.Add([](FRun& Self) { KeyDown(EKeys::Escape); return EStep::Next; });
		R.Steps.Add(WaitFrames(20));
		R.Steps.Add([C](FRun& Self)
		{
			Self.Check(!ActiveAction(Self) && !ShownPopup(Self) && !Self.GetPlayer()->ShouldShowMouseCursor(), FString::Printf(TEXT("after Escape in the window: action %s, note %s, cursor %d"),
				*GetNameSafe(ActiveAction(Self)), *GetNameSafe(ShownPopup(Self)), Self.GetPlayer()->ShouldShowMouseCursor()));
			CheckNothingBuilt(Self, *C, TEXT("notes only"));
			return EStep::Next;
		});
	}

	constexpr double NoBottom = -350000.0, NoTop = 450000.0;

	double AreaBottom(const FRun& R) { return DoubleValue(GetTool(R), TEXT("MinZ")); }
	double AreaTop(const FRun& R) { return DoubleValue(GetTool(R), TEXT("MaxZ")); }
	int32 AreaCorners(const FRun& R) { return ArrayNum(GetTool(R), TEXT("CornerLocations")); }

	void CheckLimits(FRun& R, double Low, double High, int32 Corners, const FString& What, double Within = 0.1)
	{
		const double Bottom = AreaBottom(R), Top = AreaTop(R);
		R.Check(FMath::Abs(Bottom - Low) <= Within && FMath::Abs(Top - High) <= Within && AreaCorners(R) == Corners,
			FString::Printf(TEXT("%s: bottom %.1f (want %.1f), top %.1f (want %.1f), corners %d (want %d)"), *What, Bottom, Low, Top, High, AreaCorners(R), Corners));
	}

	void MouseButton(const FRun& R, EInputEvent Event)
	{
		R.GetPlayer()->InputKey(FInputKeyEventArgs(GEngine->GameViewport->Viewport, FInputDeviceId::CreateFromInternalId(0), EKeys::LeftMouseButton, Event));
	}

	// The wheel as Windows sends it, before anything in the game sees it
	void TurnWheel(float Delta)
	{
		const TSharedPtr<SViewport> View = GEngine->GameViewport->GetGameViewportWidget();
		FSlateApplication::Get().OnMouseWheel(Delta, View ? FVector2D(View->GetCachedGeometry().GetAbsolutePositionAtCoordinates(FVector2f(0.5f, 0.5f))) : FVector2D::ZeroVector);
	}

	// The camera looks at a point (it gets there some frames after LookAt, more under load)
	void AddLook(FRun& R, TFunction<FVector(FRun&)> Target)
	{
		R.Steps.Add([Target](FRun& Self)
		{
			LookAt(Self, Target(Self));
			return EStep::Next;
		});
		R.Steps.Add([Target, Since = MakeShared<double>(0.0)](FRun& Self)
		{
			*Since = *Since > 0.0 ? *Since : Self.Now();
			const APlayerCameraManager* Camera = Self.GetPlayer()->PlayerCameraManager;
			const double Dot = FVector::DotProduct(Camera->GetCameraRotation().Vector(), (Target(Self) - Camera->GetCameraLocation()).GetSafeNormal());
			if (Dot < 0.999999)
			{
				if (Self.Now() - *Since < 2.0)
				{
					LookAt(Self, Target(Self));
					return EStep::Wait;
				}
				Self.Check(false, FString::Printf(TEXT("the camera looks at %s"), *Target(Self).ToCompactString()));
			}
			*Since = 0.0;
			return EStep::Next;
		});
	}

	// A short left click at a point, as a player's mouse gives it
	void AddClickAt(FRun& R, TFunction<FVector(FRun&)> Target)
	{
		AddLook(R, Target);
		R.Steps.Add([Target](FRun& Self)
		{
			FHitResult Hit;
			const bool bHit = AimHit(Self, Hit);
			Self.Step(FString::Printf(TEXT("left click at %s, the aim hits %s at %s"), *Target(Self).ToCompactString(), bHit ? *GetNameSafe(Hit.GetActor()) : TEXT("nothing"), *Hit.Location.ToCompactString()));
			PressKey(Self, EKeys::LeftMouseButton);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
	}

	// The left button held from one point to another
	void AddDrag(FRun& R, TFunction<FVector(FRun&)> From, TFunction<FVector(FRun&)> To, bool bRelease = true)
	{
		AddLook(R, From);
		R.Steps.Add([](FRun& Self)
		{
			MouseButton(Self, IE_Pressed);
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(0.1));
		AddLook(R, To);
		R.Steps.Add(WaitSeconds(0.4));
		if (bRelease)
		{
			R.Steps.Add([](FRun& Self)
			{
				MouseButton(Self, IE_Released);
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(30));
		}
	}

	void AddHeightPlace(FRun& R, const FHeightRef& H, double Ahead)
	{
		AddEquipTool(R);
		R.Steps.Add([H, Ahead](FRun& Self)
		{
			const APawn* Pawn = Self.GetPlayer()->GetPawn();
			H->Ahead = Pawn->GetActorForwardVector().GetSafeNormal2D();
			H->Right = FVector(-H->Ahead.Y, H->Ahead.X, 0.0);
			Self.Check(GroundBelow(Self.GetWorld(), Pawn->GetActorLocation() + H->Ahead * Ahead, H->Center) && SelectState(GetTool(Self), TEXT("NewEnumerator1")), TEXT("ground ahead, corner mode"));
			return EStep::Next;
		});
	}

	// A square area of SetToolArea, 10 m wide and Height high, its near wall 10 m before the player
	void AddHeightSquare(FRun& R, const FHeightRef& H, double Height)
	{
		AddHeightPlace(R, H, 1500.0);
		R.Steps.Add([H, Height](FRun& Self)
		{
			H->Low = Self.GetPlayer()->PlayerCameraManager->GetCameraLocation().Z - 300.0;
			H->High = H->Low + Height;
			H->Scene.Corners = { H->At(-500, -500), H->At(-500, 500), H->At(500, 500), H->At(500, -500) };
			H->Scene.Area.MinZ = H->Low;
			H->Scene.Area.MaxZ = H->High;
			Self.Check(SetToolArea(Self, H->Scene), TEXT("tool area set"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
	}

	// A point of the near wall this far above the area's first bottom
	TFunction<FVector(FRun&)> OnWall(const FHeightRef& H, double Up)
	{
		return [H, Up](FRun&) { FVector At = H->At(-500, 60); At.Z = H->Low + Up; return At; };
	}

	// AA-131 (1), (4): the third corner gives the area the buildings' lowest and highest point; a limit moved by hand stays when corners
	// come and go, the other is read again; the whole map and an area without buildings have no limits
	void AddAreaBox(FRun& R)
	{
		const FHeightRef H = MakeShared<FHeightState>();
		AddHeightPlace(R, H, 2000.0);
		auto Point = [H](double X, double Y)
		{
			// The test place is flat; a trace here would find a corner's pillar or a building
			return [H, X, Y](FRun&) { return H->At(X, Y); };
		};
		// The box of a building in the world, straight from the game's clearance box
		auto Heights = [](const AFGBuildable* Like, const FTransform& At, double& Low, double& High)
		{
			const FBox Box = Like->GetCombinedClearanceBox().TransformBy(At);
			Low = FMath::Min3(Low, Box.Min.Z, At.GetLocation().Z);
			High = FMath::Max3(High, Box.Max.Z, At.GetLocation().Z);
		};
		AddClickAt(R, Point(-1000, -1000));
		AddClickAt(R, Point(-1000, 1000));
		AddClickAt(R, Point(1000, 1000));
		R.Steps.Add([](FRun& Self)
		{
			CheckLimits(Self, NoBottom, NoTop, 3, TEXT("three corners, no building"));
			return EStep::Next;
		});
		// The pillar of the last corner clicked: the corner goes
		AddClickAt(R, Point(1000, 1000));
		R.Steps.Add([H, Heights](FRun& Self)
		{
			CheckLimits(Self, NoBottom, NoTop, 2, TEXT("the third corner deleted"));
			UClass* Foundation = GameClass(TEXT("Build_Foundation_8x1_01"));
			const FRotator Turned(0, 20, 0);
			double Low = UE_BIG_NUMBER, High = -UE_BIG_NUMBER;
			// In the triangle of the three corners: Y above X. The lowest is a lightweight, the highest an actor
			const FTransform Lowest(Turned, H->At(-500, 300, -900)), Highest(Turned, H->At(-500, 400, 1200)), Wall(H->At(-600, 300, 500));
			AddLightweight(Self, H->Pieces, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), Lowest);
			AddLightweight(Self, H->Pieces, TEXT("Build_Wall_8x4_01"), TEXT("Recipe_Wall_8x4_01"), Wall);
			AFGBuildable* Machine = AddActor(Self, H->Scene, H->Pieces, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"), Highest);
			Heights(Foundation->GetDefaultObject<AFGBuildable>(), Lowest, Low, High);
			Heights(Machine, Highest, Low, High);
			H->Low = Low;
			H->High = High;
			// Higher and lower ones outside: beside the area, and in its rectangle but past the triangle's long side
			AddLightweight(Self, H->Pieces, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(H->At(0, 2500, -2500)));
			AddLightweight(Self, H->Pieces, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(H->At(600, -600, -1500)));
			AddLightweight(Self, H->Pieces, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(H->At(600, -600, 3000)));
			return EStep::Next;
		});
		AddClickAt(R, Point(1000, 1000));
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High, 3, TEXT("the third corner again, with buildings"), 1.0);
			FAreaActionsArea Area;
			GetTool(Self)->GetArea(Area);
			TArray<AreaActionsBuildings::FSnapshot> With, Without;
			AreaActionsBuildings::CollectAll(Self.GetWorld(), Area, With);
			Area.MinZ = -UE_BIG_NUMBER;
			Area.MaxZ = UE_BIG_NUMBER;
			AreaActionsBuildings::CollectAll(Self.GetWorld(), Area, Without);
			Self.Check(With.Num() == 3 && Without.Num() == 3, FString::Printf(TEXT("buildings in the area %d, without its limits %d (want 3, 3)"), With.Num(), Without.Num()));
			Self.Check(!ObjectValue(GetTool(Self), TEXT("MinZIndicator")) && !ObjectValue(GetTool(Self), TEXT("MaxZIndicator")), TEXT("no planes over the whole map"));
			return EStep::Next;
		});
		// The fourth corner takes the outer two in: both limits are read again
		AddClickAt(R, Point(1000, -1000));
		R.Steps.Add([H, Heights](FRun& Self)
		{
			double Low = H->Low, High = H->High;
			const AFGBuildable* Foundation = GameClass(TEXT("Build_Foundation_8x1_01"))->GetDefaultObject<AFGBuildable>();
			Heights(Foundation, FTransform(H->At(600, -600, -1500)), Low, High);
			Heights(Foundation, FTransform(H->At(600, -600, 3000)), Low, High);
			CheckLimits(Self, Low, High, 4, TEXT("the fourth corner"), 1.0);
			return EStep::Next;
		});
		AddClickAt(R, Point(1000, -1000));
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High, 3, TEXT("the fourth corner deleted"), 1.0);
			return EStep::Next;
		});
		// The top out of the box by 4 m with the wheel; it stays when corners come and go, with the tool put away in between
		AddLook(R, [H](FRun&) { FVector At = H->At(-1000, 0); At.Z = H->High - 200.0; return At; });
		R.Steps.Add([H](FRun& Self)
		{
			H->High = AreaTop(Self) + 400.0;
			// A quick turn of three notches in one event, a fine wheel's two halves
			for (const float Delta : { 3.0f, 0.5f, 0.5f })
			{
				TurnWheel(Delta);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High, 3, TEXT("the top moved 4 m out of the box"), 1.0);
			return EStep::Next;
		});
		AddClickAt(R, Point(1000, -1000));
		auto Moved = [H, Heights](FRun& Self, const TCHAR* What)
		{
			double Low = H->Low, Any = H->High;
			Heights(GameClass(TEXT("Build_Foundation_8x1_01"))->GetDefaultObject<AFGBuildable>(), FTransform(H->At(600, -600, -1500)), Low, Any);
			CheckLimits(Self, Low, H->High, 4, What, 1.0);
		};
		R.Steps.Add([Moved](FRun& Self)
		{
			Moved(Self, TEXT("a corner added after the top was moved by hand: the top stays, the bottom is read again"));
			return EStep::Next;
		});
		AddPutToolAway(R);
		AddEquipTool(R);
		R.Steps.Add([Moved](FRun& Self)
		{
			Moved(Self, TEXT("the tool taken again"));
			return EStep::Next;
		});
		AddClickAt(R, Point(1000, -1000));
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High, 3, TEXT("the corner deleted: the top stays, the bottom is read again"), 1.0);
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator12")), TEXT("the whole map"));
			CheckLimits(Self, NoBottom, NoTop, 4, TEXT("the whole map"));
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator10")), TEXT("Clear"));
			CheckLimits(Self, NoBottom, NoTop, 0, TEXT("Clear"));
			// A belt has no box: the meshes along its course count
			AddActor(Self, H->Scene, H->Pieces, TEXT("Build_ConveyorBeltMk1"), TEXT("Recipe_ConveyorBeltMk1"), FTransform(H->At(-500, 300, 2500)), [H](AFGBuildable* Actor)
			{
				if (TArray<FSplinePointData>* Spline = Cast<AFGBuildableConveyorBelt>(Actor)->GetMutableSplinePointData())
				{
					Spline->Reset();
					Spline->Emplace(FVector::ZeroVector, FVector(800, 0, 400));
					Spline->Emplace(FVector(800, 0, 400), FVector(800, 0, 400));
				}
			});
			return EStep::Next;
		});
		AddClickAt(R, Point(-1000, -1000));
		AddClickAt(R, Point(-1000, 1000));
		AddClickAt(R, Point(1000, 1000));
		R.Steps.Add([H](FRun& Self)
		{
			const double End = H->At(0, 0, 2900).Z, Top = AreaTop(Self);
			Self.Check(AreaCorners(Self) == 3 && FMath::Abs(AreaBottom(Self) - H->Low) <= 1.0 && Top >= End && Top <= End + 100.0,
				FString::Printf(TEXT("after Clear a new area with a rising belt: bottom %.1f (want %.1f), top %.1f (the belt ends at %.1f)"), AreaBottom(Self), H->Low, Top, End));
			return EStep::Next;
		});
	}

	// AA-131 (2), (4): the wall dragged moves the nearer limit by whole metres and places no corner; a short click through it places one
	void AddAreaDrag(FRun& R)
	{
		const FHeightRef H = MakeShared<FHeightState>();
		AddHeightSquare(R, H, 1000.0);
		AddDrag(R, OnWall(H, 900.0), OnWall(H, 1220.0), false);
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High + 300.0, 4, TEXT("the button still down, 3.2 m up"));
			return EStep::Next;
		});
		AddLook(R, OnWall(H, 700.0));
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([H](FRun& Self)
		{
			MouseButton(Self, IE_Released);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High - 200.0, 4, TEXT("back to 2 m under the start and released"));
			return EStep::Next;
		});
		AddDrag(R, OnWall(H, 200.0), OnWall(H, -200.0));
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low - 400.0, H->High - 200.0, 4, TEXT("the lower part 4 m down"));
			return EStep::Next;
		});
		AddDrag(R, OnWall(H, 700.0), OnWall(H, -900.0));
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low - 400.0, H->Low - 300.0, 4, TEXT("the top dragged under the bottom: 1 m stays between them"));
			H->Scene.Area.MinZ = H->Low;
			H->Scene.Area.MaxZ = H->High;
			SetToolArea(Self, H->Scene);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		// A press on the wall without a move, held long, the ground behind it: a click, the height stays (AA-144 (3))
		AddDrag(R, [H](FRun&) { return H->At(-200, -300); }, [H](FRun&) { return H->At(-200, -300); });
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High, 5, TEXT("held for half a second without a move"));
			return EStep::Next;
		});
		// The ground behind the near wall, seen through it
		AddClickAt(R, [H](FRun&) { return H->At(-200, 100); });
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AreaCorners(Self) == 6, FString::Printf(TEXT("a short click through the wall: corners %d (want 6)"), AreaCorners(Self)));
			return EStep::Next;
		});
	}

	// AA-131 (3): the wheel over a wall moves the nearer limit and neither the hotbar nor the equipment in hand; elsewhere it is the game's
	void AddAreaWheel(FRun& R)
	{
		const FHeightRef H = MakeShared<FHeightState>();
		AddHeightSquare(R, H, 1000.0);
		R.Steps.Add([H](FRun& Self)
		{
			// The game's wheel takes the next equipment of the arms slots: there has to be one
			UFGInventoryComponentEquipment* Arms = GetCharacter(Self)->GetEquipmentSlot(EEquipmentSlot::ES_ARMS);
			H->Arms = Arms->GetActiveIndex();
			H->Hotbar = Cast<AFGPlayerController>(Self.GetPlayer())->GetCurrentHotbarIndex();
			if (Arms->GetSizeLinear() < 2)
			{
				Arms->Resize(2);
			}
			const int32 Other = H->Arms == 0 ? 1 : 0;
			const int32 Added = Arms->AddStackToIndex(Other, FInventoryStack(1, TSubclassOf<UFGItemDescriptor>(GameClass(TEXT("BP_EquipmentDescriptorShockShank")))));
			Self.Check(Added == 1 && GetTool(Self), FString::Printf(TEXT("a Xeno-Zapper in arms slot %d of %d: %d, the tool in slot %d"), Other, Arms->GetSizeLinear(), Added, H->Arms));
			return EStep::Next;
		});
		auto Same = [H](FRun& Self, const TCHAR* What)
		{
			const int32 Arms = GetCharacter(Self)->GetEquipmentSlot(EEquipmentSlot::ES_ARMS)->GetActiveIndex(), Hotbar = Cast<AFGPlayerController>(Self.GetPlayer())->GetCurrentHotbarIndex();
			Self.Check(Arms == H->Arms && Hotbar == H->Hotbar && GetTool(Self), FString::Printf(TEXT("%s: arms slot %d (want %d), hotbar %d (want %d)"), What, Arms, H->Arms, Hotbar, H->Hotbar));
		};
		auto Notches = [&R](float Delta, int32 Count)
		{
			for (int32 Notch = 0; Notch < Count; ++Notch)
			{
				R.Steps.Add([Delta](FRun&)
				{
					TurnWheel(Delta);
					return EStep::Next;
				});
				R.Steps.Add(WaitFrames(5));
			}
			R.Steps.Add(WaitFrames(30));
		};
		AddLook(R, OnWall(H, 800.0));
		Notches(1.0f, 1);
		R.Steps.Add([H, Same](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High + 100.0, 4, TEXT("one notch up over the upper part"));
			Same(Self, TEXT("after it"));
			return EStep::Next;
		});
		// The third puts the wall's edge at the mouse, the fourth and fifth go on under it
		Notches(-1.0f, 5);
		R.Steps.Add([H, Same](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High - 400.0, 4, TEXT("five notches down over the upper part"));
			Same(Self, TEXT("after them"));
			return EStep::Next;
		});
		Notches(1.0f, 2);
		R.Steps.Add([H, Same](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High - 200.0, 4, TEXT("two notches up again"));
			Same(Self, TEXT("after them"));
			return EStep::Next;
		});
		AddLook(R, OnWall(H, 200.0));
		Notches(-1.0f, 2);
		R.Steps.Add([H, Same](FRun& Self)
		{
			CheckLimits(Self, H->Low - 200.0, H->High - 200.0, 4, TEXT("two notches down over the lower part"));
			Same(Self, TEXT("after them"));
			return EStep::Next;
		});
		AddLook(R, OnWall(H, 3000.0));
		Notches(1.0f, 1);
		R.Steps.Add([H](FRun& Self)
		{
			const int32 Arms = GetCharacter(Self)->GetEquipmentSlot(EEquipmentSlot::ES_ARMS)->GetActiveIndex();
			Self.Check(Arms != H->Arms && !GetTool(Self), FString::Printf(TEXT("a notch past the wall is the game's: arms slot %d (was %d), the tool in hand %d"), Arms, H->Arms, GetTool(Self) != nullptr));
			return EStep::Next;
		});
		Notches(-1.0f, 1);
		R.Steps.Add([H](FRun& Self)
		{
			if (!GetTool(Self))
			{
				return EStep::Wait;
			}
			CheckLimits(Self, H->Low - 200.0, H->High - 200.0, 4, TEXT("and back: the area as it was"));
			H->Scene.Area.MinZ = NoBottom;
			H->Scene.Area.MaxZ = NoTop;
			SetToolArea(Self, H->Scene);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		// A finer wheel on a wall without limits: the top comes from the place aimed at, above the eyes (3 m)
		AddLook(R, OnWall(H, 500.0));
		Notches(-0.5f, 2);
		R.Steps.Add([H, Same](FRun& Self)
		{
			CheckLimits(Self, NoBottom, H->Low + 400.0, 4, TEXT("two half notches down, no limits before"), 5.0);
			Same(Self, TEXT("after them"));
			for (int32 Notch = 0; Notch < 5; ++Notch)
			{
				TurnWheel(1.0f);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([H, Same](FRun& Self)
		{
			CheckLimits(Self, NoBottom, H->Low + 900.0, 4, TEXT("five notches up in one frame"), 5.0);
			Same(Self, TEXT("after them"));
			// The same look, 30 m beside the wall
			APawn* Pawn = Self.GetPlayer()->GetPawn();
			Pawn->TeleportTo(Pawn->GetActorLocation() + H->Right * 3000.0 + FVector(0, 0, 100), Pawn->GetActorRotation());
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		Notches(1.0f, 1);
		R.Steps.Add([H](FRun& Self)
		{
			Self.Check(GetCharacter(Self)->GetEquipmentSlot(EEquipmentSlot::ES_ARMS)->GetActiveIndex() != H->Arms && !GetTool(Self), TEXT("walked past the wall with the same look: the notch is the game's"));
			return EStep::Next;
		});
	}

	// AA-131 (7): with a window open or an action running neither the wheel nor a drag moves the limits
	void AddAreaLocked(FRun& R)
	{
		const FHeightRef H = MakeShared<FHeightState>();
		AddHeightSquare(R, H, 1000.0);
		R.Steps.Add([H](FRun& Self)
		{
			H->Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, H->At(0, 0, 50), Asset::IronPlate, 0, 0));
			return EStep::Next;
		});
		auto Try = [&R, H](const TCHAR* What, double Moved = 0.0)
		{
			AddLook(R, OnWall(H, 900.0));
			R.Steps.Add([](FRun&)
			{
				TurnWheel(1.0f);
				return EStep::Next;
			});
			AddDrag(R, OnWall(H, 900.0), OnWall(H, 1200.0));
			R.Steps.Add([H, What, Moved](FRun& Self)
			{
				CheckLimits(Self, H->Low, H->High + Moved, 4, What);
				return EStep::Next;
			});
		};
		AddOpenMenu(R);
		Try(TEXT("the tool's menu open"));
		AddCloseMenu(R);
		R.Steps.Add([H](FRun& Self)
		{
			AFGBuildable* Building = H->Scene.Inside[0].Get();
			AFGHUD* HUD = Cast<AFGHUD>(Self.GetPlayer()->GetHUD());
			const FSoftClassProperty* Soft = Building ? FindFProperty<FSoftClassProperty>(Building->GetClass(), TEXT("mInteractWidgetSoftClass")) : nullptr;
			const TSubclassOf<UFGInteractWidget> Class = Soft ? Cast<UClass>(Soft->GetPropertyValue_InContainer(Building).LoadSynchronous()) : nullptr;
			Self.Check(HUD && Class, TEXT("the Constructor's window"));
			if (HUD && Class)
			{
				HUD->OpenInteractUI(Class, Building);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(20));
		Try(TEXT("a window of the game open"));
		R.Steps.Add([](FRun& Self)
		{
			Cast<AFGHUD>(Self.GetPlayer()->GetHUD())->GetGameUI()->PopAllWidgets();
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(20));
		AddOpenAction(R, TEXT("Copy"));
		R.Steps.Add(WaitFrames(20));
		Try(TEXT("Copy's window open"));
		AddCopyWindow(R, FVector(0, 20, 0), 0.0, false, TEXT("PreviewButton"));
		R.Steps.Add(WaitPreview());
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(PreviewHolograms(Self) == 1, FString::Printf(TEXT("preview holograms %d (want 1)"), PreviewHolograms(Self)));
			return EStep::Next;
		});
		Try(TEXT("Copy's preview shown"));
		AddCloseWithX(R, TEXT("Widget_Copy"));
		R.Steps.Add(WaitFrames(20));
		Try(TEXT("all closed: a notch and 3 m by hand"), 400.0);
	}

	// AA-131 (5): two buildings one above the other, the top dragged between them: MassDismantle takes the lower one only
	void AddAreaHeightCut(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FCopyState> Pieces = MakeShared<FCopyState>();
		AddScene(R, S, 4000.0, [Pieces](FRun& Self, FScene& Scene)
		{
			Pieces->Base = Ground(Self, Scene.Center);
			// The old one below, the new one on its foundation above
			AddActor(Self, Scene, *Pieces, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"), FTransform(Pieces->Base));
			AddActor(Self, Scene, *Pieces, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"), FTransform(Pieces->Base + FVector(0, 0, 1300)));
			AddLightweight(Self, *Pieces, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(Pieces->Base + FVector(0, 0, 1250)));
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		});
		auto Wall = [S](double Z)
		{
			return [S, Z](FRun& Self)
			{
				const FVector Camera = Self.GetPlayer()->PlayerCameraManager->GetCameraLocation();
				const FVector Near = S->Center + (Camera - S->Center).GetSafeNormal2D() * S->HalfSize;
				return FVector(Near.X, Near.Y, S->Area.MaxZ + Z);
			};
		};
		// The top stands 30 m above the player: 23 m down is above the lower machine and under the upper foundation
		AddDrag(R, Wall(-1500.0), Wall(-3800.0));
		R.Steps.Add([S, Pieces](FRun& Self)
		{
			CheckLimits(Self, S->Area.MinZ, S->Area.MaxZ - 2300.0, 4, TEXT("the top dragged 23 m down"));
			Self.Check(AreaTop(Self) > Pieces->Base.Z + 400.0 && AreaTop(Self) < Pieces->Base.Z + 1200.0, FString::Printf(TEXT("the top %.0f cm above the lower machine's foot, the upper one's foundation 1250"), AreaTop(Self) - Pieces->Base.Z));
			return EStep::Next;
		});
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		AddChecks(R, [S, Pieces](FRun& Self)
		{
			Self.Check(!S->Inside[0].IsValid() || S->Inside[0]->GetIsDismantled(), TEXT("the lower machine is gone"));
			Self.Check(S->Inside[1].IsValid() && !S->Inside[1]->GetIsDismantled(), TEXT("the upper machine stands"));
			Self.Check(FindLightweight(Self.GetWorld(), GameClass(TEXT("Build_Foundation_8x1_01")), Pieces->Base + FVector(0, 0, 1250)) != nullptr, TEXT("the upper foundation stands"));
			Self.Check(AllValid(S->Controls), TEXT("the three containers outside stand"));
			return EStep::Next;
		});
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(S->Message.Contains(TEXT("Dismantled 1 building")), FString::Printf(TEXT("result '%s'"), *S->Message));
			return EStep::Next;
		});
	}

	// AA-144: the picture itself says which point of the world the crosshair is on, not a collision shape: the depth of a small picture
	// taken from the player's camera, without the tool's own indicators, grass and plants. Its middle pixel lies on the camera's axis
	struct FAimState
	{
		TWeakObjectPtr<ASceneCapture2D> Eye;
		TStrongObjectPtr<UTextureRenderTarget2D> Picture;
		// The place of the scene on the ground, and what stands there
		FVector Center = FVector::ZeroVector, Ahead = FVector::ForwardVector, Right = FVector::RightVector;
		FCopyState Pieces;
		FScene Scene;
		// One click: what it is aimed at, the seen point at the press, the corners before it
		FVector Target = FVector::ZeroVector, Seen = FVector::ZeroVector;
		TArray<FVector> Before;
		int32 Corner = INDEX_NONE;
		double Low = 0.0, High = 0.0;
		// The pillar's radius (cm), the clicks made, and per kind of check how many went well
		double Radius = 0.0;
		int32 Clicks = 0;
		int32 Good = 0, All = 0;
		double Worst = 0.0;

		FVector At(double X, double Y, double Z = 0.0) const { return Center + Ahead * X + Right * Y + FVector(0, 0, Z); }
	};
	using FAimRef = TSharedRef<FAimState>;

	// The tool's log lines of the clicks, while it lives
	struct FClickLines : public FOutputDevice
	{
		TArray<FString> Lines;
		FClickLines() { GLog->AddOutputDevice(this); }
		virtual ~FClickLines() override { GLog->RemoveOutputDevice(this); }
		virtual void Serialize(const TCHAR* V, ELogVerbosity::Type Verbosity, const FName& Category) override
		{
			if (Category == LogAreaActionsCpp.GetCategoryName() && FCString::Strncmp(V, TEXT("Tool click:"), 11) == 0)
			{
				Lines.Add(V);
			}
		}
	};

	TArray<AActor*> ToolIndicators(const FRun& R)
	{
		TArray<AActor*> Out;
		for (TActorIterator<AActor> It(R.GetWorld()); It; ++It)
		{
			if (It->GetClass()->GetPathName().StartsWith(TEXT("/AreaActionsReborn/Equipment/AreaActions/Indicators/")))
			{
				Out.Add(*It);
			}
		}
		return Out;
	}

	// False when the crosshair is on the sky
	bool SeenPoint(const FRun& R, FAimState& A, FVector& Out)
	{
		static constexpr int32 Size = 1025;
		const APlayerCameraManager* Camera = R.GetPlayer()->PlayerCameraManager;
		if (!A.Eye.IsValid())
		{
			A.Eye = R.GetWorld()->SpawnActor<ASceneCapture2D>();
			A.Picture = TStrongObjectPtr<UTextureRenderTarget2D>(NewObject<UTextureRenderTarget2D>());
			A.Picture->RenderTargetFormat = RTF_RGBA32f;
			A.Picture->InitAutoFormat(Size, Size);
			A.Picture->UpdateResourceImmediate(true);
			USceneCaptureComponent2D* Capture = A.Eye->GetCaptureComponent2D();
			Capture->bCaptureEveryFrame = false;
			Capture->bCaptureOnMovement = false;
			Capture->CaptureSource = SCS_SceneDepth;
			Capture->TextureTarget = A.Picture.Get();
			Capture->ShowFlags.SetInstancedGrass(false);
			Capture->ShowFlags.SetInstancedFoliage(false);
		}
		USceneCaptureComponent2D* Capture = A.Eye->GetCaptureComponent2D();
		// Eight times nearer: in a picture as coarse as the screen the meshes are drawn simplified by up to a pixel, 20 cm at 100 m
		Capture->FOVAngle = FMath::RadiansToDegrees(2.0 * FMath::Atan(FMath::Tan(FMath::DegreesToRadians(Camera->GetFOVAngle() / 2.0)) / 8.0));
		Capture->HiddenActors.Reset();
		APawn* Pawn = R.GetPlayer()->GetPawn();
		TArray<AActor*> Hidden = ToolIndicators(R);
		Hidden.Add(Pawn);
		Pawn->GetAttachedActors(Hidden, false, true);
		for (AActor* Each : Hidden)
		{
			Capture->HiddenActors.Add(Each);
		}
		const FVector From = Camera->GetCameraLocation();
		const FRotator Look = Camera->GetCameraRotation();
		Capture->SetWorldLocationAndRotation(From, Look);
		Capture->CaptureScene();
		TArray<FLinearColor> Pixels;
		FTextureRenderTargetResource* Resource = A.Picture->GameThread_GetRenderTargetResource();
		const FIntRect Middle(Size / 2, Size / 2, Size / 2 + 1, Size / 2 + 1);
		if (!Resource || !Resource->ReadLinearColorPixels(Pixels, FReadSurfaceDataFlags(RCM_MinMax), Middle) || Pixels.IsEmpty())
		{
			return false;
		}
		const double Depth = Pixels[0].R;
		Out = From + Look.Vector() * Depth;
		return Depth > 1.0 && Depth < 1000000.0;
	}

	// The player hangs in the air with the camera there
	void HangAt(const FRun& R, const FVector& CameraAt)
	{
		AFGCharacterPlayer* Character = GetCharacter(R);
		// A machine's top or a slope at the feet would push the player and turn the view
		Character->SetActorEnableCollision(false);
		Character->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
		Character->GetCharacterMovement()->StopMovementImmediately();
		const FVector Eyes = R.GetPlayer()->PlayerCameraManager->GetCameraLocation() - Character->GetActorLocation();
		Character->TeleportTo(CameraAt - Eyes, Character->GetActorRotation(), false, true);
	}

	enum class EPress : uint8 { Click, Twitch, QuickTwitch, Hold };
	const TCHAR* const PressNames[] = { TEXT("click"), TEXT("click with a 1 degree twitch, held 0.4 s"), TEXT("quick click with a 1 degree twitch"), TEXT("click held 1 s") };

	// The camera at From, the crosshair on A->Target; the seen point and the corners are written down as the button goes down
	void AddPressFrom(FRun& R, const FAimRef& A, TFunction<FVector(FRun&)> From, EPress Press)
	{
		R.Steps.Add([From](FRun& Self)
		{
			HangAt(Self, From(Self));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(3));
		AddLook(R, [A](FRun&) { return A->Target; });
		// AddLook is content with 0.08 degrees, 14 cm at 100 m
		R.Steps.Add([A](FRun& Self)
		{
			LookAt(Self, A->Target);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(20));
		R.Steps.Add([A, Press](FRun& Self)
		{
			A->Before = VectorArray(GetTool(Self), TEXT("CornerLocations"));
			const APlayerCameraManager* Camera = Self.GetPlayer()->PlayerCameraManager;
			const double Turned = FMath::RadiansToDegrees(FMath::Acos(FMath::Min(1.0, FVector::DotProduct(Camera->GetCameraRotation().Vector(), (A->Target - Camera->GetCameraLocation()).GetSafeNormal()))));
			if (Turned > 0.01)
			{
				Self.Check(false, FString::Printf(TEXT("the camera looks %.2f degrees beside the target as the button goes down"), Turned));
			}
			if (!SeenPoint(Self, *A, A->Seen))
			{
				A->Seen = FVector::ZeroVector;
			}
			++A->Clicks;
			if (Press == EPress::Click)
			{
				PressKey(Self, EKeys::LeftMouseButton);
			}
			else
			{
				MouseButton(Self, IE_Pressed);
			}
			return EStep::Next;
		});
		if (Press != EPress::Click)
		{
			R.Steps.Add(WaitSeconds(Press == EPress::Hold ? 1.0 : 0.05));
			R.Steps.Add([Press](FRun& Self)
			{
				if (Press != EPress::Hold)
				{
					Self.GetPlayer()->SetControlRotation(Self.GetPlayer()->GetControlRotation() + FRotator(1.0, 0.5, 0.0));
				}
				return EStep::Next;
			});
			R.Steps.Add(WaitSeconds(Press == EPress::Twitch ? 0.35 : 0.05));
			R.Steps.Add([](FRun& Self)
			{
				MouseButton(Self, IE_Released);
				return EStep::Next;
			});
		}
		R.Steps.Add(WaitFrames(8));
	}

	// An area without a height given by hand for the tool, around a point
	void SetAimArea(FRun& R, FAimState& A, const FVector& Middle, double HalfSize, double Low, double High)
	{
		A.Scene.Corners.Reset();
		if (HalfSize > 0.0)
		{
			for (const FVector2D& Sign : { FVector2D(-1, -1), FVector2D(-1, 1), FVector2D(1, 1), FVector2D(1, -1) })
			{
				A.Scene.Corners.Add(Middle + A.Ahead * (Sign.X * HalfSize) + A.Right * (Sign.Y * HalfSize));
			}
		}
		A.Scene.Area.MinZ = Low;
		A.Scene.Area.MaxZ = High;
		SetToolArea(R, A.Scene);
		A.Low = Low;
		A.High = High;
	}

	void AddAimPlace(FRun& R, const FAimRef& A)
	{
		AddEquipTool(R);
		R.Steps.Add([A](FRun& Self)
		{
			const APawn* Pawn = Self.GetPlayer()->GetPawn();
			A->Ahead = Pawn->GetActorForwardVector().GetSafeNormal2D();
			A->Right = FVector(-A->Ahead.Y, A->Ahead.X, 0.0);
			// Whoever sits at the computer moves its mouse: 0.1 degrees are 17 cm at 100 m
			Self.GetPlayer()->SetIgnoreLookInput(true);
			Self.Check(GroundBelow(Self.GetWorld(), Pawn->GetActorLocation() + A->Ahead * 4000.0, A->Center) && SelectState(GetTool(Self), TEXT("NewEnumerator1")), TEXT("ground ahead, corner mode"));
			return EStep::Next;
		});
	}

	// What the clicks of this kind came to: a pillar at most 10 cm beside the seen point, one more than before
	void CheckPlaced(FRun& R, FAimState& A, const FString& What, const FString& Rays)
	{
		const TArray<FVector> After = VectorArray(GetTool(R), TEXT("CornerLocations"));
		TArray<FVector> New = After;
		New.RemoveAll([&A](const FVector& Each) { return A.Before.ContainsByPredicate([&Each](const FVector& Old) { return Old.Equals(Each, 0.01); }); });
		const double Off = New.Num() == 1 ? FVector::Dist2D(New[0], A.Seen) : -1.0;
		const bool bLimits = FMath::IsNearlyEqual(AreaBottom(R), A.Low, 0.1) && FMath::IsNearlyEqual(AreaTop(R), A.High, 0.1);
		R.Check(After.Num() == A.Before.Num() + 1 && New.Num() == 1 && Off <= 10.0 && A.Seen != FVector::ZeroVector, FString::Printf(TEXT("%s: corners %d to %d, the pillar %.1f cm beside the seen point %s%s%s"),
			*What, A.Before.Num(), After.Num(), Off, *A.Seen.ToCompactString(), bLimits || A.Before.Num() < 3 ? TEXT("") : TEXT(", the height changed"), *Rays));
	}

	// AA-144 (1), (2), (3), (7): the pillar stands where the crosshair was as the button went down, on the surface the player sees; a click
	// on a pillar takes that pillar away. Every click leaves one line in the log
	void AddAreaAim(FRun& R)
	{
		const FAimRef A = MakeShared<FAimState>();
		const TSharedRef<TUniquePtr<FClickLines>> Lines = MakeShared<TUniquePtr<FClickLines>>();
		AddAimPlace(R, A);
		R.Steps.Add([A, Lines](FRun& Self)
		{
			*Lines = MakeUnique<FClickLines>();
			// Side by side, seen from the player's side with nothing in between
			AddLightweight(Self, A->Pieces, TEXT("Build_Foundation_8x1_01"), TEXT("Recipe_Foundation_8x1_01"), FTransform(A->At(0, 1500, 100)));
			AddLightweight(Self, A->Pieces, TEXT("Build_Wall_8x4_01"), TEXT("Recipe_Wall_8x4_01"), FTransform(A->At(0, 3000, 50)));
			AddLightweight(Self, A->Pieces, TEXT("Build_FoundationGlass_01"), TEXT("Recipe_FoundationGlass_01"), FTransform(A->At(0, 7500, 300)));
			AddActor(Self, A->Scene, A->Pieces, TEXT("Build_ConstructorMk1"), TEXT("Recipe_ConstructorMk1"), FTransform(A->At(0, 4500, 50)));
			AddActor(Self, A->Scene, A->Pieces, TEXT("Build_ConveyorBeltMk1"), TEXT("Recipe_ConveyorBeltMk1"), FTransform(A->At(0, 6000, 150)), [](AFGBuildable* Actor)
			{
				if (TArray<FSplinePointData>* Spline = Cast<AFGBuildableConveyorBelt>(Actor)->GetMutableSplinePointData())
				{
					Spline->Reset();
					Spline->Emplace(FVector(0, -400, 0), FVector(0, 800, 0));
					Spline->Emplace(FVector(0, 400, 0), FVector(0, 800, 0));
				}
			});
			return EStep::Next;
		});
		R.Steps.Add(WaitCalm(60));
		struct FSurface
		{
			const TCHAR* Name;
			FVector At;
			// The camera's angle above the point
			double Angle;
			// Glass is not in the picture's depth: its collision, which is as flat, says where it is
			bool bGlass = false;
		};
		// Several places on the machine: its collision is a few boxes, what the player sees is not. Not on a corner of the landscape's
		// squares, where no trace from 5 m hits it, and not at the edge of the machine's top, where a millimetre decides
		const TArray<FSurface> Surfaces = { { TEXT("terrain"), FVector(30, 40, 0), 45 }, { TEXT("foundation"), FVector(60, 1470, 150), 45 }, { TEXT("wall"), FVector(0, 3080, 250), 15 },
			{ TEXT("machine, middle"), FVector(0, 4500, 250), 45 }, { TEXT("machine, side"), FVector(-250, 4650, 200), 30 }, { TEXT("machine, top"), FVector(-45, 4350, 620), 45 }, { TEXT("belt"), FVector(0, 6040, 150), 45 },
			{ TEXT("glass foundation"), FVector(60, 7470, 350), 45, true } };
		const auto Rays = [A](const FRun& Self)
		{
			// Information: how far beside the seen point each kind of trace hits
			const APlayerCameraManager* Camera = Self.GetPlayer()->PlayerCameraManager;
			const FVector From = Camera->GetCameraLocation(), To = From + Camera->GetCameraRotation().Vector() * 1000000.0;
			FString Out;
			const TPair<const TCHAR*, ECollisionChannel> Channels[] = { { TEXT("BuildGun"), ECC_GameTraceChannel5 }, { TEXT("Visibility"), ECC_Visibility }, { TEXT("WeaponInstantHit"), ECC_GameTraceChannel6 } };
			for (const TPair<const TCHAR*, ECollisionChannel>& Channel : Channels)
			{
				for (const bool bComplex : { false, true })
				{
					FCollisionQueryParams Params(TEXT("AATestRays"), bComplex, Self.GetPlayer()->GetPawn());
					Params.AddIgnoredActors(ToolIndicators(Self));
					Params.AddIgnoredActor(GetTool(Self));
					FHitResult Hit;
					const bool bHit = Self.GetWorld()->LineTraceSingleByChannel(Hit, From, To, Channel.Value, Params);
					Out += FString::Printf(TEXT("; %s%s %s"), Channel.Key, bComplex ? TEXT(" complex") : TEXT(""), bHit ? *FString::Printf(TEXT("%.1f cm %s"), FVector::Dist2D(Hit.Location, A->Seen),
						*GetNameSafe(HitOwner(Self.GetWorld(), Hit))) : TEXT("nothing"));
				}
			}
			return Out;
		};
		const TSharedRef<FString> RaysText = MakeShared<FString>();
		const auto Place = [&R, A, Rays, RaysText](const FSurface& Surface, double Distance, bool bArea, EPress Press)
		{
			R.Steps.Add([A, Surface, Distance, bArea](FRun& Self)
			{
				A->Target = A->At(Surface.At.X, Surface.At.Y, Surface.At.Z);
				// The area's near wall stands between the player and the point
				const double Half = bArea ? Distance * 30.0 : 0.0;
				SetAimArea(Self, *A, A->Target, Half, bArea ? A->Target.Z - 1000.0 : NoBottom, bArea ? A->Target.Z + 10000.0 : NoTop);
				return EStep::Next;
			});
			const auto From = [A, Surface, Distance](FRun&)
			{
				const double Angle = FMath::DegreesToRadians(Surface.Angle);
				return A->Target - A->Ahead * (FMath::Cos(Angle) * Distance * 100.0) + FVector(0, 0, FMath::Sin(Angle) * Distance * 100.0);
			};
			AddPressFrom(R, A, From, Press);
			R.Steps.Add([A, Surface, Distance, bArea, Press, Rays, RaysText](FRun& Self)
			{
				if (Surface.bGlass)
				{
					const APlayerCameraManager* Camera = Self.GetPlayer()->PlayerCameraManager;
					FCollisionQueryParams Params(TEXT("AATestGlass"), true, Self.GetPlayer()->GetPawn());
					Params.AddIgnoredActors(ToolIndicators(Self));
					Params.AddIgnoredActor(GetTool(Self));
					FHitResult Hit;
					Self.GetWorld()->LineTraceSingleByChannel(Hit, Camera->GetCameraLocation(), Camera->GetCameraLocation() + Camera->GetCameraRotation().Vector() * 1000000.0, ECC_GameTraceChannel5, Params);
					Self.Step(FString::Printf(TEXT("glass: the picture's depth ends %.1f cm from the collision"), FVector::Dist(Hit.Location, A->Seen)));
					A->Seen = Hit.Location;
				}
				*RaysText = Press == EPress::Click ? Rays(Self) : FString();
				CheckPlaced(Self, *A, FString::Printf(TEXT("%s, %.0f m, %s, %s"), Surface.Name, Distance, bArea ? TEXT("through a wall of the area") : TEXT("no area"), PressNames[static_cast<int32>(Press)]), *RaysText);
				return EStep::Next;
			});
		};
		for (const FSurface& Surface : Surfaces)
		{
			for (const double Distance : { 5.0, 30.0, 100.0 })
			{
				Place(Surface, Distance, false, EPress::Click);
				Place(Surface, Distance, true, EPress::Click);
			}
		}
		for (const EPress Press : { EPress::Twitch, EPress::QuickTwitch, EPress::Hold })
		{
			for (const double Distance : { 5.0, 50.0 })
			{
				Place(Surfaces[1], Distance, true, Press);
			}
			Place(Surfaces[1], 30.0, false, Press);
		}
		// The sky: nothing to stand on
		R.Steps.Add([A](FRun& Self)
		{
			SetAimArea(Self, *A, A->Center, 0.0, NoBottom, NoTop);
			A->Target = A->At(0, 0, 100000);
			return EStep::Next;
		});
		AddPressFrom(R, A, [A](FRun&) { return A->At(-1000, 0, 500); }, EPress::Click);
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AreaCorners(Self) == 0, FString::Printf(TEXT("a click at the sky: %d corners"), AreaCorners(Self)));
			return EStep::Next;
		});
		// The pillars of a square of 20 m, away from the buildings
		const auto Remove = [&R, A](int32 Index, double Distance, bool bFar, bool bLimits, EPress Press, bool bCount)
		{
			R.Steps.Add([A, Index, Distance, bFar, bLimits](FRun& Self)
			{
				const FVector Middle = A->At(0, -4000);
				SetAimArea(Self, *A, Middle, 1000.0, bLimits ? Middle.Z - 300.0 : NoBottom, bLimits ? Middle.Z + 1700.0 : NoTop);
				// The near left corner, where two walls meet before the player, or the far left one, seen through the near wall
				A->Corner = bFar ? 3 : 0;
				const TArray<AActor*> Pillars = ToolIndicators(Self);
				const AActor* const* Pillar = Pillars.FindByPredicate([](const AActor* Each) { return Each->GetClass()->GetName().StartsWith(TEXT("AreaActionsCorner")); });
				A->Radius = Pillar ? (*Pillar)->GetComponentsBoundingBox(true).GetExtent().X : 0.0;
				// Up and down the pillar, its middle and both sides of it
				const double Side = (Index % 3 - 1) * 0.7 * A->Radius;
				A->Target = A->Scene.Corners[A->Corner] + A->Right * Side + FVector(0, 0, 150.0 + Index * 37 % 1400);
				if (Index == 0)
				{
					Self.Check(A->Radius > 1.0, FString::Printf(TEXT("a pillar's radius %.1f cm, %s"), A->Radius, Pillar ? *(*Pillar)->GetComponentsBoundingBox(true).ToString() : TEXT("none")));
				}
				return EStep::Next;
			});
			AddPressFrom(R, A, [A, Index, Distance](FRun&)
			{
				// Straight before the near one, higher or lower, over the rise in the ground 80 m back; the far one from the side, past the near one and across the wall between them
				const FVector Back = A->Corner == 3 ? A->Ahead * -0.94 + A->Right * 0.34 : -A->Ahead;
				return FVector(FVector2D(A->Target + Back * Distance * 100.0), FMath::Max(A->Center.Z + 200.0 + Distance * 6.0, A->Target.Z + (Index % 4 - 1) * Distance * 15.0));
			}, Press);
			R.Steps.Add([A, Distance, bFar, bLimits, Press, bCount](FRun& Self)
			{
				const TArray<FVector> After = VectorArray(GetTool(Self), TEXT("CornerLocations"));
				const FVector Gone = A->Scene.Corners[A->Corner];
				const APlayerCameraManager* Camera = Self.GetPlayer()->PlayerCameraManager;
				const bool bVisible = A->Seen == FVector::ZeroVector || FVector::Dist(Camera->GetCameraLocation(), A->Seen) > FVector::Dist(Camera->GetCameraLocation(), A->Target);
				const bool bGood = After.Num() == 3 && !After.ContainsByPredicate([&Gone](const FVector& Each) { return Each.Equals(Gone, 0.01); });
				A->All += bCount ? 1 : 0;
				A->Good += bCount && bGood ? 1 : 0;
				Self.Check(bGood && bVisible, FString::Printf(TEXT("a pillar %.0f m away, %s, %s, %s: corners 4 to %d (want 3, without the one clicked), nothing before it %d"), Distance,
					bFar ? TEXT("behind a wall of the area") : TEXT("where two walls meet"), bLimits ? TEXT("20 m high") : TEXT("no height limits"), PressNames[static_cast<int32>(Press)], After.Num(), bVisible));
				return EStep::Next;
			});
		};
		int32 Index = 0;
		for (const double Distance : { 4.0, 10.0, 30.0, 60.0, 100.0 })
		{
			for (const bool bFar : { false, true })
			{
				for (const bool bLimits : { true, false })
				{
					Remove(Index++, bFar ? Distance + 20.0 : Distance, bFar, bLimits, EPress::Click, true);
				}
			}
		}
		R.Steps.Add([A](FRun& Self)
		{
			Self.Check(A->Good == 20 && A->All == 20, FString::Printf(TEXT("pillars taken away by a click on them: %d of %d"), A->Good, A->All));
			return EStep::Next;
		});
		for (const EPress Press : { EPress::Twitch, EPress::QuickTwitch, EPress::Hold })
		{
			Remove(Index++, 30.0, false, true, Press, false);
			Remove(Index++, 40.0, true, true, Press, false);
		}
		R.Steps.Add([A, Lines](FRun& Self)
		{
			const int32 Count = Lines->IsValid() ? (*Lines)->Lines.Num() : -1;
			const int32 Whole = Lines->IsValid() ? Algo::CountIf((*Lines)->Lines, [](const FString& Line) { return Line.Contains(TEXT("the aim hit")) || Line.Contains(TEXT("no surface")); }) : 0;
			Lines->Reset();
			Self.Check(Count == A->Clicks && Whole == Count, FString::Printf(TEXT("%d lines in the log for %d clicks, %d with what the aim hit"), Count, A->Clicks, Whole));
			return EStep::Next;
		});
	}

	// AA-144 (4), (5): what the tool shows under the crosshair. The marker is a pillar that is not one of the area's
	struct FMarkerSeen
	{
		AActor* Marker = nullptr;
		bool bShown = false;
		int32 Pillars = 0, Red = 0;
	};

	FMarkerSeen SeeMarker(const FRun& R)
	{
		FMarkerSeen Out;
		const UObject* Tool = GetTool(R);
		const FArrayProperty* Property = Tool ? FindFProperty<FArrayProperty>(Tool->GetClass(), TEXT("CornerIndicators")) : nullptr;
		const TArray<AActor*> Pillars = Property ? *Property->ContainerPtrToValuePtr<TArray<AActor*>>(Tool) : TArray<AActor*>();
		for (AActor* Each : ToolIndicators(R))
		{
			if (!IsValid(Each) || !Each->GetClass()->GetName().StartsWith(TEXT("AreaActionsCorner")))
			{
				continue;
			}
			if (!Pillars.Contains(Each))
			{
				Out.Marker = Each;
				Out.bShown = Out.bShown || !Each->IsHidden();
				continue;
			}
			const UStaticMeshComponent* Mesh = Each->FindComponentByClass<UStaticMeshComponent>();
			++Out.Pillars;
			Out.Red += Mesh && GetNameSafe(Mesh->GetMaterial(0)).Contains(TEXT("CornerRemove")) ? 1 : 0;
		}
		return Out;
	}

	void AddAreaMarker(FRun& R)
	{
		const FAimRef A = MakeShared<FAimState>();
		AddAimPlace(R, A);
		const auto Aim = [&R, A](const FVector& Target)
		{
			R.Steps.Add([A, Target](FRun& Self)
			{
				A->Target = A->At(Target.X, Target.Y, Target.Z);
				HangAt(Self, A->At(-500, 0, 350));
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(3));
			AddLook(R, [A](FRun&) { return A->Target; });
			R.Steps.Add(WaitFrames(12));
		};
		const auto Shows = [&R, A](const TCHAR* What, bool bMarker, int32 Red)
		{
			R.Steps.Add([A, What, bMarker, Red](FRun& Self)
			{
				const FMarkerSeen Now = SeeMarker(Self);
				Self.Check(Now.bShown == bMarker && Now.Red == Red, FString::Printf(TEXT("%s: marker shown %d (want %d), pillars %d, of them in the colour of taking away %d (want %d)"), What, Now.bShown, bMarker, Now.Pillars, Now.Red, Red));
				if (bMarker && Now.Marker)
				{
					const FBox Box = Now.Marker->GetComponentsBoundingBox(true);
					const bool bSeen = SeenPoint(Self, *A, A->Seen);
					const double Off = FVector::Dist2D(Box.GetCenter(), A->Seen);
					Self.Check(bSeen && Off <= 10.0 && FMath::Abs(Box.Min.Z - A->Seen.Z) <= 10.0, FString::Printf(TEXT("%s: the marker stands %.1f cm beside the seen point, its foot %.1f cm above it, %.1f cm wide"), What, Off, Box.Min.Z - A->Seen.Z, Box.GetSize().X));
					Self.Check(!Now.Marker->GetActorEnableCollision() && !Now.Marker->GetIsReplicated(), TEXT("the marker has no collision and is in this player's game only"));
				}
				return EStep::Next;
			});
		};
		const auto Shot = [&R](const TCHAR* Name)
		{
			R.Steps.Add(WaitSeconds(1.5));
			R.Steps.Add([Name](FRun& Self)
			{
				const FString File = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Screenshots"), FString::Printf(TEXT("AAMarker_%s.png"), Name));
				FScreenshotRequest::RequestScreenshot(File, true, false);
				Self.Step(FString::Printf(TEXT("screenshot %s"), *File));
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(10));
		};
		const auto Click = [&R](const TCHAR* What, int32 Want)
		{
			R.Steps.Add([](FRun& Self)
			{
				PressKey(Self, EKeys::LeftMouseButton);
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(8));
			R.Steps.Add([What, Want](FRun& Self)
			{
				Self.Check(AreaCorners(Self) == Want, FString::Printf(TEXT("%s: corners %d (want %d)"), What, AreaCorners(Self), Want));
				return EStep::Next;
			});
		};
		// The game's greeting covers the middle of the screen for the first seconds
		R.Steps.Add(WaitSeconds(20.0));
		const FVector Ground(30, 40, 0);
		Aim(Ground);
		Shows(TEXT("the ground"), true, 0);
		Shot(TEXT("ground"));
		Click(TEXT("a click where the marker stands"), 1);
		R.Steps.Add([A](FRun& Self)
		{
			const TArray<FVector> Corners = VectorArray(GetTool(Self), TEXT("CornerLocations"));
			Self.Check(Corners.Num() == 1 && FVector::Dist2D(Corners[0], A->Seen) <= 10.0, TEXT("the pillar stands where the marker was"));
			return EStep::Next;
		});
		// The crosshair is on the new pillar's foot; a little above it, on the pillar itself
		Aim(Ground + FVector(0, 0, 120));
		Shows(TEXT("the pillar"), false, 1);
		R.Steps.Add([A](FRun& Self)
		{
			// Everything drawn there: a second mesh in the old colour once hid the new one
			for (TObjectIterator<UPrimitiveComponent> It; It; ++It)
			{
				if (It->GetWorld() == Self.GetWorld() && It->IsRegistered() && It->IsVisible() && It->GetOwner() && !It->GetOwner()->IsHidden() && It->Bounds.SphereRadius < 1000000.0 && It->Bounds.GetBox().ExpandBy(5.0).IsInside(A->Target)
					&& It->Bounds.GetBox().GetSize().X < 300.0)
				{
					Self.Step(FString::Printf(TEXT("at the pillar: %s of %s, %s, material %s, %d slots, overlay %s"), *It->GetName(), *GetNameSafe(It->GetOwner()), *It->GetClass()->GetName(), *GetNameSafe(It->GetMaterial(0)), It->GetNumMaterials(),
						It->IsA<UMeshComponent>() ? *GetNameSafe(Cast<UMeshComponent>(*It)->GetOverlayMaterial()) : TEXT("-")));
				}
			}
			return EStep::Next;
		});
		Shot(TEXT("pillar"));
		Aim(FVector(30, 300, 0));
		Shows(TEXT("beside the pillar"), true, 0);
		Shot(TEXT("beside"));
		Aim(Ground + FVector(0, 0, 120));
		Click(TEXT("a click on the coloured pillar"), 0);
		Shows(TEXT("the pillar gone"), true, 0);
		Aim(FVector(0, 0, 100000));
		Shows(TEXT("the sky"), false, 0);
		Click(TEXT("a click at the sky"), 0);
		Aim(Ground);
		AddOpenMenu(R);
		Shows(TEXT("the menu open"), false, 0);
		AddCloseMenu(R);
		Aim(Ground);
		Shows(TEXT("the menu closed"), true, 0);
		for (const TCHAR* Mode : { TEXT("NewEnumerator14"), TEXT("NewEnumerator10") })
		{
			R.Steps.Add([Mode](FRun& Self)
			{
				Self.Check(SelectState(GetTool(Self), Mode), FString::Printf(TEXT("mode %s"), Mode));
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(5));
			R.Steps.Add([Mode](FRun& Self)
			{
				// "Clear" is over at once and gives the mode before it back
				const FMarkerSeen Now = SeeMarker(Self);
				if (FCString::Strcmp(Mode, TEXT("NewEnumerator14")) == 0)
				{
					Self.Check(!Now.bShown && Now.Red == 0, FString::Printf(TEXT("mode %s: marker shown %d"), Mode, Now.bShown));
				}
				else
				{
					Self.Step(FString::Printf(TEXT("mode %s: marker shown %d"), Mode, Now.bShown));
				}
				return EStep::Next;
			});
		}
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator1")), TEXT("corner mode again"));
			return EStep::Next;
		});
		Aim(Ground);
		Shows(TEXT("the corner mode again"), true, 0);
		// The pillar where two walls meet
		R.Steps.Add([A](FRun& Self)
		{
			SetAimArea(Self, *A, A->At(330, 340), 300.0, A->Center.Z - 100.0, A->Center.Z + 300.0);
			return EStep::Next;
		});
		Aim(Ground + FVector(0, 0, 120));
		Shows(TEXT("a pillar of an area of four"), false, 1);
		Shot(TEXT("area"));
		// Without the tool the area's own pillars cannot be told from the marker by their class
		const TSharedRef<TWeakObjectPtr<AActor>> Marker = MakeShared<TWeakObjectPtr<AActor>>();
		R.Steps.Add([Marker](FRun& Self)
		{
			*Marker = SeeMarker(Self).Marker;
			Self.Check(Marker->IsValid(), TEXT("the hidden marker is there before the tool goes"));
			return EStep::Next;
		});
		AddPutToolAway(R);
		R.Steps.Add([Marker](FRun& Self)
		{
			int32 Shown = 0;
			for (const AActor* Each : ToolIndicators(Self))
			{
				Shown += IsValid(Each) && !Each->IsHidden() ? 1 : 0;
			}
			Self.Step(FString::Printf(TEXT("the area's own indicators still shown: %d"), Shown));
			Self.Check(!Marker->IsValid(), TEXT("the tool put away: the marker is gone"));
			return EStep::Next;
		});
	}

	// AA-144 (6): the marker's cost in every frame, on the big save, an area of four pillars drawn, the camera turning
	void AddBigSaveMarker(FRun& R)
	{
		const FAimRef A = MakeShared<FAimState>();
		struct FCost { double Sum = 0.0, Most = 0.0; int32 Frames = 0, Shown = 0; double Yaw = 0.0; };
		const TSharedRef<FCost> Cost = MakeShared<FCost>();
		AddEquipTool(R);
		R.Steps.Add([A](FRun& Self)
		{
			const APawn* Pawn = Self.GetPlayer()->GetPawn();
			A->Ahead = Pawn->GetActorForwardVector().GetSafeNormal2D();
			A->Right = FVector(-A->Ahead.Y, A->Ahead.X, 0.0);
			A->Center = Pawn->GetActorLocation();
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator1")), TEXT("corner mode"));
			SetAimArea(Self, *A, A->Center, 2000.0, A->Center.Z - 1000.0, A->Center.Z + 3000.0);
			Self.GetPlayer()->SetIgnoreLookInput(true);
			Self.GetPlayer()->SetControlRotation(FRotator(-25.0, Pawn->GetActorRotation().Yaw, 0.0));
			return EStep::Next;
		});
		R.Steps.Add(WaitCalm(60));
		R.Steps.Add([Cost](FRun& Self)
		{
			Self.bMeasureFrames = true;
			if (Cost->Frames > 0)
			{
				Cost->Sum += Self.MaxModMs;
				Cost->Most = FMath::Max(Cost->Most, Self.MaxModMs);
				Cost->Shown += SeeMarker(Self).bShown ? 1 : 0;
			}
			Self.MaxFrameMs = Self.MaxModMs = 0.0;
			Self.GetPlayer()->SetControlRotation(Self.GetPlayer()->GetControlRotation() + FRotator(0.0, 1.0, 0.0));
			if (++Cost->Frames <= 360)
			{
				return EStep::Wait;
			}
			Self.bMeasureFrames = false;
			Self.Check(Cost->Shown > 180, FString::Printf(TEXT("the marker was shown in %d of 360 frames"), Cost->Shown));
			Self.Check(Cost->Most > 0.0 && Cost->Most <= 1.0, FString::Printf(TEXT("the mod's part of a frame with the marker: at most %.3f ms (want 1), on average %.3f ms"), Cost->Most, Cost->Sum / 360.0));
			return EStep::Next;
		});
	}

	// AA-144 (1), (4): one building of each kind of a big save looked at from 25 m: the marker is never held up in the air by something the
	// player does not see. The Build Gun's own ray is written down beside it
	void AddBigSaveAim(FRun& R)
	{
		static constexpr int32 Looks = 5;
		struct FLook { TArray<TWeakObjectPtr<AFGBuildable>> Kinds; int32 Kind = 0, Look = 0, Frames = 0, Seen = 0, Bad = 0, Boxes = 0, MouseBad = 0; TMap<FString, FVector2D> Stops, BadStops; };
		const FAimRef A = MakeShared<FAimState>();
		const TSharedRef<FLook> L = MakeShared<FLook>();
		AddEquipTool(R);
		R.Steps.Add([L](FRun& Self)
		{
			TSet<UClass*> Classes;
			for (TActorIterator<AFGBuildable> It(Self.GetWorld()); It; ++It)
			{
				if (!Classes.Contains(It->GetClass()) && !It->IsA<AFGBuildableWire>())
				{
					Classes.Add(It->GetClass());
					L->Kinds.Add(*It);
				}
			}
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator1")) && L->Kinds.Num() > 20, FString::Printf(TEXT("corner mode, kinds of buildings: %d"), L->Kinds.Num()));
			Self.GetPlayer()->SetIgnoreLookInput(true);
			Self.StepTimeoutSec = 900.0;
			return EStep::Next;
		});
		R.Steps.Add([A, L](FRun& Self)
		{
			if (L->Kind >= L->Kinds.Num())
			{
				return EStep::Next;
			}
			const AFGBuildable* Building = L->Kinds[L->Kind].Get();
			if (!Building)
			{
				++L->Kind;
				return EStep::Wait;
			}
			const FVector Middle = Building->GetComponentsBoundingBox(false).GetCenter(), Ahead = Building->GetActorForwardVector().GetSafeNormal2D();
			const FVector Right(-Ahead.Y, Ahead.X, 0.0);
			const FVector Targets[Looks] = { Middle, Middle + Right * 500.0, Middle - Right * 500.0, Middle + FVector(0, 0, 300), Middle + Ahead * 1000.0 - FVector(0, 0, 300) };
			if (L->Frames == 0)
			{
				HangAt(Self, Middle - Ahead * 2200.0 + Right * 700.0 + FVector(0, 0, 1000));
			}
			LookAt(Self, Targets[L->Look]);
			// The world around a new place loads first
			if (++L->Frames < (L->Look == 0 ? 40 : 10))
			{
				return EStep::Wait;
			}
			const APlayerCameraManager* Camera = Self.GetPlayer()->PlayerCameraManager;
			const FVector From = Camera->GetCameraLocation(), Along = Camera->GetCameraRotation().Vector();
			FVector Point;
			const double Seen = SeenPoint(Self, *A, Point) ? FVector::Dist(From, Point) : 1000000.0;
			FCollisionQueryParams Params(TEXT("AreaActionsTest"), true, Self.GetPlayer()->GetPawn());
			Params.AddIgnoredActors(ToolIndicators(Self));
			FHitResult Hit;
			const bool bHit = Self.GetWorld()->LineTraceSingleByChannel(Hit, From, From + Along * 100000.0, ECC_GameTraceChannel5, Params);
			const UPrimitiveComponent* Component = Hit.GetComponent();
			const UClass* Class = bHit ? AreaActionsBuildings::ClassFromHit(Self.GetWorld(), Hit) : nullptr;
			const FMarkerSeen Now = SeeMarker(Self);
			const double Shown = Now.bShown ? FVector::Dist(From, Now.Marker->GetActorLocation() - FVector(0, 0, 150)) : 0.0;
			++L->Seen;
			// The other modes' ray goes through the box around a blueprint too
			FHitResult Mouse;
			if (Hit.GetActor() && Hit.GetActor()->IsA<AFGBlueprintProxy>())
			{
				++L->Boxes;
				Cast<AAreaActionsEquipment>(GetTool(Self))->RaycastMouse(Mouse);
				L->MouseBad += Mouse.GetActor() && Mouse.GetActor()->IsA<AFGBlueprintProxy>() ? 1 : 0;
			}
			const auto Note = [&](TMap<FString, FVector2D>& Into, double Gap)
			{
				FVector2D& Each = Into.FindOrAdd(FString::Printf(TEXT("%s, component %s (%s), profile %s, %s"), *GetNameSafe(Class ? Class : Hit.GetActor() ? Hit.GetActor()->GetClass() : nullptr), *GetNameSafe(Component),
					*GetNameSafe(Component ? Component->GetClass() : nullptr), Component ? *Component->GetCollisionProfileName().ToString() : TEXT("none"), Component && Component->IsVisible() ? TEXT("visible") : TEXT("not visible")));
				Each.X += 1.0;
				Each.Y = FMath::Max(Each.Y, Gap);
			};
			if (bHit && Seen - Hit.Distance > 100.0)
			{
				Note(L->Stops, Seen - Hit.Distance);
			}
			if (Now.bShown && Seen - Shown > 100.0)
			{
				Note(L->BadStops, Seen - Shown);
				// What it stands on. Glass, water and plants are not in this picture, and a grid is seen through: only a box or a volume counts
				FHitResult At = Hit;
				for (int32 Through = 0; Through < 32 && At.GetComponent() && At.Distance < Shown - 50.0; ++Through)
				{
					Params.AddIgnoredComponent(At.GetComponent());
					At = FHitResult();
					Self.GetWorld()->LineTraceSingleByChannel(At, From, From + Along * 100000.0, ECC_GameTraceChannel5, Params);
				}
				const bool bUnseen = At.GetComponent() && At.GetComponent()->IsA<UShapeComponent>() && FMath::Abs(At.Distance - Shown) < 50.0;
				L->Bad += bUnseen ? 1 : 0;
				if (At.GetComponent() != Component)
				{
					Self.Step(FString::Printf(TEXT("behind %s the marker stands on %s, component %s"), *GetNameSafe(Component), *GetNameSafe(At.GetActor()), *GetNameSafe(At.GetComponent())));
				}
			}
			L->Frames = 1;
			if (++L->Look == Looks)
			{
				L->Look = L->Frames = 0;
				++L->Kind;
			}
			return EStep::Wait;
		});
		R.Steps.Add([L](FRun& Self)
		{
			for (const TPair<FString, FVector2D>& Each : L->Stops)
			{
				Self.Step(FString::Printf(TEXT("the ray stops before the seen surface: %s: %.0f times, up to %.1f m"), *Each.Key, Each.Value.X, Each.Value.Y / 100.0));
			}
			for (const TPair<FString, FVector2D>& Each : L->BadStops)
			{
				Self.Step(FString::Printf(TEXT("the marker stands before the seen surface: %s: %.0f times, up to %.1f m"), *Each.Key, Each.Value.X, Each.Value.Y / 100.0));
			}
			Self.Check(L->Boxes > 20 && L->MouseBad == 0, FString::Printf(TEXT("the box around a blueprint was in the way %d times, it stopped the other modes' ray in %d (want 0)"), L->Boxes, L->MouseBad));
			Self.Check(L->Seen > 100 && L->Bad == 0, FString::Printf(TEXT("%d looks, the marker held up by something unseen in %d (want 0)"), L->Seen, L->Bad));
			return EStep::Next;
		});
	}

	void AddWholeMap(FRun& R, const FSceneRef& S);

	// AA-131 (8): the heights of an area over the whole big save, and its limits moved
	void AddBigSaveHeight(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		const FHeightRef H = MakeShared<FHeightState>();
		AddWholeMap(R, S);
		AddLook(R, [](FRun& Self) { return Self.GetPlayer()->GetPawn()->GetActorLocation() + Self.GetPlayer()->GetPawn()->GetActorForwardVector() * 500.0 - FVector(0, 0, 200); });
		R.Steps.Add([H](FRun& Self)
		{
			Self.Check(SelectState(GetTool(Self), TEXT("NewEnumerator1")), TEXT("corner mode"));
			Self.MaxFrameMs = Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			H->Frame = GFrameCounter;
			PressKey(Self, EKeys::LeftMouseButton);
			return EStep::Next;
		});
		R.Steps.Add([H](FRun& Self)
		{
			if (AreaTop(Self) == NoTop)
			{
				return EStep::Wait;
			}
			Self.bMeasureFrames = false;
			Self.Check(AreaCorners(Self) == 5 && AreaBottom(Self) > NoBottom, FString::Printf(TEXT("the whole save's height read in %llu frames: %d corners, Z %.0f..%.0f"), GFrameCounter - H->Frame,
				AreaCorners(Self), AreaBottom(Self), AreaTop(Self)));
			Self.Check(Self.MaxModMs <= 50.0, FString::Printf(TEXT("longest frame of the mod's part while the height was read: %.1f ms (at most 50); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			return EStep::Next;
		});
		// The whole save again without limits, and a corner more: the height is being read
		auto Again = [&R, S]()
		{
			R.Steps.Add([S](FRun& Self)
			{
				SetToolArea(Self, *S);
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(5));
			R.Steps.Add([](FRun& Self)
			{
				PressKey(Self, EKeys::LeftMouseButton);
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(2));
		};
		Again();
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(AreaCorners(Self) == 5 && AreaTop(Self) == NoTop, TEXT("the height is being read as the tool is put away"));
			return EStep::Next;
		});
		AddPutToolAway(R);
		AddEquipTool(R);
		R.Steps.Add([](FRun& Self)
		{
			if (AreaTop(Self) == NoTop)
			{
				return EStep::Wait;
			}
			Self.Check(AreaCorners(Self) == 5 && AreaBottom(Self) > NoBottom, FString::Printf(TEXT("the tool taken again: %d corners, Z %.0f..%.0f"), AreaCorners(Self), AreaBottom(Self), AreaTop(Self)));
			return EStep::Next;
		});
		Again();
		R.Steps.Add([](FRun& Self)
		{
			PressKey(Self, EKeys::RightMouseButton);
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			const TArray<UUserWidget*> Entries = NamedButtons(Cast<UAreaActionsPopupBase>(ObjectValue(GetTool(Self), TEXT("PopupWidget"))), TEXT("Action_MassDismantle"));
			if (Entries.IsEmpty())
			{
				return EStep::Wait;
			}
			AreaActionsUI::Click(Entries[0]);
			Self.Check(AreaTop(Self) == NoTop && !ActiveAction(Self), TEXT("MassDismantle chosen while the height is being read: it waits"));
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			if (!ActiveAction(Self))
			{
				return EStep::Wait;
			}
			Self.Check(AreaTop(Self) < NoTop && AreaBottom(Self) > NoBottom, FString::Printf(TEXT("it starts with the height known: Z %.0f..%.0f"), AreaBottom(Self), AreaTop(Self)));
			return EStep::Next;
		});
		AddCloseWithX(R, TEXT("Widget_MessageYesNo"));
		R.Steps.Add([H](FRun& Self)
		{
			if (ActiveAction(Self) || TopWindow(Self))
			{
				return EStep::Wait;
			}
			// An area of 100 m around the player, its walls 40 m high
			const FVector At = Self.GetPlayer()->PlayerCameraManager->GetCameraLocation();
			H->Center = At;
			H->Low = At.Z - 1000.0;
			H->High = At.Z + 3000.0;
			H->Scene.Corners = { H->At(1000, -5000), H->At(1000, 5000), H->At(10000, 5000), H->At(10000, -5000) };
			H->Scene.Area.MinZ = H->Low;
			H->Scene.Area.MaxZ = H->High;
			SetToolArea(Self, H->Scene);
			return EStep::Next;
		});
		// The window's own frames are over
		R.Steps.Add(WaitCalm(30));
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		// High on the near wall, 10 m ahead: nothing stands before it
		AddDrag(R, [H](FRun&) { return H->At(1000, 0, 2500); }, [H](FRun&) { return H->At(1000, 0, 2900); });
		AddLook(R, [H](FRun&) { return H->At(1000, 0, 2500); });
		R.Steps.Add([](FRun&)
		{
			for (int32 Notch = 0; Notch < 5; ++Notch)
			{
				TurnWheel(1.0f);
			}
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([H](FRun& Self)
		{
			CheckLimits(Self, H->Low, H->High + 900.0, 4, TEXT("4 m by hand and five notches in one frame"));
			Self.Check(Self.MaxModMs <= 50.0, FString::Printf(TEXT("longest frame of the mod's part while the limit moved: %.1f ms (at most 50); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			return EStep::Next;
		});
	}

	// AA-084: every window of the tool and the game's popups it uses, as the player sees them, for the comparison with the game's own
	// windows (screenshots with the UI, <Saved>/Screenshots/AAWindow_<width>x<height>_<name>.png); at a question, with no window of the
	// tool open, the mouse cursor shows
	void AddWindowShots(FRun& R)
	{
		auto Shot = [&R](const TCHAR* Name)
		{
			R.Steps.Add(WaitFrames(20));
			R.Steps.Add([Name](FRun& Self)
			{
				FVector2D Size = FVector2D::ZeroVector;
				if (GEngine && GEngine->GameViewport)
				{
					GEngine->GameViewport->GetViewportSize(Size);
				}
				const FString File = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Screenshots"), FString::Printf(TEXT("AAWindow_%.0fx%.0f_%s.png"), Size.X, Size.Y, Name));
				FScreenshotRequest::RequestScreenshot(File, true, false);
				Self.Step(FString::Printf(TEXT("screenshot %s"), *File));
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(10));
		};
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			MakeAvailable(Self, Asset::IronRod);
			for (int32 Index = 0; Index < 3; ++Index)
			{
				Scene.Inside.Add(SpawnMachine(Self, Asset::Constructor, Scene.Slot(Index), Asset::IronPlate, 10, 5));
			}
			Scene.Inside.Add(SpawnStorage(Self, Scene.Slot(3), 20, 0));
			AddControlMachines(Self, Scene, Asset::IronPlate, 4, 2);
		});
		Shot(TEXT("status"));
		// The game's own windows of a Constructor and a Storage Container of the scene, for the comparison
		auto GameWindow = [&R, S, &Shot](int32 Index, const TCHAR* Name)
		{
			R.Steps.Add([S, Index](FRun& Self)
			{
				AFGBuildable* Building = S->Inside.IsValidIndex(Index) ? S->Inside[Index].Get() : nullptr;
				AFGHUD* HUD = Self.GetPlayer() ? Cast<AFGHUD>(Self.GetPlayer()->GetHUD()) : nullptr;
				// mInteractWidgetSoftClass is protected: read through reflection
				const FSoftClassProperty* Soft = Building ? FindFProperty<FSoftClassProperty>(Building->GetClass(), TEXT("mInteractWidgetSoftClass")) : nullptr;
				const TSubclassOf<UFGInteractWidget> Class = Soft ? Cast<UClass>(Soft->GetPropertyValue_InContainer(Building).LoadSynchronous()) : nullptr;
				Self.Check(HUD && Class, FString::Printf(TEXT("game window of %s: %s"), *GetNameSafe(Building), *GetNameSafe(Class)));
				if (HUD && Class)
				{
					HUD->OpenInteractUI(Class, Building);
				}
				return EStep::Next;
			});
			Shot(Name);
			R.Steps.Add([](FRun& Self)
			{
				AFGHUD* HUD = Self.GetPlayer() ? Cast<AFGHUD>(Self.GetPlayer()->GetHUD()) : nullptr;
				if (HUD && HUD->GetGameUI())
				{
					HUD->GetGameUI()->PopAllWidgets();
				}
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(10));
		};
		GameWindow(0, TEXT("game_constructor"));
		GameWindow(3, TEXT("game_storage"));
		// The first menu shows the help by itself; Done hides it (the test's own settings file)
		AddOpenMenu(R);
		Shot(TEXT("menu_help"));
		R.Steps.Add([](FRun& Self)
		{
			UAreaActionsPopupBase* Popup = GetPopup(Self);
			for (int32 Step = 0; Step < 20 && TutorialShown(Self); ++Step)
			{
				PressButton(Popup, TEXT("TutorialNext"));
			}
			Self.Check(!TutorialShown(Self), TEXT("help done"));
			return EStep::Next;
		});
		Shot(TEXT("menu"));
		AddCloseMenu(R);
		AddOpenAction(R, TEXT("SetRecipe"));
		AddCheckRecipeWindowLayout(R);
		Shot(TEXT("setrecipe"));
		AddCloseWithX(R, TEXT("Widget_SetRecipe"));
		AddOpenAction(R, TEXT("Copy"));
		AddOnWindow(R, TEXT("Widget_Copy"), [](FRun& Self, UUserWidget* Window) {});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			const UAreaActionPlaceCopies* Place = PlaceAction(Self);
			const FString Want = Place ? FString::FromInt(FMath::CeilToInt32((Place->GetFrame().Width - 1.0) / 100.0)) : FString(TEXT("no action"));
			const FString Text = DrawnNumber(TopWindow(Self), TEXT("XNumberBox"));
			Self.Check(Text == Want && Text != TEXT("0"), FString::Printf(TEXT("Copy's X field shows '%s' (want '%s', the area's width)"), *Text, *Want));
			return EStep::Next;
		});
		Shot(TEXT("copy"));
		AddCloseWithX(R, TEXT("Widget_Copy"));
		AddOpenAction(R, TEXT("Fill"));
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window) {});
		Shot(TEXT("fill"));
		AddCloseWithX(R, TEXT("Widget_Fill"));
		AddOpenAction(R, TEXT("SetClock"));
		AddOnWindow(R, TEXT("Widget_SetClock"), [](FRun& Self, UUserWidget* Window) { SetBox(Window, TEXT("ClockPercent"), 150.0); });
		Shot(TEXT("clock"));
		AddCloseWithX(R, TEXT("Widget_SetClock"));
		AddOpenAction(R, TEXT("MassDismantle"));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [](FRun& Self, UUserWidget* Window)
		{
			const APlayerController* Player = Self.GetPlayer();
			Self.Check(Player && Player->bShowMouseCursor && !TopToolWindow(Self), FString::Printf(TEXT("question with no window of the tool: mouse cursor shown %d"),
				Player ? Player->bShowMouseCursor : -1));
		});
		// AA-137: every answer's text stands in the middle of its button
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [](FRun& Self, UUserWidget* Window)
		{
			for (const TCHAR* Name : { TEXT("YesButton"), TEXT("NoButton"), TEXT("ChoiceButton2"), TEXT("CancelButton") })
			{
				const UUserWidget* Button = Cast<UUserWidget>(Window->GetWidgetFromName(Name));
				const UWidget* Text = Button ? Button->GetWidgetFromName(TEXT("mTextObject")) : nullptr;
				const FGeometry Whole = Button ? Button->GetCachedGeometry() : FGeometry(), Part = Text ? Text->GetCachedGeometry() : FGeometry();
				const double Left = Part.GetAbsolutePosition().X - Whole.GetAbsolutePosition().X;
				const double Right = Whole.GetAbsoluteSize().X - Part.GetAbsoluteSize().X - Left;
				Self.Check(Text && Left > 0.0 && FMath::Abs(Left - Right) <= 2.0, FString::Printf(TEXT("%s: %.1f px left of the text, %.1f right"), Name, Left, Right));
			}
		});
		Shot(TEXT("question"));
		AddPress(R, TEXT("Widget_MessageYesNo"), TEXT("CancelButton"));
		AddOpenAction(R, TEXT("SetRecipe"));
		AddPickRecipe(R, Asset::IronRod);
		AddOnWindow(R, TEXT("Widget_MessageOk"), [](FRun& Self, UUserWidget* Window) {});
		Shot(TEXT("message"));
		AddResultWindow(R, S);
	}

	// AA-092 (1): "No Build Cost": the window says the cost does not come back and has OK and Cancel only; Cancel leaves the world, OK
	// dismantles with the contents in the crates (as DismantleNoCost)
	void AddDismantleNoCostWindow(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		D->bNoCost = true;
		AddHost(R, [](FRun& Self)
		{
			AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>();
			if (State)
			{
				State->SetCheatNoCost(true);
			}
			Self.Check(State && State->GetCheatNoCost(), TEXT("No Build Cost on"));
			return EStep::Next;
		});
		AddDismantleScene(R, S, D);
		AddOpenAction(R, TEXT("MassDismantle"));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [](FRun& Self, UUserWidget* Window)
		{
			const UTextBlock* Message = Cast<UTextBlock>(Window->GetWidgetFromName(TEXT("MessageText")));
			const FString Text = Message ? Message->GetText().ToString() : FString();
			Self.Check(Text.Contains(TEXT("No Build Cost")) && Text.Contains(TEXT("does not come back")), FString::Printf(TEXT("the window says: %s"), *Text));
			Self.Check(!Window->GetWidgetFromName(TEXT("ChoiceButton2")), TEXT("two buttons only"));
			Self.Check(PressButton(Window, TEXT("NoButton")), TEXT("Cancel pressed"));
		});
		R.Steps.Add(WaitFrames(5));
		AddChecks(R, [S, D](FRun& Self)
		{
			const int32 Left = Algo::CountIf(S->Inside, [](const TWeakObjectPtr<AFGBuildable>& Weak) { return IsValid(Weak.Get()); });
			Self.Check(Left == S->Inside.Num() && !ActiveAction(Self) && NewCrates(Self, *S).IsEmpty(), FString::Printf(TEXT("Cancel: actors %d of %d stay, no crate, no action"), Left, S->Inside.Num()));
			return EStep::Next;
		});
		AddDismantle(R, S, TEXT("YesButton"), TEXT("OK"));
		AddCheckGone(R, S, D);
		AddCheckRefundCrate(R, S, D);
		AddHost(R, [](FRun& Self)
		{
			if (AFGGameState* State = Self.GetWorld()->GetGameState<AFGGameState>())
			{
				State->SetCheatNoCost(false);
			}
			return EStep::Next;
		});
	}

	// AA-092 (2): "Cost only": the crates hold the build cost and the machines' power shards and somersloops, none of what machines,
	// containers and crates held otherwise
	void AddDismantleCostOnly(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FDismantleRef D = MakeShared<FDismantleState>();
		TSharedRef<FCounts> Upgrades = MakeShared<FCounts>();
		AddScene(R, S, 4000.0, [D, Upgrades](FRun& Self, FScene& Scene)
		{
			BuildDismantleBasic(Self, Scene, *D);
			for (const TWeakObjectPtr<AFGBuildable>& Weak : Scene.Inside)
			{
				AFGBuildableManufacturer* Machine = Cast<AFGBuildableManufacturer>(Weak.Get());
				UFGInventoryComponent* Potential = Machine ? Machine->GetPotentialInventory() : nullptr;
				if (!Potential)
				{
					continue;
				}
				// A new game has unlocked no shard or somersloop slot: the slots are opened here past the game's filters (as AddWater)
				Self.Step(FString::Printf(TEXT("potential inventory of %s: %d slots"), *Machine->GetName(), Potential->GetSizeLinear()));
				if (Potential->GetSizeLinear() < 2)
				{
					Potential->Resize(2);
				}
				const FItemFilter ItemFilter = Potential->mItemFilter;
				const FFormFilter FormFilter = Potential->mFormFilter;
				Potential->mItemFilter.Unbind();
				Potential->mFormFilter.Unbind();
				int32 Slot = 0;
				for (const TCHAR* Name : { TEXT("Desc_CrystalShard"), TEXT("Desc_WAT1") })
				{
					const TSubclassOf<UFGItemDescriptor> Upgrade(GameClass(Name));
					const TSubclassOf<UFGItemDescriptor> Allowed = Potential->GetAllowedItemOnIndex(Slot);
					Potential->SetAllowedItemOnIndex(Slot, nullptr);
					const int32 Added = Upgrade ? Potential->AddStackToIndex(Slot, FInventoryStack(1, Upgrade), true) : 0;
					Potential->SetAllowedItemOnIndex(Slot, Allowed);
					Self.Step(FString::Printf(TEXT("%s into %s slot %d: %d"), Name, *Machine->GetName(), Slot, Added));
					++Slot;
				}
				Potential->mItemFilter = ItemFilter;
				Potential->mFormFilter = FormFilter;
				TArray<FInventoryStack> Stacks;
				Potential->GetInventoryStacks(Stacks);
				AddSolids(*Upgrades, Stacks);
			}
			Self.Check(Total(*Upgrades) == 2, FString::Printf(TEXT("upgrades in the Constructor: %s"), *ItemsText(*Upgrades)));
		});
		AddBoth(R, [S, D, Upgrades](FRun& Self)
		{
			if (!Self.bClient)
			{
				RecordRefund(Self, *S, *D);
				// The refund less what the buildings hold, with the upgrades back
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : D->Contents)
				{
					D->Expected.FindOrAdd(Entry.Key) -= Entry.Value;
				}
				for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : *Upgrades)
				{
					D->Expected.FindOrAdd(Entry.Key) += Entry.Value;
				}
				for (auto It = D->Expected.CreateIterator(); It; ++It)
				{
					if (It->Value == 0)
					{
						It.RemoveCurrent();
					}
				}
				Self.Step(FString::Printf(TEXT("cost only: expected %s (%d)"), *ItemsText(D->Expected), Total(D->Expected)));
				Send(Self, MsgExpected, Total(D->Expected));
			}
			CountWorld(Self, D->Pieces);
			D->Pieces.JobsBefore = AAreaActionsServerSubsystem::FinishedJobs;
			return EStep::Next;
		});
		AddDismantle(R, S, TEXT("ChoiceButton2"), TEXT("Cost only"));
		AddCheckGone(R, S, D);
		AddCheckRefundCrate(R, S, D);
	}

	// AA-091 (1), (3): the classes without meshes on their class default (a ladder and foundation passthroughs build
	// their meshes when they are placed), placed for real; with AreaActions.PreviewHolograms 0 every copy is drawn by the preview itself.
	// Placed, they have no meshes the preview finds and no box either, so the preview opens without drawing them
	void AddPreviewBox(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		TSharedRef<int32> Boxed = MakeShared<int32>(0);
		AddCopyScene(R, S, C, [Boxed](FRun& Self, FScene& Scene, FCopyState& Copy)
		{
			Copy.Base = Ground(Self, Scene.Center);
			const TCHAR* Names[][2] = { { TEXT("Build_Ladder"), TEXT("Recipe_Ladder") }, { TEXT("Build_FoundationPassthrough_Lift"), TEXT("Recipe_FoundationPassthrough_Lift") },
				{ TEXT("Build_FoundationPassthrough_Pipe"), TEXT("Recipe_FoundationPassthrough_Pipe") } };
			double X = -1500.0;
			for (const auto& Name : Names)
			{
				AFGBuildable* Actor = AddActor(Self, Scene, Copy, Name[0], Name[1], FTransform(Copy.Base + FVector(X, 0, 50)));
				X += 1500.0;
				if (!Actor)
				{
					continue;
				}
				AreaActionsBuildings::FSnapshot Snapshot;
				Snapshot.Class = Actor->GetClass();
				Snapshot.Actor = Actor;
				Snapshot.Transform = Actor->GetActorTransform();
				TArray<TPair<UStaticMesh*, FTransform>> Meshes;
				AreaActionsBuildings::GetMeshes(Self.GetWorld(), Snapshot, Meshes);
				FBox Box;
				const bool bBox = AreaActionsBuildings::GetLocalBox(Snapshot, Box);
				Self.Step(FString::Printf(TEXT("%s placed: %d meshes the preview draws, box %d %s, clearance %s"), Name[0], Meshes.Num(), bBox ? 1 : 0,
					*Box.ToString(), *Actor->GetCombinedClearanceBox().ToString()));
				*Boxed += Meshes.IsEmpty() ? 1 : 0;
			}
			AddControlStorages(Self, Scene);
		});
		R.Steps.Add([](FRun& Self)
		{
			IConsoleManager::Get().FindConsoleVariable(TEXT("AreaActions.PreviewHolograms"))->Set(0);
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Copy"));
		AddCopyWindow(R, FVector(0, 30, 0), 0.0, false, TEXT("PreviewButton"));
		R.Steps.Add(WaitPreview());
		R.Steps.Add([Boxed](FRun& Self)
		{
			// AA-091 (3): no game class reaches the box branch (no meshes and no box), so the branch is gone
			int32 Batches = 0;
			int32 Previews = 0;
			for (TActorIterator<AAreaActionsPreview> It(Self.GetWorld()); It; ++It)
			{
				Batches += It->FindComponentByClass<ULineBatchComponent>() ? 1 : 0;
				++Previews;
			}
			Self.Check(Previews == 1 && *Boxed == 3, FString::Printf(TEXT("preview of %d buildings without meshes open: %d previews"), *Boxed, Previews));
			Self.Check(Batches == 0, FString::Printf(TEXT("no box lines in the preview: %d line batches"), Batches));
			return EStep::Next;
		});
		AddCloseWithX(R, TEXT("Widget_Copy"));
		R.Steps.Add([](FRun& Self)
		{
			IConsoleManager::Get().FindConsoleVariable(TEXT("AreaActions.PreviewHolograms"))->Set(300);
			return EStep::Next;
		});
	}

	// --- The release gate (AA-080): questions the game does not show, a paid Fill, three loads, a big save ---

	// The scene of the question scenarios: a Truck Station and a Freight Platform that load, and the control stations
	void BuildLoadingStations(FRun& R, FScene& S)
	{
		S.Inside.Add(SpawnBuildable(R, Asset::TruckStation, S.Slot(0)));
		S.Inside.Add(SpawnBuildable(R, Asset::FreightPlatform, S.Slot(6)));
		for (const TWeakObjectPtr<AFGBuildable>& Station : S.Inside)
		{
			SetLoadMode(R.bClient ? nullptr : Station.Get(), true);
		}
		AddControlStations(R, S);
	}

	void CheckStationsStillLoad(FRun& R, const FScene& S)
	{
		for (const TWeakObjectPtr<AFGBuildable>& Station : S.Inside)
		{
			R.Check(Station.IsValid() && LoadMode(Station.Get()), FString::Printf(TEXT("%s still loads"), *GetNameSafe(Station.Get())));
		}
		CheckControlStations(R, S);
	}

	// AA-104 (1): a question the game never takes (forced here) ends its action after 2 s with one error line that names it; the next
	// question works as before
	void AddChoiceNotShown(FRun& R)
	{
		struct FState { TUniquePtr<FErrorCounter> Counter; double Clicked = 0.0; bool bStarted = false; };
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FState> State = MakeShared<FState>();
		AddScene(R, S, 4000.0, BuildLoadingStations);
		R.Steps.Add([State](FRun& Self)
		{
			UAreaActionsChoiceContent::bDropForTest = true;
			State->Counter = MakeUnique<FErrorCounter>();
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("SetStationLoadUnload"));
		R.Steps.Add([S, State](FRun& Self)
		{
			State->Clicked = State->Clicked > 0.0 ? State->Clicked : Self.Now();
			State->bStarted |= ActiveAction(Self) != nullptr;
			const double Waited = Self.Now() - State->Clicked;
			if (Waited < 1.0 || (ActiveAction(Self) && Waited < 10.0))
			{
				return EStep::Wait;
			}
			UAreaActionsChoiceContent::bDropForTest = false;
			GLog->Flush();
			Self.Check(State->bStarted && !ActiveAction(Self) && Waited >= 1.5 && Waited <= 5.0,
				FString::Printf(TEXT("the action started (%d) and ended %.1f s after the click (the wait for a question is 2 s)"), State->bStarted, Waited));
			Self.Check(State->Counter->Errors == 1 && State->Counter->Last.Contains(TEXT("the question '")) && State->Counter->Last.Contains(TEXT("did not show")),
				FString::Printf(TEXT("error lines of the mod: %d (want 1), the last: %s"), State->Counter->Errors, *State->Counter->Last));
			State->Counter.Reset();
			Self.Check(!TopWindow(Self), FString::Printf(TEXT("no window on screen (%s)"), *GetNameSafe(TopWindow(Self))));
			CheckStationsStillLoad(Self, *S);
			return EStep::Next;
		});
		AddStationPass(R, S, false);
	}

	// The game's popups of Player that wait behind the one on screen and have this text
	int32 QueuedPopups(APlayerController* Player, const FString& Body)
	{
		AFGHUDBase* Hud = Player ? Cast<AFGHUDBase>(Player->GetHUD()) : nullptr;
		UFGBaseUI* BaseUI = Hud ? Hud->GetBaseUI() : nullptr;
		const FArrayProperty* Queue = FindFProperty<FArrayProperty>(UFGBaseUI::StaticClass(), TEXT("mPopupDataQueue"));
		const FStructProperty* Entry = Queue ? CastField<FStructProperty>(Queue->Inner) : nullptr;
		if (!BaseUI || !Entry || Entry->Struct != FPopupData::StaticStruct())
		{
			return -1;
		}
		int32 Count = 0;
		FScriptArrayHelper Waiting(Queue, Queue->ContainerPtrToValuePtr<void>(BaseUI));
		for (int32 Index = 0; Index < Waiting.Num(); ++Index)
		{
			Count += reinterpret_cast<const FPopupData*>(Waiting.GetRawPtr(Index))->Body.ToString() == Body ? 1 : 0;
		}
		return Count;
	}

	// AA-104 (2): a popup of the game waits behind the mod's question; answering the question must not close it
	void AddChoiceBehindGamePopup(FRun& R)
	{
		static const TCHAR* const GameBody = TEXT("AATest: a popup of the game");
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, BuildLoadingStations);
		AddOpenAction(R, TEXT("SetStationLoadUnload"));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [](FRun& Self, UUserWidget* Window)
		{
			UFGBlueprintFunctionLibrary::AddPopupWithCloseDelegate(Self.GetPlayer(), FText::FromString(TEXT("AATest")), FText::FromString(GameBody), FPopupClosed(), PID_OK);
			Self.Step(TEXT("a popup of the game added while the question is on screen"));
		});
		R.Steps.Add(WaitFrames(10));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [](FRun& Self, UUserWidget* Window)
		{
			const int32 Queued = QueuedPopups(Self.GetPlayer(), GameBody);
			Self.Check(Queued == 1, FString::Printf(TEXT("the question is still on screen, the game's popup waits behind it: %d in the queue (want 1)"), Queued));
			Self.Check(PressButton(Window, TEXT("CancelButton")), TEXT("the question's Cancel pressed"));
		});
		R.Steps.Add([S, Since = MakeShared<double>(0.0)](FRun& Self)
		{
			*Since = *Since > 0.0 ? *Since : Self.Now();
			const UFGPopupWidget* Popup = ShownPopup(Self);
			const bool bShown = Popup && PopupBody(Popup) == GameBody;
			if ((ActiveAction(Self) || !bShown) && Self.Now() - *Since < 5.0)
			{
				return EStep::Wait;
			}
			const int32 Queued = QueuedPopups(Self.GetPlayer(), GameBody);
			Self.Check(!ActiveAction(Self), TEXT("the action ended with Cancel"));
			Self.Check(bShown || Queued == 1, FString::Printf(TEXT("the game's popup after the answer: on screen %d, in the queue %d (popup %s: '%s')"), bShown, Queued,
				*GetNameSafe(Popup), *PopupBody(Popup)));
			CheckStationsStillLoad(Self, *S);
			return EStep::Next;
		});
		AddOnWindow(R, TEXT("Widget_MessageOk"), [](FRun& Self, UUserWidget* Window)
		{
			Self.Check(PopupBody(Window) == GameBody && PressButton(Window, TEXT("OkButton")), TEXT("the game's popup closed with its own button"));
		});
		R.Steps.Add([](FRun& Self)
		{
			if (TopWindow(Self))
			{
				return EStep::Wait;
			}
			Self.Check(true, TEXT("no popup left"));
			return EStep::Next;
		});
	}

	// AA-104 (3): back to the menu with the question open, the save loaded again: no question, no error; then the game closes with a
	// question open (the run script reports whether it closed by itself)
	void AddChoiceOnQuit(FRun& R)
	{
		static const TCHAR* const SaveName = TEXT("AATest_ChoiceOnQuit");
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<TUniquePtr<FErrorCounter>> Counter = MakeShared<TUniquePtr<FErrorCounter>>();
		AddScene(R, S, 4000.0, BuildLoadingStations);
		R.Steps.Add([Counter](FRun& Self)
		{
			*Counter = MakeUnique<FErrorCounter>();
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("SetStationLoadUnload"));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [](FRun& Self, UUserWidget* Window)
		{
			Self.Check(true, TEXT("the question is on screen; saving and leaving for the menu"));
		});
		AddSaveAndLoad(R, SaveName);
		R.Steps.Add([](FRun& Self) { return GetCharacter(Self) ? EStep::Next : EStep::Wait; });
		R.Steps.Add(WaitSeconds(3.0));
		R.Steps.Add([Counter](FRun& Self)
		{
			int32 Shown = 0, Alive = 0;
			for (TObjectIterator<UAreaActionsChoiceContent> It; It; ++It)
			{
				Alive += It->IsTemplate() ? 0 : 1;
				Shown += !It->IsTemplate() && IsShown(*It) ? 1 : 0;
			}
			GLog->Flush();
			Self.Check(!ShownPopup(Self) && Shown == 0 && !ActiveAction(Self), FString::Printf(TEXT("loaded: popup %s, questions on screen %d (objects not collected yet %d), action %s"),
				*GetNameSafe(ShownPopup(Self)), Shown, Alive, *GetNameSafe(ActiveAction(Self))));
			Self.Check((*Counter)->Errors == 0, FString::Printf(TEXT("error lines of the mod over the way through the menu: %d (%s)"), (*Counter)->Errors, *(*Counter)->Last));
			return EStep::Next;
		});
		AddDeleteSave(R, SaveName);
		AddEquipTool(R);
		R.Steps.Add([S](FRun& Self)
		{
			Self.Check(SetToolArea(Self, *S), TEXT("tool area set again"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(10));
		AddOpenAction(R, TEXT("SetStationLoadUnload"));
		AddOnWindow(R, TEXT("Widget_MessageYesNo"), [Counter](FRun& Self, UUserWidget* Window)
		{
			GLog->Flush();
			Self.Check((*Counter)->Errors == 0, FString::Printf(TEXT("error lines of the mod: %d (%s)"), (*Counter)->Errors, *(*Counter)->Last));
			Counter->Reset();
			Self.Check(true, TEXT("the question is on screen again; the game closes with it open"));
		});
	}

	// AA-102 (1): W5 on a Fill of 5049 foundations paid from 50 containers around the player; the cost is right to the item
	void AddFillLargeCost(FRun& R)
	{
		static constexpr int32 Copies = 5049;
		static constexpr int32 BoxCount = 50;
		struct FState { TArray<TWeakObjectPtr<AFGBuildableStorage>> Boxes; AreaActionsBuildings::FItemCounts Before; double Pressed = 0.0, Seconds = 0.0; };
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		TSharedRef<FState> State = MakeShared<FState>();
		const auto InBoxes = [](const FState& Of, TSubclassOf<UFGItemDescriptor> ItemClass)
		{
			int32 Sum = 0;
			for (const TWeakObjectPtr<AFGBuildableStorage>& Box : Of.Boxes)
			{
				Sum += StorageCount(Box, ItemClass);
			}
			return Sum;
		};
		AddCopyScene(R, S, C, BuildSingle);
		R.Steps.Add([C, State, InBoxes](FRun& Self)
		{
			// Nothing of the cost in the inventory; the far container (600 m) and the depot hold some and must keep it. The container
			// 15 m behind the player is the first of the 50: 5 rows of 5, two high
			SetCostSources(Self, *C, CostNone, CostNone, [](int32 Cost) { return Cost * 10; }, [](int32) { return 100; });
			const APawn* Pawn = Self.GetPlayer()->GetPawn();
			const FVector Forward = Pawn->GetActorForwardVector().GetSafeNormal2D();
			const FVector Right(-Forward.Y, Forward.X, 0.0);
			const FVector First = C->NearBox.IsValid() ? C->NearBox->GetActorLocation() : FVector::ZeroVector;
			State->Boxes.Add(C->NearBox);
			double Farthest = 0.0;
			for (int32 Index = 1; Index < BoxCount; ++Index)
			{
				// Index 0 is the first container's own place: the middle of the front row, on the ground
				const int32 Row = Index % 5, Column = (Index / 5 + 2) % 5 - 2, Level = Index / 25;
				const FVector At = First - Forward * (Row * 600.0) + Right * (Column * 1100.0) + FVector(0, 0, Level * 450.0);
				State->Boxes.Add(SpawnStorage(Self, At, 0, 0));
				Farthest = FMath::Max(Farthest, FVector::Dist(At, Pawn->GetActorLocation()));
			}
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				const int32 All = Entry.Value * Copies + 7;
				for (int32 Index = 0; Index < State->Boxes.Num(); ++Index)
				{
					if (State->Boxes[Index].IsValid())
					{
						State->Boxes[Index]->GetStorageInventory()->AddStack(FInventoryStack(All / BoxCount + (Index == 0 ? All % BoxCount : 0), Entry.Key), true);
					}
				}
				State->Before.Add(Entry.Key, InBoxes(*State, Entry.Key));
				Self.Check(State->Before[Entry.Key] == All, FString::Printf(TEXT("%s in the 50 containers: %d (want %d: %d a copy, 7 more)"), *GetNameSafe(Entry.Key), State->Before[Entry.Key], All, Entry.Value));
			}
			Self.Check(State->Boxes.Num() == BoxCount && !State->Boxes.ContainsByPredicate([](const TWeakObjectPtr<AFGBuildableStorage>& Box) { return !Box.IsValid(); }),
				FString::Printf(TEXT("%d containers, the farthest %.0f cm from the player"), State->Boxes.Num(), Farthest));
			CountWorld(Self, *C);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add(WaitCalm(60));
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			Self.StepTimeoutSec = 600.0;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(101, 50, 1), FVector2D(0, 0), true);
		R.Steps.Add([State](FRun& Self)
		{
			State->Pressed = Self.Now();
			return EStep::Next;
		});
		AddResultWindow(R, S, [State](FRun& Self)
		{
			Self.bMeasureFrames = false;
			State->Seconds = Self.Now() - State->Pressed;
		});
		AddCheckMessage(R, S, TEXT("Filled with 5,049 buildings."));
		R.Steps.Add([C, State, InBoxes](FRun& Self)
		{
			Self.StepTimeoutSec = 30.0;
			Self.Step(FString::Printf(TEXT("job time: %.1f s from OK to the result for %d copies paid from %d containers"), State->Seconds, Copies, BoxCount));
			Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("longest frame of the mod's part during the job: %.1f ms (W5: 200); whole game frame %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			Self.Check(LightweightCount(Self.GetWorld()) == C->LightweightsBefore + Copies, FString::Printf(TEXT("lightweights %d (want %d)"), LightweightCount(Self.GetWorld()), C->LightweightsBefore + Copies));
			UFGInventoryComponent* Inventory = PlayerInventory(Self);
			for (const TPair<TSubclassOf<UFGItemDescriptor>, int32>& Entry : C->Cost)
			{
				const int32 Now = InBoxes(*State, Entry.Key), Want = State->Before.FindRef(Entry.Key) - Entry.Value * Copies;
				const int32 Own = Inventory ? Inventory->GetNumItems(Entry.Key) : -1, Far = StorageCount(C->FarBox, Entry.Key), Depot = DepotCount(Self.GetWorld(), Entry.Key);
				Self.Check(Now == Want && Own == C->Inventory.FindRef(Entry.Key) && Far == C->Far.FindRef(Entry.Key) && Depot == C->Depot.FindRef(Entry.Key),
					FString::Printf(TEXT("cost to the item: %s in the 50 containers %d (want %d), inventory %d (want %d), far container %d (want %d), depot %d (want %d)"), *GetNameSafe(Entry.Key),
						Now, Want, Own, C->Inventory.FindRef(Entry.Key), Far, C->Far.FindRef(Entry.Key), Depot, C->Depot.FindRef(Entry.Key)));
			}
			return EStep::Next;
		});
	}

	// A Copy over the HUB and the Space Elevator copies neither, and none of the HUB's own parts (its terminal, bench, storage and burners
	// are buildings of their own)
	void AddCopyHub(FRun& R)
	{
		struct FState { int32 Actors = 0, Lightweights = 0; };
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FState> State = MakeShared<FState>();
		AddScene(R, S, 6000.0, [](FRun& Self, FScene& Scene)
		{
			const FVector Base = Ground(Self, Scene.Center);
			if (AFGBuildable* Hub = SpawnGameBuildable(Self, TEXT("Build_TradingPost"), TEXT("Recipe_TradingPost"), Base + FVector(-3000, -3000, 0)))
			{
				Scene.Inside.Add(Hub);
			}
			if (AFGBuildable* Elevator = SpawnGameBuildable(Self, TEXT("Build_SpaceElevator"), TEXT("Recipe_SpaceElevator"), Base + FVector(1500, 1500, 0)))
			{
				Scene.Inside.Add(Elevator);
			}
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		});
		R.Steps.Add(WaitFrames(60));
		R.Steps.Add([S, State](FRun& Self)
		{
			int32 InArea = 0, Parts = 0;
			if (const AFGBuildableSubsystem* Buildables = AFGBuildableSubsystem::Get(Self.GetWorld()))
			{
				for (const AFGBuildable* Each : Buildables->GetAllBuildablesRef())
				{
					if (IsValid(Each) && S->Area.Contains(Each->GetActorLocation()))
					{
						++InArea;
						Parts += Each->GetParentBuildableActor() ? 1 : 0;
						Self.Step(FString::Printf(TEXT("in the area: %s, parent building %s"), *Each->GetClass()->GetName(), *GetNameSafe(Each->GetParentBuildableActor())));
					}
				}
			}
			State->Actors = ActorCount(Self.GetWorld());
			State->Lightweights = LightweightCount(Self.GetWorld());
			// AA-117: a client's game finds the host's HUB and Space Elevator, it does not build its own
			// The HUB and the Space Elevator with the HUB's parts; the game adds a calendar part in December (FICSMAS), so no fixed count
			Self.Check(S->Inside.Num() == 2 && Parts >= 3 && InArea == 2 + Parts, FString::Printf(TEXT("the HUB stands with its own parts: %d building actors in the area (want 2 + parts), %d of them parts of another (want 3 or more)"),
				InArea, Parts));
			// AA-113 (M3): the tool has a box for the HUB's terminal, its own clearance or its class's bounds
			for (TActorIterator<AFGBuildableTradingPost> It(Self.GetWorld()); It; ++It)
			{
				const AFGBuildable* Terminal = It->mHubTerminal.Get();
				if (!Terminal || !S->Area.Contains(It->GetActorLocation()))
				{
					continue;
				}
				FBox Box;
				const bool bBox = AAreaActionsEquipment::GetLocalBox(Terminal, Box);
				Self.Check(bBox, FString::Printf(TEXT("the HUB's terminal %s: box %s, own clearance box %s"), *Terminal->GetClass()->GetName(), bBox ? *Box.ToString() : TEXT("none"),
					Terminal->GetCombinedClearanceBox().IsValid ? TEXT("yes") : TEXT("no")));
			}
			// What this game's own collection makes of them (a client plans its preview from it): nothing to copy
			TArray<AreaActionsBuildings::FSnapshot> Found;
			AreaActionsBuildings::CollectAll(Self.GetWorld(), S->Area, Found);
			const int32 Copyable = Algo::CountIf(Found, [](const AreaActionsBuildings::FSnapshot& Each) { return !Each.bIgnored; });
			Self.Check(Found.Num() >= InArea && Copyable == 0, FString::Printf(TEXT("collected in this game: %d buildings in the area, %d of them to copy (want 0)"), Found.Num(), Copyable));
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Copy"));
		AddCopyWindow(R, FVector(150, 0, 0), 0.0, false);
		AddResultWindow(R, S);
		R.Steps.Add(WaitFrames(30));
		R.Steps.Add([S, State](FRun& Self)
		{
			Self.Check(S->Message.Contains(TEXT("No buildings in the area")), FString::Printf(TEXT("result '%s'"), *S->Message));
			Self.Check(ActorCount(Self.GetWorld()) == State->Actors && LightweightCount(Self.GetWorld()) == State->Lightweights, FString::Printf(
				TEXT("nothing built: actors %d (were %d), lightweights %d (were %d)"), ActorCount(Self.GetWorld()), State->Actors, LightweightCount(Self.GetWorld()), State->Lightweights));
			return EStep::Next;
		});
	}

	// AA-113 (M2): a Blueprint Designer makes its own storage; its copy gets that one only, not a second from the copied storage, also
	// after a save and a load
	void AddCopyBlueprintDesigner(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		// The designers and the storages of the designer's storage class around the scene and its copy 100 m along X, with their iron plates
		const auto Count = [S](FRun& Self, int32& Designers, int32& Storages, int32& Plates)
		{
			Designers = Storages = Plates = 0;
			const FBox Near(S->Center - FVector(5000.0, 5000.0, 5000.0), S->Center + FVector(15000.0, 5000.0, 5000.0));
			static const FObjectPropertyBase* Property = FindFProperty<FObjectPropertyBase>(AFGBuildableBlueprintDesigner::StaticClass(), TEXT("mStorage"));
			UClass* StorageClass = nullptr;
			for (TActorIterator<AFGBuildableBlueprintDesigner> It(Self.GetWorld()); It; ++It)
			{
				if (Near.IsInsideOrOn(It->GetActorLocation()))
				{
					++Designers;
					const UObject* Storage = Property ? Property->GetObjectPropertyValue_InContainer(*It) : nullptr;
					StorageClass = Storage ? Storage->GetClass() : StorageClass;
				}
			}
			for (TActorIterator<AFGBuildableStorage> It(Self.GetWorld()); StorageClass && It; ++It)
			{
				if (It->GetClass() == StorageClass && Near.IsInsideOrOn(It->GetActorLocation()) && !S->Controls.Contains(TWeakObjectPtr<AFGBuildable>(*It)))
				{
					++Storages;
					Plates += It->GetStorageInventory()->GetNumItems(Item(Asset::IronPlateItem));
				}
			}
		};
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			if (AFGBuildable* Designer = SpawnGameBuildable(Self, TEXT("Build_BlueprintDesigner"), TEXT("Recipe_BlueprintDesigner"), Ground(Self, Scene.Center)))
			{
				Scene.Inside.Add(Designer);
				// The game's hologram builds the storage with the designer; a spawned one gets it as the copy's does
				if (!Self.bClient)
				{
					const AFGBuildable* Storage = AreaActionsBuildings::MakeDesignerStorage(Cast<AFGBuildableBlueprintDesigner>(Designer), nullptr);
					Self.Check(Storage != nullptr, FString::Printf(TEXT("the designer's storage: %s"), *GetNameSafe(Storage)));
				}
			}
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		});
		R.Steps.Add(WaitFrames(60));
		AddHost(R, [S, Count](FRun& Self)
		{
			AFGBuildableBlueprintDesigner* Designer = S->Inside.IsEmpty() ? nullptr : Cast<AFGBuildableBlueprintDesigner>(S->Inside[0].Get());
			UFGInventoryComponent* Inventory = Designer ? Designer->GetStorageInventory() : nullptr;
			if (Inventory)
			{
				Inventory->AddStack(FInventoryStack(20, Item(Asset::IronPlateItem)), true);
			}
			int32 Designers = 0, Storages = 0, Plates = 0;
			Count(Self, Designers, Storages, Plates);
			Self.Check(Designers == 1 && Storages == 1 && Plates == 20, FString::Printf(TEXT("before: designers %d, their storages %d, iron plates in them %d (want 1, 1, 20)"), Designers, Storages, Plates));
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Copy"));
		AddCopyWindow(R, FVector(100, 0, 0), 0.0, false);
		AddResultWindow(R, S);
		R.Steps.Add(WaitFrames(60));
		const auto AddCheck = [&R, S, Count](const TCHAR* When)
		{
			AddHost(R, [S, Count, When](FRun& Self)
			{
				int32 Designers = 0, Storages = 0, Plates = 0;
				Count(Self, Designers, Storages, Plates);
				Self.Check(Designers == 2 && Storages == 2 && Plates == 20, FString::Printf(TEXT("%s: designers %d, their storages %d, iron plates in them %d (want 2, 2, 20; result '%s')"), When,
					Designers, Storages, Plates, *S->Message));
				return EStep::Next;
			});
		};
		AddCheck(TEXT("after the copy"));
		AddSaveAndLoad(R, TEXT("AATest_CopyDesigner"));
		AddCheck(TEXT("after a save and a load"));
		AddDeleteSave(R, TEXT("AATest_CopyDesigner"));
	}

	// A Fill preview over an area with nothing to copy (a Miner alone) plans nothing whatever the counts say: the game must not stall
	void AddFillOnlyIgnored(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		FCopyRef C = MakeShared<FCopyState>();
		AddCopyScene(R, S, C, [](FRun& Self, FScene& Scene, FCopyState& Copy)
		{
			Copy.Base = Ground(Self, Scene.Center);
			AddActor(Self, Scene, Copy, TEXT("Build_MinerMk1"), TEXT("Recipe_MinerMk1"), FTransform(Copy.Base));
			AddControlStorages(Self, Scene);
		});
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("Fill"));
		AddFillWindow(R, FVector(1, 1, 0), FIntVector(1000000, 1000000, 1000000), FVector2D(0, 0), false, TEXT("PreviewButton"));
		R.Steps.Add(WaitPreview());
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(Self.MaxFrameMs <= 200.0 && AAreaActionsPreview::LiveGhosts == 0, FString::Printf(TEXT("preview of 1,000,000 x 1,000,000 x 1,000,000 over nothing to copy: longest frame %.1f ms, ghosts %d"),
				Self.MaxFrameMs, AAreaActionsPreview::LiveGhosts));
			return EStep::Next;
		});
		AddPress(R, TEXT("Widget_Fill"), TEXT("OkButton"));
		AddResultWindow(R, S);
		AddCheckMessage(R, S, TEXT("No buildings in the area"));
		R.Steps.Add([C](FRun& Self)
		{
			CheckNothingBuilt(Self, *C, TEXT("nothing to copy"));
			return EStep::Next;
		});
	}

	// What the mod left behind once a world has closed: objects of its classes that belong to a world other than the menu's, its widgets,
	// the preview's ghosts
	int32 ModLeftovers(FRun& R, const UWorld* Menu)
	{
		TMap<const UClass*, bool> Ours;
		int32 Left = 0, Worlds = 0;
		for (TObjectIterator<UWorld> It; It; ++It)
		{
			++Worlds;
		}
		for (TObjectIterator<UObject> It; It; ++It)
		{
			const UClass* Class = It->GetClass();
			bool* bOurs = Ours.Find(Class);
			if (!bOurs)
			{
				const FString Package = Class->GetOutermost()->GetName();
				bOurs = &Ours.Add(Class, Package.StartsWith(TEXT("/AreaActionsReborn/")) || Package == TEXT("/Script/AreaActionsReborn"));
			}
			if (!*bOurs || !IsValid(*It) || It->IsTemplate())
			{
				continue;
			}
			const UWorld* World = It->GetWorld();
			if ((World && World != Menu) || It->IsA<UUserWidget>())
			{
				if (++Left <= 20)
				{
					R.Step(FString::Printf(TEXT("left over: %s (world %s)"), *It->GetFullName(), *GetNameSafe(World)));
				}
			}
		}
		R.Step(FString::Printf(TEXT("in the menu %s: mod objects left from the last world %d, preview ghosts %d, UWorld objects %d"), *GetNameSafe(Menu), Left, AAreaActionsPreview::LiveGhosts, Worlds));
		return Left + AAreaActionsPreview::LiveGhosts;
	}

	// AA-080 (6): a save loaded three times in one process with the menu in between; in every world the tool, an area and a Copy preview
	// opened and cancelled, then 15 s for the memory readings from outside (mem_watch.ps1). In the menu, after a garbage collection,
	// nothing of the mod is left from the world before. The fourth load ends the scenario.
	void AddThreeLoads(FRun& R)
	{
		struct FState { FString Save; uint64 GcFrame = 0; int32 Menus = 0; };
		TSharedRef<FState> State = MakeShared<FState>();
		R.AwaitTimeoutSec = 900.0;
		R.StepTimeoutSec = 120.0;
		R.OnMenu = [State](FRun& Self, UWorld* Menu)
		{
			// A full collection on the engine's own next tick, never from inside this one
			if (State->GcFrame == 0)
			{
				GEngine->ForceGarbageCollection(true);
				State->GcFrame = GFrameCounter;
			}
			if (GFrameCounter < State->GcFrame + 5)
			{
				return false;
			}
			State->GcFrame = 0;
			const int32 Left = ModLeftovers(Self, Menu);
			++State->Menus;
			Self.Check(Left == 0, FString::Printf(TEXT("back in the menu after world %d and a garbage collection: %d objects of the mod left (want 0)"), State->Menus, Left));
			return true;
		};
		R.Steps.Add([State](FRun& Self)
		{
			if (!FParse::Value(FCommandLine::Get(), TEXT("AATestSave="), State->Save))
			{
				State->Save = Self.GetWorld()->URL.GetOption(TEXT("loadgame="), TEXT(""));
			}
			Self.Check(!State->Save.IsEmpty(), FString::Printf(TEXT("the save to load again: '%s'"), *State->Save));
			return EStep::Next;
		});
		for (int32 Load = 1; Load <= 3; ++Load)
		{
			if (Load > 1)
			{
				AddPlace(R);
			}
			FSceneRef S = MakeShared<FScene>();
			FCopyRef C = MakeShared<FCopyState>();
			R.Steps.Add(WaitCalm(60));
			AddCopyScene(R, S, C, BuildBasic);
			AddOpenAction(R, TEXT("Copy"));
			AddCopyWindow(R, FVector(20, 0, 0), 0.0, false, TEXT("PreviewButton"));
			R.Steps.Add(WaitPreview());
			AddOnWindow(R, TEXT("Widget_Copy"), [Load](FRun& Self, UUserWidget* Window)
			{
				// The save's own buildings may stand in the area too: at least the pattern's 9 ghosts
				Self.Check(AAreaActionsPreview::LiveGhosts >= 9, FString::Printf(TEXT("world %d: preview ghosts %d (at least 9)"), Load, AAreaActionsPreview::LiveGhosts));
				Self.Check(CloseWithX(Self, Window), TEXT("Copy window closed with X"));
			});
			R.Steps.Add(WaitFrames(5));
			R.Steps.Add([Load](FRun& Self)
			{
				Self.Check(AAreaActionsPreview::LiveGhosts == 0 && PreviewHolograms(Self) == 0 && !ActiveAction(Self), FString::Printf(TEXT("world %d after Cancel: ghosts %d, holograms %d, action %s"),
					Load, AAreaActionsPreview::LiveGhosts, PreviewHolograms(Self), *GetNameSafe(ActiveAction(Self))));
				Self.Step(FString::Printf(TEXT("mem window %d begin, process RAM %.0f MB"), Load, FPlatformMemory::GetStats().UsedPhysical / 1048576.0));
				return EStep::Next;
			});
			R.Steps.Add(WaitSeconds(15.0));
			R.Steps.Add([State, Load](FRun& Self)
			{
				Self.Step(FString::Printf(TEXT("mem window %d end, process RAM %.0f MB"), Load, FPlatformMemory::GetStats().UsedPhysical / 1048576.0));
				Self.bAwaitWorld = true;
				Self.bLoadIssued = false;
				Self.LoadSave = State->Save;
				Self.AwaitStarted = Self.Now();
				Self.Step(FString::Printf(TEXT("to the main menu to load %s"), *State->Save));
				UFGBlueprintFunctionLibrary::TravelToMainMenu(Self.GetPlayer());
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(30));
		}
		R.Steps.Add([State](FRun& Self)
		{
			Self.Check(State->Menus == 3 && AAreaActionsPreview::LiveGhosts == 0, FString::Printf(TEXT("loaded a fourth time: menu checks made %d (want 3), ghosts %d"), State->Menus,
				AAreaActionsPreview::LiveGhosts));
			return EStep::Next;
		});
	}

	// The tool's area over every building of the save, and what the save holds
	void AddWholeMap(FRun& R, const FSceneRef& S)
	{
		R.StepTimeoutSec = 120.0;
		AddEquipTool(R);
		R.Steps.Add(WaitCalm(60));
		R.Steps.Add([S](FRun& Self)
		{
			const double Z = Self.GetPlayer()->GetPawn()->GetActorLocation().Z;
			S->Corners = { FVector(-400000, -400000, Z), FVector(500000, -400000, Z), FVector(500000, 400000, Z), FVector(-400000, 400000, Z) };
			S->Area.Polygon.Reset();
			for (const FVector& Corner : S->Corners)
			{
				S->Area.Polygon.Add(FVector2D(Corner));
			}
			S->Area.MinZ = -350000.0;
			S->Area.MaxZ = 450000.0;
			SnapshotCrates(Self, *S);
			Self.Step(FString::Printf(TEXT("the save: %d building actors, %d lightweight buildings, %d crates"), ActorCount(Self.GetWorld()), LightweightCount(Self.GetWorld()), S->CratesBefore.Num()));
			Self.Check(SetToolArea(Self, *S), TEXT("tool area set: the whole map"));
			ListenResults(Self, S);
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		// A HUB of a real save (built with the Build Gun, with its upgrades): Copy and Fill leave every part of it alone
		R.Steps.Add([](FRun& Self)
		{
			for (TActorIterator<AFGBuildableTradingPost> It(Self.GetWorld()); It; ++It)
			{
				TArray<const AFGBuildable*> Parts = { It->mStorage.Get(), It->mHubTerminal.Get(), It->mWorkBench.Get(), It->mLocker.Get(), It->mPioneerPotty.Get(), It->mCalendar.Get(),
					It->mMiniGame.Get() };
				for (const AFGBuildableGenerator* Each : It->mGenerators)
				{
					Parts.Add(Each);
				}
				const FVector At = It->GetActorLocation();
				FAreaActionsArea Around;
				Around.Polygon = { FVector2D(At.X - 5000, At.Y - 5000), FVector2D(At.X + 5000, At.Y - 5000), FVector2D(At.X + 5000, At.Y + 5000), FVector2D(At.X - 5000, At.Y + 5000) };
				Around.MinZ = At.Z - 5000.0;
				Around.MaxZ = At.Z + 5000.0;
				TArray<AreaActionsBuildings::FSnapshot> Found;
				AreaActionsBuildings::CollectAll(Self.GetWorld(), Around, Found);
				int32 Present = 0, Parented = 0, Copyable = 0;
				for (const AFGBuildable* Part : Parts)
				{
					if (!IsValid(Part))
					{
						continue;
					}
					const AreaActionsBuildings::FSnapshot* Snapshot = Found.FindByPredicate([Part](const AreaActionsBuildings::FSnapshot& Each) { return Each.Actor.Get() == Part; });
					++Present;
					Parented += Part->GetParentBuildableActor() ? 1 : 0;
					Copyable += !Snapshot || !Snapshot->bIgnored ? 1 : 0;
					Self.Step(FString::Printf(TEXT("HUB part %s: parent building %s, %s"), *Part->GetClass()->GetName(), *GetNameSafe(Part->GetParentBuildableActor()),
						!Snapshot ? TEXT("not collected") : Snapshot->bIgnored ? TEXT("ignored") : TEXT("to copy")));
				}
				Self.Check(Present > 0 && Copyable == 0, FString::Printf(TEXT("the HUB at %s: %d parts, %d with a parent building, %d not ignored by Copy and Fill (want 0); %d buildings within 50 m"),
					*At.ToCompactString(), Present, Parented, Copyable, Found.Num()));
				// AA-113 (M3): the tool has a box for the terminal of a HUB the game built (a spawned HUB has none, see CopyHub)
				const AFGBuildable* Terminal = It->mHubTerminal.Get();
				FBox Box;
				const bool bBox = Terminal && AAreaActionsEquipment::GetLocalBox(Terminal, Box);
				TInlineComponentArray<UPrimitiveComponent*> Primitives(Terminal);
				Self.Check(bBox, FString::Printf(TEXT("the HUB's terminal %s: box %s, own clearance box %s, primitive components %d, instance handles %d"), *GetNameSafe(Terminal),
					bBox ? *Box.ToString() : TEXT("none"), Terminal && Terminal->GetCombinedClearanceBox().IsValid ? TEXT("yes") : TEXT("no"), Primitives.Num(),
					Terminal ? Terminal->GetLightweightInstanceHandles().HandleArray.Num() : -1));
			}
			return EStep::Next;
		});
		// What the save's own frames are like, before any action
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(10.0));
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([](FRun& Self)
		{
			Self.Step(FString::Printf(TEXT("longest frame in 10 s before any action: %.1f ms"), Self.MaxFrameMs));
			return EStep::Next;
		});
	}

	// AA-080 (7): ClearInventories into crates, then MassDismantle with the refund in crates, over every building of a big save: each
	// ends with its result and keeps W5
	// The wires of a real save's machines around its HUB before a MassDismantle and after its undo (AA_Manual_BigSave_520140): plug by plug
	// the same count, and the same number of wires a plug may take
	void AddUndoWiresOfSave(FRun& R)
	{
		struct FPlugs
		{
			TMap<FString, FIntPoint> At;
			int32 Wires = 0;
			// With both ends at buildings in the area: a copy has these
			int32 Inner = 0;
		};
		const FVector Up(0, 0, 20000);
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FPlugs> Before = MakeShared<FPlugs>();
		const auto Read = [S](FRun& Self, FPlugs& Out, const TCHAR* When, const FVector& Offset)
		{
			TMap<FString, int32> Kinds;
			int32 Over = 0;
			for (TActorIterator<AFGBuildable> It(Self.GetWorld()); It; ++It)
			{
				if (It->GetIsDismantled() || !S->Area.Contains(It->GetActorLocation() - Offset))
				{
					continue;
				}
				if (const AFGBuildableWire* Wire = Cast<AFGBuildableWire>(*It))
				{
					++Out.Wires;
					const auto IsIn = [S, Wire, &Offset](int32 End)
					{
						const UFGCircuitConnectionComponent* Plug = Wire->GetConnection(End);
						return Plug && Plug->GetOwner() && !Plug->GetOwner()->IsA<AFGBuildableResourceExtractorBase>() && S->Area.Contains(Plug->GetOwner()->GetActorLocation() - Offset);
					};
					Out.Inner += IsIn(0) && IsIn(1) ? 1 : 0;
				}
				TInlineComponentArray<UFGCircuitConnectionComponent*> Plugs(*It);
				for (const UFGCircuitConnectionComponent* Plug : Plugs)
				{
					const FIntPoint Now(Plug->GetNumConnections(), Plug->GetMaxNumConnections());
					Out.At.Add(FString::Printf(TEXT("%s %s %s"), *It->GetClass()->GetName(), *(It->GetActorLocation() - Offset).ToCompactString(), *Plug->GetName()), Now);
					Over += Now.X > Now.Y ? 1 : 0;
					if (It->IsA<AFGBuildableFactory>())
					{
						++Kinds.FindOrAdd(FString::Printf(TEXT("%s: %d wires of %d"), *It->GetClass()->GetName(), Now.X, Now.Y));
					}
				}
			}
			const AFGUnlockSubsystem* Unlocks = AFGUnlockSubsystem::Get(Self.GetWorld());
			Self.Step(FString::Printf(TEXT("%s: %d wires, %d plugs, %d with more wires than they may take, daisy chains unlocked %d"), When, Out.Wires, Out.At.Num(), Over,
				Unlocks && Unlocks->IsCircuitDaisyChainingUnlocked()));
			for (const TPair<FString, int32>& Entry : Kinds)
			{
				Self.Step(FString::Printf(TEXT("%s: %d x %s"), When, Entry.Value, *Entry.Key));
			}
		};
		R.StepTimeoutSec = 120.0;
		AddEquipTool(R);
		R.Steps.Add(WaitCalm(60));
		R.Steps.Add([S, Before, Read](FRun& Self)
		{
			for (TActorIterator<AFGBuildableTradingPost> It(Self.GetWorld()); It; ++It)
			{
				const FVector At = It->GetActorLocation();
				S->Corners = { At + FVector(-6000, -9000, 0), At + FVector(9000, -9000, 0), At + FVector(9000, 6000, 0), At + FVector(-6000, 6000, 0) };
				S->Area.MinZ = At.Z - 5000.0;
				S->Area.MaxZ = At.Z + 10000.0;
			}
			for (const FVector& Corner : S->Corners)
			{
				S->Area.Polygon.Add(FVector2D(Corner));
			}
			SnapshotCrates(Self, *S);
			Self.Check(S->Corners.Num() == 4 && SetToolArea(Self, *S), TEXT("tool area set: around the HUB"));
			ListenResults(Self, S);
			Read(Self, *Before, TEXT("before"), FVector(0, 0, 0));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		AddOpenAction(R, TEXT("Copy"));
		AddCopyWindow(R, Up / 100.0, 0.0, false);
		AddResultWindow(R, S);
		R.Steps.Add(WaitSeconds(4.0));
		R.Steps.Add([S, Before, Read, Up](FRun& Self)
		{
			FPlugs Copied;
			Read(Self, Copied, TEXT("copied"), Up);
			int32 Different = 0;
			for (const TPair<FString, FIntPoint>& Entry : Copied.At)
			{
				const FIntPoint* Own = Before->At.Find(Entry.Key);
				Different += Own && Own->Y == Entry.Value.Y ? 0 : 1;
			}
			Self.Check(Before->Inner > 0 && Copied.Wires == Before->Inner && Different == 0, FString::Printf(TEXT("wires between the copies %d (want %d); %d of %d plugs take another number of wires; '%s'"),
				Copied.Wires, Before->Inner, Different, Copied.At.Num(), *S->Message));
			return EStep::Next;
		});
		AddDismantle(R, S, TEXT("YesButton"), TEXT("Refund to crate"));
		R.Steps.Add(WaitSeconds(4.0));
		AddUndo(R, S);
		R.Steps.Add(WaitSeconds(4.0));
		R.Steps.Add([S, Before, Read](FRun& Self)
		{
			FPlugs After;
			Read(Self, After, TEXT("after"), FVector(0, 0, 0));
			int32 Different = 0;
			for (const TPair<FString, FIntPoint>& Entry : Before->At)
			{
				const FIntPoint* Now = After.At.Find(Entry.Key);
				if (!Now || *Now != Entry.Value)
				{
					if (++Different <= 40)
					{
						Self.Step(FString::Printf(TEXT("plug %s: %d wires of %d before, %s after"), *Entry.Key, Entry.Value.X, Entry.Value.Y,
							Now ? *FString::Printf(TEXT("%d of %d"), Now->X, Now->Y) : TEXT("none")));
					}
				}
			}
			Self.Check(Before->Wires > 0 && After.Wires == Before->Wires && Different == 0, FString::Printf(TEXT("wires %d before, %d after the undo; %d of %d plugs differ; '%s'"), Before->Wires,
				After.Wires, Different, Before->At.Num(), *S->Message));
			return EStep::Next;
		});
	}

	void AddBigSave(FRun& R)
	{
		struct FState { double Pressed = 0.0, Seconds = 0.0; };
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<FState> State = MakeShared<FState>();
		AddWholeMap(R, S);
		const auto AddAction = [&R, S, State](const TCHAR* Action, const TCHAR* Button, const TCHAR* Want)
		{
			AddOpenAction(R, Action);
			AddOnWindow(R, TEXT("Widget_MessageYesNo"), [State, Action, Button](FRun& Self, UUserWidget* Window)
			{
				const UWidget* Found = Window->GetWidgetFromName(Button);
				const FTextProperty* Text = Found ? FindFProperty<FTextProperty>(Found->GetClass(), TEXT("mText")) : nullptr;
				const FString Label = Text ? Text->GetPropertyValue_InContainer(Found).ToString() : FString(Button);
				Self.MaxFrameMs = 0.0;
				Self.MaxModMs = 0.0;
				Self.bMeasureFrames = true;
				Self.StepTimeoutSec = 3600.0;
				State->Pressed = Self.Now();
				Self.Check(PressButton(Window, Button), FString::Printf(TEXT("%s: '%s' pressed"), Action, *Label));
			});
			AddResultWindow(R, S, [State](FRun& Self)
			{
				Self.bMeasureFrames = false;
				State->Seconds = Self.Now() - State->Pressed;
			});
			R.Steps.Add([S, State, Action, Want](FRun& Self)
			{
				Self.StepTimeoutSec = 120.0;
				Self.Step(FString::Printf(TEXT("%s over the whole save: job time %.1f s from the answer to the result, now %d building actors, %d lightweight buildings, %d new crates"), Action,
					State->Seconds, ActorCount(Self.GetWorld()), LightweightCount(Self.GetWorld()), NewCrates(Self, *S).Num()));
				Self.Check(S->Message.Contains(Want), FString::Printf(TEXT("%s result '%s' has '%s'"), Action, *S->Message, Want));
				Self.Check(Self.MaxModMs <= 200.0, FString::Printf(TEXT("%s: longest frame of the mod's part during the job %.1f ms (W5: 200); whole game frame %.1f ms (information)"), Action, Self.MaxModMs, Self.MaxFrameMs));
				// AA-115: the crates hold what the result says went into them, item for item (MassDismantle takes ClearInventories' crates in
				// too, their contents come back in its own)
				int64 InCrates = 0;
				for (AFGCrate* Crate : NewCrates(Self, *S))
				{
					TArray<FInventoryStack> Stacks;
					Crate->GetInventory()->GetInventoryStacks(Stacks);
					for (const FInventoryStack& Stack : Stacks)
					{
						InCrates += Stack.NumItems;
					}
				}
				int32 Last = INDEX_NONE;
				for (const TPair<int32, FAreaActionsResult>& Entry : S->Results)
				{
					Last = FMath::Max(Last, Entry.Key);
				}
				const FAreaActionsResult* Result = S->Results.Find(Last);
				Self.Check(Result && InCrates == Result->Items && Result->Lost == 0, FString::Printf(TEXT("%s: items in the new crates %lld, the result's %d, lost %d"), Action, InCrates,
					Result ? Result->Items : -1, Result ? Result->Lost : -1));
				return EStep::Next;
			});
		};
		// The second answer: the items go to crates
		AddAction(TEXT("ClearInventories"), TEXT("NoButton"), TEXT("Cleared"));
		R.Steps.Add(WaitSeconds(10.0));
		// The first answer: "Refund to crate", or OK when the save has No Build Cost (the contents still go to crates)
		AddAction(TEXT("MassDismantle"), TEXT("YesButton"), TEXT("Dismantled"));
	}

	// AA-070: "Select for Dismantle" on some 2,000 buildings around a real save's HUB, then the game's dismantling of them: no frame of either
	// holds the game up
	void AddBigSaveSelect(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		struct FState { double Since = 0.0, Changed = 0.0; int32 Last = -1, Found = 0; };
		TSharedRef<FState> State = MakeShared<FState>();
		const auto Around = [S](FRun& Self)
		{
			TArray<AreaActionsBuildings::FSnapshot> Found;
			AreaActionsBuildings::CollectAll(Self.GetWorld(), S->Area, Found);
			return Found.Num();
		};
		// Next once Value stays the same for 3 s
		const auto WaitStill = [State](TFunction<int32(FRun&)> Value, const TCHAR* What)
		{
			return [State, Value, What](FRun& Self)
			{
				State->Since = State->Since > 0.0 ? State->Since : Self.Now();
				if (const int32 Now = Value(Self); Now != State->Last)
				{
					State->Last = Now;
					State->Changed = Self.Now();
				}
				if (Self.Now() - State->Changed < 3.0 && Self.Now() - State->Since < 200.0)
				{
					return EStep::Wait;
				}
				Self.bMeasureFrames = false;
				Self.Step(FString::Printf(TEXT("%s: %d after %.1f s"), What, State->Last, State->Changed - State->Since));
				State->Since = 0.0;
				return EStep::Next;
			};
		};
		R.StepTimeoutSec = 240.0;
		AddEquipTool(R);
		R.Steps.Add(WaitCalm(60));
		R.Steps.Add([S, State, Around](FRun& Self)
		{
			TActorIterator<AFGBuildableTradingPost> Hub(Self.GetWorld());
			if (!Hub)
			{
				Self.Check(false, TEXT("no HUB in the save"));
				return EStep::Next;
			}
			const FVector At = Hub->GetActorLocation();
			S->Area.MinZ = At.Z - 5000.0;
			S->Area.MaxZ = At.Z + 10000.0;
			for (double Half = 2000.0; State->Found < 2000 && Half < 40000.0; Half += 500.0)
			{
				S->Corners = { At + FVector(-Half, -Half, 0), At + FVector(Half, -Half, 0), At + FVector(Half, Half, 0), At + FVector(-Half, Half, 0) };
				S->Area.Polygon.Reset();
				for (const FVector& Corner : S->Corners)
				{
					S->Area.Polygon.Add(FVector2D(Corner));
				}
				State->Found = Around(Self);
			}
			Self.Check(State->Found >= 2000 && SetToolArea(Self, *S), FString::Printf(TEXT("tool area set: %d buildings around the HUB, %.0f m wide"), State->Found, (S->Corners[1] - S->Corners[0]).Size() / 100.0));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(30));
		AddOpenAction(R, TEXT("SelectDismantle"));
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		const auto Selected = [](FRun& Self) { return UAreaActionSelectDismantle::GetSelected(UAreaActionSelectDismantle::GetState(GetCharacter(Self))); };
		R.Steps.Add(WaitStill(Selected, TEXT("selected")));
		R.Steps.Add([State, Selected](FRun& Self)
		{
			const int32 Now = Selected(Self);
			Self.Check(Now >= State->Found * 9 / 10, FString::Printf(TEXT("selected %d of %d"), Now, State->Found));
			Self.Check(Self.MaxModMs <= 50.0, FString::Printf(TEXT("longest frame while marking: the mod's part %.1f ms (at most 50); whole %.1f ms (information)"), Self.MaxModMs, Self.MaxFrameMs));
			Self.MaxFrameMs = Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			State->Found = Now;
			MouseButton(Self, IE_Pressed);
			return EStep::Next;
		});
		// While they go, the player selects another building: it stays selected
		TSharedRef<TWeakObjectPtr<AFGBuildable>> Other = MakeShared<TWeakObjectPtr<AFGBuildable>>();
		R.Steps.Add([S, State, Around, Other](FRun& Self)
		{
			const int32 Left = Around(Self);
			if (Left > State->Found * 9 / 10)
			{
				return EStep::Wait;
			}
			MouseButton(Self, IE_Released);
			UFGBuildGunStateDismantle* Mode = UAreaActionSelectDismantle::GetState(GetCharacter(Self));
			for (TActorIterator<AFGBuildableStorage> It(Self.GetWorld()); It && !Other->IsValid(); ++It)
			{
				if (!S->Area.Contains(It->GetActorLocation()) && IFGDismantleInterface::Execute_CanDismantle(*It))
				{
					*Other = *It;
				}
			}
			if (Mode && Other->IsValid())
			{
				UAreaActionSelectDismantle::SelectForTest(Mode, Other->Get());
			}
			Self.Check(Left > 0 && UAreaActionSelectDismantle::GetSelected(Mode) == 1, FString::Printf(TEXT("%s selected with %d buildings left to go"), *GetNameSafe(Other->Get()), Left));
			return EStep::Next;
		});
		R.Steps.Add(WaitStill(Around, TEXT("buildings left")));
		R.Steps.Add([S, State, Other](FRun& Self)
		{
			Self.Check(Other->IsValid() && !(*Other)->GetIsDismantled() && UAreaActionSelectDismantle::GetSelected(UAreaActionSelectDismantle::GetState(GetCharacter(Self))) == 1,
				TEXT("the building selected meanwhile stands and is still selected"));
			TArray<AreaActionsBuildings::FSnapshot> Left;
			AreaActionsBuildings::CollectAll(Self.GetWorld(), S->Area, Left);
			for (const AreaActionsBuildings::FSnapshot& Building : Left)
			{
				AFGBuildable* Actor = Building.Actor.Get();
				Self.Step(FString::Printf(TEXT("left: %s, the game lets it go %d"), Actor ? *Actor->GetName() : *GetNameSafe(Building.Class), Actor && IFGDismantleInterface::Execute_CanDismantle(Actor)));
			}
			// The HUB's parts, which the game refuses one by one, went with the HUB
			Self.Check(State->Last == 0, FString::Printf(TEXT("%d of the area's buildings left, %d were selected"), State->Last, State->Found));
			Self.Check(Self.MaxModMs <= 50.0 && Self.MaxFrameMs <= 500.0, FString::Printf(TEXT("longest frame while the selection was dismantled: %.1f ms (at most 500), the mod's part %.1f ms (at most 50)"),
				Self.MaxFrameMs, Self.MaxModMs));
			return EStep::Next;
		});
	}

	// AA-105: Copy and Fill opened over a whole big save gather its buildings over many frames, each slice of the mod's within 50 ms, and
	// open their window within 10 s; a preview of more copies than one request may build says so without reading the save's buildings
	void AddBigSaveCopyOpen(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		TSharedRef<double> Clicked = MakeShared<double>(0.0);
		AddWholeMap(R, S);
		const auto AddOpen = [&R, Clicked](const TCHAR* Action)
		{
			R.Steps.Add([Clicked](FRun& Self)
			{
				*Clicked = 0.0;
				Self.MaxFrameMs = 0.0;
				Self.MaxModMs = 0.0;
				Self.bMeasureFrames = true;
				return EStep::Next;
			});
			AddOpenAction(R, Action);
			R.Steps.Add([Clicked, Action](FRun& Self)
			{
				*Clicked = *Clicked > 0.0 ? *Clicked : Self.Now();
				UUserWidget* Window = TopWindow(Self);
				if (!IsWindow(Window, FString::Printf(TEXT("Widget_%s"), Action).GetCharArray().GetData()) || !IsShown(Window))
				{
					return EStep::Wait;
				}
				Self.bMeasureFrames = false;
				const AAreaActionBase* Shell = Cast<AAreaActionBase>(ActiveAction(Self));
				const UAreaActionPlaceCopies* Place = Shell ? Cast<UAreaActionPlaceCopies>(Shell->GetAction()) : nullptr;
				const double Seconds = Self.Now() - *Clicked;
				Self.Check(Place && Place->GetGatherMaxMs() <= 50.0 && Place->GetOpenMs() <= 50.0 && Seconds <= 10.0, FString::Printf(
					TEXT("%s over the whole save: window after %.1f s (10), the mod's longest slice gathering %.2f ms, opening the window %.2f ms (50); longest frame %.1f ms"), Action,
					Seconds, Place ? Place->GetGatherMaxMs() : -1.0, Place ? Place->GetOpenMs() : -1.0, Self.MaxFrameMs));
				return EStep::Next;
			});
		};
		AddOpen(TEXT("Copy"));
		R.Steps.Add([](FRun& Self)
		{
			const AAreaActionBase* Shell = Cast<AAreaActionBase>(ActiveAction(Self));
			UAreaActionCopy* Copy = Shell ? Cast<UAreaActionCopy>(Shell->GetAction()) : nullptr;
			if (!Copy)
			{
				Self.Check(false, TEXT("no Copy action for the preview"));
				return EStep::Next;
			}
			const double Start = FPlatformTime::Seconds();
			Copy->PreviewClicked(FVector(0.0, 0.0, 100000.0), FRotator::ZeroRotator);
			const double Ms = (FPlatformTime::Seconds() - Start) * 1000.0;
			Self.Check(Ms <= 50.0 && AAreaActionsPreview::LiveGhosts == 0, FString::Printf(TEXT("Preview of Copy over the whole save: %.2f ms (50), ghosts %d"), Ms, AAreaActionsPreview::LiveGhosts));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			UFGPopupWidget* Popup = ShownPopup(Self);
			const FString Body = PopupBody(Popup);
			Self.Check(Body.Contains(TEXT("at most")), FString::Printf(TEXT("preview message '%s'"), *Body));
			Self.Check(Popup && PressButton(Popup, TEXT("OkButton")), TEXT("preview message closed"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(5));
		AddOnWindow(R, TEXT("Widget_Copy"), [](FRun& Self, UUserWidget* Window)
		{
			Self.Check(CloseWithX(Self, Window), TEXT("Copy window closed with X"));
		});
		AddOpen(TEXT("Fill"));
		AddOnWindow(R, TEXT("Widget_Fill"), [](FRun& Self, UUserWidget* Window)
		{
			Self.Check(CloseWithX(Self, Window), TEXT("Fill window closed with X"));
		});
		R.Steps.Add(WaitFrames(5));
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(!ActiveAction(Self) && AAreaActionsPreview::LiveGhosts == 0, FString::Printf(TEXT("after the windows: action %s, ghosts %d"), *GetNameSafe(ActiveAction(Self)),
				AAreaActionsPreview::LiveGhosts));
			return EStep::Next;
		});
	}

	// AA-123: the notice of newer versions of the author's mods, with pretended answers and a pretended second mod (RailDispatch 1.6.0):
	// one question with aliases for the loaded mods only, one window for all, OK remembers the versions in the shared file, the marker
	// keeps a second mod of the protocol quiet, a failed question shows nothing and logs no Error, the setting switches it off
	void AddUpdateNoticeGroup(FRun& R)
	{
		namespace Upd = AreaActionsUpdateCheck;
		struct FState
		{
			int32 Notices = 0;
			TSharedPtr<FErrorCounter> Errors;
		};
		TSharedRef<FState> State = MakeShared<FState>();
		const auto Answer = [](const FString& First, const FString& Second)
		{
			return FString::Printf(TEXT("{\"data\":{\"m0\":{\"latestVersions\":{\"release\":{\"version\":\"%s\"}}},\"m1\":{\"latestVersions\":{\"release\":{\"version\":\"%s\"}}}}}"), *First, *Second);
		};
		const auto Mods = []()
		{
			FVersion Rd;
			FString Why;
			Rd.ParseVersion(TEXT("1.6.0"), Why);
			TArray<Upd::FMod> Both = { { TEXT("AreaActionsReborn"), TEXT("Area Actions Reborn"), FVersion(2, 0, 2) }, { TEXT("RailDispatch"), TEXT("RailDispatch"), Rd } };
			return Both;
		};
		const auto Bytes = [](const FString& Text)
		{
			FTCHARToUTF8 Utf8(*Text);
			return TArray<uint8>(reinterpret_cast<const uint8*>(Utf8.Get()), Utf8.Length());
		};
		// What the module and the answer reader do, without the network
		R.Steps.Add([Answer, Mods, Bytes](FRun& Self)
		{
			// The test runs load SML and this mod only (run_scenario.ps1); a game with RailDispatch loaded asks about both
			const TArray<Upd::FMod> Loaded = Upd::Installed(Self.GetWorld());
			Self.Check(Loaded.Num() == 1 && Loaded[0].Reference == TEXT("AreaActionsReborn"), FString::Printf(TEXT("loaded mods of the author: %d, first %s (want 1, AreaActionsReborn)"),
				Loaded.Num(), Loaded.IsEmpty() ? TEXT("none") : *Loaded[0].Reference));
			const FString One = Upd::BuildQuery(Loaded);
			Self.Check(One == TEXT("{\"query\":\"{m0:getModByReference(modReference:\\\"AreaActionsReborn\\\"){latestVersions{release{version}}}}\"}"),
				FString::Printf(TEXT("question for the loaded mod only, references only: %s"), *One));
			const FString Two = Upd::BuildQuery(Mods());
			Self.Check(Two.Contains(TEXT("m0:getModByReference(modReference:\\\"AreaActionsReborn\\\")")) && Two.Contains(TEXT("m1:getModByReference(modReference:\\\"RailDispatch\\\")")),
				FString::Printf(TEXT("one question with an alias per mod: %s"), *Two));
			TMap<FString, FString> Latest;
			FString Why;
			bool bRead = Upd::ReadLatest(200, Bytes(Answer(TEXT("9.0.0"), TEXT("9.1.0"))), Mods(), Latest, Why);
			Self.Check(bRead && Latest.FindRef(TEXT("AreaActionsReborn")) == TEXT("9.0.0") && Latest.FindRef(TEXT("RailDispatch")) == TEXT("9.1.0"),
				FString::Printf(TEXT("answer read: %d mods"), Latest.Num()));
			bRead = Upd::ReadLatest(200, Bytes(Answer(TEXT("9.0.0-beta"), TEXT("\xFF11.0.0"))), Mods(), Latest, Why);
			Self.Check(bRead && Latest.IsEmpty(), FString::Printf(TEXT("versions not x.y.z left out: %d"), Latest.Num()));
			bRead = Upd::ReadLatest(200, Bytes(TEXT("{\"data\":{\"m0\":null,\"m1\":{\"latestVersions\":{\"release\":{\"version\":\"9.1.0\"}}}}}")), Mods(), Latest, Why);
			Self.Check(bRead && Latest.Num() == 1 && Latest.Contains(TEXT("RailDispatch")), FString::Printf(TEXT("a mod missing on the site left out: %d"), Latest.Num()));
			// The reason is read after the call: the message's arguments may be evaluated before the condition's
			bRead = Upd::ReadLatest(200, Bytes(FString::ChrN(5000, TEXT(' ')) + TEXT("{}")), Mods(), Latest, Why);
			Self.Check(!bRead && Why.Contains(TEXT("bytes")), FString::Printf(TEXT("too big: %s"), *Why));
			bRead = Upd::ReadLatest(200, Bytes(TEXT("<html>")), Mods(), Latest, Why);
			Self.Check(!bRead && Why.Contains(TEXT("JSON")), FString::Printf(TEXT("not JSON: %s"), *Why));
			bRead = Upd::ReadLatest(500, Bytes(Answer(TEXT("9.0.0"), TEXT("9.1.0"))), Mods(), Latest, Why);
			Self.Check(!bRead && Why.Contains(TEXT("500")), FString::Printf(TEXT("HTTP 500: %s"), *Why));
			const TMap<FString, FString> Newer = { { TEXT("AreaActionsReborn"), TEXT("9.0.0") }, { TEXT("RailDispatch"), TEXT("9.1.0") } };
			const TMap<FString, FString> SameAsOwn = { { TEXT("AreaActionsReborn"), TEXT("2.0.2") }, { TEXT("RailDispatch"), TEXT("1.6.0") } };
			const TMap<FString, FString> OneNewer = { { TEXT("AreaActionsReborn"), TEXT("2.0.2") }, { TEXT("RailDispatch"), TEXT("1.6.1") } };
			Self.Check(Upd::ToShow(Mods(), Newer, {}).Num() == 2 && Upd::ToShow(Mods(), OneNewer, {}).Num() == 1 && Upd::ToShow(Mods(), SameAsOwn, {}).IsEmpty()
				&& Upd::ToShow(Mods(), Newer, Newer).IsEmpty() && Upd::ToShow(Mods(), Newer, { { TEXT("RailDispatch"), TEXT("not a version") } }).Num() == 2,
				TEXT("mods to show: 2 newer, 1 newer, none newer, all closed, a bad closed version"));
			// AA-128 (1): the mod's start wrote its setting to the shared file (a test run: its own file), nothing else did since
			FConfigFile Shared;
			Shared.Read(Upd::DismissedPath());
			FString Off;
			const bool bOn = UAreaActionsConfig::CheckForUpdates(Self.GetWorld());
			Self.Check(Upd::SettingWrites == 1 && Upd::LastSettingWhy == TEXT("at the start") && Shared.GetString(TEXT("Off"), TEXT("AreaActionsReborn"), Off)
				&& Off == (bOn ? TEXT("False") : TEXT("True")), FString::Printf(TEXT("setting written at the mod's start: %d times, last '%s', [Off] AreaActionsReborn=%s in %s (setting %s)"),
				Upd::SettingWrites, *Upd::LastSettingWhy, *Off, *FPaths::GetCleanFilename(Upd::DismissedPath()), bOn ? TEXT("on") : TEXT("off")));
			// The real start after this test's load was skipped (a test run without -AATestUpdateCheck): the marker is still free
			Self.Check(Upd::ClaimMarker(TEXT("AreaActionsReborn")) && Upd::ClaimMarker(TEXT("AreaActionsReborn")) && !Upd::ClaimMarker(TEXT("RailDispatch")),
				TEXT("marker: taken by Area Actions Reborn, a second mod of the protocol (pretended RailDispatch) stays quiet"));
			return EStep::Next;
		});
		// Both mods newer: one question, one window with both
		R.Steps.Add([State, Answer, Mods](FRun& Self)
		{
			Upd::bTestFile = true;
			IFileManager::Get().Delete(*Upd::DismissedPath(), false, true, true);
			Upd::TestInstalled = Mods();
			Upd::TestAnswer = Answer(TEXT("9.0.0"), TEXT("9.1.0"));
			Upd::bKnown = false;
			Upd::bAsked = false;
			Upd::Questions = 0;
			State->Notices = Upd::Notices;
			const Upd::EStart Started = Upd::Start(UAreaActionsWorldModule::Get(Self.GetWorld()));
			Self.Check(Started == Upd::EStart::Asked && Upd::Questions == 1, FString::Printf(TEXT("first load: asked %d, questions %d"), Started == Upd::EStart::Asked, Upd::Questions));
			Self.StepTimeoutSec = 30.0;
			return EStep::Next;
		});
		// AA-127: the whole window, title and text, character for character as the protocol has it
		const auto AddNotice = [&R, State](const FString& Title, const FString& Text, const TCHAR* When)
		{
			R.Steps.Add([State, Title, Text, When](FRun& Self)
			{
				UFGPopupWidget* Popup = ShownPopup(Self);
				const FString Body = PopupBody(Popup);
				if (!Body.StartsWith(TEXT("Good news, Pionier!")))
				{
					return EStep::Wait;
				}
				Self.Check(Upd::Notices == State->Notices + 1, FString::Printf(TEXT("%s: one notice (%d)"), When, Upd::Notices - State->Notices));
				Self.Check(PopupTitle(Popup) == Title && Body == Text, FString::Printf(TEXT("%s: title '%s' (want '%s'), text | %s | (want | %s |)"), When, *PopupTitle(Popup), *Title,
					*Body.Replace(TEXT("\n"), TEXT(" | ")), *Text.Replace(TEXT("\n"), TEXT(" | "))));
				Self.Check(PressButton(Popup, TEXT("OkButton")), FString::Printf(TEXT("%s: OK"), When));
				State->Notices = Upd::Notices;
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(10));
		};
		AddNotice(TEXT("Mod updates"), TEXT("Good news, Pionier!\nYour mods got new updates :D\n\nArea Actions Reborn 9.0.0 (you have 2.0.2)\nRailDispatch 9.1.0 (you have 1.6.0)\n\n")
			TEXT("You can find them in SMM right now!"), TEXT("both newer"));
		// OK remembered both; the next load asks nothing and shows nothing
		R.Steps.Add([State](FRun& Self)
		{
			const TMap<FString, FString> Dismissed = Upd::ReadDismissed();
			Self.Check(Dismissed.FindRef(TEXT("AreaActionsReborn")) == TEXT("9.0.0") && Dismissed.FindRef(TEXT("RailDispatch")) == TEXT("9.1.0"),
				FString::Printf(TEXT("remembered in %s: %d versions"), *FPaths::GetCleanFilename(Upd::DismissedPath()), Dismissed.Num()));
			const Upd::EStart Started = Upd::Start(UAreaActionsWorldModule::Get(Self.GetWorld()));
			Self.Check(Started == Upd::EStart::Known && Upd::Questions == 1, FString::Printf(TEXT("next load: from the known answer %d, questions %d"), Started == Upd::EStart::Known, Upd::Questions));
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(4.0));
		R.Steps.Add([State](FRun& Self)
		{
			Self.Check(Upd::Notices == State->Notices && !PopupBody(ShownPopup(Self)).Contains(TEXT("Good news")), TEXT("next load: no notice"));
			// A newer version of one mod comes out
			Upd::KnownLatest.Add(TEXT("AreaActionsReborn"), TEXT("9.0.1"));
			Upd::Start(UAreaActionsWorldModule::Get(Self.GetWorld()));
			return EStep::Next;
		});
		AddNotice(TEXT("Mod update"), TEXT("Good news, Pionier!\nYour mod got a new update :D\n\nArea Actions Reborn 9.0.1 (you have 2.0.2)\n\nYou can find it in SMM right now!"),
			TEXT("one newer"));
		// The setting off, then another mod's marker
		R.Steps.Add([State](FRun& Self)
		{
			UAreaActionsWorldModule* Module = UAreaActionsWorldModule::Get(Self.GetWorld());
			UAreaActionsConfig::SetCheckForUpdatesForTest(Self.GetWorld(), false);
			Self.Check(Upd::Start(Module) == Upd::EStart::SwitchedOff, TEXT("setting off: no question"));
			Self.Check(Upd::WithoutSwitchedOff(Upd::TestInstalled).Num() == 1, TEXT("setting off: in the shared file, so another mod that asks leaves this one out"));
			UAreaActionsConfig::SetCheckForUpdatesForTest(Self.GetWorld(), true);
			FPlatformMisc::SetEnvironmentVar(Upd::MarkerName, TEXT("RailDispatch"));
			Self.Check(Upd::Start(Module) == Upd::EStart::OtherOwner && Upd::Questions == 1, TEXT("marker of another mod: no question"));
			FPlatformMisc::SetEnvironmentVar(Upd::MarkerName, TEXT("AreaActionsReborn"));
			// Start wrote this mod's setting back on; a pretended RailDispatch with its setting off is left out of the question and of the notice
			Upd::WriteSwitchedOff(TEXT("RailDispatch"), true);
			const TArray<Upd::FMod> Asked = Upd::WithoutSwitchedOff(Upd::TestInstalled);
			Self.Check(Asked.Num() == 1 && Asked[0].Reference == TEXT("AreaActionsReborn"), FString::Printf(TEXT("RailDispatch switched off: %d mods asked about"), Asked.Num()));
			Upd::WriteSwitchedOff(TEXT("RailDispatch"), false);
			// No network: the question to a closed port fails
			Upd::bKnown = false;
			Upd::bAsked = false;
			Upd::TestAnswer.Reset();
			Upd::TestUrl = TEXT("http://127.0.0.1:9/");
			State->Errors = MakeShared<FErrorCounter>();
			State->Notices = Upd::Notices;
			Self.Check(Upd::Start(Module) == Upd::EStart::Asked, TEXT("no network: asked"));
			return EStep::Next;
		});
		R.Steps.Add([State](FRun& Self)
		{
			if (Upd::LastFailure.IsEmpty())
			{
				return EStep::Wait;
			}
			Self.Check(Upd::LastFailure.Contains(TEXT("no answer")) && Upd::Notices == State->Notices && State->Errors->Errors == 0,
				FString::Printf(TEXT("no network: '%s', notices %d, mod Error lines %d"), *Upd::LastFailure, Upd::Notices - State->Notices, State->Errors->Errors));
			// One question per process, also after a failed one
			Self.Check(Upd::Start(UAreaActionsWorldModule::Get(Self.GetWorld())) == Upd::EStart::Known && Upd::Questions == 2, FString::Printf(TEXT("after the failed question: no second one (questions %d)"), Upd::Questions));
			// A too big answer the same way
			Upd::bAsked = false;
			Upd::TestUrl.Reset();
			Upd::TestAnswer = FString::ChrN(5000, TEXT(' '));
			Upd::Start(UAreaActionsWorldModule::Get(Self.GetWorld()));
			Self.Check(Upd::LastFailure.Contains(TEXT("bytes")) && Upd::Notices == State->Notices && State->Errors->Errors == 0,
				FString::Printf(TEXT("too big answer: '%s', no notice, no Error"), *Upd::LastFailure));
			State->Errors.Reset();
			return EStep::Next;
		});
		// AA-128 (1): this mod's setting switched off in the menu while a second mod of the protocol (a pretended RailDispatch) owns the
		// marker; that mod's check, right after, leaves this mod out of its question and its window
		const auto PrepareSecond = [Answer](const FString& Marker)
		{
			FPlatformMisc::SetEnvironmentVar(Upd::MarkerName, *Marker);
			IFileManager::Get().Delete(*Upd::DismissedPath(), false, true, true);
			Upd::TestAnswer = Answer(TEXT("9.2.0"), TEXT("9.3.0"));
			Upd::bKnown = false;
			Upd::bAsked = false;
		};
		// The second mod alone is asked about, so its version is the answer's m0
		const FString SecondOnly = TEXT("Good news, Pionier!\nYour mod got a new update :D\n\nRailDispatch 9.2.0 (you have 1.6.0)\n\nYou can find it in SMM right now!");
		R.Steps.Add([State, PrepareSecond](FRun& Self)
		{
			PrepareSecond(TEXT("RailDispatch"));
			UAreaActionsConfig::SetCheckForUpdatesForTest(Self.GetWorld(), true, true);
			const int32 Writes = Upd::SettingWrites;
			UAreaActionsConfig::SetCheckForUpdatesForTest(Self.GetWorld(), false, true);
			Self.Check(Upd::SettingWrites == Writes + 1 && Upd::LastSettingWhy == TEXT("the setting changed") && Upd::WithoutSwitchedOff(Upd::TestInstalled).Num() == 1,
				FString::Printf(TEXT("switched off in the menu: written at once (%d, '%s'), the shared file leaves this mod out"), Upd::SettingWrites - Writes, *Upd::LastSettingWhy));
			State->Notices = Upd::Notices;
			const Upd::EStart Started = Upd::StartAs(UAreaActionsWorldModule::Get(Self.GetWorld()), TEXT("RailDispatch"), true);
			Self.Check(Started == Upd::EStart::Asked && !Upd::LastQuery.Contains(TEXT("AreaActionsReborn")) && Upd::LastQuery.Contains(TEXT("RailDispatch")),
				FString::Printf(TEXT("the marker's owner (pretended RailDispatch) asks without this mod: %s"), *Upd::LastQuery));
			return EStep::Next;
		});
		AddNotice(TEXT("Mod update"), SecondOnly, TEXT("second mod owns the marker, this one off"));
		// AA-128 (2): this mod owns the marker and is switched off before its check: it gives the marker back, the second mod takes it and
		// shows the window
		R.Steps.Add([State, PrepareSecond](FRun& Self)
		{
			PrepareSecond(TEXT("AreaActionsReborn"));
			UAreaActionsConfig::SetCheckForUpdatesForTest(Self.GetWorld(), false, true);
			const FString Marker = FPlatformMisc::GetEnvironmentVariable(Upd::MarkerName);
			Self.Check(Marker.IsEmpty(), FString::Printf(TEXT("switched off while owning the marker: marker given back ('%s', want empty)"), *Marker));
			State->Notices = Upd::Notices;
			const Upd::EStart Started = Upd::StartAs(UAreaActionsWorldModule::Get(Self.GetWorld()), TEXT("RailDispatch"), true);
			Self.Check(Started == Upd::EStart::Asked && FPlatformMisc::GetEnvironmentVariable(Upd::MarkerName) == TEXT("RailDispatch"),
				FString::Printf(TEXT("the second mod took the marker (%s) and asked"), *FPlatformMisc::GetEnvironmentVariable(Upd::MarkerName)));
			return EStep::Next;
		});
		AddNotice(TEXT("Mod update"), SecondOnly, TEXT("marker given back, the second mod shows"));
		// AA-128 (3) and (5): a marker value that is no reference of the list (a parent process's, say, with a line break that would start
		// a log line of its own; the value here is no line the runners read as a result) counts as no marker, and it never reaches the log
		R.Steps.Add([State, PrepareSecond](FRun& Self)
		{
			UAreaActionsConfig::SetCheckForUpdatesForTest(Self.GetWorld(), true, true);
			PrepareSecond(TEXT("Foreign\nsecond line of the marker"));
			FUpdateLines Lines;
			State->Notices = Upd::Notices;
			const Upd::EStart Started = Upd::Start(UAreaActionsWorldModule::Get(Self.GetWorld()));
			// The marker may still hold the foreign value here: print only whether it is ours, never the value (it would fake a log line)
			const bool bOurs = FPlatformMisc::GetEnvironmentVariable(Upd::MarkerName) == TEXT("AreaActionsReborn");
			Self.Check(Started == Upd::EStart::Asked && bOurs, FString::Printf(TEXT("a foreign marker value: this mod took the marker (ours %d) and asked"), bOurs ? 1 : 0));
			// Another mod of the list holds the marker: only a value of the list is logged
			FPlatformMisc::SetEnvironmentVar(Upd::MarkerName, TEXT("RailDispatch"));
			Upd::Start(UAreaActionsWorldModule::Get(Self.GetWorld()));
			const FString Logged = Lines.Read();
			Self.Check(!Logged.Contains(TEXT("Foreign")) && !Logged.Contains(TEXT("second line of the marker")) && Logged.Contains(TEXT("another mod of the author (RailDispatch)")),
				FString::Printf(TEXT("the log holds no foreign marker value: | %s |"), *Logged.Replace(TEXT("\n"), TEXT(" | ")).Left(600)));
			return EStep::Next;
		});
		AddNotice(TEXT("Mod updates"), TEXT("Good news, Pionier!\nYour mods got new updates :D\n\nArea Actions Reborn 9.2.0 (you have 2.0.2)\nRailDispatch 9.3.0 (you have 1.6.0)\n\n")
			TEXT("You can find them in SMM right now!"), TEXT("foreign marker value"));
		// AA-130 (1): a shared file that can be read but not written: the log says not saved, never that it was written
		R.Steps.Add([](FRun& Self)
		{
			const FString Path = Upd::DismissedPath();
			TArray<uint8> Before, After;
			FFileHelper::LoadFileToArray(Before, *Path);
			FUpdateLines Lines;
			bool bLocked = false;
			bool bReadable = false;
#if PLATFORM_WINDOWS
			// Others may read, nobody may write
			HANDLE Lock = ::CreateFileW(*Path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
			bLocked = Lock != INVALID_HANDLE_VALUE;
			bReadable = Upd::Readable();
			Upd::SwitchedOff(Upd::OwnMod, true, TEXT("test: file not writable"));
			Upd::Closed();
			if (bLocked)
			{
				::CloseHandle(Lock);
			}
#endif
			FFileHelper::LoadFileToArray(After, *Path);
			const FString Logged = Lines.Read();
			Self.Check(bLocked && bReadable && !Before.IsEmpty() && Before == After && Logged.Contains(TEXT("not saved")) && Logged.Contains(TEXT("not remembered"))
				&& Logged.Contains(TEXT("not written to")) && !Logged.Contains(TEXT("remembered in")) && !Logged.Replace(TEXT("not written to"), TEXT("")).Contains(TEXT("written to")),
				FString::Printf(TEXT("a shared file that cannot be written (locked %d, readable %d): the same %d; log | %s |"), bLocked, bReadable, Before == After,
					*Logged.Replace(TEXT("\n"), TEXT(" | ")).Left(600)));
			return EStep::Next;
		});
		// AA-128 (5): a shared file that is there but cannot be read is not written over, one line says so
		R.Steps.Add([](FRun& Self)
		{
			const FString Path = Upd::DismissedPath();
			TArray<uint8> Before, After;
			FFileHelper::LoadFileToArray(Before, *Path);
			FUpdateLines Lines;
			bool bLocked = false;
#if PLATFORM_WINDOWS
			HANDLE Lock = ::CreateFileW(*Path, GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
			bLocked = Lock != INVALID_HANDLE_VALUE;
			const bool bReadable = Upd::Readable();
			Upd::SwitchedOff(Upd::OwnMod, true, TEXT("test: file locked"));
			Upd::WriteDismissed({ { TEXT("AreaActionsReborn"), TEXT("Area Actions Reborn"), TEXT("9.9.9"), TEXT("2.0.2") } });
			if (bLocked)
			{
				::CloseHandle(Lock);
			}
#else
			const bool bReadable = true;
#endif
			FFileHelper::LoadFileToArray(After, *Path);
			const FString Logged = Lines.Read();
			Self.Check(bLocked && !bReadable && !Before.IsEmpty() && Before == After && Logged.Contains(TEXT("cannot be read, not written")),
				FString::Printf(TEXT("a locked shared file (locked %d, readable %d): %d bytes before, %d after, the same %d; log | %s |"), bLocked, bReadable, Before.Num(), After.Num(),
					Before == After, *Logged.Replace(TEXT("\n"), TEXT(" | ")).Left(400)));
			Upd::SwitchedOff(Upd::OwnMod, !UAreaActionsConfig::CheckForUpdates(Self.GetWorld()), TEXT("test: back"));
			FPlatformMisc::SetEnvironmentVar(Upd::MarkerName, TEXT(""));
			Upd::TestAnswer.Reset();
			Upd::TestInstalled.Reset();
			IFileManager::Get().Delete(*Path, false, true, true);
			Upd::bTestFile = false;
			Self.StepTimeoutSec = 30.0;
			return EStep::Next;
		});
	}

	// Not a gate scenario, a measurement: the world's own long frames while no action runs (with -AATestHitchStacks the log says where
	// the game thread is in them)
	void AddIdleFrames(FRun& R)
	{
		AddWholeMap(R, MakeShared<FScene>());
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		R.Steps.Add(WaitSeconds(60.0));
		R.Steps.Add(StopMeasuring());
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(true, FString::Printf(TEXT("longest frame in 60 s with no action: %.1f ms"), Self.MaxFrameMs));
			return EStep::Next;
		});
	}

	// AA-111: the frame the result window comes in is part of the measurement; a forced long frame there shows in it
	void AddMeasureLastFrame(FRun& R)
	{
		FSceneRef S = MakeShared<FScene>();
		AddScene(R, S, 4000.0, [](FRun& Self, FScene& Scene)
		{
			Scene.Inside.Add(SpawnStorage(Self, Scene.Slot(0), 10, 0));
			for (const FVector& Place : Scene.ControlPlaces())
			{
				Scene.Controls.Add(SpawnStorage(Self, Place, 15, 0));
			}
		});
		R.Steps.Add([](FRun& Self)
		{
			Self.MaxFrameMs = 0.0;
			Self.MaxModMs = 0.0;
			Self.bMeasureFrames = true;
			return EStep::Next;
		});
		AddOpenAction(R, TEXT("ClearInventories"));
		AddPress(R, TEXT("Widget_MessageYesNo"), TEXT("YesButton"));
		AddResultWindow(R, S, [](FRun& Self)
		{
			// Counted as the mod's own time too (AA-124): the mod's part of the frame has the last frame in it as well
			FAreaActionsModTime ModTime;
			FPlatformProcess::Sleep(0.3f);
			Self.bMeasureFrames = false;
		});
		R.Steps.Add([](FRun& Self)
		{
			Self.Check(Self.MaxFrameMs >= 300.0 && Self.MaxModMs >= 300.0, FString::Printf(TEXT("longest frame %.1f ms, its mod's part %.1f ms, with 300 ms forced into the frame of the result (want at least 300 both)"),
				Self.MaxFrameMs, Self.MaxModMs));
			return EStep::Next;
		});
	}

	// AA-102 (3): two fly requests in a row, the server's answer to the first held back: the client ignores that answer when it comes
	// last, so the client ends as its last request says, and so does the server
	void AddFlyRace(FRun& R)
	{
		struct FRace
		{
			int32 StaleBefore = 0;
			int32 HeldBefore = 0;
		};
		TSharedRef<FRace> F = MakeShared<FRace>();
		AddEquipTool(R);
		AddHost(R, [F](FRun& Self)
		{
			F->HeldBefore = UAreaActionsRCO::HeldFlyAnswers;
			UAreaActionsRCO::TestHoldFlyAnswerSec = 1.0f;
			UAreaActionsRCO::TestHoldFlyAnswers = 1;
			return EStep::Next;
		});
		R.Steps.Add([F](FRun& Self)
		{
			AAreaActionsEquipment* Tool = GetTool(Self);
			F->StaleBefore = UAreaActionsRCO::StaleFlyAnswers;
			Self.Check(Tool != nullptr, TEXT("tool in hand"));
			if (Tool)
			{
				Self.Step(TEXT("fly on"));
				Tool->ToggleFlying();
			}
			return EStep::Next;
		});
		R.Steps.Add([](FRun& Self)
		{
			if (AAreaActionsEquipment* Tool = GetTool(Self))
			{
				Self.Step(TEXT("fly off, one frame later"));
				Tool->ToggleFlying();
			}
			return EStep::Next;
		});
		// The held answer comes 1 s after the request
		R.Steps.Add(WaitSeconds(2.5));
		R.Steps.Add([F](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			const UCharacterMovementComponent* Movement = Character ? Character->GetCharacterMovement() : nullptr;
			const int32 Stale = UAreaActionsRCO::StaleFlyAnswers - F->StaleBefore;
			Self.Check(Movement && Movement->MovementMode != MOVE_Flying && !Movement->bCheatFlying && Stale == 1, FString::Printf(
				TEXT("%s: walking as the last request says (mode %d, cheat flying %d), answers ignored as older %d (want 1)"), Self.bClient ? TEXT("client") : TEXT("game"),
				Movement ? static_cast<int32>(Movement->MovementMode) : -1, Movement && Movement->bCheatFlying, Stale));
			return EStep::Next;
		});
		AddHost(R, [F](FRun& Self)
		{
			const AFGCharacterPlayer* Character = GetCharacter(Self);
			Self.Check(Character && !AAreaActionsEquipment::IsFlying(Character) && UAreaActionsRCO::HeldFlyAnswers - F->HeldBefore == 1,
				FString::Printf(TEXT("server: the character's copy walks (flying %d), answers held back %d (want 1)"), Character && AAreaActionsEquipment::IsFlying(Character),
					UAreaActionsRCO::HeldFlyAnswers - F->HeldBefore));
			UAreaActionsRCO::TestHoldFlyAnswers = 0;
			return EStep::Next;
		});
	}

	// --- The clock speed (AA-146) ---

	// What the game does with shards, the lock and a new clock speed; nothing of the mod runs (a probe: it logs, its checks are few)
	void AddClockProbe(FRun& R)
	{
		struct FProbe
		{
			TWeakObjectPtr<AFGBuildableManufacturer> Machine, Busy, Idle;
			float Last[3] = { -1.0f, -1.0f, -1.0f };
			double Since = 0.0;
		};
		TSharedRef<FProbe> P = MakeShared<FProbe>();
		static const auto Slots = [](const AFGBuildableFactory* Factory)
		{
			TArray<FString> Parts;
			UFGInventoryComponent* Inventory = Factory->GetPotentialInventory();
			for (int32 Slot = 0; Inventory && Slot < Inventory->GetSizeLinear(); ++Slot)
			{
				FInventoryStack Stack;
				Inventory->GetStackFromIndex(Slot, Stack);
				Parts.Add(FString::Printf(TEXT("%s:%d"), Stack.HasItems() ? *Stack.Item.GetItemClass()->GetName() : TEXT("-"), Stack.NumItems));
			}
			return FString::Join(Parts, TEXT(" "));
		};
		static const auto Tell = [](FRun& Self, const AFGBuildableFactory* Factory, const FString& When)
		{
			const UFGInventoryComponent* Own = PlayerInventory(Self);
			Self.Step(FString::Printf(TEXT("%s: current %.4f pending %.4f min %.4f max %.4f (base max %.2f) boost %.2f/%.2f | slots [%s] | player's shards %d | cycle %.3f s, power %.3f"), *When,
				Factory->GetCurrentPotential(), Factory->GetPendingPotential(), Factory->GetCurrentMinPotential(), Factory->GetCurrentMaxPotential(), Factory->GetMaxPotential(),
				Factory->GetCurrentProductionBoost(), Factory->GetPendingProductionBoost(), *Slots(Factory), Own ? Own->GetNumItems(Item(Asset::PowerShard)) : -1,
				Factory->GetProductionCycleTime(), Factory->CalcProducingPowerConsumptionForPotential(Factory->GetPendingPotential())));
		};
		static const auto SetPlayer = [](FRun& Self, int32 Shards)
		{
			UFGInventoryComponent* Own = PlayerInventory(Self);
			Own->Remove(Item(Asset::PowerShard), Own->GetNumItems(Item(Asset::PowerShard)));
			if (Shards > 0)
			{
				Own->AddStack(FInventoryStack(Shards, Item(Asset::PowerShard)), true);
			}
		};
		static const auto Fill = [](FRun& Self, AFGBuildableFactory* Factory, float Target, bool bSimulate)
		{
			TMap<EPowerShardType, TPair<TSubclassOf<UFGPowerShardDescriptor>, float>> Want;
			Want.Add(EPowerShardType::PST_Overclock, { TSubclassOf<UFGPowerShardDescriptor>(Item(Asset::PowerShard).Get()), Target });
			TMap<EPowerShardType, float> Reached;
			const bool bOk = Factory->TryFillPotentialInventory(GetCharacter(Self), Want, Reached, bSimulate);
			const float* Overclock = Reached.Find(EPowerShardType::PST_Overclock);
			Tell(Self, Factory, FString::Printf(TEXT("fill to %.4f simulate %d: returned %d, reached %.4f (%d entries)"), Target, bSimulate, bOk, Overclock ? *Overclock : -1.0f, Reached.Num()));
		};
		AddEquipTool(R);
		R.Steps.Add([](FRun& Self)
		{
			// Every building class of the game that says its clock speed can be changed
			TArray<FAssetData> Assets;
			FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get().GetAssetsByPath(FName(TEXT("/Game/FactoryGame/Buildable")), Assets, true);
			TSet<FString> Seen;
			for (const FAssetData& Asset : Assets)
			{
				FString Short = Asset.AssetName.ToString();
				Short.RemoveFromEnd(TEXT("_C"));
				if (!Short.StartsWith(TEXT("Build_")) || Seen.Contains(Short))
				{
					continue;
				}
				Seen.Add(Short);
				const UClass* Class = LoadClass<UObject>(nullptr, *(Asset.PackageName.ToString() + TEXT(".") + Short + TEXT("_C")));
				if (const AFGBuildableFactory* Default = Class ? Cast<AFGBuildableFactory>(Class->GetDefaultObject()) : nullptr)
				{
					Self.Step(FString::Printf(TEXT("factory class %s: can change %d, min %.3f max %.3f"), *Short, Default->GetCanChangePotential(), Default->GetCurrentMinPotential(), Default->GetMaxPotential()));
				}
			}
			return EStep::Next;
		});
		R.Steps.Add([P](FRun& Self)
		{
			const FVector Base = Self.GetPlayer()->GetPawn()->GetActorLocation() + FVector(2500.0, 0.0, 300.0);
			P->Machine = SpawnMachine(Self, Asset::Constructor, Base, Asset::IronPlate, 0, 0);
			P->Busy = SpawnMachine(Self, Asset::Constructor, Base + FVector(0.0, 1500.0, 0.0), Asset::IronPlate, 100, 0);
			P->Idle = SpawnMachine(Self, Asset::Constructor, Base + FVector(0.0, -1500.0, 0.0), Asset::IronPlate, 0, 0);
			Self.Check(P->Machine.IsValid() && P->Busy.IsValid() && P->Idle.IsValid(), TEXT("3 Constructors built"));
			return EStep::Next;
		});
		R.Steps.Add(WaitFrames(20));
		R.Steps.Add([P](FRun& Self)
		{
			AFGBuildableManufacturer* Machine = P->Machine.Get();
			const AFGUnlockSubsystem* Unlocks = AFGUnlockSubsystem::Get(Self.GetWorld());
			Self.Step(FString::Printf(TEXT("LOCKED: overclocking unlocked %d, production boost unlocked %d"), Unlocks->GetIsBuildingOverclockUnlocked(), Unlocks->GetIsBuildingProductionBoostUnlocked()));
			SetPlayer(Self, 5);
			Tell(Self, Machine, TEXT("locked, new"));
			UFGInventoryComponent* Inventory = Machine->GetPotentialInventory();
			for (int32 Slot = 0; Slot < Inventory->GetSizeLinear(); ++Slot)
			{
				Self.Step(FString::Printf(TEXT("locked: shard allowed in slot %d: %d"), Slot, Inventory->IsItemAllowed(Item(Asset::PowerShard), Slot)));
			}
			Self.Step(FString::Printf(TEXT("locked: AddStackToIndex gives %d"), Inventory->AddStackToIndex(0, FInventoryStack(1, Item(Asset::PowerShard)), true)));
			Machine->SetPendingPotential(0.5f);
			Tell(Self, Machine, TEXT("locked, SetPendingPotential 0.5"));
			Machine->SetPendingPotential(2.0f);
			Tell(Self, Machine, TEXT("locked, SetPendingPotential 2.0 without shards"));
			Fill(Self, Machine, 1.5f, true);
			Fill(Self, Machine, 1.5f, false);
			Machine->SetPendingPotential(1.5f);
			Tell(Self, Machine, TEXT("locked, SetPendingPotential 1.5 after the fill"));
			Machine->SetPendingPotential(1.0f);
			return EStep::Next;
		});
		// The game's own window of the machine, locked and unlocked: what it shows of the clock speed
		auto Window = [&R, P](const TCHAR* Name)
		{
			R.Steps.Add([P](FRun& Self)
			{
				AFGHUD* HUD = Cast<AFGHUD>(Self.GetPlayer()->GetHUD());
				const FSoftClassProperty* Soft = FindFProperty<FSoftClassProperty>(P->Machine->GetClass(), TEXT("mInteractWidgetSoftClass"));
				const TSubclassOf<UFGInteractWidget> Class = Soft ? Cast<UClass>(Soft->GetPropertyValue_InContainer(P->Machine.Get()).LoadSynchronous()) : nullptr;
				HUD->OpenInteractUI(Class, P->Machine.Get());
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(60));
			R.Steps.Add([Name](FRun& Self)
			{
				const FString File = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Screenshots"), FString::Printf(TEXT("AAClock_%s.png"), Name));
				FScreenshotRequest::RequestScreenshot(File, true, false);
				Self.Step(FString::Printf(TEXT("screenshot %s"), *File));
				for (TObjectIterator<UUserWidget> It; It; ++It)
				{
					const FString Kind = It->GetClass()->GetName();
					if (It->IsTemplate() || It->GetWorld() != Self.GetWorld() || !(Kind.Contains(TEXT("Clock")) || Kind.Contains(TEXT("Potential")) || Kind.Contains(TEXT("Shard")) || Kind.Contains(TEXT("Productivity"))))
					{
						continue;
					}
					TArray<FString> Functions;
					for (TFieldIterator<UFunction> Each(It->GetClass(), EFieldIteratorFlags::ExcludeSuper); Each; ++Each)
					{
						Functions.Add(Each->GetName());
					}
					Self.Step(FString::Printf(TEXT("%s: widget %s (%s), visible %d | %s"), Name, *It->GetName(), *Kind, It->IsVisible(), *FString::Join(Functions, TEXT(", ")).Left(900)));
				}
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(10));
			R.Steps.Add([](FRun& Self)
			{
				Cast<AFGHUD>(Self.GetPlayer()->GetHUD())->GetGameUI()->PopAllWidgets();
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(10));
		};
		Window(TEXT("locked"));
		R.Steps.Add([P](FRun& Self)
		{
			AFGUnlockSubsystem* Unlocks = AFGUnlockSubsystem::Get(Self.GetWorld());
			Unlocks->UnlockBuildOverclock();
			Unlocks->UnlockBuildProductionBoost();
			Self.Step(FString::Printf(TEXT("UNLOCKED: overclocking %d, production boost %d"), Unlocks->GetIsBuildingOverclockUnlocked(), Unlocks->GetIsBuildingProductionBoostUnlocked()));
			AFGBuildableManufacturer* Machine = P->Machine.Get();
			UFGInventoryComponent* Inventory = Machine->GetPotentialInventory();
			const TSubclassOf<UFGItemDescriptor> Sloop(GameClass(TEXT("Desc_WAT1")));
			for (int32 Slot = 0; Slot < Inventory->GetSizeLinear(); ++Slot)
			{
				Self.Step(FString::Printf(TEXT("slot %d: shard allowed %d, somersloop allowed %d"), Slot, Inventory->IsItemAllowed(Item(Asset::PowerShard), Slot), Inventory->IsItemAllowed(Sloop, Slot)));
			}
			Self.Step(FString::Printf(TEXT("a shard gives %.3f"), UFGPowerShardDescriptor::GetBoostValue(TSubclassOf<UFGPowerShardDescriptor>(Item(Asset::PowerShard).Get()))));
			// The thresholds, each from an empty machine
			for (const float Target : { 1.0f, 1.001f, 1.01f, 1.49f, 1.5f, 1.5001f, 1.51f, 1.99f, 2.0f, 2.0001f, 2.01f, 2.5f, 2.51f, 3.0f })
			{
				for (int32 Slot = 0; Slot < Inventory->GetSizeLinear(); ++Slot)
				{
					Inventory->RemoveAllFromIndex(Slot);
				}
				SetPlayer(Self, 10);
				Fill(Self, Machine, Target, true);
				Fill(Self, Machine, Target, false);
				Machine->SetPendingPotential(Target);
				Tell(Self, Machine, FString::Printf(TEXT("SetPendingPotential %.4f"), Target));
			}
			// Down again, with what is in
			for (const float Target : { 2.0f, 1.2f, 1.0f, 0.5f })
			{
				Fill(Self, Machine, Target, true);
				Fill(Self, Machine, Target, false);
				Machine->SetPendingPotential(Target);
				Tell(Self, Machine, FString::Printf(TEXT("down: SetPendingPotential %.4f"), Target));
			}
			// Too few shards
			for (int32 Slot = 0; Slot < Inventory->GetSizeLinear(); ++Slot)
			{
				Inventory->RemoveAllFromIndex(Slot);
			}
			SetPlayer(Self, 1);
			Fill(Self, Machine, 2.5f, true);
			Fill(Self, Machine, 2.5f, false);
			// Out by hand while the speed is high
			SetPlayer(Self, 10);
			Fill(Self, Machine, 2.5f, false);
			Machine->SetPendingPotential(2.5f);
			Tell(Self, Machine, TEXT("at 2.5"));
			for (int32 Slot = 0; Slot < Inventory->GetSizeLinear(); ++Slot)
			{
				Inventory->RemoveAllFromIndex(Slot);
				Tell(Self, Machine, FString::Printf(TEXT("slot %d emptied by hand"), Slot));
			}
			// A somersloop in, then shards filled and taken by the game's function
			for (int32 Slot = 0; Slot < Inventory->GetSizeLinear(); ++Slot)
			{
				if (Inventory->IsItemAllowed(Sloop, Slot))
				{
					Inventory->AddStackToIndex(Slot, FInventoryStack(1, Sloop), true);
				}
			}
			Machine->SetPendingProductionBoost(Machine->GetCurrentMaxProductionBoost());
			Tell(Self, Machine, TEXT("with a somersloop"));
			Fill(Self, Machine, 2.0f, false);
			Machine->SetPendingPotential(2.0f);
			Tell(Self, Machine, TEXT("somersloop and 2.0"));
			Fill(Self, Machine, 1.0f, false);
			Tell(Self, Machine, TEXT("somersloop and back to 1.0"));
			// The player's inventory full when shards come back
			SetPlayer(Self, 3);
			Fill(Self, Machine, 2.5f, false);
			UFGInventoryComponent* Own = PlayerInventory(Self);
			for (int32 Slot = 0; Slot < Own->GetSizeLinear(); ++Slot)
			{
				if (!Own->IsSomethingOnIndex(Slot))
				{
					Own->AddStackToIndex(Slot, FInventoryStack(1, Item(Asset::IronPlateItem)), true);
				}
			}
			const int32 CratesBefore = AllCrateItems(Self.GetWorld());
			Fill(Self, Machine, 1.0f, false);
			int32 Pickups = 0;
			for (TActorIterator<AFGItemPickup_Spawnable> It(Self.GetWorld()); It; ++It)
			{
				Pickups += IsValid(*It) && FVector::Dist(It->GetActorLocation(), Machine->GetActorLocation()) < 5000.0 ? 1 : 0;
			}
			Self.Step(FString::Printf(TEXT("full inventory: crate items %d before, %d after, pickups near %d"), CratesBefore, AllCrateItems(Self.GetWorld()), Pickups));
			Own->Empty();
			Self.GetWorld()->GetGameState<AFGGameState>()->SetCheatNoPower(true);
			return EStep::Next;
		});
		Window(TEXT("unlocked"));
		// When the new speed begins: a machine in the middle of a cycle, one with nothing to do; then a speed without its shards
		auto Watch = [&R, P](const TCHAR* What, double Seconds, TFunction<void(FRun&, AFGBuildableFactory*)> Change)
		{
			R.Steps.Add([P, What, Change](FRun& Self)
			{
				if (P->Busy->GetProductionProgress() < 0.3f || P->Busy->GetProductionProgress() > 0.5f)
				{
					return EStep::Wait;
				}
				Self.Step(FString::Printf(TEXT("%s; the busy machine is at %.2f of its cycle, producing %d"), What, P->Busy->GetProductionProgress(), P->Busy->IsProducing()));
				Change(Self, P->Busy.Get());
				Change(Self, P->Idle.Get());
				Tell(Self, P->Busy.Get(), TEXT("busy, same frame"));
				Tell(Self, P->Idle.Get(), TEXT("idle, same frame"));
				P->Since = Self.Now();
				P->Last[0] = P->Busy->GetCurrentPotential();
				P->Last[1] = P->Idle->GetCurrentPotential();
				return EStep::Next;
			});
			R.Steps.Add([P, Seconds](FRun& Self)
			{
				for (const int32 Which : { 0, 1 })
				{
					const AFGBuildableFactory* Each = Which == 0 ? P->Busy.Get() : P->Idle.Get();
					if (Each->GetCurrentPotential() != P->Last[Which])
					{
						P->Last[Which] = Each->GetCurrentPotential();
						Self.Step(FString::Printf(TEXT("%s: current is %.4f after %.2f s, progress %.2f, cycle %.3f s"), Which == 0 ? TEXT("busy") : TEXT("idle"), P->Last[Which], Self.Now() - P->Since,
							Each->GetProductionProgress(), Each->GetProductionCycleTime()));
					}
				}
				return Self.Now() - P->Since < Seconds ? EStep::Wait : EStep::Next;
			});
		};
		Watch(TEXT("to 0.5"), 12.0, [](FRun& Self, AFGBuildableFactory* Each) { Each->SetPendingPotential(0.5f); });
		Watch(TEXT("to 2.5 with shards"), 15.0, [](FRun& Self, AFGBuildableFactory* Each)
		{
			SetPlayer(Self, 3);
			Fill(Self, Each, 2.5f, false);
			Each->SetPendingPotential(2.5f);
		});
		Watch(TEXT("shards out, the speed not set"), 8.0, [](FRun& Self, AFGBuildableFactory* Each)
		{
			for (int32 Slot = 0; Slot < Each->GetPotentialInventory()->GetSizeLinear(); ++Slot)
			{
				Each->GetPotentialInventory()->RemoveAllFromIndex(Slot);
			}
		});
		R.Steps.Add([](FRun& Self)
		{
			Self.GetWorld()->GetGameState<AFGGameState>()->SetCheatNoPower(false);
			return EStep::Next;
		});
	}

	bool BuildScenario(FRun& R)
	{
		if (R.Scenario == TEXT("ClockProbe"))
		{
			AddClockProbe(R);
			return true;
		}
		if (R.Scenario == TEXT("SetClock"))
		{
			// Two games: the shards are what the sides can disagree on
			if (R.bMp)
			{
				AddSetClockShards(R);
			}
			else
			{
				AddSetClock(R);
			}
			return true;
		}
		if (R.Scenario == TEXT("SetClockWindows"))
		{
			AddSetClockWindows(R);
			return true;
		}
		if (R.Scenario == TEXT("SetClockShards"))
		{
			AddSetClockShards(R);
			return true;
		}
		if (R.Scenario == TEXT("SetClockMissing"))
		{
			AddSetClockMissing(R);
			return true;
		}
		if (R.Scenario == TEXT("SetClockDismantle"))
		{
			AddSetClockDismantle(R);
			return true;
		}
		if (R.Scenario == TEXT("SetClockLocked"))
		{
			AddSetClockLocked(R);
			return true;
		}
		if (R.Scenario == TEXT("SetClockSaveLoad"))
		{
			R.StepTimeoutSec = 60.0;
			AddSetClockSaveLoad(R);
			return true;
		}
		if (R.Scenario == TEXT("SetClockLarge"))
		{
			R.StepTimeoutSec = 120.0;
			AddSetClockLarge(R);
			return true;
		}
		if (R.Scenario == TEXT("SetClockBoth"))
		{
			AddSetClockBoth(R);
			return true;
		}
		if (R.Scenario == TEXT("BigSaveDismantle"))
		{
			AddBigSaveDismantle(R);
			return true;
		}
		if (R.Scenario == TEXT("DisconnectClock"))
		{
			R.StepTimeoutSec = 120.0;
			AddDisconnectClock(R);
			return true;
		}
		if (R.Name == TEXT("SeriesCrash"))
		{
			// AA-116: a scenario that brings the game down, as a crash would; the series runner goes on with the rest in a new process
			R.Steps.Add([](FRun& Self)
			{
				UE_LOG(LogAreaActionsCpp, Fatal, TEXT("AATEST SeriesCrash: the game brought down on purpose (a test of the series runner)"));
				return EStep::Next;
			});
			return true;
		}
		if (R.Scenario == TEXT("FlyRace"))
		{
			AddFlyRace(R);
			return true;
		}
		if (R.Name == TEXT("IdleFrames"))
		{
			AddIdleFrames(R);
			return true;
		}
		if (R.Scenario == TEXT("MeasureLastFrame"))
		{
			AddMeasureLastFrame(R);
			return true;
		}
		if (R.Scenario == TEXT("ChoiceNotShown"))
		{
			AddChoiceNotShown(R);
			return true;
		}
		if (R.Scenario == TEXT("ChoiceBehindGamePopup"))
		{
			AddChoiceBehindGamePopup(R);
			return true;
		}
		if (R.Scenario == TEXT("ChoiceOnQuit"))
		{
			R.StepTimeoutSec = 60.0;
			AddChoiceOnQuit(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyHub"))
		{
			AddCopyHub(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyBlueprintDesigner"))
		{
			AddCopyBlueprintDesigner(R);
			return true;
		}
		if (R.Scenario == TEXT("FillOnlyIgnored"))
		{
			AddFillOnlyIgnored(R);
			return true;
		}
		if (R.Scenario == TEXT("FillLargeCost"))
		{
			AddFillLargeCost(R);
			return true;
		}
		if (R.Name == TEXT("ThreeLoads"))
		{
			AddThreeLoads(R);
			return true;
		}
		if (R.Name == TEXT("BigSave"))
		{
			AddBigSave(R);
			return true;
		}
		if (R.Name == TEXT("UndoWiresOfSave"))
		{
			AddUndoWiresOfSave(R);
			return true;
		}
		if (R.Name == TEXT("BigSaveSelect"))
		{
			AddBigSaveSelect(R);
			return true;
		}
		if (R.Name == TEXT("BigSaveCopyOpen"))
		{
			AddBigSaveCopyOpen(R);
			return true;
		}
		if (R.Name == TEXT("MP_Smoke"))
		{
			// The client takes the tool and opens its menu; R10: what the host's game makes of it is counted by Watch
			FSceneRef S = MakeShared<FScene>();
			AddToolMenu(R);
			R.Steps.Add([S](FRun& Self)
			{
				PlaceScene(Self, *S, 1000.0, 500.0);
				Self.Check(SetToolArea(Self, *S), TEXT("tool area set"));
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(60));
			return true;
		}
		if (R.Scenario == TEXT("PreviewBox"))
		{
			AddPreviewBox(R);
			return true;
		}
		if (R.Scenario == TEXT("Fly"))
		{
			AddFly(R);
			return true;
		}
		if (R.Scenario == TEXT("FlyReject"))
		{
			AddFlyReject(R);
			return true;
		}
		if (R.Scenario == TEXT("Tutorial"))
		{
			R.StepTimeoutSec = 60.0;
			AddTutorial(R);
			return true;
		}
		if (R.Scenario == TEXT("Schematic"))
		{
			R.StepTimeoutSec = 60.0;
			AddSchematic(R);
			return true;
		}
		if (R.Scenario == TEXT("MiddleMouse"))
		{
			AddMiddleMouse(R);
			return true;
		}
		if (R.Scenario == TEXT("SelectionBackup"))
		{
			AddSelectionBackup(R);
			return true;
		}
		if (R.Scenario == TEXT("HolsterTick"))
		{
			AddHolsterTick(R);
			return true;
		}
		if (R.Scenario == TEXT("PreviewHolograms300"))
		{
			AddPreviewHolograms300(R);
			return true;
		}
		if (R.Scenario == TEXT("WindowShots"))
		{
			AddWindowShots(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleNoCostWindow"))
		{
			AddDismantleNoCostWindow(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleCostOnly"))
		{
			AddDismantleCostOnly(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleBasic"))
		{
			AddDismantleBasic(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleSweep"))
		{
			AddDismantleSweep(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleNoCrate"))
		{
			AddDismantleNoCrate(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleNoCost"))
		{
			AddDismantleNoCost(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleProtected"))
		{
			AddDismantleProtected(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleSaveLoad"))
		{
			R.StepTimeoutSec = 60.0;
			AddDismantleSaveLoad(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleLarge"))
		{
			R.StepTimeoutSec = 60.0;
			AddDismantleLarge(R);
			return true;
		}
		if (R.Scenario == TEXT("SaveDuringJob"))
		{
			R.StepTimeoutSec = 60.0;
			AddSaveDuringJob(R, EJobKind::SetRecipe, 301);
			AddSaveDuringJob(R, EJobKind::Clear, 302);
			AddSaveDuringJob(R, EJobKind::Dismantle, 303);
			AddSaveDuringCopy(R, false);
			AddSaveDuringCopy(R, true);
			return true;
		}
		if (R.Scenario == TEXT("CrateItemState"))
		{
			AddCrateItemState(R, false, 55.5f, 0.0);
			AddCrateItemState(R, true, 66.5f, 12000.0);
			return true;
		}
		if (R.Scenario == TEXT("CrateSplit"))
		{
			AddCrateSplit(R, false, 0.0);
			if (!R.bMp)
			{
				AddCrateSplit(R, true, 12000.0);
			}
			return true;
		}
		if (R.Scenario == TEXT("PreviewHold"))
		{
			AddPreviewHold(R);
			return true;
		}
		if (R.Scenario == TEXT("PreviewBelts"))
		{
			AddPreviewBelts(R);
			return true;
		}
		if (R.Scenario == TEXT("PreviewSound"))
		{
			AddPreviewSound(R);
			return true;
		}
		if (R.Scenario == TEXT("DisconnectJob"))
		{
			AddDisconnectJob(R);
			return true;
		}
		if (R.Scenario == TEXT("DisconnectPreview"))
		{
			AddDisconnectPreview(R);
			return true;
		}
		if (R.Scenario == TEXT("DisconnectCopy") || R.Scenario == TEXT("DisconnectCopyRefund") || R.Scenario == TEXT("DisconnectCopyOwn"))
		{
			AddDisconnectCopy(R, R.Scenario == TEXT("DisconnectCopyRefund"), R.Scenario == TEXT("DisconnectCopyOwn"));
			return true;
		}
		if (R.Scenario == TEXT("ServerSave"))
		{
			AddServerSave(R);
			return true;
		}
		if (R.Name == TEXT("ServerRestart"))
		{
			AddServerRestart(R);
			return true;
		}
		if (R.Name == TEXT("ServerBase"))
		{
			AddServerBase(R);
			return true;
		}
		if (R.Scenario == TEXT("CrateMessages"))
		{
			AddCrateMessages(R);
			return true;
		}
		if (R.Scenario == TEXT("DismantleProbe"))
		{
			R.StepTimeoutSec = 60.0;
			AddDismantleProbe(R);
			return true;
		}
		if (R.Scenario.StartsWith(TEXT("Undo")))
		{
			if (R.bMp)
			{
				AddUndoMp(R);
				return true;
			}
			static const TMap<FString, TFunction<void(FRun&, FScene&, FCopyState&)>> Scenes = {
				{ TEXT("UndoDismantle"), BuildUndoBasic }, { TEXT("UndoDismantleConnections"), BuildBelts }, { TEXT("UndoDismantlePipes"), BuildPipes }, { TEXT("UndoDismantlePower"), BuildPower },
				{ TEXT("UndoDismantleDaisyChain"), BuildDaisyChain },
				{ TEXT("UndoDismantleContents"), BuildUndoContents }, { TEXT("UndoDismantleRail"), BuildRail }, { TEXT("UndoDismantleSupports"), BuildSupports },
				{ TEXT("UndoDismantleHypertubes"), BuildHypertubes }, { TEXT("UndoDismantleSpecial"), BuildUndoSpecial }, { TEXT("UndoDismantleWater"), BuildUndoWater }, { TEXT("UndoDismantleFluids"), BuildUndoFluids }, { TEXT("UndoDismantleElevator"), BuildElevator }, { TEXT("UndoDismantleSettings"), BuildUndoSettings },
				{ TEXT("UndoDismantleLinked"), BuildUndoLinked } };
			if (const TFunction<void(FRun&, FScene&, FCopyState&)>* Build = Scenes.Find(R.Scenario))
			{
				const FSceneRef S = AddUndoScene(R, *Build);
				if (R.Scenario == TEXT("UndoDismantleSpecial") || R.Scenario == TEXT("UndoDismantleWater"))
				{
					AddUndoWorks(R, S);
				}
				return true;
			}
			if (R.Scenario == TEXT("UndoDismantleNoRefund") || R.Scenario == TEXT("UndoDismantleCostOnly"))
			{
				const bool bNone = R.Scenario == TEXT("UndoDismantleNoRefund");
				AddUndoScene(R, BuildUndoBasic, bNone ? TEXT("NoButton") : TEXT("ChoiceButton2"), bNone ? TEXT("No refund") : TEXT("Cost only"));
				return true;
			}
			if (R.Scenario == TEXT("UndoDismantleItemState"))
			{
				AddUndoItemState(R);
				return true;
			}
			if (R.Scenario == TEXT("UndoDismantleMissing"))
			{
				AddUndoMissing(R);
				return true;
			}
			if (R.Scenario == TEXT("UndoDismantlePaths") || R.Scenario == TEXT("UndoDismantleFar"))
			{
				AddUndoPaths(R, R.Scenario == TEXT("UndoDismantleFar"));
				return true;
			}
			if (R.Scenario == TEXT("UndoAfterLoad"))
			{
				AddUndoAfterLoad(R);
				return true;
			}
			if (R.Scenario == TEXT("UndoLarge"))
			{
				AddUndoLarge(R);
				return true;
			}
			if (R.Scenario == TEXT("UndoDismantleTimetable"))
			{
				AddUndoTimetable(R);
				return true;
			}
		}
		if (R.Scenario == TEXT("CopyElevator"))
		{
			AddCopyElevator(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyPaths"))
		{
			AddCopyPaths(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyBelts") || R.Scenario == TEXT("CopyBeltsRotate"))
		{
			AddCopyBelts(R, R.Scenario == TEXT("CopyBelts") ? 0.0 : 90.0);
			return true;
		}
		if (R.Scenario == TEXT("CopyConnectionsCost") || R.Scenario == TEXT("CopyPipesCost") || R.Scenario == TEXT("CopyPowerCost"))
		{
			const bool bBelts = R.Scenario == TEXT("CopyConnectionsCost"), bPipes = R.Scenario == TEXT("CopyPipesCost");
			AddConnectionsCost(R, bBelts ? BuildBelts : bPipes ? BuildPipes : BuildPower, bBelts ? TEXT("Copied 16 buildings.") : bPipes ? TEXT("Copied 14 buildings.") : TEXT("Copied 5 buildings."));
			return true;
		}
		if (R.Scenario == TEXT("CopyConnectionsSaveLoad") || R.Scenario == TEXT("CopyPipesSaveLoad") || R.Scenario == TEXT("CopyPowerSaveLoad"))
		{
			const bool bBelts = R.Scenario == TEXT("CopyConnectionsSaveLoad");
			AddConnectionsSaveLoad(R, bBelts ? BuildBelts : R.Scenario == TEXT("CopyPipesSaveLoad") ? BuildPipes : BuildPower, bBelts ? 4 : 2, bBelts);
			return true;
		}
		if (R.Scenario == TEXT("FillLargeBelts"))
		{
			AddFillLargeBelts(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyPipes"))
		{
			AddCopyPipes(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyPower"))
		{
			AddCopyPower(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyDaisyChain"))
		{
			AddCopyDaisyChain(R);
			return true;
		}
		if (R.Scenario == TEXT("CopySupports"))
		{
			AddCopySupports(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyHypertubes"))
		{
			AddCopyHypertubes(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyRail"))
		{
			AddCopyRail(R);
			return true;
		}
		if (R.Scenario == TEXT("CopySkipsLimited"))
		{
			AddCopySkipsLimited(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyBasic"))
		{
			AddCopyBasic(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyRotate"))
		{
			AddCopyRotate(R);
			return true;
		}
		if (R.Scenario == TEXT("SelectDismantleDeath") || R.Scenario == TEXT("SelectDismantleVehicle") || R.Scenario == TEXT("DisconnectDismantle"))
		{
			AddSelectDismantleStop(R, R.Scenario == TEXT("SelectDismantleDeath") ? EStop::Death : R.Scenario == TEXT("SelectDismantleVehicle") ? EStop::Vehicle : EStop::Leave);
			return true;
		}
		if (R.Scenario == TEXT("SelectDismantleLimit"))
		{
			AddSelectDismantleLimit(R);
			return true;
		}
		if (R.Scenario.StartsWith(TEXT("SelectDismantle")))
		{
			AddSelectDismantle(R, FCString::Atoi(*R.Scenario.RightChop(15)));
			return true;
		}
		if (R.Scenario == TEXT("ServerLimits"))
		{
			AddServerLimits(R);
			return true;
		}
		if (R.Scenario == TEXT("LimitsPage"))
		{
			AddLimitsPage(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyWindowOffset"))
		{
			AddCopyWindowOffset(R);
			return true;
		}
		if (R.Scenario == TEXT("PreviewNoteInput"))
		{
			AddPreviewNoteInput(R);
			return true;
		}
		if (R.Scenario == TEXT("FillLivePreview"))
		{
			AddFillLivePreview(R);
			return true;
		}
		if (R.Scenario == TEXT("MenuLinks"))
		{
			AddMenuLinks(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyTwice"))
		{
			AddCopyTwice(R);
			return true;
		}
		if (R.Scenario == TEXT("CopySaveLoad"))
		{
			R.StepTimeoutSec = 60.0;
			AddCopySaveLoad(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyCost"))
		{
			AddCopyCost(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyCostMissing"))
		{
			AddCopyCostMissing(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyNoCost"))
		{
			AddCopyNoCost(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyCostDesigner"))
		{
			AddCopyCostDesigner(R);
			return true;
		}
		if (R.Scenario == TEXT("CopyCostDepot"))
		{
			AddCopyCostDepot(R);
			return true;
		}
		if (R.Scenario == TEXT("FillGrid"))
		{
			AddFillGrid(R, false);
			return true;
		}
		if (R.Scenario == TEXT("FillGridFocusLost"))
		{
			// AA-114: another window takes the focus first, as when someone works on the computer during a run. AA-124: the test's own helper
			// window, since Windows refused the desktop the focus (SetForegroundWindow on the shell's window returned 0)
			R.Steps.Add([](FRun& Self)
			{
				const bool bFront = BringGameToFront();
				Self.Check(bFront, FString::Printf(TEXT("the game's window in front first: now %s"), *ForegroundWindowText()));
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(30));
			R.Steps.Add([](FRun& Self)
			{
				FocusLossesKept = 0;
				const bool bShown = ShowFocusHelper();
				Self.Check(bShown, FString::Printf(TEXT("the helper window took the focus: now %s"), *ForegroundWindowText()));
				return EStep::Next;
			});
			R.Steps.Add(WaitFrames(30));
			AddFillGrid(R, false);
			R.Steps.Add([](FRun& Self)
			{
				const AFGPlayerController* Player = Cast<AFGPlayerController>(Self.GetPlayer());
				Self.Check(FocusLossesKept > 0 && Player && !Player->IsPauseMenuOpen(), FString::Printf(TEXT("focus losses kept from the game %d (want 1 or more), pause menu %s"),
					FocusLossesKept, Player && Player->IsPauseMenuOpen() ? TEXT("open") : TEXT("closed")));
				HideFocusHelper();
				return EStep::Next;
			});
			return true;
		}
		if (R.Scenario == TEXT("FillNegative"))
		{
			AddFillGrid(R, true);
			return true;
		}
		if (R.Scenario == TEXT("Preview"))
		{
			R.StepTimeoutSec = 60.0;
			AddPreview(R);
			return true;
		}
		if (R.Scenario == TEXT("SelectLightweight"))
		{
			AddSelectLightweight(R);
			return true;
		}
		if (R.Scenario == TEXT("UpdateNoticeGroup"))
		{
			AddUpdateNoticeGroup(R);
			return true;
		}
		if (R.Scenario == TEXT("GrowBigSave"))
		{
			AddGrowBigSave(R);
			return true;
		}
		if (R.Scenario == TEXT("BigSaveFill300"))
		{
			AddBigSaveFill300(R);
			return true;
		}
		if (R.Scenario == TEXT("FillLarge"))
		{
			AddFillLarge(R);
			return true;
		}
		if (R.Scenario == TEXT("DoubleClick"))
		{
			AddDoubleClick(R, true, 0, -27000.0);
			AddDoubleClick(R, true, 3, -9000.0);
			AddDoubleClick(R, false, 0, 9000.0);
			AddDoubleClick(R, false, 3, 27000.0);
			return true;
		}
		if (R.Scenario == TEXT("SpawnProbe"))
		{
			R.StepTimeoutSec = 60.0;
			AddSpawnProbe(R);
			return true;
		}
		if (R.Scenario == TEXT("BindSignature"))
		{
			AddBindSignature(R);
			return true;
		}
		if (R.Scenario == TEXT("ToolMenuClose"))
		{
			AddToolMenuClose(R);
			return true;
		}
		if (R.Scenario == TEXT("SetRecipe"))
		{
			AddSetRecipe(R);
			return true;
		}
		if (R.Scenario == TEXT("SetRecipeNoMatch"))
		{
			AddSetRecipeUnchanged(R, Asset::IronPlate, Asset::IngotIron, TEXT("No machine in the area accepts"));
			return true;
		}
		if (R.Scenario == TEXT("SetRecipeAlready"))
		{
			AddSetRecipeUnchanged(R, Asset::IronRod, Asset::IronRod, TEXT("All machines in the area already use"));
			return true;
		}
		if (R.Scenario == TEXT("ClearInventories"))
		{
			AddClearInventories(R, false);
			return true;
		}
		if (R.Scenario == TEXT("ClearInventoriesCrate"))
		{
			AddClearInventories(R, true);
			return true;
		}
		if (R.Scenario == TEXT("SetStationCancel"))
		{
			AddSetStationCancel(R);
			return true;
		}
		if (R.Scenario == TEXT("SetStation"))
		{
			AddSetStation(R);
			return true;
		}
		if (R.Scenario == TEXT("SetStationEmpty"))
		{
			AddSetStationEmpty(R);
			return true;
		}
		if (R.Scenario == TEXT("RejectBadRequests"))
		{
			AddRejectBadRequests(R);
			return true;
		}
		if (R.Scenario == TEXT("SetRecipeLarge"))
		{
			R.StepTimeoutSec = 120.0;
			AddSetRecipeLarge(R);
			return true;
		}
		if (R.Scenario == TEXT("ToolMenu"))
		{
			AddToolMenu(R);
			return true;
		}
		if (R.Scenario == TEXT("Corners"))
		{
			AddCorners(R);
			return true;
		}
		if (R.Scenario == TEXT("AreaBox"))
		{
			AddAreaBox(R);
			return true;
		}
		if (R.Scenario == TEXT("AreaDrag"))
		{
			AddAreaDrag(R);
			return true;
		}
		if (R.Scenario == TEXT("AreaWheel"))
		{
			AddAreaWheel(R);
			return true;
		}
		if (R.Scenario == TEXT("AreaAim"))
		{
			AddAreaAim(R);
			return true;
		}
		if (R.Scenario == TEXT("AreaMarker"))
		{
			AddAreaMarker(R);
			return true;
		}
		if (R.Scenario == TEXT("BigSaveAim"))
		{
			AddBigSaveAim(R);
			return true;
		}
		if (R.Scenario == TEXT("BigSaveMarker"))
		{
			AddBigSaveMarker(R);
			return true;
		}
		if (R.Scenario == TEXT("AreaLocked"))
		{
			AddAreaLocked(R);
			return true;
		}
		if (R.Scenario == TEXT("AreaHeightCut"))
		{
			AddAreaHeightCut(R);
			return true;
		}
		if (R.Scenario == TEXT("BigSaveHeight"))
		{
			R.StepTimeoutSec = 120.0;
			AddBigSaveHeight(R);
			return true;
		}
		if (R.Scenario == TEXT("CornersOrder"))
		{
			AddCornersOrder(R);
			return true;
		}
		if (R.Scenario == TEXT("SelectBuilding"))
		{
			AddSelectBuilding(R);
			return true;
		}
		if (R.Scenario == TEXT("Smoke"))
		{
			AddSmoke(R, false);
			return true;
		}
		if (R.Scenario == TEXT("SmokeFail"))
		{
			AddSmoke(R, true);
			return true;
		}
		return false;
	}

	void Finish(FRun& R)
	{
		R.bEnded = true;
		HideFocusHelper();
		const bool bPass = R.Total > 0 && R.Passed == R.Total;
		UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST RESULT %s %s %d/%d"), *R.Name, bPass ? TEXT("PASS") : TEXT("FAIL"), R.Passed, R.Total);
		GLog->Flush();
		if (FParse::Param(FCommandLine::Get(), TEXT("AATestStay")))
		{
			return;
		}
		// AA-116: the series goes on in this process: to the main menu, from there a new game for the next scenario. Only after a PASS: a
		// failed scenario may leave settings behind, so the runner starts the rest in a new process
		if (!R.bMp && SeriesIndex + 1 < Series.Num() && !bPass)
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST series: %s failed, the rest in a new process"), *R.Name);
		}
		if (!R.bMp && SeriesIndex + 1 < Series.Num() && bPass)
		{
			++SeriesIndex;
			bSeriesNext = true;
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST series: next %s (%d of %d), through the main menu"), *Series[SeriesIndex], SeriesIndex + 1, Series.Num());
			FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([Player = TWeakObjectPtr<APlayerController>(R.GetLocalPlayer()), bLeft = false,
				Since = FPlatformTime::Seconds()](float) mutable
			{
				if (!bLeft)
				{
					bLeft = true;
					if (!Player.IsValid())
					{
						// The runner starts the rest of the series in a new process
						UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST series: no player to leave this world with, the rest in a new process"));
						FPlatformMisc::RequestExit(false, TEXT("AreaActions test mode"));
						return false;
					}
					UFGBlueprintFunctionLibrary::TravelToMainMenu(Player.Get());
					return true;
				}
				for (const FWorldContext& Context : GEngine->GetWorldContexts())
				{
					// The game's main menu is the game map with ?closed (TravelToMainMenu)
					UWorld* Menu = Context.World();
					if (Menu && Menu->IsGameWorld() && (Menu->GetMapName().Contains(TEXT("Menu")) || Menu->URL.HasOption(TEXT("closed"))) && Menu->HasBegunPlay())
					{
						UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST series: in the menu %s after %.1f s, a new game for %s"), *Menu->GetMapName(), FPlatformTime::Seconds() - Since,
							*Series[SeriesIndex]);
						UGameplayStatics::OpenLevel(Menu, FName(TEXT("/Game/FactoryGame/Map/GameLevel01/Persistent_Level")), true, FString(TEXT("skipOnboarding?listen")) + TestSessionOption);
						return false;
					}
				}
				if (FPlatformTime::Seconds() - Since > 120.0)
				{
					UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST series: no main menu in 120 s, the rest in a new process"));
					FPlatformMisc::RequestExit(false, TEXT("AreaActions test mode"));
					return false;
				}
				return true;
			}));
			return;
		}
		// Exit from the next core tick, never from inside a world tick or timer. Two games: 2 s later, so the last message to the other
		// game leaves first
		FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([](float)
		{
			FPlatformMisc::RequestExit(false, TEXT("AreaActions test mode"));
			return false;
		}), R.bMp ? 2.0f : 0.0f);
	}

	// Host: a message of the client's game; its first one says which player is the client
	void OnHostPing(UAreaActionsRCO* From, int32 Token)
	{
		if (!Run || !Run->bMp || Run->bClient || Run->bEnded || !From || !(Token & FromClient))
		{
			return;
		}
		FRun& R = *Run;
		if (((Token >> 24) & 31) == MsgHello)
		{
			if (!R.bLinked)
			{
				R.Peer = From->GetOwnerPlayerController();
				R.Step(FString::Printf(TEXT("the client's game joined: %s"), *GetNameSafe(R.Peer.Get())));
			}
			Receive(R, Token);
			Send(R, MsgHello, 0);
		}
		else if (UAreaActionsRCO::Of(R.Peer.Get()) == From)
		{
			Receive(R, Token);
		}
	}

	// Two games before the first step: the client says hello every second until the host answers. False when it took too long.
	bool Link(FRun& R)
	{
		UAreaActionsRCO* Rco = R.bClient && R.World.IsValid() ? UAreaActionsRCO::Of(R.GetLocalPlayer()) : nullptr;
		if (Rco && GetCharacter(R))
		{
			if (!R.LinkHandle.IsValid())
			{
				R.LinkHandle = Rco->OnPong.AddLambda([](int32 Token)
				{
					if (Run && !Run->bEnded && (Token & FromHost))
					{
						Receive(*Run, Token);
					}
				});
			}
			if (R.Now() - R.LastHello > 1.0)
			{
				R.LastHello = R.Now();
				Send(R, MsgHello, 0);
			}
		}
		// A dedicated server's world is up long before the client's game has started and joined
		return R.Now() - R.Created < (R.bDedicated ? 420.0 : 240.0);
	}

	// AA-040 point 2: what this game holds of the mod's windows, the tool's indicators and action actors right now
	void Watch(FRun& R)
	{
		static const TCHAR* Indicators[] = { TEXT("/AreaActionsReborn/Equipment/AreaActions/Indicators/AreaActionsCorner.AreaActionsCorner_C"),
			TEXT("/AreaActionsReborn/Equipment/AreaActions/Indicators/AreaActionsWall.AreaActionsWall_C"), TEXT("/AreaActionsReborn/Equipment/AreaActions/Indicators/AreaActionsZ.AreaActionsZ_C") };
		static TMap<const UClass*, bool> Ours;
		const UWorld* World = R.GetWorld();
		const auto CountOf = [World](const UClass* Class)
		{
			TArray<UObject*> Found;
			GetObjectsOfClass(Class, Found, true, RF_ClassDefaultObject | RF_ArchetypeObject);
			int32 Count = 0;
			for (const UObject* Each : Found)
			{
				Count += IsValid(Each) && Each->GetWorld() == World ? 1 : 0;
			}
			return Count;
		};
		TArray<UObject*> Widgets;
		GetObjectsOfClass(UUserWidget::StaticClass(), Widgets, true, RF_ClassDefaultObject | RF_ArchetypeObject);
		int32 Windows = 0;
		for (const UObject* Widget : Widgets)
		{
			bool* bOurs = Ours.Find(Widget->GetClass());
			if (!bOurs)
			{
				bOurs = &Ours.Add(Widget->GetClass(), Widget->GetClass()->GetPathName().StartsWith(TEXT("/AreaActionsReborn/")));
			}
			// A widget made for a player has that player's world; the templates inside a widget class have none
			Windows += *bOurs && IsValid(Widget) && Widget->GetWorld() == World ? 1 : 0;
		}
		int32 Markers = 0;
		for (const TCHAR* Path : Indicators)
		{
			const UClass* Class = FindObject<UClass>(nullptr, Path);
			Markers += Class ? CountOf(Class) : 0;
		}
		const int32 Actions = CountOf(AAreaActionBase::StaticClass());
		// AA-089: a preview's holograms and its own actor (the instanced meshes) are the previewing player's alone
		const int32 Ghosts = CountOf(AFGHologram::StaticClass()) + CountOf(AAreaActionsPreview::StaticClass());
		if (Windows > R.MaxWindows || Markers > R.MaxIndicators || Actions > R.MaxActions || Ghosts > R.MaxGhosts)
		{
			R.Step(FString::Printf(TEXT("here now: mod windows %d, tool indicators %d, action actors %d, holograms and preview actors %d"), Windows, Markers, Actions, Ghosts));
		}
		if (Actions > R.MaxActions)
		{
			for (TActorIterator<AAreaActionBase> It(R.GetWorld()); It; ++It)
			{
				R.Step(FString::Printf(TEXT("action actor %s: role %d, remote role %d, replicates %d, owner %s"), *It->GetName(), static_cast<int32>(It->GetLocalRole()),
					static_cast<int32>(It->GetRemoteRole()), It->GetIsReplicated(), *GetNameSafe(It->GetOwner())));
			}
		}
		R.MaxGhosts = FMath::Max(R.MaxGhosts, Ghosts);
		R.MaxWindows = FMath::Max(R.MaxWindows, Windows);
		R.MaxIndicators = FMath::Max(R.MaxIndicators, Markers);
		R.MaxActions = FMath::Max(R.MaxActions, Actions);
	}

	bool Tick(float)
	{
		if (!Run || Run->bEnded)
		{
			return false;
		}
		FRun& R = *Run;
		if (R.bMeasureFrames || R.bMeasureLastFrame)
		{
			R.bMeasureLastFrame = false;
			R.MaxFrameMs = FMath::Max(R.MaxFrameMs, FApp::GetDeltaTime() * 1000.0);
			R.MaxModMs = FMath::Max(R.MaxModMs, FAreaActionsModTime::LastFrameSec * 1000.0);
			if (FApp::GetDeltaTime() > 0.1)
			{
				UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s step slow frame %.1f ms at step %d, the mod's part %.1f ms"), *R.Name, FApp::GetDeltaTime() * 1000.0, R.Index + 1,
					FAreaActionsModTime::LastFrameSec * 1000.0);
			}
		}
		if (R.bAwaitWorld)
		{
			if (R.Now() - R.AwaitStarted > R.AwaitTimeoutSec)
			{
				R.Check(false, FString::Printf(TEXT("no game world %.0f s after leaving for the menu (load %s issued %d)"), R.AwaitTimeoutSec, *R.LoadSave, R.bLoadIssued));
				Finish(R);
				return false;
			}
			// The load is started from the menu. The game's main menu is the game map with ?closed (TravelToMainMenu), an older one a Menu map.
			for (const FWorldContext& Context : GEngine->GetWorldContexts())
			{
				UWorld* Menu = Context.World();
				const bool bMenu = Menu && Menu->IsGameWorld() && (Menu->GetMapName().Contains(TEXT("Menu")) || Menu->URL.HasOption(TEXT("closed")));
				if (!R.bLoadIssued && bMenu && Menu->HasBegunPlay() && R.Now() - R.AwaitStarted > 5.0)
				{
					if (R.OnMenu && !R.OnMenu(R, Menu))
					{
						break;
					}
					R.bLoadIssued = true;
					R.Step(FString::Printf(TEXT("in %s: loading %s"), *Menu->GetMapName(), *R.LoadSave));
					UGameplayStatics::OpenLevel(Menu, FName(TEXT("/Game/FactoryGame/Map/GameLevel01/Persistent_Level")), true, FString::Printf(TEXT("skipOnboarding?listen?loadgame=%s%s"), *R.LoadSave, TestSessionOption));
				}
			}
			return true;
		}
		if (R.bMp && !R.bLinked)
		{
			if (!Link(R))
			{
				R.Check(false, TEXT("the other game did not answer in 240 s"));
				Finish(R);
				return false;
			}
			// The load settles after the two games have met
			R.Started = R.Now();
			R.StartFrame = GFrameCounter;
			return true;
		}
		if (!R.World.IsValid())
		{
			R.Check(false, TEXT("the game world is gone"));
			Finish(R);
			return false;
		}
		if (R.bMp)
		{
			Watch(R);
		}
		// A focus loss the hook does not keep (the window's deactivation) opens the pause menu over the scenario: close it, as Esc does
		if (const AFGPlayerController* Player = Cast<AFGPlayerController>(R.GetLocalPlayer()); Player && Player->IsPauseMenuOpen() && R.Now() - LastPauseClosed > 1.0)
		{
			const AFGHUD* HUD = Cast<AFGHUD>(Player->GetHUD());
			if (UFGGameUI* GameUI = HUD ? HUD->GetGameUI() : nullptr)
			{
				UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s pause menu open at step %d: closed in the test mode; focus now: %s"), *R.Name, R.Index + 1, *ForegroundWindowText());
				++FocusLossesKept;
				LastPauseClosed = R.Now();
				GameUI->Native_HandlePauseGamePressed();
			}
		}
		// Let the load settle: 3 s and 10 frames
		if (!R.bStarted)
		{
			if (R.Now() - R.Started < 3.0 || GFrameCounter - R.StartFrame < 10)
			{
				return true;
			}
			R.bStarted = true;
			R.StepStarted = R.Now();
			R.Step(TEXT("start"));
		}
		while (R.Index < R.Steps.Num())
		{
			const bool bWasMeasuring = R.bMeasureFrames;
			if (R.Steps[R.Index](R) == EStep::Wait)
			{
				if (R.Now() - R.StepStarted > R.StepTimeoutSec)
				{
					R.Check(false, FString::Printf(TEXT("step %d timed out after %.0f s"), R.Index + 1, R.StepTimeoutSec));
					Finish(R);
					return false;
				}
				return true;
			}
			++R.Index;
			R.StepStarted = R.Now();
			if (bWasMeasuring && !R.bMeasureFrames)
			{
				R.bMeasureLastFrame = true;
				return true;
			}
		}
		Finish(R);
		return false;
	}
}

// W5 diagnosis: while a scenario measures frames, a frame over 100 ms is logged split into its phases, with the garbage collection in it
static void WatchFramePhases()
{
	static bool bWatching = false;
	if (bWatching)
	{
		return;
	}
	bWatching = true;
	struct FPhases { double Begin = 0.0, WorldStart = 0.0, PreActors = 0.0, PostActors = 0.0, GcStart = 0.0, Gc = 0.0; double Groups[TG_MAX] = {}; };
	static FPhases Phases;
	// One probe at the start of each tick group (leaked on purpose: a level that goes away unregisters them, nothing destroys them later)
	struct FProbe : FTickFunction
	{
		virtual void ExecuteTick(float, ELevelTick, ENamedThreads::Type, const FGraphEventRef&) override
		{
			if (Phases.Groups[TickGroup] == 0.0)
			{
				Phases.Groups[TickGroup] = FPlatformTime::Seconds();
			}
		}
		virtual FString DiagnosticMessage() override { return TEXT("AreaActions frame phase probe"); }
	};
	if (UWorld* World = Run ? Run->GetWorld() : nullptr)
	{
		for (const ETickingGroup Group : { TG_PrePhysics, TG_StartPhysics, TG_DuringPhysics, TG_EndPhysics, TG_PostPhysics, TG_PostUpdateWork, TG_LastDemotable })
		{
			FProbe* Probe = new FProbe();
			Probe->bCanEverTick = true;
			Probe->bTickEvenWhenPaused = true;
			Probe->bHighPriority = true;
			Probe->TickGroup = Group;
			Probe->EndTickGroup = Group;
			Probe->RegisterTickFunction(World->PersistentLevel);
		}
	}
	// -AATestHitchStacks: a second thread samples the game thread's stack while a measured frame runs over 100 ms (three samples a frame)
	static std::atomic<double> MeasuredFrameBegin{ 0.0 };
	if (FParse::Param(FCommandLine::Get(), TEXT("AATestHitchStacks")))
	{
		Async(EAsyncExecution::Thread, []
		{
			double Frame = 0.0;
			int32 Samples = 0;
			while (!IsEngineExitRequested())
			{
				FPlatformProcess::Sleep(0.005f);
				const double FrameBegin = MeasuredFrameBegin.load();
				if (FrameBegin != Frame)
				{
					Frame = FrameBegin;
					Samples = 0;
				}
				const double Over = FPlatformTime::Seconds() - FrameBegin;
				if (FrameBegin <= 0.0 || Samples >= 3 || Over < 0.1 + 0.05 * Samples)
				{
					continue;
				}
				uint64 Stack[48];
				const uint32 Depth = FPlatformStackWalk::CaptureThreadStackBackTrace(GGameThreadId, Stack, UE_ARRAY_COUNT(Stack));
				FString Lines;
				for (uint32 Index = 0; Index < Depth; ++Index)
				{
					ANSICHAR Line[1024] = {};
					FPlatformStackWalk::ProgramCounterToHumanReadableString(Index, Stack[Index], Line, sizeof(Line));
					Lines += TEXT("\n    ");
					Lines += ANSI_TO_TCHAR(Line);
				}
				UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST hitch stack %d, %.0f ms into the frame:%s"), ++Samples, Over * 1000.0, *Lines);
			}
		});
	}
	FCoreDelegates::OnBeginFrame.AddLambda([]
	{
		// The mod's part of the frame that just ended (W5)
		FAreaActionsModTime::LastFrameSec = FAreaActionsModTime::FrameSec;
		FAreaActionsModTime::FrameSec = 0.0;
		Phases = FPhases();
		Phases.Begin = FPlatformTime::Seconds();
		MeasuredFrameBegin = Run && Run->bMeasureFrames ? Phases.Begin : 0.0;
	});
	FWorldDelegates::OnWorldTickStart.AddLambda([](UWorld*, ELevelTick, float) { if (Phases.WorldStart == 0.0) { Phases.WorldStart = FPlatformTime::Seconds(); } });
	FWorldDelegates::OnWorldPreActorTick.AddLambda([](UWorld*, ELevelTick, float) { if (Phases.PreActors == 0.0) { Phases.PreActors = FPlatformTime::Seconds(); } });
	FWorldDelegates::OnWorldPostActorTick.AddLambda([](UWorld*, ELevelTick, float) { Phases.PostActors = FPlatformTime::Seconds(); });
	FCoreUObjectDelegates::GetPreGarbageCollectDelegate().AddLambda([] { Phases.GcStart = FPlatformTime::Seconds(); });
	FCoreUObjectDelegates::GetPostGarbageCollect().AddLambda([] { if (Phases.GcStart > 0.0) { Phases.Gc += FPlatformTime::Seconds() - Phases.GcStart; } });
	FCoreDelegates::OnEndFrame.AddLambda([]
	{
		const double End = FPlatformTime::Seconds();
		if (Run && Run->bMeasureFrames && Phases.Begin > 0.0 && End - Phases.Begin > 0.1)
		{
			const auto Ms = [](double From, double To) { return From > 0.0 && To >= From ? (To - From) * 1000.0 : -1.0; };
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s step frame phases: total %.1f ms, to world tick %.1f, to actor ticks %.1f, actor ticks %.1f, after actor ticks %.1f, GC %.1f"),
				*Run->Name, (End - Phases.Begin) * 1000.0, Ms(Phases.Begin, Phases.WorldStart), Ms(Phases.WorldStart, Phases.PreActors), Ms(Phases.PreActors, Phases.PostActors),
				Ms(Phases.PostActors, End), Phases.Gc * 1000.0);
			FString Groups;
			double Last = Phases.PreActors;
			for (const ETickingGroup Group : { TG_PrePhysics, TG_StartPhysics, TG_DuringPhysics, TG_EndPhysics, TG_PostPhysics, TG_PostUpdateWork, TG_LastDemotable })
			{
				Groups += FString::Printf(TEXT(" %d:%.1f"), static_cast<int32>(Group), Ms(Last, Phases.Groups[Group]));
				Last = Phases.Groups[Group] > 0.0 ? Phases.Groups[Group] : Last;
			}
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s step frame phases: up to each tick group's start%s, from the last group's start to the actor ticks' end %.1f"), *Run->Name, *Groups,
				Ms(Last, Phases.PostActors));
		}
	});
}

// -AATestLoad: on until the test's own save load has been issued (JoinFromCommandLine)
static bool bAwaitTestSave = false;

void FAreaActionsTests::StartFromCommandLine(UWorld* World)
{
	FString Name;
	if (Run && Run->bAwaitWorld && World && Run->bLoadIssued)
	{
		// The loaded save: the scenario goes on with its next step after the load has settled
		Run->World = World;
		Run->bAwaitWorld = false;
		Run->bStarted = false;
		Run->Started = FPlatformTime::Seconds();
		Run->StartFrame = GFrameCounter;
		Run->Step(FString::Printf(TEXT("loaded into %s, net mode %d"), *World->GetMapName(), static_cast<int32>(World->GetNetMode())));
		return;
	}
	FString Role;
	const bool bClient = FParse::Value(FCommandLine::Get(), TEXT("AATestRole="), Role) && Role == TEXT("client");
	if (Run && Run->bClient && !Run->bLinked && World && World->GetNetMode() == NM_Client)
	{
		// The client's game passes through its main menu on the way to the host: the scenario follows it into the newest world
		Run->World = World;
		Run->Step(FString::Printf(TEXT("now in %s, net mode %d"), *World->GetMapName(), static_cast<int32>(World->GetNetMode())));
		return;
	}
	// AA-116: the next scenario of a series starts in the new game's world, not in the main menu on the way to it
	if (Run && Run->bEnded && bSeriesNext && World && World->GetMapName().Contains(TEXT("Persistent_Level")) && !World->URL.HasOption(TEXT("closed")))
	{
		Run.Reset();
		bSeriesNext = false;
	}
	if (Run || !World || !FParse::Value(FCommandLine::Get(), TEXT("AATest="), Name) || (bClient && World->GetNetMode() != NM_Client))
	{
		return;
	}
	static bool bSeriesRead = false;
	if (!bSeriesRead)
	{
		bSeriesRead = true;
		FString List;
		// A list is separated by commas: read past them
		if (FParse::Value(FCommandLine::Get(), TEXT("AATestSeries="), List, false))
		{
			List.ParseIntoArray(Series, TEXT(","), true);
		}
	}
	if (Series.IsValidIndex(SeriesIndex))
	{
		Name = Series[SeriesIndex];
	}
	// What a scenario counts starts from nothing, also after another scenario in this process
	FocusLossesKept = 0;
	LastPauseClosed = -10.0;
	// A dedicated server passes through its lobby map (or the session its settings name) before the test's save is loaded: the
	// scenario starts in the game map that load makes
	const bool bDedicated = World->GetNetMode() == NM_DedicatedServer;
	if (bDedicated && (bAwaitTestSave || !World->GetMapName().Contains(TEXT("Persistent_Level"))))
	{
		UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s step dedicated server in %s, waiting for the game map"), *Name, *World->GetMapName());
		return;
	}
	// Every scenario starts as a player who never used the tool (the settings file of the test mode)
	AreaActionsSettings::ResetForTest();
	Run = MakeUnique<FRun>();
	Run->Name = Name;
	Run->World = World;
	Run->Started = Run->Created = FPlatformTime::Seconds();
	Run->StartFrame = GFrameCounter;
	// MP_<name>: two game instances; in MP_Host<name> the host's own player acts and the client watches
	Run->bMp = Name.StartsWith(TEXT("MP_"));
	Run->bClient = bClient;
	Run->bDedicated = bDedicated;
		Run->bPeerActs = !Name.StartsWith(TEXT("MP_Host"));
	Run->Scenario = Name;
	if (Run->bMp && !Run->Scenario.RemoveFromStart(TEXT("MP_Host")))
	{
		Run->Scenario.RemoveFromStart(TEXT("MP_"));
	}
	UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST %s step scenario in %s, net mode %d%s"), *Name, *World->GetMapName(), static_cast<int32>(World->GetNetMode()),
		Run->bMp ? (bClient ? TEXT(", the client of two games") : bDedicated ? TEXT(", the dedicated server of two games") : TEXT(", the host of two games")) : TEXT(""));
	if (Run->bMp)
	{
		Run->StepTimeoutSec = 120.0;
		static FDelegateHandle PingHandle;
		if (!bClient && !PingHandle.IsValid())
		{
			PingHandle = UAreaActionsRCO::OnPing.AddStatic(&OnHostPing);
		}
	}
	// The dedicated server's own scenarios (ServerRestart) have no player to place; MP_Host<name> needs the host's own player
	if (bDedicated && (!Run->bMp || !Run->bPeerActs))
	{
		if (Run->bMp)
		{
			Run->Check(false, TEXT("MP_Host scenarios need a host with a player, not a dedicated server"));
			Finish(*Run);
			return;
		}
	}
	else
	{
		AddPlace(*Run);
	}
	if (!BuildScenario(*Run))
	{
		Run->Check(false, TEXT("unknown scenario"));
		Finish(*Run);
		return;
	}
	if (Run->bMp)
	{
		// AA-040 point 2: the windows and indicators exist only in the game of the player who acts
		Mark(*Run, ESide::Each);
			Run->Steps.Add([](FRun& Self)
		{
			const FString Seen = FString::Printf(TEXT("mod windows %d, tool indicators %d, action actors %d, holograms and preview actors %d"), Self.MaxWindows, Self.MaxIndicators,
				Self.MaxActions, Self.MaxGhosts);
			// A dedicated server has no player: after the client left nobody acted there either
			if (Self.Acts() && !Self.bDedicated)
			{
				// Flying and the tutorial use the menu alone (no area, so no indicators); the schematic opens nothing of the mod
				const bool bShowsNothing = Self.Scenario == TEXT("Schematic");
				Self.Check(bShowsNothing || Self.MaxIndicators > 0 || Self.MaxWindows > 0, FString::Printf(TEXT("this game's player acted: here at most %s"), *Seen));
			}
			else
			{
				Self.Check(Self.MaxWindows <= Self.OwnWindows && Self.MaxIndicators <= Self.OwnWindows && Self.MaxActions == 0 && Self.MaxGhosts == 0,
					FString::Printf(TEXT("the other game's player acted: here at most %s (want 0, windows and indicators at most %d)"), *Seen, Self.OwnWindows));
			}
			// AA-040 point 3: the players stand apart, so "next to the player" names one of them
			const APawn* Own = Self.GetLocalPlayer() ? Self.GetLocalPlayer()->GetPawn() : nullptr;
			const APawn* Theirs = Self.Peer.IsValid() ? Self.Peer->GetPawn() : nullptr;
			if (!Self.bClient && Own && Theirs)
			{
				const double Apart = FVector::Dist(Own->GetActorLocation(), Theirs->GetActorLocation());
				Self.Check(Apart >= 3000.0, FString::Printf(TEXT("the two players stand %.0f cm apart (at least 3000): host %s, client %s"), Apart,
					*Own->GetActorLocation().ToCompactString(), *Theirs->GetActorLocation().ToCompactString()));
			}
			return EStep::Next;
		});
		ApplySides(*Run);
	}
	WatchFramePhases();
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateStatic(&Tick));
}

#if !UE_SERVER
namespace
{
	// The game asks a server in its list for its state only while something listens to that server, as the Server Manager's window does.
	// A plain C++ listener (the server target has no client module to derive a UCLASS from); its object is the game instance, and it
	// ignores what it hears.
	class FJoinListener : public IFGServerStateListener
	{
	public:
		TWeakObjectPtr<UObject> Owner;
		virtual UObject* _getUObject() const override { return Owner.Get(); }
		virtual void NativeOnServerStateChanged(UFGServerObject*, EServerState) override {}
		virtual void NativeOnServerGameStateChanged(UFGServerObject*, const FServerGameState&) override {}
		virtual void NativeOnServerAPIStateChanged(UFGServerObject*, EFGServerAPIState) override {}
		virtual void NativeOnServerAuthenticationChanged(UFGServerObject*, const FServerAuthenticationToken&) override {}
		virtual void NativeOnServerRenamed(UFGServerObject*, const FString&) override {}
		virtual void NativeOnServerComplexStateChanged(UFGServerObject*, EServerComplexState) override {}
		virtual void NativeOnNewServerConsoleOutput(UFGServerObject*, const FString&) override {}
	};
	FJoinListener JoinListener;
}
#endif

void FAreaActionsTests::KeepFocusFromCommandLine()
{
#if !WITH_EDITOR
	FString Name;
	if (!FParse::Value(FCommandLine::Get(), TEXT("AATest="), Name) || IsRunningDedicatedServer())
	{
		return;
	}
	// AA-114: someone working on the computer during a run took the focus, and the game opened its pause menu over the scenario
	SUBSCRIBE_METHOD_VIRTUAL(UFGGameViewportClient::LostFocus, GetMutableDefault<UFGGameViewportClient>(), [](auto& Scope, UFGGameViewportClient* Self, FViewport* Viewport)
	{
		// AA-124: which window took the focus
		UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST focus lost: kept from the game in the test mode; focus now: %s"), *ForegroundWindowText());
		++FocusLossesKept;
		Scope.Cancel();
	});
	// Not Deactivated: SML cannot resolve its thunk on this class (an assert at start); FRun's Tick closes a pause menu it opens
#endif
}

void FAreaActionsTests::JoinFromCommandLine()
{
	// Like everything of the test mode, these arguments work only next to -AATest=<Scenario>
	if (FString Scenario; !FParse::Value(FCommandLine::Get(), TEXT("AATest="), Scenario))
	{
		return;
	}
	// -AATestLoad=<save>: a dedicated server starts in its lobby map, or in the session its settings name; the test loads its own save
	// once (a hard travel, as the server's API does), and the scenario starts only in that world
	FString LoadSave;
	if (IsRunningDedicatedServer() && FParse::Value(FCommandLine::Get(), TEXT("AATestLoad="), LoadSave))
	{
		bAwaitTestSave = true;
		FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([LoadSave, From = TWeakObjectPtr<UWorld>(), Keep = FString(), bIssued = false](float) mutable
		{
			if (!GEngine)
			{
				return true;
			}
			for (const FWorldContext& Context : GEngine->GetWorldContexts())
			{
				UWorld* World = Context.World();
				if (Context.WorldType != EWorldType::Game || !World || !World->HasBegunPlay())
				{
					continue;
				}
				if (!bIssued)
				{
					bIssued = true;
					From = World;
#if UE_SERVER
					// The load makes the test's session the one the server loads at its next start (its settings file); the session it
					// had is written back once the test's world is up. -AATestAutoLoadSession=<name> writes that name instead.
					if (const UFGServerSubsystem* Server = World->GetGameInstance() ? World->GetGameInstance()->GetSubsystem<UFGServerSubsystem>() : nullptr)
					{
						Keep = Server->GetAutoLoadSessionName();
					}
					FParse::Value(FCommandLine::Get(), TEXT("AATestAutoLoadSession="), Keep);
#endif
					UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST load: %s from %s"), *LoadSave, *World->GetMapName());
					bAwaitTestSave = false;
					UGameplayStatics::OpenLevel(World, FName(TEXT("/Game/FactoryGame/Map/GameLevel01/Persistent_Level")), true, FString::Printf(TEXT("?loadgame=%s%s"), *LoadSave, TestSessionOption));
					return true;
				}
				if (World == From.Get() || !World->GetMapName().Contains(TEXT("Persistent_Level")))
				{
					return true;
				}
#if UE_SERVER
				const UFGServerSubsystem* Settings = World->GetGameInstance() ? World->GetGameInstance()->GetSubsystem<UFGServerSubsystem>() : nullptr;
				if (Settings && !Keep.IsEmpty())
				{
					Settings->SetAutoLoadSessionName(Keep);
					UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST load: the server's auto-load session is %s again"), *Settings->GetAutoLoadSessionName());
				}
#endif
				return false;
			}
			return true;
		}), 2.f);
	}
#if !UE_SERVER
	FString Address;
	if (!FParse::Value(FCommandLine::Get(), TEXT("AATestJoin="), Address))
	{
		return;
	}
	FString Host = Address;
	FString PortText;
	int32 Port = 7777;
	if (Address.Split(TEXT(":"), &Host, &PortText))
	{
		LexFromString(Port, *PortText);
	}
	// What a player does in the Server Manager: the server is activated (its state is polled), the client logs in without a password,
	// then joins. One step every 5 s from the main menu, so a join under way is left alone; done once this game is in the server's world.
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([Host, Port, LastSec = 0.0, Activated = TWeakObjectPtr<UFGServerObject>()](float) mutable
	{
		if (!GEngine)
		{
			return true;
		}
		UWorld* Menu = nullptr;
		for (const FWorldContext& Context : GEngine->GetWorldContexts())
		{
			UWorld* World = Context.World();
			if (Context.WorldType != EWorldType::Game || !World || !World->HasBegunPlay())
			{
				continue;
			}
			// While joining, the menu world reports NM_Client too; its context holds the pending game
			if (World->GetNetMode() == NM_Client && !Context.PendingNetGame)
			{
				UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST join %s:%d: in the server's world %s"), *Host, Port, *World->GetMapName());
				return false;
			}
			Menu = World->GetNetMode() == NM_Standalone && !Context.PendingNetGame ? World : Menu;
		}
		const double Now = FPlatformTime::Seconds();
		if (!Menu || Now - LastSec < 5.0)
		{
			return true;
		}
		LastSec = Now;
		UFGServerManager* Manager = Menu->GetGameInstance() ? Menu->GetGameInstance()->GetSubsystem<UFGServerManager>() : nullptr;
		UFGServerObject* Server = Manager ? Manager->GetServerByHostname(Host, Port) : nullptr;
		if (!Server)
		{
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST join %s:%d is not in the game's Server Manager: add it there once and accept its certificate"), *Host, Port);
			return true;
		}
		const FString StateName = UEnum::GetValueAsString(Server->GetComplexState());
		if (Activated.Get() != Server)
		{
			Activated = Server;
			JoinListener.Owner = Menu->GetGameInstance();
			TScriptInterface<IFGServerStateListener> Listener;
			Listener.SetObject(Menu->GetGameInstance());
			Listener.SetInterface(&JoinListener);
			Server->RegisterStateListener(Listener);
			Server->OnServerActivated();
			UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST join %s:%d: server activated, state %s"), *Host, Port, *StateName);
			return true;
		}
		const EServerComplexState State = Server->GetComplexState();
		const TCHAR* Did = TEXT("waiting");
		if (State == EServerComplexState::GameRunning_Connected_Client || State == EServerComplexState::GameRunning_Connected_Admin)
		{
			Did = Server->Join() ? TEXT("joining") : TEXT("join refused");
		}
		else if (State == EServerComplexState::GameRunning_ConnectionFailed || State == EServerComplexState::NoGameRunning_ConnectionFailed)
		{
			Server->AttemptServerAPIConnection();
			Did = TEXT("connecting to the server API again");
		}
		else if (State == EServerComplexState::GameRunning_Connected_NonAuthenticated || State == EServerComplexState::GameRunning_NotConnected_CompatibleVersion)
		{
			Server->Authenticate(EPrivilegeLevel::Client, true);
			Did = TEXT("logging in as a client");
		}
		UE_LOG(LogAreaActionsCpp, Display, TEXT("AATEST join %s:%d: %s, server state %s"), *Host, Port, Did, *StateName);
		return true;
	}), 1.f);
#endif
}

#endif

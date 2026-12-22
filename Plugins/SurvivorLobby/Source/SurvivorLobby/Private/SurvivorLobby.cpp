#include "SurvivorLobby.h"
#include "Widgets/Layout/SBackgroundBlur.h"
#include "Modules/ModuleManager.h"
#include "UObject/Package.h"
#include "Animation/AnimSequence.h"
#include "Engine/Canvas.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/GameViewportClient.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/Input/SButton.h"
#include "OutpostChrome.h"
#include "Widgets/Input/SSearchBox.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/Layout/SConstraintCanvas.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Images/SImage.h"
#include "ImageUtils.h"
#include "Engine/Texture2D.h"
#include "UObject/StrongObjectPtr.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"
#include "Net/UnrealNetwork.h"
#include "Engine/LocalPlayer.h"
#include "Engine/NetConnection.h"
#include "Engine/EngineBaseTypes.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/NetDriver.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/PointLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "UObject/ConstructorHelpers.h"

THIRD_PARTY_INCLUDES_START
#pragma push_macro("ARRAY_COUNT")
#undef ARRAY_COUNT
#include "steam/steam_api.h"
#pragma pop_macro("ARRAY_COUNT")
THIRD_PARTY_INCLUDES_END

IMPLEMENT_MODULE(FDefaultModuleImpl, SurvivorLobby)

namespace
{
    struct FDestination { const TCHAR* Label; const TCHAR* Map; };
    constexpr FDestination Routes[] = {
        { TEXT("ARMORY"), TEXT("/Game/Survivor/Maps/Lvl_Armory") },
        { TEXT("BLACKPINE PARISH"), TEXT("/Game/Survivor/Maps/Lvl_BlackpineParish") },
        { TEXT("GREY ISLAND"), TEXT("/Game/IslandGraybox/Maps/Lvl_GrayBox") }
    };
    constexpr int32 Capacity = 3;
    const char* RoomTag = "SurvivorDemo.Squad.1";
    bool LocalTest() { return FParse::Param(FCommandLine::Get(), TEXT("SquadLoopback")); }
    bool IsHost() { return FParse::Param(FCommandLine::Get(), TEXT("SquadHost")); }
}

// The Steam subsystem pumps callbacks. Only a private lobby and the authenticated
// SteamSockets peer transport are used. No lobby search or arbitrary travel URL.
class FPrivateRoom
{
    USurvivorLobby& App;
    CSteamID Lobby;
    CSteamID ExpectedOwner, Joining;
    CCallback<FPrivateRoom,LobbyInvite_t> Incoming;
    CCallResult<FPrivateRoom, LobbyCreated_t> Created;
    CCallResult<FPrivateRoom, LobbyEnter_t> Entered;
    CCallback<FPrivateRoom, GameLobbyJoinRequested_t> Invited;

    bool Friend(CSteamID Id) const
    {
        return Id.IsValid() && SteamFriends() && SteamFriends()->HasFriend(Id, k_EFriendFlagImmediate);
    }

    void CreateDone(LobbyCreated_t* Result, bool Failed)
    {
        if (Failed || Result->m_eResult != k_EResultOK)
        {
            App.Message = TEXT("Steam could not create the squad");
            return;
        }
        Lobby = CSteamID(Result->m_ulSteamIDLobby);
        if (!SteamMatchmaking()->SetLobbyData(Lobby, "survivor", RoomTag))
        {
            Leave();
            App.Message = TEXT("Steam could not initialize the squad");
            return;
        }
        App.Message = TEXT("Private squad");
    }

    void Receive(LobbyInvite_t* Invite)
    {
        if(!SteamUtils() || Invite->m_ulGameID!=SteamUtils()->GetAppID()) return;
        Queue(CSteamID(Invite->m_ulSteamIDLobby),CSteamID(Invite->m_ulSteamIDUser));
    }
    void Queue(CSteamID Id,CSteamID Sender)
    {
        if(!Id.IsValid() || !Id.IsLobby() || Id==Lobby || Id==Joining || !Friend(Sender)) return;
        const FString Name=UTF8_TO_TCHAR(SteamFriends()->GetFriendPersonaName(Sender));
        App.Notify(TEXT("Steam invitation"),Name.IsEmpty()?FString(TEXT("Steam friend")):Name.Left(40),Id.ConvertToUint64(),Sender.ConvertToUint64());
    }
    void Accept(GameLobbyJoinRequested_t* Invite)
    {
        // An overlay acceptance may arrive in a mission. Only an idle guest may join immediately.
        const auto Id=Invite->m_steamIDLobby;
        const auto Sender=Invite->m_steamIDFriend;
        Queue(Id,Sender);
        if(!Hosting && App.AcceptAllowed())
            for(auto& N:App.Notes)
                if(N.Pending() && N.Lobby==Id.ConvertToUint64() && N.Sender==Sender.ConvertToUint64())
                {
                    App.AcceptInvite(N.Key);
                    return;
                }
    }

    void JoinDone(LobbyEnter_t* Result, bool Failed)
    {
        const CSteamID Target=Joining;
        Joining.Clear();
        const bool EnteredOK=!Failed && Result && Result->m_EChatRoomEnterResponse==k_EChatRoomEnterResponseSuccess;
        APlayerController* PC=App.GetGameInstance()->GetFirstLocalPlayerController();
        const bool Valid=EnteredOK && Target.IsValid() && Result->m_ulSteamIDLobby==Target.ConvertToUint64() &&
            SteamMatchmaking() && SteamMatchmaking()->GetLobbyOwner(Target)==ExpectedOwner && Friend(ExpectedOwner) &&
            SteamMatchmaking()->GetLobbyMemberLimit(Target)==Capacity &&
            FCStringAnsi::Strcmp(SteamMatchmaking()->GetLobbyData(Target,"survivor"),RoomTag)==0 &&
            PC && PC->IsA<ASquadController>() && !PC->GetWorld()->IsInSeamlessTravel() && !App.Locked;
        if(!Valid)
        {
            if(EnteredOK && SteamMatchmaking()) SteamMatchmaking()->LeaveLobby(CSteamID(Result->m_ulSteamIDLobby));
            App.Message=(!Failed && Result && Result->m_EChatRoomEnterResponse==k_EChatRoomEnterResponseFull)
                ?TEXT("Squad full"):TEXT("Invitation unavailable or incompatible");
            App.Notify(TEXT("Could not join"),App.Message);
            return;
        }
        if(Hosting)
        {
            Lock();
            if(Lobby.IsValid()) SteamMatchmaking()->LeaveLobby(Lobby);
            Hosting=false;
        }
        Lobby=Target;
        App.Message=TEXT("Connecting to squad...");
        if(App.SettingsVisible()) App.CloseSettings();
        PC->ClientTravel(FString::Printf(TEXT("steam.%llu:7777"),uint64(ExpectedOwner.ConvertToUint64())),TRAVEL_Absolute);
    }

public:
    bool Available()
    {
        return !Created.IsActive() && !Entered.IsActive() && !Joining.IsValid() && (Hosting || !Lobby.IsValid()) &&
            SteamUser() && SteamUser()->BLoggedOn() && SteamFriends() && SteamMatchmaking();
    }
    bool Join(uint64 Target,uint64 Sender)
    {
        CSteamID Id(Target), Owner(Sender);
        if(!Available() || !Id.IsValid() || !Id.IsLobby() || Id==Lobby || !Friend(Owner)) return false;
        const auto Call=SteamMatchmaking()->JoinLobby(Id);
        if(Call==k_uAPICallInvalid) return false;
        Joining=Id;
        ExpectedOwner=Owner;
        App.Message=TEXT("Joining squad...");
        Entered.Set(Call,this,&FPrivateRoom::JoinDone);
        return true;
    }
    bool Hosting=IsHost();
    explicit FPrivateRoom(USurvivorLobby& In) : App(In), Incoming(this,&FPrivateRoom::Receive), Invited(this, &FPrivateRoom::Accept)
    {
        if (Hosting)
        {
            App.Message = TEXT("Creating private squad...");
            Created.Set(SteamMatchmaking()->CreateLobby(k_ELobbyTypePrivate, Capacity), this, &FPrivateRoom::CreateDone);
        }
        else App.Message = TEXT("Waiting   /   Accept the host's Steam invite");
    }

    bool Connected() const { return Lobby.IsValid(); }

    void Lock()
    {
        if (Lobby.IsValid() && Hosting && SteamMatchmaking()) SteamMatchmaking()->SetLobbyJoinable(Lobby, false);
    }

    void Leave()
    {
        Entered.Cancel(); Joining.Clear();
        if (Lobby.IsValid() && SteamMatchmaking()) SteamMatchmaking()->LeaveLobby(Lobby);
        Lobby.Clear();
    }

    FString Status(bool& CanInvite) const
    {
        CanInvite = false;
        if (!SteamUser() || !SteamUser()->BLoggedOn() || !SteamUser()->GetSteamID().IsValid() ||
            !SteamFriends() || !SteamMatchmaking() || !SteamUtils())
            return TEXT("Steam offline   /   Sign in and restart the game");
        const FString Label = FString(TEXT("Steam signed in")) + TEXT("   /   ");
        if (App.Locked) return Label + App.Message;
        const FString Overlay = SteamUtils()->IsOverlayEnabled() ? TEXT("Overlay on") : TEXT("Overlay off");
        if (!Hosting) return Label + Overlay + TEXT("   /   ") + App.Message;
        if (!Lobby.IsValid()) return Label + App.Message;
        const auto* Driver = App.GetWorld()->GetNetDriver();
        if (App.GetWorld()->GetNetMode() != NM_ListenServer || !Driver ||
            Driver->GetClass()->GetFName() != FName(TEXT("SteamSocketsNetDriver")))
            return Label + TEXT("Steam transport inactive   /   Relaunch as Host");
        if (SteamMatchmaking()->GetLobbyOwner(Lobby) != SteamUser()->GetSteamID() ||
            SteamMatchmaking()->GetLobbyMemberLimit(Lobby) != Capacity)
            return Label + TEXT("Private lobby unavailable   /   Restart Host");
        if (SteamMatchmaking()->GetNumLobbyMembers(Lobby) >= Capacity) return Label + TEXT("Squad full");
        CanInvite = true;
        return Label + TEXT("Invites ready   /   ") + Overlay;
    }

    bool AlreadyHere(CSteamID FriendId) const
    {
        if (Lobby.IsValid())
            for (int32 I = 0; I < SteamMatchmaking()->GetNumLobbyMembers(Lobby); ++I)
                if (SteamMatchmaking()->GetLobbyMemberByIndex(Lobby, I) == FriendId) return true;
        return false;
    }

    FString SendInvite(CSteamID FriendId)
    {
        bool CanInvite = false;
        Status(CanInvite);
        if (!CanInvite || App.Locked) return TEXT("Invites unavailable. Check the squad status.");
        if (!Friend(FriendId) || SteamFriends()->GetFriendPersonaState(FriendId) == k_EPersonaStateOffline ||
            SteamFriends()->GetFriendPersonaState(FriendId)==k_EPersonaStateInvisible)
            return TEXT("Friend offline or unavailable. Refresh the list.");
        if (AlreadyHere(FriendId)) return TEXT("Already in your squad.");
        return SteamMatchmaking()->InviteUserToLobby(Lobby, FriendId)
            ? TEXT("Invite sent. Waiting for acceptance.") : TEXT("Invite failed. Check Steam and retry.");
    }

    bool Member(const FUniqueNetIdRepl& Id) const
    {
        if (!Hosting || !Lobby.IsValid() || !Id.IsValid() || Id.GetType() != FName("STEAM")) return false;
        for (int32 I = 0; I < SteamMatchmaking()->GetNumLobbyMembers(Lobby); ++I)
        {
            const auto Peer = SteamMatchmaking()->GetLobbyMemberByIndex(Lobby, I);
            if (Friend(Peer) && Id.ToString() == LexToString(uint64(Peer.ConvertToUint64()))) return true;
        }
        return false;
    }
};

// Values live only for this game instance. Never replicate or log invite identifiers.
void USurvivorLobby::Notify(FString Title,FString Detail,uint64 Lobby,uint64 Sender)
{
    if(Lobby && Notes.ContainsByPredicate([=](const FOutpostNote& N){return N.Lobby==Lobby;})) return;
    Notes.Insert(FOutpostNote{NextNote++,MoveTemp(Title),MoveTemp(Detail),FPlatformTime::Seconds(),false,Lobby,Sender},0);
    if(Notes.Num()>32) Notes.Pop();
    ++Revision;
}

int32 USurvivorLobby::PendingInvites() const
{
    int32 N=0;
    for(const auto& Note:Notes) if(Note.Pending()) ++N;
    return N;
}

int32 USurvivorLobby::Unread() const
{
    int32 N=0;
    for(const auto& Note:Notes) if(!Note.Pending() && !Note.Read) ++N;
    return N;
}

void USurvivorLobby::UpdateInbox(APlayerController* PC)
{
    const double Now=FPlatformTime::Seconds();
    for(auto& N:Notes)
    {
        if(!N.Pending() || Now-N.Created<300) continue;
        N.Sender=N.Lobby=0;
        N.Detail=TEXT("Invite expired. Ask for a new invitation.");
        ++Revision;
    }
    UWorld* W=PC?PC->GetWorld():nullptr;
    if(!W || W->IsInSeamlessTravel() || !W->GetGameState() || W==DepartingWorld.Get()) return;
    const int32 Count=W->GetGameState()->PlayerArray.Num();
    if(!Count) return;
    if(Observed.Get()!=W)
    {
        Observed=W;
        if(!PC->IsA<ASquadController>()) Notify(TEXT("Mission started"),MissionLabel());
        else if(PC->GetNetMode()==NM_Client) Notify(TEXT("Squad joined"),TEXT("You are connected to the host."));
    }
    else if(LastCount!=Count && (!Locked || !PC->IsA<ASquadController>()))
        Notify(Count>LastCount?TEXT("Player joined"):TEXT("Player left"),FString::Printf(TEXT("Squad   %d / 3"),Count));
    LastCount=Count;
}

bool USurvivorLobby::AcceptAllowed() const
{
    const UWorld* W=GetWorld();
    return Room && W && W!=DepartingWorld.Get() && !Locked && !W->IsInSeamlessTravel() &&
        Cast<ASquadController>(W->GetFirstPlayerController()) && W->GetNetMode()!=NM_Client && Room->Available();
}

void USurvivorLobby::AcceptInvite(int32 Key,bool ConfirmHost)
{
    if(!AcceptAllowed() || (!ConfirmHost && GetWorld()->GetNetMode()==NM_ListenServer)) return;
    for(auto& N:Notes)
    {
        if(N.Key!=Key || !N.Pending() || FPlatformTime::Seconds()-N.Created>=300) continue;
        const bool Joining=Room->Join(N.Lobby,N.Sender);
        N.Lobby=N.Sender=0;
        N.Detail=Joining?TEXT("Join requested."):TEXT("Invite no longer available.");
        ++Revision;
        return;
    }
}

bool USurvivorLobby::SquadConnected() const { return Room && Room->Connected(); }

bool USurvivorLobby::ShouldCreateSubsystem(UObject* Outer) const
{
    return !UE_BUILD_SHIPPING && FParse::Param(FCommandLine::Get(), TEXT("SurvivorLobby"));
}

void USurvivorLobby::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    FWorldDelegates::OnWorldTickStart.AddUObject(this, &USurvivorLobby::RestoreMissionInput);
    if (IsHost()) FWorldDelegates::OnWorldTickStart.AddUObject(this, &USurvivorLobby::UpdateGuestPoses);
    if (LocalTest())
    {
        Message = TEXT("Steam disabled   /   Local test only");
        FString BindAddress;
        if (!FParse::Value(FCommandLine::Get(), TEXT("MULTIHOME="), BindAddress) || BindAddress != TEXT("127.0.0.1"))
        {
            // A truncated MULTIHOME value otherwise falls back to all interfaces.
            GEngine->NetDriverDefinitions.RemoveAll([](const FNetDriverDefinition& Def) { return Def.DefName == NAME_GameNetDriver; });
            Message = TEXT("Invalid loopback address   /   Use StartSquad.cmd");
        }
    }
    else if (FModuleManager::Get().IsModuleLoaded("OnlineSubsystemSteam") && SteamUser() &&
        SteamUser()->BLoggedOn() && SteamUser()->GetSteamID().IsValid() && SteamUtils() && SteamUtils()->GetAppID() == 480 && SteamMatchmaking() && SteamFriends())
        Room = MakeShared<FPrivateRoom>(*this);
    else Message = TEXT("Steam unavailable   /   Check Steam login and restart");

    InitAudio();
    FGameModeEvents::OnGameModePreLoginEvent().AddWeakLambda(this, [this](AGameModeBase* Mode, const FUniqueNetIdRepl& Id, FString& Error)
    {
        if(!Mode || Mode->GetGameInstance()!=GetGameInstance()) return;
        if(!Locked && Mode->GetWorld()!=DepartingWorld.Get()) return;
        Error = TEXT("Squad already deployed");
    });
    GEngine->OnNetworkFailure().AddWeakLambda(this, [this](UWorld* World, UNetDriver*, ENetworkFailure::Type, const FString& Error)
    {
        if ((World && World != GetWorld()) || (Room && Room->Hosting)) return;
        DisconnectAudio();
        if (Room) Room->Leave();
        if(World && World==DepartingWorld.Get()) return;
        Locked=false;
        Message = Error.Contains(TEXT("Squad full")) ? TEXT("Squad full") : TEXT("Disconnected   /   Ask for another invite");
        Notify(TEXT("Squad connection"),Message);
    });
}

// A faster guest can send several moves in one host frame. Advance the visible
// walk on the listen server's frame clock, leaving movement and montages to CMC.
void USurvivorLobby::ReleasePoseClock(USkeletalMeshComponent* Mesh)
{
    if (!Mesh) return;
    Mesh->EnableExternalTickRateControl(false);
    Mesh->EnableExternalUpdate(false);
    Mesh->bOnlyAllowAutonomousTickPose = true;
}

// Seamless travel may detach the lobby HUD from its controller before EndPlay.
// Restore the shared viewport once, on the replacement local controller.
void USurvivorLobby::RestoreMissionInput(UWorld* World, ELevelTick, float)
{
    if (!World || World != GetWorld() || World==RestoredWorld.Get() || !World->HasBegunPlay()) return;
    auto* PC = World->GetFirstPlayerController();
    if (!PC || !PC->IsLocalController() || PC->IsA<ASquadController>() ||
        !PC->GetPawn() || !PC->GetPawn()->HasActorBegunPlay() || !World->GetGameViewport()) return;

    const FString Package = World->GetOutermost()->GetName();
    for (const auto& Route : Routes)
    {
        if (Package != Route.Map) continue;
        RestoredWorld=World;
        PC->SetShowMouseCursor(false);
        PC->SetInputMode(FInputModeGameOnly().SetConsumeCaptureMouseDown(false));
        return;
    }
}

void USurvivorLobby::UpdateGuestPoses(UWorld* World, ELevelTick Tick, float Delta)
{
    if (!Locked || World != GetWorld() || !World || World->GetNetMode() != NM_ListenServer) return;
    TArray<USkeletalMeshComponent*, TInlineAllocator<2>> Active;
    for (auto It = World->GetPlayerControllerIterator(); It; ++It)
    {
        auto* PC = It->Get();
        auto* C = PC && !PC->IsLocalController() ? PC->GetCharacter() : nullptr;
        auto* M = C ? C->GetMesh() : nullptr;
        if (!M || !M->GetAnimInstance() || !C->GetCharacterMovement() ||
            !C->GetCharacterMovement()->IsMovingOnGround() || C->IsPlayingRootMotion() ||
            M->IsSimulatingPhysics() || M->bPauseAnims || M->GetAnimInstance()->IsAnyMontagePlaying()) continue;
        if (!PresentationMeshes.Contains(M))
        {
            if (!M->bOnlyAllowAutonomousTickPose || M->IsUsingExternalTickRateControl()) continue;
            PresentationMeshes.Add(M);
            M->bOnlyAllowAutonomousTickPose = false;
            M->EnableExternalTickRateControl(true);
        }
        Active.Add(M);
        M->EnableExternalUpdate(true);
        M->SetExternalDeltaTime(Delta);
    }
    for (auto It = PresentationMeshes.CreateIterator(); It; ++It)
        if (!Active.Contains(It->Get()))
        {
            ReleasePoseClock(It->Get());
            It.RemoveCurrent();
        }
}

void USurvivorLobby::Deinitialize()
{
    StopAudio();
    FGameModeEvents::OnGameModePreLoginEvent().RemoveAll(this);
    GEngine->OnNetworkFailure().RemoveAll(this);
    FWorldDelegates::OnWorldTickStart.RemoveAll(this);
    for (auto Weak : PresentationMeshes) ReleasePoseClock(Weak.Get());
    PresentationMeshes.Reset();
    if (Room) Room->Leave();
    Room.Reset();
    Super::Deinitialize();
}

FString USurvivorLobby::StatusLine(bool& CanInvite) const
{
    CanInvite = false;
    return Room ? Room->Status(CanInvite) : Message;
}

bool USurvivorLobby::Admits(const FUniqueNetIdRepl& Id) const
{
    return LocalTest() || (Room && Room->Member(Id));
}

FString USurvivorLobby::MissionLabel() const
{
    const auto* World=GetWorld();
    if(!World) return {};
    const FString Package=World->GetOutermost()->GetName();
    for(const auto& Route:Routes)
        if(Package==Route.Map) return Route.Label;
    return World->GetMapName();
}

void USurvivorLobby::LeaveMission(APlayerController* PC)
{
    UWorld* World=GetWorld();
    if(!World || World==DepartingWorld.Get() || World->IsInSeamlessTravel() ||
        !IsValid(PC) || !PC->IsLocalController() || PC->GetWorld()!=World || PC->IsA<ASquadController>()) return;
    const bool Host=IsHost() && World->GetNetMode()==NM_ListenServer;
    DepartingWorld=World;
    DisconnectAudio();
    Endpoints.Reset();
    Locked=false;
    if(Room)
    {
        Room->Leave();
        // The old private lobby stays locked. A returning host creates a fresh one.
        if(Host) Room=MakeShared<FPrivateRoom>(*this);
        else Message=TEXT("Waiting   /   Accept a new Steam invite");
    }
    else if(LocalTest())
        Message=Host?TEXT("Steam disabled   /   Local test only"):TEXT("Left mission   /   Relaunch Local Guest to reconnect");
    // Absolute local travel detaches this client. Never use ServerTravel here:
    // a host must end the old session rather than carry its peers into the new room.
    UGameplayStatics::OpenLevel(World,TEXT("/Engine/Maps/Entry"),true,
        Host?TEXT("listen?game=/Script/SurvivorLobby.SquadMode"):TEXT("game=/Script/SurvivorLobby.SquadMode"));
}

void USurvivorLobby::LockSquad()
{
    Locked = true;
    if (Room) Room->Lock();
}

ASquadMode::ASquadMode()
{
    bUseSeamlessTravel = true;
    DefaultPawnClass = ASquadStandIn::StaticClass();
    GameStateClass = ASquadState::StaticClass();
    PlayerStateClass = ASquadPlayer::StaticClass();
    PlayerControllerClass = ASquadController::StaticClass();
    HUDClass = ASquadHUD::StaticClass();
}

void ASquadMode::InitGame(const FString& Map, const FString& Options, FString& Error)
{
    Super::InitGame(Map, Options, Error);
    for (int32 Y : {OutpostSeatY(0), OutpostSeatY(1), OutpostSeatY(2)})
        Starts.Add(GetWorld()->SpawnActor<APlayerStart>(FVector(0,Y,0), FRotator(0,90,0)));
}

void ASquadMode::PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& Id, FString& Error)
{
    Super::PreLogin(Options, Address, Id, Error);
    auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>();
    if (Seats.Num() >= Capacity) Error = TEXT("Squad full");
    else if (!App || !App->Admits(Id)) Error = TEXT("Steam invite required");
}

APlayerController* ASquadMode::Login(UPlayer* Player, ENetRole RemoteRoleValue, const FString& Portal,
    const FString& Options, const FUniqueNetIdRepl& Id, FString& Error)
{
    // PreLogin requests can overlap. Reserve during serialized Login, before PostLogin.
    if (auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>(); !App || App->Locked)
    {
        Error = TEXT("Squad unavailable");
        return nullptr;
    }
    if (Seats.Num() >= Capacity)
    {
        Error = TEXT("Squad full");
        return nullptr;
    }
    auto* PC = Super::Login(Player, RemoteRoleValue, Portal, Options, Id, Error);
    if (PC)
    {
        int32 Seat = 0;
        while (Seats.FindKey(Seat)) ++Seat;
        Seats.Add(PC, Seat);
        PC->StartSpot = Starts[Seat];
        PC->GetPlayerState<ASquadPlayer>()->Seat = Seat;
        UE_LOG(LogTemp, Display, TEXT("Squad admitted %d/3 (seat %d)"), Seats.Num(), Seat);
    }
    return PC;
}

AActor* ASquadMode::ChoosePlayerStart_Implementation(AController* Player)
{
    int32 Seat = Seats.FindRef(Player);
    if (!Seats.Contains(Player))
        while (Seats.FindKey(Seat)) ++Seat;
    return Starts.IsValidIndex(Seat) ? Starts[Seat].Get() : nullptr;
}

void ASquadMode::Logout(AController* Exiting)
{
    Seats.Remove(Exiting);
    UE_LOG(LogTemp, Display, TEXT("Squad now %d/3"), Seats.Num());
    Super::Logout(Exiting);
}

static bool CanStart(const AGameStateBase* State)
{
    if (!State || State->PlayerArray.IsEmpty() || State->PlayerArray.Num() > Capacity) return false;
    for (APlayerState* PS : State->PlayerArray)
    {
        auto* Member = Cast<ASquadPlayer>(PS);
        if (!Member || Member->Seat == INDEX_NONE || (State->PlayerArray.Num() > 1 && !Member->Ready)) return false;
    }
    return true;
}

bool USurvivorLobby::CanDeploy(APlayerController* PC) const
{
    return PC && IsHost() && PC->GetNetMode()==NM_ListenServer && PC->HasAuthority() &&
        !Locked && CanStart(PC->GetWorld()->GetGameState());
}

FString USurvivorLobby::DisplayName(APlayerState* Player) const
{
    if (!Player) return {};
    if (Room && SteamFriends() && Player->GetUniqueId().IsValid() && Player->GetUniqueId().GetType()==FName("STEAM"))
    {
        const CSteamID Id(FCString::Strtoui64(*Player->GetUniqueId().ToString(),nullptr,10));
        if (Id.IsValid())
        {
            const char* Name=SteamFriends()->GetFriendPersonaName(Id);
            if (Name && *Name && FCStringAnsi::Strcmp(Name,"[unknown]")!=0) return UTF8_TO_TCHAR(Name);
        }
    }
    return Player->GetPlayerName();
}

void ASquadMode::TryStart(APlayerController* PC)
{
    auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>();
    if (!App || App->Locked || !PC->IsLocalController() || GetNetMode() != NM_ListenServer ||
        !Seats.Contains(PC) || !CanStart(GameState) || Seats.Num() != GameState->PlayerArray.Num()) return;
    for (const auto& Pair : Seats)
        if (!Pair.Key.IsValid() || !Pair.Key->GetPawn()) return;

    const auto* State = Cast<ASquadState>(GameState);
    if (!State || uint8(State->Ballot) >= UE_ARRAY_COUNT(Routes)) return;
    const FString URL = FString(Routes[uint8(State->Ballot)].Map) + TEXT("?listen?game=/Game/Survivor/Interior/GameModes/BP_InteriorTestGameMode.BP_InteriorTestGameMode_C");
    if (GetWorld()->ServerTravel(URL, false))
    {
        App->LockSquad();
        App->Message = TEXT("Deploying...");
        UE_LOG(LogTemp, Display, TEXT("Squad deploying %d players"), Seats.Num());
    }
}

void ASquadPlayer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ASquadPlayer, Seat);
    DOREPLIFETIME(ASquadPlayer, Ready);
}

void ASquadState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ASquadState, Ballot);
}

void ASquadController::SelectDestination_Implementation(uint8 Index)
{
    auto* State = GetWorld()->GetGameState<ASquadState>();
    auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>();
    if (!State || !App || App->Locked || !IsLocalController() || GetNetMode()!=NM_ListenServer ||
        Index >= UE_ARRAY_COUNT(Routes) || Index == uint8(State->Ballot)) return;
    State->Ballot = ((State->Ballot + 256u) & ~255u) | Index;
    for (APlayerState* Member : State->PlayerArray)
        if (auto* PS = Cast<ASquadPlayer>(Member))
        {
            PS->Ready = false;
            PS->ForceNetUpdate();
        }
    State->ForceNetUpdate();
}

void ASquadController::SetSquadReady_Implementation(bool Value, uint32 Ballot)
{
    auto* PS = GetPlayerState<ASquadPlayer>();
    auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>();
    auto* State = GetWorld()->GetGameState<ASquadState>();
    if (PS && State && State->Ballot == Ballot && App && !App->Locked && GetPawn())
    {
        PS->Ready = Value;
        PS->ForceNetUpdate();
        UE_LOG(LogTemp, Display, TEXT("Squad seat %d ready %d, start enabled %d"), PS->Seat, int(Value), int(CanStart(GetWorld()->GetGameState())));
    }
}

void ASquadController::StartSquad_Implementation()
{
    if (auto* Mode = GetWorld()->GetAuthGameMode<ASquadMode>()) Mode->TryStart(this);
}

void ASquadController::PlayerTick(float Delta)
{
    Super::PlayerTick(Delta);
    if (!IsLocalController()) return;
    auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>();
    auto* PS = GetPlayerState<ASquadPlayer>();
    if (!App || App->Locked || App->SettingsVisible() || !PS) return;
    if (auto* LobbyHUD = Cast<ASquadHUD>(GetHUD()))
    {
        if (LobbyHUD->IsBrowsing() && WasInputKeyJustPressed(EKeys::Escape)) LobbyHUD->ToggleFriends();
        if (WasInputKeyJustPressed(EKeys::F9)) LobbyHUD->ToggleFriends();
        if (LobbyHUD->IsEditing()) return;
    }
    if (GetNetMode() == NM_Standalone) return;
    auto* State = GetWorld()->GetGameState<ASquadState>();
    if (!State) return;
    if (State->PlayerArray.Num() > 1 && WasInputKeyJustPressed(EKeys::R)) SetSquadReady(!PS->Ready, State->Ballot);
    if (HasAuthority() && WasInputKeyJustPressed(EKeys::Enter)) StartSquad();
}

ASquadStandIn::ASquadStandIn()
{
    bReplicates = true;
    bAlwaysRelevant = true;
    auto* Body = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Survivor"));
    SetRootComponent(Body);
    if (!FParse::Param(FCommandLine::Get(), TEXT("SurvivorLobby"))) return;
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> Mesh(TEXT("/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Suit(TEXT("/Game/Characters/UEFN_Mannequin/Materials/MI_UEFN_Mannequin_CMC"));
    Body->SetSkeletalMesh(Mesh.Object);
    Body->SetMaterial(0, Suit.Object);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ASquadStandIn::BeginPlay()
{
    Super::BeginPlay();
    auto* Idle = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Neutral_Stand_Idle_Loop.M_Neutral_Stand_Idle_Loop"));
    auto* Body=CastChecked<USkeletalMeshComponent>(RootComponent);
    Body->PlayAnimation(Idle,true);
    // Display the same base mesh and material as BP_InteriorSurvivor.
    // Equipment belongs to the mission pawn, not this idle stand-in.
}

void ASquadStandIn::CalcCamera(float, FMinimalViewInfo& View)
{
    View.Location = FVector(-413,0,125);
    View.Rotation = FRotator(-4,0,0);
    View.FOV = 65;
    View.AspectRatio=16.f/9.f;
    View.bConstrainAspectRatio=true;
    View.PostProcessBlendWeight = 1.f;
    auto& Post = View.PostProcessSettings;
    Post.bOverride_AutoExposureBias = true;
    Post.AutoExposureBias = -2.45f;
    Post.bOverride_VignetteIntensity = true;
    Post.VignetteIntensity = .66f;
}

// Only immediate friends from the running Steam client. IDs never leave memory.
class SOutpostBell final : public SLeafWidget
{
public:
    SLATE_BEGIN_ARGS(SOutpostBell) {} SLATE_END_ARGS()
    void Construct(const FArguments&) {}
    FVector2D ComputeDesiredSize(float) const override { return FVector2D(24,24); }
    int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& List,
        int32 Z,const FWidgetStyle&,bool) const override
    {
        using V=FVector2f;
        for(TArray<V> Points:{TArray<V>{{3,18},{6,13},{6,8},{8,5},{12,4},{16,5},{18,8},{18,13},{21,18},{3,18}},
            TArray<V>{{10,20},{12,22},{14,20}},TArray<V>{{12,2},{12,4}}})
            FSlateDrawElement::MakeLines(List,Z,G.ToPaintGeometry(),MoveTemp(Points),ESlateDrawEffect::None,FLinearColor::White,true,1.8f);
        return Z;
    }
};

class SSquadFriends final : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SSquadFriends) {}
    SLATE_END_ARGS()

    void Construct(const FArguments&, USurvivorLobby* In, ASquadController* Owner)
    {
        App = In;
        PC = Owner;
        const bool Host = IsHost() && Owner->HasAuthority() && Owner->GetNetMode() == NM_ListenServer;
        const auto White = FCoreStyle::Get().GetBrush("WhiteBrush");
        const FLinearColor Ivory(.94f,.87f,.77f), Muted(.54f,.51f,.47f);
        auto Root = SNew(SConstraintCanvas);
        auto LobbyBody=SNew(SConstraintCanvas);
        auto SettingsBody=SNew(SBox);
        auto ViewingSettings=[this](){return App.IsValid() && App->SettingsVisible() && !App->InboxVisible();};
        auto Place = [&Root,&LobbyBody](float X,float Y,float Width,float Height,TSharedRef<SWidget> Item)
        {
            const bool Header=Y<63;
            (Header?Root:LobbyBody)->AddSlot().Offset(FMargin(X,Header?Y:Y-63,Width,Height)).Alignment(FVector2D::ZeroVector)[ Item ];
        };
        auto Bar = [White](FLinearColor Color)
        {
            return SNew(SBorder).BorderImage(White).BorderBackgroundColor(Color).Padding(0);
        };
        auto Label = [](const TCHAR* Name,int Size,FLinearColor Color)
        {
            return SNew(STextBlock).Text(FText::FromString(Name)).ColorAndOpacity(Color)
                .Font(Outpost::Heading(Size));
        };
        const auto* Flat=&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder");
        auto Glass=[&](float Strength)
        {
            return SNew(SBackgroundBlur).BlurStrength(Strength).Padding(0)
                [Bar(FLinearColor(.002f,.003f,.004f,.69f))];
        };
        Place(0,0,1280,63,Glass(6));
        Place(0,62,1280,1,Bar(Rule));
        Place(38,12,180,42,Label(TEXT("L A Z A R U S"),23,Ivory));
        Place(211,13,48,40,Label(TEXT("//"),22,Red));
        Place(237,15,1,34,Bar(Rule));
        Place(345,15,1,34,Bar(Rule));
        auto Tab=[&](int X,const TCHAR* Name,bool Settings)
        {
            Place(X,7,101,47,SNew(SButton).ButtonStyle(Flat).HAlign(HAlign_Center).VAlign(VAlign_Center)
                .OnClicked_Lambda([this,SettingsBody,Settings](){
                    if(!App.IsValid())return FReply::Handled();
                    if(Settings && !App->SettingsVisible()) App->OpenSettings(SettingsBody);
                    if(!Settings && App->SettingsVisible()){App->CloseSettings();if(Open())Refresh();}
                    return FReply::Handled();
                })[Label(Name,17,Ivory)]);
            Place(X+14,52,73,2,SNew(SBox).Visibility_Lambda([ViewingSettings,Settings](){
                return ViewingSettings()==Settings?EVisibility::HitTestInvisible:EVisibility::Collapsed;
            })[Bar(Red)]);
        };
        Tab(241,TEXT("Lobby"),false);
        Tab(352,TEXT("Settings"),true);
        Place(782,8,170,46,SNew(SButton).ButtonStyle(Flat).HAlign(HAlign_Center).VAlign(VAlign_Center)
            .IsEnabled_Lambda([ViewingSettings](){return !ViewingSettings();})
            .OnClicked_Lambda([this](){if(App.IsValid())App->OpenInbox();return FReply::Handled();})
            [SNew(SHorizontalBox)
                +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SOutpostBell)]
                +SHorizontalBox::Slot().AutoWidth().Padding(8,0).VAlign(VAlign_Center)
                [SNew(STextBlock).Font(Outpost::Heading(14)).Text_Lambda([this](){
                    const int32 N=App.IsValid()?App->Unread():0;
                    return FText::FromString(N?FString::Printf(TEXT("Notifications  %d"),N):TEXT("Notifications"));
                })]]);
        Place(957,14,1,35,Bar(Rule));
        Place(966,8,121,46,SNew(SButton).ButtonStyle(Flat).HAlign(HAlign_Center).VAlign(VAlign_Center)
            .IsEnabled_Lambda([ViewingSettings](){return !ViewingSettings();})
            .OnClicked_Lambda([this](){if(App.IsValid())App->OpenInbox(true);return FReply::Handled();})
            [SNew(STextBlock).Font(Outpost::Heading(16)).Text_Lambda([this](){
                const int32 N=App.IsValid()?App->PendingInvites():0;
                return FText::FromString(N?FString::Printf(TEXT("Invites  %d"),N):TEXT("Invites"));
            })]);
        Place(1096,14,1,35,Bar(Rule));
        Place(1111,7,152,48,SNew(SButton).ButtonStyle(Flat).HAlign(HAlign_Center).VAlign(VAlign_Center)
            .IsEnabled_Lambda([ViewingSettings](){return !ViewingSettings();})
            .OnClicked_Lambda([this](){Toggle();return FReply::Handled();})[Label(TEXT("Friends    [F9]"),16,Ivory)]);
        Place(20,125,290,467,Glass(6));
        Place(40,140,234,30,Label(Host?TEXT("S E L E C T   L O C A T I O N"):TEXT("HOST'S LOCATION"),13,Ivory));
        Place(36,171,257,1,Bar(Rule));
        for (uint8 I = 0; I < UE_ARRAY_COUNT(Routes); ++I)
        {
            const FString Path = FPaths::ProjectPluginsDir()/TEXT("SurvivorLobby/Resources") /
                (FPaths::GetCleanFilename(Routes[I].Map) + TEXT(".png"));
            if (auto* Texture = FImageUtils::ImportFileAsTexture2D(Path))
            {
                Textures[I].Reset(Texture);
                Art[I].SetResourceObject(Texture);
                Art[I].DrawAs = ESlateBrushDrawType::Image;
                Art[I].ImageSize = FVector2D(512,288);
            }
            auto Selected = [this,I](){ auto* S=State(); return S && uint8(S->Ballot)==I; };
            Place(36,183+I*133,258,121,
                SNew(SButton).ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).ContentPadding(0).IsFocusable(false)
                .HAlign(HAlign_Fill).VAlign(VAlign_Fill)
                .Visibility(Host ? EVisibility::Visible : EVisibility::HitTestInvisible)
                .ButtonColorAndOpacity_Lambda([Selected,this](){return Selected() ? Red : Rule;})
                .OnClicked_Lambda([this,I,Host](){
                    if (Host && PC.IsValid()) PC->SelectDestination(I);
                    return FReply::Handled();
                })
                [
                    SNew(SBorder).BorderImage(White).Padding(2)
                    .BorderBackgroundColor_Lambda([this,Selected](){return Selected() ? Red : Rule;})
                    [
                        SNew(SOverlay)
                        + SOverlay::Slot()[ SNew(SScaleBox).Stretch(EStretch::ScaleToFill).Clipping(EWidgetClipping::ClipToBounds)[SNew(SImage).Image(&Art[I]).ColorAndOpacity_Lambda([Selected](){
                            return Selected() ? FLinearColor(.66f,.59f,.52f) : FLinearColor(.25f,.28f,.33f); }) ] ]
                        + SOverlay::Slot().VAlign(VAlign_Bottom)
                        [ SNew(SBorder).BorderImage(White).BorderBackgroundColor(FLinearColor(0,0,0,.74f)).Padding(9,5)
                            [ Label(Routes[I].Label,15,Ivory) ] ]
                        + SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Bottom)
                        [
                            SNew(SBorder).Padding(6,3).BorderImage(White).BorderBackgroundColor(Red)
                            .Visibility_Lambda([Selected](){return Selected()?EVisibility::Visible:EVisibility::Collapsed;})
                            [ SNew(SImage).Image(FCoreStyle::Get().GetBrush("Icons.Check")).DesiredSizeOverride(FVector2D(19,19)) ]
                        ]
                    ]
                ]);
        }

        Place(0,650,1280,70,Glass(5));
        Place(20,650,1240,1,Bar(Rule));
        Place(73,671,224,34,SNew(STextBlock).Font(Outpost::Heading(17)).ColorAndOpacity(Ivory)
            .Text_Lambda([this](){
                const TCHAR* Kind=LocalTest()?TEXT("Local"):TEXT("Private");
                return FText::FromString(FString::Printf(TEXT("%s    ·    %d/3"),Kind,State()?State()->PlayerArray.Num():0));
            }));
        Place(214,666,1,38,Bar(Rule));
        Place(238,664,580,22,SNew(STextBlock).Font(Outpost::Heading(13)).ColorAndOpacity(Ivory)
            .Text_Lambda([this,Host](){
                if (App.IsValid() && App->Locked) return FText::FromString(TEXT("Deploying..."));
                if (!State() || !PC.IsValid() || PC->GetNetMode()==NM_Standalone) return FText::FromString(TEXT("Waiting for a host"));
                if (Host && State()->PlayerArray.Num()==1) return FText::FromString(TEXT("Deploy solo or invite friends"));
                if (!CanStart(State())) return FText::FromString(TEXT("Every player must be ready"));
                return FText::FromString(Host ? TEXT("Squad ready") : TEXT("Waiting for host to deploy"));
            }));
        Place(238,686,548,24,SNew(STextBlock).ColorAndOpacity(Muted).OverflowPolicy(ETextOverflowPolicy::Ellipsis)
            .Font(FCoreStyle::GetDefaultFontStyle("Regular",10))
            .Text_Lambda([this](){bool Can=false;return App.IsValid()?FText::FromString(App->StatusLine(Can)):FText::GetEmpty();}));
        Place(898,664,155,43,SNew(SButton).ButtonStyle(Flat).HAlign(HAlign_Center).VAlign(VAlign_Center)
            .Visibility_Lambda([this](){return State() && State()->PlayerArray.Num()>1?EVisibility::Visible:EVisibility::Collapsed;})
            .IsEnabled_Lambda([this](){return Self() && PC->GetNetMode()!=NM_Standalone && App.IsValid() && !App->Locked;})
            .OnClicked_Lambda([this](){
                if(Self() && State())PC->SetSquadReady(!Self()->Ready,State()->Ballot);
                return FReply::Handled();
            })[SNew(STextBlock).Font(Outpost::Heading(17)).Text_Lambda([this](){
                return FText::FromString(Self() && Self()->Ready?TEXT("Unready"):TEXT("Ready"));
            })]);
        Place(1073,664,178,43,SNew(SButton).ButtonStyle(Flat).ContentPadding(0).HAlign(HAlign_Fill).VAlign(VAlign_Fill)
            .IsEnabled_Lambda([this](){return App.IsValid() && App->CanDeploy(PC.Get());})
            .OnClicked_Lambda([this,Host](){if(Host && PC.IsValid())PC->StartSquad();return FReply::Handled();})
            [SNew(SBorder).BorderImage(White).HAlign(HAlign_Center).VAlign(VAlign_Center)
                .BorderBackgroundColor_Lambda([this](){return App.IsValid() && App->CanDeploy(PC.Get())?
                    FLinearColor(.52f,.035f,.017f):FLinearColor(.053f,.042f,.042f);})[Label(TEXT("Deploy"),18,Ivory)]]);
        if(Host)
            for(int32 Seat:{1,2})
                Place(Seat==1?372:798,260,110,108,SNew(SButton).ButtonStyle(Flat).IsFocusable(false)
                    .Visibility_Lambda([this,Seat](){
                        bool Eligible=false;
                        if(App.IsValid()) App->StatusLine(Eligible);
                        if(!State() || !Eligible)return EVisibility::Collapsed;
                        for(APlayerState* P:State()->PlayerArray)
                            if(auto* M=Cast<ASquadPlayer>(P);M && M->Seat==Seat)return EVisibility::Collapsed;
                        return EVisibility::Visible;
                    })
                    .OnClicked_Lambda([this](){
                        if(!Open())Toggle();
                        OfflineTab=false;
                        Refresh();
                        FSlateApplication::Get().SetKeyboardFocus(Search);
                        return FReply::Handled();
                    }));
        auto GroupButton = [this](bool Offline)
        {
            auto Selected=TAttribute<bool>::CreateLambda([this,Offline](){return OfflineTab==Offline;});
            return SNew(Outpost::SEmber, Selected, Outpost::EFace::Tab).ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).HAlign(HAlign_Center).VAlign(VAlign_Center).ContentPadding(FMargin(1,8))
                .OnClicked_Lambda([this,Offline](){ OfflineTab = Offline; Refresh(); return FReply::Handled(); })
                [ SNew(STextBlock).Font(Outpost::Heading(12)).Text_Lambda([this,Offline](){
                    const int N=Totals[Offline?1:0];
                    const FString Title=Offline?TEXT("OFFLINE"):TEXT("ONLINE");
                    return FText::FromString(N<0?Title:Title+FString::Printf(TEXT(" (%d)"),N));
                }) ];
        };

        Place(963,98,301,520,SNew(SBox).Visibility_Lambda([this](){return Open()?EVisibility::HitTestInvisible:EVisibility::Collapsed;})[Glass(6)]);
        Place(963,98,301,520,
            SAssignNew(Panel,SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
            .BorderBackgroundColor(FLinearColor(0,0,0,.23f)).Padding(15)
            .Visibility(EVisibility::Visible)
            [
                SNew(SBox).WidthOverride(256)
                [
                    SNew(SVerticalBox)
                    + SVerticalBox::Slot().AutoHeight().Padding(0,0,0,10)
                    [
                        SNew(SHorizontalBox)
                        + SHorizontalBox::Slot().VAlign(VAlign_Center)
                        [ SNew(STextBlock).Text(FText::FromString(TEXT("STEAM FRIENDS"))).Font(Outpost::Heading(13)).ColorAndOpacity(Tint) ]
                        + SHorizontalBox::Slot().AutoWidth()
                        [ SNew(Outpost::SEmber, false, Outpost::EFace::Action).ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).HAlign(HAlign_Center).VAlign(VAlign_Center).ContentPadding(FMargin(6,4))
                          .OnClicked_Lambda([this](){ Refresh(); return FReply::Handled(); }) [Label(TEXT("REFRESH"),10,Ivory)] ]
                        + SHorizontalBox::Slot().AutoWidth().Padding(6,0,0,0)
                        [ SNew(Outpost::SEmber, false, Outpost::EFace::Action).ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).HAlign(HAlign_Center).VAlign(VAlign_Center).ContentPadding(FMargin(7,4))
                          .OnClicked_Lambda([this](){ Toggle(); return FReply::Handled(); }) [Label(TEXT("X"),10,Ivory)] ]
                    ]
                    + SVerticalBox::Slot().AutoHeight()
                    [
                        SAssignNew(Search,SSearchBox).HintText(FText::FromString(TEXT("Search friends")))
                        .OnTextChanged_Lambda([this](const FText& Value)
                        {
                            Filter = Value.ToString().TrimStartAndEnd();
                            if (Rows) Refresh();
                        })
                    ]
                    + SVerticalBox::Slot().AutoHeight().Padding(0,10)
                    [ SNew(SHorizontalBox)
                      + SHorizontalBox::Slot()[ GroupButton(false) ]
                      + SHorizontalBox::Slot()[ GroupButton(true) ] ]
                    + SVerticalBox::Slot().AutoHeight().Padding(0,0,0,8)
                    [ SAssignNew(Notice,STextBlock).AutoWrapText(true).ColorAndOpacity(Tint) ]
                    + SVerticalBox::Slot().FillHeight(1)
                    [ SNew(SBox)[ SAssignNew(Rows,SScrollBox) ] ]
                    + SVerticalBox::Slot().AutoHeight().Padding(0,8,0,0)
                    [
                        SNew(Outpost::SEmber, false, Outpost::EFace::Action).ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).HAlign(HAlign_Center).VAlign(VAlign_Center).ContentPadding(FMargin(8,7))
                        .IsEnabled_Lambda([this](){ return CanAddSteamFriend(); })
                        .ToolTipText(FText::FromString(TEXT("Open Steam to add a friend by friend code. Requires the Steam overlay.")))
                        .OnClicked_Lambda([this](){
                            if (CanAddSteamFriend())
                            {
                                SteamFriends()->ActivateGameOverlayToWebPage("https://steamcommunity.com/my/friends/add");
                                Notice->SetText(FText::FromString(TEXT("After your friend accepts on Steam, click Refresh.")));
                            }
                            return FReply::Handled();
                        })
                        [ Label(TEXT("+  ADD STEAM FRIEND"),11,Ivory) ]
                    ]
                ]
            ]);

        Root->AddSlot().Offset(FMargin(0,63,1280,657)).Alignment(FVector2D::ZeroVector)
        [
            SNew(SWidgetSwitcher).WidgetIndex_Lambda([ViewingSettings](){return ViewingSettings()?1:0;})
            +SWidgetSwitcher::Slot()[LobbyBody]
            +SWidgetSwitcher::Slot()[SettingsBody]
        ];
        ChildSlot
        [
            SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
            [ SNew(SBox).WidthOverride(1280).HeightOverride(720)[ Root ] ]
        ];
        Refresh();
    }

    bool Editing() const { return Search && (Search->HasKeyboardFocus() || Search->HasFocusedDescendants()); }
    bool Open() const { return App.IsValid() && !App->SettingsVisible() && Panel && Panel->GetVisibility() == EVisibility::Visible; }

    void Toggle()
    {
        if (Open())
        {
            Panel->SetVisibility(EVisibility::Collapsed);
            Rows->ClearChildren();
            FSlateApplication::Get().SetAllUserFocusToGameViewport();
        }
        else
        {
            Panel->SetVisibility(EVisibility::Visible);
            Refresh();
        }
    }

    FReply OnPreviewKeyDown(const FGeometry& Geometry, const FKeyEvent& Event) override
    {
        if (Open() && (Event.GetKey()==EKeys::Escape || Event.GetKey()==EKeys::F9))
        {
            Toggle();
            return FReply::Handled();
        }
        return SCompoundWidget::OnPreviewKeyDown(Geometry, Event);
    }

private:
    TWeakObjectPtr<USurvivorLobby> App;
    TSharedPtr<SBorder> Panel;
    TSharedPtr<SScrollBox> Rows;
    TSharedPtr<STextBlock> Notice;
    bool OfflineTab = false;
    int32 Totals[2]={-1,-1};
    FString Filter;
    TWeakObjectPtr<ASquadController> PC;
    TSharedPtr<SSearchBox> Search;
    TStrongObjectPtr<UTexture2D> Textures[3];
    FSlateBrush Art[3];
    const FLinearColor Red{.76f,.023f,.013f}, Rule{.18f,.125f,.088f}, Tint{.85f,.85f,.85f};
    ASquadState* State() const { return PC.IsValid() ? PC->GetWorld()->GetGameState<ASquadState>() : nullptr; }
    ASquadPlayer* Self() const { return PC.IsValid() ? PC->GetPlayerState<ASquadPlayer>() : nullptr; }

    bool CanAddSteamFriend() const
    {
        return !LocalTest() && App.IsValid() && App->Room && SteamUser() && SteamUser()->BLoggedOn()
            && SteamFriends() && SteamUtils() && SteamUtils()->IsOverlayEnabled();
    }

    void Refresh()
    {
        Rows->ClearChildren();
        Totals[0]=Totals[1]=-1;
        if (!App.IsValid() || !App->Room || !SteamUser() || !SteamUser()->BLoggedOn() || !SteamFriends())
        {
            Notice->SetText(FText::FromString(LocalTest() ? TEXT("Steam disabled. Use Steam Host or Guest to see friends.")
                : TEXT("Steam unavailable. Sign in to Steam and relaunch.")));
            return;
        }
        auto* Friends = SteamFriends();
        const int32 Count = Friends->GetFriendCount(k_EFriendFlagImmediate);
        if(Count>=0) Totals[0]=Totals[1]=0;
        if (Count <= 0)
        {
            Notice->SetText(FText::FromString(Count < 0 ? TEXT("Steam is connecting. Refresh shortly.")
                : TEXT("No Steam friends yet.")));
            return;
        }

        struct FRow { CSteamID Id; FString Name, Status; FLinearColor Color; bool Here; };
        TArray<FRow> Groups[2];
        int32 Loading = 0;
        for (int32 I = 0; I < Count; ++I)
        {
            const CSteamID Id = Friends->GetFriendByIndex(I, k_EFriendFlagImmediate);
            if (!Id.IsValid() || !Friends->HasFriend(Id, k_EFriendFlagImmediate)) continue;
            const auto StateCode=Friends->GetFriendPersonaState(Id);
            const bool Offline=StateCode==k_EPersonaStateOffline || StateCode==k_EPersonaStateInvisible;
            ++Totals[Offline ? 1 : 0];
            if (Friends->RequestUserInformation(Id, true)) { ++Loading; continue; }
            const FString Name = UTF8_TO_TCHAR(Friends->GetFriendPersonaName(Id));
            if (!Filter.IsEmpty() && !Name.Contains(Filter, ESearchCase::IgnoreCase)) continue;
            const bool Here=App->Room->AlreadyHere(Id);
            FriendGameInfo_t Game{};
            const bool InGame=!Offline && Friends->GetFriendGamePlayed(Id,&Game) && Game.m_gameID.IsValid();
            const bool Away=StateCode==k_EPersonaStateAway || StateCode==k_EPersonaStateSnooze;
            const bool Busy=StateCode==k_EPersonaStateBusy;
            const TCHAR* StatusText=Here?TEXT("In squad"):Offline?TEXT("Offline"):
                InGame && Game.m_steamIDLobby.IsValid()?TEXT("In lobby"):InGame?TEXT("In game"):
                Away?TEXT("Away"):Busy?TEXT("Busy"):TEXT("Online");
            const auto Dot=Offline?FLinearColor(.36f,.35f,.34f):
                (Away || Busy) && !InGame && !Here ? FLinearColor(.91f,.58f,.28f) : FLinearColor(.25f,.83f,.13f);
            Groups[Offline ? 1 : 0].Add({Id,Name,StatusText,Dot,Here});
        }
        bool CanInvite = false;
        const FString Status = App->StatusLine(CanInvite);
        FString Hint = CanInvite ? TEXT("Choose an online friend to invite.") :
            App->Room->Hosting ? Status : TEXT("Only the host can invite friends.");
        if (OfflineTab) Hint = TEXT("Offline friends cannot be invited.");
        if (Groups[OfflineTab ? 1 : 0].IsEmpty()) Hint = !Filter.IsEmpty() ? TEXT("No matching friends.") :
            OfflineTab ? TEXT("No offline friends.") : TEXT("No friends online right now.");
        if (Loading) Hint = TEXT("Loading Steam names. Refresh shortly.");
        Notice->SetText(FText::FromString(Hint));
        const int32 Group = OfflineTab ? 1 : 0;
        {
            auto& Items = Groups[Group];
            Items.Sort([](const FRow& A, const FRow& B){ return A.Name.Compare(B.Name, ESearchCase::IgnoreCase) < 0; });
            for(const FRow& Row:Items)
            {
                Rows->AddSlot().Padding(0,3)
                [
                    SNew(SHorizontalBox)
                    + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(Outpost::SAvatar,Row.Color)]
                    + SHorizontalBox::Slot().Padding(6,0).VAlign(VAlign_Center)
                    [ SNew(SVerticalBox)
                        + SVerticalBox::Slot().AutoHeight()
                        [ SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",11))
                            .Text(FText::FromString(Row.Name)).OverflowPolicy(ETextOverflowPolicy::Ellipsis) ]
                        + SVerticalBox::Slot().AutoHeight()
                        [ SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Regular",10))
                            .ColorAndOpacity(Row.Color).Text(FText::FromString(Row.Status)) ] ]
                    + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
                    [
                        SNew(Outpost::SEmber, true, Outpost::EFace::Action).ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).HAlign(HAlign_Center).VAlign(VAlign_Center)
                        .ContentPadding(FMargin(10,5))
                        .Visibility(Group || Row.Here || !App->Room->Hosting?EVisibility::Collapsed:EVisibility::Visible)
                        .IsEnabled_Lambda([this,Id=Row.Id](){
                            if(!App.IsValid() || !App->Room || !SteamFriends() || App->Locked) return false;
                            bool Available=false;
                            App->StatusLine(Available);
                            const auto Code=SteamFriends()->GetFriendPersonaState(Id);
                            return Available && !App->Room->AlreadyHere(Id) && Code!=k_EPersonaStateOffline && Code!=k_EPersonaStateInvisible;
                        })
                        .OnClicked_Lambda([this, Id = Row.Id]()
                        {
                            if (App.IsValid() && App->Room)
                                {
                                    const FString Result=App->Room->SendInvite(Id);
                                    Notice->SetText(FText::FromString(Result));
                                    App->Notify(TEXT("Squad invite"),Result);
                                }
                            return FReply::Handled();
                        })
                        [ SNew(STextBlock).Font(Outpost::Heading(11)).Text(FText::FromString(TEXT("INVITE"))) ]
                    ]
                ];
            }
        }
    }
};

bool ASquadHUD::IsBrowsing() const { return Friends && Friends->Open(); }
bool ASquadHUD::IsEditing() const { return Friends && Friends->Editing(); }
void ASquadHUD::ToggleFriends() { if (Friends) Friends->Toggle(); }

void ASquadHUD::EndPlay(const EEndPlayReason::Type Reason)
{
    if (Friends)
    {
        if (auto* View = GetWorld()->GetGameViewport()) View->RemoveViewportWidgetContent(Friends.ToSharedRef());
        Friends.Reset();
        if (IsValid(PlayerOwner))
        {
            PlayerOwner->SetShowMouseCursor(false);
            PlayerOwner->SetInputMode(FInputModeGameOnly());
        }
    }
    Super::EndPlay(Reason);
}


void ASquadHUD::BeginPlay()
{
    Super::BeginPlay();
    if (auto* View = GetWorld()->GetGameViewport())
    {
        Friends = SNew(SSquadFriends, GetGameInstance()->GetSubsystem<USurvivorLobby>(), CastChecked<ASquadController>(PlayerOwner));
        View->AddViewportWidgetContent(Friends.ToSharedRef(), 200);
        PlayerOwner->SetShowMouseCursor(true);
        PlayerOwner->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
    }
    auto* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    auto* Slate = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Survivor/Maps/ArmoryMaterials/MI_ArmorySlate.MI_ArmorySlate"));
    auto* Stone = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Survivor/Maps/BlackpineMaterials/M_ParishChurchMasonry.M_ParishChurchMasonry"));

    auto Block = [this, Cube, Slate](FVector Pos, FVector Scale, UMaterialInterface* Material = nullptr)
    {
        auto* Wall = GetWorld()->SpawnActor<AStaticMeshActor>(Pos, FRotator::ZeroRotator);
        auto* Mesh = Wall->GetStaticMeshComponent();
        Mesh->SetMobility(EComponentMobility::Movable);
        Mesh->SetStaticMesh(Cube);
        if (Material || Slate) Mesh->SetMaterial(0, Material ? Material : Slate);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetWorldScale3D(Scale);
    };
    Block({300,0,-10},{28,30,.2});
    // Low graveyard wall, iron railings and two distant stone crosses.
    for (double Sign : {-1.,1.})
    {
        Block({535,Sign*395,23},{.35,6.15,.46}, Stone);
        for (int I = 0; I < 5; ++I)
            Block({535,Sign*(98+I*145),65},{.47,.4,1.3}, Stone);
        Block({535,Sign*395,100},{.05,6.15,.045});
        for (int I = 0; I < 35; ++I)
            Block({535,Sign*(103+I*17),80},{.027,.027,.66});
        Block({412,Sign*337,58},{.21,.19,1.16},Stone);
        Block({412,Sign*337,89},{.2,.68,.16},Stone);
    }
    // Dress only the local staging view. Use visual bounds so offset pivots
    // on the original street props don't put them through the floor.
    auto StreetProp = [this, Slate](const FString& Name, FVector Base, float Height, float Yaw)
    {
        const FString Path = (Name.StartsWith(TEXT("SM_pine")) ?
            TEXT("/Game/Coast_Dunes_Environment_Set/Foliage/Meshes/") :
            TEXT("/Game/Fab/ResidentHorrorV1/Demo/Meshes/")) + Name + TEXT(".") + Name;
        auto* Asset = LoadObject<UStaticMesh>(nullptr, *Path);
        if (!Asset) return;
        const auto Bounds = Asset->GetBounds();
        const double Scale = Height / FMath::Max(1.,2. * Bounds.BoxExtent.Z);
        const FRotator Rot(0,Yaw,0);
        const FVector Pos = Base + FVector(0,0,Height*.5) - Rot.RotateVector(Bounds.Origin*Scale);
        auto* Mesh = GetWorld()->SpawnActor<AStaticMeshActor>(Pos,Rot)->GetStaticMeshComponent();
        Mesh->SetMobility(EComponentMobility::Movable);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetStaticMesh(Asset);
        // The demo meshes ship with prototype grid paint.
        if (Slate)
            for (int32 I = 0; I < Mesh->GetNumMaterials(); ++I)
                if (GetNameSafe(Mesh->GetMaterial(I)).Contains(TEXT("Grid"))) Mesh->SetMaterial(I, Slate);
        Mesh->SetWorldScale3D(FVector(Scale));
    };
    for(int I=-9;I<=9;++I)
        Block({515,I*10.,93},{.025,.025,1.85});
    Block({515,0,162},{.04,1.88,.05});
    Block({515,0,57},{.04,1.88,.05});
    FRandomStream Forest(318);
    for (int I=0; I<24; ++I)
        StreetProp(I%2 ? TEXT("SM_pine_beach_01_A") : TEXT("SM_pine_beach_03_A"),
            {Forest.FRandRange(710,1480), (I%12-5.5)*193 + Forest.FRandRange(-60,60),-22},
            Forest.FRandRange(540,1070), Forest.FRandRange(0,360));
    StreetProp(TEXT("SM_Street_Light_A_01"), {155,251,0}, 256, 180);
    auto* Fog = GetWorld()->SpawnActor<AExponentialHeightFog>()->GetComponent();
    Fog->SetMobility(EComponentMobility::Movable);
    Fog->SetFogDensity(.41f);
    Fog->SetStartDistance(530.f);
    Fog->SetFogInscatteringColor(FLinearColor(.028f,.065f,.091f));
    auto Lamp = [this](FVector Pos, FLinearColor Color, float Intensity)
    {
        auto* Light = GetWorld()->SpawnActor<APointLight>(Pos, FRotator::ZeroRotator)->GetLightComponent();
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetLightColor(Color);
        Light->SetIntensity(Intensity);
        return Light;
    };
    Lamp({-175,-215,224},{.36f,.62f,.9f},4020);
    Lamp({-132,95,205},{1,.75f,.56f},2780);
    Lamp({98,0,189},{.35f,.63f,1},2700);
    Lamp({352,-125,140},{.43f,.64f,.78f},850);
    Practical = Lamp({149,164,225},{1,.39f,.125f},950);
    if (auto* Glow = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Survivor/Items/Throwables/Molotov/M_WickGlow.M_WickGlow")))
        Block({155,164,236},{.095,.16,.028},Glow);
}

void ASquadHUD::DrawHUD()
{
    if (Practical.IsValid())
    {
        // Local sodium lamp sputter. The moonlight and exposure stay steady.
        const float T = GetWorld()->GetTimeSeconds();
        const float Pulse = FMath::Max(0.f, FMath::PerlinNoise1D(T*1.35f));
        Practical->SetIntensity(950.f * (1.f - Pulse*(.42f+.22f*FMath::Sin(T*32.f))));
    }
    Super::DrawHUD();
}

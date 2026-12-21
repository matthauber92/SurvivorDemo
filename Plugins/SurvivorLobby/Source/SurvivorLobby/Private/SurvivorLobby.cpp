#include "SurvivorLobby.h"
#include "Animation/AnimSequence.h"
#include "Engine/Canvas.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "Engine/StaticMesh.h"
#include "Engine/GameViewportClient.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SSearchBox.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SDPIScaler.h"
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
    CSteamID ExpectedOwner;
    CCallResult<FPrivateRoom, LobbyCreated_t> Created;
    CCallResult<FPrivateRoom, LobbyEnter_t> Entered;
    CCallback<FPrivateRoom, GameLobbyJoinRequested_t> Invited;

    bool Friend(CSteamID Id) const
    {
        return Id.IsValid() && SteamFriends()->HasFriend(Id, k_EFriendFlagImmediate);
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

    void Accept(GameLobbyJoinRequested_t* Invite)
    {
        if (IsHost() || Lobby.IsValid() || Entered.IsActive() || !Friend(Invite->m_steamIDFriend)) return;
        ExpectedOwner = Invite->m_steamIDFriend;
        App.Message = TEXT("Joining squad...");
        Entered.Set(SteamMatchmaking()->JoinLobby(Invite->m_steamIDLobby), this, &FPrivateRoom::JoinDone);
    }

    void JoinDone(LobbyEnter_t* Result, bool Failed)
    {
        if (Failed || Result->m_EChatRoomEnterResponse != k_EChatRoomEnterResponseSuccess)
        {
            App.Message = !Failed && Result->m_EChatRoomEnterResponse == k_EChatRoomEnterResponseFull
                ? TEXT("Squad full") : TEXT("Invite unavailable");
            return;
        }
        Lobby = CSteamID(Result->m_ulSteamIDLobby);
        const CSteamID Owner = SteamMatchmaking()->GetLobbyOwner(Lobby);
        APlayerController* PC = App.GetGameInstance()->GetFirstLocalPlayerController();
        if (!PC || Owner != ExpectedOwner || !Friend(Owner) ||
            FCStringAnsi::Strcmp(SteamMatchmaking()->GetLobbyData(Lobby, "survivor"), RoomTag) != 0)
        {
            Leave();
            App.Message = TEXT("Invalid squad invite");
            return;
        }
        App.Message = TEXT("Joined squad");
        PC->ClientTravel(FString::Printf(TEXT("steam.%llu:7777"), uint64(Owner.ConvertToUint64())), TRAVEL_Absolute);
    }

public:
    explicit FPrivateRoom(USurvivorLobby& In) : App(In), Invited(this, &FPrivateRoom::Accept)
    {
        if (IsHost())
        {
            App.Message = TEXT("Creating private squad...");
            Created.Set(SteamMatchmaking()->CreateLobby(k_ELobbyTypePrivate, Capacity), this, &FPrivateRoom::CreateDone);
        }
        else App.Message = TEXT("Waiting   /   Accept the host's Steam invite");
    }

    void Lock()
    {
        if (Lobby.IsValid() && IsHost()) SteamMatchmaking()->SetLobbyJoinable(Lobby, false);
    }

    void Leave()
    {
        if (Lobby.IsValid() && SteamMatchmaking()) SteamMatchmaking()->LeaveLobby(Lobby);
        Lobby.Clear();
    }

    FString Status(bool& CanInvite) const
    {
        CanInvite = false;
        if (!SteamUser() || !SteamUser()->BLoggedOn() || !SteamUser()->GetSteamID().IsValid() ||
            !SteamFriends() || !SteamMatchmaking() || !SteamUtils())
            return TEXT("Steam offline   /   Sign in and restart the game");
        const FString Label = FString(TEXT("Steam: ")) + FString(UTF8_TO_TCHAR(SteamFriends()->GetPersonaName())).Left(28) + TEXT("   /   ");
        if (App.Locked) return Label + App.Message;
        const FString Overlay = SteamUtils()->IsOverlayEnabled() ? TEXT("Overlay on") : TEXT("Overlay off");
        if (!IsHost()) return Label + Overlay + TEXT("   /   ") + App.Message;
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
        if (!Friend(FriendId) || SteamFriends()->GetFriendPersonaState(FriendId) == k_EPersonaStateOffline)
            return TEXT("Friend offline or unavailable. Refresh the list.");
        if (AlreadyHere(FriendId)) return TEXT("Already in your squad.");
        return SteamMatchmaking()->InviteUserToLobby(Lobby, FriendId)
            ? TEXT("Invite sent. Waiting for acceptance.") : TEXT("Invite failed. Check Steam and retry.");
    }

    bool Member(const FUniqueNetIdRepl& Id) const
    {
        if (!IsHost() || !Lobby.IsValid() || !Id.IsValid() || Id.GetType() != FName("STEAM")) return false;
        for (int32 I = 0; I < SteamMatchmaking()->GetNumLobbyMembers(Lobby); ++I)
        {
            const auto Peer = SteamMatchmaking()->GetLobbyMemberByIndex(Lobby, I);
            if (Friend(Peer) && Id.ToString() == LexToString(uint64(Peer.ConvertToUint64()))) return true;
        }
        return false;
    }
};

bool USurvivorLobby::ShouldCreateSubsystem(UObject* Outer) const
{
    return !UE_BUILD_SHIPPING && FParse::Param(FCommandLine::Get(), TEXT("SurvivorLobby"));
}

void USurvivorLobby::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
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

    FGameModeEvents::OnGameModePreLoginEvent().AddWeakLambda(this, [this](AGameModeBase* Mode, const FUniqueNetIdRepl& Id, FString& Error)
    {
        if (!Locked || !Mode || Mode->GetGameInstance() != GetGameInstance()) return;
        Error = TEXT("Squad already deployed");
    });
    GEngine->OnNetworkFailure().AddWeakLambda(this, [this](UWorld* World, UNetDriver*, ENetworkFailure::Type, const FString& Error)
    {
        if ((World && World != GetWorld()) || IsHost()) return;
        if (Room) Room->Leave();
        Message = Error.Contains(TEXT("Squad full")) ? TEXT("Squad full") : TEXT("Disconnected   /   Ask for another invite");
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

void USurvivorLobby::LockSquad()
{
    Locked = true;
    if (Room) Room->Lock();
}

ASquadMode::ASquadMode()
{
    bUseSeamlessTravel = true;
    DefaultPawnClass = ASquadStandIn::StaticClass();
    PlayerStateClass = ASquadPlayer::StaticClass();
    PlayerControllerClass = ASquadController::StaticClass();
    HUDClass = ASquadHUD::StaticClass();
}

void ASquadMode::InitGame(const FString& Map, const FString& Options, FString& Error)
{
    Super::InitGame(Map, Options, Error);
    for (int32 Y : {0, -144, 144})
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
    if (!State || State->PlayerArray.Num() < 2 || State->PlayerArray.Num() > Capacity) return false;
    for (APlayerState* PS : State->PlayerArray)
    {
        auto* Member = Cast<ASquadPlayer>(PS);
        if (!Member || !Member->Ready || Member->Seat == INDEX_NONE) return false;
    }
    return true;
}

void ASquadMode::TryStart(APlayerController* PC)
{
    auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>();
    if (!App || App->Locked || !PC->IsLocalController() || GetNetMode() != NM_ListenServer ||
        !Seats.Contains(PC) || !CanStart(GameState) || Seats.Num() != GameState->PlayerArray.Num()) return;
    for (const auto& Pair : Seats)
        if (!Pair.Key.IsValid() || !Pair.Key->GetPawn()) return;

    const FString URL = TEXT("/Game/IslandGraybox/Maps/Lvl_GrayBox?listen?game=/Game/Survivor/Interior/GameModes/BP_InteriorTestGameMode.BP_InteriorTestGameMode_C");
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

void ASquadController::SetSquadReady_Implementation(bool Value)
{
    auto* PS = GetPlayerState<ASquadPlayer>();
    auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>();
    if (PS && App && !App->Locked && GetPawn())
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
    if (!App || App->Locked || !PS) return;
    if (auto* LobbyHUD = Cast<ASquadHUD>(GetHUD()))
    {
        if (LobbyHUD->IsBrowsing() && WasInputKeyJustPressed(EKeys::Escape)) LobbyHUD->ToggleFriends();
        if (WasInputKeyJustPressed(EKeys::F9)) LobbyHUD->ToggleFriends();
        if (LobbyHUD->IsBrowsing()) return;
    }
    if (GetNetMode() == NM_Standalone) return;
    if (WasInputKeyJustPressed(EKeys::R)) SetSquadReady(!PS->Ready);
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
    CastChecked<USkeletalMeshComponent>(RootComponent)->PlayAnimation(Idle, true);
}

void ASquadStandIn::CalcCamera(float, FMinimalViewInfo& View)
{
    View.Location = FVector(-430,0,125);
    View.Rotation = FRotator(-4,0,0);
    View.FOV = 65;
}

// Only immediate friends from the running Steam client. IDs never leave memory.

class SSquadFriends final : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SSquadFriends) {}
    SLATE_END_ARGS()

    void Construct(const FArguments&, USurvivorLobby* In)
    {
        App = In;
        auto Tab = [this](const TCHAR* Title, bool Social)
        {
            return SNew(SButton).IsFocusable(false).ContentPadding(FMargin(20,10))
                .ButtonColorAndOpacity_Lambda([this,Social]()
                {
                    return Open() == Social ? FLinearColor(.055f,.38f,.36f) : FLinearColor(.025f,.055f,.075f);
                })
                .OnClicked_Lambda([this,Social]()
                {
                    if (Open() != Social) Toggle();
                    else if (Social) Refresh();
                    return FReply::Handled();
                })
                [ SNew(STextBlock).Text(FText::FromString(Title)).ColorAndOpacity(FLinearColor::White) ];
        };
        ChildSlot
        [
            SNew(SDPIScaler).DPIScale(1.4f)
            [
            SNew(SBox).HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(12)
            [
                SNew(SVerticalBox)
                + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)
                [
                    SNew(SHorizontalBox)
                    + SHorizontalBox::Slot().AutoWidth()[ Tab(TEXT("PLAY"), false) ]
                    + SHorizontalBox::Slot().AutoWidth().Padding(4,0,0,0)[ Tab(TEXT("FRIENDS    F9"), true) ]
                ]
                + SVerticalBox::Slot().AutoHeight().Padding(0,6)
                [
                    SAssignNew(Panel,SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                    .BorderBackgroundColor(FLinearColor(.009f,.019f,.028f,.99f)).Padding(16)
                    .Visibility(EVisibility::Collapsed)
                    [
                        SNew(SBox).WidthOverride(360).MaxDesiredHeight(435)
                        [
                            SNew(SVerticalBox)
                            + SVerticalBox::Slot().AutoHeight().Padding(0,0,0,10)
                            [
                                SNew(SHorizontalBox)
                                + SHorizontalBox::Slot().VAlign(VAlign_Center)
                                [ SNew(STextBlock).Text(FText::FromString(TEXT("STEAM FRIENDS"))).ColorAndOpacity(Tint) ]
                                + SHorizontalBox::Slot().AutoWidth()
                                [ SNew(SButton).Text(FText::FromString(TEXT("Refresh")))
                                  .OnClicked_Lambda([this](){ Refresh(); return FReply::Handled(); }) ]
                                + SHorizontalBox::Slot().AutoWidth().Padding(6,0,0,0)
                                [ SNew(SButton).Text(FText::FromString(TEXT("Close  Esc")))
                                  .OnClicked_Lambda([this](){ Toggle(); return FReply::Handled(); }) ]
                            ]
                            + SVerticalBox::Slot().AutoHeight()
                            [
                                SNew(SSearchBox).HintText(FText::FromString(TEXT("Filter friends by name")))
                                .OnTextChanged_Lambda([this](const FText& Value)
                                {
                                    Filter = Value.ToString().TrimStartAndEnd();
                                    if (Rows) Refresh();
                                })
                            ]
                            + SVerticalBox::Slot().AutoHeight().Padding(0,10)
                            [ SAssignNew(Notice,STextBlock).AutoWrapText(true).ColorAndOpacity(Tint) ]
                            + SVerticalBox::Slot().FillHeight(1)
                            [ SNew(SBox).HeightOverride(290)[ SAssignNew(Rows,SScrollBox) ] ]
                        ]
                    ]
                ]
            ]
            ]
        ];
    }

    bool Open() const { return Panel && Panel->GetVisibility() == EVisibility::Visible; }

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
    FString Filter;
    const FLinearColor Tint{.34f,.91f,.84f};

    void Refresh()
    {
        Rows->ClearChildren();
        if (!App.IsValid() || !App->Room || !SteamUser() || !SteamUser()->BLoggedOn() || !SteamFriends())
        {
            Notice->SetText(FText::FromString(LocalTest() ? TEXT("Steam disabled. Launch H or G for Steam friends.")
                : TEXT("Steam unavailable. Sign in to Steam and relaunch.")));
            return;
        }
        auto* Friends = SteamFriends();
        const int32 Count = Friends->GetFriendCount(k_EFriendFlagImmediate);
        if (Count <= 0)
        {
            Notice->SetText(FText::FromString(Count < 0 ? TEXT("Steam is connecting. Refresh shortly.")
                : TEXT("No Steam friends returned. Check Steam Friends and refresh.")));
            return;
        }

        struct FRow { CSteamID Id; FString Name; };
        TArray<FRow> Groups[2];
        int32 Loading = 0;
        for (int32 I = 0; I < Count; ++I)
        {
            const CSteamID Id = Friends->GetFriendByIndex(I, k_EFriendFlagImmediate);
            if (!Id.IsValid() || !Friends->HasFriend(Id, k_EFriendFlagImmediate)) continue;
            if (Friends->RequestUserInformation(Id, true)) { ++Loading; continue; }
            const FString Name = UTF8_TO_TCHAR(Friends->GetFriendPersonaName(Id));
            if (!Filter.IsEmpty() && !Name.Contains(Filter, ESearchCase::IgnoreCase)) continue;
            const bool Offline = Friends->GetFriendPersonaState(Id) == k_EPersonaStateOffline;
            Groups[Offline ? 1 : 0].Add(FRow{Id, Name});
        }
        bool CanInvite = false;
        const FString Status = App->StatusLine(CanInvite);
        FString Hint = CanInvite ? TEXT("Choose an online friend to invite.") :
            IsHost() ? Status : TEXT("Only the host can invite friends.");
        if (Groups[0].IsEmpty() && Groups[1].IsEmpty()) Hint = TEXT("No matching friends.");
        if (Loading) Hint = TEXT("Loading Steam names. Refresh shortly.");
        Notice->SetText(FText::FromString(Hint));
        for (int32 Group : {0,1})
        {
            auto& Items = Groups[Group];
            Items.Sort([](const FRow& A, const FRow& B){ return A.Name.Compare(B.Name, ESearchCase::IgnoreCase) < 0; });
            const auto Heading = FString::Printf(TEXT("%s   %d"), Group ? TEXT("OFFLINE") : TEXT("ONLINE"), Items.Num());
            Rows->AddSlot().Padding(0,10,0,6)[ SNew(STextBlock).Text(FText::FromString(Heading)).ColorAndOpacity(Tint) ];
            for (const FRow& Row : Items)
            {
                const bool Here = App->Room->AlreadyHere(Row.Id);
                Rows->AddSlot().Padding(0,3)
                [
                    SNew(SHorizontalBox)
                    + SHorizontalBox::Slot().VAlign(VAlign_Center)
                    [ SNew(STextBlock).Text(FText::FromString(Row.Name)).OverflowPolicy(ETextOverflowPolicy::Ellipsis) ]
                    + SHorizontalBox::Slot().AutoWidth()
                    [
                        SNew(SButton).IsEnabled(CanInvite && !Group && !Here)
                        .Text(FText::FromString(Here ? TEXT("In squad") : Group ? TEXT("Offline") : IsHost() ? TEXT("Invite") : TEXT("Online")))
                        .OnClicked_Lambda([this, Id = Row.Id]()
                        {
                            if (App.IsValid() && App->Room)
                                Notice->SetText(FText::FromString(App->Room->SendInvite(Id)));
                            return FReply::Handled();
                        })
                    ]
                ];
            }
        }
    }
};

bool ASquadHUD::IsBrowsing() const { return Friends && Friends->Open(); }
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
        Friends = SNew(SSquadFriends, GetGameInstance()->GetSubsystem<USurvivorLobby>());
        View->AddViewportWidgetContent(Friends.ToSharedRef(), 200);
        PlayerOwner->SetShowMouseCursor(true);
        PlayerOwner->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
    }
    auto* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    auto* Slate = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Survivor/Maps/ArmoryMaterials/MI_ArmorySlate.MI_ArmorySlate"));
    auto* Stone = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Survivor/Maps/BlackpineMaterials/M_ParishChurchMasonry.M_ParishChurchMasonry"));
    auto* Paint = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Survivor/Maps/BlackpineMaterials/MI_ParishPaintOxblood.MI_ParishPaintOxblood"));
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
    Block({0,0,-10},{12,12,.2});
    Block({310,0,210},{.2,12,4.2}, Paint);
    Block({297,0,44},{.06,12,.88});
    Block({296,0,90},{.04,12,.06}, Paint);
    for (int I = -4; I <= 4; ++I)
        Block({295.,I*80.,170},{.07,.055,3.4});
    for (int I = 0; I < 5; ++I)
        Block({293.,0.,103.+I*43},{.09,9,.038});
    for (double Side : {-1.,1.})
        Block({280,Side*128,210},{.52,.34,4.2}, Stone);

    // Dress only the local staging view. Use visual bounds so offset pivots
    // on the original street props don't put them through the floor.
    auto StreetProp = [this, Slate](const FString& Name, FVector Base, float Height, float Yaw)
    {
        const FString Path = TEXT("/Game/Fab/ResidentHorrorV1/Demo/Meshes/") + Name + TEXT(".") + Name;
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
    StreetProp(TEXT("SM_abandoned_junk_car"), {168,-213,0}, 126, 76);
    StreetProp(TEXT("SM_Street_Light_A_01"), {155,251,0}, 256, 180);
    StreetProp(TEXT("SM_metal_street_trash_bin"), {96,219,0}, 92, -15);
    for (int Y : {-210,210})
    {
        Block({105.,double(Y)*1.62,210},{4,.25,4.2}, Stone);
        auto* Lamp = GetWorld()->SpawnActor<APointLight>(FVector(Y < 0 ? -170 : 75,Y,225), FRotator::ZeroRotator);
        auto* Light = Lamp->GetLightComponent();
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetIntensity(Y < 0 ? 760 : 470);
        Light->SetLightColor(Y < 0 ? FLinearColor(1,.76f,.51f) : FLinearColor(.25f,.62f,1));
    }
}

void ASquadHUD::DrawHUD()
{
    Super::DrawHUD();
    const auto* App = GetGameInstance()->GetSubsystem<USurvivorLobby>();
    auto* State = GetWorld()->GetGameState();
    if (!Canvas || !App || !State) return;
    const float W = Canvas->SizeX, H = Canvas->SizeY;
    const float S = FMath::Min(W/1280.f, H/720.f);
    const FLinearColor Base(.008f,.016f,.023f,.94f), Cyan(.25f,.87f,.81f), Muted(.62f,.69f,.72f);
    auto Label = [&](const FString& Text, float X, float Y, float Scale, FLinearColor Color)
    {
        float Width, Height;
        GetTextSize(Text, Width, Height, GEngine->GetMediumFont(), S * Scale);
        DrawText(Text, Color, X - Width/2, Y - Height/2, GEngine->GetMediumFont(), S*Scale);
    };
    DrawRect(Base,0,0,W,S*78);
    Label(TEXT("L A Z A R U S     /     PARISH OUTPOST"), W*.33f, S*24, 1.35f, Cyan);
    bool CanInvite = false;
    FString Identity = App->StatusLine(CanInvite);
    if (LocalTest() && PlayerOwner->PlayerState)
        Identity = PlayerOwner->PlayerState->GetPlayerName().Left(18) + TEXT("   /   ") + Identity;
    Label(Identity, W*.33f, S*55, 1.04f, FLinearColor::White);
    if (IsBrowsing()) return;
    for (int32 Seat = 0; Seat < Capacity; ++Seat)
    {
        const ASquadPlayer* Occupant = nullptr;
        for (APlayerState* PS : State->PlayerArray)
            if (auto* Member = Cast<ASquadPlayer>(PS); Member && Member->Seat == Seat) Occupant = Member;
        const float X = W * (Seat == 0 ? .5f : Seat == 1 ? .299f : .701f);
        const float Y = H - 146*S;
        const bool Ready = Occupant && Occupant->Ready;
        DrawRect(Base,X-120*S,Y,240*S,67*S);
        DrawRect(Ready ? Cyan : Muted,X-120*S,Y,240*S,2*S);
        FString Name = Occupant ? Occupant->GetPlayerName().Left(18) : TEXT("Waiting");
        if (Occupant && Seat == 0) Name += TEXT("  /  HOST");
        Label(Name,X,Y+21*S,1.15f,FLinearColor::White);
        Label(Occupant ? (Ready ? TEXT("READY") : TEXT("NOT READY")) :
            (CanInvite ? TEXT("[F9]  INVITE") : TEXT("OPEN SLOT")),X,Y+47*S,1.1f,Ready ? Cyan : Muted);
    }
    DrawRect(Base,0,H-62*S,W,62*S);
    if (GetNetMode() == NM_Standalone)
    {
        Label(TEXT("Waiting for the host"), W*.5f,H-31*S,1.25f,Muted);
        return;
    }
    const auto* Self = PlayerOwner->GetPlayerState<ASquadPlayer>();
    Label(Self && Self->Ready ? TEXT("[R]  UNREADY") : TEXT("[R]  READY"), W*.29f,H-31*S,1.3f,Cyan);
    const bool Start = CanStart(State) && !App->Locked;
    Label(!IsHost() ? TEXT("Host starts the expedition") : Start ? TEXT("[ENTER]  START ISLAND") :
        State->PlayerArray.Num() < 2 ? TEXT("Waiting for a friend") : TEXT("All players must be ready"),
        W*.7f,H-31*S,1.25f,Start ? Cyan : Muted);
}

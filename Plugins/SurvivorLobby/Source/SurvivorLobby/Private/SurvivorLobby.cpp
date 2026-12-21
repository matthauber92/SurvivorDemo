#include "SurvivorLobby.h"
#include "Animation/AnimSequence.h"
#include "Engine/Canvas.h"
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
        App.Message = TEXT("Private squad   /   F9  Invite friends");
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

    void ShowInvites()
    {
        if (!IsHost() || !Lobby.IsValid()) return;
        if (SteamMatchmaking()->GetNumLobbyMembers(Lobby) >= Capacity) App.Message = TEXT("Squad full");
        else if (!SteamUtils()->IsOverlayEnabled()) App.Message = TEXT("Enable Steam overlay and retry F9");
        else
        {
            App.Message = TEXT("Private squad   /   F9  Invite friends");
            SteamFriends()->ActivateGameOverlayInviteDialog(Lobby);
        }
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
    if (LocalTest()) Message = TEXT("Local squad test");
    else if (FModuleManager::Get().IsModuleLoaded("OnlineSubsystemSteam") && SteamUser() &&
        SteamUser()->BLoggedOn() && SteamUtils()->GetAppID() == 480 && SteamMatchmaking() && SteamFriends())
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

void USurvivorLobby::Deinitialize()
{
    FGameModeEvents::OnGameModePreLoginEvent().RemoveAll(this);
    GEngine->OnNetworkFailure().RemoveAll(this);
    if (Room) Room->Leave();
    Room.Reset();
    Super::Deinitialize();
}

void USurvivorLobby::Invite()
{
    if (Room && GetWorld()->GetNetMode() == NM_ListenServer) Room->ShowInvites();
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
    if (WasInputKeyJustPressed(EKeys::F9)) App->Invite();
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

void ASquadHUD::BeginPlay()
{
    Super::BeginPlay();
    auto* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    auto* Slate = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Survivor/Maps/ArmoryMaterials/MI_ArmorySlate.MI_ArmorySlate"));
    auto Block = [this, Cube, Slate](FVector Pos, FVector Scale)
    {
        auto* Wall = GetWorld()->SpawnActor<AStaticMeshActor>(Pos, FRotator::ZeroRotator);
        auto* Mesh = Wall->GetStaticMeshComponent();
        Mesh->SetMobility(EComponentMobility::Movable);
        Mesh->SetStaticMesh(Cube);
        if (Slate) Mesh->SetMaterial(0, Slate);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetWorldScale3D(Scale);
    };
    Block({0,0,-10},{12,12,.2});
    Block({170,0,160},{.2,12,3.2});
    for (int Y : {-210,210})
    {
        Block({75.,double(Y),160},{2,.25,3.2});
        auto* Lamp = GetWorld()->SpawnActor<APointLight>(FVector(Y < 0 ? -170 : 75,Y,225), FRotator::ZeroRotator);
        auto* Light = Lamp->GetLightComponent();
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetIntensity(3200);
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
    Label(TEXT("LAZARUS    /    ISLAND SQUAD"), W*.5f, S*24, 1.45f, Cyan);
    Label(App->Message, W*.5f, S*55, 1.12f, FLinearColor::White);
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
            (IsHost() && !LocalTest() ? TEXT("[F9]  INVITE") : TEXT("OPEN SLOT")),X,Y+47*S,1.1f,Ready ? Cyan : Muted);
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

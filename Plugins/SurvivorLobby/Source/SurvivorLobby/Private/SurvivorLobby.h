#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SurvivorLobby.generated.h"

inline constexpr int32 OutpostSeatY(int32 Seat) { return Seat==0 ? 0 : Seat==1 ? -104 : 104; }

class FPrivateRoom;

struct FOutpostNote
{
    int32 Key=0;
    FString Title;
    FString Detail;
    double Created=0;
    bool Read=false;
    uint64 Lobby=0, Sender=0;
    bool Pending() const { return Lobby!=0; }
};

UCLASS()
class USurvivorLobby : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    bool ShouldCreateSubsystem(UObject* Outer) const override;
    void Initialize(FSubsystemCollectionBase& Collection) override;
    void Deinitialize() override;
    friend class SSquadFriends;
    friend class ASquadVoice;
    bool SteamAvailable() const { return Room.IsValid(); }
    bool SquadConnected() const;
    bool Speaking(APlayerState* Player) const;
    FString DisplayName(APlayerState* Player) const;
    bool CanDeploy(APlayerController* PC) const;
    bool SettingsVisible() const;
    void OpenSettings(TSharedRef<class SBox> Body);
    void CloseSettings();
    FString StatusLine(bool& CanInvite) const;
    void LockSquad();
    FString MissionLabel() const;
    void LeaveMission(APlayerController* PC);
    void OpenInbox(bool Invites=false);
    void Notify(FString Title,FString Detail,uint64 Lobby=0,uint64 Sender=0);
    void UpdateInbox(APlayerController* PC);
    bool InboxVisible() const;
    void AcceptInvite(int32 Key,bool ConfirmHost=false);
    bool AcceptAllowed() const;
    int32 PendingInvites() const;
    int32 Unread() const;
    TArray<FOutpostNote> Notes;
    int32 Revision=0;
    bool Locked = false;
private:
    int32 NextNote=1;
    TWeakObjectPtr<UWorld> Observed;
    int32 LastCount=0;
public:
    bool Admits(const FUniqueNetIdRepl& Id) const;
    FString Message;
private:
    TSharedPtr<FPrivateRoom> Room;
    TSet<TWeakObjectPtr<USkeletalMeshComponent>> PresentationMeshes;
    TSharedPtr<class FOutpostAudio> Audio;
    TMap<TWeakObjectPtr<APlayerController>,TWeakObjectPtr<class ASquadVoice>> Endpoints;
    void InitAudio();
    void StopAudio();
    void DisconnectAudio();
    void VoiceTick(UWorld* World, ELevelTick Tick, float Delta);
    TWeakObjectPtr<UWorld> RestoredWorld;
    TWeakObjectPtr<UWorld> DepartingWorld;
    void RestoreMissionInput(UWorld* World, ELevelTick Tick, float Delta);
    void UpdateGuestPoses(UWorld* World, ELevelTick Tick, float Delta);
    void ReleasePoseClock(USkeletalMeshComponent* Mesh);
};

UCLASS()
class ASquadState : public AGameStateBase
{
    GENERATED_BODY()
public:
    // Low byte is the destination, remaining bits invalidate stale ready votes.
    UPROPERTY(Replicated) uint32 Ballot = 2;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
};

UCLASS()
class ASquadMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASquadMode();
    void InitGame(const FString& MapName, const FString& Options, FString& Error) override;
    void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& Id, FString& Error) override;
    APlayerController* Login(UPlayer* Player, ENetRole Role, const FString& Portal, const FString& Options,
        const FUniqueNetIdRepl& Id, FString& Error) override;
    AActor* ChoosePlayerStart_Implementation(AController* Player) override;
    void TryStart(APlayerController* PC);
    void Logout(AController* Exiting) override;
private:
    TMap<TWeakObjectPtr<AController>, int32> Seats;
    TArray<TWeakObjectPtr<AActor>> Starts;
};

UCLASS()
class ASquadPlayer : public APlayerState
{
    GENERATED_BODY()
public:
    UPROPERTY(Replicated) int32 Seat = INDEX_NONE;
    UPROPERTY(Replicated) bool Ready = false;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

UCLASS()
class ASquadController : public APlayerController
{
    GENERATED_BODY()
public:
    void PlayerTick(float Delta) override;
    UFUNCTION(Server, Reliable) void SetSquadReady(bool Value, uint32 Ballot);
    UFUNCTION(Server, Reliable) void SelectDestination(uint8 Index);
    UFUNCTION(Server, Reliable) void StartSquad();
};

UCLASS()
class ASquadStandIn : public APawn
{
    GENERATED_BODY()
public:
    ASquadStandIn();
    void BeginPlay() override;
    void CalcCamera(float DeltaTime, FMinimalViewInfo& View) override;
};

UCLASS()
class ASquadHUD : public AHUD
{
    GENERATED_BODY()
public:
    void BeginPlay() override;
    void DrawHUD() override;
    void EndPlay(const EEndPlayReason::Type Reason) override;
    void ToggleFriends();
    bool IsBrowsing() const;
    bool IsEditing() const;
private:
    TWeakObjectPtr<class ULightComponent> Practical;

    TSharedPtr<class SSquadFriends> Friends;
};

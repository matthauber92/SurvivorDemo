#pragma once

#include "CoreMinimal.h"
#include "Interfaces/IHttpRequest.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameAPISubsystem.generated.h"

USTRUCT(BlueprintType)
struct GAMEAPI_API FGamePlayerProfile
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly, Category="GameAPI") FGuid Id;
    UPROPERTY(BlueprintReadOnly, Category="GameAPI") FString DisplayName;
    UPROPERTY(BlueprintReadOnly, Category="GameAPI") FDateTime CreatedAt;
    UPROPERTY(BlueprintReadOnly, Category="GameAPI") FDateTime LastLoginAt;
};

UENUM(BlueprintType)
enum class EGameAPIStatus : uint8 { Unknown, Online, Offline };

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FGameProfileChanged, FGamePlayerProfile, Profile);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FGameRequestFinished, bool, Success, FString, Message);

UCLASS(Config=Game)
class GAMEAPI_API UGameAPISubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintCallable, Category="GameAPI") void DevLogin(const FString& Account);
    UFUNCTION(BlueprintCallable, Category="GameAPI") void RefreshProfile();
    UFUNCTION(BlueprintCallable, Category="GameAPI") void UpdateDisplayName(const FString& NewName);
    UFUNCTION(BlueprintCallable, Category="GameAPI") void Logout();
    UFUNCTION(BlueprintCallable, Category="GameAPI") void CheckConnection();
    UFUNCTION(BlueprintPure, Category="GameAPI") bool IsAuthenticated() const;
    UFUNCTION(BlueprintPure, Category="GameAPI") bool IsBusy() const { return Pending.IsValid(); }

    UPROPERTY(BlueprintAssignable, Category="GameAPI") FGameProfileChanged OnProfileChanged;
    UPROPERTY(BlueprintAssignable, Category="GameAPI") FGameRequestFinished OnRequestFinished;
    UPROPERTY(BlueprintReadOnly, Category="GameAPI") FGamePlayerProfile Profile;
    UPROPERTY(BlueprintReadOnly, Category="GameAPI") EGameAPIStatus Status = EGameAPIStatus::Unknown;
    UPROPERTY(BlueprintReadOnly, Category="GameAPI") FString LastMessage;

private:
    UPROPERTY(Config) FString BaseUrl = TEXT("http://127.0.0.1:5080");
    UPROPERTY(Config) float TimeoutSeconds = 6.f;
    enum class EOp { Check, Login, Read, Update, Logout };
    FString Token;
    FDateTime Expiry;
    FHttpRequestPtr Pending;
    void Send(EOp Op, const FString& Value = FString());
    void Complete(FHttpRequestPtr Request, FHttpResponsePtr Response, bool Connected, EOp Op);
    void Finish(bool Success, const FString& Message);
    void ClearSession();
    void TickPanel(UWorld* World, ELevelTick TickType, float Delta);
    void ClosePanel();
    TWeakObjectPtr<class APlayerController> PanelOwner;
    TSharedPtr<class SWidget> Panel;
    bool PreviousCursor = false;
};

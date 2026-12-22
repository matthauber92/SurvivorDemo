#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SquadVoice.generated.h"

// Only the owning connection sees this endpoint. The server supplies identity and position.
UCLASS(NotBlueprintable, Transient)
class ASquadVoice : public AActor
{
    GENERATED_BODY()
public:
    ASquadVoice();
    UFUNCTION(Server, Unreliable)
    void SendFrame(const TArray<uint8>& Bytes);
    UFUNCTION(Client, Unreliable)
    void HearFrame(APlayerState* Speaker, const TArray<uint8>& Bytes, float Gain);
private:
    double BudgetTime = 0;
    int32 Packets = 0;
};

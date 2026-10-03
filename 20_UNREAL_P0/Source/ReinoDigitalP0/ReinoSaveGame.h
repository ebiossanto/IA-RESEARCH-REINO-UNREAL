#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ReinoSaveGame.generated.h"

UCLASS()
class REINODIGITALP0_API UReinoSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY()
    FString RealmId;

    UPROPERTY()
    FString ExperienceId;

    UPROPERTY()
    int64 Revision = 0;

    UPROPERTY()
    int32 NodeCount = 1;

    UPROPERTY()
    FString LastEvent;

    UPROPERTY()
    FString CanonicalHash;

    UPROPERTY()
    FString SavedAtUtc;
};

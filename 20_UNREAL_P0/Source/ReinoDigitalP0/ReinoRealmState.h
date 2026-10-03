#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ReinoRealmState.generated.h"

UCLASS()
class REINODIGITALP0_API AReinoRealmState : public AGameStateBase
{
    GENERATED_BODY()

public:
    AReinoRealmState();

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Realm")
    FString RealmId;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Realm")
    FString ExperienceId;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Realm")
    int64 Revision = 0;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Realm")
    int32 NodeCount = 1;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Realm")
    FString LastEvent;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Realm")
    FString CanonicalHash;

    // Demonstration-only invitation channel. It is intentionally visible to clients.
    // It is NOT a cryptographic secret and is not the production RNP capability format.
    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Demo")
    FString ActiveInviteCode;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Demo")
    int64 InviteExpiresUnix = 0;

    FString CanonicalEncode() const;
    FString ComputePrototypeDigest() const;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

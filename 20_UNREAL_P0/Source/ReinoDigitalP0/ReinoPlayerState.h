#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "ReinoPlayerState.generated.h"

UENUM(BlueprintType)
enum class EReinoRole : uint8
{
    Visitor,
    Owner
};

UCLASS()
class REINODIGITALP0_API AReinoPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    AReinoPlayerState();

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Authorization")
    bool bAuthorized = false;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Authorization")
    EReinoRole Role = EReinoRole::Visitor;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="REINO|Authorization")
    TArray<FString> CapabilityScopes;

    bool HasScope(const FString& Scope) const;

    void GrantOwnerCapabilities();
    void GrantVisitorCapabilities();
    void RevokeCapabilities();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

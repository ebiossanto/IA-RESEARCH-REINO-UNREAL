#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ReinoP0Character.generated.h"

UCLASS()
class REINODIGITALP0_API AReinoP0Character : public ACharacter
{
    GENERATED_BODY()

public:
    AReinoP0Character();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void HandleHostInvite();
    void HandleRedeemInvite();
    void HandlePulse();
    void HandleAddNode();
    void HandleSave();

    UFUNCTION(Server, Reliable)
    void ServerRedeemInvite(const FString& Code);

    UFUNCTION(Server, Reliable)
    void ServerPulse();

    UFUNCTION(Server, Reliable)
    void ServerAddNode();

    UFUNCTION(Server, Reliable)
    void ServerSave();
};

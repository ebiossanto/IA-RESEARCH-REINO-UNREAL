#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ReinoP0GameMode.generated.h"

class AReinoP0Character;
class AReinoRealmState;

UCLASS()
class REINODIGITALP0_API AReinoP0GameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AReinoP0GameMode();

    virtual void BeginPlay() override;
    virtual void PostLogin(APlayerController* NewPlayer) override;

    void IssueInvite(AReinoP0Character* Requestor);
    bool RedeemInvite(AReinoP0Character* Requestor, const FString& Code);
    bool CommitPulse(AReinoP0Character* Requestor);
    bool AddNode(AReinoP0Character* Requestor);
    bool SaveRealm(AReinoP0Character* Requestor);

    const FString& GetSaveSlotName() const { return SaveSlotName; }

private:
    FString SaveSlotName = TEXT("REINO_P0_REALM");
    int32 InviteTTLSeconds = 900;

    void LoadOrInitializeRealm();
    void UpdateCanonicalHash();
    bool IsOwner(const AReinoP0Character* Character) const;
    bool IsAuthorizedWithScope(const AReinoP0Character* Character, const FString& Scope) const;
    void WriteJournal(const FString& EventName, const FString& ActorId);
    void BroadcastStatus(const FString& Message) const;
};

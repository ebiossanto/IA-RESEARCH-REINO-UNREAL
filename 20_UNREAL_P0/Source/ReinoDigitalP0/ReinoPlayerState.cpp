#include "ReinoPlayerState.h"

#include "Net/UnrealNetwork.h"

AReinoPlayerState::AReinoPlayerState()
{
    bReplicates = true;
}

bool AReinoPlayerState::HasScope(const FString& Scope) const
{
    return CapabilityScopes.Contains(Scope);
}

void AReinoPlayerState::GrantOwnerCapabilities()
{
    bAuthorized = true;
    Role = EReinoRole::Owner;
    CapabilityScopes = {
        TEXT("realm.admin"),
        TEXT("experience.play"),
        TEXT("realm.mutate"),
        TEXT("node.manage")
    };
}

void AReinoPlayerState::GrantVisitorCapabilities()
{
    bAuthorized = true;
    Role = EReinoRole::Visitor;
    CapabilityScopes = { TEXT("experience.play") };
}

void AReinoPlayerState::RevokeCapabilities()
{
    bAuthorized = false;
    CapabilityScopes.Reset();
}

void AReinoPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AReinoPlayerState, bAuthorized);
    DOREPLIFETIME(AReinoPlayerState, Role);
    DOREPLIFETIME(AReinoPlayerState, CapabilityScopes);
}

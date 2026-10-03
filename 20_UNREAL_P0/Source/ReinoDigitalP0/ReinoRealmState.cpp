#include "ReinoRealmState.h"

#include "Net/UnrealNetwork.h"

AReinoRealmState::AReinoRealmState()
{
    bReplicates = true;
    LastEvent = TEXT("BOOT");
}

FString AReinoRealmState::CanonicalEncode() const
{
    return FString::Printf(
        TEXT("realm=%s;experience=%s;revision=%lld;nodes=%d;last_event=%s"),
        *RealmId,
        *ExperienceId,
        Revision,
        NodeCount,
        *LastEvent);
}

FString AReinoRealmState::ComputePrototypeDigest() const
{
    // Deliberately non-cryptographic. The P0 only needs a deterministic state fingerprint
    // so a reviewer can see that the canonical state changed after a committed mutation.
    const FString Canonical = CanonicalEncode();
    FTCHARToUTF8 Utf8(*Canonical);

    uint64 Hash = 14695981039346656037ull;
    const uint8* Data = reinterpret_cast<const uint8*>(Utf8.Get());
    for (int32 Index = 0; Index < Utf8.Length(); ++Index)
    {
        Hash ^= static_cast<uint64>(Data[Index]);
        Hash *= 1099511628211ull;
    }

    return FString::Printf(TEXT("FNV1A64:%016llX"), Hash);
}

void AReinoRealmState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AReinoRealmState, RealmId);
    DOREPLIFETIME(AReinoRealmState, ExperienceId);
    DOREPLIFETIME(AReinoRealmState, Revision);
    DOREPLIFETIME(AReinoRealmState, NodeCount);
    DOREPLIFETIME(AReinoRealmState, LastEvent);
    DOREPLIFETIME(AReinoRealmState, CanonicalHash);
    DOREPLIFETIME(AReinoRealmState, ActiveInviteCode);
    DOREPLIFETIME(AReinoRealmState, InviteExpiresUnix);
}

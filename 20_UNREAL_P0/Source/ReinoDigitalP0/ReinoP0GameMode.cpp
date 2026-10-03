#include "ReinoP0GameMode.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"
#include "ReinoP0Character.h"
#include "ReinoP0HUD.h"
#include "ReinoPlayerState.h"
#include "ReinoRealmState.h"
#include "ReinoSaveGame.h"

AReinoP0GameMode::AReinoP0GameMode()
{
    GameStateClass = AReinoRealmState::StaticClass();
    PlayerStateClass = AReinoPlayerState::StaticClass();
    DefaultPawnClass = AReinoP0Character::StaticClass();
    HUDClass = AReinoP0HUD::StaticClass();
}

void AReinoP0GameMode::BeginPlay()
{
    Super::BeginPlay();
    LoadOrInitializeRealm();
    BroadcastStatus(TEXT("Realm booted / loaded."));
}

void AReinoP0GameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    AReinoPlayerState* PS = NewPlayer ? NewPlayer->GetPlayerState<AReinoPlayerState>() : nullptr;
    if (!PS)
    {
        return;
    }

    // First connected player is the sovereign owner for P0.
    bool bOwnerAlreadyExists = false;
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* PC = It->Get();
        if (!PC || PC == NewPlayer)
        {
            continue;
        }

        if (AReinoPlayerState* OtherPS = PC->GetPlayerState<AReinoPlayerState>())
        {
            if (OtherPS->Role == EReinoRole::Owner && OtherPS->bAuthorized)
            {
                bOwnerAlreadyExists = true;
                break;
            }
        }
    }

    if (!bOwnerAlreadyExists)
    {
        PS->GrantOwnerCapabilities();
        PS->SetPlayerName(TEXT("Realm Owner"));
        BroadcastStatus(TEXT("Owner established. Press H to create an invitation."));
    }
    else
    {
        PS->Role = EReinoRole::Visitor;
        PS->RevokeCapabilities();
        PS->SetPlayerName(TEXT("Realm Visitor"));
        BroadcastStatus(TEXT("Visitor connected. Press J after an invitation is visible."));
    }
}

void AReinoP0GameMode::LoadOrInitializeRealm()
{
    AReinoRealmState* RealmState = GetGameState<AReinoRealmState>();
    if (!RealmState)
    {
        return;
    }

    if (UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
    {
        if (UReinoSaveGame* Save = Cast<UReinoSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0)))
        {
            RealmState->RealmId = Save->RealmId;
            RealmState->ExperienceId = Save->ExperienceId;
            RealmState->Revision = Save->Revision;
            RealmState->NodeCount = Save->NodeCount;
            RealmState->LastEvent = Save->LastEvent;

            const FString RecomputedSnapshotHash = RealmState->ComputePrototypeDigest();
            const bool bSnapshotHashMatches = Save->CanonicalHash.IsEmpty() || Save->CanonicalHash == RecomputedSnapshotHash;
            RealmState->CanonicalHash = RecomputedSnapshotHash;

            UE_LOG(LogTemp, Display, TEXT("[REINO-P0] Snapshot restored: realm=%s revision=%lld hash_match=%s"),
                *RealmState->RealmId,
                RealmState->Revision,
                bSnapshotHashMatches ? TEXT("YES") : TEXT("NO"));

            RealmState->LastEvent = bSnapshotHashMatches ? TEXT("RESTORED_FROM_SNAPSHOT") : TEXT("RESTORE_HASH_MISMATCH");
            UpdateCanonicalHash();
            WriteJournal(bSnapshotHashMatches ? TEXT("RESTORE_OK") : TEXT("RESTORE_HASH_MISMATCH"), TEXT("SYSTEM"));
            return;
        }
    }

    RealmState->RealmId = FString::Printf(TEXT("REALM-%s"), *FGuid::NewGuid().ToString(EGuidFormats::Digits).Left(12));
    RealmState->ExperienceId = TEXT("Arena-01");
    RealmState->Revision = 0;
    RealmState->NodeCount = 1;
    RealmState->LastEvent = TEXT("REALM_CREATED");
    RealmState->ActiveInviteCode.Reset();
    RealmState->InviteExpiresUnix = 0;
    UpdateCanonicalHash();
    WriteJournal(TEXT("CREATE_REALM"), TEXT("SYSTEM"));

    UE_LOG(LogTemp, Display, TEXT("[REINO-P0] New realm created: %s"), *RealmState->RealmId);
}

void AReinoP0GameMode::IssueInvite(AReinoP0Character* Requestor)
{
    if (!HasAuthority() || !IsOwner(Requestor))
    {
        return;
    }

    AReinoRealmState* RealmState = GetGameState<AReinoRealmState>();
    if (!RealmState)
    {
        return;
    }

    RealmState->ActiveInviteCode = FString::Printf(TEXT("%06d"), FMath::RandRange(100000, 999999));
    RealmState->InviteExpiresUnix = FDateTime::UtcNow().ToUnixTimestamp() + InviteTTLSeconds;
    RealmState->LastEvent = TEXT("INVITE_ISSUED");
    UpdateCanonicalHash();
    WriteJournal(TEXT("INVITE_ISSUED"), TEXT("OWNER"));
    BroadcastStatus(FString::Printf(TEXT("Invite issued: %s"), *RealmState->ActiveInviteCode));
}

bool AReinoP0GameMode::RedeemInvite(AReinoP0Character* Requestor, const FString& Code)
{
    if (!HasAuthority() || !Requestor)
    {
        return false;
    }

    AReinoRealmState* RealmState = GetGameState<AReinoRealmState>();
    AReinoPlayerState* PS = Requestor->GetPlayerState<AReinoPlayerState>();
    if (!RealmState || !PS)
    {
        return false;
    }

    // Owner is already authorized; this path is only for visitors.
    if (PS->Role == EReinoRole::Owner)
    {
        return true;
    }

    const int64 Now = FDateTime::UtcNow().ToUnixTimestamp();
    const bool bCodeMatches = Code.Equals(RealmState->ActiveInviteCode, ESearchCase::CaseSensitive);
    const bool bNotExpired = RealmState->InviteExpiresUnix > Now;

    if (!bCodeMatches || !bNotExpired)
    {
        PS->RevokeCapabilities();
        RealmState->LastEvent = bNotExpired ? TEXT("INVITE_REJECTED") : TEXT("INVITE_EXPIRED");
        UpdateCanonicalHash();
        WriteJournal(RealmState->LastEvent, TEXT("VISITOR"));
        BroadcastStatus(TEXT("Invite redemption rejected."));
        return false;
    }

    PS->GrantVisitorCapabilities();
    RealmState->LastEvent = TEXT("VISITOR_AUTHORIZED");
    UpdateCanonicalHash();
    WriteJournal(TEXT("VISITOR_AUTHORIZED"), TEXT("VISITOR"));
    BroadcastStatus(TEXT("Visitor authorized with scope: experience.play"));
    return true;
}

bool AReinoP0GameMode::CommitPulse(AReinoP0Character* Requestor)
{
    if (!HasAuthority() || !IsAuthorizedWithScope(Requestor, TEXT("experience.play")))
    {
        return false;
    }

    AReinoRealmState* RealmState = GetGameState<AReinoRealmState>();
    if (!RealmState)
    {
        return false;
    }

    const AReinoPlayerState* PS = Requestor->GetPlayerState<AReinoPlayerState>();
    const FString ActorId = PS ? PS->GetPlayerName() : TEXT("UNKNOWN");

    ++RealmState->Revision;
    RealmState->LastEvent = FString::Printf(TEXT("PULSE_BY_%s"), *ActorId.Replace(TEXT(" "), TEXT("_")));
    UpdateCanonicalHash();
    WriteJournal(TEXT("PULSE"), ActorId);
    BroadcastStatus(FString::Printf(TEXT("Committed mutation. Revision=%lld"), RealmState->Revision));
    return true;
}

bool AReinoP0GameMode::AddNode(AReinoP0Character* Requestor)
{
    if (!HasAuthority() || !IsAuthorizedWithScope(Requestor, TEXT("node.manage")))
    {
        return false;
    }

    AReinoRealmState* RealmState = GetGameState<AReinoRealmState>();
    if (!RealmState)
    {
        return false;
    }

    ++RealmState->NodeCount;
    RealmState->LastEvent = TEXT("NODE_ADDED");
    UpdateCanonicalHash();
    WriteJournal(TEXT("NODE_ADDED"), TEXT("OWNER"));
    BroadcastStatus(FString::Printf(TEXT("Territory node count = %d (P0 simulated node)."), RealmState->NodeCount));
    return true;
}

bool AReinoP0GameMode::SaveRealm(AReinoP0Character* Requestor)
{
    if (!HasAuthority() || !IsOwner(Requestor))
    {
        return false;
    }

    AReinoRealmState* RealmState = GetGameState<AReinoRealmState>();
    if (!RealmState)
    {
        return false;
    }

    // The persisted snapshot must contain the exact canonical state represented by its hash.
    RealmState->LastEvent = TEXT("SNAPSHOT_COMMITTED");
    UpdateCanonicalHash();

    UReinoSaveGame* Save = Cast<UReinoSaveGame>(UGameplayStatics::CreateSaveGameObject(UReinoSaveGame::StaticClass()));
    if (!Save)
    {
        return false;
    }

    Save->RealmId = RealmState->RealmId;
    Save->ExperienceId = RealmState->ExperienceId;
    Save->Revision = RealmState->Revision;
    Save->NodeCount = RealmState->NodeCount;
    Save->LastEvent = RealmState->LastEvent;
    Save->CanonicalHash = RealmState->CanonicalHash;
    Save->SavedAtUtc = FDateTime::UtcNow().ToIso8601();

    const bool bSaved = UGameplayStatics::SaveGameToSlot(Save, SaveSlotName, 0);
    if (bSaved)
    {
        WriteJournal(TEXT("SNAPSHOT"), TEXT("OWNER"));
        BroadcastStatus(FString::Printf(TEXT("Snapshot saved at revision %lld."), RealmState->Revision));
    }

    return bSaved;
}

void AReinoP0GameMode::UpdateCanonicalHash()
{
    if (AReinoRealmState* RealmState = GetGameState<AReinoRealmState>())
    {
        RealmState->CanonicalHash = RealmState->ComputePrototypeDigest();
    }
}

bool AReinoP0GameMode::IsOwner(const AReinoP0Character* Character) const
{
    if (!Character)
    {
        return false;
    }

    const AReinoPlayerState* PS = Character->GetPlayerState<AReinoPlayerState>();
    return PS && PS->bAuthorized && PS->Role == EReinoRole::Owner;
}

bool AReinoP0GameMode::IsAuthorizedWithScope(const AReinoP0Character* Character, const FString& Scope) const
{
    if (!Character)
    {
        return false;
    }

    const AReinoPlayerState* PS = Character->GetPlayerState<AReinoPlayerState>();
    return PS && PS->bAuthorized && PS->HasScope(Scope);
}

void AReinoP0GameMode::WriteJournal(const FString& EventName, const FString& ActorId)
{
    AReinoRealmState* RealmState = GetGameState<AReinoRealmState>();
    if (!RealmState)
    {
        return;
    }

    const FString JournalPath = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("SaveGames"), TEXT("ReinoP0_Journal.log"));
    IFileManager::Get().MakeDirectory(*FPaths::GetPath(JournalPath), true);

    const FString Line = FString::Printf(
        TEXT("%s | event=%s | actor=%s | realm=%s | revision=%lld | hash=%s\n"),
        *FDateTime::UtcNow().ToIso8601(),
        *EventName,
        *ActorId,
        *RealmState->RealmId,
        RealmState->Revision,
        *RealmState->CanonicalHash);

    FFileHelper::SaveStringToFile(
        Line,
        *JournalPath,
        FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM,
        &IFileManager::Get(),
        FILEWRITE_Append);
}

void AReinoP0GameMode::BroadcastStatus(const FString& Message) const
{
    UE_LOG(LogTemp, Display, TEXT("[REINO-P0] %s"), *Message);
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::White, FString::Printf(TEXT("REINO: %s"), *Message));
    }
}

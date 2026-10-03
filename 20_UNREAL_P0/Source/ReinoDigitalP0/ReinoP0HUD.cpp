#include "ReinoP0HUD.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "ReinoRealmState.h"
#include "ReinoPlayerState.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/GameStateBase.h"

void AReinoP0HUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas || !PlayerOwner)
    {
        return;
    }

    AReinoRealmState* RealmState = GetWorld() ? GetWorld()->GetGameState<AReinoRealmState>() : nullptr;
    AReinoPlayerState* PS = PlayerOwner->GetPlayerState<AReinoPlayerState>();

    float X = 40.0f;
    float Y = 35.0f;
    const float Line = 26.0f;

    DrawText(TEXT("REINO DIGITAL — P0 / UNREAL PROOF OF CONCEPT"), FColor::White, X, Y, nullptr, 1.25f, FFontRenderInfo());
    Y += Line + 8.0f;

    if (RealmState)
    {
        DrawText(FString::Printf(TEXT("Realm: %s"), *RealmState->RealmId), FColor::Cyan, X, Y, nullptr, 1.0f, FFontRenderInfo());
        Y += Line;
        DrawText(FString::Printf(TEXT("Experience: %s"), *RealmState->ExperienceId), FColor::White, X, Y, nullptr, 1.0f, FFontRenderInfo());
        Y += Line;
        DrawText(FString::Printf(TEXT("Revision: %lld    Nodes: %d"), RealmState->Revision, RealmState->NodeCount), FColor::White, X, Y, nullptr, 1.0f, FFontRenderInfo());
        Y += Line;
        DrawText(FString::Printf(TEXT("State: %s"), *RealmState->LastEvent), FColor::White, X, Y, nullptr, 1.0f, FFontRenderInfo());
        Y += Line;
        DrawText(FString::Printf(TEXT("Canonical digest: %s"), *RealmState->CanonicalHash), FColor::White, X, Y, nullptr, 0.82f, FFontRenderInfo());
        Y += Line;

        if (!RealmState->ActiveInviteCode.IsEmpty() && RealmState->InviteExpiresUnix > FDateTime::UtcNow().ToUnixTimestamp())
        {
            DrawText(FString::Printf(TEXT("DEMO INVITE: %s    [J = redeem]"), *RealmState->ActiveInviteCode), FColor::Yellow, X, Y, nullptr, 1.08f, FFontRenderInfo());
            Y += Line;
        }
    }

    if (PS)
    {
        const TCHAR* RoleText = PS->Role == EReinoRole::Owner ? TEXT("OWNER") : TEXT("VISITOR");
        const TCHAR* AuthText = PS->bAuthorized ? TEXT("AUTHORIZED") : TEXT("WAITING FOR INVITE");
        DrawText(FString::Printf(TEXT("You: %s / %s"), RoleText, AuthText), PS->bAuthorized ? FColor::Green : FColor::Orange, X, Y, nullptr, 1.0f, FFontRenderInfo());
        Y += Line;
        DrawText(FString::Printf(TEXT("Scopes: %s"), *FString::Join(PS->CapabilityScopes, TEXT(", "))), FColor::White, X, Y, nullptr, 0.82f, FFontRenderInfo());
        Y += Line + 8.0f;
    }

    DrawText(TEXT("H create invite   J redeem invite   P commit realm pulse   N add node   K save realm"), FColor::White, X, Y, nullptr, 0.92f, FFontRenderInfo());
    Y += Line;
    DrawText(TEXT("P0 deliberately uses Unreal's authoritative replication. RNP/QUIC/BLE/LoRa are later adapters."), FColor::Silver, X, Y, nullptr, 0.75f, FFontRenderInfo());
}

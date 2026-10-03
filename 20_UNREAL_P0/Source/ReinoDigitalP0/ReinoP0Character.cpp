#include "ReinoP0Character.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameStateBase.h"
#include "Engine/Engine.h"
#include "InputCoreTypes.h"
#include "UObject/ConstructorHelpers.h"
#include "ReinoP0GameMode.h"
#include "ReinoRealmState.h"
#include "ReinoPlayerState.h"

AReinoP0Character::AReinoP0Character()
{
    GetCapsuleComponent()->InitCapsuleSize(34.0f, 88.0f);

    // A minimal visible marker lets two local clients be distinguished without external assets.
    UStaticMeshComponent* Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RealmMarker"));
    Marker->SetupAttachment(GetCapsuleComponent());
    Marker->SetRelativeLocation(FVector(0.0f, 0.0f, 10.0f));
    Marker->SetRelativeScale3D(FVector(0.55f));
    Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded())
    {
        Marker->SetStaticMesh(SphereMesh.Object);
    }

    UCameraComponent* Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("RealmCamera"));
    Camera->SetupAttachment(GetCapsuleComponent());
    Camera->SetRelativeLocation(FVector(0.0f, 0.0f, 55.0f));
    Camera->SetRelativeRotation(FRotator(-5.0f, 0.0f, 0.0f));

    GetCharacterMovement()->MaxWalkSpeed = 500.0f;
    PrimaryActorTick.bCanEverTick = false;
}

void AReinoP0Character::BeginPlay()
{
    Super::BeginPlay();

    if (HasAuthority())
    {
        UE_LOG(LogTemp, Display, TEXT("[REINO-P0] Character joined on authoritative host."));
    }
}

void AReinoP0Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindKey(EKeys::H, IE_Pressed, this, &AReinoP0Character::HandleHostInvite);
    PlayerInputComponent->BindKey(EKeys::J, IE_Pressed, this, &AReinoP0Character::HandleRedeemInvite);
    PlayerInputComponent->BindKey(EKeys::P, IE_Pressed, this, &AReinoP0Character::HandlePulse);
    PlayerInputComponent->BindKey(EKeys::N, IE_Pressed, this, &AReinoP0Character::HandleAddNode);
    PlayerInputComponent->BindKey(EKeys::K, IE_Pressed, this, &AReinoP0Character::HandleSave);
}

void AReinoP0Character::HandleHostInvite()
{
    if (!HasAuthority())
    {
        return;
    }

    if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
    {
        GM->IssueInvite(this);
    }
}

void AReinoP0Character::HandleRedeemInvite()
{
    AReinoRealmState* RealmState = GetWorld() ? GetWorld()->GetGameState<AReinoRealmState>() : nullptr;
    if (!RealmState || RealmState->ActiveInviteCode.IsEmpty())
    {
        return;
    }

    if (HasAuthority())
    {
        if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
        {
            GM->RedeemInvite(this, RealmState->ActiveInviteCode);
        }
    }
    else
    {
        ServerRedeemInvite(RealmState->ActiveInviteCode);
    }
}

void AReinoP0Character::HandlePulse()
{
    if (HasAuthority())
    {
        if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
        {
            GM->CommitPulse(this);
        }
    }
    else
    {
        ServerPulse();
    }
}

void AReinoP0Character::HandleAddNode()
{
    if (HasAuthority())
    {
        if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
        {
            GM->AddNode(this);
        }
    }
    else
    {
        ServerAddNode();
    }
}

void AReinoP0Character::HandleSave()
{
    if (HasAuthority())
    {
        if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
        {
            GM->SaveRealm(this);
        }
    }
    else
    {
        ServerSave();
    }
}

void AReinoP0Character::ServerRedeemInvite_Implementation(const FString& Code)
{
    if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
    {
        GM->RedeemInvite(this, Code);
    }
}

void AReinoP0Character::ServerPulse_Implementation()
{
    if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
    {
        GM->CommitPulse(this);
    }
}

void AReinoP0Character::ServerAddNode_Implementation()
{
    if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
    {
        GM->AddNode(this);
    }
}

void AReinoP0Character::ServerSave_Implementation()
{
    if (AReinoP0GameMode* GM = GetWorld()->GetAuthGameMode<AReinoP0GameMode>())
    {
        GM->SaveRealm(this);
    }
}

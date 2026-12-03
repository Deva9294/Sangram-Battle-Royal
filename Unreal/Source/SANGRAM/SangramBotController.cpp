#include "SangramBotController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ASangramBotController::ASangramBotController()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.25f;
}

void ASangramBotController::BeginPlay()
{
    Super::BeginPlay();
}

void ASangramBotController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    APawn* BotPawn = GetPawn();
    if (!BotPawn) return;

    ThinkAccumulator += DeltaSeconds;
    if (ThinkAccumulator < 0.25f) return;
    ThinkAccumulator = 0.0f;

    if (!TargetPawn || TargetPawn->IsActorBeingDestroyed())
    {
        TargetPawn = UGameplayStatics::GetPlayerPawn(this, 0);
        NextShotTime = 0.0f;
    }
    if (!TargetPawn || TargetPawn->IsActorBeingDestroyed()) return;

    const float Distance = FVector::Dist2D(BotPawn->GetActorLocation(), TargetPawn->GetActorLocation());
    if (Distance > DetectionRadius)
    {
        StopMovement();
        ClearFocus(EAIFocusPriority::Gameplay);
        return;
    }

    SetFocus(TargetPawn, EAIFocusPriority::Gameplay);

    if (Distance > PreferredDistance)
    {
        MoveToActor(TargetPawn, PreferredDistance * 0.8f, true, true, true, nullptr, true);
        return;
    }

    StopMovement();

    FVector EyeLocation;
    FRotator EyeRotation;
    BotPawn->GetActorEyesViewPoint(EyeLocation, EyeRotation);

    const FVector TargetLocation = TargetPawn->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SangramBotShot), true, BotPawn);
    FHitResult Hit;
    const bool bHasLineOfSight = GetWorld()->LineTraceSingleByChannel(
        Hit, EyeLocation, TargetLocation, ECC_Visibility, QueryParams);

    if (bHasLineOfSight && Hit.GetActor() == TargetPawn && GetWorld()->GetTimeSeconds() >= NextShotTime)
    {
        UGameplayStatics::ApplyDamage(TargetPawn, ShotDamage, this, BotPawn, nullptr);
        NextShotTime = GetWorld()->GetTimeSeconds() + ShotInterval;
    }
}
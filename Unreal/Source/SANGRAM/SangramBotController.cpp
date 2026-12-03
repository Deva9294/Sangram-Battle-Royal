#include "SangramBotController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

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
    if (ThinkAccumulator < 0.5f) return;
    ThinkAccumulator = 0.0f;

    if (!TargetPawn || TargetPawn->IsActorBeingDestroyed())
    {
        TargetPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    }
    if (!TargetPawn) return;

    const float Distance = FVector::Dist2D(BotPawn->GetActorLocation(), TargetPawn->GetActorLocation());
    if (Distance > DetectionRadius)
    {
        StopMovement();
        return;
    }

    if (Distance > PreferredDistance)
    {
        MoveToActor(TargetPawn, PreferredDistance * 0.8f, true, true, true, nullptr, true);
    }
    else
    {
        StopMovement();
        SetFocus(TargetPawn);
    }
}
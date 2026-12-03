#include "SangramSafeZone.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

ASangramSafeZone::ASangramSafeZone()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.1f;
}

void ASangramSafeZone::BeginPlay()
{
    Super::BeginPlay();
    CurrentRadius = FMath::Max(MinimumRadius, InitialRadius);
}

void ASangramSafeZone::StartShrinking()
{
    bShrinking = true;
    ElapsedShrinkTime = 0.0f;
}

void ASangramSafeZone::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (bShrinking && ShrinkDuration > 0.0f && CurrentRadius > MinimumRadius)
    {
        ElapsedShrinkTime = FMath::Min(ElapsedShrinkTime + DeltaSeconds, ShrinkDuration);
        const float Alpha = ElapsedShrinkTime / ShrinkDuration;
        CurrentRadius = FMath::Lerp(InitialRadius, MinimumRadius, Alpha);
    }

    DamageAccumulator += DeltaSeconds;
    if (DamageAccumulator >= 1.0f)
    {
        const float DamageStep = DamageAccumulator;
        DamageAccumulator = 0.0f;
        ApplyOutsideDamage();
    }
}

void ASangramSafeZone::ApplyOutsideDamage()
{
    if (!GetWorld()) return;

    TArray<AActor*> Pawns;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APawn::StaticClass(), Pawns);
    const float RadiusSquared = FMath::Square(CurrentRadius);

    for (AActor* Actor : Pawns)
    {
        APawn* Pawn = Cast<APawn>(Actor);
        if (!Pawn || Pawn->IsActorBeingDestroyed()) continue;

        const FVector Offset = Pawn->GetActorLocation() - GetActorLocation();
        const float DistanceSquared2D = FVector2D(Offset.X, Offset.Y).SizeSquared();
        if (DistanceSquared2D > RadiusSquared)
        {
            UGameplayStatics::ApplyDamage(Pawn, DamagePerSecondOutside, nullptr, this, nullptr);
        }
    }
}
#include "SangramWeaponComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "Engine/DamageEvents.h"

USangramWeaponComponent::USangramWeaponComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool USangramWeaponComponent::Fire()
{
    AActor* Owner = GetOwner();
    UWorld* World = GetWorld();
    if (!Owner || !World || AmmoInMagazine <= 0) return false;

    const double Now = World->GetTimeSeconds();
    if (Now - LastShotTime < FMath::Max(0.03f, SecondsPerShot)) return false;

    FVector ViewLocation;
    FRotator ViewRotation;
    if (const APawn* Pawn = Cast<APawn>(Owner))
    {
        if (AController* Controller = Pawn->GetController())
        {
            Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
        }
        else
        {
            Owner->GetActorEyesViewPoint(ViewLocation, ViewRotation);
        }
    }
    else
    {
        Owner->GetActorEyesViewPoint(ViewLocation, ViewRotation);
    }

    const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * Range;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SangramWeaponTrace), true, Owner);
    FHitResult Hit;
    --AmmoInMagazine;
    LastShotTime = Now;

    if (World->LineTraceSingleByChannel(Hit, ViewLocation, TraceEnd, ECC_Visibility, Params))
    {
        if (AActor* HitActor = Hit.GetActor())
        {
            FPointDamageEvent DamageEvent(Damage, Hit, ViewRotation.Vector(), nullptr);
            HitActor->TakeDamage(Damage, DamageEvent, Cast<APawn>(Owner) ? Cast<APawn>(Owner)->GetController() : nullptr, Owner);
        }
    }
    return true;
}

void USangramWeaponComponent::Reload()
{
    if (AmmoInMagazine >= MagazineCapacity || ReserveAmmo <= 0) return;

    const int32 Needed = MagazineCapacity - AmmoInMagazine;
    const int32 Loaded = FMath::Min(Needed, ReserveAmmo);
    AmmoInMagazine += Loaded;
    ReserveAmmo -= Loaded;
}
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
            APawn* InstigatorPawn = Cast<APawn>(Owner);
            HitActor->TakeDamage(Damage, DamageEvent, InstigatorPawn ? InstigatorPawn->GetController() : nullptr, Owner);
        }
    }

    OnAmmoChanged.Broadcast(AmmoInMagazine, ReserveAmmo);
    return true;
}

void USangramWeaponComponent::Reload()
{
    if (AmmoInMagazine >= MagazineCapacity || ReserveAmmo <= 0) return;

    const int32 Needed = MagazineCapacity - AmmoInMagazine;
    const int32 Loaded = FMath::Min(Needed, ReserveAmmo);
    AmmoInMagazine += Loaded;
    ReserveAmmo -= Loaded;
    OnAmmoChanged.Broadcast(AmmoInMagazine, ReserveAmmo);
}

int32 USangramWeaponComponent::AddReserveAmmo(int32 Amount)
{
    if (Amount <= 0) return 0;

    const int32 PreviousAmmo = ReserveAmmo;
    ReserveAmmo = FMath::Clamp(ReserveAmmo + Amount, 0, MaximumReserveAmmo);
    const int32 Added = ReserveAmmo - PreviousAmmo;
    if (Added > 0)
    {
        OnAmmoChanged.Broadcast(AmmoInMagazine, ReserveAmmo);
    }
    return Added;
}

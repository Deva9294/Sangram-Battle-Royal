#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SangramWeaponComponent.generated.h"

UCLASS(ClassGroup=(SANGRAM), meta=(BlueprintSpawnableComponent))
class SANGRAM_API USangramWeaponComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USangramWeaponComponent();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon")
    float Damage = 24.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon")
    float Range = 10000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon")
    int32 MagazineCapacity = 30;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon")
    float SecondsPerShot = 0.12f;

    UPROPERTY(BlueprintReadOnly, Category="Weapon")
    int32 AmmoInMagazine = 30;

    UPROPERTY(BlueprintReadOnly, Category="Weapon")
    int32 ReserveAmmo = 120;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    bool Fire();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void Reload();

private:
    double LastShotTime = -1000.0;
};
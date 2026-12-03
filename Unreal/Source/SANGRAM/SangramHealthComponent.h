#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SangramHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSangramHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSangramDied);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSangramCombatantDied, AActor*, Combatant);

UCLASS(ClassGroup=(SANGRAM), meta=(BlueprintSpawnableComponent))
class SANGRAM_API USangramHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USangramHealthComponent();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Health")
    float MaxHealth = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category="Health")
    float CurrentHealth = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category="Health")
    bool bIsDead = false;

    UPROPERTY(BlueprintAssignable, Category="Health")
    FSangramHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category="Health")
    FSangramDied OnDied;

    UPROPERTY(BlueprintAssignable, Category="Health")
    FSangramCombatantDied OnCombatantDied;

    UFUNCTION(BlueprintCallable, Category="Health")
    void ApplyDamage(float DamageAmount);

    UFUNCTION(BlueprintCallable, Category="Health")
    void RestoreHealth(float HealAmount);

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void HandleAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
        AController* InstigatedBy, AActor* DamageCauser);
};
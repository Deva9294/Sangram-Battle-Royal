#include "SangramHealthComponent.h"
#include "GameFramework/Actor.h"

USangramHealthComponent::USangramHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USangramHealthComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = FMath::Max(1.0f, MaxHealth);
    if (AActor* Owner = GetOwner())
    {
        Owner->OnTakeAnyDamage.AddDynamic(this, &USangramHealthComponent::HandleAnyDamage);
    }
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void USangramHealthComponent::HandleAnyDamage(AActor* DamagedActor, float Damage,
    const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
    ApplyDamage(Damage);
}

void USangramHealthComponent::ApplyDamage(float DamageAmount)
{
    if (bIsDead || DamageAmount <= 0.0f) return;

    CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

    if (CurrentHealth <= 0.0f)
    {
        bIsDead = true;
        OnDied.Broadcast();
        OnCombatantDied.Broadcast(GetOwner());
    }
}

void USangramHealthComponent::RestoreHealth(float HealAmount)
{
    if (bIsDead || HealAmount <= 0.0f) return;

    CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}
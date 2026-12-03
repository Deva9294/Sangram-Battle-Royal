#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SangramLootPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class ESangramLootType : uint8
{
    Health,
    Ammo
};

UCLASS()
class SANGRAM_API ASangramLootPickup : public AActor
{
    GENERATED_BODY()

public:
    ASangramLootPickup();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Loot")
    TObjectPtr<USphereComponent> PickupCollision;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Loot")
    TObjectPtr<UStaticMeshComponent> PickupVisual;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Loot")
    ESangramLootType LootType = ESangramLootType::Ammo;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Loot", meta=(ClampMin="1"))
    int32 Amount = 30;

protected:
    UFUNCTION()
    void HandlePickupOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
};

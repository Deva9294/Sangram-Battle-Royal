#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SangramSafeZone.generated.h"

UCLASS()
class SANGRAM_API ASangramSafeZone : public AActor
{
    GENERATED_BODY()

public:
    ASangramSafeZone();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Safe Zone")
    float InitialRadius = 12000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Safe Zone")
    float MinimumRadius = 1500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Safe Zone")
    float ShrinkDuration = 600.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Safe Zone")
    float DamagePerSecondOutside = 5.0f;

    UPROPERTY(BlueprintReadOnly, Category="Safe Zone")
    float CurrentRadius = 12000.0f;

    UFUNCTION(BlueprintCallable, Category="Safe Zone")
    void StartShrinking();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    bool bShrinking = false;
    float ElapsedShrinkTime = 0.0f;
    float DamageAccumulator = 0.0f;
    void ApplyOutsideDamage();
};
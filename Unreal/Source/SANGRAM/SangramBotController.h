#pragma once

#include "CoreMinimal.h"
#include "AIController.h"

class APawn;
#include "SangramBotController.generated.h"

UCLASS()
class SANGRAM_API ASangramBotController : public AAIController
{
    GENERATED_BODY()

public:
    ASangramBotController();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditDefaultsOnly, Category="Bot")
    float DetectionRadius = 5000.0f;

    UPROPERTY(EditDefaultsOnly, Category="Bot")
    float PreferredDistance = 700.0f;

    UPROPERTY(EditDefaultsOnly, Category="Bot Combat")
    float ShotDamage = 8.0f;

    UPROPERTY(EditDefaultsOnly, Category="Bot Combat")
    float ShotInterval = 0.9f;

private:
    float ThinkAccumulator = 0.0f;
    float NextShotTime = 0.0f;

    UPROPERTY()
    TObjectPtr<APawn> TargetPawn;
};

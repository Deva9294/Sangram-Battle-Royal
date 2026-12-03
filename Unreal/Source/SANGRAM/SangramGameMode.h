#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SangramGameMode.generated.h"

UENUM(BlueprintType)
enum class ESangramMatchState : uint8
{
    Waiting,
    InProgress,
    Finished
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSangramMatchFinished, AActor*, Winner, int32, FinalAliveCount);

UCLASS()
class SANGRAM_API ASangramGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ASangramGameMode();

    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category="Bots", meta=(ClampMin="0", ClampMax="32"))
    int32 PracticeBotCount = 6;

    UPROPERTY(EditDefaultsOnly, Category="Bots", meta=(ClampMin="100.0"))
    float PracticeBotSpawnRadius = 520.0f;

    UPROPERTY(BlueprintReadOnly, Category="Match")
    ESangramMatchState MatchState = ESangramMatchState::Waiting;

    UPROPERTY(BlueprintReadOnly, Category="Match")
    int32 AliveCombatantCount = 0;

    UPROPERTY(BlueprintReadOnly, Category="Match")
    AActor* Winner = nullptr;

    UPROPERTY(BlueprintAssignable, Category="Match")
    FSangramMatchFinished OnMatchFinished;

    UFUNCTION(BlueprintCallable, Category="Match")
    void RegisterCombatant(AActor* Combatant);

    UFUNCTION(BlueprintCallable, Category="Match")
    void StartBattle();

    UFUNCTION(BlueprintCallable, Category="Match")
    void EliminateCombatant(AActor* Combatant);

private:
    UPROPERTY()
    TArray<TObjectPtr<AActor>> AliveCombatants;

    UFUNCTION()
    void HandleActorSpawned(AActor* SpawnedActor);

    UFUNCTION()
    void HandleCombatantDied(AActor* Combatant);

    void CheckForMatchWinner();
};

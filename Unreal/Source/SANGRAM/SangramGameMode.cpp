#include "SangramGameMode.h"
#include "SangramCharacter.h"
#include "SangramHealthComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"

ASangramGameMode::ASangramGameMode()
{
    DefaultPawnClass = ASangramCharacter::StaticClass();
}

void ASangramGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (UWorld* World = GetWorld())
    {
        World->AddOnActorSpawnedHandler(
            FOnActorSpawned::FDelegate::CreateUObject(this, &ASangramGameMode::HandleActorSpawned));

        for (TActorIterator<APawn> It(World); It; ++It)
        {
            RegisterCombatant(*It);
        }
    }
}

void ASangramGameMode::HandleActorSpawned(AActor* SpawnedActor)
{
    if (SpawnedActor && SpawnedActor->IsA<APawn>())
    {
        RegisterCombatant(SpawnedActor);
    }
}

void ASangramGameMode::RegisterCombatant(AActor* Combatant)
{
    if (!IsValid(Combatant) || AliveCombatants.Contains(Combatant))
    {
        return;
    }

    USangramHealthComponent* Health = Combatant->FindComponentByClass<USangramHealthComponent>();
    if (!Health || Health->bIsDead)
    {
        return;
    }

    AliveCombatants.Add(Combatant);
    AliveCombatantCount = AliveCombatants.Num();
    Health->OnCombatantDied.AddDynamic(this, &ASangramGameMode::HandleCombatantDied);

    // Start the first playable round as soon as the player and at least one
    // other living pawn have registered. This also covers bots spawned after BeginPlay.
    if (MatchState == ESangramMatchState::Waiting && AliveCombatants.Num() >= 2)
    {
        StartBattle();
    }
}

void ASangramGameMode::StartBattle()
{
    if (MatchState != ESangramMatchState::Waiting || AliveCombatantCount < 2)
    {
        return;
    }

    Winner = nullptr;
    MatchState = ESangramMatchState::InProgress;
}

void ASangramGameMode::HandleCombatantDied(AActor* Combatant)
{
    EliminateCombatant(Combatant);
}

void ASangramGameMode::EliminateCombatant(AActor* Combatant)
{
    if (!Combatant || !AliveCombatants.Remove(Combatant))
    {
        return;
    }

    AliveCombatantCount = AliveCombatants.Num();
    if (MatchState == ESangramMatchState::InProgress)
    {
        CheckForMatchWinner();
    }
}

void ASangramGameMode::CheckForMatchWinner()
{
    if (AliveCombatantCount > 1)
    {
        return;
    }

    Winner = AliveCombatants.Num() == 1 ? AliveCombatants[0] : nullptr;
    MatchState = ESangramMatchState::Finished;
    OnMatchFinished.Broadcast(Winner, AliveCombatantCount);
}

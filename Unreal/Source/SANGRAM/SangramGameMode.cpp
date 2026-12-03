#include "SangramGameMode.h"
#include "SangramCharacter.h"
#include "SangramBotController.h"
#include "SangramHealthComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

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

        // A small offline practice match is spawned automatically so the
        // project is playable without a backend or manually placed bot actors.
        APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
        FVector Center = PlayerPawn ? PlayerPawn->GetActorLocation() : FVector::ZeroVector;
        Center.Z = PlayerPawn ? Center.Z : 120.0f;

        for (int32 Index = 0; Index < PracticeBotCount; ++Index)
        {
            const float Angle = (2.0f * PI * Index) / FMath::Max(1, PracticeBotCount);
            const FVector Offset(FMath::Cos(Angle) * PracticeBotSpawnRadius,
                                 FMath::Sin(Angle) * PracticeBotSpawnRadius, 0.0f);
            FActorSpawnParameters SpawnParams;
            SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
            ASangramCharacter* Bot = World->SpawnActor<ASangramCharacter>(
                ASangramCharacter::StaticClass(), Center + Offset, FRotator::ZeroRotator, SpawnParams);
            if (Bot)
            {
                Bot->AIControllerClass = ASangramBotController::StaticClass();
                Bot->AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
                Bot->SpawnDefaultController();
            }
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

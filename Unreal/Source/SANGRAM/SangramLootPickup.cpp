#include "SangramLootPickup.h"
#include "SangramCharacter.h"
#include "SangramHealthComponent.h"
#include "SangramWeaponComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ASangramLootPickup::ASangramLootPickup()
{
    PrimaryActorTick.bCanEverTick = false;

    PickupCollision = CreateDefaultSubobject<USphereComponent>(TEXT("PickupCollision"));
    SetRootComponent(PickupCollision);
    PickupCollision->InitSphereRadius(105.0f);
    PickupCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    PickupCollision->SetCollisionObjectType(ECC_WorldDynamic);
    PickupCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
    PickupCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    PickupCollision->SetGenerateOverlapEvents(true);
    PickupCollision->OnComponentBeginOverlap.AddDynamic(this, &ASangramLootPickup::HandlePickupOverlap);

    PickupVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupVisual"));
    PickupVisual->SetupAttachment(PickupCollision);
    PickupVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    PickupVisual->SetRelativeScale3D(FVector(0.65f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded())
    {
        PickupVisual->SetStaticMesh(SphereMesh.Object);
    }
}

void ASangramLootPickup::HandlePickupOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    ASangramCharacter* Character = Cast<ASangramCharacter>(OtherActor);
    if (!Character) return;

    bool bConsumed = false;
    if (LootType == ESangramLootType::Health)
    {
        USangramHealthComponent* Health = Character->FindComponentByClass<USangramHealthComponent>();
        if (Health && !Health->bIsDead && Health->CurrentHealth < Health->MaxHealth)
        {
            Health->RestoreHealth(static_cast<float>(Amount));
            bConsumed = true;
        }
    }
    else
    {
        USangramWeaponComponent* Weapon = Character->FindComponentByClass<USangramWeaponComponent>();
        if (Weapon)
        {
            bConsumed = Weapon->AddReserveAmmo(Amount) > 0;
        }
    }

    if (bConsumed)
    {
        Destroy();
    }
}

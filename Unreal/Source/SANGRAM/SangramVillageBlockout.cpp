#include "SangramVillageBlockout.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ASangramVillageBlockout::ASangramVillageBlockout()
{
    PrimaryActorTick.bCanEverTick = false;

    USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> BlockoutMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (!CubeMesh.Succeeded()) return;

    auto AddBlock = [this, &CubeMesh, &BlockoutMaterial](const TCHAR* Name, const FVector& Location, const FVector& Scale)
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(FName(Name));
        Part->SetupAttachment(RootComponent);
        Part->SetStaticMesh(CubeMesh.Object);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Part->SetCollisionProfileName(TEXT("BlockAll"));
        Part->SetMobility(EComponentMobility::Static);
        if (BlockoutMaterial.Succeeded())
        {
            Part->SetMaterial(0, BlockoutMaterial.Object);
        }
    };

    // 200 m x 200 m first-slice footprint: road, market lane and field pads.
    AddBlock(TEXT("Ground"), FVector(0, 0, -65), FVector(200, 200, 0.5f));
    AddBlock(TEXT("MainRoad"), FVector(0, 0, -28), FVector(140, 2.2f, 0.08f));
    AddBlock(TEXT("MarketLane"), FVector(0, 5100, -27), FVector(70, 0.85f, 0.07f));
    AddBlock(TEXT("FieldPadWest"), FVector(-12500, 6500, -34), FVector(60, 50, 0.05f));
    AddBlock(TEXT("FieldPadEast"), FVector(12500, -6500, -34), FVector(60, 50, 0.05f));

    // Kesla Bazaar: compact shop shells on both sides of the main lane.
    AddBlock(TEXT("TeaStallShell"), FVector(-4200, 2800, 95), FVector(1.8f, 1.5f, 1.6f));
    AddBlock(TEXT("RepairShopShell"), FVector(-800, 3100, 120), FVector(2.2f, 1.7f, 2.1f));
    AddBlock(TEXT("GeneralStoreShell"), FVector(3100, 3000, 105), FVector(2.0f, 1.6f, 1.8f));
    AddBlock(TEXT("BusStopCanopy"), FVector(6500, 1200, 175), FVector(2.6f, 1.2f, 0.12f));
    AddBlock(TEXT("BusStopPillarA"), FVector(4300, 1200, 70), FVector(0.12f, 0.12f, 1.4f));
    AddBlock(TEXT("BusStopPillarB"), FVector(8700, 1200, 70), FVector(0.12f, 0.12f, 1.4f));

    // Hamlet edge and farm-side cover. Replace these primitives with licensed art.
    AddBlock(TEXT("HamletHouseA"), FVector(-8500, -3800, 115), FVector(2.4f, 2.0f, 2.0f));
    AddBlock(TEXT("HamletHouseB"), FVector(-11800, -6800, 100), FVector(2.0f, 1.8f, 1.8f));
    AddBlock(TEXT("BoundaryWallNorth"), FVector(-9200, -1000, 45), FVector(4.8f, 0.12f, 0.8f));
    AddBlock(TEXT("BoundaryWallEast"), FVector(-4300, -4200, 45), FVector(0.12f, 3.2f, 0.8f));
    AddBlock(TEXT("FarmShed"), FVector(10800, 7200, 110), FVector(2.8f, 2.2f, 1.9f));
    AddBlock(TEXT("Godown"), FVector(14300, 3800, 150), FVector(3.0f, 2.4f, 2.6f));

    // Low cover blocks for close, medium and long-range combat tests.
    AddBlock(TEXT("CoverCrateA"), FVector(-2600, -400, 55), FVector(0.65f, 0.65f, 0.55f));
    AddBlock(TEXT("CoverCrateB"), FVector(1800, -1600, 55), FVector(0.65f, 0.65f, 0.55f));
    AddBlock(TEXT("CoverSackStack"), FVector(5200, -3400, 75), FVector(1.1f, 0.55f, 0.75f));
    AddBlock(TEXT("RoadBarrierA"), FVector(-7000, 200, 65), FVector(0.9f, 0.22f, 0.65f));
    AddBlock(TEXT("RoadBarrierB"), FVector(7000, 200, 65), FVector(0.9f, 0.22f, 0.65f));
}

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

    // 2 km test footprint: central paved road, packed-earth apron and field pads.
    AddBlock(TEXT("Ground"), FVector(0, 0, -65), FVector(20, 20, 0.5f));
    AddBlock(TEXT("MainRoad"), FVector(0, 0, -28), FVector(14, 2.2f, 0.08f));
    AddBlock(TEXT("MarketLane"), FVector(0, 510, -27), FVector(7, 0.85f, 0.07f));
    AddBlock(TEXT("FieldPadWest"), FVector(-1250, 650, -34), FVector(6, 5, 0.05f));
    AddBlock(TEXT("FieldPadEast"), FVector(1250, -650, -34), FVector(6, 5, 0.05f));

    // Kesla Bazaar: compact shop shells on both sides of the main lane.
    AddBlock(TEXT("TeaStallShell"), FVector(-420, 280, 95), FVector(1.8f, 1.5f, 1.6f));
    AddBlock(TEXT("RepairShopShell"), FVector(-80, 310, 120), FVector(2.2f, 1.7f, 2.1f));
    AddBlock(TEXT("GeneralStoreShell"), FVector(310, 300, 105), FVector(2.0f, 1.6f, 1.8f));
    AddBlock(TEXT("BusStopCanopy"), FVector(650, 120, 175), FVector(2.6f, 1.2f, 0.12f));
    AddBlock(TEXT("BusStopPillarA"), FVector(430, 120, 70), FVector(0.12f, 0.12f, 1.4f));
    AddBlock(TEXT("BusStopPillarB"), FVector(870, 120, 70), FVector(0.12f, 0.12f, 1.4f));

    // Hamlet edge and farm-side cover. Replace these primitives with licensed art.
    AddBlock(TEXT("HamletHouseA"), FVector(-850, -380, 115), FVector(2.4f, 2.0f, 2.0f));
    AddBlock(TEXT("HamletHouseB"), FVector(-1180, -680, 100), FVector(2.0f, 1.8f, 1.8f));
    AddBlock(TEXT("BoundaryWallNorth"), FVector(-920, -100, 45), FVector(4.8f, 0.12f, 0.8f));
    AddBlock(TEXT("BoundaryWallEast"), FVector(-430, -420, 45), FVector(0.12f, 3.2f, 0.8f));
    AddBlock(TEXT("FarmShed"), FVector(1080, 720, 110), FVector(2.8f, 2.2f, 1.9f));
    AddBlock(TEXT("Godown"), FVector(1430, 380, 150), FVector(3.0f, 2.4f, 2.6f));

    // Low cover blocks for close, medium and long-range combat tests.
    AddBlock(TEXT("CoverCrateA"), FVector(-260, -40, 55), FVector(0.65f, 0.65f, 0.55f));
    AddBlock(TEXT("CoverCrateB"), FVector(180, -160, 55), FVector(0.65f, 0.65f, 0.55f));
    AddBlock(TEXT("CoverSackStack"), FVector(520, -340, 75), FVector(1.1f, 0.55f, 0.75f));
    AddBlock(TEXT("RoadBarrierA"), FVector(-700, 20, 65), FVector(0.9f, 0.22f, 0.65f));
    AddBlock(TEXT("RoadBarrierB"), FVector(700, 20, 65), FVector(0.9f, 0.22f, 0.65f));
}

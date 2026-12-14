#include "RKBuildingActor.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ARKBuildingActor::ARKBuildingActor()
{
    PrimaryActorTick.bCanEverTick = false;

    BuildingMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
    SetRootComponent(BuildingMesh);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        BuildingMesh->SetStaticMesh(CubeMesh.Object);
    }

    BuildingMesh->SetCollisionProfileName(TEXT("BlockAll"));
    BuildingMesh->SetMobility(EComponentMobility::Movable);
}

void ARKBuildingActor::InitializeBuilding(
    const FRKBuildingDefinition& Definition,
    const FGuid& InBuildingId)
{
    BuildingType = Definition.Type;
    BuildingId = InBuildingId;
    Footprint = FIntPoint(
        FMath::Clamp(Definition.FootprintX, 1, 16),
        FMath::Clamp(Definition.FootprintY, 1, 16));

    // The engine's basic cube is 100 cm wide. One grid cell is 200 cm.
    SetActorScale3D(FVector(
        static_cast<float>(Footprint.X) * 2.0f,
        static_cast<float>(Footprint.Y) * 2.0f,
        1.0f));
}

void ARKBuildingActor::SetAssignedWorkers(int32 WorkerCount)
{
    AssignedWorkers = FMath::Max(0, WorkerCount);
}

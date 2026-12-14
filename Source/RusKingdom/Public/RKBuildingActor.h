#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RKBuildingTypes.h"
#include "RKBuildingActor.generated.h"

class UStaticMeshComponent;

UCLASS()
class RUSKINGDOM_API ARKBuildingActor : public AActor
{
    GENERATED_BODY()

public:
    ARKBuildingActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Building")
    TObjectPtr<UStaticMeshComponent> BuildingMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Building")
    ERKBuildingType BuildingType = ERKBuildingType::House;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Building")
    FGuid BuildingId;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Building")
    FIntPoint Footprint = FIntPoint(1, 1);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Building")
    int32 AssignedWorkers = 0;

    void SetAssignedWorkers(int32 WorkerCount);
    void InitializeBuilding(const FRKBuildingDefinition& Definition, const FGuid& InBuildingId);
};

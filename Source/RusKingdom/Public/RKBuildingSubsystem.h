#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "RKBuildingTypes.h"
#include "RKBuildingSubsystem.generated.h"

class ARKBuildingActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FRKBuildingPlaced, ERKBuildingType, Type, FGuid, BuildingId);

UCLASS()
class RUSKINGDOM_API URKBuildingSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UPROPERTY(BlueprintAssignable, Category = "Buildings")
    FRKBuildingPlaced OnBuildingPlaced;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Buildings", meta = (ClampMin = "50.0"))
    float GridCellSize = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Buildings")
    FVector GridOrigin = FVector::ZeroVector;

    UFUNCTION(BlueprintPure, Category = "Buildings")
    bool GetDefinition(ERKBuildingType Type, FRKBuildingDefinition& OutDefinition) const;

    UFUNCTION(BlueprintPure, Category = "Buildings")
    FVector SnapLocationToGrid(FVector WorldLocation) const;

    UFUNCTION(BlueprintPure, Category = "Buildings")
    bool CanPlaceBuilding(ERKBuildingType Type, FVector WorldLocation, float YawDegrees = 0.0f) const;

    UFUNCTION(BlueprintCallable, Category = "Buildings")
    ARKBuildingActor* TryPlaceBuilding(ERKBuildingType Type, FVector WorldLocation, float YawDegrees = 0.0f);

    UFUNCTION(BlueprintCallable, Category = "Buildings")
    bool RemoveBuilding(FGuid BuildingId, bool bRefundHalfCost = false);

    UFUNCTION(BlueprintPure, Category = "Buildings")
    int32 GetBuildingCount(ERKBuildingType Type) const;

    UFUNCTION(BlueprintCallable, Category = "Buildings|Workers")
    bool AssignWorkers(FGuid BuildingId, int32 WorkerCount, int32 TotalPopulation);

    UFUNCTION(BlueprintPure, Category = "Buildings|Workers")
    int32 GetAssignedWorkerCount() const;

    UFUNCTION(BlueprintCallable, Category = "Buildings|Workers")
    void ClampWorkerAssignments(int32 TotalPopulation);

    UFUNCTION(BlueprintPure, Category = "Buildings")
    int32 GetHousingCapacityBonus() const;

    UFUNCTION(BlueprintPure, Category = "Buildings|Workers")
    int32 GetWorkersAssignedTo(FGuid BuildingId) const;

    void ExportBuildings(TArray<FRKBuildingSaveData>& OutBuildings) const;
    void ReplaceBuildings(const TArray<FRKBuildingSaveData>& Buildings);

private:
    UPROPERTY()
    TMap<ERKBuildingType, FRKBuildingDefinition> Definitions;

    UPROPERTY()
    TArray<TObjectPtr<ARKBuildingActor>> PlacedBuildings;

    TSet<FIntPoint> OccupiedCells;

    bool GetOccupiedCells(
        const FRKBuildingDefinition& Definition,
        FVector WorldLocation,
        TArray<FIntPoint>& OutCells,
        float YawDegrees = 0.0f) const;

    bool IsAreaFree(const TArray<FIntPoint>& Cells) const;
    void RegisterActor(ARKBuildingActor* Actor);
    void RebuildOccupancy();
    ARKBuildingActor* SpawnFromSave(const FRKBuildingSaveData& Data);
};

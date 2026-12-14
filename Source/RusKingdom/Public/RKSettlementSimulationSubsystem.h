#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "RKSettlementSimulationSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FRKDayAdvanced, int32, NewDay, int32, CurrentPopulation);

UCLASS()
class RUSKINGDOM_API URKSettlementSimulationSubsystem : public UTickableWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override;
    virtual bool IsTickable() const override;

    UPROPERTY(BlueprintAssignable, Category = "Settlement|Simulation")
    FRKDayAdvanced OnDayAdvanced;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settlement|Simulation", meta = (ClampMin = "10.0"))
    float SecondsPerDay = 120.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settlement|Simulation")
    bool bSimulationPaused = false;

    UFUNCTION(BlueprintPure, Category = "Settlement|Simulation")
    int32 GetPopulation() const;

    UFUNCTION(BlueprintPure, Category = "Settlement|Simulation")
    int32 GetDayCount() const;

    UFUNCTION(BlueprintPure, Category = "Settlement|Simulation")
    int32 GetHousingCapacity() const;

    UFUNCTION(BlueprintPure, Category = "Settlement|Simulation")
    float GetDayProgress() const;

    UFUNCTION(BlueprintCallable, Category = "Settlement|Simulation")
    void SetSimulationPaused(bool bPaused);

    void RestoreState(int32 InPopulation, int32 InDayCount);

private:
    UPROPERTY()
    int32 Population = 4;

    UPROPERTY()
    int32 DayCount = 0;

    float DayAccumulator = 0.0f;
    int32 ConsecutiveSurplusDays = 0;

    void AdvanceDay();
};

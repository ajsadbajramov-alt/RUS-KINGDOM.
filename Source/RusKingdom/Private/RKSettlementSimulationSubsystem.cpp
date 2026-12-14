#include "RKSettlementSimulationSubsystem.h"

#include "RKBuildingSubsystem.h"
#include "RKBuildingTypes.h"
#include "RKResourceSubsystem.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"

void URKSettlementSimulationSubsystem::Tick(float DeltaTime)
{
    if (bSimulationPaused || DeltaTime <= 0.0f)
    {
        return;
    }

    DayAccumulator += DeltaTime;
    const float SafeDayLength = FMath::Max(SecondsPerDay, 10.0f);
    while (DayAccumulator >= SafeDayLength)
    {
        DayAccumulator -= SafeDayLength;
        AdvanceDay();
    }
}

TStatId URKSettlementSimulationSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(URKSettlementSimulationSubsystem, STATGROUP_Tickables);
}

bool URKSettlementSimulationSubsystem::IsTickable() const
{
    return !IsTemplate() && GetWorld() != nullptr;
}

int32 URKSettlementSimulationSubsystem::GetPopulation() const
{
    return Population;
}

int32 URKSettlementSimulationSubsystem::GetDayCount() const
{
    return DayCount;
}

int32 URKSettlementSimulationSubsystem::GetHousingCapacity() const
{
    const URKBuildingSubsystem* Buildings = GetWorld()
        ? GetWorld()->GetSubsystem<URKBuildingSubsystem>()
        : nullptr;
    return 4 + (Buildings ? Buildings->GetHousingCapacityBonus() : 0);
}

float URKSettlementSimulationSubsystem::GetDayProgress() const
{
    return FMath::Clamp(
        DayAccumulator / FMath::Max(SecondsPerDay, 10.0f),
        0.0f,
        1.0f);
}

void URKSettlementSimulationSubsystem::SetSimulationPaused(bool bPaused)
{
    bSimulationPaused = bPaused;
}

void URKSettlementSimulationSubsystem::RestoreState(int32 InPopulation, int32 InDayCount)
{
    Population = FMath::Clamp(InPopulation, 0, 100000);
    DayCount = FMath::Max(0, InDayCount);
    DayAccumulator = 0.0f;
    ConsecutiveSurplusDays = 0;
}

void URKSettlementSimulationSubsystem::AdvanceDay()
{
    UWorld* World = GetWorld();
    UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
    URKResourceSubsystem* Resources = GameInstance
        ? GameInstance->GetSubsystem<URKResourceSubsystem>()
        : nullptr;
    URKBuildingSubsystem* Buildings = World
        ? World->GetSubsystem<URKBuildingSubsystem>()
        : nullptr;

    if (!Resources || !Buildings)
    {
        return;
    }

    Buildings->ClampWorkerAssignments(Population);
    TArray<FRKBuildingSaveData> Placed;
    Buildings->ExportBuildings(Placed);

    // Production is calculated from assigned workers and applied once per settlement day.
    for (const FRKBuildingSaveData& Building : Placed)
    {
        const int32 Workers = FMath::Max(0, Building.AssignedWorkers);
        if (Workers == 0)
        {
            continue;
        }

        switch (Building.Type)
        {
        case ERKBuildingType::LumberCamp:
            Resources->TryAdd(ERKResourceType::Wood, Workers * 3);
            break;
        case ERKBuildingType::Farm:
            Resources->TryAdd(ERKResourceType::Food, Workers * 4);
            break;
        case ERKBuildingType::Quarry:
            Resources->TryAdd(ERKResourceType::Stone, Workers * 2);
            break;
        default:
            break;
        }
    }

    // Every resident consumes one food per day. A shortage causes gradual population loss.
    const int32 DailyFoodNeed = Population;
    if (DailyFoodNeed > 0 && !Resources->TrySpend(ERKResourceType::Food, DailyFoodNeed))
    {
        const int32 AvailableFood = Resources->GetAmount(ERKResourceType::Food);
        if (AvailableFood > 0)
        {
            Resources->TrySpend(ERKResourceType::Food, AvailableFood);
        }
        Population = FMath::Max(0, Population - 1);
        ConsecutiveSurplusDays = 0;
    }
    else if (Population < GetHousingCapacity() &&
             Resources->GetAmount(ERKResourceType::Food) >= Population * 2)
    {
        ++ConsecutiveSurplusDays;
        if (ConsecutiveSurplusDays >= 3)
        {
            ++Population;
            ConsecutiveSurplusDays = 0;
        }
    }
    else
    {
        ConsecutiveSurplusDays = 0;
    }

    Buildings->ClampWorkerAssignments(Population);
    DayCount = FMath::Min(DayCount + 1, MAX_int32);
    OnDayAdvanced.Broadcast(DayCount, Population);
}

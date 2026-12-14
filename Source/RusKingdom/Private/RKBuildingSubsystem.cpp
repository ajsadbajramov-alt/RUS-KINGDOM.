#include "RKBuildingSubsystem.h"

#include "RKBuildingActor.h"
#include "RKResourceSubsystem.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"

namespace
{
    FRKResourceAmount MakeCost(ERKResourceType Type, int32 Amount)
    {
        FRKResourceAmount Item;
        Item.Type = Type;
        Item.Amount = Amount;
        return Item;
    }
}

void URKBuildingSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    Definitions.Reset();

    FRKBuildingDefinition House;
    House.Type = ERKBuildingType::House;
    House.DisplayName = FText::FromString(TEXT("Деревянный дом"));
    House.FootprintX = 2;
    House.FootprintY = 2;
    House.HousingCapacity = 4;
    House.Cost = { MakeCost(ERKResourceType::Wood, 30), MakeCost(ERKResourceType::Food, 5) };
    Definitions.Add(House.Type, House);

    FRKBuildingDefinition LumberCamp;
    LumberCamp.Type = ERKBuildingType::LumberCamp;
    LumberCamp.DisplayName = FText::FromString(TEXT("Лесной промысел"));
    LumberCamp.FootprintX = 2;
    LumberCamp.FootprintY = 2;
    LumberCamp.Cost = { MakeCost(ERKResourceType::Wood, 20) };
    Definitions.Add(LumberCamp.Type, LumberCamp);

    FRKBuildingDefinition Farm;
    Farm.Type = ERKBuildingType::Farm;
    Farm.DisplayName = FText::FromString(TEXT("Ферма"));
    Farm.FootprintX = 3;
    Farm.FootprintY = 2;
    Farm.Cost = { MakeCost(ERKResourceType::Wood, 15), MakeCost(ERKResourceType::Stone, 5) };
    Definitions.Add(Farm.Type, Farm);

    FRKBuildingDefinition Quarry;
    Quarry.Type = ERKBuildingType::Quarry;
    Quarry.DisplayName = FText::FromString(TEXT("Каменоломня"));
    Quarry.FootprintX = 2;
    Quarry.FootprintY = 3;
    Quarry.Cost = { MakeCost(ERKResourceType::Wood, 15), MakeCost(ERKResourceType::Food, 5) };
    Definitions.Add(Quarry.Type, Quarry);

    FRKBuildingDefinition Storage;
    Storage.Type = ERKBuildingType::Storage;
    Storage.DisplayName = FText::FromString(TEXT("Склад"));
    Storage.FootprintX = 2;
    Storage.FootprintY = 2;
    Storage.Cost = { MakeCost(ERKResourceType::Wood, 25), MakeCost(ERKResourceType::Stone, 10) };
    Definitions.Add(Storage.Type, Storage);
}

void URKBuildingSubsystem::Deinitialize()
{
    PlacedBuildings.Reset();
    OccupiedCells.Reset();
    Definitions.Reset();
    Super::Deinitialize();
}

bool URKBuildingSubsystem::GetDefinition(
    ERKBuildingType Type,
    FRKBuildingDefinition& OutDefinition) const
{
    if (const FRKBuildingDefinition* Found = Definitions.Find(Type))
    {
        OutDefinition = *Found;
        return true;
    }
    return false;
}

FVector URKBuildingSubsystem::SnapLocationToGrid(FVector WorldLocation) const
{
    const float SafeCellSize = FMath::Max(GridCellSize, 50.0f);
    const float X = GridOrigin.X + FMath::GridSnap(WorldLocation.X - GridOrigin.X, SafeCellSize);
    const float Y = GridOrigin.Y + FMath::GridSnap(WorldLocation.Y - GridOrigin.Y, SafeCellSize);
    return FVector(X, Y, WorldLocation.Z);
}

bool URKBuildingSubsystem::GetOccupiedCells(
    const FRKBuildingDefinition& Definition,
    FVector WorldLocation,
    TArray<FIntPoint>& OutCells,
    float YawDegrees) const
{
    OutCells.Reset();

    if (GridCellSize < 50.0f ||
        Definition.FootprintX < 1 || Definition.FootprintY < 1 ||
        Definition.FootprintX > 16 || Definition.FootprintY > 16)
    {
        return false;
    }

    const FVector Snapped = SnapLocationToGrid(WorldLocation);
    const int32 CenterX = FMath::RoundToInt((Snapped.X - GridOrigin.X) / GridCellSize);
    const int32 CenterY = FMath::RoundToInt((Snapped.Y - GridOrigin.Y) / GridCellSize);
    const float NormalizedYaw = FMath::Abs(FMath::Fmod(YawDegrees, 180.0f));
    const bool bQuarterTurn = FMath::IsNearlyEqual(NormalizedYaw, 90.0f, 0.1f);
    const int32 SizeX = bQuarterTurn ? Definition.FootprintY : Definition.FootprintX;
    const int32 SizeY = bQuarterTurn ? Definition.FootprintX : Definition.FootprintY;
    const int32 StartX = -(SizeX / 2);
    const int32 StartY = -(SizeY / 2);

    OutCells.Reserve(SizeX * SizeY);
    for (int32 X = 0; X < SizeX; ++X)
    {
        for (int32 Y = 0; Y < SizeY; ++Y)
        {
            OutCells.Add(FIntPoint(CenterX + StartX + X, CenterY + StartY + Y));
        }
    }
    return true;
}

bool URKBuildingSubsystem::IsAreaFree(const TArray<FIntPoint>& Cells) const
{
    for (const FIntPoint& Cell : Cells)
    {
        if (OccupiedCells.Contains(Cell))
        {
            return false;
        }
    }
    return true;
}

bool URKBuildingSubsystem::CanPlaceBuilding(ERKBuildingType Type, FVector WorldLocation, float YawDegrees) const
{
    FRKBuildingDefinition Definition;
    if (!GetDefinition(Type, Definition))
    {
        return false;
    }

    TArray<FIntPoint> Cells;
    const float SnappedYaw = FMath::GridSnap(YawDegrees, 90.0f);
    return GetOccupiedCells(Definition, WorldLocation, Cells, SnappedYaw) && IsAreaFree(Cells);
}

ARKBuildingActor* URKBuildingSubsystem::TryPlaceBuilding(
    ERKBuildingType Type,
    FVector WorldLocation,
    float YawDegrees)
{
    FRKBuildingDefinition Definition;
    if (!GetDefinition(Type, Definition))
    {
        return nullptr;
    }

    const float SnappedYaw = FMath::GridSnap(YawDegrees, 90.0f);
    TArray<FIntPoint> Cells;
    if (!GetWorld() || !GetOccupiedCells(Definition, WorldLocation, Cells, SnappedYaw) || !IsAreaFree(Cells))
    {
        return nullptr;
    }

    UGameInstance* GameInstance = GetWorld() ? GetWorld()->GetGameInstance() : nullptr;
    URKResourceSubsystem* Resources = GameInstance
        ? GameInstance->GetSubsystem<URKResourceSubsystem>()
        : nullptr;

    if (!Resources || !Resources->TrySpendBundle(Definition.Cost))
    {
        return nullptr;
    }

    const FVector Snapped = SnapLocationToGrid(WorldLocation);
    const FTransform SpawnTransform(
        FRotator(0.0f, SnappedYaw, 0.0f),
        Snapped,
        FVector::OneVector);

    ARKBuildingActor* Building = GetWorld()->SpawnActor<ARKBuildingActor>(
        ARKBuildingActor::StaticClass(), SpawnTransform);

    if (!Building)
    {
        // Refund if spawning unexpectedly fails.
        for (const FRKResourceAmount& CostItem : Definition.Cost)
        {
            Resources->TryAdd(CostItem.Type, CostItem.Amount);
        }
        return nullptr;
    }

    Building->InitializeBuilding(Definition, FGuid::NewGuid());
    RegisterActor(Building);
    for (const FIntPoint& Cell : Cells)
    {
        OccupiedCells.Add(Cell);
    }

    OnBuildingPlaced.Broadcast(Type, Building->BuildingId);
    return Building;
}

void URKBuildingSubsystem::RegisterActor(ARKBuildingActor* Actor)
{
    if (IsValid(Actor))
    {
        PlacedBuildings.AddUnique(Actor);
    }
}

bool URKBuildingSubsystem::RemoveBuilding(FGuid BuildingId, bool bRefundHalfCost)
{
    for (int32 Index = PlacedBuildings.Num() - 1; Index >= 0; --Index)
    {
        ARKBuildingActor* Building = PlacedBuildings[Index];
        if (!IsValid(Building))
        {
            PlacedBuildings.RemoveAt(Index);
            continue;
        }

        if (Building->BuildingId != BuildingId)
        {
            continue;
        }

        if (bRefundHalfCost)
        {
            FRKBuildingDefinition Definition;
            UGameInstance* GameInstance = GetWorld() ? GetWorld()->GetGameInstance() : nullptr;
            URKResourceSubsystem* Resources = GameInstance
                ? GameInstance->GetSubsystem<URKResourceSubsystem>()
                : nullptr;

            if (Resources && GetDefinition(Building->BuildingType, Definition))
            {
                for (const FRKResourceAmount& Item : Definition.Cost)
                {
                    const int32 Refund = Item.Amount / 2;
                    if (Refund > 0)
                    {
                        Resources->TryAdd(Item.Type, Refund);
                    }
                }
            }
        }

        Building->Destroy();
        PlacedBuildings.RemoveAt(Index);
        RebuildOccupancy();
        return true;
    }
    return false;
}

int32 URKBuildingSubsystem::GetBuildingCount(ERKBuildingType Type) const
{
    int32 Count = 0;
    for (const ARKBuildingActor* Building : PlacedBuildings)
    {
        if (IsValid(Building) && Building->BuildingType == Type)
        {
            ++Count;
        }
    }
    return Count;
}

void URKBuildingSubsystem::ExportBuildings(TArray<FRKBuildingSaveData>& OutBuildings) const
{
    OutBuildings.Reset();
    for (const ARKBuildingActor* Building : PlacedBuildings)
    {
        if (!IsValid(Building))
        {
            continue;
        }

        FRKBuildingSaveData Data;
        Data.Type = Building->BuildingType;
        Data.Transform = Building->GetActorTransform();
        Data.BuildingId = Building->BuildingId;
        Data.AssignedWorkers = Building->AssignedWorkers;
        OutBuildings.Add(Data);
    }
}

ARKBuildingActor* URKBuildingSubsystem::SpawnFromSave(const FRKBuildingSaveData& Data)
{
    FRKBuildingDefinition Definition;
    if (!GetDefinition(Data.Type, Definition) || !GetWorld())
    {
        return nullptr;
    }

    ARKBuildingActor* Building = GetWorld()->SpawnActor<ARKBuildingActor>(
        ARKBuildingActor::StaticClass(), Data.Transform);
    if (!Building)
    {
        return nullptr;
    }

    Building->InitializeBuilding(
        Definition,
        Data.BuildingId.IsValid() ? Data.BuildingId : FGuid::NewGuid());
    Building->SetAssignedWorkers(Data.AssignedWorkers);
    RegisterActor(Building);
    return Building;
}

void URKBuildingSubsystem::ReplaceBuildings(const TArray<FRKBuildingSaveData>& Buildings)
{
    for (ARKBuildingActor* Existing : PlacedBuildings)
    {
        if (IsValid(Existing))
        {
            Existing->Destroy();
        }
    }

    PlacedBuildings.Reset();
    OccupiedCells.Reset();

    for (const FRKBuildingSaveData& Data : Buildings)
    {
        ARKBuildingActor* Building = SpawnFromSave(Data);
        if (!Building)
        {
            continue;
        }

        FRKBuildingDefinition Definition;
        TArray<FIntPoint> Cells;
        if (GetDefinition(Data.Type, Definition) &&
            GetOccupiedCells(Definition, Data.Transform.GetLocation(), Cells, Data.Transform.Rotator().Yaw) &&
            IsAreaFree(Cells))
        {
            for (const FIntPoint& Cell : Cells)
            {
                OccupiedCells.Add(Cell);
            }
        }
        else
        {
            Building->Destroy();
            PlacedBuildings.Remove(Building);
        }
    }
}

void URKBuildingSubsystem::RebuildOccupancy()
{
    OccupiedCells.Reset();
    for (int32 Index = PlacedBuildings.Num() - 1; Index >= 0; --Index)
    {
        ARKBuildingActor* Building = PlacedBuildings[Index];
        if (!IsValid(Building))
        {
            PlacedBuildings.RemoveAt(Index);
            continue;
        }

        FRKBuildingDefinition Definition;
        TArray<FIntPoint> Cells;
        if (GetDefinition(Building->BuildingType, Definition) &&
            GetOccupiedCells(Definition, Building->GetActorLocation(), Cells, Building->GetActorRotation().Yaw))
        {
            for (const FIntPoint& Cell : Cells)
            {
                OccupiedCells.Add(Cell);
            }
        }
    }
}

bool URKBuildingSubsystem::AssignWorkers(
    FGuid BuildingId,
    int32 WorkerCount,
    int32 TotalPopulation)
{
    if (WorkerCount < 0 || TotalPopulation < 0)
    {
        return false;
    }

    ARKBuildingActor* Target = nullptr;
    for (ARKBuildingActor* Building : PlacedBuildings)
    {
        if (IsValid(Building) && Building->BuildingId == BuildingId)
        {
            Target = Building;
            break;
        }
    }

    if (!Target)
    {
        return false;
    }

    if (Target->BuildingType != ERKBuildingType::LumberCamp &&
        Target->BuildingType != ERKBuildingType::Farm &&
        Target->BuildingType != ERKBuildingType::Quarry)
    {
        return false;
    }

    const int32 CurrentTotal = GetAssignedWorkerCount();
    const int32 AvailableWithoutTarget = CurrentTotal - Target->AssignedWorkers;
    if (WorkerCount > TotalPopulation - AvailableWithoutTarget)
    {
        return false;
    }

    Target->SetAssignedWorkers(WorkerCount);
    return true;
}

int32 URKBuildingSubsystem::GetAssignedWorkerCount() const
{
    int32 Total = 0;
    for (const ARKBuildingActor* Building : PlacedBuildings)
    {
        if (IsValid(Building))
        {
            Total += FMath::Max(0, Building->AssignedWorkers);
        }
    }
    return Total;
}

int32 URKBuildingSubsystem::GetWorkersAssignedTo(FGuid BuildingId) const
{
    for (const ARKBuildingActor* Building : PlacedBuildings)
    {
        if (IsValid(Building) && Building->BuildingId == BuildingId)
        {
            return Building->AssignedWorkers;
        }
    }
    return 0;
}

void URKBuildingSubsystem::ClampWorkerAssignments(int32 TotalPopulation)
{
    int32 RemainingWorkers = FMath::Max(0, TotalPopulation);
    for (ARKBuildingActor* Building : PlacedBuildings)
    {
        if (!IsValid(Building))
        {
            continue;
        }

        const bool bCanEmploy =
            Building->BuildingType == ERKBuildingType::LumberCamp ||
            Building->BuildingType == ERKBuildingType::Farm ||
            Building->BuildingType == ERKBuildingType::Quarry;

        if (!bCanEmploy)
        {
            Building->SetAssignedWorkers(0);
            continue;
        }

        const int32 KeptWorkers = FMath::Min(Building->AssignedWorkers, RemainingWorkers);
        Building->SetAssignedWorkers(KeptWorkers);
        RemainingWorkers -= KeptWorkers;
    }
}

int32 URKBuildingSubsystem::GetHousingCapacityBonus() const
{
    int32 Bonus = 0;
    for (const ARKBuildingActor* Building : PlacedBuildings)
    {
        if (!IsValid(Building))
        {
            continue;
        }

        FRKBuildingDefinition Definition;
        if (GetDefinition(Building->BuildingType, Definition))
        {
            Bonus += FMath::Max(0, Definition.HousingCapacity);
        }
    }
    return Bonus;
}

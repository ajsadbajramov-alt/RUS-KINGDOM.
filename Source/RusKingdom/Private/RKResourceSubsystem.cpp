#include "RKResourceSubsystem.h"

void URKResourceSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    ResetToStartingStock();
}

int32 URKResourceSubsystem::GetAmount(ERKResourceType Type) const
{
    if (const int32* Value = Stock.Find(Type))
    {
        return *Value;
    }
    return 0;
}

bool URKResourceSubsystem::TryAdd(ERKResourceType Type, int32 Amount)
{
    if (Amount <= 0)
    {
        return false;
    }

    const int64 NewValue = static_cast<int64>(GetAmount(Type)) + Amount;
    if (NewValue > MAX_int32)
    {
        return false;
    }

    Stock.Add(Type, static_cast<int32>(NewValue));
    BroadcastChange(Type);
    return true;
}

bool URKResourceSubsystem::TrySpend(ERKResourceType Type, int32 Amount)
{
    if (Amount <= 0 || GetAmount(Type) < Amount)
    {
        return false;
    }

    Stock.Add(Type, GetAmount(Type) - Amount);
    BroadcastChange(Type);
    return true;
}

bool URKResourceSubsystem::CanAfford(const TArray<FRKResourceAmount>& Cost) const
{
    TMap<ERKResourceType, int64> Totals;
    for (const FRKResourceAmount& Item : Cost)
    {
        if (Item.Amount < 0)
        {
            return false;
        }
        Totals.FindOrAdd(Item.Type) += Item.Amount;
    }

    for (const TPair<ERKResourceType, int64>& Pair : Totals)
    {
        if (Pair.Value > GetAmount(Pair.Key))
        {
            return false;
        }
    }
    return true;
}

bool URKResourceSubsystem::TrySpendBundle(const TArray<FRKResourceAmount>& Cost)
{
    if (!CanAfford(Cost))
    {
        return false;
    }

    TMap<ERKResourceType, int64> Totals;
    for (const FRKResourceAmount& Item : Cost)
    {
        Totals.FindOrAdd(Item.Type) += Item.Amount;
    }

    for (const TPair<ERKResourceType, int64>& Pair : Totals)
    {
        Stock.Add(Pair.Key, GetAmount(Pair.Key) - static_cast<int32>(Pair.Value));
        BroadcastChange(Pair.Key);
    }
    return true;
}

void URKResourceSubsystem::ResetToStartingStock()
{
    Stock.Reset();
    Stock.Add(ERKResourceType::Wood, 100);
    Stock.Add(ERKResourceType::Food, 50);
    Stock.Add(ERKResourceType::Stone, 25);

    BroadcastChange(ERKResourceType::Wood);
    BroadcastChange(ERKResourceType::Food);
    BroadcastChange(ERKResourceType::Stone);
}

void URKResourceSubsystem::BroadcastChange(ERKResourceType Type)
{
    OnResourceChanged.Broadcast(Type, GetAmount(Type));
}

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RKResourceSubsystem.generated.h"

UENUM(BlueprintType)
enum class ERKResourceType : uint8
{
    Wood UMETA(DisplayName = "Wood"),
    Food UMETA(DisplayName = "Food"),
    Stone UMETA(DisplayName = "Stone")
};

USTRUCT(BlueprintType)
struct FRKResourceAmount
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Resources")
    ERKResourceType Type = ERKResourceType::Wood;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Resources", meta = (ClampMin = "0"))
    int32 Amount = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRKResourceChanged, ERKResourceType, Type, int32, NewAmount);

/**
 * Authoritative resource ledger for the local settlement.
 * All mutations pass through validated functions; UI should only display its values.
 */
UCLASS()
class RUSKINGDOM_API URKResourceSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    UPROPERTY(BlueprintAssignable, Category = "Resources")
    FRKResourceChanged OnResourceChanged;

    UFUNCTION(BlueprintPure, Category = "Resources")
    int32 GetAmount(ERKResourceType Type) const;

    UFUNCTION(BlueprintCallable, Category = "Resources")
    bool TryAdd(ERKResourceType Type, int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Resources")
    bool TrySpend(ERKResourceType Type, int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Resources")
    bool CanAfford(const TArray<FRKResourceAmount>& Cost) const;

    UFUNCTION(BlueprintCallable, Category = "Resources")
    bool TrySpendBundle(const TArray<FRKResourceAmount>& Cost);

    UFUNCTION(BlueprintCallable, Category = "Resources")
    void ResetToStartingStock();

    UFUNCTION(BlueprintCallable, Category = "Resources|Save")
    void GetSnapshot(TArray<FRKResourceAmount>& OutSnapshot) const;

    UFUNCTION(BlueprintCallable, Category = "Resources|Save")
    void SetSnapshot(const TArray<FRKResourceAmount>& Snapshot);

private:
    UPROPERTY()
    TMap<ERKResourceType, int32> Stock;

    void BroadcastChange(ERKResourceType Type);
};

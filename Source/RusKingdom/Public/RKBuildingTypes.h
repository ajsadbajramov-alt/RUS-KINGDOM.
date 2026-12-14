#pragma once

#include "CoreMinimal.h"
#include "RKResourceSubsystem.h"
#include "RKBuildingTypes.generated.h"

UENUM(BlueprintType)
enum class ERKBuildingType : uint8
{
    House UMETA(DisplayName = "House"),
    LumberCamp UMETA(DisplayName = "Lumber Camp"),
    Farm UMETA(DisplayName = "Farm"),
    Quarry UMETA(DisplayName = "Quarry"),
    Storage UMETA(DisplayName = "Storage")
};

USTRUCT(BlueprintType)
struct FRKBuildingDefinition
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
    ERKBuildingType Type = ERKBuildingType::House;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building", meta = (ClampMin = "1", ClampMax = "16"))
    int32 FootprintX = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building", meta = (ClampMin = "1", ClampMax = "16"))
    int32 FootprintY = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
    TArray<FRKResourceAmount> Cost;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building", meta = (ClampMin = "0"))
    int32 HousingCapacity = 0;
};

USTRUCT(BlueprintType)
struct FRKBuildingSaveData
{
    GENERATED_BODY()

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    ERKBuildingType Type = ERKBuildingType::House;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    FTransform Transform = FTransform::Identity;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    FGuid BuildingId;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    int32 AssignedWorkers = 0;
};

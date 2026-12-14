#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "RKResourceSubsystem.h"
#include "RKBuildingTypes.h"
#include "RKSaveGameData.generated.h"

UCLASS()
class RUSKINGDOM_API URKSaveGameData : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    int32 SaveVersion = 1;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    FDateTime SavedAt;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    TArray<FRKResourceAmount> Resources;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    TArray<FRKBuildingSaveData> Buildings;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    int32 Population = 4;

    UPROPERTY(SaveGame, BlueprintReadWrite, Category = "Save")
    int32 DayCount = 0;
};

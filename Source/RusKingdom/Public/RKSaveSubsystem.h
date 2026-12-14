#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RKSaveSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRKSaveCompleted);

UCLASS()
class RUSKINGDOM_API URKSaveSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable, Category = "Save")
    FRKSaveCompleted OnSaveCompleted;

    UPROPERTY(BlueprintAssignable, Category = "Save")
    FRKSaveCompleted OnLoadCompleted;

    UFUNCTION(BlueprintCallable, Category = "Save")
    bool SaveCurrentGame();

    UFUNCTION(BlueprintCallable, Category = "Save")
    bool LoadCurrentGame();

    UFUNCTION(BlueprintPure, Category = "Save")
    bool DoesSaveExist() const;

    UFUNCTION(BlueprintPure, Category = "Save")
    FString GetSaveSlotName() const;

private:
    static const FString SaveSlotName;
    static constexpr int32 SaveUserIndex = 0;
};

#include "RKSaveSubsystem.h"

#include "RKSaveGameData.h"
#include "RKResourceSubsystem.h"
#include "RKBuildingSubsystem.h"
#include "RKSettlementSimulationSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

const FString URKSaveSubsystem::SaveSlotName = TEXT("RUS_KINGDOM_SLOT_01");

bool URKSaveSubsystem::SaveCurrentGame()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return false;
    }

    URKResourceSubsystem* Resources = GetGameInstance()->GetSubsystem<URKResourceSubsystem>();
    URKBuildingSubsystem* Buildings = World->GetSubsystem<URKBuildingSubsystem>();
    URKSettlementSimulationSubsystem* Simulation = World->GetSubsystem<URKSettlementSimulationSubsystem>();
    if (!Resources || !Buildings || !Simulation)
    {
        return false;
    }

    URKSaveGameData* SaveData = Cast<URKSaveGameData>(
        UGameplayStatics::CreateSaveGameObject(URKSaveGameData::StaticClass()));
    if (!SaveData)
    {
        return false;
    }

    SaveData->SaveVersion = 1;
    SaveData->SavedAt = FDateTime::UtcNow();
    Resources->GetSnapshot(SaveData->Resources);
    Buildings->ExportBuildings(SaveData->Buildings);
    SaveData->Population = Simulation->GetPopulation();
    SaveData->DayCount = Simulation->GetDayCount();

    if (!UGameplayStatics::SaveGameToSlot(SaveData, SaveSlotName, SaveUserIndex))
    {
        return false;
    }

    OnSaveCompleted.Broadcast();
    return true;
}

bool URKSaveSubsystem::LoadCurrentGame()
{
    UWorld* World = GetWorld();
    if (!World || !DoesSaveExist())
    {
        return false;
    }

    URKResourceSubsystem* Resources = GetGameInstance()->GetSubsystem<URKResourceSubsystem>();
    URKBuildingSubsystem* Buildings = World->GetSubsystem<URKBuildingSubsystem>();
    URKSettlementSimulationSubsystem* Simulation = World->GetSubsystem<URKSettlementSimulationSubsystem>();
    if (!Resources || !Buildings || !Simulation)
    {
        return false;
    }

    URKSaveGameData* SaveData = Cast<URKSaveGameData>(
        UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex));
    if (!SaveData || SaveData->SaveVersion != 1)
    {
        return false;
    }

    Resources->SetSnapshot(SaveData->Resources);
    Buildings->ReplaceBuildings(SaveData->Buildings);
    Simulation->RestoreState(SaveData->Population, SaveData->DayCount);

    OnLoadCompleted.Broadcast();
    return true;
}

bool URKSaveSubsystem::DoesSaveExist() const
{
    return UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex);
}

FString URKSaveSubsystem::GetSaveSlotName() const
{
    return SaveSlotName;
}

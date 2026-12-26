#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "InventoryComponent.h"
#include "InventorySaveGame.generated.h"

// A single container's snapshot. The caller chooses the slot and when to save.
UCLASS(BlueprintType)
class DUSTFALL_API UInventorySaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, SaveGame, Category = "Inventory")
    TArray<FInventoryRecord> Records;
};

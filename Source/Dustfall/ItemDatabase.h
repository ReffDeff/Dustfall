#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "InventoryItem.h"
#include "ItemDatabase.generated.h"

UCLASS(BlueprintType)
class DUSTFALL_API UItemDatabase : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    // The class default is the only source of IDs.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Items")
    TArray<TSubclassOf<UInventoryItem>> Definitions;
    UFUNCTION(BlueprintPure, Category = "Items")
    TSubclassOf<UInventoryItem> FindItem(FName ID) const
    {
        TSubclassOf<UInventoryItem> Found;
        if (!ID.IsNone())
            for (auto Class : Definitions)
                if (Class && Class.GetDefaultObject()->ItemID == ID)
                {
                    if (Found)
                        return nullptr;
                    Found = Class;
                }
        return Found;
    }
};

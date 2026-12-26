#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryItem.h"
#include "InventoryComponent.generated.h"

USTRUCT(BlueprintType)
struct FStartingItem
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<UInventoryItem> ItemClass;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "1"))
    int32 Quantity = 1;
};

USTRUCT(BlueprintType)
struct FInventoryRecord
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, SaveGame)
    FName ItemID;
    UPROPERTY(BlueprintReadWrite, SaveGame)
    int32 Quantity = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FInventoryDelta, UInventoryItem *, Item, int32, Amount);

UCLASS(ClassGroup = (Inventory), meta = (BlueprintSpawnableComponent))
class DUSTFALL_API UInventoryComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory", meta = (ClampMin = "0"))
    float MaxWeight = 50;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
    TArray<FStartingItem> StartingItems;
    UPROPERTY(BlueprintAssignable)
    FInventoryChanged OnInventoryChanged;
    UPROPERTY(BlueprintAssignable)
    FInventoryDelta OnItemAdded;
    UPROPERTY(BlueprintAssignable)
    FInventoryDelta OnItemRemoved;

    UFUNCTION(BlueprintPure, Category = "Inventory")
    float GetCurrentWeight() const;
    UFUNCTION(BlueprintPure, Category = "Inventory")
    float GetRemainingWeight() const;
    UFUNCTION(BlueprintPure, Category = "Inventory")
    int32 GetItemCount(FName ID) const;
    UFUNCTION(BlueprintPure, Category = "Inventory")
    bool HasItem(FName ID, int32 Amount = 1) const;
    UFUNCTION(BlueprintPure, Category = "Inventory")
    TArray<UInventoryItem *> GetItemsByID(FName ID) const;
    UFUNCTION(BlueprintPure, Category = "Inventory")
    TArray<UInventoryItem *> GetItemsByType(EItemType Type) const;
    UFUNCTION(BlueprintPure, Category = "Inventory")
    bool CanAddItem(TSubclassOf<UInventoryItem> Class, int32 Amount = 1) const;
    UFUNCTION(BlueprintPure, Category = "Inventory")
    bool CanCarryItem(TSubclassOf<UInventoryItem> Class, int32 Amount = 1) const;
    UFUNCTION(BlueprintPure, Category = "Inventory")
    TArray<FInventoryRecord> MakeSnapshot() const;
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool RestoreSnapshot(const TArray<FInventoryRecord> &Records, class UItemDatabase *Catalog);
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool AddItem(TSubclassOf<UInventoryItem> Class, int32 Amount = 1);
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool RemoveItem(UInventoryItem *Item, int32 Amount = 1);
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool UseItem(UInventoryItem *Item);
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool DropItem(UInventoryItem *Item, int32 Amount = 1);
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool TransferItem(UInventoryItem *Item, UInventoryComponent *Target, int32 Amount = 1);
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool SplitStack(UInventoryItem *Item, int32 Amount);
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool MergeStacks(UInventoryItem *From, UInventoryItem *Into);
    UFUNCTION(BlueprintPure, Category = "Inventory")
    int32 GetMaxAddableQuantity(TSubclassOf<UInventoryItem> Class, int32 Requested) const;
    // Returns the count actually taken. AddItem and TransferItem remain all-or-nothing.
    int32 Pickup(TSubclassOf<UInventoryItem> Class, int32 Requested);
    const auto &GetItems() const { return Items; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(Transient, BlueprintReadOnly, Category = "Inventory", meta = (AllowPrivateAccess = "true"))
    TArray<TObjectPtr<UInventoryItem>> Items;
    bool bBusy = false;
    int32 LimitByWeight(TSubclassOf<UInventoryItem> Class, int32 Requested) const;
    bool ContainsAmount(UInventoryItem *Item, int32 Amount) const;
    void Insert(TSubclassOf<UInventoryItem> Class, int32 Amount, bool bPickup);
    void Extract(UInventoryItem *Item, int32 Amount);
};

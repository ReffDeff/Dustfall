#pragma once
#include "CoreMinimal.h"
#include "InventoryItem.generated.h"

UENUM(BlueprintType)
enum class EItemType : uint8
{
    Weapon,
    Ammo,
    Medicine,
    Food,
    Resource,
    Equipment,
    Quest
};
UENUM(BlueprintType)
enum class EItemRarity : uint8
{
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary
};

class UInventoryComponent;
UCLASS(Abstract, Blueprintable, BlueprintType)
class DUSTFALL_API UInventoryItem : public UObject
{
    GENERATED_BODY()
public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    FName ItemID;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    FText ItemName;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    EItemType ItemType;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    FText Description;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    TObjectPtr<UTexture2D> Icon;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    TObjectPtr<UStaticMesh> StaticMesh;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    EItemRarity Rarity;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (ClampMin = "1"))
    int32 MaxStackSize = 1;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (ClampMin = "0"))
    float Weight;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (ClampMin = "0"))
    int32 BasePrice;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    bool bCanDrop = true;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    bool bCanTrade = true;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    bool bCanUse;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    bool bConsumeOnUse;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    TObjectPtr<USoundBase> PickupSound;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    TObjectPtr<USoundBase> UseSound;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
    TObjectPtr<USoundBase> DropSound;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
    int32 Quantity = 1;

    UFUNCTION(BlueprintNativeEvent, Category = "Item")
    void OnPickup(AActor *User, UInventoryComponent *Inventory, int32 Amount);
    virtual void OnPickup_Implementation(AActor *User, UInventoryComponent *Inventory, int32 Amount) {}
    UFUNCTION(BlueprintNativeEvent, Category = "Item")
    void OnDrop(AActor *User, UInventoryComponent *Inventory, int32 Amount);
    virtual void OnDrop_Implementation(AActor *User, UInventoryComponent *Inventory, int32 Amount) {}
    UFUNCTION(BlueprintNativeEvent, Category = "Item")
    void OnAddedToInventory(AActor *User, UInventoryComponent *Inventory, int32 Amount);
    virtual void OnAddedToInventory_Implementation(AActor *User, UInventoryComponent *Inventory, int32 Amount) {}
    UFUNCTION(BlueprintNativeEvent, Category = "Item")
    void OnRemovedFromInventory(AActor *User, UInventoryComponent *Inventory, int32 Amount);
    virtual void OnRemovedFromInventory_Implementation(AActor *User, UInventoryComponent *Inventory, int32 Amount) {}
    UFUNCTION(BlueprintNativeEvent, Category = "Item")
    bool CanUse(AActor *User, UInventoryComponent *Inventory) const;
    virtual bool CanUse_Implementation(AActor *User, UInventoryComponent *Inventory) const { return bCanUse; }
    UFUNCTION(BlueprintNativeEvent, Category = "Item")
    bool OnUse(AActor *User, UInventoryComponent *Inventory);
    virtual bool OnUse_Implementation(AActor *User, UInventoryComponent *Inventory) { return bCanUse; }
    virtual UWorld *GetWorld() const override;
};

#include "WorldItem.h"
#include "Components/StaticMeshComponent.h"
#include "InventoryComponent.h"

AWorldItem::AWorldItem()
{
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
    SetRootComponent(Mesh);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
void AWorldItem::OnConstruction(const FTransform &Transform)
{
    Super::OnConstruction(Transform);
    Mesh->SetStaticMesh(ItemClass ? ItemClass.GetDefaultObject()->StaticMesh.Get() : nullptr);
}
bool AWorldItem::CanInteract_Implementation(AActor *User) const
{
    return !bPickingUp && IsValid(this) && ItemClass && Quantity > 0 && IsValid(User) &&
           User->FindComponentByClass<UInventoryComponent>() && GetDistanceTo(User) <= 190;
}
FText AWorldItem::GetInteractionText_Implementation(AActor *User) const
{
    if (!ItemClass)
        return FText::GetEmpty();
    const auto *Bag = IsValid(User) ? User->FindComponentByClass<UInventoryComponent>() : nullptr;
    const int32 Count = Bag ? Bag->GetMaxAddableQuantity(ItemClass, Quantity) : 0;
    const auto &Name = ItemClass.GetDefaultObject()->ItemName;
    if (Bag && Count == 0)
        return FText::Format(NSLOCTEXT("Inventory", "NoRoom", "{0} × {1} — нет места"), Name,
                             FText::AsNumber(Quantity));
    if (Count > 0 && Count < Quantity)
        return FText::Format(NSLOCTEXT("Inventory", "TakePart", "Взять {0} × {1} из {2}"), Name,
                             FText::AsNumber(Count), FText::AsNumber(Quantity));
    return FText::Format(NSLOCTEXT("Inventory", "Take", "Взять {0} × {1}"), Name,
                         FText::AsNumber(Quantity));
}
bool AWorldItem::Interact_Implementation(AActor *User)
{
    if (!CanInteract_Implementation(User))
        return false;
    // Blueprint pickup callbacks may themselves try to interact with this actor.
    TGuardValue<bool> Guard(bPickingUp, true);
    const int32 Taken = User->FindComponentByClass<UInventoryComponent>()->Pickup(ItemClass, Quantity);
    if (Taken <= 0)
        return false;
    Quantity -= Taken;
    if (Quantity == 0)
        Destroy();
    return true;
}

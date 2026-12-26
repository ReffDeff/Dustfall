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
    return IsValid(this) && ItemClass && Quantity > 0 && IsValid(User) &&
           User->FindComponentByClass<UInventoryComponent>() && GetDistanceTo(User) <= 190;
}
FText AWorldItem::GetInteractionText_Implementation(AActor *User) const
{
    if (!ItemClass)
        return FText::GetEmpty();
    return FText::Format(NSLOCTEXT("Inventory", "Take", "Взять {0} × {1}"), ItemClass.GetDefaultObject()->ItemName,
                         FText::AsNumber(Quantity));
}
bool AWorldItem::Interact_Implementation(AActor *User)
{
    if (!CanInteract_Implementation(User))
        return false;
    if (!User->FindComponentByClass<UInventoryComponent>()->Pickup(ItemClass, Quantity))
        return false;
    Destroy();
    return true;
}

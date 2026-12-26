#include "InventoryItem.h"
#include "InventoryComponent.h"
UWorld *UInventoryItem::GetWorld() const
{
    return !IsTemplate() && GetOuter() ? GetOuter()->GetWorld() : nullptr;
}

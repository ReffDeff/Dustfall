#include "InventoryComponent.h"
#include "ItemDatabase.h"
#include "WorldItem.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

void UInventoryComponent::BeginPlay()
{
    Super::BeginPlay();
    for (const auto &Entry : StartingItems)
        if (!AddItem(Entry.ItemClass, Entry.Quantity))
            UE_LOG(LogTemp, Warning, TEXT("Invalid starting item or capacity exceeded on %s"),
                   *GetNameSafe(GetOwner()));
}

float UInventoryComponent::GetCurrentWeight() const
{
    double Total = 0;
    for (auto Item : Items)
        Total += double(Item->Weight) * Item->Quantity;
    return Total;
}
float UInventoryComponent::GetRemainingWeight() const
{
    return FMath::Max(0.f, MaxWeight - GetCurrentWeight());
}
int32 UInventoryComponent::GetItemCount(FName ID) const
{
    int32 Count = 0;
    for (auto Item : Items)
        if (Item->ItemID == ID)
            Count += Item->Quantity;
    return Count;
}
bool UInventoryComponent::HasItem(FName ID, int32 Amount) const
{
    return Amount > 0 && GetItemCount(ID) >= Amount;
}
TArray<UInventoryItem *> UInventoryComponent::GetItemsByID(FName ID) const
{
    TArray<UInventoryItem *> Result;
    for (auto Item : Items)
        if (Item->ItemID == ID)
            Result.Add(Item);
    return Result;
}
TArray<UInventoryItem *> UInventoryComponent::GetItemsByType(EItemType Type) const
{
    TArray<UInventoryItem *> Result;
    for (auto Item : Items)
        if (Item->ItemType == Type)
            Result.Add(Item);
    return Result;
}
int32 UInventoryComponent::LimitByWeight(TSubclassOf<UInventoryItem> Class, int32 Requested) const
{
    if (!Class || Requested <= 0)
        return 0;

    const double UnitWeight = Class.GetDefaultObject()->Weight;
    if (!FMath::IsFinite(UnitWeight) || UnitWeight < 0)
        return 0;
    if (UnitWeight == 0)
        return Requested;

    const double Remaining = GetRemainingWeight();
    if (Remaining <= 0)
        return 0;

    // Account for decimal kilogram round-off without granting an extra lightweight item.
    const double Tolerance = FMath::Min(0.00001, UnitWeight * 0.0001);
    const double Capacity = (Remaining + Tolerance) / UnitWeight;
    return Capacity >= Requested ? Requested : FMath::FloorToInt(Capacity);
}

bool UInventoryComponent::CanCarryItem(TSubclassOf<UInventoryItem> Class, int32 Amount) const
{
    return Amount > 0 && LimitByWeight(Class, Amount) == Amount;
}

int32 UInventoryComponent::GetMaxAddableQuantity(TSubclassOf<UInventoryItem> Class, int32 Requested) const
{
    if (!Class || Requested <= 0 || Class->HasAnyClassFlags(CLASS_Abstract))
        return 0;
    const auto *Def = Class.GetDefaultObject();
    if (Def->ItemID.IsNone() || Def->MaxStackSize < 1)
        return 0;

    int32 Available = MAX_int32;
    for (auto Item : Items)
    {
        if (Item->ItemID != Def->ItemID)
            continue;
        if (Item->GetClass() != Class.Get())
            return 0;
        Available -= Item->Quantity;
    }
    return LimitByWeight(Class, FMath::Min(Available, Requested));
}

bool UInventoryComponent::CanAddItem(TSubclassOf<UInventoryItem> Class, int32 Amount) const
{
    return Amount > 0 && GetMaxAddableQuantity(Class, Amount) == Amount;
}

bool UInventoryComponent::ContainsAmount(UInventoryItem *Item, int32 Amount) const
{
    return IsValid(Item) && Items.Contains(Item) && Amount > 0 && Item->Quantity >= Amount;
}

// Callers lock affected inventories for the duration of synchronous Blueprint callbacks.
void UInventoryComponent::Insert(TSubclassOf<UInventoryItem> Class, int32 Amount, bool bPickup)
{
    auto Fill = [&](UInventoryItem *Item) {
        const int32 Count = FMath::Min(Amount, Item->MaxStackSize - Item->Quantity);
        if (!Count)
            return;
        Amount -= Count;
        Item->Quantity += Count;
        Item->OnAddedToInventory(GetOwner(), this, Count);
        if (bPickup)
            Item->OnPickup(GetOwner(), this, Count);
        OnItemAdded.Broadcast(Item, Count);
    };
    for (auto Item : Items)
        if (Amount && Item->GetClass() == Class.Get())
            Fill(Item);
    while (Amount > 0)
    {
        auto *Item = NewObject<UInventoryItem>(this, Class);
        Items.Add(Item);
        Item->Quantity = 0;
        Fill(Item);
    }
    OnInventoryChanged.Broadcast();
}
void UInventoryComponent::Extract(UInventoryItem *Item, int32 Amount)
{
    Item->Quantity -= Amount;
    if (!Item->Quantity)
        Items.RemoveSingle(Item);
    Item->OnRemovedFromInventory(GetOwner(), this, Amount);
    OnItemRemoved.Broadcast(Item, Amount);
    OnInventoryChanged.Broadcast();
}
bool UInventoryComponent::AddItem(TSubclassOf<UInventoryItem> Class, int32 Amount)
{
    if (bBusy || !CanAddItem(Class, Amount))
        return false;
    TGuardValue<bool> Guard(bBusy, true);
    Insert(Class, Amount, false);
    return true;
}
int32 UInventoryComponent::Pickup(TSubclassOf<UInventoryItem> Class, int32 Requested)
{
    const int32 Amount = bBusy ? 0 : GetMaxAddableQuantity(Class, Requested);
    if (Amount <= 0)
        return 0;
    TGuardValue<bool> Guard(bBusy, true);
    Insert(Class, Amount, true);
    if (auto *Sound = Class.GetDefaultObject()->PickupSound.Get())
        UGameplayStatics::PlaySoundAtLocation(this, Sound, GetOwner()->GetActorLocation());
    return Amount;
}
bool UInventoryComponent::RemoveItem(UInventoryItem *Item, int32 Amount)
{
    if (bBusy || !ContainsAmount(Item, Amount))
        return false;
    TGuardValue<bool> Guard(bBusy, true);
    Extract(Item, Amount);
    return true;
}
bool UInventoryComponent::UseItem(UInventoryItem *Item)
{
    if (bBusy || !ContainsAmount(Item, 1) || !Item->bCanUse)
        return false;
    TGuardValue<bool> Guard(bBusy, true);
    if (!Item->CanUse(GetOwner(), this) || !Item->OnUse(GetOwner(), this))
        return false;
    if (Item->UseSound)
        UGameplayStatics::PlaySoundAtLocation(this, Item->UseSound, GetOwner()->GetActorLocation());
    if (Item->bConsumeOnUse)
        Extract(Item, 1);
    else
        OnInventoryChanged.Broadcast();
    return true;
}
bool UInventoryComponent::TransferItem(UInventoryItem *Item, UInventoryComponent *Target, int32 Amount)
{
    if (!IsValid(Target) || Target == this || bBusy || Target->bBusy || !ContainsAmount(Item, Amount) ||
        !Target->CanAddItem(Item->GetClass(), Amount))
        return false;
    TGuardValue<bool> Guard(bBusy, true);
    TGuardValue<bool> OtherGuard(Target->bBusy, true);
    UClass *Class = Item->GetClass();
    Extract(Item, Amount);
    Target->Insert(Class, Amount, false);
    return true;
}
bool UInventoryComponent::SplitStack(UInventoryItem *Item, int32 Amount)
{
    if (bBusy || !ContainsAmount(Item, Amount) || Amount == Item->Quantity)
        return false;
    TGuardValue<bool> Guard(bBusy, true);
    auto *Part = NewObject<UInventoryItem>(this, Item->GetClass());
    Part->Quantity = Amount;
    Item->Quantity -= Amount;
    Items.Add(Part);
    OnInventoryChanged.Broadcast();
    return true;
}
bool UInventoryComponent::MergeStacks(UInventoryItem *From, UInventoryItem *Into)
{
    if (bBusy || From == Into || !ContainsAmount(From, 1) || !ContainsAmount(Into, 1) ||
        From->GetClass() != Into->GetClass())
        return false;
    const int32 Count = FMath::Min(From->Quantity, Into->MaxStackSize - Into->Quantity);
    if (Count <= 0)
        return false;
    TGuardValue<bool> Guard(bBusy, true);
    Into->Quantity += Count;
    From->Quantity -= Count;
    if (!From->Quantity)
        Items.RemoveSingle(From);
    OnInventoryChanged.Broadcast();
    return true;
}

bool UInventoryComponent::DropItem(UInventoryItem *Item, int32 Amount)
{
    if (bBusy || !ContainsAmount(Item, Amount) || !Item->bCanDrop || !Item->StaticMesh)
        return false;
    TGuardValue<bool> Guard(bBusy, true);
    const FVector Origin = GetOwner()->GetActorLocation();
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(GetOwner());
    for (int I = 0; I < 8; ++I)
    {
        FVector P = Origin + GetOwner()->GetActorForwardVector().RotateAngleAxis(45 * I, FVector::UpVector) * 96;
        FHitResult Hit;
        if (!GetWorld()->LineTraceSingleByChannel(Hit, P, P - FVector(0, 0, 180), ECC_Visibility, Params))
            continue;
        P = Hit.ImpactPoint + FVector(0, 0, 4);
        if (Hit.ImpactNormal.Z < .75 ||
            GetWorld()->LineTraceTestByChannel(Origin, P + FVector(0, 0, 24), ECC_Visibility, Params))
            continue;
        bool Busy = false;
        for (TActorIterator<AWorldItem> It(GetWorld()); It; ++It)
            if (FVector::Dist(P, It->GetActorLocation()) < 56)
                Busy = true;
        if (Busy)
            continue;
        auto *Actor = GetWorld()->SpawnActorDeferred<AWorldItem>(AWorldItem::StaticClass(), FTransform(P));
        if (!Actor)
            continue;
        Actor->ItemClass = Item->GetClass();
        Actor->Quantity = Amount;
        Actor->FinishSpawning(FTransform(P));
        if (Item->DropSound)
            UGameplayStatics::PlaySoundAtLocation(this, Item->DropSound, P);
        Item->OnDrop(GetOwner(), this, Amount);
        Extract(Item, Amount);
        return true;
    }
    return false;
}
TArray<FInventoryRecord> UInventoryComponent::MakeSnapshot() const
{
    TArray<FInventoryRecord> Result;
    for (auto Item : Items)
    {
        auto &Entry = Result.AddDefaulted_GetRef();
        Entry.ItemID = Item->ItemID;
        Entry.Quantity = Item->Quantity;
    }
    return Result;
}
bool UInventoryComponent::RestoreSnapshot(const TArray<FInventoryRecord> &Records, UItemDatabase *Catalog)
{
    if (bBusy || !IsValid(Catalog))
        return false;
    TGuardValue<bool> Guard(bBusy, true);
    TArray<TObjectPtr<UInventoryItem>> Pending;
    TMap<FName, int64> Counts;
    double Total = 0;
    for (const auto &Entry : Records)
    {
        auto Class = Catalog->FindItem(Entry.ItemID);
        if (!Class || Class->HasAnyClassFlags(CLASS_Abstract) || Entry.Quantity < 1)
            return false;
        auto *Def = Class.GetDefaultObject();
        Total += double(Def->Weight) * Entry.Quantity;
        if (Entry.Quantity > Def->MaxStackSize || Def->Weight < 0 || Total > MaxWeight + 0.00001 ||
            (Counts.FindOrAdd(Entry.ItemID) += Entry.Quantity) > MAX_int32)
            return false;
        auto *Item = NewObject<UInventoryItem>(this, Class);
        Item->Quantity = Entry.Quantity;
        Pending.Add(Item);
    }
    Items = MoveTemp(Pending);
    OnInventoryChanged.Broadcast();
    return true;
}

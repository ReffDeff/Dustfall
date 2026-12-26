#include "FieldHUD.h"
#include "Inventory/InventoryComponent.h"
#include "Interaction/Interactable.h"
#include "Inventory/WorldItem.h"
#include "Engine/Canvas.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

#include "Character/DustWalker.h"
#include "Character/WalkerBody.h"
#include "TimerManager.h"

void AFieldHUD::BeginPlay()
{
    Super::BeginPlay();
    GetWorldTimerManager().SetTimer(ScanTimer, this, &AFieldHUD::RefreshNearby, .12f, true, 0.f);
}

void AFieldHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(ScanTimer);
    Super::EndPlay(EndPlayReason);
}

void AFieldHUD::RefreshNearby()
{
    Nearby.Reset();
    auto *User = GetOwningPawn();
    if (!User)
        return;

    if (auto *Walker = Cast<ADustWalker>(User))
    {
        const auto Keys = Walker->GetInventoryKeys();
        InventoryLabel = Keys.IsEmpty() ? TEXT("—") : Keys[0].GetDisplayName().ToString();
        InteractLabel = Walker->GetInteractKeyLabel();
    }
    const auto *Body = User->FindComponentByClass<UWalkerBody>();
    if (Body && Body->IsPickingUp())
        return;

    double Best = 190;
    FCollisionQueryParams Query;
    Query.AddIgnoredActor(User);
    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        if (!It->Implements<UInteractable>())
            continue;
        const double D = User->GetDistanceTo(*It);
        if (D > Best)
            continue;
        FHitResult Hit;
        if (GetWorld()->LineTraceSingleByChannel(Hit, User->GetActorLocation(),
                                                 It->GetActorLocation() + FVector(0, 0, 20), ECC_Visibility, Query) &&
            Hit.GetActor() != *It)
            continue;
        if (!IInteractable::Execute_CanInteract(*It, User))
            continue;
        Nearby = *It;
        Best = D;
    }
    if (Nearby.IsValid())
        InteractionText = IInteractable::Execute_GetInteractionText(Nearby.Get(), User).ToString();
}

void AFieldHUD::Interact()
{
    // Recheck range and line of sight at the instant of the action.
    RefreshNearby();
    if (Nearby.IsValid())
    {
        auto *Body = GetOwningPawn()->FindComponentByClass<UWalkerBody>();
        auto *Loot = Cast<AWorldItem>(Nearby.Get());
        const bool Success = Loot && Body ? Body->StartPickup(Loot)
                                          : IInteractable::Execute_Interact(Nearby.Get(), GetOwningPawn());
        WarningUntil = Success ? 0.0 : GetWorld()->GetTimeSeconds() + 1.8;
        RefreshNearby();
    }
}

void AFieldHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !GetOwningPawn() || UGameplayStatics::IsGamePaused(this))
        return;
    auto *Bag = GetOwningPawn()->FindComponentByClass<UInventoryComponent>();
    if (!Bag)
        return;
    float W = Canvas->SizeX, H = Canvas->SizeY;
    FLinearColor Ink(.009f, .018f, .023f, .96f), Paper(.94f, .91f, .8f), Gold(1, .51f, .12f);
    for (TActorIterator<AWorldItem> It(GetWorld()); It; ++It)
    {
        FVector P = Project(It->GetActorLocation() + FVector(0, 0, 72));
        DrawRect(Ink, P.X - 5, P.Y - 5, 10, 10);
        DrawRect(Gold, P.X - 3, P.Y - 3, 6, 6);
    }
    DrawRect(Ink, 18, H - 60, 270, 42);
    DrawText(FString::Printf(TEXT("[%s]   Рюкзак    %.2f / %.1f кг"), *InventoryLabel, Bag->GetCurrentWeight(), Bag->MaxWeight), Paper,
             32, H - 50, nullptr, 1.25f);
    if (Nearby.IsValid())
    {
        DrawRect(Ink, W / 2 - 195, H * .65f, 390, 40);
        DrawText(TEXT("[") + InteractLabel + TEXT("]   ") + InteractionText,
                 Gold, W / 2 - 180, H * .65f + 9, nullptr, 1.25f);
    }
    if (GetWorld()->GetTimeSeconds() < WarningUntil)
        DrawText(TEXT("Действие недоступно. Проверьте вес."), Gold, W / 2 - 170, 19, nullptr, 1.2f);
}

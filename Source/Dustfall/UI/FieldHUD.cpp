#include "FieldHUD.h"
#include "Inventory/InventoryComponent.h"
#include "Interaction/Interactable.h"
#include "Inventory/WorldItem.h"
#include "Engine/Canvas.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

void AFieldHUD::UpdateInteraction(APlayerController *PC, float Delta)
{
    WarningTime -= Delta;
    ScanTime -= Delta;
    if (ScanTime > 0 && !PC->WasInputKeyJustPressed(EKeys::E))
        return;
    ScanTime = .12f;
    auto *User = GetOwningPawn();
    if (!User)
        return;
    Nearby.Reset();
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
    if (Nearby.IsValid() && PC->WasInputKeyJustPressed(EKeys::E))
    {
        WarningTime = IInteractable::Execute_Interact(Nearby.Get(), User) ? 0 : 1.8f;
        Nearby.Reset();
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
    DrawText(FString::Printf(TEXT("[I]   Рюкзак    %.2f / %.1f кг"), Bag->GetCurrentWeight(), Bag->MaxWeight), Paper,
             32, H - 50, nullptr, 1.25f);
    if (Nearby.IsValid())
    {
        DrawRect(Ink, W / 2 - 160, H * .65f, 320, 40);
        DrawText(TEXT("[E]   ") + IInteractable::Execute_GetInteractionText(Nearby.Get(), GetOwningPawn()).ToString(),
                 Gold, W / 2 - 145, H * .65f + 9, nullptr, 1.25f);
    }
    if (WarningTime > 0)
        DrawText(TEXT("Действие недоступно. Проверьте вес."), Gold, W / 2 - 170, 19, nullptr, 1.2f);
}

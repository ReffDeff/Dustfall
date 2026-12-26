#include "InventoryTest.h"
#if WITH_EDITOR
#include "Inventory/UI/InventoryView.h"
#include "Inventory/InventorySaveGame.h"
#include "Inventory/ItemDatabase.h"
#include "Inventory/WorldItem.h"
#include "EngineUtils.h"
#include "Engine/GameViewportClient.h"
#include "Kismet/GameplayStatics.h"
#include "UnrealClient.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/StaticMeshComponent.h"
#include "Containers/Ticker.h"

namespace
{
void TestPartialPickup(UWorld *World, UInventoryComponent *Bag, UItemDatabase *DB)
{
    const FName ID(TEXT("water_001"));
    auto Water = DB->FindItem(ID);
    const float PreviousLimit = Bag->MaxWeight;
    Bag->MaxWeight = Bag->GetCurrentWeight() + 2.f;
    auto *Stack = World->SpawnActor<AWorldItem>(AWorldItem::StaticClass(), Bag->GetOwner()->GetActorLocation(),
                                               FRotator::ZeroRotator);
    if (!Water || !Stack)
    {
        UE_LOG(LogTemp, Error, TEXT("ListTest water fixture missing"));
        Bag->MaxWeight = PreviousLimit;
        return;
    }
    Stack->ItemClass = Water;
    Stack->Quantity = 10;
    const auto Before = Bag->MakeSnapshot();
    const int32 Count = Bag->GetItemCount(ID);
    const bool Atomic = !Bag->AddItem(Water, 10) && Bag->GetItemCount(ID) == Count;
    const bool Partial = Bag->GetMaxAddableQuantity(Water, 10) == 4 &&
                         IInteractable::Execute_Interact(Stack, Bag->GetOwner()) && IsValid(Stack) &&
                         Stack->Quantity == 6 && Bag->GetItemCount(ID) == Count + 4;
    const bool Full = IsValid(Stack) && !IInteractable::Execute_Interact(Stack, Bag->GetOwner()) &&
                      Stack->Quantity == 6 && Bag->GetItemCount(ID) == Count + 4;
    Bag->MaxWeight = PreviousLimit;
    const bool Rest = IsValid(Stack) && IInteractable::Execute_Interact(Stack, Bag->GetOwner()) &&
                      !IsValid(Stack) && Bag->GetItemCount(ID) == Count + 10;
    const bool Reset = Bag->RestoreSnapshot(Before, DB);
    UE_LOG(LogTemp, Display, TEXT("ListTest partial=%d full=%d remainder=%d atomic=%d reset=%d"),
           Partial, Full, Rest, Atomic, Reset);
}

void TestMenuStack(UWorld *World, UInventoryView *Menu)
{
    auto *PC = Menu->GetOwningPlayer();
    auto *Bag = PC->GetPawn()->FindComponentByClass<UInventoryComponent>();
    auto *Viewport = World->GetGameViewport();
    auto *Overlay = CreateWidget<UInventoryView>(PC, Menu->GetClass());
    Overlay->Open(PC, Bag);
    const bool Nested = Overlay->IsInViewport() && Menu->IsInViewport() && Viewport->IgnoreInput();
    Overlay->RemoveFromParent();
    const bool Returned = Menu->IsInViewport() && UGameplayStatics::IsGamePaused(World) &&
                          PC->bShowMouseCursor && Viewport->IgnoreInput();
    const bool Focus = Menu->HasKeyboardFocus();
    Menu->ClosePack();
    const bool Resumed = !UGameplayStatics::IsGamePaused(World) && !Viewport->IgnoreInput();

    const bool PreviousCursor = PC->bShowMouseCursor;
    PC->bShowMouseCursor = true;
    PC->SetInputMode(FInputModeUIOnly());
    UGameplayStatics::SetGamePaused(World, true);
    auto *BagMenu = CreateWidget<UInventoryView>(PC, Menu->GetClass());
    BagMenu->Open(PC, Bag);
    const bool PrePausedOpen = BagMenu->IsInViewport();
    BagMenu->ClosePack();
    BagMenu->ClosePack();
    const bool Preserved = UGameplayStatics::IsGamePaused(World) && PC->bShowMouseCursor && Viewport->IgnoreInput();
    UGameplayStatics::SetGamePaused(World, false);
    PC->bShowMouseCursor = PreviousCursor;
    PC->SetInputMode(FInputModeGameOnly());
    UE_LOG(LogTemp, Display, TEXT("ListTest nested=%d returned=%d focus=%d resumed=%d prePausedOpen=%d preserved=%d"),
           Nested, Returned, Focus, Resumed, PrePausedOpen, Preserved);
}
}

// Explicit -InventoryTest only, in a disposable standalone game session.
void RunInventoryTest(UWorld *World)
{
    if (!FParse::Param(FCommandLine::Get(), TEXT("InventoryTest")) || World->WorldType != EWorldType::Game)
        return;
    FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(
        World, [World, Frame = 0, Menu = TWeakObjectPtr<UInventoryView>()](float) mutable {
            ++Frame;
            if (Frame == 6)
            {
                auto *PC = World->GetFirstPlayerController();
                APawn *User = PC ? PC->GetPawn() : nullptr;
                auto *Bag = User ? User->FindComponentByClass<UInventoryComponent>() : nullptr;
                auto *DB = LoadObject<UItemDatabase>(nullptr, TEXT("/Game/Inventory/DA_ItemDatabase.DA_ItemDatabase"));
                auto *UI = LoadClass<UInventoryView>(nullptr, TEXT("/Game/UI/WBP_Inventory.WBP_Inventory_C"));
                if (!Bag || !UI || !DB || DB->Definitions.Num() != 4)
                {
                    UE_LOG(LogTemp, Error, TEXT("ListTest assets missing"));
                    return false;
                }
                int Placed = 0;
                AWorldItem *Near = nullptr;
                for (TActorIterator<AWorldItem> It(World); It; ++It)
                {
                    if (It->Mesh->GetStaticMesh() && It->ItemClass && It->ItemClass.GetDefaultObject()->Icon)
                        ++Placed;
                    if (!Near || User->GetDistanceTo(*It) < User->GetDistanceTo(Near))
                        Near = *It;
                }
                bool Take = Near && IInteractable::Execute_Interact(Near, User);
                bool Drop = Take && Bag->GetItems().Num() == 1 && Bag->DropItem(Bag->GetItems()[0]);
                for (auto Class : DB->Definitions)
                    Bag->AddItem(Class, 2);
                auto Class = DB->Definitions[0];
                auto ID = Class.GetDefaultObject()->ItemID;
                auto Stacks = Bag->GetItemsByID(ID);
                if (Stacks.IsEmpty())
                {
                    UE_LOG(LogTemp, Error, TEXT("ListTest empty"));
                    return false;
                }
                auto *First = Stacks[0];
                bool Stack = Bag->SplitStack(First, 1) && Bag->MergeStacks(Bag->GetItems().Last(), First);
                auto *Container = World->SpawnActor<AActor>();
                auto *Chest = NewObject<UInventoryComponent>(Container);
                Chest->RegisterComponent();
                Chest->MaxWeight = 0;
                bool Weight = !Bag->TransferItem(First, Chest) && Bag->GetItemCount(ID) == 2;
                Chest->MaxWeight = 50;
                bool Transfer = Bag->TransferItem(First, Chest) && Chest->GetItemCount(ID) == 1;
                bool Use = Chest->UseItem(Chest->GetItems()[0]) && Chest->GetItems().IsEmpty();
                auto *Save = NewObject<UInventorySaveGame>();
                Save->Records = Bag->MakeSnapshot();
                TArray<uint8> Bytes;
                UGameplayStatics::SaveGameToMemory(Save, Bytes);
                auto *Loaded = Cast<UInventorySaveGame>(UGameplayStatics::LoadGameFromMemory(Bytes));
                bool Restore = Loaded && Chest->RestoreSnapshot(Loaded->Records, DB) &&
                               Chest->GetCurrentWeight() == Bag->GetCurrentWeight() && Chest->GetItems().Num() == 4;
                TestPartialPickup(World, Bag, DB);
                Menu = CreateWidget<UInventoryView>(PC, UI);
                if (!Menu.IsValid())
                    return false;
                Menu->Open(PC, Bag);
                UE_LOG(
                    LogTemp, Display,
                    TEXT("ListTest placed=%d take=%d drop=%d stack=%d weight=%d transfer=%d use=%d save=%d pause=%d"),
                    Placed, Take, Drop, Stack, Weight, Transfer, Use, Restore, UGameplayStatics::IsGamePaused(World));
            }
            if (Frame < 7)
                return true;
            if (!Menu.IsValid())
                return false;
            if (Frame == 22)
                FScreenshotRequest::RequestScreenshot(TEXT("InventoryList.png"), true, false);
            if (Frame == 32)
            {
                Menu->SortBy(4);
                Menu->SetFilter(int(EItemType::Resource));
            }
            if (Frame == 45)
                FScreenshotRequest::RequestScreenshot(TEXT("InventoryResources.png"), true, false);
            if (Frame == 55)
            {
                TestMenuStack(World, Menu.Get());
                return false;
            }
            return true;
        }));
}
#endif

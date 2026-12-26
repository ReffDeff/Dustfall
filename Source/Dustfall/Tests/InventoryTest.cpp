#include "InventoryTest.h"
#if WITH_EDITOR
#include "Inventory/UI/InventoryView.h"
#include "Inventory/InventorySaveGame.h"
#include "Inventory/ItemDatabase.h"
#include "Inventory/WorldItem.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "UnrealClient.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/StaticMeshComponent.h"
#include "Containers/Ticker.h"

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
                Menu->ClosePack();
                UE_LOG(LogTemp, Display, TEXT("ListTest resumed=%d"), !UGameplayStatics::IsGamePaused(World));
                return false;
            }
            return true;
        }));
}
#endif

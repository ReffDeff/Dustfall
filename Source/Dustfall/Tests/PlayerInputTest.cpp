#include "PlayerInputTest.h"
#if WITH_EDITOR
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Camera/CameraComponent.h"
#include "Camera/IsoCamera.h"
#include "Character/DustWalker.h"
#include "Containers/Ticker.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Inventory/UI/InventoryView.h"
#include "Kismet/GameplayStatics.h"

// Standalone Outpost smoke test. Inject keys through the controller, not the action handlers.
void RunPlayerInputTest(UWorld *World)
{
    if (World->WorldType != EWorldType::Game || !FParse::Param(FCommandLine::Get(), TEXT("PlayerInputTest")))
        return;

    FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(
        World, [World, Frame = 0, Speed = 0.f, Width = 0.f, Passed = true](float) mutable {
            if (++Frame < 8)
                return true;

            auto *PC = World->GetFirstPlayerController();
            auto *Player = PC ? Cast<ADustWalker>(PC->GetPawn()) : nullptr;
            if (!Player)
            {
                UE_LOG(LogTemp, Error, TEXT("PlayerInputTest: player missing"));
                return false;
            }
            auto *Movement = Player->GetCharacterMovement();
            auto *Lens = Player->FindComponentByClass<UCameraComponent>();
            auto *Bag = Player->FindComponentByClass<UInventoryComponent>();
            const auto View = Player->FindComponentByClass<UIsoCamera>()->GetComponentRotation();
            const auto Local = FRotator(0, View.Yaw, 0).UnrotateVector(Player->GetLastMovementInputVector());
            auto Send = [PC](FKey Key, EInputEvent Event) {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key, Event, Event == IE_Released ? 0.f : 1.f));
            };
            auto Expect = [&Passed](bool OK, const TCHAR *Name) {
                Passed &= OK;
                UE_LOG(LogTemp, Display, TEXT("PlayerInputTest: %s=%d"), Name, OK);
            };
            switch (Frame)
            {
            case 8:
                Speed = Movement->MaxWalkSpeed;
                Width = Lens->OrthoWidth;
                Expect(Local.IsNearlyZero(), TEXT("Idle"));
                Send(EKeys::E, IE_Pressed);
                break;
            case 11:
                Expect(Bag->GetItems().Num() == 1, TEXT("Pickup"));
                Send(EKeys::E, IE_Released);
                Send(EKeys::W, IE_Pressed);
                Send(EKeys::MouseWheelAxis, IE_Axis);
                break;
            case 14:
                Expect(Local.Equals(FVector::ForwardVector, .001), TEXT("Forward"));
                Expect(Lens->OrthoWidth < Width, TEXT("Zoom"));
                Send(EKeys::D, IE_Pressed);
                Send(EKeys::LeftShift, IE_Pressed);
                break;
            case 17:
                Expect(Local.Equals(FVector(1,1,0).GetSafeNormal(), .001), TEXT("Diagonal"));
                Expect(Movement->MaxWalkSpeed > Speed, TEXT("Sprint"));
                Send(EKeys::A, IE_Pressed);
                Send(EKeys::S, IE_Pressed);
                Send(EKeys::LeftShift, IE_Released);
                break;
            case 20:
                Expect(Local.IsNearlyZero(), TEXT("OpposingKeys"));
                Expect(Movement->MaxWalkSpeed == Speed, TEXT("WalkSpeed"));
                Send(EKeys::W, IE_Released);
                Send(EKeys::D, IE_Released);
                break;
            case 23:
                Expect(Local.Equals(FVector(-1,-1,0).GetSafeNormal(), .001), TEXT("ReverseDiagonal"));
                Send(EKeys::A, IE_Released);
                Send(EKeys::S, IE_Released);
                break;
            case 26:
                Expect(Local.IsNearlyZero(), TEXT("Released"));
                Send(EKeys::Tab, IE_Pressed);
                break;
            case 30:
            case 38:
            {
                const bool First = Frame == 30;
                TArray<UUserWidget *> Widgets;
                UWidgetBlueprintLibrary::GetAllWidgetsOfClass(World, Widgets, UInventoryView::StaticClass());
                Expect(Widgets.Num() == 1 && UGameplayStatics::IsGamePaused(World), First ? TEXT("Tab") : TEXT("I"));
                Send(First ? EKeys::Tab : EKeys::I, IE_Released);
                if (Widgets.Num() == 1)
                {
                    FKeyEvent Key(First ? EKeys::I : EKeys::Tab, FModifierKeysState(), 0, false, 0, 0);
                    CastChecked<UInventoryView>(Widgets[0])->NativeOnPreviewKeyDown(FGeometry(), Key);
                }
                Expect(!UGameplayStatics::IsGamePaused(World), TEXT("Resume"));
                break;
            }
            case 34:
                Send(EKeys::I, IE_Pressed);
                break;
            case 41:
                UE_LOG(LogTemp, Display, TEXT("PlayerInputTest: Passed=%d"), Passed);
                return false;
            }
            return true;
        }));
}
#endif

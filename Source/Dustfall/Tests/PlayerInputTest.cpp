#include "PlayerInputTest.h"
#if WITH_EDITOR
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Camera/CameraComponent.h"
#include "Camera/IsoCamera.h"
#include "Character/DustWalker.h"
#include "Character/WalkerBody.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Animation/AnimSequence.h"
#include "Animation/BlendSpace1D.h"
#include "Components/SkeletalMeshComponent.h"
#include "Inventory/InventoryComponent.h"
#include "AssetCompilingManager.h"
#include "UnrealClient.h"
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
        World, [World, Frame = 0, Wait = 0, Reached = false, PeakStride = 0.,
                Speed = 0.f, Width = 0.f, Sample = 0.f, Passed = true](float) mutable {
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
            auto Scroll = [PC](float Steps) {
                PC->InputKey(FInputKeyEventArgs::CreateSimulated(EKeys::MouseWheelAxis, IE_Axis, Steps));
            };
            auto *Mesh = Player->GetMesh();
            auto *Anim = Mesh->GetSingleNodeInstance();
            auto *Body = Player->FindComponentByClass<UWalkerBody>();
            const bool Preview = FParse::Param(FCommandLine::Get(), TEXT("RigPreview"));
            if (Frame > 89 && Frame <= 106)
                PeakStride = FMath::Max(PeakStride, FVector::Dist(Mesh->GetSocketLocation(TEXT("foot_l")),
                                                                  Mesh->GetSocketLocation(TEXT("foot_r"))));
            if (Preview && Frame == 8)
            {
                FAssetCompilingManager::Get().FinishAllCompilation();
                Lens->SetOrthoWidth(630.f);
                FScreenshotRequest::RequestScreenshot(TEXT("SurvivorIdle.png"), false, false);
            }
            if (Frame == 10 && Body && Body->IsPickingUp() && ++Wait < 120)
            {
                if (Anim && Cast<UAnimSequence>(Anim->GetAnimationAsset()))
                {
                    if (Anim->GetCurrentTime() < .4f && !Bag->GetItems().IsEmpty())
                        Expect(false, TEXT("NoEarlyPickup"));
                    if (!Reached && Anim->GetCurrentTime() >= .33f)
                    {
                        Reached = true;
                        const FVector Hand = Mesh->GetSocketLocation(TEXT("hand_r"));
                        Expect(Hand.Z < Player->GetActorLocation().Z - 30.f, TEXT("HandLowered"));
                        Expect(Bag->GetItems().IsEmpty(), TEXT("NoEarlyPickup"));
                        if (Preview)
                            FScreenshotRequest::RequestScreenshot(TEXT("SurvivorReach.png"), false, false);
                    }
                }
                --Frame;
                return true;
            }
            switch (Frame)
            {
            case 8:
                Expect(Anim && Cast<UBlendSpace1D>(Anim->GetAnimationAsset()) && Mesh->GetBoneIndex(TEXT("hand_r")) >= 0,
                       TEXT("SkeletalLocomotion"));
                Expect(Mesh->GetMaterial(0) != nullptr, TEXT("CharacterMaterial"));
                Speed = Movement->MaxWalkSpeed;
                Width = Lens->OrthoWidth;
                Expect(Local.IsNearlyZero(), TEXT("Idle"));
                Send(EKeys::E, IE_Pressed);
                break;
            case 11:
                Expect(Reached && !Body->IsPickingUp(), TEXT("PickupAnimation"));
                if (Preview) Lens->SetOrthoWidth(1750.f);
                Width = Lens->OrthoWidth;
                Expect(Bag->GetItems().Num() == 1, TEXT("Pickup"));
                Send(EKeys::E, IE_Released);
                Send(EKeys::W, IE_Pressed);
                Scroll(1.f);
                break;
            case 14:
                Expect(Local.Equals(FVector::ForwardVector, .001), TEXT("Forward"));
                Expect(Lens->OrthoWidth < Width && Lens->OrthoWidth > Width - 130.f, TEXT("ZoomInProgress"));
                Sample = Lens->OrthoWidth;
                Send(EKeys::D, IE_Pressed);
                Send(EKeys::LeftShift, IE_Pressed);
                break;
            case 17:
                Expect(Lens->OrthoWidth < Sample && Lens->OrthoWidth >= Width - 130.f, TEXT("ZoomContinues"));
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
                Expect(FMath::IsNearlyEqual(Lens->OrthoWidth, Width - 130.f, .2f), TEXT("ZoomSettled"));
                Scroll(1.f);
                break;
            case 42:
                Scroll(1.f);
                break;
            case 45:
                Sample = Lens->OrthoWidth;
                Expect(Sample < Width - 130.f && Sample > Width - 390.f, TEXT("RapidScroll"));
                Scroll(-1.f);
                break;
            case 48:
                Expect(Lens->OrthoWidth > Sample, TEXT("ReverseZoom"));
                Scroll(-20.f);
                break;
            case 68:
                Expect(Lens->OrthoWidth == 2600.f, TEXT("ZoomOutLimit"));
                Scroll(20.f);
                break;
            case 89:
                Expect(Lens->OrthoWidth == 1050.f, TEXT("ZoomInLimit"));
                Lens->SetOrthoWidth(Preview ? 630.f : 1750.f);
                Send(EKeys::W, IE_Pressed);
                break;
            case 97:
            case 106:
            {
                FVector Position, Filtered;
                if (!Anim) return false;
                Anim->GetBlendSpaceState(Position, Filtered);
                const bool Walking = Frame == 97;
                Expect(PeakStride > 35., Walking ? TEXT("WalkPose") : TEXT("RunPose"));
                PeakStride = 0.;
                Expect(Walking ? Position.X > 40 && Position.X < 80 : Position.X > 85,
                       Walking ? TEXT("WalkBlend") : TEXT("RunBlend"));
                if (Preview)
                    FScreenshotRequest::RequestScreenshot(Walking ? TEXT("SurvivorWalk.png") : TEXT("SurvivorRun.png"), false, false);
                if (Walking)
                    Send(EKeys::LeftShift, IE_Pressed);
                else
                {
                    Send(EKeys::LeftShift, IE_Released);
                    Send(EKeys::W, IE_Released);
                }
                break;
            }
            case 115:
                UE_LOG(LogTemp, Display, TEXT("PlayerInputTest: Passed=%d"), Passed);
                return false;
            }
            return true;
        }));
}
#endif

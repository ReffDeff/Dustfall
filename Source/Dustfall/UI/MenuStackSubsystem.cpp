#include "MenuStackSubsystem.h"
#include "Blueprint/UserWidget.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

bool UMenuStackSubsystem::Push(UUserWidget *Menu)
{
    if (!IsValid(Menu) || Menu->IsInViewport() || Menus.Contains(Menu))
        return false;
    auto *PC = Menu->GetOwningPlayer();
    auto *Viewport = GetWorld()->GetGameViewport();
    if (!IsValid(PC) || !PC->IsLocalController() || !Viewport || !FSlateApplication::IsInitialized())
        return false;

    if (Menus.IsEmpty())
    {
        const bool bAlreadyPaused = UGameplayStatics::IsGamePaused(this);
        if (!bAlreadyPaused && !UGameplayStatics::SetGamePaused(this, true))
            return false; // The running game disallowed pausing.
        bOwnsPause = !bAlreadyPaused;
        Controller = PC;
        PreviousFocus = FSlateApplication::Get().GetKeyboardFocusedWidget();
        bPreviousCursor = PC->bShowMouseCursor;
        bPreviousUIOnly = Viewport->IgnoreInput();
        CaptureMode = Viewport->GetMouseCaptureMode();
        LockMode = Viewport->GetMouseLockMode();
        bHideDuringCapture = Viewport->HideCursorDuringCapture();
    }
    else if (PC != Controller.Get())
        return false;

    Menus.Add(Menu);
    Menu->AddToViewport(50 + Menus.Num() - 1);
    if (!Menu->IsInViewport())
    {
        Pop(Menu);
        return false;
    }
    FocusMenu(Menu);
    return true;
}

void UMenuStackSubsystem::FocusMenu(UUserWidget *Menu)
{
    auto *PC = Controller.Get();
    PC->bShowMouseCursor = true;
    FInputModeUIOnly UI;
    UI.SetWidgetToFocus(Menu->TakeWidget()).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    PC->SetInputMode(UI);
    PC->FlushPressedKeys();
    Menu->SetKeyboardFocus();
}

void UMenuStackSubsystem::Pop(UUserWidget *Menu)
{
    const int32 Index = Menus.IndexOfByKey(Menu);
    if (Index == INDEX_NONE)
        return;

    const bool bWasTop = Index == Menus.Num() - 1;
    Menus.RemoveAt(Index);
    if (!bWasTop)
        return;
    while (!Menus.IsEmpty() && !Menus.Last().IsValid())
        Menus.Pop();

    if (!Menus.IsEmpty())
    {
        if (Controller.IsValid())
            FocusMenu(Menus.Last().Get());
        return;
    }
    if (auto *PC = Controller.Get())
        RestoreInput(PC);
    if (bOwnsPause)
        UGameplayStatics::SetGamePaused(this, false);

    Controller.Reset();
    PreviousFocus.Reset();
    bOwnsPause = false;
}

void UMenuStackSubsystem::RestoreInput(APlayerController *PC)
{
    PC->bShowMouseCursor = bPreviousCursor;
    auto *Viewport = GetWorld()->GetGameViewport();
    if (!Viewport || !FSlateApplication::IsInitialized())
        return;

    const auto Focus = PreviousFocus.Pin();
    if (bPreviousUIOnly)
    {
        FInputModeUIOnly Mode;
        Mode.SetWidgetToFocus(Focus).SetLockMouseToViewportBehavior(LockMode);
        PC->SetInputMode(Mode);
    }
    else if (CaptureMode == EMouseCaptureMode::CaptureDuringMouseDown || bPreviousCursor)
    {
        FInputModeGameAndUI Mode;
        Mode.SetWidgetToFocus(Focus).SetLockMouseToViewportBehavior(LockMode).SetHideCursorDuringCapture(bHideDuringCapture);
        PC->SetInputMode(Mode);
    }
    else
    {
        PC->SetInputMode(FInputModeGameOnly());
    }
    Viewport->SetMouseCaptureMode(CaptureMode);
    Viewport->SetMouseLockMode(LockMode);
    if (Focus.IsValid() && (bPreviousUIOnly || bPreviousCursor))
        FSlateApplication::Get().SetKeyboardFocus(Focus, EFocusCause::SetDirectly);
}

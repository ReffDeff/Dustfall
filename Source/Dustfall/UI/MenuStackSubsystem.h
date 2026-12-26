#pragma once
#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Engine/EngineBaseTypes.h"
#include "MenuStackSubsystem.generated.h"

class UUserWidget;
class SWidget;

// Single-player modal menus share one pause and one saved viewport state.
UCLASS()
class DUSTFALL_API UMenuStackSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    bool Push(UUserWidget *Menu);
    void Pop(UUserWidget *Menu);

private:
    TArray<TWeakObjectPtr<UUserWidget>> Menus;
    TWeakObjectPtr<APlayerController> Controller;
    TWeakPtr<SWidget> PreviousFocus;
    bool bOwnsPause = false;
    bool bPreviousCursor = false;
    bool bPreviousUIOnly = false;
    bool bHideDuringCapture = false;
    EMouseCaptureMode CaptureMode = EMouseCaptureMode::CapturePermanently;
    EMouseLockMode LockMode = EMouseLockMode::LockOnCapture;

    void FocusMenu(UUserWidget *Menu);
    void RestoreInput(APlayerController *PC);
};

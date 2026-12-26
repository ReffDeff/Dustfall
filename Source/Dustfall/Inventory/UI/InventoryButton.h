#pragma once
#include "CoreMinimal.h"
#include "Components/Button.h"
#include "InventoryButton.generated.h"

UCLASS()
class UInventoryButton : public UButton
{
    GENERATED_BODY()
public:
    TFunction<void()> Click;
    TFunction<void()> Hover;
    UFUNCTION()
    void HandleClick()
    {
        if (Click)
            Click();
    }
    UFUNCTION()
    void HandleHover()
    {
        if (Hover)
            Hover();
    }
};

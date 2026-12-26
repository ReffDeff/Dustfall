#pragma once
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

UINTERFACE(BlueprintType, Blueprintable)
class DUSTFALL_API UInteractable : public UInterface
{
    GENERATED_BODY()
};
class DUSTFALL_API IInteractable
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
    bool CanInteract(AActor *User) const;
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
    FText GetInteractionText(AActor *User) const;
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
    bool Interact(AActor *User);
};

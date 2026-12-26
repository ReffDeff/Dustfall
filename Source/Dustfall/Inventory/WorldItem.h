#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/Interactable.h"
#include "InventoryItem.h"
#include "WorldItem.generated.h"

UCLASS()
class DUSTFALL_API AWorldItem : public AActor, public IInteractable
{
    GENERATED_BODY()
public:
    AWorldItem();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> Mesh;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ExposeOnSpawn = "true"))
    TSubclassOf<UInventoryItem> ItemClass;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "1", ExposeOnSpawn = "true"))
    int32 Quantity = 1;
    virtual void OnConstruction(const FTransform &Transform) override;
    virtual bool CanInteract_Implementation(AActor *User) const override;
    virtual FText GetInteractionText_Implementation(AActor *User) const override;
    virtual bool Interact_Implementation(AActor *User) override;

private:
    bool bPickingUp = false;
};

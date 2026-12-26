#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DustWalker.generated.h"

UCLASS()
class DUSTFALL_API ADustWalker : public ACharacter
{
    GENERATED_BODY()
public:
    ADustWalker();
    virtual void Tick(float DeltaSeconds) override;
    virtual void OnConstruction(const FTransform &Transform) override;

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<class UStatsComponent> Stats;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
    TObjectPtr<class UInventoryComponent> Inventory;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
    TObjectPtr<class UItemDatabase> ItemCatalog;
    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<class UInventoryView> ViewClass;
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<class UIsoCamera> Boom;
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<class UCameraComponent> Lens;
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<class UWalkerBody> Body;
};

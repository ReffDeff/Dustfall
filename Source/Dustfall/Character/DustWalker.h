#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DustWalker.generated.h"

class UInputAction;
class UInputMappingContext;
class UEnhancedInputLocalPlayerSubsystem;
struct FInputActionValue;

UCLASS()
class DUSTFALL_API ADustWalker : public ACharacter
{
    GENERATED_BODY()
public:
    ADustWalker();
    virtual void Tick(float DeltaSeconds) override;
    virtual void OnConstruction(const FTransform &Transform) override;

    virtual void SetupPlayerInputComponent(UInputComponent *PlayerInputComponent) override;
    virtual void UnPossessed() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    TArray<FKey> GetInventoryKeys() const;
    FString GetInteractKeyLabel() const;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> PlayerMapping;
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> ZoomAction;
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> SprintAction;
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> InteractAction;
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> InventoryAction;
    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "1"))
    float SprintMultiplier = 1.5f;

    TWeakObjectPtr<UEnhancedInputLocalPlayerSubsystem> ActiveInput;
    TOptional<float> SpeedBeforeSprint;
    void RemovePlayerMapping();
    void MovePlayer(const FInputActionValue &Value);
    void Zoom(const FInputActionValue &Value);
    void BeginSprint();
    void EndSprint();
    void Interact();
    void OpenInventory();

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

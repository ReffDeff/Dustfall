#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/InventoryComponent.h"
#include "InventoryView.generated.h"

UCLASS()
class DUSTFALL_API UInventoryView : public UUserWidget
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category = "Dustfall")
    static bool BuildTemplate();
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void Open(APlayerController *PC, UInventoryComponent *Inventory, UInventoryComponent *Container = nullptr);
    UFUNCTION()
    void ClosePack();
    UFUNCTION()
    void Refresh();
    void SortBy(int Column);
    void SetFilter(int Category);
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual void RemoveFromParent() override;
    virtual FReply NativeOnPreviewKeyDown(const FGeometry &Geometry, const FKeyEvent &Event) override;
    virtual FReply NativeOnPreviewMouseButtonDown(const FGeometry &Geometry, const FPointerEvent &Event) override;

private:
    UPROPERTY()
    TObjectPtr<UInventoryComponent> Bag;
    UPROPERTY()
    TObjectPtr<UInventoryComponent> Other;
    UPROPERTY(Transient)
    TObjectPtr<class UCanvasPanel> ActionStrip;
    TWeakObjectPtr<class UMenuStackSubsystem> MenuStack;
    void LeaveMenuStack();
    TWeakObjectPtr<UInventoryItem> Selected;
    int Filter = -1;
    int Sort = 0;
    bool Desc = false;
    bool ShowingOther = false;
    void Actions();
    void Perform(int Action);
    UInventoryComponent *Source() const { return ShowingOther ? Other.Get() : Bag.Get(); }
};

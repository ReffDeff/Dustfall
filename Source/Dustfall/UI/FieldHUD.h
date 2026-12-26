#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "FieldHUD.generated.h"

UCLASS()
class AFieldHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
    void Interact();

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    TWeakObjectPtr<AActor> Nearby;
    void RefreshNearby();
    FTimerHandle ScanTimer;
    double WarningUntil = 0;
    FString InventoryLabel;
    FString InteractLabel;
    FString InteractionText;
};

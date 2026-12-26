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
    void UpdateInteraction(APlayerController *PC, float Delta);

private:
    TWeakObjectPtr<AActor> Nearby;
    float ScanTime = 0;
    float WarningTime = 0;
};

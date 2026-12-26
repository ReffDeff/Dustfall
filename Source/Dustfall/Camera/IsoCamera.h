#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SpringArmComponent.h"
#include "IsoCamera.generated.h"

class UCameraComponent;

UCLASS()
class DUSTFALL_API UIsoCamera : public USpringArmComponent
{
    GENERATED_BODY()

public:
    UIsoCamera();
    void Configure(UCameraComponent *Lens);
    void ZoomBy(float Steps);
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *TickFunction) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<UCameraComponent> Camera;

    UPROPERTY(EditAnywhere, Category = "Zoom", meta = (ClampMin = "1"))
    float ZoomStep = 130.f;

    UPROPERTY(EditAnywhere, Category = "Zoom", meta = (ClampMin = "0.07", ClampMax = "0.5", Units = "s"))
    float ZoomSmoothingTime = 0.085f;

    TOptional<float> TargetWidth;
    float ZoomVelocity = 0.f;
};

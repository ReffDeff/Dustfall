#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SpringArmComponent.h"
#include "IsoCamera.generated.h"

UCLASS()
class DUSTFALL_API UIsoCamera : public USpringArmComponent
{
    GENERATED_BODY()
public:
    UIsoCamera();
    void Configure(class UCameraComponent* Lens);
};

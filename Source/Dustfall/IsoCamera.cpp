#include "IsoCamera.h"
#include "Camera/CameraComponent.h"

UIsoCamera::UIsoCamera()
{
    SetUsingAbsoluteRotation(true);
    SetRelativeRotation(FRotator(-46, 45, 0));
    TargetArmLength = 2600;
    bDoCollisionTest = false;
    bUsePawnControlRotation = false;
}

void UIsoCamera::Configure(UCameraComponent* Lens)
{
    Lens->SetupAttachment(this, USpringArmComponent::SocketName);
    Lens->ProjectionMode = ECameraProjectionMode::Orthographic;
    Lens->OrthoWidth = 1750;
    Lens->bConstrainAspectRatio = false;
}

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

void UIsoCamera::Configure(UCameraComponent *Lens)
{
    Camera = Lens;
    Lens->SetupAttachment(this, USpringArmComponent::SocketName);
    Lens->ProjectionMode = ECameraProjectionMode::Orthographic;
    Lens->OrthoWidth = 1750;
    Lens->bConstrainAspectRatio = false;
}

void UIsoCamera::ZoomBy(float Steps)
{
    if (!Camera || FMath::IsNearlyZero(Steps))
        return;

    const float Current = Camera->OrthoWidth;
    float Base = TargetWidth.Get(Current);
    // Keep rapid scroll steps, but discard excess travel when the wheel reverses.
    if ((Base - Current) * Steps > 0.f)
    {
        ZoomVelocity = 0.f;
        if (FMath::Abs(Base - Current) >= FMath::Abs(Steps * ZoomStep))
            Base = Current;
    }
    TargetWidth = FMath::Clamp(Base - Steps * ZoomStep, 1050.f, 2600.f);
}

void UIsoCamera::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *TickFunction)
{
    Super::TickComponent(DeltaTime, TickType, TickFunction);

    // Reuse the spring arm update only while the camera is moving between zoom levels.
    if (!TargetWidth.IsSet() || !Camera || DeltaTime <= 0.f)
        return;

    const float Target = TargetWidth.GetValue();
    float Width = Camera->OrthoWidth;
    FMath::CriticallyDampedSmoothing(Width, ZoomVelocity, Target, 0.f, DeltaTime, ZoomSmoothingTime);
    if (FMath::IsNearlyEqual(Width, Target, 0.1f))
    {
        Width = Target;
        ZoomVelocity = 0.f;
        TargetWidth.Reset();
    }
    Camera->SetOrthoWidth(Width);
}

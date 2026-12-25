#include "DustWalker.h"
#include "IsoCamera.h"
#include "FieldPack.h"
#include "WalkerBody.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"

ADustWalker::ADustWalker()
{
    PrimaryActorTick.bCanEverTick = true; CreateDefaultSubobject<UFieldPack>(TEXT("Inventory"));
    AutoPossessPlayer = EAutoReceiveInput::Player0;
    bUseControllerRotationYaw = false;
    GetCapsuleComponent()->InitCapsuleSize(34, 88);
    auto* Move = GetCharacterMovement();
    Move->bOrientRotationToMovement = true;
    Move->RotationRate = FRotator(0, 680, 0);
    Move->MaxWalkSpeed = 315;
    Move->MaxStepHeight = 24;
    Move->BrakingDecelerationWalking = 1800;
    Body = CreateDefaultSubobject<UWalkerBody>(TEXT("Traveler"));
    Body->SetupAttachment(RootComponent);
    Body->SetRelativeLocation(FVector(0,0,-88));
    Body->Build(this);
    Boom = CreateDefaultSubobject<UIsoCamera>(TEXT("IsometricArm"));
    Boom->SetupAttachment(RootComponent);
    Lens = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Boom->Configure(Lens);
}

void ADustWalker::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    Body->ApplyPalette();
}

void ADustWalker::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* PC = Cast<APlayerController>(GetController());
    if (!PC) return;
    if(auto* Pack=FindComponentByClass<UFieldPack>()){Pack->Update(PC,Dt); if(Pack->Open){Body->Walk(Dt,0);return;}}
    auto Axis = [PC](FKey Positive, FKey Negative) {
        return int(PC->IsInputKeyDown(Positive)) - int(PC->IsInputKeyDown(Negative));
    };
    const FRotator View(0, Boom->GetComponentRotation().Yaw, 0);
    const FVector Input(Axis(EKeys::W,EKeys::S), Axis(EKeys::D,EKeys::A), 0);
    AddMovementInput(View.RotateVector(Input.GetSafeNormal()));
    const float Wheel = PC->GetInputAnalogKeyState(EKeys::MouseWheelAxis);
    if (Wheel != 0) Lens->SetOrthoWidth(FMath::Clamp(Lens->OrthoWidth - Wheel*130, 1050.f, 2600.f));
    Body->Walk(Dt, GetVelocity().Size2D());
}


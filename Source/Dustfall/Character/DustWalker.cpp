#include "DustWalker.h"
#include "Camera/IsoCamera.h"
#include "Stats/StatsComponent.h"
#include "Inventory/UI/InventoryView.h"
#include "Inventory/ItemDatabase.h"
#include "UI/FieldHUD.h"
#include "UObject/ConstructorHelpers.h"
#include "WalkerBody.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"

ADustWalker::ADustWalker()
{
    PrimaryActorTick.bCanEverTick = true;
    Stats = CreateDefaultSubobject<UStatsComponent>(TEXT("Stats"));
    Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));
    static ConstructorHelpers::FClassFinder<UInventoryView> UI(TEXT("/Game/UI/WBP_Inventory"));
    ViewClass = UI.Class;
    static ConstructorHelpers::FObjectFinder<UItemDatabase> DB(TEXT("/Game/Inventory/DA_ItemDatabase.DA_ItemDatabase"));
    ItemCatalog = DB.Object;
    AutoPossessPlayer = EAutoReceiveInput::Player0;
    bUseControllerRotationYaw = false;
    GetCapsuleComponent()->InitCapsuleSize(34, 88);
    auto *Move = GetCharacterMovement();
    Move->bOrientRotationToMovement = true;
    Move->RotationRate = FRotator(0, 680, 0);
    Move->MaxWalkSpeed = 315;
    Move->MaxStepHeight = 24;
    Move->BrakingDecelerationWalking = 1800;
    Body = CreateDefaultSubobject<UWalkerBody>(TEXT("Traveler"));
    Body->SetupAttachment(RootComponent);
    Body->SetRelativeLocation(FVector(0, 0, -88));
    Body->Build(this);
    Boom = CreateDefaultSubobject<UIsoCamera>(TEXT("IsometricArm"));
    Boom->SetupAttachment(RootComponent);
    Lens = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Boom->Configure(Lens);
}

void ADustWalker::OnConstruction(const FTransform &Transform)
{
    Super::OnConstruction(Transform);
    Body->ApplyPalette();
}

void ADustWalker::Tick(float Dt)
{
    Super::Tick(Dt);
    auto *PC = Cast<APlayerController>(GetController());
    if (!PC)
        return;
    if (ViewClass && (PC->WasInputKeyJustPressed(EKeys::I) || PC->WasInputKeyJustPressed(EKeys::Tab)))
    {
        if (auto *Menu = CreateWidget<UInventoryView>(PC, ViewClass))
            Menu->Open(PC, Inventory);
        return;
    }
    if (auto *HUD = Cast<AFieldHUD>(PC->GetHUD()))
        HUD->UpdateInteraction(PC, Dt);
    auto Axis = [PC](FKey Positive, FKey Negative) {
        return int(PC->IsInputKeyDown(Positive)) - int(PC->IsInputKeyDown(Negative));
    };
    const FRotator View(0, Boom->GetComponentRotation().Yaw, 0);
    const FVector Input(Axis(EKeys::W, EKeys::S), Axis(EKeys::D, EKeys::A), 0);
    AddMovementInput(View.RotateVector(Input.GetSafeNormal()));
    const float Wheel = PC->GetInputAnalogKeyState(EKeys::MouseWheelAxis);
    if (Wheel != 0)
        Lens->SetOrthoWidth(FMath::Clamp(Lens->OrthoWidth - Wheel * 130, 1050.f, 2600.f));
    Body->Walk(Dt, GetVelocity().Size2D());
}

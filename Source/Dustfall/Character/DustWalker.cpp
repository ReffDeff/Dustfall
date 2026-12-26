#include "DustWalker.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Camera/IsoCamera.h"
#include "Stats/StatsComponent.h"
#include "Inventory/UI/InventoryView.h"
#include "Inventory/ItemDatabase.h"
#include "UI/FieldHUD.h"
#include "UObject/ConstructorHelpers.h"
#include "WalkerBody.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"

ADustWalker::ADustWalker()
{
    Stats = CreateDefaultSubobject<UStatsComponent>(TEXT("Stats"));
    Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));
    static ConstructorHelpers::FClassFinder<UInventoryView> UI(TEXT("/Game/UI/WBP_Inventory"));
    ViewClass = UI.Class;
    static ConstructorHelpers::FObjectFinder<UItemDatabase> DB(TEXT("/Game/Inventory/DA_ItemDatabase.DA_ItemDatabase"));
    ItemCatalog = DB.Object;
    static ConstructorHelpers::FObjectFinder<UInputMappingContext> Context(TEXT("/Game/Input/IMC_Player"));
    PlayerMapping = Context.Object;
    static ConstructorHelpers::FObjectFinder<UInputAction> IAMove(TEXT("/Game/Input/IA_Move"));
    MoveAction = IAMove.Object;
    static ConstructorHelpers::FObjectFinder<UInputAction> IAZoom(TEXT("/Game/Input/IA_Zoom"));
    ZoomAction = IAZoom.Object;
    static ConstructorHelpers::FObjectFinder<UInputAction> IASprint(TEXT("/Game/Input/IA_Sprint"));
    SprintAction = IASprint.Object;
    static ConstructorHelpers::FObjectFinder<UInputAction> IAInteract(TEXT("/Game/Input/IA_Interact"));
    InteractAction = IAInteract.Object;
    static ConstructorHelpers::FObjectFinder<UInputAction> IAInventory(TEXT("/Game/Input/IA_Inventory"));
    InventoryAction = IAInventory.Object;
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
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> Survivor(
        TEXT("/Game/Characters/Survivor/SK_Survivor"));
    auto *MeshComponent = GetMesh();
    MeshComponent->SetSkeletalMeshAsset(Survivor.Object);
    MeshComponent->SetRelativeLocationAndRotation(FVector(0, 0, -88), FRotator(0, -90, 0));
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    MeshComponent->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    Boom = CreateDefaultSubobject<UIsoCamera>(TEXT("IsometricArm"));
    Boom->SetupAttachment(RootComponent);
    Lens = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Boom->Configure(Lens);
}

void ADustWalker::SetupPlayerInputComponent(UInputComponent *PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    auto *Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    auto *PC = Cast<APlayerController>(GetController());
    auto *Subsystem = PC ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()) : nullptr;
    if (!ensure(Input && Subsystem && PlayerMapping && MoveAction && ZoomAction &&
                SprintAction && InteractAction && InventoryAction))
        return;

    RemovePlayerMapping();
    ActiveInput = Subsystem;
    Subsystem->AddMappingContext(PlayerMapping, 0);
    Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADustWalker::MovePlayer);
    Input->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &ADustWalker::Zoom);
    Input->BindAction(SprintAction, ETriggerEvent::Started, this, &ADustWalker::BeginSprint);
    Input->BindAction(SprintAction, ETriggerEvent::Completed, this, &ADustWalker::EndSprint);
    Input->BindAction(SprintAction, ETriggerEvent::Canceled, this, &ADustWalker::EndSprint);
    Input->BindAction(InteractAction, ETriggerEvent::Started, this, &ADustWalker::Interact);
    Input->BindAction(InventoryAction, ETriggerEvent::Started, this, &ADustWalker::OpenInventory);
}

void ADustWalker::RemovePlayerMapping()
{
    EndSprint();
    Body->CancelPickup();
    if (auto *Subsystem = ActiveInput.Get())
        Subsystem->RemoveMappingContext(PlayerMapping);
    ActiveInput.Reset();
}

void ADustWalker::UnPossessed()
{
    RemovePlayerMapping();
    Super::UnPossessed();
}

void ADustWalker::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    RemovePlayerMapping();
    Super::EndPlay(EndPlayReason);
}

void ADustWalker::MovePlayer(const FInputActionValue &Value)
{
    if (Body->IsPickingUp())
        return;
    const FVector2D Axis = Value.Get<FVector2D>();
    const FVector Local(Axis.Y, Axis.X, 0);
    const FRotator View(0, Boom->GetComponentRotation().Yaw, 0);
    AddMovementInput(View.RotateVector(Local.GetSafeNormal()), FMath::Min(Local.Size(), 1.0));
}

void ADustWalker::Zoom(const FInputActionValue &Value)
{
    Boom->ZoomBy(Value.Get<float>());
}

void ADustWalker::BeginSprint()
{
    if (!SpeedBeforeSprint.IsSet())
    {
        SpeedBeforeSprint = GetCharacterMovement()->MaxWalkSpeed;
        GetCharacterMovement()->MaxWalkSpeed *= SprintMultiplier;
    }
}

void ADustWalker::EndSprint()
{
    if (SpeedBeforeSprint.IsSet())
    {
        GetCharacterMovement()->MaxWalkSpeed = SpeedBeforeSprint.GetValue();
        SpeedBeforeSprint.Reset();
    }
}

void ADustWalker::Interact()
{
    if (Body->IsPickingUp())
        return;
    if (auto *PC = Cast<APlayerController>(GetController()))
        if (auto *HUD = Cast<AFieldHUD>(PC->GetHUD()))
            HUD->Interact();
}

void ADustWalker::OpenInventory()
{
    auto *PC = Cast<APlayerController>(GetController());
    if (!PC || !ViewClass)
        return;

    if (auto *Menu = CreateWidget<UInventoryView>(PC, ViewClass))
    {
        EndSprint();
        Menu->Open(PC, Inventory);
    }
}

TArray<FKey> ADustWalker::GetInventoryKeys() const
{
    if (auto *Subsystem = ActiveInput.Get())
        return Subsystem->QueryKeysMappedToAction(InventoryAction);
    return {};
}

FString ADustWalker::GetInteractKeyLabel() const
{
    if (auto *Subsystem = ActiveInput.Get())
    {
        const auto Keys = Subsystem->QueryKeysMappedToAction(InteractAction);
        if (!Keys.IsEmpty())
            return Keys[0].GetDisplayName().ToString();
    }
    return TEXT("—");
}

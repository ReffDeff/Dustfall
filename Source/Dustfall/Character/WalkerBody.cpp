#include "WalkerBody.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Animation/BlendSpace1D.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Inventory/InventoryComponent.h"
#include "Inventory/WorldItem.h"
#include "UObject/ConstructorHelpers.h"

UWalkerBody::UWalkerBody()
{
    PrimaryComponentTick.bCanEverTick = false;
    static ConstructorHelpers::FObjectFinder<UBlendSpace1D> MovementAsset(
        TEXT("/Game/Characters/Survivor/Animations/BS_Locomotion"));
    static ConstructorHelpers::FObjectFinder<UAnimSequence> PickupAsset(
        TEXT("/Game/Characters/Survivor/Animations/A_Pickup"));
    Locomotion = MovementAsset.Object;
    Pickup = PickupAsset.Object;
}

void UWalkerBody::BeginPlay()
{
    Super::BeginPlay();
    Walker = Cast<ACharacter>(GetOwner());
    if (ensure(Walker.IsValid() && Locomotion && Pickup))
    {
        Walker->OnCharacterMovementUpdated.AddUniqueDynamic(this, &UWalkerBody::UpdateMotion);
        PlayMovement();
    }
}

void UWalkerBody::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (Walker.IsValid())
        Walker->OnCharacterMovementUpdated.RemoveDynamic(this, &UWalkerBody::UpdateMotion);
    Target.Reset();
    Super::EndPlay(EndPlayReason);
}

void UWalkerBody::PlayMovement()
{
    Walker->GetMesh()->PlayAnimation(Locomotion, true);
}

void UWalkerBody::UpdateMotion(float DeltaSeconds, FVector PreviousLocation, FVector PreviousVelocity)
{
    if (!Walker.IsValid())
        return;
    if (Phase == EPhase::Approach)
        Approach(DeltaSeconds);

    auto *Player = Walker->GetMesh()->GetSingleNodeInstance();
    if (!Player)
        return;

    if (Phase == EPhase::Reach)
    {
        if (Player->GetAnimationAsset() != Pickup || !Player->IsPlaying() ||
            Player->GetCurrentTime() >= Pickup->GetPlayLength() - KINDA_SMALL_NUMBER)
            CancelPickup();
        return;
    }

    const float Speed = Walker->GetVelocity().Size2D();
    Player->SetBlendSpacePosition(FVector(FMath::Clamp(100.f * Speed / RunSpeed, 0.f, 100.f), 0, 0));
}

bool UWalkerBody::CanReachTarget() const
{
    ACharacter *User = Walker.Get();
    AWorldItem *Item = Target.Get();
    if (!User || !Item || !IInteractable::Execute_CanInteract(Item, User))
        return false;
    FCollisionQueryParams Query;
    Query.AddIgnoredActor(User);
    Query.AddIgnoredActor(Item);
    return !GetWorld()->LineTraceTestByChannel(User->GetActorLocation(), Item->GetActorLocation() + FVector(0, 0, 20),
                                                ECC_Visibility, Query);
}

bool UWalkerBody::StartPickup(AWorldItem *Item)
{
    if (IsPickingUp() || !Walker.IsValid() || !Locomotion || !Pickup || !IsValid(Item))
        return false;

    const auto *Bag = Walker->FindComponentByClass<UInventoryComponent>();
    if (!Bag || !Bag->GetMaxAddableQuantity(Item->ItemClass, Item->Quantity))
        return false;

    Target = Item;
    if (!CanReachTarget())
    {
        Target.Reset();
        return false;
    }

    Phase = EPhase::Approach;
    ApproachTime = 0.f;
    Walker->GetCharacterMovement()->StopMovementImmediately();
    Walker->ConsumeMovementInputVector();
    return true;
}

void UWalkerBody::Approach(float DeltaSeconds)
{
    ApproachTime += DeltaSeconds;
    if (!CanReachTarget() || ApproachTime > 1.25f)
    {
        CancelPickup();
        return;
    }

    // The authored hand pose reaches approximately 70 cm in front of the capsule.
    auto *User = Walker.Get();
    FVector Offset = Target->GetActorLocation() - User->GetActorLocation();
    Offset.Z = 0;
    const float Distance = Offset.Size();
    const FVector Direction = Distance > 1.f ? Offset.GetSafeNormal() : User->GetActorForwardVector();
    const FRotator Facing = Direction.Rotation();
    User->SetActorRotation(FMath::RInterpConstantTo(User->GetActorRotation(), Facing, DeltaSeconds, 720.f));
    const float Error = Distance - 70.f;
    if (FMath::Abs(Error) > 10.f)
    {
        User->AddMovementInput(Direction, FMath::Clamp(Error / 35.f, -.65f, .8f));
        return;
    }
    User->GetCharacterMovement()->StopMovementImmediately();
    if (User->GetActorForwardVector().Dot(Direction) < .998)
        return;
    Phase = EPhase::Reach;
    User->GetMesh()->PlayAnimation(Pickup, false);
}

void UWalkerBody::OnHandContact()
{
    if (Phase != EPhase::Reach || !CanReachTarget() ||
        FVector::Dist2D(Target->GetActorLocation(), Walker->GetActorLocation()) > 90.f)
        return;
    AWorldItem *Item = Target.Get();
    Target.Reset(); // A second notify must never collect a partial stack twice.
    IInteractable::Execute_Interact(Item, Walker.Get());
}

void UWalkerBody::CancelPickup()
{
    if (Phase == EPhase::Approach && Walker.IsValid())
        Walker->GetCharacterMovement()->StopMovementImmediately();
    if (Phase == EPhase::Reach && Walker.IsValid())
        PlayMovement();
    Target.Reset();
    Phase = EPhase::Locomotion;
}

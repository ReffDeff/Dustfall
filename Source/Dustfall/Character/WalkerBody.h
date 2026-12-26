#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "WalkerBody.generated.h"

class ACharacter;
class AWorldItem;
class UAnimSequence;
class UBlendSpace1D;

// Drives the character's skeletal mesh from movement events and authored animation notifies.
UCLASS()
class DUSTFALL_API UWalkerBody : public USceneComponent
{
    GENERATED_BODY()

public:
    UWalkerBody();
    bool StartPickup(AWorldItem *Item);
    void OnHandContact();
    bool IsPickingUp() const { return Phase != EPhase::Locomotion; }
    void CancelPickup();

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    enum class EPhase : uint8 { Locomotion, Approach, Reach };
    EPhase Phase = EPhase::Locomotion;
    TWeakObjectPtr<ACharacter> Walker;
    TWeakObjectPtr<AWorldItem> Target;
    float ApproachTime = 0.f;

    UPROPERTY(EditDefaultsOnly, Category = "Animation")
    TObjectPtr<UBlendSpace1D> Locomotion;

    UPROPERTY(EditDefaultsOnly, Category = "Animation")
    TObjectPtr<UAnimSequence> Pickup;

    UPROPERTY(EditDefaultsOnly, Category = "Animation", meta = (ClampMin = "1"))
    float RunSpeed = 472.5f;

    UFUNCTION()
    void UpdateMotion(float DeltaSeconds, FVector PreviousLocation, FVector PreviousVelocity);

    void Approach(float DeltaSeconds);
    bool CanReachTarget() const;
    void PlayMovement();
};

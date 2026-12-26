#pragma once
#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_PickupContact.generated.h"

UCLASS()
class DUSTFALL_API UAnimNotify_PickupContact : public UAnimNotify
{
    GENERATED_BODY()

public:
    virtual void Notify(USkeletalMeshComponent *MeshComp, UAnimSequenceBase *Animation,
                        const FAnimNotifyEventReference &EventReference) override;
};

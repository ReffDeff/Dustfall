#include "AnimNotify_PickupContact.h"
#include "WalkerBody.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Actor.h"

void UAnimNotify_PickupContact::Notify(USkeletalMeshComponent *MeshComp, UAnimSequenceBase *Animation,
                                      const FAnimNotifyEventReference &EventReference)
{
    if (auto *Owner = MeshComp->GetOwner())
        if (auto *Body = Owner->FindComponentByClass<UWalkerBody>())
            Body->OnHandContact();
}

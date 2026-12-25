#pragma once
#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "WalkerBody.generated.h"

UCLASS()
class DUSTFALL_API UWalkerBody : public USceneComponent
{
    GENERATED_BODY()
public:
    void Build(AActor* Host);
    void ApplyPalette();
    void Walk(float Dt, float Speed);
private:
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Pieces;
    UPROPERTY() TArray<FColor> Colors;
    UPROPERTY() TArray<TObjectPtr<USceneComponent>> Joints;
    UPROPERTY() TObjectPtr<UMaterialInterface> Base;
    float Phase = 0;
    float Weight = 0;
};

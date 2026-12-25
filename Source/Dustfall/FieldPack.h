#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/HUD.h"
#include "FieldPack.generated.h"

UCLASS()
class AFieldLoot : public AActor
{
    GENERATED_BODY()
public:
    AFieldLoot();
    UPROPERTY(EditAnywhere, Category="Loot", meta=(ClampMin="0",ClampMax="3"))
    int32 Kind=0;
    virtual void BeginPlay() override;
    UPROPERTY() TObjectPtr<UStaticMesh> Shape;
    UPROPERTY() TObjectPtr<UMaterialInterface> Paint;
};

struct FPackSlot
{
    int Kind=0;
    int Count=0;
};

UCLASS()
class UFieldPack : public UActorComponent
{
    GENERATED_BODY()
public:
    FPackSlot Slots[12];
    TWeakObjectPtr<AFieldLoot> Nearby;
    int Cursor=0;
    bool Open=false;
    FString Notice;
    float Timer=0;
    virtual void BeginPlay() override;
    void Update(APlayerController* PC,float Dt);
    AFieldLoot* Place(int Kind,FVector Point);
    void Take();
    void Drop();
};

UCLASS()
class AFieldHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};

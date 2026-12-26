#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StatsComponent.generated.h"

UENUM(BlueprintType)
enum class EDustStat : uint8
{
    Health,
    Stamina,
    Armor
};

USTRUCT(BlueprintType)
struct DUSTFALL_API FDustStatValue
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats", meta = (ClampMin = "0"))
    float Current = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats", meta = (ClampMin = "0"))
    float Maximum = 100.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDustStatChanged, EDustStat, Stat, float, Current, float, Maximum);

UCLASS(ClassGroup = (Gameplay), meta = (BlueprintSpawnableComponent))
class DUSTFALL_API UStatsComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UStatsComponent();

    UPROPERTY(BlueprintAssignable, Category = "Stats")
    FDustStatChanged OnStatChanged;

    UFUNCTION(BlueprintPure, Category = "Stats")
    FDustStatValue GetStat(EDustStat Stat) const;

    UFUNCTION(BlueprintCallable, Category = "Stats")
    void SetStat(EDustStat Stat, float Value);

    /** Positive values restore points, negative values spend them. */
    UFUNCTION(BlueprintCallable, Category = "Stats")
    void ModifyStat(EDustStat Stat, float Delta);

    /** Raising the maximum does not refill the stat. */
    UFUNCTION(BlueprintCallable, Category = "Stats")
    void SetStatMaximum(EDustStat Stat, float Maximum);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category = "Stats")
    FDustStatValue Health;

    UPROPERTY(EditAnywhere, Category = "Stats")
    FDustStatValue Stamina;

    UPROPERTY(EditAnywhere, Category = "Stats")
    FDustStatValue Armor;

    void UpdateStat(EDustStat Stat, float Current, float Maximum);
};

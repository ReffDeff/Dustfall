#include "StatsComponent.h"

UStatsComponent::UStatsComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    Armor.Current = 0.f;
}

void UStatsComponent::BeginPlay()
{
    Super::BeginPlay();
    for (EDustStat Stat : {EDustStat::Health, EDustStat::Stamina, EDustStat::Armor})
    {
        const auto Value = GetStat(Stat);
        UpdateStat(Stat, Value.Current, Value.Maximum);
    }
}

FDustStatValue UStatsComponent::GetStat(EDustStat Stat) const
{
    switch (Stat)
    {
    case EDustStat::Health: return Health;
    case EDustStat::Stamina: return Stamina;
    case EDustStat::Armor: return Armor;
    default: return {0.f, 0.f};
    }
}

void UStatsComponent::SetStat(EDustStat Stat, float Value)
{
    UpdateStat(Stat, Value, GetStat(Stat).Maximum);
}

void UStatsComponent::ModifyStat(EDustStat Stat, float Delta)
{
    const auto Value = GetStat(Stat);
    UpdateStat(Stat, Value.Current + Delta, Value.Maximum);
}

void UStatsComponent::SetStatMaximum(EDustStat Stat, float Maximum)
{
    UpdateStat(Stat, GetStat(Stat).Current, Maximum);
}

void UStatsComponent::UpdateStat(EDustStat Stat, float Current, float Maximum)
{
    if (!FMath::IsFinite(Current) || !FMath::IsFinite(Maximum))
        return;

    FDustStatValue* Value;
    switch (Stat)
    {
    case EDustStat::Health: Value = &Health; break;
    case EDustStat::Stamina: Value = &Stamina; break;
    case EDustStat::Armor: Value = &Armor; break;
    default: return;
    }

    Maximum = FMath::Max(0.f, Maximum);
    Current = FMath::Clamp(Current, 0.f, Maximum);
    if (Value->Current == Current && Value->Maximum == Maximum)
        return;

    Value->Current = Current;
    Value->Maximum = Maximum;
    OnStatChanged.Broadcast(Stat, Current, Maximum);
}

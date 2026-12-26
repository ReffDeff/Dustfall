#include "Stats/StatsComponent.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Character/DustWalker.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDustfallStatsTest, "Dustfall.Stats.Basic",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FDustfallStatsTest::RunTest(const FString& Parameters)
{
    const ADustWalker* Player = GetDefault<ADustWalker>();
    TestNotNull(TEXT("Player has stats"), Player->FindComponentByClass<UStatsComponent>());

    auto* Stats = NewObject<UStatsComponent>();
    using E = EDustStat;
    TestEqual(TEXT("Full health"), Stats->GetStat(E::Health).Current, 100.f);
    TestEqual(TEXT("Full stamina"), Stats->GetStat(E::Stamina).Current, 100.f);
    TestEqual(TEXT("No starting armor"), Stats->GetStat(E::Armor).Current, 0.f);

    Stats->ModifyStat(E::Health, -30.f);
    Stats->SetStat(E::Armor, 25.f);
    Stats->ModifyStat(E::Stamina, -120.f);
    TestEqual(TEXT("Independent health"), Stats->GetStat(E::Health).Current, 70.f);
    TestEqual(TEXT("Stamina floor"), Stats->GetStat(E::Stamina).Current, 0.f);
    TestEqual(TEXT("Independent armor"), Stats->GetStat(E::Armor).Current, 25.f);
    Stats->ModifyStat(E::Health, 50.f);
    TestEqual(TEXT("Health ceiling"), Stats->GetStat(E::Health).Current, 100.f);
    Stats->SetStatMaximum(E::Armor, 10.f);
    TestEqual(TEXT("Lower cap clamps current"), Stats->GetStat(E::Armor).Current, 10.f);
    Stats->SetStatMaximum(E::Armor, 150.f);
    TestEqual(TEXT("Higher cap preserves current"), Stats->GetStat(E::Armor).Current, 10.f);
    Stats->SetStatMaximum(E::Health, -1.f);
    TestEqual(TEXT("Nonnegative limit"), Stats->GetStat(E::Health).Maximum, 0.f);
    TestEqual(TEXT("Zero limit"), Stats->GetStat(E::Health).Current, 0.f);
    return true;
}
#endif

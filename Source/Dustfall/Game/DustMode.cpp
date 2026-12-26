#include "DustMode.h"
#include "Tests/InventoryTest.h"
#include "Tests/PlayerInputTest.h"
#include "Character/DustWalker.h"
#include "EngineUtils.h"
#include "UI/FieldHUD.h"

ADustMode::ADustMode()
{
    DefaultPawnClass = ADustWalker::StaticClass();
    HUDClass = AFieldHUD::StaticClass();
}

void ADustMode::StartPlay()
{
    Super::StartPlay();
#if WITH_EDITOR
    RunInventoryTest(GetWorld());
    RunPlayerInputTest(GetWorld());
#endif
    int32 Count = 0;
    for (TActorIterator<ADustWalker> It(GetWorld()); It; ++It)
        ++Count;
    UE_LOG(LogTemp, Display, TEXT("Dustfall walk: level=%s walkers=%d"), *GetWorld()->GetMapName(), Count);
}

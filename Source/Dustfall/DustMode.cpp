#include "DustMode.h"
#include "DustWalker.h"
#include "EngineUtils.h"
#include "FieldPack.h"

ADustMode::ADustMode()
{
    DefaultPawnClass = ADustWalker::StaticClass();
    HUDClass = AFieldHUD::StaticClass();
}

void ADustMode::StartPlay()
{
    Super::StartPlay();
    int32 Count = 0;
    for (TActorIterator<ADustWalker> It(GetWorld()); It; ++It)
        ++Count;
    UE_LOG(LogTemp, Display, TEXT("Dustfall walk: level=%s walkers=%d"), *GetWorld()->GetMapName(), Count);
}


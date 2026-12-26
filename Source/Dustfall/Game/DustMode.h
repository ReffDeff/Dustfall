#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DustMode.generated.h"

UCLASS()
class DUSTFALL_API ADustMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ADustMode();
    virtual void StartPlay() override;
};

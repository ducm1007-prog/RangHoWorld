#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RangHoWorldGameMode.generated.h"

UCLASS()
class RANGHOWORLD_API ARangHoWorldGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ARangHoWorldGameMode();
    virtual void BeginPlay() override;
};
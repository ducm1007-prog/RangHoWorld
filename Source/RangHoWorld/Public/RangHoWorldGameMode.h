#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

class ARangHoWorldVehicle;
#include "RangHoWorldGameMode.generated.h"

UCLASS()
class RANGHOWORLD_API ARangHoWorldGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ARangHoWorldGameMode();

protected:
    UPROPERTY(EditDefaultsOnly, Category="RangHoWorld|Vehicles")
    TSubclassOf<ARangHoWorldVehicle> StarterVehicleClass;
    virtual void BeginPlay() override;
};
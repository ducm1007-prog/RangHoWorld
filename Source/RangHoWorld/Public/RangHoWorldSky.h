#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RangHoWorldSky.generated.h"

class USkyAtmosphereComponent;
class USkyLightComponent;
class UDirectionalLightComponent;
class UExponentialHeightFogComponent;
class UVolumetricCloudComponent;
class UMaterialInterface;

UCLASS()
class RANGHOWORLD_API ARangHoWorldSky : public AActor
{
    GENERATED_BODY()

public:
    ARangHoWorldSky();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sky")
    TObjectPtr<USkyAtmosphereComponent> Atmosphere;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sky")
    TObjectPtr<UDirectionalLightComponent> Sun;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sky")
    TObjectPtr<USkyLightComponent> SkyLight;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sky")
    TObjectPtr<UExponentialHeightFogComponent> HeightFog;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sky")
    TObjectPtr<UVolumetricCloudComponent> VolumetricClouds;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Time of Day", meta=(ClampMin="1.0"))
    float FullDayLengthMinutes = 24.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Time of Day")
    float StartingHour = 6.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sky")
    TObjectPtr<UMaterialInterface> CloudMaterial;

private:
    float DayClockHours = 6.0f;
    void UpdateSky();
};
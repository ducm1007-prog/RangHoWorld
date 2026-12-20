#include "RangHoWorldSky.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/VolumetricCloudComponent.h"
#include "Engine/DirectionalLight.h"
#include "Materials/MaterialInterface.h"
#include "HAL/PlatformProperties.h"

ARangHoWorldSky::ARangHoWorldSky()
{
    PrimaryActorTick.bCanEverTick = true;
    Atmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("SkyAtmosphere"));

    Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("SunAndMoon"));
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetAtmosphereSunLight(true);
    Sun->SetIntensity(120000.0f);
    Sun->SetCastShadows(true);
    Sun->SetDynamicShadowDistanceMovableLight(18000.0f);
    RootComponent = Sun;

    Atmosphere->SetupAttachment(RootComponent);

    SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
    SkyLight->SetupAttachment(RootComponent);
    SkyLight->SetMobility(EComponentMobility::Movable);
    SkyLight->SetIntensity(1.0f);

    HeightFog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("AtmosphericHaze"));
    HeightFog->SetupAttachment(RootComponent);
    HeightFog->SetFogDensity(0.008f);
    HeightFog->SetFogHeightFalloff(0.18f);
    HeightFog->SetFogMaxOpacity(0.82f);
    HeightFog->SetVolumetricFog(true);

    VolumetricClouds = CreateDefaultSubobject<UVolumetricCloudComponent>(TEXT("VolumetricClouds"));
    VolumetricClouds->SetupAttachment(RootComponent);
    VolumetricClouds->SetMobility(EComponentMobility::Movable);
}

void ARangHoWorldSky::BeginPlay()
{
    Super::BeginPlay();
    DayClockHours = FMath::Fmod(StartingHour, 24.0f);
    UpdateSky();
}

void ARangHoWorldSky::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const float DayLengthSeconds = FMath::Max(FullDayLengthMinutes * 60.0f, 60.0f);
    DayClockHours = FMath::Fmod(DayClockHours + (DeltaSeconds / DayLengthSeconds) * 24.0f, 24.0f);
    UpdateSky();
}

void ARangHoWorldSky::UpdateSky()
{
    // A full 24-hour sun path: sunrise, high noon, golden hour and night.
    const float SolarPitch = (DayClockHours / 24.0f) * 360.0f - 90.0f;
    Sun->SetWorldRotation(FRotator(-SolarPitch, -35.0f, 0.0f));

    const float SunHeight = FMath::Sin(FMath::DegreesToRadians(SolarPitch));
    const float Daylight = FMath::Clamp((SunHeight + 0.12f) / 0.42f, 0.015f, 1.0f);
    // Keep the night genuinely dark; street lamps provide local pools of light.\n    Sun->SetIntensity(120000.0f * FMath::Square(Daylight));\n    SkyLight->SetIntensity(FMath::Lerp(0.035f, 1.0f, Daylight));
    Sun->SetLightColor(FLinearColor::LerpUsingHSV(
        FLinearColor(0.32f, 0.40f, 0.62f),
        FLinearColor(1.0f, 0.91f, 0.76f),
        Daylight));

    HeightFog->SetFogDensity(FMath::Lerp(0.012f, 0.0035f, Daylight));
    HeightFog->SetFogInscatteringColor(FLinearColor::LerpUsingHSV(
        FLinearColor(0.10f, 0.14f, 0.25f),
        FLinearColor(0.72f, 0.79f, 0.86f),
        Daylight));

    // Mobile renderers do not support UE volumetric clouds. Keep the component
    // disabled on Android/iOS; Sky Atmosphere and height fog remain available.
    const bool bMobile = FPlatformProperties::IsMobilePlatform();
    VolumetricClouds->SetVisibility(!bMobile && CloudMaterial != nullptr);
    if (CloudMaterial)
        VolumetricClouds->SetMaterial(0, CloudMaterial);
}
#include "RangHoWorldGameMode.h"
#include "RangHoWorldVehicle.h"
#include "RangHoWorldCharacter.h"
#include "RangHoWorldSky.h"
#include "RangHoWorldTown.h"
#include "RangHoWorldTerrain.h"
#include "Engine/World.h"

ARangHoWorldGameMode::ARangHoWorldGameMode()
{
    DefaultPawnClass = ARangHoWorldCharacter::StaticClass();
}

void ARangHoWorldGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (UWorld* World = GetWorld())
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        World->SpawnActor<ARangHoWorldSky>(ARangHoWorldSky::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
        World->SpawnActor<ARangHoWorldTerrain>(ARangHoWorldTerrain::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
        World->SpawnActor<ARangHoWorldTown>(ARangHoWorldTown::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

        // A parked, physics-enabled starter car is placed near the central spawn area.
        const TSubclassOf<ARangHoWorldVehicle> VehicleClass = StarterVehicleClass ? StarterVehicleClass : ARangHoWorldVehicle::StaticClass();
        World->SpawnActor<ARangHoWorldVehicle>(VehicleClass,
            FVector(720.0f, 260.0f, 125.0f), FRotator::ZeroRotator, SpawnParams);
    }
}
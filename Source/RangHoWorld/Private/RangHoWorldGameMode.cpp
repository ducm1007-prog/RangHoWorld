#include "RangHoWorldGameMode.h"
#include "RangHoWorldCharacter.h"
#include "RangHoWorldSky.h"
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
    }
}
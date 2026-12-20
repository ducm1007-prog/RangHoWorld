#include "RangHoWorldGameMode.h"
#include "RangHoWorldCharacter.h"

ARangHoWorldGameMode::ARangHoWorldGameMode()
{
    DefaultPawnClass = ARangHoWorldCharacter::StaticClass();
}
#include "RLGameMode.h"
#include "RLPlayerCharacter.h"

ARLGameMode::ARLGameMode()
{
    DefaultPawnClass = ARLPlayerCharacter::StaticClass();
}

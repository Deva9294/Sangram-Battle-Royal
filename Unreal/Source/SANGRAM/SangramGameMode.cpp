#include "SangramGameMode.h"
#include "SangramCharacter.h"

ASangramGameMode::ASangramGameMode()
{
    DefaultPawnClass = ASangramCharacter::StaticClass();
}

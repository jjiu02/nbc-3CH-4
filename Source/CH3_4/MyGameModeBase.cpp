// 게임모드 cpp

#include "MyGameModeBase.h"
#include "MyPawn.h"

AMyGameModeBase::AMyGameModeBase()
{
    static ConstructorHelpers::FClassFinder<APawn> PawnClass(TEXT("/Game/BP_MyPawn"));
    if (PawnClass.Class)
    {
        DefaultPawnClass = PawnClass.Class;
    }
}
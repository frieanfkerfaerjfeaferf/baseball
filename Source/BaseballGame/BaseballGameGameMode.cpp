// Copyright Epic Games, Inc. All Rights Reserved.

#include "BaseballGameGameMode.h"
#include "BaseballGameCharacter.h"
#include "UObject/ConstructorHelpers.h"

ABaseballGameGameMode::ABaseballGameGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

// Copyright Epic Games, Inc. All Rights Reserved.

#include "GGJ2026TestGameMode.h"
#include "GGJ2026TestCharacter.h"
#include "UObject/ConstructorHelpers.h"

AGGJ2026TestGameMode::AGGJ2026TestGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

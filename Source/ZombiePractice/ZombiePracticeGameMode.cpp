// Copyright Epic Games, Inc. All Rights Reserved.

#include "ZombiePracticeGameMode.h"
#include "ZombiePracticeCharacter.h"
#include "MyPlayerState.h"
#include "UObject/ConstructorHelpers.h"

AZombiePracticeGameMode::AZombiePracticeGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
		PlayerStateClass = AMyPlayerState::StaticClass();
	}
}

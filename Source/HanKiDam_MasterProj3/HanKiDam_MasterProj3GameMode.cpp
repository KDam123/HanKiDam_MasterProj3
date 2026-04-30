// Copyright Epic Games, Inc. All Rights Reserved.

#include "HanKiDam_MasterProj3GameMode.h"
#include "HanKiDam_MasterProj3Character.h"
#include "UObject/ConstructorHelpers.h"

AHanKiDam_MasterProj3GameMode::AHanKiDam_MasterProj3GameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}

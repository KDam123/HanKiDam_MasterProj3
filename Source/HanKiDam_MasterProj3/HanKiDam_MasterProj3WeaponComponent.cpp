// Copyright Epic Games, Inc. All Rights Reserved.


#include "HanKiDam_MasterProj3WeaponComponent.h"
#include "HanKiDam_MasterProj3Character.h"
#include "HanKiDam_MasterProj3Projectile.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Animation/AnimInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"

// Sets default values for this component's properties
UHanKiDam_MasterProj3WeaponComponent::UHanKiDam_MasterProj3WeaponComponent()
{
	// Default offset from the character location for projectiles to spawn
	MuzzleOffset = FVector(100.0f, 0.0f, 10.0f);
}


void UHanKiDam_MasterProj3WeaponComponent::Fire()
{
	if (Character == nullptr || Character->GetController() == nullptr) return;

	UWorld* const World = GetWorld();
	if (World != nullptr && ProjectileClass != nullptr)
	{
		APlayerController* PlayerController = Cast<APlayerController>(Character->GetController());

		// 1. 발사 시점의 회전값을 고정해서 변수에 담아둡니다 (반동에 영향받지 않게)
		const FRotator MuzzleRotation = PlayerController->PlayerCameraManager->GetCameraRotation();
		const FVector SpawnLocation = GetOwner()->GetActorLocation() + MuzzleRotation.RotateVector(MuzzleOffset);

		// 2. 샷건 루프 시작
		for (int32 i = 0; i < PelletCount; i++)
		{
			// 위아래(Pitch)와 좌우(Yaw) 모두 랜덤하게 섞습니다
			FRotator RandomizedRotation = MuzzleRotation;
			RandomizedRotation.Pitch += FMath::FRandRange(-SpreadAngle, SpreadAngle);
			RandomizedRotation.Yaw += FMath::FRandRange(-SpreadAngle, SpreadAngle);

			FActorSpawnParameters ActorSpawnParams;
			ActorSpawnParams.Owner = GetOwner();
			ActorSpawnParams.Instigator = Character;
			// [중요] 총알끼리 부채꼴로 겹쳐도 무조건 생성되게 설정합니다
			ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			World->SpawnActor<AHanKiDam_MasterProj3Projectile>(ProjectileClass, SpawnLocation, RandomizedRotation, ActorSpawnParams);
		}

		// 3. 모든 총알이 발사된 "후"에 반동을 줍니다
		PlayerController->AddPitchInput(-RecoilIntensity);

		UE_LOG(LogTemp, Warning, TEXT("샷건 발사! 펠릿 개수: %d"), PelletCount);
	}
	
	// Try and play the sound if specified
	if (FireSound != nullptr)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FireSound, Character->GetActorLocation());
	}
	
	// Try and play a firing animation if specified
	if (FireAnimation != nullptr)
	{
		// Get the animation object for the arms mesh
		UAnimInstance* AnimInstance = Character->GetMesh1P()->GetAnimInstance();
		if (AnimInstance != nullptr)
		{
			AnimInstance->Montage_Play(FireAnimation, 1.f);
		}
	}
}

bool UHanKiDam_MasterProj3WeaponComponent::AttachWeapon(AHanKiDam_MasterProj3Character* TargetCharacter)
{
	Character = TargetCharacter;

	// Check that the character is valid, and has no weapon component yet
	if (Character == nullptr || Character->GetInstanceComponents().FindItemByClass<UHanKiDam_MasterProj3WeaponComponent>())
	{
		return false;
	}

	// Attach the weapon to the First Person Character
	FAttachmentTransformRules AttachmentRules(EAttachmentRule::SnapToTarget, true);
	AttachToComponent(Character->GetMesh1P(), AttachmentRules, FName(TEXT("GripPoint")));

	// Set up action bindings
	if (APlayerController* PlayerController = Cast<APlayerController>(Character->GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			// Set the priority of the mapping to 1, so that it overrides the Jump action with the Fire action when using touch input
			Subsystem->AddMappingContext(FireMappingContext, 1);
		}

		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			// Fire
			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &UHanKiDam_MasterProj3WeaponComponent::Fire);
		}
	}

	return true;
}

void UHanKiDam_MasterProj3WeaponComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// ensure we have a character owner
	if (Character != nullptr)
	{
		// remove the input mapping context from the Player Controller
		if (APlayerController* PlayerController = Cast<APlayerController>(Character->GetController()))
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
			{
				Subsystem->RemoveMappingContext(FireMappingContext);
			}
		}
	}

	// maintain the EndPlay call chain
	Super::EndPlay(EndPlayReason);
}
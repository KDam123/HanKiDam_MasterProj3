// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "WorldCollision.h"
#include "MyEnemy.generated.h"

UCLASS()
class HANKIDAM_MASTERPROJ3_API AMyEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyEnemy();
	
	FTraceHandle LastTraceHandle;
	FTraceDelegate TraceDelegate;
	void SearchPlayerAsync();
	void OnTraceCompleted(const FTraceHandle& Handle, FTraceDatum& Data);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};

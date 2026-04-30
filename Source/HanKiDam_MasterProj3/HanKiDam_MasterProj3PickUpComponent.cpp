// Copyright Epic Games, Inc. All Rights Reserved.

#include "HanKiDam_MasterProj3PickUpComponent.h"

UHanKiDam_MasterProj3PickUpComponent::UHanKiDam_MasterProj3PickUpComponent()
{
	// Setup the Sphere Collision
	SphereRadius = 32.f;
}

void UHanKiDam_MasterProj3PickUpComponent::BeginPlay()
{
	Super::BeginPlay();

	// Register our Overlap Event
	OnComponentBeginOverlap.AddDynamic(this, &UHanKiDam_MasterProj3PickUpComponent::OnSphereBeginOverlap);
}

void UHanKiDam_MasterProj3PickUpComponent::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Checking if it is a First Person Character overlapping
	AHanKiDam_MasterProj3Character* Character = Cast<AHanKiDam_MasterProj3Character>(OtherActor);
	if(Character != nullptr)
	{
		// Notify that the actor is being picked up
		OnPickUp.Broadcast(Character);

		// Unregister from the Overlap Event so it is no longer triggered
		OnComponentBeginOverlap.RemoveAll(this);
	}
}

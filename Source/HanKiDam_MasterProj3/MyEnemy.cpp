// Fill out your copyright notice in the Description page of Project Settings.


#include "MyEnemy.h"
#include "HanKiDam_MasterProj3Character.h"
// Sets default values
AMyEnemy::AMyEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyEnemy::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// 예시로 아주 간단하게 1% 확률로 비동기 트레이스 실행 (테스트용)
	if (FMath::RandRange(0, 100) > 98) SearchPlayerAsync();
}

void AMyEnemy::SearchPlayerAsync()
{
    FVector Start = GetActorLocation();
    FVector End = Start + (GetActorForwardVector() * 1500.0f);
    TraceDelegate.BindUObject(this, &AMyEnemy::OnTraceCompleted);

    GetWorld()->AsyncLineTraceByChannel(EAsyncTraceType::Single, Start, End, ECC_Pawn, FCollisionQueryParams::DefaultQueryParam, FCollisionResponseParams::DefaultResponseParam, &TraceDelegate);
}

void AMyEnemy::OnTraceCompleted(const FTraceHandle& Handle, FTraceDatum& Data)
{
    // 그냥 무언가 맞으면 무조건 로그 찍기!
    if (Data.OutHits.Num() > 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("비동기 감지 성공!"));
    }
}

// Called to bind functionality to input
void AMyEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


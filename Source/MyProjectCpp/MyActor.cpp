// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false; //default true : i changed it 260429 14:12

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	//0, 0, 50에서 시작
	SetActorLocation(FVector(0, 0, 50));
	TriggerEvent();
}

// Called every frame
/*
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
*/ //i changed it 260429 14:12

void AMyActor::Move()
{
	FVector Target;

	Target.X = FMath::FRandRange(-50.0, 50.0);
	Target.Y = FMath::FRandRange(-50.0, 50.0);
	Target.Z = FMath::FRandRange(0, 20.0);

	AddActorWorldOffset(Target);

	FVector CurrentLocation = GetActorLocation();
	EfficientDebugMessage(FColor::Red, CurrentLocation.ToString());
	UE_LOG(LogTemp, Warning, TEXT("%s"), *CurrentLocation.ToString());
}

void AMyActor::Turn()
{
	FRotator DeltaRotation;
	DeltaRotation.Yaw = FMath::RandRange(-180.0, 180.0);
	DeltaRotation.Pitch = 0;
	DeltaRotation.Roll = 0;

	AddActorWorldRotation(DeltaRotation);

	FRotator CurrentRotation = GetActorRotation();
	EfficientDebugMessage(FColor::Blue, CurrentRotation.ToString());
	UE_LOG(LogTemp, Warning, TEXT("%s"), *CurrentRotation.ToString());
}

void AMyActor::TriggerEvent()
{	
	float TotalDistance = 0; //총 이동거리 (초기화)
	FVector BeforeMove = GetActorLocation(); //이전 이동 좌표 (처음좌표)
	bool IsSuccess = false; //성공 여부
	int32 CountMove = 0; //총 이동 횟수 (초기화)

	for (int32 i = 1; i <= 10; i++)
	{
		if (FMath::Rand() & 1) //랜덤 호출 
		{
			Move();
			Turn();

			IsSuccess = true;
			CountMove++;

			TotalDistance += FVector::Dist(BeforeMove, GetActorLocation());
			BeforeMove = GetActorLocation();
		}
		
		EfficientDebugMessage(FColor::Yellow, (IsSuccess ? FString::FromInt(i) : TEXT("failed.")));

		IsSuccess = false;
	}
	EfficientDebugMessage(FColor::White, FString::Printf(TEXT("Total Distance: %f, Total Move: %d\n"), TotalDistance, CountMove));
}

void AMyActor::EfficientDebugMessage(FColor MessageColor, const FString& Message)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10, MessageColor, Message);
	}
}
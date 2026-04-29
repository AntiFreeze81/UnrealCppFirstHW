// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class MYPROJECTCPP_API AMyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	//virtual void Tick(float DeltaTime) override;   //i changed it 260429 14:12
	void Move(); //움직이는 함수
	void Turn(); //도는 함수
	void TriggerEvent(); //이벤트를 위한 함수
	//효율적인 디버그 메세지 출력
	void EfficientDebugMessage(FColor MessageColor, const FString& Message);
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "FakeBullet.generated.h"

UCLASS()
class EXTRACTIONSHOOTER_API AFakeBullet : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFakeBullet();

	void Init(FVector Start, FVector End);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY()
	FVector StartPoint;

	UPROPERTY()
	FVector EndPoint;

	UPROPERTY(EditAnywhere)
	float Speed = 20000.f;

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* TrailFX;

	FVector Direction;
	float LifeTime;

};

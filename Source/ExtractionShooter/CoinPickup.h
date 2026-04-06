// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CoinPickup.generated.h"

UCLASS()
class EXTRACTIONSHOOTER_API ACoinPickup : public AActor
{
	GENERATED_BODY()
	
public:
    ACoinPickup();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* Mesh;

    FVector StartLocation;
    FVector TargetLocation;

    float FlySpeed = 600.f;
    float LifeTime = 2.0f;

    float Timer = 0.f;

public:
    void Init(FVector Target);

};

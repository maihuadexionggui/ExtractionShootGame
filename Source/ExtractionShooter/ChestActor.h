// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoinPickup.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ChestActor.generated.h"


class USphereComponent;
class UBoxComponent;
class USkeletalMeshComponent;
class UAnimationAsset;

UCLASS()
class EXTRACTIONSHOOTER_API AChestActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AChestActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere)
    USkeletalMeshComponent* ChestMesh;

    UPROPERTY(VisibleAnywhere)
    USphereComponent* TriggerSphere;

    UPROPERTY(VisibleAnywhere)
    UBoxComponent* BlockCollision;

    UPROPERTY(EditAnywhere)
    TSubclassOf<ACoinPickup> CoinClass;

    UPROPERTY(EditAnywhere, Category = "Chest")
    UAnimationAsset* OpenAnimation;

    bool bPlayerInRange;
    bool bIsOpening;
    bool bOpened;

    FTimerHandle OpenTimerHandle;

    // ´¥·¢º¯Êý
    UFUNCTION()
    void OnBeginOverlap(UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void OnEndOverlap(UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex);


    void StartOpen();
    void CancelOpen();
    void FinishOpen();

};

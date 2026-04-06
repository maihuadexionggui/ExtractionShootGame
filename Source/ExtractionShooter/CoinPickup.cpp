// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinPickup.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "CoinGameMode.h"

ACoinPickup::ACoinPickup()
{
    PrimaryActorTick.bCanEverTick = true;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;
}

void ACoinPickup::BeginPlay()
{
    Super::BeginPlay();

    StartLocation = GetActorLocation();

    Mesh->AddImpulse(FVector(
        FMath::RandRange(-100, 100),
        FMath::RandRange(-100, 100),
        300
    ), NAME_None, true);

    Mesh->SetSimulatePhysics(true);
}

void ACoinPickup::Init(FVector Target)
{
    TargetLocation = Target;
}

void ACoinPickup::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    Timer += DeltaTime;

    AddActorLocalRotation(FRotator(0, 200 * DeltaTime, 0));

    // 向玩家飞
    FVector NewLocation = FMath::VInterpTo(
        GetActorLocation(),
        TargetLocation,
        DeltaTime,
        5.f
    );

    SetActorLocation(NewLocation);

    // 到达后加金币
    if (FVector::Dist(NewLocation, TargetLocation) < 50.f || Timer > LifeTime)
    {
        ACoinGameMode* GM = Cast<ACoinGameMode>(UGameplayStatics::GetGameMode(this));
        if (GM)
        {
            GM->AddCoin(1); // 每个金币+1
        }

        Destroy();
    }
}


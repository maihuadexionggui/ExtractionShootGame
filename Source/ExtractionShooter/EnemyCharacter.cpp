// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"
#include "CoinGameMode.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

    HP = MaxHP;
	
}

// Called every frame
void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemyCharacter::TakeDamage(int32 DamageAmount)
{
    if (bIsDead) return;

    HP -= DamageAmount;

    UE_LOG(LogTemp, Warning, TEXT("Enemy HP: %d"), HP);

    if (HP <= 0)
    {
        Die();
    }
}

void AEnemyCharacter::Die()
{
    if (bIsDead) return;

    bIsDead = true;

    UE_LOG(LogTemp, Warning, TEXT("Enemy Dead"));

    //ACoinGameMode* GM = Cast<ACoinGameMode>(UGameplayStatics::GetGameMode(this));

    //if (GM)
    //{
    //    GM->AddCoin(20);
    //}

    //UE_LOG(LogTemp, Warning, TEXT("Enemy Reward: %d Coins"), 20);

    Destroy();
}


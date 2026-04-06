// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinGameMode.h"

void ACoinGameMode::AddCoin(int32 Value)
{
    Coin += Value;

    UE_LOG(LogTemp, Warning, TEXT("Coin: %d"), Coin);
}
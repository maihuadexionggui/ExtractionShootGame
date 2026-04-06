// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "CoinGameMode.generated.h"

/**
 * 
 */
UCLASS()
class EXTRACTIONSHOOTER_API ACoinGameMode : public AGameMode
{
	GENERATED_BODY()

public:

	int32 Coin = 0;

	void AddCoin(int32 Value);
	
};

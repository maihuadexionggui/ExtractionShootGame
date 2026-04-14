#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraSystem.h"
#include "FakeBullet.generated.h"

UCLASS()
class EXTRACTIONSHOOTER_API AFakeBullet : public AActor
{
	GENERATED_BODY()

public:
	AFakeBullet();

	void Init(FVector Start, FVector End);

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:

	UPROPERTY()
	USceneComponent* Root;

	UPROPERTY()
	FVector StartPoint;

	UPROPERTY()
	FVector EndPoint;

	UPROPERTY(EditAnywhere)
	float Speed = 20000.f;

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* TrailFX;

	UPROPERTY()
	class UNiagaraComponent* TrailComp;

	FVector Direction;
	float MaxDistance;
	float TravelledDistance;
};
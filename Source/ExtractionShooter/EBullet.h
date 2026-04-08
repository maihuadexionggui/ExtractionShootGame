#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EBullet.generated.h"

UCLASS()
class AEBullet : public AActor
{
	GENERATED_BODY()

public:
	AEBullet();

	UPROPERTY(VisibleAnywhere, Category = "Bullet")
	class USphereComponent* Collision;

	UPROPERTY(VisibleAnywhere, Category = "Bullet")
	class UProjectileMovementComponent* Movement;

	UPROPERTY(EditAnywhere, Category = "FX")
	class UNiagaraSystem* TrailNiagara;

	UPROPERTY(EditAnywhere, Category = "Bullet")
	float Damage = 20.0f;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
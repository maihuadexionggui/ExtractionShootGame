#include "EBullet.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "EnemyCharacter.h"

AEBullet::AEBullet()
{
	PrimaryActorTick.bCanEverTick = false;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->SetSphereRadius(5.0f);
	Collision->SetCollisionProfileName(TEXT("Projectile"));
	SetRootComponent(Collision);

	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	Movement->InitialSpeed = 1200.0f;
	Movement->MaxSpeed = 1200.0f;
	Movement->bRotationFollowsVelocity = true;
	Movement->bShouldBounce = false;
	Movement->ProjectileGravityScale = 0;

	Collision->OnComponentHit.AddDynamic(this, &AEBullet::OnHit);
}

void AEBullet::BeginPlay()
{
	Super::BeginPlay();

	if (TrailNiagara)
	{
		UNiagaraFunctionLibrary::SpawnSystemAttached(
			TrailNiagara,
			Collision,
			NAME_None,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget,
			true
		);
	}
}

void AEBullet::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this)
		return;

	if (AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(OtherActor))
	{
		Enemy->TakeDamage(Damage);
	}

	Destroy();
}
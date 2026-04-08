// Fill out your copyright notice in the Description page of Project Settings.


#include "FakeBullet.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/SceneComponent.h"

// Sets default values
AFakeBullet::AFakeBullet()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called every frame
void AFakeBullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFakeBullet::Init(FVector Start, FVector End)
{
	StartPoint = Start;
	EndPoint = End;

	SetActorLocation(Start);

	Direction = (End - Start).GetSafeNormal();

	float Distance = FVector::Distance(Start, End);
	LifeTime = Distance / Speed;
}

void AFakeBullet::BeginPlay()
{
	Super::BeginPlay();

	// 生成轨迹特效
	if (TrailFX)
	{
		UNiagaraComponent* Trail = UNiagaraFunctionLibrary::SpawnSystemAttached(
			TrailFX,
			GetRootComponent(),
			NAME_None,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget,
			true
		);

		if (Trail)
		{
			Trail->SetVariableVec3(TEXT("User.Start"), StartPoint);
			Trail->SetVariableVec3(TEXT("User.End"), EndPoint);
		}
	}

	// 定时销毁
	SetLifeSpan(LifeTime);
}
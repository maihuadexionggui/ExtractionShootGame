#include "FakeBullet.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Components/SceneComponent.h"

AFakeBullet::AFakeBullet()
{
	PrimaryActorTick.bCanEverTick = true;

	//创建 Root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void AFakeBullet::Init(FVector Start, FVector End)
{
	StartPoint = Start;
	EndPoint = End;

	SetActorLocation(Start);

	Direction = (End - Start).GetSafeNormal();

	MaxDistance = FVector::Distance(Start, End);
	TravelledDistance = 0.f;
}

void AFakeBullet::BeginPlay()
{
	Super::BeginPlay();

	//生成拖尾
	if (TrailFX)
	{
		TrailComp = UNiagaraFunctionLibrary::SpawnSystemAttached(
			TrailFX,
			RootComponent,
			NAME_None,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			EAttachLocation::SnapToTarget,
			true
		);
	}
}

void AFakeBullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 移动
	FVector Move = Direction * Speed * DeltaTime;
	AddActorWorldOffset(Move);

	TravelledDistance += Move.Size();

	// 到达终点销毁
	if (TravelledDistance >= MaxDistance)
	{
		Destroy();
	}
}
// Fill out your copyright notice in the Description page of Project Settings.

#include "ChestActor.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Sets default values
AChestActor::AChestActor()
{
    PrimaryActorTick.bCanEverTick = false;

    // ===== Mesh =====
    ChestMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ChestMesh"));
    RootComponent = ChestMesh;

    // ===== 触发器 =====
    TriggerSphere = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerSphere"));
    TriggerSphere->SetupAttachment(RootComponent);
    TriggerSphere->SetSphereRadius(200.f);

    BlockCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BlockCollision"));
    BlockCollision->SetupAttachment(RootComponent);
    BlockCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    BlockCollision->SetCollisionResponseToAllChannels(ECR_Block);

    // 碰撞设置
    TriggerSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TriggerSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    TriggerSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    // 初始状态
    bPlayerInRange = false;
    bIsOpening = false;
    bOpened = false;
}

void AChestActor::BeginPlay()
{
    Super::BeginPlay();

    TriggerSphere->OnComponentBeginOverlap.AddDynamic(this, &AChestActor::OnBeginOverlap);
    TriggerSphere->OnComponentEndOverlap.AddDynamic(this, &AChestActor::OnEndOverlap);
}

void AChestActor::OnBeginOverlap(UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!OtherActor) return;

    if (OtherActor->ActorHasTag("Player") && !bOpened)
    {
        bPlayerInRange = true;
        StartOpen();
    }
}

void AChestActor::OnEndOverlap(UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex)
{
    if (!OtherActor) return;

    if (OtherActor->ActorHasTag("Player"))
    {
        bPlayerInRange = false;
        CancelOpen();
    }
}

void AChestActor::StartOpen()
{
    if (bIsOpening || bOpened) return;

    bIsOpening = true;

    GetWorld()->GetTimerManager().SetTimer(
        OpenTimerHandle,
        this,
        &AChestActor::FinishOpen,
        1.0f,
        false
    );
}

void AChestActor::CancelOpen()
{
    if (!bIsOpening) return;

    GetWorld()->GetTimerManager().ClearTimer(OpenTimerHandle);

    bIsOpening = false;
}

void AChestActor::FinishOpen()
{
    if (!bPlayerInRange)
    {
        bIsOpening = false;
        return;
    }

    bIsOpening = false;
    bOpened = true;

    // ===== 播放动画 =====
    if (OpenAnimation)
    {
        ChestMesh->PlayAnimation(OpenAnimation, false);
    }

    // ===== 随机金币 =====
    int32 Reward = FMath::RandRange(10, 50);

    // 如果你有 CoinSubsystem（推荐）
    /*
    if (UCoinSubsystem* CoinSys = UCoinSubsystem::Get(this))
    {
        CoinSys->AddCoin(Reward);
    }
    */

    //int32 Reward = FMath::RandRange(10, 50);

    //if (UCoinSubsystem* CoinSys = UCoinSubsystem::Get(this))
    //{
    //    CoinSys->AddCoin(Reward);
    //}

    // 没做金币系统，先用打印代替
    UE_LOG(LogTemp, Warning, TEXT("Chest Reward: %d Coins"), Reward);
}